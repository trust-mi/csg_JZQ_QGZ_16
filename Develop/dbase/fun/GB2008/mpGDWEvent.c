///////////////////////////////////////////////////////////////
//	文 件 名 :mpGDWEvent.c
//	文件功能 :国网事件生成
//	作    者 : jiangjy
//	创建时间 : 2015年4月4日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
static void mpVUnbalDaemon(WORD wMPNo);
static void mpI0Daemon(WORD wMPNo);
static void mpCommErrDaemon(WORD wMPNo);
static void mpVoverDaemon(WORD wMPNo,BYTE byPhase);
static void mpIoverDaemon(WORD wMPNo,BYTE byPhase);
static void mpDxDaemon(WORD wMPNo,BYTE byPhase);
static void mpSyDaemon(WORD wMPNo,BYTE byPhase);
void mpIerrPolarDaemon(WORD wMPNo,BYTE byPhase);
static void mpIUnbalDaemon(WORD wMPNo);
static void mpLoadOverDaemon(WORD wMPNo);
void mpErrPhaseDaemon(WORD wMPNo);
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

void mpEventDaemon(WORD wMPNo)
{//1分钟调用1次(直流供电不进入本函数)
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
TMPStatusEx *pMPStatusEx;
DWORD dwTmp;
BYTE byI;
WORD wDevNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wDevNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wDevNo];
	pMPStatus=&p->mpData1[wDevNo].MPStatus;
	pMPStatusEx=&p->mpStatusEx[wMPNo-MP_STARTNO];
	if(pMP->byType == MP_METER)
	{//通信故障直接返回
		if(pMPStatusEx->dwYXFlag & BIT30)
		{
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
		dwTmp	= (9<<byI);
#if(MUSER != MAR_BEI_JING)
		if((pData2->AI.dwFlagValid & dwTmp) == dwTmp)
		{
			mpDxDaemon(wMPNo,byI); 
			mpSyDaemon(wMPNo,byI);
		}
#endif
	}
	mpVUnbalDaemon(wMPNo);
	mpI0Daemon(wMPNo);
	mpIUnbalDaemon(wMPNo);
	mpLoadOverDaemon(wMPNo);
	//谐波监测
	XBDaemon(wMPNo);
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
//TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
TMPData1 *pMPData1;
TMPYC2 *pMPYC;
#if(MD_GB2008)
DWORD Para[11];
#endif
DWORD dwDD;
WORD wStartV,wStartI,wResumeV,wV,wI;
BYTE byI,byOffset,byTmp;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	

	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	pMPData1	= &p->mpData1[wNo];
	pMPYC		= &p->mpData2[wNo].AI;
	if(pCfgEx->byMin_Sy)
		byTmp	= pCfgEx->byMin_Sy;
	else
		byTmp	= 2;
	byOffset= (BYTE)(ALMNO_SY+byPhase);
	if(pMPYC->YC[byPhase+3] < 0)
		wI	= (WORD)(0-pMPYC->YC[byPhase+3]);
	else
		wI	= (WORD)pMPYC->YC[byPhase+3];
	wV		= (WORD)pMPYC->YC[byPhase];
	if(pMPStatus->dwAlmFlag & (1<<byOffset))
	{//失压中
		pMPData1->AIDaySta.Other[16+byPhase]++;
		pMPData1->AIMonSta.Other[16+byPhase]++;
		for(byI=0;byI<4;byI++)
		{//计算失压累计电度
			if(pMPData1->OldSyDD[byI] > pMPData1->RCIXL.CI[byI*5])
				dwDD	= 0;
			else
				dwDD	= pMPData1->RCIXL.CI[byI*5]-pMPData1->OldSyDD[byI];
			pMPData1->AIDaySta.Other[19+byI]	+= dwDD;
			pMPData1->AIMonSta.Other[19+byI]	+= dwDD;
		}
#if(MD_GB2008 || MD_CSG2015)
		wResumeV= pCfgEx->wV_Lack;
		if(wResumeV == 0)
			wResumeV	= 3000;//30V
#endif
		if(wV >= wResumeV)
		{
			pMPStatus->AlmPara[byOffset]++;
			if(pMPStatus->AlmPara[byOffset] >= byTmp)
			{
				pMPStatus->dwAlmFlag &= ~(1<<byOffset);
				pMPStatus->AlmPara[byOffset]	= 0;
#if((MUSER!=MAR_SHAN_DONG) && MD_GB2008)
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|BIT7;
				for(byI=0;byI<6;byI++)
					Para[3+byI]	= pMPYC->YC[byI];
				Para[9]	= pMPData1->RCIXL.CI[0];
				WriteEvent(10,OFF,Para,10);
#endif
			}
		}
		else
		{
			pMPStatus->AlmPara[byOffset]	= 0;
		}
	}
	else
	{//失压检测中
		wStartV		= pCfgEx->wV_Lack;//20V
		if(wStartV == 0)
			wStartV	= 2000;
		wStartI		= 25;	//25ma
#	if(GB_USER==GB_SHAN_XI)
		wStartI = pCfgEx->byDXSYALmt*pCfgEx->wI_Rated/100;
#	endif
		if((wV < wStartV)&&(wI >= wStartI))
		{
			pMPStatus->AlmPara[byOffset]++;
			if(pMPStatus->AlmPara[byOffset] >= byTmp)
			{
				for(byI=0;byI<4;byI++)
				{//计算失压累计电度
					pMPData1->OldSyDD[byI]	= pMPData1->RCIXL.CI[byI*5];
				}
				pMPStatus->dwAlmFlag |= (1<<byOffset);
				pMPStatus->AlmPara[byOffset]	= 0;
#if((MUSER!=MAR_SHAN_DONG)&&MD_GB2008)
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase) | BIT7;
				for(byI=0;byI<6;byI++)
					Para[3+byI]	= pMPYC->YC[byI];
				Para[9]	= pMPData1->RCIXL.CI[0];
				WriteEvent(10,ON,Para,10);
#endif
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
	}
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
{//1分钟进入1次
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData1 *pData1;
TMPData2 *pData2;
TMPStatus *pMPStatus;
#if(MD_GB2008)
DWORD Para[11];
BYTE byI;
#endif
WORD wStartV,wStartI,wResumeV,wTmp,wV,wI;
BYTE byOffset=(BYTE)(ALMNO_DX+byPhase);
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if(pMP->byType == MP_SAMPLE)
		wTmp	= 1;
	else
		wTmp	= 1;//wfg (WORD)(min(pSysCfg->byMin_Gather,15)+1);
	if(pCfgEx->wV_DXOn)
		wStartV	= pCfgEx->wV_DXOn;
	else
		wStartV	= 2000;//20v
	wStartI		= 50;
#if(GB_USER==GB_SHAN_XI)
	wStartI = pCfgEx->byDXSYALmt*pCfgEx->wI_Rated/100;
#endif
	wResumeV	= wStartV;
	wV			= (WORD)pData2->AI.YC[byPhase];
	if(pData2->AI.YC[3+byPhase] < 0)
		wI	= (WORD)(0-pData2->AI.YC[3+byPhase]);
	else
		wI	= (WORD)pData2->AI.YC[3+byPhase];
	if(pMPStatus->dwAlmFlag & (1<<byOffset))
	{//断相中
		if(wV >= wResumeV)
		{
			pMPStatus->AlmPara[byOffset]++;
#if(GB_USER==GB_SHAN_XI)
			if(pSysCfg->Min_EvtResmTm)
				wTmp	= pSysCfg->Min_EvtResmTm;
			else
				wTmp	= 2;	
#endif
			if(pMPStatus->AlmPara[byOffset] >= wTmp)
			{//断相恢复
				pMPStatus->dwAlmFlag		&= ~(1<<byOffset);
				pMPStatus->AlmPara[byOffset]= 0;		
#if((MUSER!=MAR_SHAN_DONG)&&MD_GB2008)
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0x40;
				for(byI=0;byI<6;byI++)
				{
					Para[3+byI]	= (DWORD)pData2->AI.YC[byI];
				}
				Para[9]	= pData1->RCIXL.CI[0];
				WriteEvent(10,OFF,Para,10);
#endif
				if(pMP->byType == MP_SAMPLE)
				{//最近一次断相结束时间
					mpWriteDx(wMPNo,12,indw(MREG_Y2KSECS));
					mpWriteDx(wMPNo,13+byPhase,indw(MREG_Y2KSECS));
				}
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
		if(pMP->byType == MP_SAMPLE)
		{//断相累计时间
			mpWriteDx(wMPNo,4,pData1->AIMonSta.Other[4]+1);
			mpWriteDx(wMPNo,byPhase+5,pData1->AIMonSta.Other[byPhase+5]+1);
		}
	}
	else
	{//断相检测中
		if((wV < wStartV)&&(wI < wStartI))
		{
			pMPStatus->AlmPara[byOffset]++;
			if(pMPStatus->AlmPara[byOffset] >= wTmp)
			{//断相
				pMPStatus->dwAlmFlag  |= (1<<byOffset);
				pMPStatus->AlmPara[byOffset]	= 0;
#if((MUSER!=MAR_SHAN_DONG) && MD_GB2008)
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0x40;
				for(byI=0;byI<6;byI++)
				{
					Para[3+byI]	= pData2->AI.YC[byI];
				}
				Para[9]	= pData1->RCIXL.CI[0];
				WriteEvent(10,ON,Para,10);
#endif
				if(pMP->byType == MP_SAMPLE)
				{//断相次数
					mpWriteDx(wMPNo,0,pData1->AIMonSta.Other[0]+1);
					mpWriteDx(wMPNo,byPhase+1,pData1->AIMonSta.Other[byPhase+1]+1);
					//最近一次断相起始时间
					mpWriteDx(wMPNo,8,indw(MREG_Y2KSECS));
					mpWriteDx(wMPNo,9+byPhase,indw(MREG_Y2KSECS));
				}
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpErrPhaseDaemon
//	函数功能 : 测量点电压电流逆相序
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月27日
//	返 回 值 : void
//	参数说明 : BYTE wMPNo
///////////////////////////////////////////////////////////////
void mpErrPhaseDaemon(WORD wMPNo)
{//逆相序告警//byType--0电压逆相序，1--电流逆相序
#if 0	
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
BYTE byStatus,byTmp=1;
DWORD Para[12], byI;
WORD wI;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if((p->mpData1[wNo].MPPara[29]&BIT31) == 0)
		return;
	if(pMP->byType == MP_SAMPLE)
		byTmp	= 1;
	for(byI=0;byI<2;byI++)
	{
#if(MD_GB2008)		
		if(!eventIsNeedRec(11))
		{
			pMPStatus->dwAlmFlag &= ~(1<<(ALMNO_ERRPHASE+byI));
			pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]	= 0;
			continue;
		}
#endif
		byStatus	= (BYTE)(p->mpData1[wNo].MPPara[29]&(1<<byI));		
		if(pMPStatus->dwAlmFlag & (1<<(ALMNO_ERRPHASE+byI)))
		{
			if(byStatus == 0)
			{
				pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]++;
				if(pMPStatus->AlmPara[ALMNO_ERRPHASE+byI] >= byTmp)
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					for(wI=0;wI<6;wI++)
						Para[2+wI]	= pData2->AI.YC[19+wI];
					Para[8]	= p->mpData1[wNo].RCIXL.CI[0];
					WriteEvent(11,OFF,Para,9);
					pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]	= 0;
					pMPStatus->dwAlmFlag	&= ~(1<<(ALMNO_ERRPHASE+byI));
				}
			}
			else
				pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]	= 0;
		}
		else 
		{
			if(byStatus)
			{
				pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]++;
				if(pMPStatus->AlmPara[ALMNO_ERRPHASE+byI] >= byTmp)
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					for(wI=0;wI<6;wI++)
						Para[2+wI]	= pData2->AI.YC[19+wI];
					pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]	= 0;
					if(byI == 0)
					{//电压逆相序						
						if((p->mpData2[wNo].AI.YC[0] > 3800)
							&&(p->mpData2[wNo].AI.YC[2] > 3800))
						{
							if(pMP->byType == MP_SAMPLE)
							{
								if((MTP_JC != MJC_33)
									&&(p->mpData2[wNo].AI.YC[1] < 3800))
								{									
									continue;
								}
							}
							else if(pCfgEx->byConnectMode != 0x33)
							{
								if(p->mpData2[wNo].AI.YC[1] < 3800)
								{
									continue;
								}	
							}
							Para[8]	= p->mpData1[wNo].RCIXL.CI[0];
							WriteEvent(11,ON,Para,9);
							pMPStatus->dwAlmFlag	|= (1<<(ALMNO_ERRPHASE+byI));
						}
					}
					else
					{//电流逆相序
						if((p->mpData2[wNo].AI.YC[3] > 15)
							&&(p->mpData2[wNo].AI.YC[5] > 15))
						{
							if(pMP->byType == MP_SAMPLE)
							{
								if((MTP_JC != MJC_33)
									&&(p->mpData2[wNo].AI.YC[4] < 15))
								{
									continue;
								}
							}
							else if(pCfgEx->byConnectMode != 0x33)
							{
								if(p->mpData2[wNo].AI.YC[4] < 15)
								{
									continue;
								}	
							}
							Para[8]	= p->mpData1[wNo].RCIXL.CI[0];
							WriteEvent(11,ON,Para,9);
							pMPStatus->dwAlmFlag	|= (1<<(ALMNO_ERRPHASE+byI));
						}
					}
				}
			}
			else
				pMPStatus->AlmPara[ALMNO_ERRPHASE+byI]	= 0;
		}
	}
#endif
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
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData1 *pData1;
TMPData2 *pData2;
TMPStatus *pMPStatus;
#if(GB_RULE==GB_FK376_1)
short nTmp;
#endif
DWORD Para[12];
int wStartI,wPer_Max,wDefault_On,wDefault_Off,wIav=0, wImax=0;
BYTE byI,byTmpOn=1,byTmpOff=1;
int dwResPer = 10000; //0.01%
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
    #if(!MOS_MSVC)
	wImax=abs(pData2->AI.YC[3]);
	#endif
	wPer_Max	= mpGetIUnbal(wMPNo);
	if(0xEEEE == wPer_Max)
		return;
	if(pMP->byType == MP_SAMPLE)
		byTmpOn = byTmpOff = 1;
	for(byI=0;byI<3;byI++)
	{
		if(pCfgEx->byConnectMode == 0x33 && byI==1 )
			continue;
		if(pData2->AI.YC[byI+3] < 0)
			wIav	+= (WORD)(0-pData2->AI.YC[byI+3]);
		else
			wIav	+= (WORD)pData2->AI.YC[byI+3];
#if(!MOS_MSVC)
		if ( wImax<abs(pData2->AI.YC[byI+3]) )
		{
			wImax = abs(pData2->AI.YC[byI+3]);
		}
#endif
	}
	if(pCfgEx->wI_Rated == 0)
		wStartI	= 5000;
	else
		wStartI	= pCfgEx->wI_Rated;
	if(pCfgEx->byConnectMode == 0x33)
	{
		wDefault_On		= 3000;
		wDefault_Off	= 2500;
		wIav			/= 2;
	}
	else // if(pMP->byConnectMode == 0x34)
	{
		wDefault_On		= 5000;
		wDefault_Off	= 4000;
		wIav			/= 3;
	}
	if(pCfgEx->wPer_IUnbalOn)
		wDefault_On	= pCfgEx->wPer_IUnbalOn;
	wDefault_Off	= (wDefault_On*8)/10;
	wStartI	/= 5;				//20%额定电流
	if(wIav < wStartI)
		wPer_Max	= 0;
//#if(MUSER == MAR_HU_BEI)
//	pMP->byHBUnILmt = DEFAULT_VAL(pMP->byHBUnILmt,2);//默认2%
//	wStartI = DEFAULT_VAL(pMP->wI_Rated_CON, 1500);
//	wStartI	= (wStartI*pMP->byHBUnILmt)/100; //额定电流(1.5A)*byHBUnILmt
//	if(wImax < wStartI)
//		return; //小于门限电流不判断不平衡
//
//	byTmpOn = byTmpOff = DEFAULT_VAL(pMP->byHBMin_Con,5);
//#endif
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_IUNBAL))
	{//电流不平衡ing		
#if(GB_RULE==GB_FK376_1)
		nTmp = pCfgEx->wIUnbal_ResPer;
		if(nTmp < 0)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(min(dwResPer,nTmp), dwResPer);
#endif
		if(wPer_Max < wDefault_On*dwResPer/10000)
		{
			pMPStatus->AlmPara[ALMNO_IUNBAL]++;
#if(GB_RULE==GB_FK376_1)
			byTmpOff = pCfgEx->byIUnbal_Min;
#endif
			if(pMPStatus->AlmPara[ALMNO_IUNBAL] >= byTmpOff)
			{//告警
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_IUNBAL);
				pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= BIT1;
				Para[3]	= mpGetVUnbal(wMPNo);
				Para[4]	= wPer_Max;
				for(byI=0;byI<6;byI++)
				{
					Para[5+byI]	= pData2->AI.YC[byI];
				}
				WriteEvent(17,OFF,Para,11);
			}
		}
		else
		{
			pData1->AIDaySta.Other[35]++;
			pData1->AIMonSta.Other[35]++;
			pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
		}
	}
	else 
	{//电流不平衡检测ing
		if(wPer_Max >= wDefault_On)
		{
			pData1->AIDaySta.Other[35]++;
			pData1->AIMonSta.Other[35]++;
			pMPStatus->AlmPara[ALMNO_IUNBAL]++;
#if(GB_RULE==GB_FK376_1)
			byTmpOn = pCfgEx->byIUnbal_Min;
#endif
			if(pMPStatus->AlmPara[ALMNO_IUNBAL] >= byTmpOn)
			{//告警
				pMPStatus->dwAlmFlag	|= (1<<ALMNO_IUNBAL);
				pMPStatus->AlmPara[ALMNO_IUNBAL]	= 0;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= BIT1;
				Para[3]	= mpGetVUnbal(wMPNo);
				Para[4]	= wPer_Max;
				for(byI=0;byI<6;byI++)
				{
					Para[5+byI]	= pData2->AI.YC[byI];
				}
				WriteEvent(17,ON,Para,11);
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
DWORD Para[12];
WORD wPer_Max;
BYTE byI,byTmp=1;
int dwResPer = 10000; //0.01%
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
#if(GB_RULE==GB_FK376_1)
short nTmp;
#endif
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	CHECKPTR0(pData2);
	if(pCfgEx->wPer_VUnbalOn == 0)
		return;
	wPer_Max	=	mpGetVUnbal(wMPNo);
	if(0xEEEE == wPer_Max)
		return;
	byTmp		= 1;//wfg (BYTE)(pSysCfg->byMin_Gather+1);
	byTmp		= min(byTmp,15);
//#if(MUSER == MAR_HU_BEI)
//	byTmp = DEFAULT_VAL(pMP->byHBMin_Con,5);
//#endif
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_VUNBAL))
	{//电压不平衡ing		
#if(GB_RULE==GB_FK376_1)
		nTmp	= pCfgEx->wVUnbal_ResPer;
		if(nTmp < 0)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(min(dwResPer,nTmp), dwResPer);
#endif
		if(wPer_Max < pCfgEx->wPer_VUnbalOn*dwResPer/10000)
		{
			pMPStatus->AlmPara[ALMNO_VUNBAL]++;
#if(GB_RULE==GB_FK376_1)
			byTmp = pCfgEx->byVUnbal_Min;
#endif
			if(pMPStatus->AlmPara[ALMNO_VUNBAL] >= byTmp)
			{//告警恢复
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_VUNBAL);
				pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= BIT0;
				Para[3]	= wPer_Max;
				Para[4]	= mpGetIUnbal(wMPNo);
				for(byI=0;byI<6;byI++)
					Para[5+byI]	= pData2->AI.YC[byI];
				WriteEvent(17,OFF,Para,11);
			}
		}
		else
		{
			pData1->AIDaySta.Other[34]++;
			pData1->AIMonSta.Other[34]++;
			pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
		}
	}
	else 
	{//电压不平衡检测ing
		if(wPer_Max >= pCfgEx->wPer_VUnbalOn)
		{
			pData1->AIDaySta.Other[34]++;
			pData1->AIMonSta.Other[34]++;
			pMPStatus->AlmPara[ALMNO_VUNBAL]++;
#if(GB_RULE==GB_FK376_1)
			byTmp = pCfgEx->byVUnbal_Min;
#endif
			if(pMPStatus->AlmPara[ALMNO_VUNBAL] >= byTmp)
			{//告警发生
				pMPStatus->dwAlmFlag	|= (1<<ALMNO_VUNBAL);
				pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= BIT0;
				Para[3]	= wPer_Max;
				Para[4]	= mpGetIUnbal(wMPNo);
				for(byI=0;byI<6;byI++)
					Para[5+byI]	= pData2->AI.YC[byI];
				WriteEvent(17,ON,Para,11);
			}
		}
		else
			pMPStatus->AlmPara[ALMNO_VUNBAL]	= 0;
	}
}

