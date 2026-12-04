#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :mpCSGEvent.c
//	文件功能 :南网事件生成
//	作    者 : jiangjy
//	创建时间 : 2015年4月4日
//	项目名称 : VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
YBJ 2015-10-08 增加抄表失败事件、失压、失流、过压的判断
zd  2015-10-08 增加电压、电流不平衡、过负荷
zd  2015-10-08 修改失压断相累计时间结构体位置
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include <math.h>
extern TVar Var;
#if(MD_CSG2015)
extern void csgWriteEvent(WORD wMPNo,TCsgEvent *pEvent);
extern void csgWriteEventRecovery(BYTE byType,TCsgEvent *pEvent);
static void mpVUnbalDaemon(WORD wMPNo);
static void mpI0Daemon(void);
static void mpCommErrDaemon(WORD wMPNo);
static void mpVoverDaemon(WORD wMPNo,BYTE byPhase);
static void mpIoverDaemon(WORD wMPNo,BYTE byPhase);
static void mpDxDaemon(WORD wMPNo,BYTE byPhase);
static void mpSyDaemon(WORD wMPNo,BYTE byPhase);
void mpSYSLDXDaemon(WORD wMPNo,BYTE byPhase);

static void mpRPCompensation(void);
static void mpUIOverLoadJuger(WORD wMPNo, BYTE byPhase);
void mpIerrPolarDaemon(WORD wMPNo,BYTE byPhase);
static void mpIUnbalDaemon(WORD wMPNo);
static void mpLoadOverDaemon(WORD wMPNo);
static void mpErrPhaseDaemon(WORD wMPNo);
#if(GUANGXI_DEBUG)
#define CSG_ALM_DEBUG					NO
#else
#define CSG_ALM_DEBUG					NO
#endif
#if(SEL_DEAL_HARMONY)
extern WORD SortMaxToMin( WORD wValue, BYTE bySize, WORD *pWArray);
static WORD wUUnbalDay[16] = {0};
static WORD wIUnbalDay[16] = {0};
static WORD wUUnbalMon[3] = {0};
static WORD wIUnbalMon[3] = {0};


#endif//#if(SEL_DEAL_HARMONY)
extern WORD gWPortStat;
void InitStopAlmStatus(void)
{//只有公变考核计量点进入此函数
WORD wNo;
TSysCfg *pSysCfg=&gSysCfg;

	for(wNo=0;wNo<MAX_MULTIMETER_NUM;wNo++)
		InitStopAlmStatus2(pSysCfg->awPubDev[wNo]);
}

#ifndef STD_VOL
#define STD_VOL 220
#endif
void InitStopAlmStatus2(WORD wMPNo)
{
TMPSData *p=gMPSData;
TMPData2 *pData2;
WORD wDevNo=MP2PubDev(wMPNo);	
	
	if(wDevNo >= MAX_MULTIMETER_NUM)
		return;
	pData2=&p->mpData2[wDevNo];
	pData2->dwStopCalDD		= 0;
	pData2->dwStopLastRunCount	= 0;
	pData2->dwStopLastRunCount2	= 0;
	pData2->dwStopCalTime	= 0;
	pData2->byInitStop		= 0;
	pData2->dwFreshDDCount	= 0;
}
DWORD dwLastJCFlag;
//获取额定电压电流
void GetRatedCurVol(WORD wMPNo,long *pNV,DWORD * pNA)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
	
	if(NULL == pCfgEx)
	{
		if (NULL!=pNV)
			*pNV = STD_VOL*100;
		 if(NULL==pNA)
			 return;
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
		*pNA = 5000;
#else 
		*pNV = 1000;
#endif
		return;
	}
	*pNA = pCfgEx->dwI_Rated_CON;
	*pNV = pCfgEx->wV_Rated;
	DEFAULT_VALUE(*pNV,STD_VOL*100);
#if(CSG_PROVINCE != _CGS_GUIZHOU_)
	DEFAULT_VALUE(*pNA,1000);
#else
	DEFAULT_VALUE(*pNA,5000);
#endif
	return;
}

void DayCommErrProc(TMPSData *p,DWORD dwDays)
{
BYTE byI , byJ;
BYTE byRc = 0;
BYTE MPFlag[100] = {0};

	if (dwDays != p->dwLastDays)
	{//天数不等->清空抄表成功的测量点
		memset(p->CallMeterSucc,0,3*100);
		p->dwLastDays = dwDays;
	}
	for (byJ = 0; byJ < 100; byJ++)
	{
		MPFlag[byJ] = p->CallMeterErr[0][byJ];
		for (byI = 1; byI < 3; byI++)
		{//对于每一个标志位与上
			MPFlag[byJ] &= p->CallMeterErr[byI][byJ];
		}
		if(0 != MPFlag[byJ])
		{
			byRc++;
			//清空当前所有超过三天的测量点失败标识
			p->CallMeterErr[0][byJ] &= (BYTE)(~MPFlag[byJ]);
			p->CallMeterErr[1][byJ] &= (BYTE)(~MPFlag[byJ]);
			p->CallMeterErr[2][byJ] &= (BYTE)(~MPFlag[byJ]);
		}
	}
	if(byRc)
	{//有告警项
#if(MT_DF6203_FK != MT_MODULE)
		mpCSGWriteAlmARD21(0,0x3D,MPFlag,100,1);
#endif
	}
}
void GetRatedCurVol(WORD wMPNo,long *pNV,DWORD * pNA);
//停电监控
extern void mpSysXBOverLoad(WORD wMPNo,BYTE byPhase);
void mpEventDaemon(WORD wMPNo)
{//1分钟调用1次(直流供电不进入本函数)
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPData1 *pData1;
TMPStatus *pMPStatus;
TMPStatusEx *pMPStatusEx;
DWORD dwTmp;
BYTE byI;
WORD wDevNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
//当前时间减去启动时间为所需的时间差
DWORD dwDays = (indw(MREG_Y2KSECS)/(3600*24) - Var.dwStartUpTime/(3600*24));

	if (!IsACSupply())
	{//无电压不判断
		return;
	}
	if((wDevNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wDevNo];
	pData1=&p->mpData1[wDevNo];
	pMPStatus=&p->mpData1[wDevNo].MPStatus;
	pMPStatusEx=&p->mpStatusEx[wMPNo-MP_STARTNO];
	if (0 != wMPNo)
	{
		DayCommErrProc(p,dwDays);
	}
	if(pMP->byType == MP_METER)
	{//通信故障直接返回
		if(pMPStatusEx->dwYXFlag & BIT30)
		{
			if(!(p->CallMeterSucc[dwDays%3][wMPNo/8] & (1<<(wMPNo&0x07))))		
			{//当日抄表未成功
				p->CallMeterErr[dwDays%3][wMPNo/8] |= 1<<(wMPNo&0x07);
			}
			switch(HLBYTE(pMP->dwPortID))
			{
			case 1: gWPortStat &= (~BIT4);break;
			case 2: gWPortStat &= (~BIT5);break;
			case 3: gWPortStat &= (~BIT6);break;
			}
			return;
		}
		if(pMPStatusEx->dwYXFlag & BIT31)
		{//上次发生了通信故障但未处理一些临时变量
			memset(pMPStatus->AlmPara,0,sizeof(DWORD)*32);
			pMPStatusEx->dwYXFlag &= ~BIT31;
		}
		mpCommErrDaemon(wMPNo);
	}
	if(0 == wMPNo)
	{//记录断相前flag
		dwLastJCFlag = pMPStatus->dwAlmFlag;
	}
#define SY_MASK	(BIT1|BIT2|BIT3)
#define SL_MASK	(BIT26|BIT27|BIT28)
#define DX_MASK (BIT4|BIT5|BIT6)
	if (pMPStatus->dwAlmFlag &SY_MASK)
	{//失压总累计
		pData1->AIDaySta.Other[49+30] ++;	//时间
		pData1->AIMonSta.Other[49+30] ++;
		if ((pMPStatus->dwAlmFlag &SY_MASK) 
			!= (dwLastJCFlag&SY_MASK))
		{
			pData1->AIMonSta.Other[45+30]++;
			pData1->AIDaySta.Other[45+30]++;
		}

	}
	if (pMPStatus->dwAlmFlag &DX_MASK)
	{//断相总累计
		pData1->AIDaySta.Other[4] ++;	//时间
		pData1->AIMonSta.Other[4] ++;
		if ((pMPStatus->dwAlmFlag &DX_MASK) 
			!= (dwLastJCFlag&DX_MASK))
		{
			pData1->AIMonSta.Other[7]++;
			pData1->AIDaySta.Other[7]++;
		}
	}
	if (pMPStatus->dwAlmFlag &SL_MASK)
	{//失流总累计
		pData1->AIDaySta.Other[50+30] ++;	//时间
		pData1->AIMonSta.Other[50+30] ++;
		if ((pMPStatus->dwAlmFlag &SL_MASK) 
			!= (dwLastJCFlag&SL_MASK))
		{
			pData1->AIMonSta.Other[54+30]++;
			pData1->AIDaySta.Other[54+30]++;
		}
	}
#if(MT_MODULE!= MT_DF6203_JZQ)
	mpErrPhaseDaemon(wMPNo);
	mpLoadOverDaemon(wMPNo);
	if(wMPNo == GetJCMPNo())
	{
		mpI0Daemon();			//零序电流越限
		mpRPCompensation();		//无功补偿
		mpVUnbalDaemon(wMPNo);
		mpIUnbalDaemon(wMPNo);
	}
#endif
	for(byI=0;byI<3;byI++)
	{
		if(byI == 1)
		{//B相判断
			if(pMP->byType == MP_SAMPLE)
			{
			#if(MTP_JC == MJC_33)
				continue;
			#endif
			}
			if(pCfgEx->byConnectMode == 0x33)
				continue;
		}
		if(pData2->AI.dwFlagValid & (1<<byI))
			mpVoverDaemon(wMPNo,byI);
		if(pData2->AI.dwFlagValid & (1<<(byI+3)))
			mpIoverDaemon(wMPNo,byI);
		dwTmp	= (1<<(9+byI));
		if(((pData2->AI.dwFlagValid & dwTmp) == dwTmp)
			&&(pData2->AI.dwFlagValid & (1<<byI))
			&&(pData2->AI.dwFlagValid & (1<<(byI+3))))
		{
#if(MT_MODULE != MT_DF6203_JZQ)
			if(ReadCTCheckStatus(byI) != 0x03)
			{//是否是开路或短路
				continue;
			}
#endif
			mpSysXBOverLoad(wMPNo,byI);
#if(MT_MODULE != MT_DF6203_JZQ)
			mpUIOverLoadJuger(wMPNo,byI);
#endif
		}
	}
}

//是否是正常工作环境
BOOL ISResumEnV(WORD wMPNo)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
DWORD dwRV;
DWORD dwRI;
DWORD nTmp;
BYTE byI;
	
	if(NULLP == pCfgEx)
		return TRUE;
	GetRatedCurVol(wMPNo,(long *)&dwRV,&dwRI);
	dwRV *= pCfgEx->wPer_VResume;
	dwRV /=10000;
	dwRI *= pCfgEx->wPer_Istart;
	dwRV /= 10000;
	for(byI = 0; byI>3;byI++)
	{
		if(!mpReadAI(0,byI,(long *)&nTmp))
			return FALSE;
		if(nTmp < dwRV)
			return FALSE;
		if (!mpReadAI(0,byI+3,(long *)&nTmp))
			return FALSE;
		if((DWORD)abs(nTmp) < dwRI);
			return FALSE;
	}
	return TRUE;
}

