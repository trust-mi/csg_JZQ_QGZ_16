#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015Event.c
//	文件功能 :南网2013规范事件处理
//	作    者 : jiangjianyue
//	创建时间 : 2015年3月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 : 
/*	历史记录 :
zd  2015年9月30日 修改当终端某事件数量超过10个时，招测时终端按照时间顺序返回 
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
typedef struct _TCsgEventCtrl{
	DWORD	dwImagicB;
	DWORD	dwOldRPtr;
	DWORD	dwRPtr;
	DWORD	dwOldWPtr;
	DWORD	dwWPtr;
	TCsgEvent	Event[MAX_EVENT_NUM];
	DWORD	dwImagicE;
}TCsgEventCtrl;
TCsgEventCtrl	*gpCsgEventCtrl;

#define MAX_SAMETYPEEVENTCNT					10	
#define BACK2FIRSTINDEX(dwTmp)	do														\
								{														\
									if(gpCsgEventCtrl->dwWPtr >= MAX_EVENT_NUM)			\
									{													\
										dwTmp	= gpCsgEventCtrl->dwWPtr-MAX_EVENT_NUM; \
									}													\
								}while(0);	
static DWORD csgGetFirstCurEventNo(WORD wMPNo,BYTE byType)
{
//获取当前同测量点同类型中最先发生的事件。
DWORD dwTmp = 0,dwI;
DWORD dwTimeMin = 0xffffffff,dwRc = 0;

	BACK2FIRSTINDEX(dwTmp);
	for(dwI=dwTmp;dwI<gpCsgEventCtrl->dwWPtr;dwI++)
	{
		if((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].byType == byType)
			&&(wMPNo == gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].wMPNo))
		{
			if( dwTimeMin >  gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime)
			{
				dwTimeMin = gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime;
				dwRc = dwI%MAX_EVENT_NUM;
			}
		}
	}
	return dwRc;
}				
void csgWriteEvent(WORD wMPNo,TCsgEvent *pEvent)
{//更新事件数据
BYTE byRc = 0;
DWORD dwNo = 0;
DWORD dwI;
TSysCfg *pSysCfg=&gSysCfg;

	if(NULL == gpCsgEventCtrl)
		return;
	SM_P(MPV_EVENT);
	if(pSysCfg->EventMask[(pEvent->byType-1)/8] & (1<<((pEvent->byType-1)&0x07)))
	{
		dwI = (gpCsgEventCtrl->dwWPtr >= MAX_EVENT_NUM)?(gpCsgEventCtrl->dwWPtr-MAX_EVENT_NUM):(0);
		for (;dwI < gpCsgEventCtrl->dwWPtr;dwI++)
		{
			if ((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].byType == pEvent->byType) &&
				(wMPNo == gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].wMPNo))
			{
				byRc++;
			}
		}
		if (byRc >= MAX_SAMETYPEEVENTCNT)
		{//同种事件只存储MAX_SAMETYPEEVENTCNT条,覆盖最早发生那条
			dwNo = csgGetFirstCurEventNo(wMPNo,pEvent->byType);
			memcpy(&gpCsgEventCtrl->Event[dwNo%MAX_EVENT_NUM],pEvent,sizeof(TCsgEvent));
			gpCsgEventCtrl->dwWPtr++;
			SM_V(MPV_EVENT);
			return;
		}
		memcpy(&gpCsgEventCtrl->Event[gpCsgEventCtrl->dwWPtr%MAX_EVENT_NUM],pEvent,sizeof(TCsgEvent));
		gpCsgEventCtrl->dwWPtr++;	
	}
	SM_V(MPV_EVENT);
}

void csgWriteEventRecovery(BYTE byType,TCsgEvent *pEvent)
{//更新事件数据
BYTE byRc = 0;
DWORD dwNo = 0,dwNum=(gpCsgEventCtrl->dwWPtr >= MAX_EVENT_NUM)?MAX_EVENT_NUM:gpCsgEventCtrl->dwWPtr;
DWORD dwJ,dwI = (gpCsgEventCtrl->dwWPtr >= MAX_EVENT_NUM)?(gpCsgEventCtrl->dwWPtr-MAX_EVENT_NUM):(0);
TSysCfg *pSysCfg=&gSysCfg;
	
	CHECKPTR0(gpCsgEventCtrl);
	CHECKPTR0(pEvent);
	SM_P(MPV_EVENT);
	if(pSysCfg->EventMask[(pEvent->byType-1)/8] & (1<<((pEvent->byType-1)&0x07)))
	{
		for (dwJ=0; dwJ<dwNum;dwI++,dwJ++)
		{
			if ((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].byType == byType)
				&&(pEvent->wMPNo == gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].wMPNo))
			{
				if (gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].ERD.ERD3.dwETime == 0xFFFFFFFF)
				{//结束时间为空
					memcpy(&gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM],pEvent,sizeof(TCsgEvent));	
					break;	
				}
			}
		}	
	}
	SM_V(MPV_EVENT);
}

DWORD csgGetEventNum(WORD wType,TTime *pSTime,TTime *pETime)
{
DWORD dwRc=0,dwI;
DWORD dwTmp=0,dwSTime=0,dwETime=0;
	//开始时间、结束时间 
	if(NULL != pSTime)
		dwSTime	= Time2Sec(pSTime);
	if(NULL != pETime)
		dwETime	= Time2Sec(pETime);
	if(NULL != gpCsgEventCtrl)
	{
		SM_P(MPV_EVENT);			

		BACK2FIRSTINDEX(dwTmp);
	
		for(dwI=dwTmp;dwI<gpCsgEventCtrl->dwWPtr;dwI++)
		{
			if((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].byType == LOBYTE(wType))
				||(LOBYTE(wType) == 0xFF))
			{
				if(((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime >= dwSTime) || (dwSTime == 0))
					&&((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime < dwETime) || (dwETime == 0)))
				{
					dwRc++;		
				}
			}
		}
		SM_V(MPV_EVENT);
	}
	return dwRc;	
}

//返回序号个数及存储的数组
//返回值代表是否有事件
typedef struct time_No
{
	DWORD key;
	DWORD dwNo;
}TTimeNo;
#define VALUETYPE	TTimeNo	
#define SORTTYPE	>						//降序
void InsertionSort(void * pData,int count,WORD dwTypeSize)
{
int i,j,k;
VALUETYPE tmp;
VALUETYPE *p = (VALUETYPE*) pData;
	
	for ( i = 1; i < count; i++)
	{
		memcpy(&tmp,&p[i],dwTypeSize);
		for ( j = 0; j < i; j++)
		{
			if(p[i].key SORTTYPE p[j].key)
			{
				break;
			}
		}
		for (k = i; k > j; k--)
		{
			memcpy(&p[k],& p[k-1],dwTypeSize);
		}
		memcpy(&p[j],&tmp,dwTypeSize);
	}	
}
BOOL csgReadEvent(WORD wMPNo,WORD wType,TTime *pTime,DWORD dwNo,TCsgEvent *pEvent)
{
DWORD dwRc=0,dwI;
DWORD dwTmp=0,dwSTime=0;
TTimeNo theTTimeNo[11];
		
	CHECKPTR(pEvent,FALSE)
	//开始时间
	if(NULL != pTime)
		dwSTime	= Time2Sec(pTime);
	SM_P(MPV_EVENT);			
	BACK2FIRSTINDEX(dwTmp);
	for(dwI=dwTmp;dwI<gpCsgEventCtrl->dwWPtr;dwI++)
	{
		if((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].byType == LOBYTE(wType))
			||(LOBYTE(wType) == 0xFF))
		{
			if(((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime >= dwSTime) || (dwSTime == 0))
				&&((wMPNo == 0xFFFF) || (wMPNo == gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].wMPNo)))
			{
				theTTimeNo[dwRc].key = gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime;
				theTTimeNo[dwRc].dwNo = dwI;
//				if(dwRc == dwNo)
//				{
//					memcpy(pEvent,&gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM],sizeof(TCsgEvent));
//					break;	
//				}
				dwRc++;	
			}
		}
	}
	InsertionSort(theTTimeNo,dwRc,sizeof(TTimeNo));
	memcpy(pEvent,&gpCsgEventCtrl->Event[theTTimeNo[dwRc-dwNo-1].dwNo%MAX_EVENT_NUM],sizeof(TCsgEvent));
	
	SM_V(MPV_EVENT);
	return (theTTimeNo[dwRc-dwNo-1].dwNo<gpCsgEventCtrl->dwWPtr);//(dwI<gpCsgEventCtrl->dwWPtr);		
}
//返回所有的EVENT个数
DWORD csgAllEventCnt(void)
{
	return (gpCsgEventCtrl->dwWPtr > MAX_EVENT_NUM)?MAX_EVENT_NUM:gpCsgEventCtrl->dwWPtr;
}

BOOL csgGetEventNo(/*WORD wMPNo,*/WORD wType,DWORD * pNoBuf,BYTE *pbyCount)
{
//获取有序的同类同测量点事件号
DWORD dwTmp = 0,dwI;
BYTE byCount = 0;
TTimeNo theTTimeNo[20];

	CHECKPTR(pNoBuf,0);
	SM_P(MPV_EVENT);
	BACK2FIRSTINDEX(dwTmp);

	for(dwI=dwTmp;dwI<gpCsgEventCtrl->dwWPtr;dwI++)
	{
		if((gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].byType == LOBYTE(wType))
				/*&&(wMPNo == gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].wMPNo)*/)
		{//取数
			theTTimeNo[byCount].key = gpCsgEventCtrl->Event[dwI%MAX_EVENT_NUM].dwTime;
			theTTimeNo[byCount].dwNo = dwI;
			byCount++;
		}
	}
	//排序
	InsertionSort(theTTimeNo,byCount,sizeof(TTimeNo));
	//赋值
	for (dwI = 0; dwI < byCount; dwI++)
	{
		pNoBuf[dwI] = theTTimeNo[dwI].dwNo;
	}
	*pbyCount = byCount; 
	SM_V(MPV_EVENT);
	if(byCount != 0) 
		return TRUE;
	return FALSE;
}
//根据序号取数
void csgGetEventByNo(DWORD dwNo,TCsgEvent *pEvent)
{
	SM_P(MPV_EVENT);
	memcpy(pEvent,&gpCsgEventCtrl->Event[dwNo%MAX_EVENT_NUM],sizeof(TCsgEvent));
	SM_V(MPV_EVENT);
}
static void ERD1ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		 afn0EPoint;
TTime			 tUp;

	CHECKPTR0(pEvent);
	CHECKPTR0(pBuf);

	afn0EPoint.pEventERD1 = (TCSG_ERD1*)pBuf;
	Sec2Time(pEvent->ERD.ERD1.dwTime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD1->eTime,&tUp,TD21)	;					//系统时间再转换成事件规约条文时间
	DataofDB2CSGBCD(sizeof(BYTE),&afn0EPoint.pEventERD1->byCommType,&pEvent->ERD.ERD1.byComType);
	afn0EPoint.pEventERD1->byDICnt = pEvent->ERD.ERD1.byDINum;						//BIN 码
	memcpy(&afn0EPoint.pEventERD1->byContent,
		pEvent->ERD.ERD1.Buf,
		pEvent->ERD.ERD1.byBufLen);
}

