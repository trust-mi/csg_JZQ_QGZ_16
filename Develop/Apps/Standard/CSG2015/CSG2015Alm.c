#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015Alm.c
//	文件功能 :南网2013规范告警处理
//	作    者 : jiangjianyue
//	创建时间 : 2015年3月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 : 负数未特殊处理
/*	历史记录 :
zd  2015年9月30日 修改终端上报事件时，格式处理问题 
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
typedef struct _TCsgAlmCtrl{
	DWORD	dwImagicB;
	DWORD	dwOldRPtr;
	DWORD	dwRPtr;
	DWORD	dwOldWPtr;
	DWORD	dwWPtr;
	TCsgAlm	Alm[MAX_ALM_NUM];
	DWORD	dwImagicE;
	BYTE	byNeedAcd;					//根据规约此标识应该存储
}TCsgAlmCtrl;
TCsgAlmCtrl	*gpCsgAlmCtrl;
extern void InitEvent(void);
extern void ClearCSGEvent(void);
extern void EventSave(void);
#define MAX_LP_MESSAGELEN					20				//掉电后上报条数
#define MAX_SAMETYPEALMCNT					10				
///////////////////////////////////////////////////////////////
//	函 数 名 : csgWriteAlm
//	函数功能 : 更新告警信息
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2015年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				TCsgAlm *pAlm
///////////////////////////////////////////////////////////////
void csgWriteAlm(WORD wMPNo,TCsgAlm *pAlm)
{//更新告警数据
BYTE byRc = 0;
DWORD dwI;
TSysCfg *pSysCfg=&gSysCfg;

	if(NULL == gpCsgAlmCtrl)
		return;
	SM_P(MPV_ALM);	
	if(pSysCfg->AmlMask[(pAlm->byAlmNo-1)/8] & (1<<((pAlm->byAlmNo-1)&0x07)))
	{//告警没有屏蔽
		dwI = gpCsgAlmCtrl->dwWPtr >= MAX_ALM_NUM?(gpCsgAlmCtrl->dwWPtr-MAX_ALM_NUM):(0);
#if(FALSE)
		for (;dwI < gpCsgAlmCtrl->dwWPtr;dwI++)
		{
			if ((gpCsgAlmCtrl->Alm[dwI].byType == pAlm->byType) &&
				(wMPNo == gpCsgAlmCtrl->Alm[dwI].wMPNo)&&
				(gpCsgAlmCtrl->Alm[dwI].byStatus == gpCsgAlmCtrl->Alm[dwI].byStatus))
			{
				byRc++;
			}
		}
#endif
		memcpy(&gpCsgAlmCtrl->Alm[gpCsgAlmCtrl->dwWPtr%MAX_ALM_NUM],pAlm,sizeof(TCsgAlm));
		if (!(pSysCfg->AmlUpMask[(pAlm->byAlmNo-1)/8] & (1<<((pAlm->byAlmNo-1)&0x07))))
		{//被屏蔽就不上报了！！
			gpCsgAlmCtrl->dwRPtr++;
		}
		gpCsgAlmCtrl->dwWPtr++;
	}
	SM_V(MPV_ALM);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : csgGetAlmNum
//	函数功能 : 未上报告警数据个数 
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2015年3月14日
//	返 回 值 : DWORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD csgGetAlmNum(WORD wType,TTime *pSTime,TTime *pETime)
{
DWORD dwRc=0,dwI;
DWORD dwTmp=0,dwSTime=0,dwETime=0;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byAlmNo;

	//开始时间、结束时间 
	if(NULL != pSTime)
		dwSTime	= Time2Sec(pSTime);
	if(NULL != pETime)
		dwETime	= Time2Sec(pETime);
	if(NULL != gpCsgAlmCtrl)
	{
		SM_P(MPV_ALM);			
		if(HIBYTE(wType) == 0x10)
		{//所有未主动上送成功的告警数据
			dwTmp	= gpCsgAlmCtrl->dwWPtr-gpCsgAlmCtrl->dwRPtr;		
			if(dwTmp >= MAX_ALM_NUM)
			{
				dwTmp	= MAX_ALM_NUM;
				gpCsgAlmCtrl->dwRPtr	= gpCsgAlmCtrl->dwWPtr-MAX_ALM_NUM;				
			}
			//告警数据
			for(dwI=0;dwI<dwTmp;dwI++)
			{
				byAlmNo	= (BYTE)(gpCsgAlmCtrl->Alm[(gpCsgAlmCtrl->dwWPtr-dwI-1)%MAX_ALM_NUM].byAlmNo-1);
				if(pSysCfg->AmlUpMask[byAlmNo/8] & (1<<(byAlmNo&0x07)))
				{
					dwRc++;	
					if(dwRc >= MAX_LP_MESSAGELEN)//如果掉电重启后最多上报的数据20条
						break;
				}	
			}			
		}
		else
		{//指定类型			
			if(gpCsgAlmCtrl->dwWPtr >= MAX_ALM_NUM)
			{
				dwTmp	= gpCsgAlmCtrl->dwWPtr-MAX_ALM_NUM;
			}
			if (gpCsgAlmCtrl->dwWPtr - gpCsgAlmCtrl->dwRPtr >= MAX_LP_MESSAGELEN)
			{//如果掉电重启后需要上报的数据在20条之上
				dwTmp = gpCsgAlmCtrl->dwWPtr -	MAX_LP_MESSAGELEN;
			}
			for(dwI=dwTmp;dwI<gpCsgAlmCtrl->dwWPtr;dwI++)
			{
				if((gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].byAlmNo == LOBYTE(wType))
					||(HIBYTE(wType) == 0xFF))
				{
					if(((gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].dwTime >= dwSTime) || (dwSTime == 0))
						&&((gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].dwTime < dwETime) || (dwETime == 0)))
					{
						dwRc++;		
					}
				}
			}
		}
		SM_V(MPV_ALM);
	}
	return dwRc;	
}

//返回所有的告警个数
DWORD csgAllAlmCnt(void)
{
	return (gpCsgAlmCtrl->dwWPtr > MAX_ALM_NUM)?MAX_ALM_NUM:gpCsgAlmCtrl->dwWPtr;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : csgReadAlm
//	函数功能 : 读指定类型告警数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2015年3月16日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwNo,
//				TCsgAlm *pAlm
///////////////////////////////////////////////////////////////
BOOL csgReadAlm(WORD wMPNo,WORD wType,TTime *pTime,DWORD dwNo,TCsgAlm *pAlm)
{
DWORD dwRc=0,dwI;
DWORD dwTmp=0,dwSTime=0;
BYTE byAlmNo;
TSysCfg *pSysCfg=&gSysCfg;

	//开始时间
	if(NULL != pTime)
		dwSTime	= Time2Sec(pTime);
	SM_P(MPV_ALM);			
	if(HIBYTE(wType) == 0x10)
	{//所有未主动上送成功的告警数据
		dwTmp	= gpCsgAlmCtrl->dwRPtr;		
		for(dwI=dwTmp;dwI!=gpCsgAlmCtrl->dwWPtr;dwI++)
		{
			byAlmNo	= (BYTE)(gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].byAlmNo-1);
			if((pSysCfg->AmlUpMask[byAlmNo/8] & (1<<(byAlmNo&0x07))))
			{//拷贝告警数据
				memcpy(pAlm,&gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM],sizeof(TCsgAlm));
				gpCsgAlmCtrl->dwRPtr	= (DWORD)(dwI+1);
				break;	
			}
		}
	}
	else
	{//指定类型			
		if(gpCsgAlmCtrl->dwWPtr >= MAX_ALM_NUM)
		{
			dwTmp	= gpCsgAlmCtrl->dwWPtr-MAX_ALM_NUM;
		}
		for(dwI=dwTmp;dwI<gpCsgAlmCtrl->dwWPtr;dwI++)
		{
			if((gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].byAlmNo == LOBYTE(wType))
				||(HIBYTE(wType) == 0xFF))
			{
				if(((gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].dwTime >= dwSTime) || (dwSTime == 0))
					&&((wMPNo == 0xFFFF) || (wMPNo == gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM].wMPNo)))
				{					
					if(dwRc == dwNo)
					{//拷贝告警数据
						memcpy(pAlm,&gpCsgAlmCtrl->Alm[dwI%MAX_ALM_NUM],sizeof(TCsgAlm));
						break;	
					}
					dwRc++;	
				}
			}
		}
	}	
	SM_V(MPV_ALM);
	return (dwI<gpCsgAlmCtrl->dwWPtr);		
}

/**************************************************************
 *	函 数 名 : ReadAlmInfo
 *	函数功能 : 液晶显示事件信息
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : 张东
 *	时    间 : 2016年1月28日
 *	返 回 值 : void
 *	参数说明 : BYTE byType,
//				BYTE byNo,
//				BYTE *pbyERC,
//				TTime *pTime
**************************************************************/
BYTE ReadAlmInfo(void)
{
	return gpCsgAlmCtrl->Alm[(gpCsgAlmCtrl->dwWPtr-1)%MAX_ALM_NUM].byAlmNo;
}