void mpVoverDaemon(WORD wMPNo,BYTE byPhase)
{//电压过负荷
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
DWORD dwTmp=1;//wfg (pSysCfg->byMin_Gather+1);
DWORD Para[8];
#if(GB_RULE==GB_FK376_1)
short nTmp;
#endif
WORD wV,wVmin;
BYTE byOffset=(BYTE)(ALMNO_GV+byPhase);
DWORD dwResPer = 10000;	//0.01%
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if(pCfgEx->wV_Rated == 0)
		return;
	if(pMP->byType == MP_SAMPLE)
		dwTmp	= 1;
	dwTmp	= min(dwTmp,15);
	wV		= (WORD)pData2->AI.YC[byPhase];
	if(pMPStatus->dwAlmFlag & (1<<byOffset))
	{
#if(GB_RULE==GB_FK376_1)
		nTmp	= pCfgEx->wVOver_ResPer;
		if(nTmp < 0 )
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(nTmp, dwResPer);
#endif
		if((wV < pCfgEx->wV_Over*dwResPer/10000)&&(wV > 2000))
		{//过压恢复
			pMPStatus->AlmPara[byOffset]+=0x10000;
#if(GB_RULE==GB_FK376_1)
			dwTmp = pCfgEx->byVOver_Min;
#endif
			if(HIWORD(pMPStatus->AlmPara[byOffset]) >= dwTmp)
			{
				pMPStatus->dwAlmFlag &= ~(1<<byOffset);
				pMPStatus->AlmPara[byOffset]&=0xFFFF;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0x40;
				Para[3]	= pData2->AI.YC[0];
				Para[4]	= pData2->AI.YC[1];
				Para[5]	= pData2->AI.YC[2];
				WriteEvent(24,OFF,Para,6);
			}
		}
		else
			pMPStatus->AlmPara[byOffset]&=0xFFFF;
	}
	else if(pMPStatus->dwAlmFlag2 & (1<<byOffset))
	{
		if(pCfgEx->wV_Lack == 0)
			wVmin	= (7*pCfgEx->wV_Rated)/10;	//70%额定电压(欠压门限)
		else
			wVmin	= pCfgEx->wV_Lack;	
#if(GB_RULE==GB_FK376_1)
		nTmp	= pCfgEx->wVLack_ResPer;
		if(nTmp < 10000)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(nTmp, dwResPer);
#endif
		if(wV > wVmin*dwResPer/10000)
		{//欠压恢复
			pMPStatus->AlmPara[byOffset]++;
#if(GB_RULE==GB_FK376_1)
			dwTmp = pCfgEx->byVLack_Min;
#endif
			if(LOWORD(pMPStatus->AlmPara[byOffset]) >= dwTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0x80;
				Para[3]	= pData2->AI.YC[0];
				Para[4]	= pData2->AI.YC[1];
				Para[5]	= pData2->AI.YC[2];
				WriteEvent(24,OFF,Para,6);
				pMPStatus->dwAlmFlag2 &= ~(1<<byOffset);
				pMPStatus->AlmPara[byOffset]&= 0xFFFF0000;
			}
		}
		else
			pMPStatus->AlmPara[byOffset]&= 0xFFFF0000;
	}
	else 
	{
		if(pCfgEx->wV_Lack == 0)
			wVmin	= (7*pCfgEx->wV_Rated)/10;	//70%额定电压(欠压门限)
		else
			wVmin	= pCfgEx->wV_Lack;	
		if((wV < wVmin)&&(wV > 2000))
		{//欠压事件发生
			pMPStatus->AlmPara[byOffset]++;
#if(GB_RULE==GB_FK376_1)
			dwTmp = pCfgEx->byVLack_Min;
#endif
			if(LOWORD(pMPStatus->AlmPara[byOffset]) >= dwTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0x80;
				Para[3]	= pData2->AI.YC[0];
				Para[4]	= pData2->AI.YC[1];
				Para[5]	= pData2->AI.YC[2];
				WriteEvent(24,ON,Para,6);
				pMPStatus->AlmPara[byOffset]&= 0xFFFF0000;
				pMPStatus->dwAlmFlag2		|= (1<<byOffset);
			}
		}
		else 
		{
			pMPStatus->AlmPara[byOffset]&= 0xFFFF0000;
			if((wV > pCfgEx->wV_Over)&&pCfgEx->wV_Over&&(wV>2000))
			{//过压发生
				pMPStatus->AlmPara[byOffset]+=0x10000;
#if(GB_RULE==GB_FK376_1)
				dwTmp = pCfgEx->byVOver_Min;
#endif
				if(HIWORD(pMPStatus->AlmPara[byOffset]) >= dwTmp)
				{
					pMPStatus->AlmPara[byOffset] &= 0xFFFF;
					pMPStatus->dwAlmFlag		|= (1<<byOffset);
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= (1<<byPhase)|0x40;
					Para[3]	= pData2->AI.YC[0];
					Para[4]	= pData2->AI.YC[1];
					Para[5]	= pData2->AI.YC[2];
					WriteEvent(24,ON,Para,6);
				}
			}
			else
				pMPStatus->AlmPara[byOffset]&= 0xFFFF;
		}
	}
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
{//电流过负荷
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
TMP *pMP=pGetMP(wMPNo);
short nTmp;
DWORD Para[6];
int dwResPer = 10000; //0.01%
WORD wTmp=1;//wfg (WORD)(pSysCfg->byMin_Gather+1);
long nI;
BYTE byOffset=(BYTE)(ALMNO_GL+byPhase);
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if((0 == pCfgEx->wI_Rated)||((pData2->AI.dwFlagValid & (BIT3<<byPhase)) == 0))
		return;
#if(MD_GB2008)
	if(!eventIsNeedRec(25))
	{
		pMPStatus->dwAlmFlag &= ~(1<<byOffset);
		pMPStatus->AlmPara[byOffset]	= 0;
		return;
	}
#endif
	if(pMP->byType == MP_SAMPLE)
		wTmp	= 1;
	wTmp	= min(wTmp,15);
	if(pData2->AI.YC[byPhase+3] < 0)
		nI	= -pData2->AI.YC[byPhase+3];
	else
		nI	= pData2->AI.YC[byPhase+3];
	if(pMPStatus->dwAlmFlag & (1<<byOffset))
	{//已发生了越上上限事件
		nTmp	= pCfgEx->wIOver2_ResPer;
		if(nTmp < 0)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(nTmp, dwResPer);
		if(nI < pCfgEx->wI_Over*dwResPer/10000)
		{
			pMPStatus->AlmPara[byOffset]	+= 0x10000;
			wTmp = pCfgEx->byIOver2_Min;
			if(HIWORD(pMPStatus->AlmPara[byOffset]) >= wTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase) | 0x40;
				Para[3]	= pData2->AI.YC[3];
				Para[4]	= pData2->AI.YC[4];
				Para[5]	= pData2->AI.YC[5];
				WriteEvent(25,OFF,Para,6);
				pMPStatus->AlmPara[byOffset]	&= 0xFFFF;
				pMPStatus->dwAlmFlag &= ~(1<<byOffset);
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	&= 0xFFFF;
	}
	else if(pMPStatus->dwAlmFlag2 & (1<<byOffset))
	{//已发生了越上限事件
		nTmp	= pCfgEx->wIOver_ResPer;
		if(nTmp < 0)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(nTmp, dwResPer);
		if(nI < pCfgEx->wI_Rated*dwResPer/10000)
		{
			pMPStatus->AlmPara[byOffset]++;
			wTmp = pCfgEx->byIOver_Min;
			if(LOWORD(pMPStatus->AlmPara[byOffset]) >= wTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase) | 0x80;
				Para[3]	= pData2->AI.YC[3];
				Para[4]	= pData2->AI.YC[4];
				Para[5]	= pData2->AI.YC[5];
				WriteEvent(25,OFF,Para,6);
				pMPStatus->AlmPara[byOffset]	&= 0xFFFF0000;
				pMPStatus->dwAlmFlag2 &= ~(1<<byOffset);
			}
		}
		else if((pCfgEx->wI_Over>=pCfgEx->wI_Rated) && (nI >= pCfgEx->wI_Over))
		{//越上上限
			pMPStatus->AlmPara[byOffset]	+= 0x10000;
			wTmp = pCfgEx->byIOver2_Min;
		if(HIWORD(pMPStatus->AlmPara[byOffset]) >= wTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase) | 0x40;
				Para[3]	= pData2->AI.YC[3];
				Para[4]	= pData2->AI.YC[4];
				Para[5]	= pData2->AI.YC[5];
				WriteEvent(25,ON,Para,6);
				pMPStatus->AlmPara[byOffset]	&= 0xFFFF;
				pMPStatus->dwAlmFlag |= (1<<byOffset);
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
	}
	else
	{
		if(nI >= pCfgEx->wI_Rated)
		{//越上限(额定电流)
			pMPStatus->AlmPara[byOffset]++;
			wTmp = pCfgEx->byIOver_Min;
			if(LOWORD(pMPStatus->AlmPara[byOffset]) >= wTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase) | 0x80;
				Para[3]	= pData2->AI.YC[3];
				Para[4]	= pData2->AI.YC[4];
				Para[5]	= pData2->AI.YC[5];
				WriteEvent(25,ON,Para,6);
				pMPStatus->AlmPara[byOffset]	&= 0xFFFF0000;
				pMPStatus->dwAlmFlag2 |= (1<<byOffset);
			}
			if((pCfgEx->wI_Over>=pCfgEx->wI_Rated) && (nI >= pCfgEx->wI_Over))
			{//越上上限
				pMPStatus->AlmPara[byOffset]	+= 0x10000;
				wTmp = pCfgEx->byIOver2_Min;
				if(HIWORD(pMPStatus->AlmPara[byOffset]) >= wTmp)
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= (1<<byPhase) | 0x40;
					Para[3]	= pData2->AI.YC[3];
					Para[4]	= pData2->AI.YC[4];
					Para[5]	= pData2->AI.YC[5];
					WriteEvent(25,ON,Para,6);
					pMPStatus->AlmPara[byOffset]	&= 0xFFFF;
					pMPStatus->dwAlmFlag |= (1<<byOffset);
				}
			}
			else
				pMPStatus->AlmPara[byOffset]	&= 0xFFFF;
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
	}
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
#if 0
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
TMP *pMP=pGetMP(wMPNo);
BYTE byStatus;
BYTE byI;
DWORD Para[10];
WORD wI;
BYTE byTmp,byOffset;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if(((pData2->AI.dwFlagValid & (BIT3<<byPhase)) == 0)
		||((p->mpData1[wNo].MPPara[24] & BIT31) == 0))
		return;
	byStatus= (BYTE)p->mpData1[wNo].MPPara[24];
	if(pMP->byType == MP_SAMPLE)
		byTmp	= 1;
	else
		byTmp	= 1;//wfg min((pSysCfg->byMin_Gather+1),15);
//#if(MUSER == MAR_HU_BEI)
//	byTmp = DEFAULT_VAL(pMP->byHBMin_Con,5);
//#endif
	byOffset= (BYTE)(ALMNO_ERRPOLAR+byPhase);	
	if(pData2->AI.YC[3+byPhase] < 0)
		wI	= (WORD)(0-pData2->AI.YC[3+byPhase]);
	else
		wI	= (WORD)pData2->AI.YC[3+byPhase];
	if(pMPStatus->dwAlmFlag & (1<<byOffset))
	{//根据645规约状态字判断
		if((wI < 5)||((byStatus&(1<<byPhase))==0))
		{
			pMPStatus->AlmPara[byOffset]++;
			if(pMPStatus->AlmPara[byOffset] >= byTmp)
			{
				pMPStatus->dwAlmFlag	&= ~(1<<byOffset);
				pMPStatus->AlmPara[byOffset]	= 0;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0xC0;
				for(byI=0;byI<6;byI++)
					Para[3+byI]	= pData2->AI.YC[byI];
				Para[9]	= p->mpData1[wNo].RCIXL.CI[0];
				WriteEvent(9,OFF,Para,10);
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
	}
	else 
	{
		if((wI > 50)&&(byStatus&(1<<byPhase)))
		{
			pMPStatus->AlmPara[byOffset]++;
			if(pMPStatus->AlmPara[byOffset] >= byTmp)
			{
				pMPStatus->dwAlmFlag	|= 1<<byOffset;
				pMPStatus->AlmPara[byOffset] = 0;	
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= (1<<byPhase)|0xC0;
				for(byI=0;byI<6;byI++)
					Para[3+byI]	= pData2->AI.YC[byI];
				Para[9]	= p->mpData1[wNo].RCIXL.CI[0];
				WriteEvent(9,ON,Para,10);
			}
		}
		else
			pMPStatus->AlmPara[byOffset]	= 0;
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpLoadOverDaemon
//	函数功能 : 负荷过载、视在功率越限事件判断
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月26日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void mpLoadOverDaemon(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPStatus *pMPStatus;
long nPower=0,nPower2=0;
DWORD dwTmp=1;//wfg pSysCfg->byMin_Gather+1;
long nPowerTmp;
TMPData1 *pMPData1;
DWORD Para[8];
int dwResPer = 10000;	//0.01%
#if(GB_RULE==GB_FK376_1)
short nTmp;
#endif
BYTE byI;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	pMPData1=&p->mpData1[wNo];
	if(pCfgEx->nPowerApparent_Max == 0)
		return;
	if(pMP->byType == MP_SAMPLE)
		dwTmp	= 1;
	dwTmp	= min(dwTmp,15);
//#if(MUSER == MAR_HU_BEI)
//	dwTmp = DEFAULT_VAL(pMP->byHBMin_Con,5);
//#endif
	if(pData2->AI.dwFlagValid & (1<<25))
		nPower = pData2->AI.YC[25];
	//.else
	{
		for(byI=0;byI<3;byI++)
		{
			if(byI == 1)
			{
				if(pCfgEx->byConnectMode == 0x33)
					continue;
			}
			if((DWORD)(pData2->AI.dwFlagValid & (9<<byI)) == (DWORD)(9<<byI))
			{
				nPowerTmp	= pData2->AI.YC[byI]*pData2->AI.YC[byI+3];
				if(nPowerTmp < 0)
					nPower2	-= nPowerTmp;
				else
					nPower2	+= nPowerTmp;
			}
		}
		nPower2	/= 10000;//0.1W
		if(pData2->AI.dwFlagValid & BIT6)
		{
			if(pData2->AI.YC[6] > nPower)
				nPower2	= pData2->AI.YC[6];
		}
	}
	if (nPower<0)
		nPower=0-nPower;
	if (nPower2>nPower)
		nPower=nPower2;
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_POVER))
	{//越上上限ing
		pMPStatus->AlmPara[ALMNO_POVER]	+= 0x10000;		
		
#if(GB_RULE==GB_FK376_1)
		nTmp	= pCfgEx->wPAppOver2_ResPer;
		if(nTmp < 0)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(nTmp, dwResPer);
#endif
		if(nPower < pCfgEx->nPowerApparent_Max*dwResPer/10000)
		{//月上上限恢复
	#if(GB_RULE==GB_FK376_1)
			nTmp	= pCfgEx->wPAppOver_ResPer;
			if(nTmp <= 0)
				nTmp	+= 10000;
			else if(nTmp < 10000)
				nTmp =10000-nTmp;
			dwResPer = DEFAULT_VAL(nTmp, dwResPer);
	#endif
			if(nPower < pCfgEx->nPowerApparent_Rated*dwResPer/10000)
			{//越上限恢复
				pMPStatus->AlmPara[ALMNO_POVER]++;
#if(GB_RULE==GB_FK376_1)
				dwTmp = pCfgEx->byPAppOver_Min;
#endif
				if(LOWORD(pMPStatus->AlmPara[ALMNO_POVER]) >= dwTmp)
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= 0x80;
					Para[3]	= nPower;
					Para[4]	= pCfgEx->nPowerApparent_Rated;
					WriteEvent(26,OFF,Para,5);
					pMPStatus->dwAlmFlag2	&= ~(1<<ALMNO_POVER);
					pMPStatus->AlmPara[ALMNO_POVER] = 0;
				}
			}
			else
			{
				pMPData1->AIDaySta.Other[36]++;	
				pMPData1->AIMonSta.Other[36]++;
				pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF0000;
			}
	
			pMPStatus->AlmPara[ALMNO_POVER]	+= 0x10000;

#if(GB_RULE==GB_FK376_1)
			dwTmp = pCfgEx->byPAppOver2_Min;
#endif
			if(HIWORD(pMPStatus->AlmPara[ALMNO_POVER]) >= dwTmp)
			{
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_POVER);
				pMPStatus->AlmPara[ALMNO_POVER] &= 0xFFFF;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= 0x40;
				Para[3]	= nPower;
				Para[4]	= pCfgEx->nPowerApparent_Max;
				WriteEvent(26,OFF,Para,5);
			}
		}
		else
		{
			pMPData1->AIDaySta.Other[37]++;	
			pMPData1->AIMonSta.Other[37]++;
			pMPData1->AIDaySta.Other[36]++;	
			pMPData1->AIMonSta.Other[36]++;
			pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF;
		}
	}
	else if(pMPStatus->dwAlmFlag2 & (1<<ALMNO_POVER)) 
	{//越上限ing		
#if(GB_RULE==GB_FK376_1)
		nTmp	= pCfgEx->wPAppOver2_ResPer;
		if(nTmp < 0)
			nTmp	+= 10000;
		else if(nTmp < 10000)
			nTmp =10000-nTmp;
		dwResPer = DEFAULT_VAL(nTmp, dwResPer);
#endif
		if(nPower < pCfgEx->nPowerApparent_Rated*dwResPer/10000)
		{//越上限恢复
			pMPStatus->AlmPara[ALMNO_POVER]++;
#if(GB_RULE==GB_FK376_1)
			dwTmp = pCfgEx->byPAppOver_Min;
#endif
			if(LOWORD(pMPStatus->AlmPara[ALMNO_POVER]) >= dwTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= 0x80;
				Para[3]	= nPower;
				Para[4]	= pCfgEx->nPowerApparent_Rated;
				WriteEvent(26,OFF,Para,5);
				pMPStatus->dwAlmFlag2	&= ~(1<<ALMNO_POVER);
				pMPStatus->AlmPara[ALMNO_POVER] = 0;
			}
		}
		else
		{
			pMPData1->AIDaySta.Other[36]++;	
			pMPData1->AIMonSta.Other[36]++;
			pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF0000;
			if(nPower > pCfgEx->nPowerApparent_Max)	
			{//越上上限
				pMPData1->AIDaySta.Other[37]++;	
				pMPData1->AIMonSta.Other[37]++;
				pMPStatus->AlmPara[ALMNO_POVER]	+= 0x10000;
#if(GB_RULE==GB_FK376_1)
				dwTmp = pCfgEx->byPAppOver2_Min;
#endif
				if(HIWORD(pMPStatus->AlmPara[ALMNO_POVER]) >= dwTmp)
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= 0x40;
					Para[3]	= nPower;
					Para[4]	= pCfgEx->nPowerApparent_Max;
					WriteEvent(26,ON,Para,5);
					pMPStatus->dwAlmFlag |= (1<<ALMNO_POVER);
					pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF;
				}
			}
			else
				pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF;
		}
	}
	else 
	{//检测越限ing
		if(nPower > pCfgEx->nPowerApparent_Rated)
		{//越上限
			pMPData1->AIDaySta.Other[36]++;	
			pMPData1->AIMonSta.Other[36]++;
			pMPStatus->AlmPara[ALMNO_POVER]++;
#if(GB_RULE==GB_FK376_1)
				dwTmp = pCfgEx->byPAppOver_Min;
#endif
			if(LOWORD(pMPStatus->AlmPara[ALMNO_POVER]) >= dwTmp)
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= 0x80;
				Para[3]	= nPower;
				Para[4]	= pCfgEx->nPowerApparent_Rated;
				WriteEvent(26,ON,Para,5);
				pMPStatus->dwAlmFlag2 |= (1<<ALMNO_POVER);
				pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF0000;
			}
			if(nPower > pCfgEx->nPowerApparent_Max)	
			{//越上上限
				pMPData1->AIDaySta.Other[37]++;	
				pMPData1->AIMonSta.Other[37]++;
				pMPStatus->AlmPara[ALMNO_POVER]	+= 0x10000;
#if(GB_RULE==GB_FK376_1)
				dwTmp = pCfgEx->byPAppOver2_Min;
#endif
				if(HIWORD(pMPStatus->AlmPara[ALMNO_POVER]) >= dwTmp)
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= 0x40;
					Para[3]	= nPower;
					Para[4]	= pCfgEx->nPowerApparent_Max;
					WriteEvent(26,ON,Para,5);
					pMPStatus->dwAlmFlag |= (1<<ALMNO_POVER);
					pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF;
				}
			}
			else
				pMPStatus->AlmPara[ALMNO_POVER]	&= 0xFFFF;
		}
		else
			pMPStatus->AlmPara[ALMNO_POVER]	= 0;
	}
}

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
DWORD dwTime,dwMaxTime;
TMPStatusEx *pMPStatus=&p->mpStatusEx[wMPNo-MP_STARTNO];
TSysCfg *pSysCfg=&gSysCfg;
DWORD Para[6];
TMP *pMP=pGetMP(wMPNo);
TMP *pMP2;
WORD wI;
WORD wNo=MP2PubDev(wMPNo);
	
	CHECKPTR0(pMP);
	dwTime		= (gdwRunCount-p->mpDataEx2[wMPNo-MP_STARTNO].dwLastOKTime)/1000;
	if(pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjInterval)
		dwMaxTime = pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjInterval*180-60;
	else
		dwMaxTime = 180;//3分钟
	//加入载波表最大超时
	if(pMP->Cfg.Met.byPortNo == 0) //交采
		return;
	if(pMP->Cfg.Met.byPortNo == PORT_ZB)
		dwMaxTime	= 1440*3;
	if((dwTime < dwMaxTime)
		||(p->mpDataEx2[wMPNo-MP_STARTNO].OldTxNum	== p->mpDataEx2[wMPNo-MP_STARTNO].TxNum))
		return;
	if(wNo < MAX_MULTIMETER_NUM)
	{
		InitStopAlmStatus2(wMPNo);
		memset(p->mpData1[wNo].RCIXL.FlagCIValid,0,sizeof(DWORD)*2);
		p->mpData1[wNo].RCIXL.dwFlagXLValid	= 0;
		p->mpData2[wNo].AI.dwFlagValid		= 0;
		memset(p->mpData2[wNo].AI.FlagXBValid,0,sizeof(DWORD)*8);
	}
	pMPStatus->dwYXFlag |= (BIT30|BIT31);