static void ERD2ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		 afn0EPoint;
TTime			 tUp;
	
	CHECKPTR0(pEvent);
	CHECKPTR0(pBuf);
	
	afn0EPoint.pEventERD2 = (TCSG_ERD2*)pBuf;
	Sec2Time(pEvent->ERD.ERD2.dwTime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(afn0EPoint.pEventERD2,&tUp,TD21);	

}

static void ERD3ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		 afn0EPoint;
TTime			 tUp;
DWORD			 dwDD[4];
BYTE byI;
	
	CHECKPTR0(pEvent);
	CHECKPTR0(pBuf);
	
	afn0EPoint.pEventERD3 = (TCSG_ERD3*)pBuf;
	Sec2Time(pEvent->ERD.ERD3.dwSTime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD3->stTime,&tUp,TD21);
	if(pEvent->ERD.ERD3.dwETime != 0xFFFFFFFF)
	{
		Sec2Time(pEvent->ERD.ERD3.dwETime,&tUp);											//存储的秒数转化成系统时间
		CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD3->edTime,&tUp,TD21);
	}
	else
	{
		memset(&afn0EPoint.pEventERD3->edTime,0xFF,sizeof(TCSG_DateTimeSmHDMY));
	}
	memcpy(dwDD,pEvent->ERD.ERD3.DD,4*sizeof(DWORD));
	for(byI = 0; byI < 4; byI++)
	{
		if (0xFFFFFFFF == dwDD[byI]) 
		{
			afn0EPoint.pEventERD3->DD[byI] = 0xFFFFFFFF;
			continue;
		}
		dwDD[byI] /= 10;
		DataofDB2CSGBCD(sizeof(DWORD),&afn0EPoint.pEventERD3->DD[byI],&dwDD[byI]);
	}
	
}