void AlmUpComplete(void)
{//上报完成：成功或者失败都是一样
	SM_P(MPV_ALM);
	gpCsgAlmCtrl->dwRPtr += MAX_ALM_PERUP;
	if (gpCsgAlmCtrl->dwRPtr > gpCsgAlmCtrl->dwWPtr)
	{//显然要考虑(DWORD)~0不过应该没那么多告警
		gpCsgAlmCtrl->dwRPtr = gpCsgAlmCtrl->dwWPtr;
	}
	SM_V(MPV_ALM);
}
void AlmACDSet(BYTE byNeedAcd)
{
	gpCsgAlmCtrl->byNeedAcd = byNeedAcd;
}
BYTE AlmACDGet(void)
{
	return gpCsgAlmCtrl->byNeedAcd;
}

BOOL AlmNeedsUp(void)
{//是否需要上报
DWORD dwLen=gpCsgAlmCtrl->dwWPtr-gpCsgAlmCtrl->dwRPtr;
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwI;
BYTE byAlmNo;

	if(dwLen > MAX_ALM_NUM)
	{
		dwLen	= MAX_ALM_NUM;
		gpCsgAlmCtrl->dwRPtr	= gpCsgAlmCtrl->dwWPtr-MAX_ALM_NUM;		
	}
	//告警数据
	for(dwI=0;dwI<dwLen;dwI++)
	{
		byAlmNo	= (BYTE)(gpCsgAlmCtrl->Alm[(gpCsgAlmCtrl->dwRPtr+dwI)%MAX_ALM_NUM].byAlmNo-1);
		if(pSysCfg->AmlUpMask[byAlmNo/8] & (1<<(byAlmNo&0x07)))
			return TRUE;
	}
	return FALSE;
}