#define TP_START				0
#define TP_RESUME				1
#define INVALID_VALUE			0xFFFFFFFF					
static void mpCSGWriteERD3byAlm(WORD wMPNo,BYTE byAlmNo,DWORD dwTime,BYTE byPhase,BYTE byType)
{
BYTE byI,byEventNo;
TCsgEvent tmpEvent;
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);
DWORD dwCI;
TSySlDxTimeRecord *pTimeRecord;
	
	pTimeRecord = &p->mpDataEx2[wNo].timeRcord;
	memset(&tmpEvent,0xff,sizeof(TCsgEvent));
	tmpEvent.dwTime = dwTime;
	if ((byAlmNo >= 0x13)&&(byAlmNo <= 0x15))
	{//失流
		tmpEvent.byType = byAlmNo - 0x0C;
	}
	else
	{
		tmpEvent.byType = byAlmNo - 0x12;
	}
	tmpEvent.wMPNo	= wMPNo;
	if ((byAlmNo >= 0x16)&&(byAlmNo <= 0x18))
	{
		tmpEvent.ERD.ERD3.dwSTime = pTimeRecord->dwSyStartTime[byPhase];
		tmpEvent.ERD.ERD3.dwETime = (TP_START == byType)?INVALID_VALUE:pTimeRecord->dwSyEndTime[byPhase];
	}
	else 
	{
		if ((byAlmNo >= 0x13)&&(byAlmNo <= 0x15))
		{
			tmpEvent.ERD.ERD3.dwSTime = pTimeRecord->dwSLStartTime[byPhase];
			tmpEvent.ERD.ERD3.dwETime = (TP_START == byType)?INVALID_VALUE:pTimeRecord->dwSLEndTime[byPhase];
		}
		else
		{
			tmpEvent.ERD.ERD3.dwSTime = pTimeRecord->dwDxStartTime[byPhase];
			tmpEvent.ERD.ERD3.dwETime = (TP_START == byType)?INVALID_VALUE:pTimeRecord->dwDxEndTime[byPhase];
		}
	}
	if((tmpEvent.byType>=0x04)&&(tmpEvent.byType<=0x09))
		byEventNo = tmpEvent.byType - 0x04;//0~5失压失流
	else//if((tmpEvent.byType>=0x0B)&&(tmpEvent.byType<=0x0D))
		byEventNo = tmpEvent.byType - 0x05;//6~8断相
	if(TP_START == byType)
	{
		for(byI=0;byI<4;byI++)
		{
			tmpEvent.ERD.ERD3.DD[byI] = INVALID_VALUE;
			mpReadCI(wMPNo,byI*5,&pTimeRecord->dwEventCIAdd[byAlmNo/3][byAlmNo%3][byI]);
		}
	}
	else
	{//交流采样
		for(byI=0;byI<4;byI++)
		{
//			tmpEvent.ERD.ERD3.DD[byI] = 0x00;
			if(mpReadCI(wMPNo,byI*5,&dwCI))
			{
				if(dwCI >= pTimeRecord->dwEventCIAdd[byAlmNo/3][byAlmNo%3][byI])
					tmpEvent.ERD.ERD3.DD[byI] = (DWORD)(dwCI - pTimeRecord->dwEventCIAdd[byAlmNo/3][byAlmNo%3][byI]);
				else
					tmpEvent.ERD.ERD3.DD[byI] = 0x00;
			}
			else
				tmpEvent.ERD.ERD3.DD[byI] = 0x00;
			}
		}
		if(TP_START == byType)
			csgWriteEvent(wMPNo,&tmpEvent);
		else
			csgWriteEventRecovery(tmpEvent.byType,&tmpEvent);
}