static void ERD4ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		 afn0EPoint;
TTime			 tUp;
	
	CHECKPTR0(pEvent);
	CHECKPTR0(pBuf);
	
	afn0EPoint.pEventERD4 = (TCSG_ERD4*)pBuf;
	Sec2Time(pEvent->ERD.ERD4.dwStopTime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD4->stTime,&tUp,TD21);	
	Sec2Time(pEvent->ERD.ERD4.dwUpTime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD4->edTime,&tUp,TD21);	
}

static void ERD5ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		 afn0EPoint;
TTime			 tUp;
BYTE			 byI;
	
	CHECKPTR0(pEvent);
	CHECKPTR0(pBuf);
	
	afn0EPoint.pEventERD5 = (TCSG_ERD5*)pBuf;
	Sec2Time(pEvent->ERD.ERD5.dwSTime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD5->stTime,&tUp,TD21);	
	Sec2Time(pEvent->ERD.ERD5.dwETime,&tUp);											//存储的秒数转化成系统时间
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD5->edTime,&tUp,TD21);
	for (byI = 0; byI < 8; byI++)
	{
		if (0xFFFFFFFF == pEvent->ERD.ERD5.YC[byI]) 
		{
			afn0EPoint.pEventERD5->YC[byI] = 0xFFFFFFFF;
			continue;
		}
		DataofDB2CSGBCD(sizeof(DWORD),&afn0EPoint.pEventERD5->YC[byI],&pEvent->ERD.ERD5.YC[byI]);
	}
	
}