#if(MD_GB2008)
	if( eventIsNeedRec(31) )
	{
		Para[0]	= indw(MREG_Y2KSECS);
		Para[1]	= wMPNo;
		if(pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjInterval)
			Para[2]	= Para[0]-pSysCfg->CJCfg[pMP->Cfg.Met.byPortNo-1].byCjInterval*180;
		else
			Para[2]	= Para[0]-180;
		if(wNo < MAX_MULTIMETER_NUM)
		{
			Para[3]	= p->mpData1[wNo].RCIXL.CI[0];
			Para[4]	= p->mpData1[wNo].RCIXL.CI[10];
		}
		else 
		{
			wNo=MP2VipDev(wMPNo);
			if(wNo < MAX_ZBMULTIMETER_NUM)
			{
				Para[3]	= p->mpVipMetData1[wNo].RVipMPCIXL.CI[0];
				Para[4]	= p->mpVipMetData1[wNo].RVipMPCIXL.CI[5];
				//p->mpVipMetData1[wNo].RVipMPCIXL.dwValidFlag	= 0;
				memset(p->mpVipMetData1[wNo].RVipMPCIXL.dwValidFlag,0,sizeof(DWORD)*2);
			}
			else
			{
				Para[3]	= p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.CI[0];
				Para[4]	= 0xEEEE;
				//p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.dwValidFlag	= 0;
			}
		}
		WriteEvent(31,ON,Para,5);
	}
	if( eventIsNeedRec(21) )
	{
		pMP	= pGetMP(wMPNo);
		for(wI=MP_STARTNO;wI<MAX_MP_NUM;wI++)
		{
			if(wI != wMPNo)
			{
				pMP2	= pGetMP(wI);
				if(pMP2->byValid == 0)
					continue;
				if((pMP2->byType == MP_METER)
					&&(pMP->Cfg.Met.byPortNo == pMP2->Cfg.Met.byPortNo))
				{
					if((p->mpStatusEx[wI-MP_STARTNO].dwYXFlag & BIT30) == 0)
						return;
				}
			}
		}
		Para[0]	= indw(MREG_Y2KSECS);
		Para[1]	= 4;
		WriteEvent(21,ON,Para,2);
	}