#define SY_TAG(phase)			((BYTE)((phase) + 0x16))											//失压
#define SY_TAG_R(phase)			((BYTE)((phase) + 0x04))											//失压			
#define SL_TAG(phase)			((BYTE)((phase) + 0x13))											//失流
#define SL_TAG_R(phase)			((BYTE)((phase) + 0x07))											//失流
#define DX_TAG(phase)			((BYTE)((phase) + 0x1d))											//断相
#define DX_TAG_R(phase)			((BYTE)((phase) + 0x0B))											//断相
#define CLFX_TAG(phase)			((BYTE)((phase) + 0x0d))											//潮流反向
#define SCALE_SECS				12																	//检测60/15		  
///////////////////////////////////////////////////////////////
//	函 数 名 : GetSySlStatus
//	函数功能 : 失压、失流状态查询
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2017年1月4日
//	返 回 值 : BYTE		bit0~bit5 ABC失压失流 1发生 0未发生
//	参数说明 : 
///////////////////////////////////////////////////////////////
BYTE GetSySlStatus(void)
{
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
BYTE byFlag=0,byI;
TMP *pMP=pGetMP(0);

	if(!IsACSupply())
		return 0;
#if(MTP_JC != MJC_NULL)
	if(pMP->byValid == 0)
		return 0;
	pMPStatus	= &p->mpData1[0].MPStatus;//交采默认为测量点0
	for(byI=0;byI<3;byI++)
	{
	#if(MTP_JC == MJC_33)
		if(byI == 1)
			continue;
	#endif
		if(pMPStatus->dwAlmFlag&(1<<(ALMNO_SY+byI)))
			byFlag |= (1<<byI);
		if(pMPStatus->dwAlmFlag&(1<<(ALMNO_ILOSE+byI)))
			byFlag |= (1<<(byI+3));
	}
#endif
	return byFlag;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpSySLDXDaemon
//	函数功能 : 失压、失流、断相判断
//	处理过程 : 
//	备    注 : 
//	作    者 : YBJ
//	时    间 : 2015年6月12日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				BYTE byPhase
///////////////////////////////////////////////////////////////																	//检测60/15		  
void mpSYSLDXDaemon(WORD wMPNo,BYTE byPhase)
{
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
TMPData1 *pMPData1;
TMPYC2 *pMPYC;
BYTE byI,byOffset_sy,byOffset_sl,byOffset_dx;
DWORD dwDwnSecs = 0,dwUpSecs = 0;
BYTE byOffset_clfx;			
WORD wStartV = 0,wStartI = 0 ,wResumeV = 0,wResumeI = 0,wV,wMaxV,wMaxI,wI,wJCNo=GetJCMPNo();
DWORD dwDD;
TSysCfg *pCfg=&gSysCfg;
WORD wNo=MP2PubDev(wMPNo);
TSySlDxTimeRecord *pTimeRecord;	
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
TSysCfg *pSysCfg=&gSysCfg;	
long nPow;
long nRatedV;
long nRateCur;
BYTE byII,byCT;
BOOL bTag = TRUE;
	
	if(!IsACSupply())
		return;

	GetRatedCurVol(wMPNo,&nRatedV,(DWORD *)&nRateCur);
	if((wNo >= MAX_MULTIMETER_NUM)
		||(NULLP == pCfgEx))
	{
		return;
	}
	if((pMP->byType == MP_SAMPLE)
		&&(byPhase == 1))
	{
#if(MTP_JC == MJC_33)
		return;
#endif
	}
	pTimeRecord = &p->mpDataEx2[wNo].timeRcord;
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	pMPData1	= &p->mpData1[wNo];
	pMPYC		= &p->mpData2[wNo].AI;
	dwDwnSecs	= pCfg->byDwn_Min*SCALE_SECS;
	dwUpSecs    = pCfg->byDwnRecv_Min*SCALE_SECS;
	if(pCfgEx != NULL)
	{	
		wResumeV	= (pCfgEx->wPer_VResume*nRatedV)/10000;
		wStartV		= (pCfgEx->wPer_VStart*nRatedV)/10000;
		wStartI		= (pCfgEx->wPer_Istart*nRateCur)/10000;	
		wResumeI	= (pCfgEx->wPer_IResume*nRateCur)/10000;
	}
	byOffset_sy	= (BYTE)(ALMNO_SY+byPhase);
	byOffset_sl = (BYTE)(ALMNO_ILOSE+byPhase);
	byOffset_dx = (BYTE)(ALMNO_DX+byPhase);
	
	if(!(pMPYC->dwFlagValid&(1<<byPhase))
		||!(pMPYC->dwFlagValid&(1<<(byPhase+3)))
		||!(pMPYC->dwFlagValid&(1<<(byPhase+9))))
	{
		return;
	}

	//当前测量点当前相电流值
	wI		= (WORD)abs(pMPYC->YC[byPhase+3]);
	wV		= (WORD)pMPYC->YC[byPhase];
	wMaxV	= (WORD)pMPYC->YC[0];
	wMaxV	= (WORD)max(wMaxV,pMPYC->YC[1]);
	wMaxV	= (WORD)max(wMaxV,pMPYC->YC[2]);
	DEFAULT_VALUE(wResumeV,(nRatedV*85)/100);			//85%
	DEFAULT_VALUE(wStartV,(nRatedV*78)/100);			//78%	
	DEFAULT_VALUE(wStartI,(nRateCur*5)/1000);					//0.5%	
	DEFAULT_VALUE(wResumeI,(nRateCur*50)/1000);					//5%

	if(pMPStatus->dwAlmFlag & (1<<byOffset_dx))
	{//断相中
		if(wJCNo == wMPNo)
		{
			pMPData1->AIDaySta.Other[4+byPhase]++;							//断相日累计时间
			pMPData1->AIMonSta.Other[4+byPhase]++;							//断相月累计时间
		}
		if((wV >= wResumeV)
			&&(wI >= wResumeI))
		{//断相恢复
			if (0 == pTimeRecord->dwDxEndTime[byPhase])
			{
				pTimeRecord->dwDxEndTime[byPhase] = indw(MREG_Y2KSECS);
			}
			
			if(pMPStatus->AlmPara[byOffset_dx] >= DEFAULT_VAL(dwUpSecs,3*SCALE_SECS))				
			{//断相恢复告警
				pMPStatus->dwAlmFlag &= ~(1<<byOffset_dx);
				pMPStatus->AlmPara[byOffset_dx]	= 0;
				mpCSGWriteAlmARD2(wMPNo,DX_TAG(byPhase),indw(MREG_Y2KSECS),0x00);
				if (wJCNo == wMPNo)
				{
					if(pMPData1->AIDaySta.Other[4+byPhase] > DEFAULT_VAL(dwUpSecs,3*SCALE_SECS))
						pMPData1->AIDaySta.Other[4+byPhase] -= DEFAULT_VAL(dwUpSecs,3*SCALE_SECS);
					if(pMPData1->AIMonSta.Other[4+byPhase] > DEFAULT_VAL(dwUpSecs,3*SCALE_SECS))
						pMPData1->AIMonSta.Other[4+byPhase] -= DEFAULT_VAL(dwUpSecs,3*SCALE_SECS);		

					mpCSGWriteERD3byAlm(wMPNo,DX_TAG(byPhase),indw(MREG_Y2KSECS),byPhase,TP_RESUME);
				}
				pTimeRecord->dwDxEndTime[byPhase] = 0;
			}
			else
				pMPStatus->AlmPara[byOffset_dx]++;							//当前断相累计恢复时间
		}
		else
		{
			pMPStatus->AlmPara[byOffset_dx]	= 0;
			pTimeRecord->dwDxEndTime[byPhase] = 0;
		}
	}
	else
	{//断相检测中
		if((wV < wStartV)
			&&(wI < wStartI)
			&&(CSGAlmIsCheck(DX_TAG(byPhase))
			||CSGEventIsRec(DX_TAG_R(byPhase)))
			&&((pMPYC->YC[0]!=0)	
			||(pMPYC->YC[1]!=0)
			||(pMPYC->YC[2]!=0))
			&&((pMPYC->YC[3]!=0)
			||(pMPYC->YC[4]!=0)
			||(pMPYC->YC[5]!=0)))
		{
			if (0 == pTimeRecord->dwDxStartTime[byPhase])
			{
				pTimeRecord->dwDxStartTime[byPhase] = indw(MREG_Y2KSECS);
			}
#if(CSG_ALM_DEBUG)
		//.	Trace("断相中：累计T:%d,越限T:%d,当前电压:%d",pMPStatus->AlmPara[byOffset_dx],dwDwnSecs,wV);
#endif
			if(pMPStatus->AlmPara[byOffset_dx] >= DEFAULT_VAL(dwDwnSecs,3*SCALE_SECS))//
			{//断相开始告警
				pMPStatus->dwAlmFlag |= (1<<byOffset_dx);							
				pMPStatus->AlmPara[byOffset_dx]	= 0;
				mpCSGWriteAlmARD2(wMPNo,DX_TAG(byPhase),indw(MREG_Y2KSECS),0x01);
				if (wJCNo == wMPNo)
				{
					mpCSGWriteERD3byAlm(wMPNo,DX_TAG(byPhase),indw(MREG_Y2KSECS),byPhase,TP_START);
					pMPData1->AIDaySta.Other[byPhase+1]++;							//断相次数+1
					pMPData1->AIMonSta.Other[byPhase+1]++;							//断相次数+1
					pMPData1->AIDaySta.Other[0]++;									//断相次数+1
					pMPData1->AIMonSta.Other[0]++;									//断相次数+1
					pMPData1->AIDaySta.Other[4+byPhase]	+= DEFAULT_VAL(dwDwnSecs,3*SCALE_SECS);	//断相日累计时间
					pMPData1->AIMonSta.Other[4+byPhase]	+= DEFAULT_VAL(dwDwnSecs,3*SCALE_SECS);	//断相月累计时间
				}

			}
			else
				pMPStatus->AlmPara[byOffset_dx]++;										//当前断相时间
		}
		else
		{
			pMPStatus->AlmPara[byOffset_dx]	= 0;
			pTimeRecord->dwDxStartTime[byPhase] = 0;
		}
	}
#if(MT_MODULE != MT_DF6203_JZQ)
	byI = byPhase;
		byCT = ReadCTCheckStatus(byI);
		if((byCT==0x01)||(byCT==0x02)||(byCT==0x04))
		{//是否是开路或短路
			return;
		}
#endif
	if(pMPStatus->dwAlmFlag & (1<<byOffset_sy))
	{//失压中
		if(wJCNo == wMPNo)
		{
			pMPData1->AIDaySta.Other[16+byPhase]++;							//失压日累计时间
			pMPData1->AIMonSta.Other[16+byPhase]++;							//失压月累计时间
			for(byI=0;byI<4;byI++)											
			{//计算失压累计电度
				if(pMPData1->OldSyDD[byI] > pMPData1->RCIXL.CI[byI*5])
					dwDD	= 0;
				else
					dwDD	= pMPData1->RCIXL.CI[byI*5]-pMPData1->OldSyDD[byI];
				pMPData1->AIDaySta.Other[19+byI]	+= dwDD;
				pMPData1->AIMonSta.Other[19+byI]	+= dwDD;
			}
		}
		if((wV >= wResumeV)
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
			&&(wI >= wResumeI)
#else
			&&(wI >= wStartI)
#endif
			)
		{//失压恢复
			if (0 == pTimeRecord->dwSyEndTime[byPhase])
			{
				pTimeRecord->dwSyEndTime[byPhase] = indw(MREG_Y2KSECS);
			}
									//当前失压恢复累计时间
			if(pMPStatus->AlmPara[byOffset_sy] >= DEFAULT_VAL(dwUpSecs,SCALE_SECS))				
			{//失压恢复告警
				mpCSGWriteAlmARD2(wMPNo,SY_TAG(byPhase),indw(MREG_Y2KSECS),0x00);
				if (wJCNo == wMPNo)
				{
					if(pMPData1->AIDaySta.Other[16+byPhase] > DEFAULT_VAL(dwUpSecs,SCALE_SECS))
						pMPData1->AIDaySta.Other[16+byPhase]	-= DEFAULT_VAL(dwUpSecs,SCALE_SECS);
					if(pMPData1->AIMonSta.Other[16+byPhase] > DEFAULT_VAL(dwUpSecs,SCALE_SECS))
						pMPData1->AIMonSta.Other[16+byPhase]	-= DEFAULT_VAL(dwUpSecs,SCALE_SECS);

					mpCSGWriteERD3byAlm(wMPNo,SY_TAG(byPhase),indw(MREG_Y2KSECS),byPhase,TP_RESUME);
					if ((pMPStatus->dwAlmFlag & (1 << (ALMNO_SY + 0 )))
						&&(pMPStatus->dwAlmFlag & (1 << (ALMNO_SY + 1 )))
						&&(pMPStatus->dwAlmFlag & (1 << (ALMNO_SY + 2 )))
						)
					{//全失压恢复，感觉这里有点问题，是恢复一项就算全失压恢复吗。
						mpCSGWriteAlmARD2(wMPNo,SY_TAG(4),indw(MREG_Y2KSECS),0x00);
					}
				}
				pMPStatus->AlmPara[byOffset_sy]	= 0;
				pTimeRecord->dwSyEndTime[byPhase] = 0;
				pMPStatus->dwAlmFlag &= ~(1<<byOffset_sy);
			}
			else
			 	pMPStatus->AlmPara[byOffset_sy]++;
		}
		else
		{
			pMPStatus->AlmPara[byOffset_sy]	= 0;
			pTimeRecord->dwSyEndTime[byPhase] = 0;
		}
	}
	else
	{//失压检测中
		if((wV < wStartV)
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
			&&(wI >= wResumeI)
#else
			&&(wI >= wStartI)
#endif
			&&(CSGAlmIsCheck(SY_TAG(byPhase))
				||CSGEventIsRec(SY_TAG_R(byPhase))))
		{
			if (0 == pTimeRecord->dwSyStartTime[byPhase])
			{
				pTimeRecord->dwSyStartTime[byPhase] = indw(MREG_Y2KSECS);
			}
#if(CSG_ALM_DEBUG)
			//.	Trace("失压中：累计T:%d,越限T:%d,当前电压:%d",pMPStatus->AlmPara[byOffset_sy],dwDwnSecs,wV);
#endif
			if(pMPStatus->AlmPara[byOffset_sy] >= DEFAULT_VAL(dwDwnSecs,SCALE_SECS))
			{//失压开始告警
				for(byI=0;byI<4;byI++)
				{//计算失压累计电度
					pMPData1->OldSyDD[byI]	= pMPData1->RCIXL.CI[byI*5];
				}
				pMPStatus->dwAlmFlag |= (1<<byOffset_sy);							
				pMPStatus->AlmPara[byOffset_sy]	= 0;
				mpCSGWriteAlmARD2(wMPNo,SY_TAG(byPhase),indw(MREG_Y2KSECS),0x01);
				if (wJCNo == wMPNo)
				{
					pMPData1->AIDaySta.Other[16+byPhase]	+= DEFAULT_VAL(dwDwnSecs,SCALE_SECS);
					pMPData1->AIMonSta.Other[16+byPhase]	+= DEFAULT_VAL(dwDwnSecs,SCALE_SECS);
					mpCSGWriteERD3byAlm(wMPNo,SY_TAG(byPhase),indw(MREG_Y2KSECS),byPhase,TP_START);
					if ((pMPStatus->dwAlmFlag & (1 << (ALMNO_SY + 0 )))
						&&(pMPStatus->dwAlmFlag & (1 << (ALMNO_SY + 1 )))
						&&(pMPStatus->dwAlmFlag & (1 << (ALMNO_SY + 2 ))))
					{//全失压
						mpCSGWriteAlmARD2(wMPNo,SY_TAG(4),indw(MREG_Y2KSECS),0x01);
					}

					pMPData1->AIDaySta.Other[46+byPhase+30]++;
					pMPData1->AIMonSta.Other[46+byPhase+30]++;
					pMPData1->AIDaySta.Other[45+30]++;
					pMPData1->AIMonSta.Other[45+30]++;
#if(CSG_ALM_DEBUG)
				//.	Trace("%d相失压累计次数%d,",byPhase,pMPData1->AIDaySta.Other[46+byPhase+30]);
#endif
				}
			}
			else
				pMPStatus->AlmPara[byOffset_sy]++;										//当前失压时间
		}
		else
		{
			pMPStatus->AlmPara[byOffset_sy]	= 0;
			pTimeRecord->dwSyStartTime[byPhase] = 0;
		}
	}
	
	if(pMPStatus->dwAlmFlag & (1<<byOffset_sl))
	{//失流中
		if(wJCNo == wMPNo)
		{
			pMPData1->AIDaySta.Other[23+byPhase]++;							//失流日累计时间
			pMPData1->AIMonSta.Other[23+byPhase]++;							//失流月累计时间
			for(byI=0;byI<4;byI++)											
			{//计算失流累计电度
				if(pMPData1->OldSlDD[byI] > pMPData1->RCIXL.CI[byI*5])
					dwDD	= 0;
				else
					dwDD	= pMPData1->RCIXL.CI[byI*5]-pMPData1->OldSlDD[byI];
				pMPData1->AIDaySta.Other[26+byI]	+= dwDD;
				pMPData1->AIMonSta.Other[26+byI]	+= dwDD;
			}
		}
		if((wI >= wResumeI)
			&&(wMaxV >= wResumeV))
		{//失流恢复
			if (0 == pTimeRecord->dwSLEndTime[byPhase])
			{
				pTimeRecord->dwSLEndTime[byPhase] = indw(MREG_Y2KSECS);
			}
	
			if(pMPStatus->AlmPara[byOffset_sl] >= DEFAULT_VAL(dwUpSecs,SCALE_SECS))				
			{//失流恢复告警
				pMPStatus->dwAlmFlag &= ~(1<<byOffset_sl);
				pMPStatus->AlmPara[byOffset_sl]	= 0;
				mpCSGWriteAlmARD2(wMPNo,SL_TAG(byPhase),indw(MREG_Y2KSECS),0x00);
				if (wJCNo == wMPNo)
				{
					if(pMPData1->AIDaySta.Other[23+byPhase] > DEFAULT_VAL(dwUpSecs,SCALE_SECS))
						pMPData1->AIDaySta.Other[23+byPhase]	-= DEFAULT_VAL(dwUpSecs,SCALE_SECS);
					if(pMPData1->AIMonSta.Other[23+byPhase] > DEFAULT_VAL(dwUpSecs,SCALE_SECS))
						pMPData1->AIMonSta.Other[23+byPhase]	-= DEFAULT_VAL(dwUpSecs,SCALE_SECS);
					mpCSGWriteERD3byAlm(wMPNo,SL_TAG(byPhase),indw(MREG_Y2KSECS),byPhase,TP_RESUME);

				}
				pTimeRecord->dwSLEndTime[byPhase] = 0;
			}
			else
				pMPStatus->AlmPara[byOffset_sl]++;							//当前失流恢复累计时间
		}
		else
		{
			pMPStatus->AlmPara[byOffset_sl]	= 0;
			pTimeRecord->dwSLEndTime[byPhase] = 0;
		}
	}
	else
	{//失流检测中
		BYTE byCnt = 0;
		for (byII = 0 ; byII < 3; byII++)
		{
			if(byII != byPhase)
			{//非当前相电流
				if(pMPYC->YC[3+byII] < wStartI)
					byCnt++;
				wMaxI = max(wMaxI,(WORD)pMPYC->YC[3+byII]);
				if(byCnt >= 2)
				{
					bTag = FALSE;
					break;
				}
				bTag = TRUE;
			}
		}
		if(bTag&&(wMaxV >= wResumeV)
			&&(wI < wStartI)
			&&(wMaxI > wResumeI)//其他相大于返回电流
			&&(CSGAlmIsCheck(SL_TAG(byPhase))
				||CSGEventIsRec(SL_TAG_R(byPhase))))
		{
			if (0 == pTimeRecord->dwSLStartTime[byPhase])
			{
				pTimeRecord->dwSLStartTime[byPhase] = indw(MREG_Y2KSECS);
			}
			if(pMPStatus->AlmPara[byOffset_sl] >= DEFAULT_VAL(dwDwnSecs,SCALE_SECS))
			{//失流开始告警
				pMPStatus->dwAlmFlag |= (1<<byOffset_sl);							
				pMPStatus->AlmPara[byOffset_sl]	= 0;
				mpCSGWriteAlmARD2(wMPNo,SL_TAG(byPhase),pTimeRecord->dwSLStartTime[byPhase],0x01);
				if (wJCNo == wMPNo)
				{
					pMPData1->AIDaySta.Other[23+byPhase]	+= DEFAULT_VAL(dwDwnSecs,SCALE_SECS);
					pMPData1->AIMonSta.Other[23+byPhase]	+= DEFAULT_VAL(dwDwnSecs,SCALE_SECS);
					mpCSGWriteERD3byAlm(wMPNo,SL_TAG(byPhase),indw(MREG_Y2KSECS),byPhase,TP_START);
					pMPData1->AIDaySta.Other[51+byPhase+30]++;
					pMPData1->AIMonSta.Other[51+byPhase+30]++;
					pMPData1->AIDaySta.Other[50+30]++;
					pMPData1->AIMonSta.Other[50+30]++;
#if(CSG_ALM_DEBUG)
					//.Trace("%d相失压累计次数%d,",byPhase,pMPData1->AIDaySta.Other[51+byPhase+30]);
#endif
				}
			}
			else
				pMPStatus->AlmPara[byOffset_sl]++;										//当前失流时间
		}
		else
		{
			pMPStatus->AlmPara[byOffset_sl]	= 0;
			pTimeRecord->dwSLStartTime[byPhase] = 0;
		}
	}
	
#if((CSG_PROVINCE == _CGS_GUANGXI_)||(CSG_PROVINCE == _CGS_GUANGDONG_))
	//潮流反向，广西实际就是电流反极性
	nPow = pMPYC->YC[7+byPhase];
	byOffset_clfx = (BYTE)(20+byPhase);
	dwUpSecs = pCfg->byRevPolar_Min;
	dwDwnSecs = pCfg->byRevPolarRecv_Min;
	DEFAULT_VALUE(dwUpSecs,15*SCALE_SECS);
	DEFAULT_VALUE(dwDwnSecs,15*SCALE_SECS);
	if((wI >= wResumeI)
		&&(wV > wResumeV)
		&&CSGAlmIsCheck(CLFX_TAG(byPhase)))
	{
		if(pMPStatus->dwAlmFlagEx & (1<<byOffset_clfx))
		{//潮流反向中
			if( nPow> 0)
			{//潮流反向恢复
				if(pMPStatus->AlmPara[byOffset_clfx] >= dwDwnSecs)
				{
					pMPStatus->dwAlmFlagEx  &= ~(1<<byOffset_clfx);
					mpCSGWriteAlmARD2(wMPNo,CLFX_TAG(byPhase),indw(MREG_Y2KSECS),0x00);
					pMPStatus->AlmPara[byOffset_clfx] = 0;
				}
				else
					pMPStatus->AlmPara[byOffset_clfx]++;
			}
			else
				pMPStatus->AlmPara[byOffset_clfx] = 0;
		}
		else
		{//潮流反向检测
			if(nPow < 0)
			{		
				if(pMPStatus->AlmPara[byOffset_clfx] >= dwUpSecs)
				{
					pMPStatus->dwAlmFlagEx |= (1<<byOffset_clfx);							
					mpCSGWriteAlmARD2(wMPNo,CLFX_TAG(byPhase),indw(MREG_Y2KSECS),0x01);
					pMPStatus->AlmPara[byOffset_clfx] = 0;
				}
				else
					pMPStatus->AlmPara[byOffset_clfx]++;
			}
			else
				pMPStatus->AlmPara[byOffset_clfx] = 0;
		}
	}
#endif

}
extern void mpCSGWriteAlmARD14(WORD wMPNo,BYTE byAlmNo,DWORD dwTime,BYTE byStatus);
//新添加2015.12.17


void mpSysXBOverLoad(WORD wMPNo,BYTE byPhase)
{
TMPSData *p=gMPSData;
TMPYC2 *pMPAI;
TSingMPYC2 *pSingMPAI;
TMPStatus *pMPStatus;
WORD wNo=MP2PubDev(wMPNo);	
TSysCfg *pCfg=&gSysCfg;
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byHappenMins;
BYTE byRecvMins;
WORD wVDistort;
WORD wIDistort;
WORD wVDistortOff;
WORD wIDistortOff;
WORD wResumeV = 0,wResumeI = 0;
WORD wCurV,wCurI = 0;
long nVTHD;
long nITHD;
long nRatedV;
long nRateCur;

	GetRatedCurVol(wMPNo,&nRatedV,(DWORD *)&nRateCur);
	if(pCfgEx != NULL)
	{
		wVDistort		= pCfgEx->wPer_Vdistort;		//I畸变发生值
		wIDistort		= pCfgEx->wPer_Idistort;		//I畸变恢复值
		wVDistortOff	= pCfgEx->wPer_VdistortOff;		//V畸变发生值
		wIDistortOff   = pCfgEx->wPer_IdistortOff;		//V畸变恢复值
	}
	byHappenMins = pCfg->byUp_Min;
	byRecvMins = pCfg->byUpRecv_Min;
	DEFAULT_VALUE(wVDistort,500);						//畸变默认值%5
	DEFAULT_VALUE(wVDistortOff,300);
	DEFAULT_VALUE(wIDistort,500);						//恢复默认值3%
	DEFAULT_VALUE(wIDistortOff,300);

	DEFAULT_VALUE(wResumeV,STD_VOL*85);			//85%
	DEFAULT_VALUE(wResumeI,250);			//5%
	DEFAULT_VALUE(byHappenMins,15);
	DEFAULT_VALUE(byRecvMins,15);			

	if(wNo < MAX_MULTIMETER_NUM)
	{//公变用户

		pMPAI	= &p->mpData2[wNo].AI;
		nVTHD = pMPAI   -> XB[byPhase];		//电压畸变变
		nITHD = pMPAI   -> XB[byPhase+3];	//电流畸变率
		pMPStatus	= &p->mpData1[wNo].MPStatus;
		if(pMPAI->YC[byPhase+3] < 0)
		{
			wCurI	= (WORD)(0-pMPAI->YC[byPhase+3]);
		}
		else
		{
			wCurI = (WORD)pMPAI->YC[byPhase+3];
		}
		wCurV = (WORD)pMPAI->YC[byPhase];
		if((wCurV >= ((nRatedV*70)/100) )
			&&(wCurV <= ((nRatedV*130)/100)))
		{//技术条件
			if(pMPStatus->dwAlmFlagEx & XBOVERVTAG(byPhase))
			{//状态已经发生
				if (nVTHD <= (long)wVDistortOff )
				{//畸变率小于恢复值
					pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)]++;
					if(pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)] >= byRecvMins)
					{//恢复时间到
						pMPStatus->dwAlmFlagEx &= ~ XBOVERVTAG(byPhase);
						mpCSGWriteAlmARD14(wMPNo,(BYTE)(0x20+byPhase),indw(MREG_Y2KSECS),0);
						pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)] = 0;
					}

				}
				else
				{
					pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)] = 0;
				}
			}
			else
			{//检测状态
				if (nVTHD > (long)wVDistort )
				{
					pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)]++;