static void ERD6ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		  afn0EPoint;
TTime			 tUp;
DWORD			  dwDD[2];
BYTE			 byI;
	
	afn0EPoint.pEventERD6 = (TCSG_ERD6*)pBuf;
	Sec2Time(pEvent->ERD.ERD6.dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD6->eTime,&tUp,TD21);
	DataofDB2CSGBCD(sizeof(BYTE),&afn0EPoint.pEventERD6->byCtrlEType ,&pEvent->ERD.ERD6.byCtrlType);
	memcpy(dwDD,pEvent->ERD.ERD6.DD,2*sizeof(DWORD));
	for(byI = 0; byI < 2; byI++)
	{
		if (0xFFFFFFFF == dwDD[byI]) 
		{
			afn0EPoint.pEventERD6->DD[byI] = 0xFFFFFFFF;
			continue;
		}
		dwDD[byI] /= 10;
		DataofDB2CSGBCD(sizeof(DWORD),&afn0EPoint.pEventERD6->DD[byI],&dwDD[byI]);
	}

}

static void ERD7ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		  afn0EPoint;
TTime			 tUp;

	afn0EPoint.pEventERD7 = (TCSG_ERD7*)pBuf;
	Sec2Time(pEvent->ERD.ERD7.dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD8->eTime,&tUp,TD21);
	memcpy(afn0EPoint.pEventERD7->byPw,pEvent->ERD.ERD7.szPswd,16);
	afn0EPoint.pEventERD7->byMAddr = pEvent->ERD.ERD7.byMAddr;
}

static void ERD8ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		  afn0EPoint;
TTime			 tUp;

	afn0EPoint.pEventERD8 = (TCSG_ERD8*)pBuf;
	Sec2Time(pEvent->ERD.ERD8.dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD8->eTime,&tUp,TD21);
	memcpy(&afn0EPoint.pEventERD8->dwDI,
		pEvent->ERD.ERD8.DI, 
		pEvent->ERD.ERD8.byDINum*sizeof(DWORD));
}