//: 0~2A~C电压、3~5A~C电流、6~9总及A~C有、10~13无功率、14~17总及A~C功率因素、
//  18零序电流、19~21A~C电压相位角、22~24A~C电流相位角、25~28视在功率、29~32 15分钟平均功率
//0正有、5反有、10正无、15反无、20, 25, 30, 35 一~四象限  
//40 A相正有、41 B相正有、42 C相正有 43 A相反有、44 B相反有、45 C相反有
//46 A相正无、47 B相正无、48 C相正无 49 A相反无、50 B相反无、51 C相反无
//52 铜损、53 铁损 55_59 组合有功，60~64-正向视在电能 65~69-反向向视在电能
void ARD2ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;
DWORD dwTmp;

	almPoit.pAlmARD2 = (TCSG_ARD2*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD2->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD2->almHead.byAlmStatus = Bin2Bcd(pAlm->byStatus);
	for (byI = 0; byI < 4; byI++)
	{
		dwTmp	= pAlm->Ard.Ard2.DD[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD2->ard2.DD[byI] = dwTmp; 
	}
	for (byI = 0; byI < 3; byI++)
	{
		//电压
		dwTmp	= (DWORD)pAlm->Ard.Ard2.YC[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}
		almPoit.pAlmARD2->ard2.YC_V[byI] = (WORD)dwTmp;
		//电流
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard2.YC[byI+3],3,1);
		almPoit.pAlmARD2->ard2.YC_C[byI] = Dword2T3Byte(dwTmp);	
	}
	for (byI = 3; byI < 9; byI++)
	{
		almPoit.pAlmARD2->ard2.YC_V[byI] = 0xFFFF;
	}
	for (byI = 4; byI < 6; byI++)
	{
		almPoit.pAlmARD2->ard2.YC_C[byI] = Dword2T3Byte(0xFFFFFFFF);			
	}
	for (byI = 0; byI < 4; byI++)
	{    
		//有功功率
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard2.YC[byI+6],3,1);
		almPoit.pAlmARD2->ard2.YC_ACPW[byI] = Dword2T3Byte(dwTmp);
		//无功功率
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard2.YC[byI+10],3,1);
		almPoit.pAlmARD2->ard2.YC_NGPW[byI] = Dword2T3Byte(dwTmp);
		//功率因数
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard2.YC[byI+14],2,10);
		almPoit.pAlmARD2->ard2.YC_PF[byI] =	(WORD)dwTmp;
	}
}