#if(CSG_ALM_DEBUG)
					Trace("V畸变越：累计T:%d,越限T:%d,当前畸变:%d",pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)],byHappenMins,nVTHD);
#endif				
					
					if(pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)] >= byHappenMins)
					{
						pMPStatus->dwAlmFlagEx |= XBOVERVTAG(byPhase);
						mpCSGWriteAlmARD14(wMPNo,(BYTE)(0x20+byPhase),indw(MREG_Y2KSECS),1);
						pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)] = 0;
					}		
				}
				else
				{
					pMPStatus->AlmParaEx[XBVOVELOD_INDEX(byPhase)] = 0;
				}
				
			}
		}
		wCurI+= abs(pMPAI->YC[3]);
		wCurI+= abs(pMPAI->YC[4]);
		wCurI+= abs(pMPAI->YC[5]);
		wCurI = wCurI/3;
		if(wCurI < (20*nRateCur)/100)
		{//平均值大于平均20%的额定电流才判断
			return;
		}
		//电流
		if(pMPStatus->dwAlmFlagEx & XBOVERITAG(byPhase))
		{//状态已经发生
			if (nITHD <= (long)wIDistortOff )
			{
				pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)]++;
				if(pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)] >= byRecvMins)
				{//恢复时间到
					pMPStatus->dwAlmFlagEx &= ~ XBOVERITAG(byPhase);
					mpCSGWriteAlmARD14(wMPNo,(BYTE)(0x23+byPhase),indw(MREG_Y2KSECS),0);
					pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)] = 0;
				}

			}
			else
			{
				pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)] = 0;		
			}
		}
		else
		{//检测状态
			if (nITHD > (long)wIDistort )
			{
				pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)]++;
#if(CSG_ALM_DEBUG)
				Trace("C畸变越：累计T:%d,越限T:%d,当前畸变:%d",pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)],
																byHappenMins,nITHD);