#endif
}

void mpI0Daemon(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData1 *pData1;
TMPData2 *pData2;
TMPStatus *pMPStatus;
WORD wIRated,wIAlmOn,wIAlmOff;
BYTE byMinOn=15,byMinOff=15;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	if(pMP->byType != MP_SAMPLE && (pMP->Cfg.Met.wDrvID!=28) )
	{//交采或2007规约判断零序电流
		return;
	}
	pData1=&p->mpData1[wNo];
	pData2=&p->mpData2[wNo];
	pMPStatus=&p->mpData1[wNo].MPStatus;
	if(pCfgEx->wI_Rated)
		wIRated	= pCfgEx->wI_Rated;
	else
		wIRated	= 5000;
	byMinOff = byMinOn = pCfgEx->byI0Over_Min;
	wIAlmOn  = pCfgEx->wI_MaxPhase0;
	wIAlmOff = 	pCfgEx->wI_MaxPhase0*pCfgEx->wI0Over_ResPer/10000;
	if(pMPStatus->dwAlmFlag & (1<<ALMNO_IOERR))
	{//告警恢复判断		
		if(pData2->AI.YC[18] < wIAlmOff)
		{
			pMPStatus->AlmPara[ALMNO_IOERR]++;
			if(pMPStatus->AlmPara[ALMNO_IOERR] >= byMinOff)
			{//告警
				pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_IOERR);
				pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
			}
		}
		else
		{
			pData1->AIDaySta.Other[62]++;
			pData1->AIMonSta.Other[62]++;
			pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
		}
	}
	else 
	{
		if(pData2->AI.YC[18] > wIAlmOn)
		{
			pData1->AIDaySta.Other[62]++;
			pData1->AIMonSta.Other[62]++;
			pMPStatus->AlmPara[ALMNO_IOERR]++;
			if(pMPStatus->AlmPara[ALMNO_IOERR] >= byMinOn)
			{//告警
				pMPStatus->dwAlmFlag	|= (1<<ALMNO_IOERR);
				pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
			}
		}
		else
			pMPStatus->AlmPara[ALMNO_IOERR]	= 0;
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
//TMP *pMP=pGetMP(wMPNo);
TMPSData *p=gMPSData;
TMPData2 *pData2;
#if(GB_RULE==GB_FK376_1)
TMPAIDaySta *pDayAI;
TMPAIMonSta *pMonAI;
BYTE byI;
#endif
int wVav,wPer_Max=0;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return 0xEEEE;
	pData2=&p->mpData2[wNo];
#if(GB_RULE==GB_FK376_1)
	pDayAI=&p->mpData1[wNo].AIDaySta;
	pMonAI=&p->mpData1[wNo].AIMonSta;
#endif
	if(pCfgEx->byConnectMode == 0x33)
	{
		if((pData2->AI.dwFlagValid&0x5) != 0x05)
			return 0xEEEE;
#if(GB_RULE==GB_FK376_1)//(max-min)/max
		wVav	= max(pData2->AI.YC[0],pData2->AI.YC[2]);
		wPer_Max = min(pData2->AI.YC[0],pData2->AI.YC[2]);
		wPer_Max = wVav-wPer_Max;
#else
 		wVav	= (pData2->AI.YC[0]+pData2->AI.YC[2])/2;
 		if(pData2->AI.YC[0] > wVav)
 			wPer_Max	= pData2->AI.YC[0] - wVav;
 		else
 			wPer_Max	= pData2->AI.YC[2] - wVav;
#endif
	}
	else // if(pMP->byConnectMode == 0x34)
	{
		if((pData2->AI.dwFlagValid&0x07) != 0x07)
			return 0xEEEE;
#if(GB_RULE==GB_FK376_1)//(max-min)/max
		wPer_Max = wVav = pData2->AI.YC[0];
		for(byI=1;byI<3;byI++)
		{
			if(pData2->AI.YC[byI] > wVav)
				wVav = pData2->AI.YC[byI];//最大
			if(pData2->AI.YC[byI] < wPer_Max)
				wPer_Max = pData2->AI.YC[byI];//最小
		}
		wPer_Max = wVav-wPer_Max;
// #else
// 		wVav	= (pData2->AI.YC[0]+pData2->AI.YC[1]+pData2->AI.YC[2])/3;
// 		for(byI=0;byI<3;byI++)
// 		{
// 			if(pData2->AI.YC[byI] > wVav)
// 				wTmp	= (WORD)(pData2->AI.YC[byI] - wVav);
// 			else
// 				wTmp	= (WORD)(wVav - pData2->AI.YC[byI]);
// 			if(wTmp > wPer_Max)
// 				wPer_Max	= wTmp;
//		}
#endif
	}
	if(wVav)
	{
		wPer_Max	= (wPer_Max*10000)/wVav;	
#if(GB_RULE==GB_FK376_1)
		if(wPer_Max > (int)pDayAI->MM_BP[1].dwVal||(pDayAI->MM_BP[1].dwTime == 0))
		{
			pDayAI->MM_BP[1].dwVal = wPer_Max;
			pDayAI->MM_BP[1].dwTime = indw(MREG_Y2KSECS);
		}
		if(wPer_Max > (int)pMonAI->MM_BP[1].dwVal||(pMonAI->MM_BP[1].dwTime == 0))
		{
			pMonAI->MM_BP[1].dwVal = wPer_Max;
			pMonAI->MM_BP[1].dwTime = indw(MREG_Y2KSECS);
		}
#if(SEL_DEAL_HARMONY)
		pDayAI->MM_BP[5].dwVal = SortMaxToMin( wPer_Max, 16, &wUUnbalDay[0]);
		pMonAI->MM_BP[5].dwVal = SortMaxToMin( (WORD)pDayAI->MM_BP[5].dwVal, 3, &wUUnbalMon[0]);
#endif
#endif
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
#if(GB_RULE==GB_FK376_1)
TMPAIDaySta *pDayAI;
TMPAIMonSta *pMonAI;
#endif
#if(GB_RULE!=GB_FK376_1)
WORD wTmp;
#endif
WORD wIav,wPer_Max,I[3];
BYTE byI;
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return 0xEEEE;
	pData2=&p->mpData2[wNo];
#if(GB_RULE==GB_FK376_1)
	pDayAI=&p->mpData1[wNo].AIDaySta;
	pMonAI=&p->mpData1[wNo].AIMonSta;
#endif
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
#if(GB_RULE==GB_FK376_1)//(max-min)/max
		wIav	= max(I[0],I[2]);
		wPer_Max = min(I[0],I[2]);
		wPer_Max = wIav-wPer_Max;
#else
		wIav	= (WORD)((I[0]+I[2])/2);
		if(I[0] > wIav)
			wPer_Max	= (WORD)(I[0] - wIav);
		else
			wPer_Max	= (WORD)(I[2] - wIav);
#endif
	}
	else // if(pMP->byConnectMode == 0x34)
	{
		if((pData2->AI.dwFlagValid&0x38) != 0x38)
			return 0xEEEE;
#if(GB_RULE==GB_FK376_1)//(max-min)/max
		wPer_Max = wIav = I[0];
		for(byI=1;byI<3;byI++)
		{
			if(I[byI] > wIav)
				wIav = I[byI];//最大
			if(I[byI] < wPer_Max)
				wPer_Max = I[byI];//最小
		}
		wPer_Max = wIav-wPer_Max;
#else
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
#endif
	}
	if(wIav)
	{
		wPer_Max	= (wPer_Max*10000)/wIav;	
#	if(GB_RULE==GB_FK376_1)
		if(wPer_Max > pDayAI->MM_BP[0].dwVal||(pDayAI->MM_BP[0].dwTime == 0))
		{
			pDayAI->MM_BP[0].dwVal = wPer_Max;
			pDayAI->MM_BP[0].dwTime = indw(MREG_Y2KSECS);
		}
		if(wPer_Max > pMonAI->MM_BP[0].dwVal||(pMonAI->MM_BP[0].dwTime == 0))
		{
			pMonAI->MM_BP[0].dwVal = wPer_Max;
			pMonAI->MM_BP[0].dwTime = indw(MREG_Y2KSECS);
		}
#if(SEL_DEAL_HARMONY)
		pDayAI->MM_BP[4].dwVal = SortMaxToMin( wPer_Max, 16, &wIUnbalDay[0]);
		pMonAI->MM_BP[4].dwVal = SortMaxToMin( (WORD)pDayAI->MM_BP[4].dwVal, 3, &wIUnbalMon[0]);
#endif
#	endif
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
DWORD Para[6];
WORD wDevNo=MP2PubDev(wMPNo);
TMP *pMP=pGetMP(wMPNo);
BYTE byPortNo = 0;

	byPortNo = pMP->Cfg.Met.byPortNo - 1;
	if( byPortNo>=MAX_DWONPORT_NUM ) 
		return;
	p->mpDataEx2[wMPNo-MP_STARTNO].dwLastOKTime	= gdwRunCount;
	p->mpDataEx2[wMPNo-MP_STARTNO].OldTxNum	= p->mpDataEx2[wMPNo-MP_STARTNO].TxNum;
	if((pMPStatus->dwYXFlag & BIT30) == 0)
	{
		switch(HLBYTE(pMP->dwPortID))
		{
		case 1: gWPortStat |= BIT4;break;
		case 2: gWPortStat |= BIT5;break;
		case 3: gWPortStat |= BIT6;break;
		}
		return;
	}
	pMPStatus->dwYXFlag &= ~BIT30;//通信恢复
#if(MD_GB2008)
	Para[0]	= indw(MREG_Y2KSECS);
	Para[1]	= wMPNo;
	if(pSysCfg->CJCfg[byPortNo].byCjInterval)
		Para[2]	= Para[0]-pSysCfg->CJCfg[byPortNo].byCjInterval*180;
	else
		Para[2]	= Para[0]-300;
	if(wDevNo < MAX_MULTIMETER_NUM)
	{
		Para[3]	= p->mpData1[wDevNo].RCIXL.CI[0];
		Para[4]	= p->mpData1[wDevNo].RCIXL.CI[10];
	}
	else
	{
		wDevNo=MP2VipDev(wMPNo);
		if(wDevNo < MAX_ZBMULTIMETER_NUM)
		{
			Para[3]	= p->mpVipMetData1[wDevNo].RVipMPCIXL.CI[0];
			Para[4]	= p->mpVipMetData1[wDevNo].RVipMPCIXL.CI[10];
		}
		else
		{
			Para[3]	= p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.CI[0];
			Para[4]	= p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.CI[10];	
		}
	}
	WriteEvent(31,OFF,Para,5);
#endif
}
#endif