static void ERD9ToBuf(TCsgEvent *pEvent,BYTE *pBuf)
{
TCSG_POINT		  afn0EPoint;
TTime			 tUp;
DWORD			 dwDD[2];	
BYTE			 byI;

	afn0EPoint.pEventERD9 = (TCSG_ERD9*)pBuf;
	Sec2Time(pEvent->ERD.ERD9.dwTime,&tUp);
	CSG_DTToTimeSmHDMY(&afn0EPoint.pEventERD9->eTime,&tUp,TD21);
	memcpy(dwDD,pEvent->ERD.ERD9.DD,2*sizeof(DWORD));
	for(byI = 0; byI < 4; byI++)
	{
		if (0xFFFFFFFF == dwDD[byI]) 
		{
			afn0EPoint.pEventERD9->dwDD[byI] = 0xFFFFFFFF;
			continue;
		}
		dwDD[byI] /= 10;
		DataofDB2CSGBCD(sizeof(DWORD),&afn0EPoint.pEventERD9->dwDD[byI],&dwDD[byI]);
	}
}

 BOOL Event2Buf(TCsgEvent *pEvent,BYTE *pBuf)
{
	if(pEvent->byType == 1)
	{//ERD1
		ERD1ToBuf(pEvent,pBuf);
	}
	else if((pEvent->byType >= 2) && (pEvent->byType <4)) 
	{//ERD2
		ERD2ToBuf(pEvent,pBuf);
	}
	else if(((pEvent->byType >= 4) && (pEvent->byType <0x0A))
		||((pEvent->byType >= 0x0B) && (pEvent->byType <0x0E))
		||(pEvent->byType == 0x0F)
		||(pEvent->byType == 0x11)
		||(pEvent->byType == 0x12)
		||(pEvent->byType == 0x15)) 
	{//ERD3
		ERD3ToBuf(pEvent,pBuf);
	}
	else if(pEvent->byType == 0x0A)
	{//ERD4
		ERD4ToBuf(pEvent,pBuf);
	}
	else if(pEvent->byType == 0x0E)
	{//ERD6
		ERD6ToBuf(pEvent,pBuf);
	}
	else if(pEvent->byType == 0x13)
	{//ERD7
		ERD7ToBuf(pEvent,pBuf);
	}
	else if(pEvent->byType == 0x14)
	{//ERD8
		ERD8ToBuf(pEvent,pBuf);
	}
	else if(pEvent->byType == 0x10)
	{//ERD9
		ERD9ToBuf(pEvent,pBuf);
	}	
	else return FALSE;
	return TRUE;
}

void InitEvent(void)
{
DWORD dwFileLen=sizeof(TCsgEventCtrl);
char szName[]=DATA_PATH"/NVRAM/SYSEVENT.NVM";
TFileRead FR;
TFileInfo FI;

	gpCsgEventCtrl	= MemAlloc(sizeof(TCsgEventCtrl),MMID_EVENT);
	FileGetInfo(szName,&FI);
	FR.iszName	= szName;
	if(FI.FileLen != dwFileLen)
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(gpCsgEventCtrl,0,dwFileLen);
		return;
	}
	FR.idwOffset= 0;
	FR.idwBufLen= dwFileLen;
	FR.ipvBuf	= gpCsgEventCtrl;
	FileRead(&FR);
	if((gpCsgEventCtrl->dwImagicB == IMAGIC_START) 
		&& (gpCsgEventCtrl->dwImagicE == IMAGIC_END))
	{//文件有效
		return;
	}
	memset(gpCsgEventCtrl,0,dwFileLen);	
}

void EventSave(void)
{//掉电存贮事件
TFileWrite FW;
DWORD dwFileLen=sizeof(TCsgEventCtrl);
char szName[]=DATA_PATH"/NVRAM/SYSEVENT.NVM";

	SM_P(MPV_EVENT);
	if((gpCsgEventCtrl->dwImagicB == IMAGIC_START) 
		&& (gpCsgEventCtrl->dwImagicE == IMAGIC_END)
		&& (gpCsgEventCtrl->dwOldWPtr == gpCsgEventCtrl->dwWPtr)
		&& (gpCsgEventCtrl->dwOldRPtr == gpCsgEventCtrl->dwRPtr))
	{//读写地址都没有变化
		SM_V(MPV_EVENT);
		return;		
	}
	gpCsgEventCtrl->dwImagicB = IMAGIC_START;
	gpCsgEventCtrl->dwImagicE = IMAGIC_END;
	gpCsgEventCtrl->dwOldWPtr = gpCsgEventCtrl->dwWPtr;
	gpCsgEventCtrl->dwOldRPtr = gpCsgEventCtrl->dwRPtr;
	FW.iszName	 = szName;
	FW.idwOffset = 0;
	FW.idwBufLen = dwFileLen;
	FW.ipvBuf	 = gpCsgEventCtrl;
	FileWrite(&FW);
	SM_V(MPV_EVENT);
}

void ClearCSGEvent(void)
{
	memset(gpCsgEventCtrl,0,sizeof(TCsgEventCtrl));	
}
#endif