#endif

				if(pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)] >= byHappenMins )
				{//发生时间到
					pMPStatus->dwAlmFlagEx |= XBOVERITAG(byPhase);
					mpCSGWriteAlmARD14(wMPNo,(BYTE)(0x23+byPhase),indw(MREG_Y2KSECS),1);
					pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)] = 0;
				}
					
			}
			else
			{
				pMPStatus->AlmParaEx[XBIOVELOD_INDEX(byPhase)] = 0;
			}
		}
	}
}
//过压过流告警判断
#define GY_TAG(phase)			((BYTE)((phase) + 0x1A))											//过压		
#define GL_TAG(phase)			((BYTE)((phase) + 0x10))											//过流
void mpUIOverLoadJuger(WORD wMPNo, BYTE byPhase)
{
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
TMPData1 *pMPData1;
TMPYC2 *pMPYC;
BYTE byI,byOffset_ov,byOffset_ol,byDwnMins = 0,byUpMins = 0;			
WORD wStartV = 0,wStartI = 0,wResumeV = 0,wResumeI = 0,wV,wI;
TSysCfg *pCfg=&gSysCfg;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
TSysCfg *pSysCfg=&gSysCfg;
long nRatedV;
long nRateCur;

	GetRatedCurVol(wMPNo,&nRatedV,(DWORD *)&nRateCur);
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
	{
		return;
	}
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	pMPData1	= &p->mpData1[wNo];
	pMPYC		= &p->mpData2[wNo].AI;
	byDwnMins	= pCfg->byUp_Min;
	byUpMins    = pCfg->byUpRecv_Min;
	if(pCfgEx != NULL)
	{
		wStartV		= (pCfgEx->wV_MaxHg*nRatedV)/100;
		wStartI		= (pCfgEx->wPer_IExLoad*nRateCur)/100;
		wResumeV    = (pCfgEx->wV_MinHg*nRatedV)/100;
		wResumeI    = (pCfgEx->wPer_IExLoadOff*nRateCur)/100;
	}
	byOffset_ov	= (BYTE)(ALMNO_GV+byPhase);
	byOffset_ol = (BYTE)(ALMNO_GL+byPhase);
	
	//当前测量点当前相电流值
	if(pMPYC->YC[byPhase+3] < 0)
	{
		wI	= (WORD)(0-pMPYC->YC[byPhase+3]);
	}
	else
	{
		wI	= (WORD)pMPYC->YC[byPhase+3];
	}
	
	//当前测量点电压值
	wV		= (WORD)pMPYC->YC[byPhase];

	DEFAULT_VALUE(byDwnMins,15);						
	DEFAULT_VALUE(byUpMins,15);		
	DEFAULT_VALUE(wResumeV,(nRatedV/100)*93);			//93%
	DEFAULT_VALUE(wStartV,(nRatedV/100)*107);			//107%
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
	DEFAULT_VALUE(wStartI,6500);			//130%	
	DEFAULT_VALUE(wResumeI,5000);			//100%
#else if(CSG_PROVINCE == _CGS_GUANGXI_)
	DEFAULT_VALUE(wStartI,(nRateCur/100)*130);			//130%	
	DEFAULT_VALUE(wResumeI,(nRateCur/100)*100);			//100%
#endif
	if(pMPStatus->dwAlmFlag & (1<<byOffset_ov))
	{//过压中
		if((wV >= wResumeV)
			&&(wV < wStartV))
		{//过压恢复
			pMPStatus->AlmPara[byOffset_ov]++;							//当前过压恢复累计时间
			if(pMPStatus->AlmPara[byOffset_ov] >= byDwnMins)				
			{//过压恢复告警
				mpCSGWriteAlmARD2(wMPNo,GY_TAG(byPhase),indw(MREG_Y2KSECS),0x00);
				pMPStatus->AlmPara[byOffset_ov]	= 0;
				pMPStatus->dwAlmFlag &= ~(1<<byOffset_ov);
			}
		}
		else
		{
			pMPStatus->AlmPara[byOffset_ov]	= 0;
		}
	}
	else
	{//过压检测中
		if((wV> wStartV)
			&&CSGAlmIsCheck(GY_TAG(byPhase)))
		{
			pMPStatus->AlmPara[byOffset_ov]++;										//当前过压时间
			if(pMPStatus->AlmPara[byOffset_ov] >= byUpMins)
			{//过压开始告警				
				pMPStatus->dwAlmFlag |= (1<<byOffset_ov);							
				pMPStatus->AlmPara[byOffset_ov]	= 0;
				mpCSGWriteAlmARD2(wMPNo,GY_TAG(byPhase),indw(MREG_Y2KSECS),0x01);
			}
		}
		else
		{
			pMPStatus->AlmPara[byOffset_ov]	= 0;
		}
	}

	if(pMPStatus->dwAlmFlag & (1<<byOffset_ol))
	{//过流中
		if(wI <= wResumeI)
		{//过流恢复
			pMPStatus->AlmPara[byOffset_ol]++;							//当前过流恢复累计时间
			if(pMPStatus->AlmPara[byOffset_ol] >= byDwnMins)				
			{//过流恢复告警
				mpCSGWriteAlmARD2(wMPNo,GL_TAG(byPhase),indw(MREG_Y2KSECS),0x00);
				pMPStatus->AlmPara[byOffset_ol]	= 0;
				pMPStatus->dwAlmFlag &= ~(1<<byOffset_ol);
			}
		}
		else
		{
			pMPStatus->AlmPara[byOffset_ol]	= 0;
		}
	}
	else
	{//过流检测中
		if((wI > wStartI)
			&&CSGAlmIsCheck(GL_TAG(byPhase)))
		{
			pMPStatus->AlmPara[byOffset_ol]++;										//当前过流时间
			if(pMPStatus->AlmPara[byOffset_ol] >= byUpMins)
			{//过流开始告警				
				pMPStatus->dwAlmFlag |= (1<<byOffset_ol);							
				pMPStatus->AlmPara[byOffset_ol]	= 0;
				mpCSGWriteAlmARD2(wMPNo,GL_TAG(byPhase),indw(MREG_Y2KSECS),0x01);
			}
		}
		else
		{
			pMPStatus->AlmPara[byOffset_ol]	= 0;
		}
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpSyDaemon
//	函数功能 : 失压判断
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				BYTE byPhase
///////////////////////////////////////////////////////////////
void mpSyDaemon(WORD wMPNo,BYTE byPhase)
{
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpDxDaemon
//	函数功能 : 断相判断
//	处理过程 : 
//	备    注 : (交流采样本身的断相在电表模块处处理)
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				BYTE byPhase
///////////////////////////////////////////////////////////////
void mpDxDaemon(WORD wMPNo,BYTE byPhase)
{
}


///////////////////////////////////////////////////////////////
//	函 数 名 : mpErrPhaseDaemon
//	函数功能 : 测量点电压逆相序
//	处理过程 : 
//	备    注 : 
//	作    者 : YBJ
//	时    间 : 2015年8月12日
//	返 回 值 : void
//	参数说明 : BYTE wMPNo
///////////////////////////////////////////////////////////////
static BOOL NPhaseSort(long nP1,long nP2,long nP3)
{//相序
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
	if(((0 <= nP1) && (nP1 < 500))
		&&(( 11500 < nP2) && (nP2 < 12500))
		   &&(( 23500 < nP3) && (nP3< 24500)))
#else
	if(((0 <= nP1) && (nP1 < 500))
		  &&(( 23500 < nP2) && (nP2 < 24500 ))
		   &&((11500< nP3) && (nP3  < 12500 )))
#endif  
	{
		return TRUE;
	}
	return FALSE;
}
void mpErrPhaseDaemon(WORD wMPNo)
{//逆相序告警
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPYC2 *pMPYC;
TMPStatus *pMPStatus;
BYTE byStatus = 0,byTmp=1;
WORD wNo=MP2PubDev(wMPNo);
TSysCfg *pSysCfg=&gSysCfg;
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
static BYTE byOldMin=0;
long nPa,nPb,nPc;

	if(byOldMin == gSysTime.Min)
		return;
	byOldMin = gSysTime.Min;
	if(wMPNo != 0)//只有交流采样判断逆相序
		return;
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2		= &p->mpData2[wNo];
	pMPYC		= &pData2->AI;
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	nPa = pMPYC->YC[19];
	nPb = pMPYC->YC[20];
	nPc = pMPYC->YC[21];
	if(NPhaseSort(nPa,nPb,nPc))
	{
		byStatus &= (BYTE)(~BIT0); 
	}
	if(NPhaseSort(nPc,nPb,nPa)					//A相超C相
		||NPhaseSort(nPb,nPa,nPc)				//B相超A相
		||NPhaseSort(nPa,nPc,nPb))				//C相超B相
	{
		byStatus |= BIT0;
	}
	if(pMPStatus->dwAlmFlag & BIT8)
	{
		byTmp	= pSysCfg->byVErrSeqRecv_Min+1;
		DEFAULT_VALUE(byTmp,15);
		if((byStatus & BIT0) == 0)
			pMPStatus->AlmPara[ALMNO_ERRPHASE]++;
		else
			pMPStatus->AlmPara[ALMNO_ERRPHASE]	= 0;
		if(pMPStatus->AlmPara[ALMNO_ERRPHASE] >= byTmp)
		{//逆相序恢复
			pMPStatus->dwAlmFlag &= ~BIT8;
			mpCSGWriteAlmARD2(0,3,indw(MREG_Y2KSECS),0);
		}
	}
	else if(byStatus & BIT0)
	{//逆相序
		byTmp	= pSysCfg->byVErrSeq_Min+1;
		DEFAULT_VALUE(byTmp,15);
		pMPStatus->AlmPara[ALMNO_ERRPHASE]++;
		if(pMPStatus->AlmPara[ALMNO_ERRPHASE] >= byTmp)
		{//逆相序发生
			pMPStatus->dwAlmFlag |= BIT8;
			mpCSGWriteAlmARD2(0,3,indw(MREG_Y2KSECS),1);
		}
	}	
	else
		pMPStatus->AlmPara[ALMNO_ERRPHASE]	= 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpIUnbalDaemon
//	函数功能 : 电流不平衡度判断
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void mpIUnbalDaemon(WORD wMPNo)
{//电流不平衡告警
TMPSData *p=gMPSData;
TMPData1 *pData1=NULLP;
TMPData2 *pData2=NULLP;
TMPStatus *pMPStatus=NULLP;
DWORD dwAlm;
WORD wPer_Max;
BYTE byTmp=1;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
TSysCfg *pSysCfg=&gSysCfg;
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	wPer_Max = sys_GetIUnbal();
	if(wPer_Max == 0xEEEE)
		return;
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_IUNBAL))
	{//电流不平衡ing		
		dwAlm = pCfgEx->wPer_IUnbalOff;
		if(dwAlm == 0)
		{
			if((MTP_JC == MJC_34_220) || (MTP_JC == MJC_34_57))
				dwAlm	= 4000;
			else if(MTP_JC == MJC_33)
				dwAlm  = 2500;
		}
		if(wPer_Max < dwAlm)
		{
			pMPStatus->AlmPara[ALMNO_IUNBAL]++;
			byTmp = pSysCfg->byUpRecv_Min;
			DEFAULT_VALUE(byTmp,15);
			if(pMPStatus->AlmPara[ALMNO_IUNBAL] >= byTmp)
			{//告警恢复
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_IUNBAL);
				pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
				mpCSGWriteAlmARD2(PubDev2MP(wNo),0x04,indw(MREG_Y2KSECS),0);
			}
		}
		else
		{
			pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
		}
	}
	else 
	{//电流不平衡检测ing
		dwAlm = pCfgEx->wPer_IUnbalOn;
		if(dwAlm == 0)
		{
			if((MTP_JC == MJC_34_220) || (MTP_JC == MJC_34_57))
				dwAlm	= 5000;
			else if(MTP_JC == MJC_33)
				dwAlm  = 3000;
		}
		if(wPer_Max >= dwAlm)
		{
			pMPStatus->AlmPara[ALMNO_IUNBAL]++;
			byTmp = pSysCfg->byUp_Min;
			DEFAULT_VALUE(byTmp,15);
			if(pMPStatus->AlmPara[ALMNO_IUNBAL] >= byTmp)
			{//告警发生
				pMPStatus->dwAlmFlag	|= (1<<ALMNO_IUNBAL);
				pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
				mpCSGWriteAlmARD2(PubDev2MP(wNo),0x04,indw(MREG_Y2KSECS),1);
			}
		}
		else
			pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpVUnbalDaemon
//	函数功能 : 电压不平衡告警
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : BYTE wMPNo
///////////////////////////////////////////////////////////////
void mpVUnbalDaemon(WORD wMPNo)
{//电压不平衡告警
TMPSData *p=gMPSData;
TMPData1 *pData1=NULLP;
TMPData2 *pData2=NULLP;
TMPStatus *pMPStatus=NULLP;
DWORD dwAlm;
WORD wPer_Max;
BYTE byTmp=1;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
TSysCfg *pSysCfg=&gSysCfg;
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	wPer_Max = sys_GetUUnbal();
	if(wPer_Max == 0xEEEE)
		return;
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_VUNBAL))
	{//电压不平衡ing		
		dwAlm = pCfgEx->wPer_VUnbalOff;
		if(dwAlm == 0)
			dwAlm	= 200;
		if(wPer_Max < dwAlm)
		{
			pMPStatus->AlmPara[ALMNO_VUNBAL]++;
			byTmp = pSysCfg->byUpRecv_Min;
			if(byTmp == 0)
				byTmp = 15;
			if(pMPStatus->AlmPara[ALMNO_VUNBAL] >= byTmp)
			{//告警恢复
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_VUNBAL);
				pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
				mpCSGWriteAlmARD2(PubDev2MP(wNo),0x05,indw(MREG_Y2KSECS),0);
			}
		}
		else
		{
			pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
		}
	}
	else 
	{//电压不平衡检测ing
		dwAlm = pCfgEx->wPer_VUnbalOn;
		if(dwAlm == 0)
			dwAlm	= 200;
		if(wPer_Max >= dwAlm)
		{
			pMPStatus->AlmPara[ALMNO_VUNBAL]++;
			byTmp = pSysCfg->byUp_Min;
			if(byTmp == 0)
				byTmp = 15;
			if(pMPStatus->AlmPara[ALMNO_VUNBAL] >= byTmp)
			{//告警发生
				pMPStatus->dwAlmFlag	|= (1<<ALMNO_VUNBAL);
				pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
				mpCSGWriteAlmARD2(PubDev2MP(wNo),0x05,indw(MREG_Y2KSECS),1);
			}
		}
		else
			pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
	}
}