void ARD14ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
	
	almPoit.pAlmARD14 = (TCSG_ARD14*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD14->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD14->almHead.byAlmStatus =Bin2Bcd(pAlm->byStatus);
	memcpy(&almPoit.pAlmARD14->ard14,&pAlm->Ard.Ard14,sizeof(TCSG_ARD14)-sizeof(TCSG_Head));
}

void ARD4ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;
DWORD dwTmp;
	
	almPoit.pAlmARD4 = (TCSG_ARD4*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD4->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD4->almHead.byAlmStatus = pAlm->byStatus;
	for (byI = 0; byI < 4; byI++)
	{
		dwTmp	= pAlm->Ard.Ard4.DD[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD4->ard4.DD[byI] = dwTmp; 
	}
	//剩余金额
	dwTmp	= pAlm->Ard.Ard4.dwLeftDD;
	if(dwTmp != 0xFFFFFFFF)
	{
		dwTmp	/= 1000;
		dwTmp	= DWBin2Bcd(dwTmp);
	}
	almPoit.pAlmARD4->ard4.dwLeftDD	= dwTmp;		
}

void ARD3ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
DWORD dwTmp;
BYTE byI;
	
	almPoit.pAlmARD3 = (TCSG_ARD3*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD3->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD3->almHead.byAlmStatus = Bin2Bcd(pAlm->byStatus);
	for (byI = 0; byI < 4; byI++)
	{
		dwTmp	= pAlm->Ard.Ard3.DDbef[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}
		almPoit.pAlmARD3->ard3.DD[byI] = dwTmp; 
		dwTmp	= pAlm->Ard.Ard3.DDaft[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}
		almPoit.pAlmARD3->ard3._DD[byI] = dwTmp; 
	}
	for (byI = 0; byI < 3; byI++)
	{
		//告警前电压
		dwTmp	= pAlm->Ard.Ard3.YCbef[byI];
		if((DWORD)dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= WBin2Bcd((WORD)dwTmp);
		}
		almPoit.pAlmARD3->ard3.YC_V[byI] = (WORD)dwTmp;
		//告警前电流
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard3.YCbef[byI+3],3,1);
		almPoit.pAlmARD3->ard3.YC_C[byI] = Dword2T3Byte(dwTmp);	
		//告警后电压
		dwTmp	= pAlm->Ard.Ard3.YCaft[byI];
		if((DWORD)dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= WBin2Bcd((WORD)dwTmp);
		}
		almPoit.pAlmARD3->ard3._YC_V[byI] = (WORD)dwTmp;
		//告警后电流
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard3.YCaft[byI+3],3,1);
		almPoit.pAlmARD3->ard3._YC_C[byI] = Dword2T3Byte(dwTmp);	
	}
	for (byI = 0; byI < 4; byI++)
	{
		//告警前有功功率
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard3.YCbef[byI+6],3,1);
		almPoit.pAlmARD3->ard3.YC_ACPW[byI] = Dword2T3Byte(dwTmp);
		//告警前无功功率
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard3.YCbef[byI+10],3,1);
		almPoit.pAlmARD3->ard3.YC_NGPW[byI] = Dword2T3Byte(dwTmp);
		//告警后有功功率
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard3.YCaft[byI+6],3,1);
		almPoit.pAlmARD3->ard3._YC_ACPW[byI] = Dword2T3Byte(dwTmp);
		//告警后无功功率
		dwTmp = Long2CSGSignBcd(pAlm->Ard.Ard3.YCaft[byI+10],3,1);
		almPoit.pAlmARD3->ard3._YC_NGPW[byI] = Dword2T3Byte(dwTmp);
	}
}