void mpVoverDaemon(WORD wMPNo,BYTE byPhase)
{
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpIoverDaemon
//	函数功能 : 电流过负荷
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				BYTE byPhase
///////////////////////////////////////////////////////////////
void mpIoverDaemon(WORD wMPNo,BYTE byPhase)
{
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpIerrPolarDaemon
//	函数功能 : 反极性判断
//	处理过程 : (根据645-2007规约的状态字判断)
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : BYTE wMPNo,
//				BYTE byPhase
///////////////////////////////////////////////////////////////
void mpIerrPolarDaemon(WORD wMPNo,BYTE byPhase)
{//反极性
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
TMP *pMP=pGetMP(wMPNo);
BYTE byStatus;
BYTE byI;
WORD wI;
BYTE byTmp;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
static BYTE byOldMin=0;

	if((wMPNo != 0)||(byPhase))	
		return;
	if(byOldMin == gSysTime.Min)
		return;
	byOldMin = gSysTime.Min;
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	byStatus= (BYTE)p->mpData1[wNo].MetData[11];
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_ERRPOLAR))
	{//已经发生了反极性
		for(byI=0;byI<3;byI++)
		{
			if((pData2->AI.dwFlagValid & (BIT3<<byI)) == 0)
				continue;
			wI	= abs(pData2->AI.YC[3+byI]);
			if((wI > 75)&&(byStatus&(1<<byI)))
			{
				pMPStatus->AlmPara[ALMNO_ERRPOLAR] = 0;		
				break;
			}			
		}
		if(byI >= 3)
		{
			byTmp	= gSysCfg.byRevPolarRecv_Min;
			pMPStatus->AlmPara[ALMNO_ERRPOLAR]++;
			if(pMPStatus->AlmPara[ALMNO_ERRPOLAR] >= byTmp)
			{//反极性恢复
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_ERRPOLAR);
				pMPStatus->AlmPara[ALMNO_ERRPOLAR] = 0;	
				mpCSGWriteAlmARD2(0,2,indw(MREG_Y2KSECS),0);
			}
		}
	}
	else
	{//判断是否发生
		for(byI=0;byI<3;byI++)
		{
			if((pData2->AI.dwFlagValid & (BIT3<<byI)) == 0)
				continue;
			wI	= abs(pData2->AI.YC[3+byI]);
			if((wI > 75)&&(byStatus&(1<<byI)))
			{
				byTmp	= gSysCfg.byRevPolar_Min;
				pMPStatus->AlmPara[ALMNO_ERRPOLAR]++;
				if(pMPStatus->AlmPara[ALMNO_ERRPOLAR] >= byTmp)
				{//反极性发生
					pMPStatus->dwAlmFlag	|= 1<<ALMNO_ERRPOLAR;
					pMPStatus->AlmPara[ALMNO_ERRPOLAR] = 0;	
					mpCSGWriteAlmARD2(0,2,indw(MREG_Y2KSECS),1);
					
				}
				break;
			}			
		}
		if(byI >= 3)
			pMPStatus->AlmPara[ALMNO_ERRPOLAR] = 0;	
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpLoadOverDaemon
//	函数功能 : 负荷过载、功率越限、超合同用电事件判断
//	处理过程 : 
//	备    注 : 
//	作    者 : ybj
//	时    间 : 2015年8月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
#if(MT_DF6203_JZQ != MT_MODULE)
void mpLoadOverDaemon(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
TMPData1 *pMPData1;
TMPYC2 *pMPYC;
BYTE byDwnMins = 0,byUpMins = 0;			
DWORD dwStartPw = 0,dwResumePw = 0,dwPw = 0;
TSysCfg *pCfg=&gSysCfg;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
TSysCfg *pSysCfg=&gSysCfg;
#define  STD_PW					START_POWER*100
#if(MT_MODULE == MT_DF6203_FK)
#define  GK_FLAG				BIT0
TGrp * pGrp	= pGetGrp(GRP_PK);
BYTE byCFlag	= 	pGrp->byFlag_PK&0x03;
#elif(MT_MODULE == MT_DF6204)
DWORD dwFlag=0;
#endif
DWORD dwUserReq;//. =   (DWORD)pCfgEx->nPower_UserReq;
DWORD PwFloatOver,stdPw,stdPaPw,dwPKCoft=0;
long nV,nI;
TTime tmpTime,t1= {0},t2= {0};
BYTE  byI = 0,byII,bySeg;
BYTE byBuf[10] = {0};	
BYTE byBuf2[10] = {0};
DWORD dwTmSecs ,dwT1Secs,dwT2Secs;
	
	if(wMPNo != GetJCMPNo())
	{
		return;
	}
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
	{
		return;
	}
	dwUserReq =   (DWORD)pCfgEx->nPower_UserReq;
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	pMPData1	= &p->mpData1[wNo];
	pMPYC		= &p->mpData2[wNo].AI;
	byDwnMins	= pCfg->byUp_Min;
	byUpMins    = pCfg->byUpRecv_Min;
	GetRatedCurVol(wMPNo,&nV,&nI);
	stdPw = (nV*nI)/10000;
	GetTime(&tmpTime);
	dwTmSecs = Time2Sec(&tmpTime);
	for (byI = 0; byI < 4; byI++)
	{

		t1.wYear = t2.wYear = tmpTime.wYear;
		sys_CSGPKTmParaRead(0x09,byI+1,byBuf);
		t1.Mon = Bcd2Bin(byBuf[1]);
		t1.Day = Bcd2Bin(byBuf[0]);
		t2.Mon = Bcd2Bin(byBuf[3]);
		t2.Day = Bcd2Bin(byBuf[2]);
		dwT1Secs = Time2Sec(&t1);
		dwT2Secs = Time2Sec(&t2);
		if((dwT1Secs <= dwTmSecs)
			&&(dwTmSecs <= dwT2Secs))
		{//找到对应项
			break;
		}
	}
	if(byI <4)
	{
		sys_CSGPKTmParaRead(0x00,byI+1,&bySeg);
		for (byII = 1; byII < bySeg+1; byII++)
		{
			sys_CSGPKTmParaRead(byII,byI+1,byBuf);
			if(!byBuf[2])
			{
				continue;
			}
			t1.Hour = Bcd2Bin(byBuf[1]);
			t1.Min = Bcd2Bin(byBuf[0]);
			sys_CSGPKTmParaRead(byII+1,byI+1,byBuf2);
			t2.Hour = Bcd2Bin(byBuf2[1]);
			t2.Min = Bcd2Bin(byBuf2[0]);
			if(byII >= bySeg)
			{
				PwFloatOver = DWBcd2Bin(MDW(byBuf[6],byBuf[5],byBuf[4],byBuf[3]));
				PwFloatOver	*= 100;		//KW小数点后两位但是最后要和千瓦比较
				break;
			}
			else
			{	
				dwT1Secs = Time2Sec(&t1);
				dwT2Secs = Time2Sec(&t2);
				if((dwT1Secs <= dwTmSecs)
					&&(dwTmSecs <= dwT2Secs))
				{//找到对应项
					PwFloatOver = DWBcd2Bin(MDW(byBuf[6],byBuf[5],byBuf[4],byBuf[3]));//KW小数点后两位但是最后要和千瓦比较
					PwFloatOver	*= 100;		//KW小数点后两位但是最后要和千瓦比较
					break;
				}
			}

		}
		if(PwFloatOver)
		{
			if(pMP->wCT&&pCfgEx->wPT)
				PwFloatOver /= pMP->wCT*pCfgEx->wPT; 
			else
				PwFloatOver /=1000;
		}
	}
#if(MAX_YK_NUM)
	sys_CSGFKParaRead(2,&dwPKCoft);
#else
	sys_CSGPParaRead(1,&dwPKCoft);
#endif
	if(dwPKCoft&BIT7)
	{
		PwFloatOver -= PwFloatOver*dwPKCoft/10000;
	}
	else
		PwFloatOver += PwFloatOver*dwPKCoft/10000;
	if(pCfgEx != NULL)
	{
		dwStartPw  = (DWORD)(pCfgEx->nPower_Transformer*pCfgEx->wPer_PowerExLoad)/100;
		dwResumePw = (DWORD)(pCfgEx->nPower_Transformer*pCfgEx->wPer_PowerExLoadOff)/100;
	}

	DEFAULT_VALUE(dwStartPw,(stdPw*3*120)/100);
	DEFAULT_VALUE(dwResumePw,(stdPw*3*95)/100);
	DEFAULT_VALUE(PwFloatOver,(stdPw*3*1));
	DEFAULT_VALUE(dwUserReq,15000);
	DEFAULT_VALUE(byDwnMins,15);
	DEFAULT_VALUE(byDwnMins,15);


	dwPw	= (DWORD)abs(pMPYC->YC[6]);
	stdPaPw = (DWORD)abs(pMPYC->YC[25]);
	
	if(CSGAlmIsCheck(0x29))
	{//负荷过载
#if(GUANGXI_DEBUG)
//..		Trace("当前视在功率%d,越限功率%d",stdPaPw,dwStartPw);
#endif
		if(pMPStatus->dwAlmFlag & (1<<ALMNO_POVER))
		{
			
			if (stdPaPw <= dwResumePw )
			{
				pMPStatus->AlmPara[ALMNO_POVER]++;
				if(pMPStatus->AlmPara[ALMNO_POVER] >= byDwnMins)
				{
					mpCSGWriteAlmARD2(wMPNo,0x29,indw(MREG_Y2KSECS),0);
					pMPStatus->dwAlmFlag &= ~(1<<ALMNO_POVER);
					pMPStatus->AlmPara[ALMNO_POVER] = 0;
				}

			}	
			else
			{
				pMPStatus->AlmPara[ALMNO_POVER] = 0;
			}
		}
		else
		{
			if (stdPaPw > dwStartPw )
			{
				pMPStatus->AlmPara[ALMNO_POVER]++;				
				if(pMPStatus->AlmPara[ALMNO_POVER] >= byUpMins)
				{
					mpCSGWriteAlmARD2(wMPNo,0x29,indw(MREG_Y2KSECS),1);
					pMPStatus->dwAlmFlag |= 1<<ALMNO_POVER;
					pMPStatus->AlmPara[ALMNO_POVER] = 0;

				}
			}
			else
			{
				pMPStatus->AlmPara[ALMNO_POVER] = 0;
			}
		}
	}
	if(CSGAlmIsCheck(0x28)
		&&(byI <4))
	{//功率·越限
#if(MT_MODULE == MT_DF6203_FK)
		if (GK_FLAG == byCFlag)
#else
		sys_CSGPParaRead(2,&dwFlag);
		if(dwFlag)
#endif
		{
			if(pMPStatus->dwAlmFlagEx & (1<<PW_INDEX))
			{

				if (dwPw <= PwFloatOver)
				{//小于或等于恢复功率
					pMPStatus->AlmParaEx[PW_INDEX]++;		
					if(pMPStatus->AlmParaEx[PW_INDEX] >= byDwnMins)
					{
						mpCSGWriteAlmARD2(wMPNo,0x28,indw(MREG_Y2KSECS),0);
						pMPStatus->dwAlmFlagEx &= ~(1<<PW_INDEX);
						pMPStatus->AlmParaEx[PW_INDEX] = 0;
					}
				}
				else
				{
					pMPStatus->AlmParaEx[PW_INDEX] = 0;
				}
			}
			else
			{
				if (dwPw > PwFloatOver)
				{
					pMPStatus->AlmParaEx[PW_INDEX]++;			
					if(pMPStatus->AlmParaEx[PW_INDEX] >= byUpMins)
					{
						mpCSGWriteAlmARD2(wMPNo,0x28,indw(MREG_Y2KSECS),1);
						pMPStatus->dwAlmFlagEx |= (1<<PW_INDEX);
						pMPStatus->AlmParaEx[PW_INDEX] = 0;
					}
				}
				else
				{
					pMPStatus->AlmParaEx[PW_INDEX] = 0;
				}
			}
		}
	}
//#endif
	if (CSGAlmIsCheck(0x2A))
	{//超用户容量
		if(pMPStatus->dwAlmFlagEx & (1<<OVERUSER_INDEX))
		{
			if (stdPaPw <= dwUserReq)
			{//小于或等于恢复功率
				pMPStatus->AlmParaEx[OVERUSER_INDEX]++;			
				if(pMPStatus->AlmParaEx[OVERUSER_INDEX] >= byDwnMins)
				{
					mpCSGWriteAlmARD2(wMPNo,0x2A,indw(MREG_Y2KSECS),0);
					pMPStatus->dwAlmFlagEx &= ~(1<<OVERUSER_INDEX);
					pMPStatus->AlmParaEx[OVERUSER_INDEX] = 0;
				}
			}
			else
			{
				pMPStatus->AlmParaEx[OVERUSER_INDEX] = 0;
			}
		}
		else
		{
			if (stdPaPw > dwUserReq)
			{	
				pMPStatus->AlmParaEx[OVERUSER_INDEX]++;			
				if(pMPStatus->AlmParaEx[OVERUSER_INDEX] >= byUpMins)
				{
					mpCSGWriteAlmARD2(wMPNo,0x2A,indw(MREG_Y2KSECS),1);
					pMPStatus->dwAlmFlagEx |= 1<<OVERUSER_INDEX;
					pMPStatus->AlmParaEx[OVERUSER_INDEX]= 0;
				}
			}
			else
			{
				pMPStatus->AlmParaEx[OVERUSER_INDEX] = 0;
			}
		}
	}
}
#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : mpCommErrDaemon
//	函数功能 : 通信错误检查
//	处理过程 : (3个抄表周期没有收到数据任务抄表失败)
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月25日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void mpCommErrDaemon(WORD wMPNo)
{//通信故障(目前只有考核表可用)
TMPSData *p=gMPSData;
DWORD dwMaxTime,dwTime;
TMPStatusEx *pMPStatus=&p->mpStatusEx[wMPNo-MP_STARTNO];
TMP *pMP=pGetMP(wMPNo);
WORD wNo=MP2PubDev(wMPNo);
//当前时间减去启动时间为所需的时间差
DWORD dwDays = (indw(MREG_Y2KSECS)/(3600*24) - Var.dwStartUpTime/(3600*24));

	CHECKPTR0(pMP);
	dwTime		= (gdwRunCount-p->mpDataEx2[wMPNo-MP_STARTNO].dwLastOKTime)/1000;
	mpCommErr(wMPNo,&dwMaxTime);
	if(dwTime < dwMaxTime)
	{
		if (p->mpDataEx2[wMPNo-MP_STARTNO].OldTxNum == p->mpDataEx2[wMPNo-MP_STARTNO].TxNum)
		{//当日抄表有成功
			p->CallMeterSucc[dwDays%3][wMPNo/8] |= 1<<(wMPNo&0x07);
			p->CallMeterErr[dwDays%3][wMPNo/8] &= ~(1<<(wMPNo&0x07));
		}
		return;
	}		
	if(wNo < MAX_MULTIMETER_NUM)
	{
		InitStopAlmStatus2(wMPNo);
		memset(p->mpData1[wNo].RCIXL.FlagCIValid,0,sizeof(DWORD)*2);
		p->mpData1[wNo].RCIXL.dwFlagXLValid	= 0;
		p->mpData2[wNo].AI.dwFlagValid		= 0;
		memset(p->mpData2[wNo].AI.FlagXBValid,0,sizeof(DWORD)*8);
#if(GUANGXI_DEBUG)
		Trace("抄表失败!判断时间为%d",dwMaxTime);		
#endif
#if(MT_MODULE  == MT_DF6203_FK)
		mpCSGWriteAlmARD1(wMPNo,0x2F,1);
#endif
		//此处需要判断的原因在于将判断延时时间减少一分钟
		if(!(p->CallMeterSucc[dwDays%3][wMPNo/8] & (1<<(wMPNo&0x07))))		
		{//当日抄表未成功
			p->CallMeterErr[dwDays%3][wMPNo/8] |= 1<<(wMPNo&0x07);
		}
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpCommErr
//	函数功能 : 检查测量点通讯
//	处理过程 : (3个抄表周期没有收到数据清除瞬时数据)
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2017年7月10日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void mpCommErr(WORD wMPNo,DWORD *pdwTime)
{
TMPSData *p=gMPSData;
DWORD dwMaxTime,dwTime;
TMPStatusEx *pMPStatus=&p->mpStatusEx[wMPNo-MP_STARTNO];
TSysCfg *pSysCfg=&gSysCfg;
TMP *pMP=pGetMP(wMPNo);

	CHECKPTR0(pMP);
	if(pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjInterval)
	{
		dwMaxTime = pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjInterval;
	#if(MD_CSG2015)
		switch(pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjUnit)
		{		
		case 0:
			dwMaxTime *= 60;
			break;
		case 1:
			dwMaxTime *= 3600;
			break;
		case 2:
		case 3:
			dwMaxTime *= 24*3600;
			break;
		}
		if(dwMaxTime > 2*60)
			dwMaxTime -= 60;
	#endif
	}	
	else
	{
		dwMaxTime = max(GetMPNumByPort(pMP->Cfg.Met.byPortNo)*60,60*3);//3分钟
	}
#if(CSG_PROVINCE == _CGS_GUANGXI_)
	//3个抄表周期
	dwMaxTime *=3;			
#endif
	dwTime		= (gdwRunCount-p->mpDataEx2[wMPNo-MP_STARTNO].dwLastOKTime)/1000;
	if(NULLP != pdwTime)
		*pdwTime = dwMaxTime;
	if(dwTime < dwMaxTime)
		return ;
	//加入载波表最大超时
	if((pMP->Cfg.Met.byPortNo == 0) || (wMPNo == 0)) //交采
		return;
	if(pMP->Cfg.Met.byPortNo >= MAX_DWONPORT_NUM)
		return;
	if(pMP->Cfg.Met.byPortNo != PORT_ZB)
	{//非在载波端口
		MeterFail(wMPNo);
	}
	pMPStatus->dwYXFlag |= (BIT30|BIT31);
}

void mpI0Daemon(void)
{
WORD wMPNo=0;
TMPSData *p=gMPSData;
TMPData1 *pData1;
TMPData2 *pData2;
TMPStatus *pMPStatus;
BYTE byMinOn=15,byMinOff=15;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
DWORD dwAlmI;
TSysCfg *pSysCfg=&gSysCfg;
long		nAI = 0;
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;

	nAI += pData2->AI.YC[3];
	nAI += pData2->AI.YC[5];
#if(MJC_33 != MTP_JC)	
	nAI += pData2->AI.YC[4];
	nAI = nAI/3;
#else
	nAI = nAI/2;
#endif	
//	Trace("电流平均值%d",nAI);
	if(nAI <= 300)			//防误报
		return;
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_IOERR))
	{//告警恢复判断		
		dwAlmI = pCfgEx->wPer_I0AlmOff;
		if(dwAlmI == 0)
			dwAlmI	= 1500;
		if(pCfgEx->dwI_Rated_CON)
			dwAlmI	= (dwAlmI*pCfgEx->dwI_Rated_CON)/10000;
		else
			dwAlmI	= (dwAlmI*15)/100;		
		if(pData2->AI.YC[18] < dwAlmI)
		{
			byMinOff = pSysCfg->byUpRecv_Min;
			if(byMinOff == 0)
				byMinOff	= 15;
		
			if(pMPStatus->AlmPara[ALMNO_IOERR] >= byMinOff)
			{//告警
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_IOERR);
				pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
				mpCSGWriteAlmARD2(PubDev2MP(wNo),0x06,indw(MREG_Y2KSECS),0);
			}
			else
				pMPStatus->AlmPara[ALMNO_IOERR]++;
		}
		else
			pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
	}
	else 
	{
		dwAlmI = pCfgEx->wPer_I0AlmOn;
		if(dwAlmI == 0)
			dwAlmI	= 2500;
		if(pCfgEx->dwI_Rated_CON)
			dwAlmI	= (dwAlmI*pCfgEx->dwI_Rated_CON)/10000;
		else
			dwAlmI	= (dwAlmI*15)/100;
		if((DWORD)pData2->AI.YC[18] > dwAlmI)
		{
			byMinOn = pSysCfg->byUp_Min;
			if(byMinOn == 0)
				byMinOn	= 15;

			if(pMPStatus->AlmPara[ALMNO_IOERR] >= byMinOn)
			{//告警
				pMPStatus->dwAlmFlag	|= (1<<ALMNO_IOERR);
				pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
				mpCSGWriteAlmARD2(PubDev2MP(wNo),0x06,indw(MREG_Y2KSECS),1);
			}
			else
				pMPStatus->AlmPara[ALMNO_IOERR]++;
		}
		else
			pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
	}
}
void mpRPCompensation(void)
{//无功补偿
WORD wMPNo=GetJCMPNo();
TMPSData *p=gMPSData;
TMPData1 *pData1;
TMPData2 *pData2;
TMPStatus *pMPStatus;
WORD wNo=MP2PubDev(wMPNo);
BYTE byMinOn,byMinOff;
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
DWORD dwAlmI;
long nV,nI,nCur = 0;
TSysCfg *pSysCfg=&gSysCfg;

	GetRatedCurVol(wMPNo,&nV,(DWORD *)&nI);
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if(pData2->AI.YC[6] < 0)
	{//总有功小于零不判断
		return;
	}
	nCur+= abs(pData2->AI.YC[3]);
	nCur+= abs(pData2->AI.YC[5]);
#if(MJC_33 != MTP_JC)	
	nCur+= abs(pData2->AI.YC[4]);
	nCur = nCur/3;
#else
	nCur = nCur/2;
#endif	
	if(nCur < (20*nI)/100)
	{//平均值大于平均20%的额定电流才判断
		return;
	}
	if(!(pMPStatus->dwAlmFlag & (1<<ALMNO_RPCLACK)))
	{//没发生无功欠补偿时才判断无功过补偿
		if(pMPStatus->dwAlmFlag & (1<<ALMNO_RPCOVER))
		{//无功过补偿恢复		
			dwAlmI = pCfgEx->wPer_QResume;
			if(dwAlmI == 0)
				dwAlmI	= 900;		
			if(abs(pData2->AI.YC[14])/10 > dwAlmI)
			{
				byMinOff = pSysCfg->byUpRecv_Min;
				if(byMinOff == 0)
					byMinOff	= 15;

				if(pMPStatus->AlmPara[ALMNO_RPCOVER] >= byMinOff)
				{//告警
					pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_RPCOVER);
					pMPStatus->AlmPara[ALMNO_RPCOVER]	= 0;
					mpCSGWriteAlmARD2(PubDev2MP(wNo),0x26,indw(MREG_Y2KSECS),0);
				}
				else
					pMPStatus->AlmPara[ALMNO_RPCOVER]++;
			}
			else
				pMPStatus->AlmPara[ALMNO_RPCOVER]	= 0;
		}
		else 
		{//发生
			dwAlmI = pCfgEx->wPer_QStart;
			if(dwAlmI == 0)
				dwAlmI	= 800;
			if(pData2->AI.YC[10] < 0)
			{
				if((DWORD)abs(pData2->AI.YC[14])/10 < dwAlmI)
				{	
					byMinOn = pSysCfg->byUp_Min;
					if(byMinOn == 0)
						byMinOn	= 15;
					if(pMPStatus->AlmPara[ALMNO_RPCOVER] >= byMinOn)
					{//告警
						pMPStatus->dwAlmFlag	|= (1<<ALMNO_RPCOVER);
						pMPStatus->AlmPara[ALMNO_RPCOVER]	= 0;
						mpCSGWriteAlmARD2(PubDev2MP(wNo),0x26,indw(MREG_Y2KSECS),1);
					}
					else
						pMPStatus->AlmPara[ALMNO_RPCOVER]++;
				}
				else
					pMPStatus->AlmPara[ALMNO_RPCOVER]	= 0;
			}
		}
	}
	if(!(pMPStatus->dwAlmFlag & (1<<ALMNO_RPCOVER)))
	{//没发生无功过补偿时才判断无功欠补偿
		if(pMPStatus->dwAlmFlag & (1<<ALMNO_RPCLACK))
		{//无功欠补偿恢复	
			dwAlmI = pCfgEx->wPer_QResume;
			if(dwAlmI == 0)
				dwAlmI	= 900;
			if( (DWORD)(abs(pData2->AI.YC[14])/10) > dwAlmI)
			{
				byMinOff = pSysCfg->byUpRecv_Min;
				if(byMinOff == 0)
					byMinOff	= 15;

				if(pMPStatus->AlmPara[ALMNO_RPCLACK] >= byMinOff)
				{//告警
					pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_RPCLACK);
					pMPStatus->AlmPara[ALMNO_RPCLACK]	= 0;
					mpCSGWriteAlmARD2(PubDev2MP(wNo),0x27,indw(MREG_Y2KSECS),0);
				}
				else
					pMPStatus->AlmPara[ALMNO_RPCLACK]++;
			}
			else
				pMPStatus->AlmPara[ALMNO_RPCLACK]	= 0;
		}
		else 
		{//发生
			dwAlmI = pCfgEx->wPer_QStart;
			if(dwAlmI == 0)
				dwAlmI	= 800;	
			if(pData2->AI.YC[10] > 0)
			{
				if((DWORD)(abs(pData2->AI.YC[14])/10) < dwAlmI)
				{			
					byMinOn = pSysCfg->byUp_Min;
					if(byMinOn == 0)
						byMinOn	= 15;

					if(pMPStatus->AlmPara[ALMNO_RPCLACK] >= byMinOn)
					{//告警
						pMPStatus->dwAlmFlag	|= (1<<ALMNO_RPCLACK);
						pMPStatus->AlmPara[ALMNO_RPCLACK]	= 0;
						mpCSGWriteAlmARD2(PubDev2MP(wNo),0x27,indw(MREG_Y2KSECS),1);
					}
					else
						pMPStatus->AlmPara[ALMNO_RPCLACK]++;
				}
				else
					pMPStatus->AlmPara[ALMNO_RPCLACK]	= 0;
			}
		}
	}

}


///////////////////////////////////////////////////////////////
//	函 数 名 : mpGetVUnbal
//	函数功能 : 取测量点电压不平衡度
//	处理过程 : 
//	备    注 : 没有取到数据时返回无效数据(0xEEEE)
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : WORD
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
WORD mpGetVUnbal(WORD wMPNo)
{
TMPSData *p=gMPSData;
TMPData2 *pData2;
int wVav,wPer_Max=0;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return 0xEEEE;
	pData2=&p->mpData2[wNo];
	if(pCfgEx->byConnectMode == 0x33)
	{
		if((pData2->AI.dwFlagValid&0x5) != 0x05)
			return 0xEEEE;
	}
	else // if(pMP->byConnectMode == 0x34)
	{
		if((pData2->AI.dwFlagValid&0x07) != 0x07)
			return 0xEEEE;
	}
	if(wVav)
	{
		wPer_Max	= (wPer_Max*10000)/wVav;	
	}
	else
		wPer_Max	= 0xEEEE;
	return wPer_Max;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : mpGetIUnbal
//	函数功能 : 取电流不平衡度
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : WORD
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
WORD mpGetIUnbal(WORD wMPNo)
{
//TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
WORD wTmp;
WORD wIav,wPer_Max,I[3];
BYTE byI;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return 0xEEEE;
	pData2=&p->mpData2[wNo];
	for(byI=0;byI<3;byI++)
	{
		if(pData2->AI.YC[byI+3] < 0)
			I[byI]	= (WORD)(0-pData2->AI.YC[byI+3]);
		else
			I[byI]	= (WORD)pData2->AI.YC[byI+3];
	}

	if(pCfgEx->byConnectMode == 0x33)
	{
		if((pData2->AI.dwFlagValid&0x28) != 0x28)
			return 0xEEEE;
		wIav	= (WORD)((I[0]+I[2])/2);
		if(I[0] > wIav)
			wPer_Max	= (WORD)(I[0] - wIav);
		else
			wPer_Max	= (WORD)(I[2] - wIav);
	}
	else // if(pMP->byConnectMode == 0x34)
	{
		if((pData2->AI.dwFlagValid&0x38) != 0x38)
			return 0xEEEE;
		wPer_Max	= 0;
		wIav	= (I[0]+I[1]+I[2])/3;
		for(byI=0;byI<3;byI++)
		{
			if(I[byI] > wIav)
				wTmp	= I[byI] - wIav;
			else
				wTmp	= wIav - I[byI];
			if(wTmp > wPer_Max)
				wPer_Max= wTmp;
		}
	}
	if(wIav)
	{
		wPer_Max	= (wPer_Max*10000)/wIav;	
	}
	else
		wPer_Max	= 0xEEEE;
	return wPer_Max;
}

void mpComResume(WORD wMPNo)
{
TMPSData *p=gMPSData;
TMPStatusEx *pMPStatus=&p->mpStatusEx[wMPNo-MP_STARTNO];
TSysCfg *pSysCfg=&gSysCfg;
TMP *pMP=pGetMP(wMPNo);
BYTE byPortNo = 0;
WORD wNo=MP2PubDev(wMPNo);

	byPortNo = pMP->Cfg.Met.byPortNo - 1;
	if( byPortNo >= MAX_DWONPORT_NUM ) 
		return;
	p->mpDataEx2[wMPNo-MP_STARTNO].dwLastOKTime	= gdwRunCount;
	p->mpDataEx2[wMPNo-MP_STARTNO].OldTxNum	= p->mpDataEx2[wMPNo-MP_STARTNO].TxNum;
	if((pMPStatus->dwYXFlag & BIT30) == 0)
	{
		switch(HLBYTE(pMP->dwPortID))
		{
		case 1: gWPortStat	|= BIT4;break;
		case 2: gWPortStat	|= BIT5;break;
		case 3: gWPortStat	|= BIT6;break;
		}
		return;
	}
	pMPStatus->dwYXFlag		&= ~BIT30;//通信恢复
#if(MT_MODULE  == MT_DF6203_FK)
	if(wNo < MAX_MULTIMETER_NUM)
		mpCSGWriteAlmARD1(wMPNo,0x2F,0);
#endif
}
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
#define MIN_DIFF_JTIME			2
#define SCALE_DIFFER			600		//60为秒数 10为功率与电能的转换 如果移动判别函数至不同时间判断，修改此值即可
//如下宏的作用在于有效的避免没写(DWORD、WORD、BYTE)等类型而照成的隐形BUG
//CMP代表减法、PLUS代表加法、MUL代表乘法、DIV代表除法依次类推
//大于
#define DW_CMP_GREAT(a,b,c)		(((DWORD)((a) - (b)))>(c))
#define W_CMP_GREAT(a,b,c)		(((WORD)((a) - (b)))>(c))	
#define BY_CMP_GREAT(a,b,c)		(((BYTE)((a)- (b)))>(c))
//大于等于
#define DW_CMP_GREAT_EQ(a,b,c)		(((DWORD)((a) - (b)))>=(c))
#define W_CMP_GREAT_EQ(a,b,c)		(((WORD)((a) - (b)))>=(c))	
#define BY_CMP_GREAT_EQ(a,b,c)		(((BYTE)((a)- (b)))>=(c))
//小于
#define DW_CMP_LESS(a,b,c)		(((DWORD)((a) - (b)))<(c))
#define W_CMP_LESS(a,b,c)		(((WORD)((a) - (b)))<(c))	
#define BY_CMP_LESS(a,b,c)		(((BYTE)((a)- (b)))<(c))
//小于等于
#define DW_CMP_LESS_EQ(a,b,c)		(((DWORD)((a) - (b)))<=(c))
#define W_CMP_LESS_EQ(a,b,c)		(((WORD)((a) - (b)))<=(c))	
#define BY_CMP_LESS_EQ(a,b,c)		(((BYTE)((a)- (b)))<=(c))
///////////////////////////////////////////////////////////////
//	函 数 名 : GetMDJugerTime
//	函数功能 : 差动获取判别时间
//	处理过程 : 
//	备    注 : 
//	作    者 : YBJ
//	时    间 : 2016年1月15日
//	返 回 值 : void
//	参数说明 : WORD wMPNo(差动对比的测量点号)
///////////////////////////////////////////////////////////////
static DWORD GetDifferJugerTime(WORD wMPNo)
{
TSysCfg *pSys = &gSysCfg;
TMP *pMP = pGetMP(wMPNo);
BYTE byPortNum;

	if(NULL != pMP)
	{
		byPortNum = pMP->Cfg.Met.byPortNo-1;
		if(byPortNum > MAX_DWONPORT_NUM)
		{
			return 0;
		}
		if(pSys->CJCfg[byPortNum].byCjUnit != 0)
		{
			return MIN_DIFF_JTIME;
		}
		return (pSys->CJCfg[byPortNum].byCjInterval<MIN_DIFF_JTIME)?MIN_DIFF_JTIME:pSys->CJCfg[byPortNum].byCjInterval;
	}
	return MIN_DIFF_JTIME;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : DifferProcess
//	函数功能 : 差动处理函数
//	处理过程 : 
//	备    注 : 
//	作    者 : YBJ
//	时    间 : 2016年1月15日
//	返 回 值 : void
//	参数说明 : TMPSData *p(计量点数据)
//			   TCSGDiffCfg *pDiffCFg(差动参数)
//			   WORD wComNo(对比测量点) 
//			   DWORD dwPw(当前功率)
//			   DWORD dwDD(当前电度)	
//			   DWORD dwMins(对比时间：一般为一个抄表周期)
//			   BYTE	 byI(当前差动数据的索引，0为交流采样)
///////////////////////////////////////////////////////////////
void DifferProcess(TMPSData *p,TCSGDiffCfg *pDiffCFg,WORD wComNo,DWORD dwPw,DWORD dwDD,DWORD dwMins,BYTE byI)
{
DWORD dwDDJC;
DWORD dwDDMT;
DWORD nDDDif;
DWORD dwTime=indw(MREG_Y2KSECS)/60;

	if((0 == p->dwDiffOldDD[byI+1])
		||(p->dwDiffOldDD[byI+1] > dwDD))
	{//电量为0或之前电量大于当前电量则
		//0:保存当前表电度
		//1:清零终端的电度
		p->dwDiffOldDD[byI+1] = dwDD; 
		p->dwDiffDDInc[0] = 0;					
	}
	else
	{
		p->dwDiffDDInc[0] += dwPw;								//累加交流采样电度
		dwDDMT = dwDD - p->dwDiffOldDD[byI+1];					//对比测量点的电度差值计算
		p->dwDiffDDInc[byI+1] += dwDDMT;						//累加差值
		p->dwDiffOldDD[byI+1] = dwDD;							//保存当前测量点电度
	}
	if (p->dwDifferTime[byI] == 0)				
		p->dwDifferTime[byI] = dwTime;						//计量差值时间初始化
	if(DW_CMP_GREAT_EQ(dwTime,p->dwDifferTime[byI],dwMins*2))//2个抄表周期
	{
		dwDDJC = p->dwDiffDDInc[0]/SCALE_DIFFER;						//交流采样累加转化为电能（分钟累加/(60*10)） 
		nDDDif = abs(dwDDJC - p->dwDiffDDInc[byI+1]);					//计算交流采样和电能表的电度差值
		if(dwDDJC > 0)
		{
			if (p->byDiffAlmFlag & (1<<byI))
			{
				p->dwDifferTime[byI] = dwTime;
				if(((nDDDif*10000/dwDDJC)) < pDiffCFg[byI].wVal_Recv)
				{
					mpCSGWriteAlmARD3Ex(wComNo,0x30,0);
					p->byDiffAlmFlag &= ~(1<<byI);
				}
				p->dwDiffDDInc[0] = 0;
				p->dwDiffDDInc[byI+1] = 0;
			}
			else
			{
				if(dwDDJC > pDiffCFg[byI].dwAbsErr*10)
				{//在同一电压电流回路中，当终端在一段周期内计量的电量数据达到设定的采用差动比率报警的最小绝对差值
					p->dwDifferTime[byI] = dwTime;
					if(((((nDDDif*10000)/dwDDJC) > pDiffCFg[byI].wVal_Happen))
						/*&&((nDDDif) > pDiffCFg[byI].dwAbsErr*10)*/)//
					{
						mpCSGWriteAlmARD3Ex(wComNo,0x30,1);
						p->byDiffAlmFlag |= (BYTE)(1<<byI);				
					}
					p->dwDiffDDInc[0] = 0;
					p->dwDiffDDInc[byI+1] = 0;
				}
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpMeasureDifferJuger
//	函数功能 : 差动判别函数
//	处理过程 : 
//	备    注 : 
//	作    者 : YBJ
//	时    间 : 2016年1月15日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void mpMeasureDifferJuger(void)
{
TMPSData *p = gMPSData;
TSysCfg *pSys = &gSysCfg;
TMPYC2 *pMPYC;
WORD wNo=MP2PubDev(0);
TCSGDiffCfg *pDiffCFg = pSys->DiffCfgs;
WORD wComNo;
WORD wNo_;
BYTE byI;
DWORD dwMins = 0,dwPw;

	CHECKPTR0(p);
	CHECKPTR0(pSys);
	CHECKPTR0(pDiffCFg);

	if(wNo >= MAX_MULTIMETER_NUM)
		return;
	//获取有功功率
	dwPw	= (DWORD)abs(p->mpData2[wNo].AI.YC[6]);
	for(byI = 0; pSys->dwDiffValid & (1<< byI); byI +=1)
	{//当前差动配置有效
		if (pDiffCFg[byI].dwDI == 0x00010000)
		{//只针对正向有功电能
			if (((pDiffCFg[byI].wMP_Comp == 0)
				||(pDiffCFg[byI].wMP_ByComp == 0))
				&&(pDiffCFg[byI].wMP_Comp != pDiffCFg[byI].wMP_ByComp))
			{//只有与交流采样比较
				wComNo = (pDiffCFg[byI].wMP_ByComp == 0)? pDiffCFg[byI].wMP_Comp:pDiffCFg[byI].wMP_ByComp;
				dwMins = GetDifferJugerTime(wComNo);
				wNo_ = wComNo - MP_STARTNO;
				if(	!ISResumEnV(wComNo)&&
					(p->abCIDrop[wNo_/8] & (1<<(wNo&0x07)))		//示度下降
					&&(0 == dwMins)
					&&(p->abyStop[wNo_/8] & (1<<(wNo&0x07)))		//停走
					&&(p->abyFlyErr[wNo_/8] & (1<<(wNo&0x07)))		//飞走
					)
				{
					return;
				}
				if (CSGAlmIsCheck(0x30))
				{
				DWORD dwDD;

					if (mpReadCI(wComNo,0,&dwDD))
						DifferProcess(p,pDiffCFg,wComNo,dwPw,dwDD,dwMins,byI);
				}
				else
				{
					p->byDiffAlmFlag &= ~(1<<byI);
					p->dwDiffDDInc[byI+1] = 0;
					p->dwDifferTime[byI] = 0;
					p->dwDiffOldDD[byI+1] = 0;//此处有差异
				}
			}
		}
	}
	if((byI < MAX_DIFF_NUM)&&((pSys->dwDiffValid & (1<< byI)) == 0))
	{
		p->byDiffAlmFlag &= ~(1<<byI);
		p->dwDiffDDInc[byI+1] = 0;
		p->dwDifferTime[byI] = 0;
		p->dwDiffOldDD[byI+1] = 0;//此处有差异
	}
}
#endif
BOOL IsAlm(BYTE byAlmType,BYTE byPhase)
{
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
	
	pMPStatus	= &p->mpData1[0].MPStatus;
	switch(byAlmType)
	{
	case ALMNO_DX:
		if(pMPStatus->dwAlmFlag & (1<<(byAlmType+byPhase)))
			return TRUE;
		return FALSE;
	default:
		return FALSE;
	}
	return FALSE;
}
#endif