void ARD1ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
	
	almPoit.pAlmARD1 = (TCSG_ARD1*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD1->aTime,&tUp,TD21);
	almPoit.pAlmARD1->byAlmStatus = pAlm->byStatus;
}

void ARD6ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;
DWORD dwTmp;
	
	almPoit.pAlmARD6 = (TCSG_ARD6*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD6->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD6->almHead.byAlmStatus = pAlm->byStatus;
	for (byI = 0; byI < 4; byI++)
	{
		dwTmp	= pAlm->Ard.Ard6.DD[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD6->ard6.DD[byI] = dwTmp; 
	}
	DataofDB2CSGBCD(sizeof(T3Bytes),&almPoit.pAlmARD6->ard6.wConstP,&pAlm->Ard.Ard6.AConstbef);
	
	DataofDB2CSGBCD(sizeof(T3Bytes),&almPoit.pAlmARD6->ard6.wConstR,&pAlm->Ard.Ard6.RConstbef);
	DataofDB2CSGBCD(sizeof(T3Bytes),&almPoit.pAlmARD6->ard6._wConstP,&pAlm->Ard.Ard6.AConstaft);
	DataofDB2CSGBCD(sizeof(T3Bytes),&almPoit.pAlmARD6->ard6._wConstR,&pAlm->Ard.Ard6.RConstaft);
}

void ARD5ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;
DWORD dwTmp;
	
	almPoit.pAlmARD5 = (TCSG_ARD5*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD5->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD5->almHead.byAlmStatus = pAlm->byStatus;
	for (byI = 0; byI < 4; byI++)
	{
		dwTmp	= pAlm->Ard.Ard5.DD[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD5->ard5.DD[byI] = dwTmp; 
	}
	almPoit.pAlmARD5->ard5.wPT = WBin2Bcd(pAlm->Ard.Ard5.PTbef); 
	almPoit.pAlmARD5->ard5.wCT = WBin2Bcd(pAlm->Ard.Ard5.CTbef); 

	almPoit.pAlmARD5->ard5._wPT = WBin2Bcd(pAlm->Ard.Ard5.PTaft); 
	almPoit.pAlmARD5->ard5._wCT = WBin2Bcd(pAlm->Ard.Ard5.CTaft); 	
}

void ARD7ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;
DWORD dwTmp;
	
	almPoit.pAlmARD7 = (TCSG_ARD7*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD7->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD7->almHead.byAlmStatus = pAlm->byStatus;
	for (byI = 0; byI < 4; byI++)
	{
		dwTmp	= pAlm->Ard.Ard7.DD[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD7->ard7.DD[byI] = dwTmp; 
		DataofDB2CSGBCD(sizeof(T3Bytes),&almPoit.pAlmARD7->ard7.XL[byI].XL,&pAlm->Ard.Ard7.XL[byI].dwValue);
		Sec2Time(pAlm->Ard.Ard7.XL[byI].dwTime,&tUp);
		CSG_DTToTimeYDMHm(&almPoit.pAlmARD7->ard7.XL[byI].tYMDHm,&tUp,TD21);	
	}	
}

void ARD9ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;

	almPoit.pAlmARD9 = (TCSG_ARD9*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD9->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD9->almHead.byAlmStatus = pAlm->byStatus;
	for (byI = 0; byI < 0x0e; byI++)
	{
		if(byI >= 5)
		{
			break;
		}
		if(pAlm->Ard.Ard9.dwOldYX & (0x1 << byI))
		{
			almPoit.pAlmARD9->byBefstatus[byI+1] = 0x1;
		}
		else
		{
			almPoit.pAlmARD9->byBefstatus[byI+1] = 0x0;
		}
		if(pAlm->Ard.Ard9.dwNewStatus & (0x1 << byI))
		{
			almPoit.pAlmARD9->byAftstatus[byI+1] = 0x1;
		}
		else
		{
			almPoit.pAlmARD9->byAftstatus[byI+1] = 0x0;
		}	
	}

#if(MT_DF6203_FK == MT_MODULE)
#define BITDOOR			BIT7
#else
#define BITDOOR			BIT5
#endif
	if(pAlm->Ard.Ard9.dwOldYX & BITDOOR)
	{
		almPoit.pAlmARD9->byBefstatus[0] = 0x1;
	}
	else
	{
		almPoit.pAlmARD9->byBefstatus[0] = 0x0;
	}
	if(pAlm->Ard.Ard9.dwNewStatus & BITDOOR)
	{
		almPoit.pAlmARD9->byAftstatus[0] = 0x1;
	}
	else
	{
		almPoit.pAlmARD9->byAftstatus[0] = 0x0;
	}
}

void ARD10ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
	
	almPoit.pAlmARD10 = (TCSG_ARD10*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD10->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD10->almHead.byAlmStatus = pAlm->byStatus;
	almPoit.pAlmARD10->MonFlow = Dword2T3Byte(DWBin2Bcd(pAlm->Ard.Ard10.dwMonFlow/1000));
}

void ARD11ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
BYTE byI;
DWORD dwTmp;
	
	almPoit.pAlmARD11 = (TCSG_ARD11*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD11->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD11->almHead.byAlmStatus = pAlm->byStatus;
	dwTmp	= DWBin2Bcd(pAlm->Ard.Ard11.dwNum);
	almPoit.pAlmARD11->byOCnt[0]	= LLBYTE(dwTmp);
	almPoit.pAlmARD11->byOCnt[1]	= LHBYTE(dwTmp);
	almPoit.pAlmARD11->byOCnt[2]	= HLBYTE(dwTmp);
	for (byI = 0; byI < 6; byI++)
	{
		dwTmp	= pAlm->Ard.Ard11.DDbef[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD11->BefDD[byI] = dwTmp; 		
		dwTmp	= pAlm->Ard.Ard11.DDaft[byI];
		if(dwTmp != 0xFFFFFFFF)
		{
			dwTmp	/= 10;
			dwTmp	= DWBin2Bcd(dwTmp);
		}		
		almPoit.pAlmARD11->AftDD[byI] = dwTmp; 		
	}	
}

void ARD12ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;

	almPoit.pAlmARD12 = (TCSG_ARD12*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD12->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD12->almHead.byAlmStatus = pAlm->byStatus;
	almPoit.pAlmARD12->ard12.wStatus = pAlm->Ard.Ard12.wStatus;
}

void ARD21ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
WORD wI,wMPNo,wJ;
	
	almPoit.pAlmARD21 = (TCSG_ARD21*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	memset(pBuf,0,sizeof(TCSG_ARD21));
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD21->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD21->almHead.byAlmStatus = pAlm->byStatus;
	for(wI=0;wI<100;wI++)	
	{
		for(wJ=0;wJ<8;wJ++)
		{			
			if(pAlm->Ard.Ard21.MPFlag[wI] & (1<<wJ))
			{
				wMPNo	= pAlm->Ard.Ard21.wStartNo+8*wI+wJ;
				almPoit.pAlmARD21->MPFlag[wMPNo/8]	|= 1<<(wMPNo&0x07);
			}
		}	
	}
}

void ARD13ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
	
	almPoit.pAlmARD13 = (TCSG_ARD13*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD13->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD13->almHead.byAlmStatus = pAlm->byStatus;
	Sec2Time(pAlm->Ard.Ard13.dwMetTime,&tUp);
	CSG_DTToTimeYDMW(&almPoit.pAlmARD13->meterDateTime,&tUp,TD21);
	CSG_DTToTimeHmS(&almPoit.pAlmARD13->meterCurTime,&tUp,TD21);
	Sec2Time(pAlm->Ard.Ard13.dwSysTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD13->TerDateTime,&tUp,TD21);
}

void ARD15ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
DWORD dwTmp;
	
	almPoit.pAlmARD15 = (TCSG_ARD15*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD15->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD15->almHead.byAlmStatus = pAlm->byStatus;
	dwTmp	= pAlm->Ard.Ard15.Num[0];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD15->byAEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard15.staTime[0];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD15->byACTime,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard15.Num[1];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD15->byBEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard15.staTime[1];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD15->byBCTime,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard15.Num[2];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD15->byCEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard15.staTime[2];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);	
	memcpy(&almPoit.pAlmARD15->byCCTime,&dwTmp,3);
}

void ARD16ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
DWORD dwTmp;
		
	almPoit.pAlmARD16 = (TCSG_ARD16*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD16->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD16->almHead.byAlmStatus = pAlm->byStatus;
	dwTmp	= pAlm->Ard.Ard16.Num[0];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD16->byAEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard16.staTime[0];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD16->byACTime,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard16.Num[1];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD16->byBEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard16.staTime[1];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD16->byBCTime,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard16.Num[2];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD16->byCEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard16.staTime[2];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);	
	memcpy(&almPoit.pAlmARD16->byCCTime,&dwTmp,3);
}

void ARD17ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
DWORD dwTmp;
	
	almPoit.pAlmARD17 = (TCSG_ARD17*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD17->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD17->almHead.byAlmStatus = pAlm->byStatus;
	dwTmp	= pAlm->Ard.Ard17.Num[0];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD17->byAEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard17.staTime[0];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD17->byACTime,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard17.Num[1];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD17->byBEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard17.staTime[1];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD17->byBCTime,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard17.Num[2];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(&almPoit.pAlmARD17->byCEffecCnt,&dwTmp,3);
	dwTmp	= pAlm->Ard.Ard17.staTime[2];
	if(dwTmp != 0xFFFFFFFF)
		dwTmp	= DWBin2Bcd(dwTmp);	
	memcpy(&almPoit.pAlmARD17->byCCTime,&dwTmp,3);
}

void ARD18ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
DWORD dwTmp;	

	almPoit.pAlmARD18 = (TCSG_ARD18*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD18->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD18->almHead.byAlmStatus = pAlm->byStatus;
	dwTmp	= pAlm->Ard.Ard18.dwNum;
	dwTmp	= DWBin2Bcd(dwTmp);
	memcpy(almPoit.pAlmARD18->byPraCnt,&dwTmp,3);	
}

void ARD22ToBuf(TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
	
	almPoit.pAlmARD22 = (TCSG_ARD22*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD22->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD22->almHead.byAlmStatus = pAlm->byStatus;
	almPoit.pAlmARD22->byMeterCnt = (BYTE)pAlm->Ard.Ard22.byNum;
	memcpy(&almPoit.pAlmARD22->byConStart,
	pAlm->Ard.Ard22.SMeter,sizeof(TSMeter)*almPoit.pAlmARD22->byMeterCnt);
}
#if(MD_LPK101)
void ARD23ToBuf (TCsgAlm *pAlm,BYTE *pBuf)
{
TCSG_POINT almPoit;
TTime tUp;
DWORD dwTmp = 0;

	almPoit.pAlmARD23 = (TCSG_ARD23*)pBuf;
	Sec2Time(pAlm->dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&almPoit.pAlmARD23->almHead.aTime,&tUp,TD21);
	almPoit.pAlmARD23->almHead.byAlmStatus = pAlm->byStatus;
	almPoit.pAlmARD23->CurRatio = WBin2Bcd(pAlm->Ard.Ard23.wCurCmp);
	almPoit.pAlmARD23->SettedRatio = WBin2Bcd(pAlm->Ard.Ard23.wSCmp);
	dwTmp = DWBin2Bcd(pAlm->Ard.Ard23.dwCur1);
	memcpy(&almPoit.pAlmARD23->HCur,&dwTmp,3);
	dwTmp = DWBin2Bcd(pAlm->Ard.Ard23.dwCur2);
	memcpy(&almPoit.pAlmARD23->LCur,&dwTmp,3);
	almPoit.pAlmARD23->byPhase = pAlm->Ard.Ard23.byType;
}
#endif
BOOL Alm2Buf(TCsgAlm *pAlm,BYTE *pBuf)
{
	switch(pAlm->byType)
	{
	case 1:		ARD1ToBuf(pAlm,pBuf);	return TRUE;
	case 2:		ARD2ToBuf(pAlm,pBuf);	return TRUE;
	case 3:		ARD3ToBuf(pAlm,pBuf);	return TRUE;
	case 4:		ARD4ToBuf(pAlm,pBuf);	return TRUE;
	case 5:		ARD5ToBuf(pAlm,pBuf);	return TRUE;
	case 6:		ARD6ToBuf(pAlm,pBuf);	return TRUE;
	case 7:		ARD7ToBuf(pAlm,pBuf);	return TRUE;
	case 9:		ARD9ToBuf(pAlm,pBuf);	return TRUE;
	case 10:	ARD10ToBuf(pAlm,pBuf);	return TRUE;
	case 11:	ARD11ToBuf(pAlm,pBuf);	return TRUE;
	case 12:	ARD12ToBuf(pAlm,pBuf);	return TRUE;
	case 13:	ARD13ToBuf(pAlm,pBuf);	return TRUE;
	case 14:	ARD14ToBuf(pAlm,pBuf);	return TRUE;
	case 15:	ARD15ToBuf(pAlm,pBuf);	return TRUE;
	case 16:	ARD16ToBuf(pAlm,pBuf);	return TRUE;
	case 17:	ARD17ToBuf(pAlm,pBuf);	return TRUE;
	case 18:	ARD18ToBuf(pAlm,pBuf);	return TRUE;
	case 21:	ARD21ToBuf(pAlm,pBuf);	return TRUE;
	case 22:	ARD22ToBuf(pAlm,pBuf);	return TRUE;
#if(MD_LPK101)
	case 23:	ARD23ToBuf(pAlm,pBuf);	return TRUE;
#endif
	}
	return FALSE;
}

static void _InitAlm(void)
{//分配告警数据空间
DWORD dwFileLen=sizeof(TCsgAlmCtrl);
char szName[]=DATA_PATH"/NVRAM/SYSALM.NVM";
TFileRead FR;
TFileInfo FI;

	gpCsgAlmCtrl	= MemAlloc(sizeof(TCsgAlmCtrl),MMID_EVENT);
	FileGetInfo(szName,&FI);
	FR.iszName	= szName;
	if(FI.FileLen != dwFileLen)
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(gpCsgAlmCtrl,0,dwFileLen);
		return;
	}
	FR.idwOffset= 0;
	FR.idwBufLen= dwFileLen;
	FR.ipvBuf	= gpCsgAlmCtrl;
	FileRead(&FR);
	if((gpCsgAlmCtrl->dwImagicB == IMAGIC_START) 
		&& (gpCsgAlmCtrl->dwImagicE == IMAGIC_END))
	{//文件有效
		return;
	}
	memset(gpCsgAlmCtrl,0,dwFileLen);	
}

void InitAlm(void)
{
	//初始化告警数据
	_InitAlm();
	//初始化事件数据
	InitEvent();
}

void almSave(void)
{//掉电存贮告警
TFileWrite FW;
DWORD dwFileLen=sizeof(TCsgAlmCtrl);
char szName[]=DATA_PATH"/NVRAM/SYSALM.NVM";

	SM_P(MPV_ALM);
	if((gpCsgAlmCtrl->dwImagicB == IMAGIC_START) 
		&& (gpCsgAlmCtrl->dwImagicE == IMAGIC_END)
		&& (gpCsgAlmCtrl->dwOldRPtr == gpCsgAlmCtrl->dwRPtr)
		&& (gpCsgAlmCtrl->dwOldWPtr == gpCsgAlmCtrl->dwWPtr))
	{//文件有效
		SM_V(MPV_ALM);
		return;
	}
	gpCsgAlmCtrl->dwImagicB = IMAGIC_START;
	gpCsgAlmCtrl->dwImagicE = IMAGIC_END;
	gpCsgAlmCtrl->dwOldRPtr = gpCsgAlmCtrl->dwRPtr;
	gpCsgAlmCtrl->dwOldWPtr = gpCsgAlmCtrl->dwWPtr;
	FW.iszName	 = szName;
	FW.idwOffset = 0;
	FW.idwBufLen = dwFileLen;
	FW.ipvBuf	 = gpCsgAlmCtrl;
	FileWrite(&FW);
	SM_V(MPV_ALM);
	//存贮事件
	EventSave();
}

void ClearFKEvent(void)
{
	memset(gpCsgAlmCtrl,0,sizeof(TCsgAlmCtrl));	
	ClearCSGEvent();
}

void WriteEvent(WORD wEventNo,DWORD dwFlag,DWORD *pData,BYTE byDataCnt)
{//对南网本函数无效

}

BOOL eventIsNeedRec(BYTE byEventNo)
{//对南网本函数无效
	return TRUE;
}
#endif