///////////////////////////////////////////////////////////////
//	文 件 名 :GB2008Alm.c
//	文件功能 :国标负控规约告警处理
//	作    者 : jjy
//	创建时间 : 2007年11月14日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 2014.04.29 wbw 终端停上电事件
//	2014.5.06 zhj 对安徽用户修改ERC37/ERC38（安徽要求开始结束时间为0时不能用2000-1-1 0:00表示
//				  对安徽用户增加ERC51/ERC52的处理
//	2014.5.29 zhj 修改ERC1版本变更事件，以支持新B.X.XX格式版本号
//	2014.6.19 zhj 修改MoveEventRec函数，移植专变修改记录，解决相同事件超过15个不上报的问题
//	2014.7.15 zhj 修改ReadLastEvent函数，兼容ERC14新旧两种格式
//	2014.7.21  zhj  移值专变电能表事件分级上报功能 
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008Funs.h"
#include "GB2008AFN0E.h"
#define MAX_NUM_ERC	15	//事件缓冲区中单个事件最多存贮条数
TGBEvent *gpGBEvent;
static BOOL ToGBEvent(BYTE byERCNo,DWORD dwFlag,DWORD *pData,BYTE byDataCnt,TGBEvent2 *pEvent);
#if FUNC_POWERDWNCHK || FUNC_METEREVENT//zdzh
static WORD GetEventCount(BYTE byERCNo,BYTE byType);
static void MoveEventRec(BYTE byERCNo,BYTE byType);
#endif
static BYTE gbyUpSave=0,gbyUpCount=0;
extern BOOL ReadSpecialEveCnt(BYTE byERCNo,BYTE *byCnt);
#if FUNC_METEREVENT
extern BYTE MeterDI2EventType(DWORD dwDI);//zhj 2014.8.20
static void InitMeterEventUpBuf(void);
#endif

//北京3C显示告警
BYTE GetERCAlm(BYTE *pAlm)
{
TGBEvent *p=gpGBEvent;
TGBEvent2 *pEvent;
WORD wNum,wI;
BYTE byRPtr,byNum=0;
DWORD dwFlag=0;
static BYTE byStatus=0;
	
	if(NULLP == p)
		return 0;
	byRPtr=p->byMainRPtr;
	wNum	= (BYTE)(p->byMainWPtr-p->byMainRPtr);	
	for(wI=0;wI<wNum;wI++)
	{
		pEvent	= &p->MainEvent[byRPtr++];
		if ((ERC_VALUE(pEvent->byERC) == 0)||(ERC_VALUE(pEvent->byERC) > 31)||(pEvent->byLen < 2)) 
			continue;
		if(dwFlag & (1<<ERC_VALUE(pEvent->byERC)))
			continue;

		pAlm[byNum++]	= ERC_VALUE(pEvent->byERC);
	}
	if(byNum)
	{
		if(byStatus)	
		{
			byStatus	= 0;
			//.SysSetLed(1,RED,ON); 
		}
		else
		{
			byStatus	= 1;
			//.SysSetLed(1,RED,OFF);
		}
	}
	else
	{
		//.SysSetLed(1,RED,OFF);
	}
	return byNum;
}

/**************************************************************
 *	函 数 名 : GetEventNum
 *	函数功能 : 读新发生事件个数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : WORD
 *	参数说明 : BYTE byType0--一般事件、1--重要事件
**************************************************************/
WORD GetEventNum(BYTE byType)
{
TGBEvent *p=gpGBEvent;
WORD wNum;
	
	if(byType)
	{
		wNum	= (BYTE)(p->byMainWPtr-p->byMainRPtr);	
#if(FUNC_POWERDWNCHK && (MUSER != MAR_SHAN_DONG))
		if(wNum)
		{
			BYTE byI,byTmp;
			TSysCfg *pSysCfg=&gSysCfg;
			wNum	= 0;
			for(byI=p->byMainRPtr;byI!=p->byMainWPtr;byI++)
			{
				if(ERC_VALUE(p->MainEvent[byI].byERC) == 14)
				{//停上电事件
					if(p->MainEvent[byI].Buf[6] != 0xEE)
					{//上电事件
						byTmp	= pSysCfg->TdCJCfg.byUpFlag&0x03;
						if((p->MainEvent[byI].Buf[0]&byTmp) == byTmp)
							wNum++;
					}
					else
						wNum++;
				}
				else
					wNum++;
			}
		}
#endif
		if(gbyUpSave && (wNum == 0))
		{//存贮告警数据
			almSave();
			sysSaveSysInfo(); //zhj 2015.3.2
			sysSaveNvRam();	  //zhj 2015.3.2
		#if(!MOS_MSVC)
			sync();
		#endif
			gbyUpSave	= 0;
		}
	}		
	else
		wNum	= (BYTE)(p->bySlaveWPtr-p->bySlaveRPtr);	
//	Trace("p->byMainWPtr[%d],p->byMainRPtr[%d]",p->byMainWPtr,p->byMainRPtr);
	return wNum;
}

/**************************************************************
 *	函 数 名 : GetEventEC
 *	函数功能 : 获得事件计数器当前值
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : BYTE
 *	参数说明 : BYTE byType0--一般事件、1--重要事件
**************************************************************/
BYTE GetEventEC(BYTE byType)
{
TGBEvent *p=gpGBEvent;
	
	if(NULLP == p)
		return 0;
	if(byType)
		return p->byMainWPtr;	
	else
		return p->bySlaveWPtr;	
}

/**************************************************************
 *	函 数 名 : ReadEvent
 *	函数功能 : 读最早一条未上报的事件(只有重要事件)
 *	处理过程 : 
 *	备    注 : 读操作后、读指针增1指向下一条未读的事件
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : BOOL
 *	参数说明 : byType: 0 - 一般; 1 - 重要 
				TGBEvent2 *pEvent
				*byRPtr - 返回当前读指针
**************************************************************/
BOOL ReadEvent(BYTE byType, TGBEvent2 *pEvent, BYTE *byRPtr)
{
TGBEvent *p=gpGBEvent;
BYTE byNum;
	
	if(byType)
	{
		byNum = (BYTE)(p->byMainWPtr-p->byMainRPtr);	
		if(byNum == 0)
			return FALSE;
#if(FUNC_POWERDWNCHK && (MUSER != MAR_SHAN_DONG))
		if(byNum)
		{
			BYTE byI,byTmp,byRc=0;
			TSysCfg *pSysCfg=&gSysCfg;
			for(byI=p->byMainRPtr;byI!=p->byMainWPtr;byI++)
			{
				if(ERC_VALUE(p->MainEvent[byI].byERC) == 14)
				{//停上电事件
					if(p->MainEvent[byI].Buf[6] != 0xEE)
					{//上电事件
						byTmp	= pSysCfg->TdCJCfg.byUpFlag&0x03;
						if((p->MainEvent[byI].Buf[0]&byTmp) == byTmp)
						{
							byRc			= 1;
							p->byMainRPtr	= byI;
							break;
						}
					}
					else
					{
						byRc			= 1;
						p->byMainRPtr	= byI;
						break;
					}
				}
				else
				{
					byRc			= 1;
					p->byMainRPtr	= byI;
					break;
				}
			}
			if(byRc	== 0)
			{
				p->byMainRPtr	= p->byMainWPtr;
				return FALSE;
			}
		}		
#endif
		memcpy(pEvent,&p->MainEvent[p->byMainRPtr],sizeof(TGBEvent2));
		*byRPtr = p->byMainRPtr++;
	}
	else
	{
		byNum = (BYTE)(p->bySlaveWPtr - p->bySlaveRPtr);	
		if(byNum == 0)
			return FALSE;
		memcpy(pEvent,&p->SlaveEvent[p->bySlaveRPtr],sizeof(TGBEvent2));
		*byRPtr = p->bySlaveRPtr++;
	}
	pEvent->byERC = ERC_VALUE(pEvent->byERC);
	return TRUE;
}

/**************************************************************
 *	函 数 名 : ReadHisEvent
 *	函数功能 : 读历史事件
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byType,（0--一般//1--重要）
//				BYTE byRPtr,
//				TGBEvent2 *pEvent
**************************************************************/
BOOL ReadHisEvent(BYTE byType,BYTE byRPtr,TGBEvent2 *pEvent)
{
TGBEvent *p=gpGBEvent;
DWORD dwTime = indw(MREG_Y2KSECS);	
	if(byType)
	{
		if ( (p->byMainRPtr<p->byMainWPtr&&byRPtr>=p->byMainRPtr&&byRPtr<=p->byMainWPtr) // --r--w--
			|| (p->byMainRPtr>p->byMainWPtr&&(byRPtr>=p->byMainRPtr||byRPtr<=p->byMainWPtr)) //--w--r--
		   )
		{//已经读过，不再属于未读事件
			p->byMainRPtr = byRPtr+1;
		}
		memcpy(pEvent,&p->MainEvent[byRPtr],sizeof(TGBEvent2));
		if ( ERC_VALUE(pEvent->byERC) == 0 || ERC_VALUE(pEvent->byERC) > 64 || pEvent->byLen < 2 ) 
		{//非法数据,手动填充数据，正常不应该运行至此，运行至此原因不明
	//		Trace( "MainEvent[%d] byERC[%d] byLen[%d]", byRPtr, pEvent->byERC, pEvent->byLen );
			GB28_DT15ToDW( (GB28_DATA_TYPE_15*)pEvent->Buf, &dwTime, TD21 ); //时间
			pEvent->Buf[5] = pEvent->byERC;
			pEvent->Buf[6] = pEvent->byLen;
			pEvent->byERC = ERC0; //无效
			pEvent->byLen = 7;
			return TRUE;
		}
	}
	else
	{
		if ( (p->bySlaveRPtr<p->bySlaveWPtr&&byRPtr>=p->bySlaveRPtr&&byRPtr<=p->bySlaveWPtr) // --r--w--
			|| (p->bySlaveRPtr>p->bySlaveWPtr&&(byRPtr>=p->bySlaveRPtr||byRPtr<=p->bySlaveWPtr)) //--w--r--
		   )
		{//已经读过，不再属于未读事件
			p->bySlaveRPtr = byRPtr+1;
		}
		memcpy(pEvent,&p->SlaveEvent[byRPtr],sizeof(TGBEvent2));
		if ( ERC_VALUE(pEvent->byERC) == 0 || ERC_VALUE(pEvent->byERC) > 64 || pEvent->byLen < 2 ) 
		{//非法数据,手动填充数据，正常不应该运行至此，运行至此原因不明
		//	Trace( "SlaveEvent[%d] byERC[%d] byLen[%d]", byRPtr, pEvent->byERC, pEvent->byLen );
			GB28_DT15ToDW( (GB28_DATA_TYPE_15*)pEvent->Buf, &dwTime, TD21 ); //时间
			pEvent->Buf[5] = pEvent->byERC;
			pEvent->Buf[6] = pEvent->byLen;
			pEvent->byERC = ERC0; //无效
			pEvent->byLen = 7;
			return TRUE;
		}
	}
	pEvent->byERC = ERC_VALUE(pEvent->byERC);
	return TRUE;
}

/**************************************************************
 *	函 数 名 : ReadEventRecInfo
 *	函数功能 : 终端事件标识信息
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : void
 *	参数说明 : BYTE *pBuf
**************************************************************/
void ReadEventRecInfo(BYTE *pBuf)
{
WORD wI;
BYTE byTmp,byTmp2;
TGBEvent *p=gpGBEvent;
TGBEvent2 *pEvent=p->MainEvent;
TGBEvent2 *pEvent2=p->SlaveEvent;

	memset(pBuf,0,8);
	for(wI=0;wI<256;wI++,pEvent++,pEvent2++)
	{
		if((ERC_VALUE(pEvent->byERC) > 0) && (ERC_VALUE(pEvent->byERC) < 65))
		{
			byTmp	= ERC_VALUE(pEvent->byERC)/8;
			byTmp2	= ERC_VALUE(pEvent->byERC)%8;
			pBuf[byTmp]	|= (1<<byTmp2);
		}
		if((ERC_VALUE(pEvent2->byERC) > 0) && (ERC_VALUE(pEvent2->byERC) < 65))
		{
			byTmp	= ERC_VALUE(pEvent2->byERC)/8;
			byTmp2	= ERC_VALUE(pEvent2->byERC)%8;
			pBuf[byTmp]	|= (1<<byTmp2);
		}
	}
}

/**************************************************************
 *	函 数 名 : ReadLastEventInfo
 *	函数功能 : 液晶显示事件信息
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : void
 *	参数说明 : BYTE byType,
//				BYTE byNo,
//				BYTE *pbyERC,
//				TTime *pTime
**************************************************************/
void ReadLastEventInfo(BYTE byType,BYTE byNo,BYTE *pbyERC,TTime *pTime)
{
TGBEvent *p=gpGBEvent;
TGBEvent2 *pEvent;	
TTime Time,Time2;
BYTE byPtr;
	
	if(NULLP == p)
		return;
	if(byType)
	{
		byPtr	= (BYTE)(p->byMainWPtr-byNo);
		pEvent	= &p->MainEvent[byPtr];
	}
	else
	{
		byPtr	= (BYTE)(p->bySlaveWPtr-byNo);
		pEvent	= &p->SlaveEvent[byPtr];
	}
	GB28_DT15ToTime((GB28_DATA_TYPE_15*)pEvent->Buf,&Time,TD12);
	*pbyERC	= pEvent->byERC;
	if(ERC_VALUE(pEvent->byERC) == 14)
	{
#if FUNC_POWERDWNCHK//zdzh		zhj 2014.7.15
		GB28_DT15ToTime((GB28_DATA_TYPE_15*)&pEvent->Buf[1],&Time,TD12);
		GB28_DT15ToTime((GB28_DATA_TYPE_15*)&pEvent->Buf[6],&Time2,TD12);
#else
		GB28_DT15ToTime((GB28_DATA_TYPE_15*)&pEvent->Buf[5],&Time2,TD12);
#endif
		if( ERC_GETFLAG(pEvent->byERC) )
		{
			memcpy(pTime,&Time2,sizeof(TTime));
		}
		else
			memcpy(pTime,&Time,sizeof(TTime));
	}
	else
		memcpy(pTime,&Time,sizeof(TTime));
//#if((GB_RULE == GB_FK2005)&&(MUSER == MAR_JI_LIN))
//	if(ERC_VALUE(pEvent->byERC) == 31)
//	{
//		if((pEvent->Buf[5] & 0x80) == 0)
//			*pbyERC	|= 0x80;
//	}
//#endif
}

void ReadLastEvent(BYTE *pbyERC,TTime *pTime)
{
BYTE byMErc=0,bySErc=0;
DWORD dwMTime=0,dwSTime=0;
TTime MTime,STime;

	
	if(GetEventEC(1))
	{
		ReadLastEventInfo(1,1,&byMErc,&MTime);
		dwMTime = Time2Sec(&MTime);
	}
	if(GetEventEC(0))
	{
		ReadLastEventInfo(0,1,&bySErc,&STime);
		dwSTime = Time2Sec(&STime);
	}
	if(dwMTime >= dwSTime)
	{
		*pbyERC = byMErc;
		memcpy(pTime,&MTime,sizeof(TTime));
	}
	else
	{
		*pbyERC = bySErc;
		memcpy(pTime,&STime,sizeof(TTime));
	}
}

/**************************************************************
 *	函 数 名 : WriteEvent
 *	函数功能 : 写事件 
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : void
 *	参数说明 : WORD wEventNo,
//				DWORD dwFlag,--ON/发生--OFF中止
//				DWORD *pData, byDataCnt - pData 数组的个数
**************************************************************/
void WriteEvent( WORD wEventNo, DWORD dwFlag, DWORD *pData, BYTE byDataCnt )
{
TGBEvent *p=gpGBEvent;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(wEventNo-1)/8,byTmp2=(wEventNo-1)%8;
TGBEvent2 *pEvent;		
WORD wEventCnt = 0;

	if(wEventNo > 128)
		return;
#if(MUSER == MAR_SHAN_DONG)
	if(wEventNo != 14)
	{//山东用户要求停上电事件不管设不设置都要存贮
		if((pSysCfg->Flag_EventRec[byTmp] & (1<<byTmp2)) == 0)
			return;
	}
#else
	if((pSysCfg->Flag_EventRec[byTmp] & (1<<byTmp2)) == 0)
		return;
#endif
	if((pSysCfg->Flag_EventLev[byTmp] & (1<<byTmp2))
#if(MUSER == MAR_SHAN_DONG)
		||(wEventNo == 14)
#endif
		)
	{//重要事件
#if FUNC_POWERDWNCHK || FUNC_METEREVENT//zdzh
		wEventCnt = GetEventCount( (BYTE)wEventNo, 1 ); //指定ERC事件个数
		if( wEventCnt>=MAX_NUM_ERC )
			MoveEventRec( (BYTE)wEventNo, 1 );
#endif
		pEvent	= &p->MainEvent[p->byMainWPtr];
		if(ToGBEvent((BYTE)wEventNo,dwFlag,pData,byDataCnt,pEvent))	
		{
			p->byMainWPtr++;
		}		
		if((wEventNo == 14)&&(dwFlag == ON))
		{//上电事件生成,提醒上报后保留读写指针
			if(gbyUpCount < 6)
			{
				gbyUpCount++;
				gbyUpSave	= 1;
			}
		}
	}
	else
	{//一般事件
#if FUNC_POWERDWNCHK || FUNC_METEREVENT//zdzh
		wEventCnt = GetEventCount( (BYTE)wEventNo, 0 );
		if( wEventCnt>=MAX_NUM_ERC )
			MoveEventRec( (BYTE)wEventNo, 0 );
#endif
		pEvent	= &p->SlaveEvent[p->bySlaveWPtr];
		if(ToGBEvent((BYTE)wEventNo,dwFlag,pData,byDataCnt,pEvent))	
		{
			p->bySlaveWPtr++;
		}
	}
}

void ClearFKEvent(void)
{
TGBEvent *p=gpGBEvent;

	if(NULLP == p)
		return;
	memset(p,0,sizeof(TGBEvent));
	p->dwImagicB	= IMAGIC_END;
	p->dwImagicE	= IMAGIC_START;
	almSave();
}

void InitAlm2(void)
{
DWORD dwFileLen=sizeof(TGBEvent);
char szName[]=DATA_PATH"/NVRAM/SYSEVENT.NVM";
TFileRead FR;
TFileInfo FI;
TGBEvent *p;

	gbyUpSave	= 0;
	gbyUpCount	= 0;
	p	= NvAlloc(sizeof(TGBEvent),MMID_EVENT);
	gpGBEvent	= p;
	//为了和南网分开，将开始标志和结束标志互调
	if((p->dwImagicB == IMAGIC_END) && (p->dwImagicE == IMAGIC_START))
	{
		return;
	}
	Trace("Init Alm Info");
	FileGetInfo(szName,&FI);
	FR.iszName	= szName;
	if(FI.FileLen != dwFileLen)
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(p,0,dwFileLen);
		p->dwImagicB	= IMAGIC_END;
		p->dwImagicE	= IMAGIC_START;
		return;
	}
	FR.idwOffset= 0;
	FR.idwBufLen= dwFileLen;
	FR.ipvBuf	= p;
	FileRead(&FR);
	if((p->dwImagicB == IMAGIC_END) && (p->dwImagicE == IMAGIC_START))
	{
		return;
	}
	memset(p,0,dwFileLen);
	p->dwImagicB	= IMAGIC_END;
	p->dwImagicE	= IMAGIC_START;
}

#if(MUSER==MAR_ZHE_JIANG)
extern BOOL ReadRomTime(TRecTime *pTRecTm);
BOOL gbLastSaveErrorFlag;//无电池保存历史数据标识
BYTE gbyRequestTimeFlag = 1;  //请求对时标识
BYTE gbyRePOWERDWNCHKFlag = 0;
#endif

void InitAlm(void)
{
#if(MUSER==MAR_ZHE_JIANG)
TRecTime tRecTm;
DWORD Para[5];
DWORD dwNowSecs;
#endif
	
	InitAlm2();
	#if(MUSER==MAR_ZHE_JIANG)
	//上电补报上次停电事件
	if( ReadRomTime(&tRecTm) )
	{
		if(tRecTm.dwTime == gpSysData->dwStopTime) 
		{//T1 == T2
			gbLastSaveErrorFlag = FALSE;	//数据有效				
		}
		else
		{//突然掉电、掉电事件未生成，需要补报
			dwNowSecs = indw(MREG_Y2KSECS);
			if((dwNowSecs > tRecTm.dwTime) && ((dwNowSecs-tRecTm.dwTime)>30)) //zhj 2015.3.5 防止异常复位导致误报停上电事件
			{
				pRI->byACDCFlag		= 0xA5;
				gbLastSaveErrorFlag = TRUE;		//数据无效	
			}
			else
				gbLastSaveErrorFlag = FALSE;	
		}			
	}
	else  //读取铁电失败,认为上次发生了掉电
		gbLastSaveErrorFlag		= FALSE;	//数据有效	
	
	if(gbLastSaveErrorFlag)
	{
		gpSysData->dwStopTime = tRecTm.dwTime; 
	#if FUNC_POWERDWNCHK//zdzh
		Para[0] = BIT0;
		Para[1]	= gpSysData->dwStopTime;
		Para[2] = 0xFFFFFFFF;	
		WriteEvent(14,OFF,Para,3);
	#else
		Para[0]	= gpSysData->dwStopTime;
		Para[1] = 0xFFFFFFFF;	
		WriteEvent(14,OFF,Para,2);
	#endif
	}
#endif
}

BOOL ToGBEvent( BYTE byERCNo, DWORD dwFlag, DWORD *pData, BYTE byDataCnt, TGBEvent2 *pEvent )
{
	DATA_TYPE_ERC_UNION uERC;
	DATA_TYPE_DT_UNION uDT;
	GB28_DATA_SHELL_BASE ShBaseUp;
	GBEvent_UNION uGBEvt;
	BYTE byDataInd = 0, byInd, byCnt;
	TTime time;
	DWORD dwMaxAddr; //地址最大限制
	long lSim;//直流模拟量
#if(CUR_RULE == DLT698_BPG)
	DWORD dwMeterAddr;
	WORD wMeterAddrEx;
#endif	
	CHECKPTR( pData, FALSE );
	CHECKPTR( pEvent, FALSE );

	ShBaseUp._pCursor = pEvent;
	uERC.pERCBase = ShBaseUp._pCursor;
	dwMaxAddr = (DWORD)pEvent->Buf + sizeof(pEvent->Buf); //数组最大
#if(MUSER == MAR_AN_HUI)
	if ( (byERCNo!=ERC41) && (byERCNo != ERC52) && (byERCNo != ERC51) )
#elif(FUNC_POWERDWNCHK)//zdzh
	if(byERCNo!=ERC41&&(byERCNo!=ERC14))
#else
	if ( byERCNo!=ERC41 )
#endif
	{
		Sec2Time( pData[byDataInd++], &time );
		GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, &time, TD21 );
	}
	if( !AddERC( &ShBaseUp, (EVENT_TYPE)byERCNo ) ) //只使用ShBaseUp中的_pCursor
	{
		return FALSE;
	}
	//至此，除3，22需要指定le,其他的base都不必再处理
	switch( byERCNo ) 
	{
	case ERC1://数据初始化和版本变更记录
		if ( byDataCnt != 4 ) 
		{
			return FALSE;
		}
		uERC.pERC1Up->byEventFlag = (BYTE)(pData[byDataInd++]);
		//zhj 2014.5.29
		if(pData[byDataInd] > 0xC000) //原1101000版本格式
		{
			DF_sprintf( uERC.pERC1Up->szPrvVer, "%d.%d%d", 
				pData[byDataInd]/100000, (pData[byDataInd]%100000)/1000, (pData[byDataInd]%1000)/10 );
		}
		else //新B.x.xx版本格式
		{
			DF_sprintf( uERC.pERC1Up->szPrvVer, "%X%X%02X", 
				HIBYTE(pData[byDataInd])>>4, HIBYTE(pData[byDataInd])&0x0F, LOBYTE(pData[byDataInd]) );
		}
		++byDataInd;
		DF_sprintf( uERC.pERC1Up->szNowVer, "%X%X%02X",
			HIBYTE(pData[byDataInd])>>4, HIBYTE(pData[byDataInd])&0x0F, LOBYTE(pData[byDataInd]) );
		++byDataInd;
		return TRUE;
	case ERC2://参数丢失记录
		if ( byDataCnt != 2 ) 
		{
			return FALSE;
		}
		uERC.pERC2Up->byEventFlag = (BYTE)pData[byDataInd++];
		return TRUE;
	case ERC3://参数变更记录
		if ( byDataCnt < 2 ) 
		{
			return FALSE;
		}
		uERC.pERC3Up->byMAddr = (BYTE)pData[byDataInd++];
		uGBEvt.pDUI = (GB28_DATA_UNIT_ID*)&uERC.pERC3Up->_byArrayStartAddr;
		byCnt = 0;
		while ( byDataInd < byDataCnt && (DWORD)uGBEvt.pDUI<=(dwMaxAddr-sizeof(GB28_DATA_UNIT_ID)) )
		{
			memcpy( uGBEvt.pDUI, &pData[byDataInd++], sizeof(GB28_DATA_UNIT_ID) );
			++uGBEvt.pDUI;
			++byCnt;
		}
		uERC.pERC3Up->base.byLe = byCnt*sizeof(GB28_DATA_UNIT_ID) 
								+ sizeof(GB28_DATA_AFN0E_ERC3_UP)
								- 2 - sizeof(BYTE);
		return TRUE;
	case ERC4://状态量变位事件
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
		uERC.pERC4Up->byStateChange = (BYTE)pData[byDataInd++];
		uERC.pERC4Up->byNowState = 0xFF^(BYTE)pData[byDataInd++];//0-分;1-合
		return TRUE;
	case ERC5://遥控跳闸记录
		if ( byDataCnt != 4 ) 
		{
			return FALSE;
		}
		uERC.pERC5Up->byTZLC = (BYTE)(1<<(pData[byDataInd++]-1));
		GB28_DT02ToLong( &uERC.pERC5Up->dtGL, (long*)&pData[byDataInd++], TD21, M_1 );//1W
		GB28_DT02ToLong( &uERC.pERC5Up->dtGLAfter2, (long*)&pData[byDataInd++], TD21, M_1 );//1W
		return TRUE;
	case ERC6://功控跳闸记录
		if ( byDataCnt != 7 )
		{
			return FALSE;
		}
		uERC.pERC6Up->byPn = (BYTE)(pData[byDataInd++]&0x3F);
		uERC.pERC6Up->byTZLC = (BYTE)(1<<(pData[byDataInd++]-1));
		switch( pData[byDataInd++] )
		{
		case MT_TMPK://时段控
			uERC.pERC6Up->byGKLB = BIT0;
			break;
		case MT_FRPK://厂休控
			uERC.pERC6Up->byGKLB = BIT1;
			break;
		case MT_BTPK://报停控
			uERC.pERC6Up->byGKLB = BIT2;
			break;
		case MT_PDPK://下浮控
			uERC.pERC6Up->byGKLB = BIT3;
			break;
		}
		GB28_DT02ToLong( &uERC.pERC6Up->dtGLBefore, (long*)&pData[byDataInd++], TD21, M_1 );//1W
		GB28_DT02ToLong( &uERC.pERC6Up->dtGLAfter, (long*)&pData[byDataInd++], TD21, M_1 );//1W
		GB28_DT02ToLong( &uERC.pERC6Up->dtGLDZ, (long*)&pData[byDataInd++], TD21, M_1 );//1W
		return TRUE;
	case ERC7://电控跳闸记录
		if ( byDataCnt != 6 ) 
		{
			return FALSE;
		}
		uERC.pERC7Up->byPn = (BYTE)(pData[byDataInd++]&0x3F);
		uERC.pERC7Up->byTZLC = (BYTE)(1<<(pData[byDataInd++]-1));
		uERC.pERC7Up->byDKLB = 0;
		switch( pData[byDataInd++] ) 
		{
		case MT_MEK://月电控
			uERC.pERC7Up->byDKLB = BIT0;
			break;
		case MT_BEK://购电控
			uERC.pERC7Up->byDKLB = BIT1;
			break;
		}
		GB28_DT03ToLong( &uERC.pERC7Up->dtDL, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC7Up->dtDLDZ, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		return TRUE;
	case ERC8://电能表参数变更
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
		uERC.pERC8Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC8Up->byChangeFlag = (BYTE)pData[byDataInd++];
//#if(GB2008_DEFINE_EX == HB_SHAN_XI_6203_EX)
//		uERC.pERC8Up->byChangeFlag &= ~0x31; //取消D0 D4 D5 功能
//		if (uERC.pERC8Up->byChangeFlag==0)
//		{//
//			return FALSE;
//		}
//#endif
		return TRUE;
	case ERC9://电流回路异常
	case ERC10://电压回路异常
		if ( byDataCnt != 10 ) 
		{
			return FALSE;
		}
		uERC.pERC9Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC9Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC9Up->byExpFlag = (BYTE)pData[byDataInd++];
		for( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT07ToDW( &uERC.pERC9Up->dtU[byInd], &pData[byDataInd++], TD21, M_10 );//0.01V
		}
		for( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT25ToLong( &uERC.pERC9Up->dtI[byInd], (long*)&pData[byDataInd++], TD21, M_1 );//0.001A
		}
		GB28_DT14ToDW( &uERC.pERC9Up->dtZXYGZ, &pData[byDataInd++], TD21 );//0.001kWh
		return TRUE;
	case ERC11://相序异常
		if ( byDataCnt != 9 ) 
		{
			return FALSE;
		}
		uERC.pERC11Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC11Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		for( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT05ToLong( &uERC.pERC11Up->dtU[byInd], (long*)&pData[byDataInd++], TD21, M_10 );//0.01度
		}
		for( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT05ToLong( &uERC.pERC11Up->dtI[byInd], (long*)&pData[byDataInd++], TD21, M_10 );//0.01度
		}
		GB28_DT14ToDW( &uERC.pERC11Up->dtZXYGZ, &pData[byDataInd++], TD21 );//0.001kWh
		return TRUE;
	case ERC12://电能表时间超差
		if ( byDataCnt != 2 ) 
		{
			return FALSE;
		}
		uERC.pERC12Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC12Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		return TRUE;
	case ERC13://电表故障信息
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
		uERC.pERC13Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC13Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC13Up->byExpFlag = (BYTE)pData[byDataInd++];
		return TRUE;
	case ERC14://终端停/上电事件
		#if(FUNC_POWERDWNCHK)//zdzh
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
//		if( dwFlag )
		uERC.pERC14Up->byValidAttr = (BYTE)pData[byDataInd++];
		Sec2Time( pData[byDataInd++], &time );
		GB28_DT15ToTime( &uERC.pERC14Up->dtTDTime, &time, TD21 );
		#else	
		if ( byDataCnt != 2 ) 
		{
			return FALSE;
		}
		#endif
		if(pData[byDataInd] == 0xFFFFFFFF)
		{//停电、上电时间无效
			uERC.pERC14Up->dtSDTime.byDay	= 0xEE;
			uERC.pERC14Up->dtSDTime.byHour	= 0xEE;
			uERC.pERC14Up->dtSDTime.byMin	= 0xEE;
			uERC.pERC14Up->dtSDTime.byMon	= 0xEE;
			uERC.pERC14Up->dtSDTime.byYear	= 0xEE;
			byDataInd++;
		}
		else
		{
			Sec2Time( pData[byDataInd++], &time );
			GB28_DT15ToTime( &uERC.pERC14Up->dtSDTime, &time, TD21 );
		}
		ERC_SETFLAG( uERC.pERC14Up->base.byERC, ON==dwFlag );
		return TRUE;
	case ERC15://谐波越限告警
		if ( byDataCnt != XB_NUM+4 ) 
		{
			return FALSE;
		}
		uERC.pERC15DLUp->wPn = (WORD)pData[byDataInd++];
		uERC.pERC15DLUp->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC15DLUp->byExpFlag = (BYTE)pData[byDataInd++];
		uERC.pERC15DLUp->byXBYXFlag[0] = LLBYTE(pData[byDataInd]);
		uERC.pERC15DLUp->byXBYXFlag[1] = LHBYTE(pData[byDataInd]);
		uERC.pERC15DLUp->byXBYXFlag[2] = HLBYTE(pData[byDataInd++]);

		if ( uERC.pERC15DLUp->byExpFlag&BIT7 ) 
		{//电流
			for ( byInd=0; byInd<XB_NUM; ++byInd )
			{
				GB28_DT06ToLong( &uERC.pERC15DLUp->dtDLValue[byInd], (long*)&pData[byDataInd++], TD21, M_10 );//0.001A
			}
			return TRUE;
		}
		//电压
		for ( byInd=0; byInd<XB_NUM; ++byInd )
		{
			GB28_DT05ToLong( &uERC.pERC15DYUp->dtDYHYL[byInd], (long*)&pData[byDataInd++], TD21, M_10 );//0.001A
		}
		return TRUE;
	case ERC16://直流模拟量越限记录
		if ( byDataCnt != 4 ) 
		{
			return FALSE;
		}
		uERC.pERC16Up->byPn = (BYTE)pData[byDataInd++];
		uERC.pERC16Up->byPn |= ( (dwFlag==ON) ? BIT7 : 0 );
		uERC.pERC16Up->byYXFlag = (BYTE)pData[byDataInd++];
		lSim = pData[byDataInd++]*GetSimMulit( (BYTE)(uERC.pERC16Up->byPn&0x3F) );
		GB28_DT02ToLong( &uERC.pERC16Up->dtZLMNLData, &lSim, TD21, M_1 );
		return TRUE;
	case ERC17://电压/电流不平衡度越限记录
		if ( byDataCnt != 11 ) 
		{
			return FALSE;
		}
		uERC.pERC17Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC17Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC17Up->byExpFlag = (BYTE)pData[byDataInd++];
		GB28_DT05ToLong( &uERC.pERC17Up->dtDYBPHD, (long*)&pData[byDataInd++], TD21, M_10 );
		GB28_DT05ToLong( &uERC.pERC17Up->dtDLBPHD, (long*)&pData[byDataInd++], TD21, M_10 );
		for( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT07ToDW( &uERC.pERC17Up->dtU[byInd], &pData[byDataInd++], TD21, M_10 );//0.01V
		}
		for( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT25ToLong( &uERC.pERC17Up->dtI[byInd], (long*)&pData[byDataInd++], TD21, M_1 );//0.001A
		}

		return TRUE;
#if(MAX_CAP_NUM)
	case ERC18://电容器投切自锁记录
		if ( byDataCnt != 7 ) 
		{
			return FALSE;
		}
		uERC.pERC18Up->wPn = pData[byDataInd++];
		uERC.pERC18Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC18Up->byExpFlag = (BYTE)pData[byDataInd++];
		uERC.pERC18Up->wGroupFlag = (WORD)pData[byDataInd++];
		GB28_DT05ToLong( &uERC.pERC18Up->dtGLYS, (long*)&pData[byDataInd++], TD21, M_10 );
		GB28_DT23ToDW( &uERC.pERC18Up->dtGLGL, &pData[byDataInd++], TD21, M_1 );//0.1var
		GB28_DT07ToDW( &uERC.pERC18Up->dtDY, &pData[byDataInd++], TD21, M_10 );//0.01v
		return TRUE;
#endif//#if(MAX_CAP_NUM)
	case ERC19://购电参数设置记录
		if ( byDataCnt != 9 ) 
		{
			return FALSE;
		}
		uERC.pERC19Up->byPn = (BYTE)(pData[byDataInd++]&0x3F);
		uERC.pERC19Up->dwGDNo = pData[byDataInd++];
		uERC.pERC19Up->byFreshFlag = (BYTE)pData[byDataInd++];
		GB28_DT03ToLong( &uERC.pERC19Up->dtGDValue, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC19Up->dtWarnLmt, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC19Up->dtCutLmt, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC19Up->dtRemainDLBefore, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC19Up->dtRemainDLAfter, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		return TRUE;
	case ERC20://密码错误记录
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
		uERC.pERC20Up->szWrongPWD[0]=LOBYTE(pData[byDataInd]);
		uERC.pERC20Up->szWrongPWD[1]=HIBYTE(pData[byDataInd++]);
		uERC.pERC20Up->byMSA = (BYTE)pData[byDataInd++];
		return TRUE;
	case ERC21://终端故障记录
		if ( byDataCnt != 2 ) 
		{
			return FALSE;
		}
		uERC.pERC21Up->byErrorCode = (BYTE)pData[byDataInd++];
		return TRUE;
	case ERC22://有功总电能量差动越限事件记录
		if ( byDataCnt < 8 ) 
		{
			return FALSE;
		}
		uERC.pERC22Up->byZDGroupNo = (BYTE)pData[byDataInd++];
		uERC.pERC22Up->byZDGroupNo |= ( (dwFlag==ON) ? BIT7 : 0 );
		GB28_DT03ToLong( &uERC.pERC22Up->dtDBDNLTotal, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC22Up->dtCZDNLTotal, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		uERC.pERC22Up->byDDValue = (BYTE)pData[byDataInd++];
		GB28_DT03ToLong( &uERC.pERC22Up->dtJDValue, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		uERC.pERC22Up->byDBMPCnt = (BYTE)pData[byDataInd++];
		uGBEvt.pE22Arry2 = GetERC22Array2( uERC.pERC22Up ); //参照总加组测量点
		uDT.pDT14 = (GB28_DATA_TYPE_14*)&uERC.pERC22Up->_byDBArrayStartAddr;
		for ( byInd=0; byInd<uERC.pERC22Up->byDBMPCnt; ++byInd )
		{//对比总加组测量点
			if ( byDataInd>=byDataCnt || (DWORD)uDT.pDT14>(dwMaxAddr-sizeof(GB28_DATA_TYPE_14)) ) 
			{
				return FALSE;
			}
			GB28_DT14ToDW( uDT.pDT14, &pData[byDataInd++], TD21 );
			++uDT.pDT14;
		}
		uDT.pDT14 = (GB28_DATA_TYPE_14*)&uGBEvt.pE22Arry2->_byDBArrayStartAddr;
		for ( byInd=0; byInd<uGBEvt.pE22Arry2->byCZMPCnt; ++byInd )
		{//参照总加组测量点
			if ( byDataInd>=byDataCnt || (DWORD)uDT.pDT14>(dwMaxAddr-sizeof(GB28_DATA_TYPE_14)) ) 
			{
				return FALSE;
			}
			GB28_DT14ToDW( uDT.pDT14, &pData[byDataInd++], TD21 );
			++uDT.pDT14;
		}
		uERC.pERC22Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC22_UP) - 2 - sizeof(BYTE)
									+ uERC.pERC22Up->byDBMPCnt*sizeof(GB28_DATA_TYPE_14)
									+ sizeof(GB28_DATA_AFN0E_ERC22_UP_ARRAY2) - sizeof(BYTE)
									+ uGBEvt.pE22Arry2->byCZMPCnt*sizeof(GB28_DATA_TYPE_14);
		return TRUE;
	case ERC23://电控告警事件
		if ( byDataCnt != 6 ) 
		{
			return FALSE;
		}
		uERC.pERC23Up->byGrpNo = (BYTE)pData[byDataInd++];
		uERC.pERC23Up->byEnterLC = (BYTE)pData[byDataInd++];
		switch( pData[byDataInd++] ) 
		{
		case MT_MEK://月电控
			uERC.pERC23Up->byDKType = 1;
			break;
		case MT_BEK://购电控
			uERC.pERC23Up->byDKType = 2;
			break;
		}
		GB28_DT03ToLong( &uERC.pERC23Up->dtDNL, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		GB28_DT03ToLong( &uERC.pERC23Up->dtDNLCon, (long*)&pData[byDataInd++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
		return TRUE;
	case ERC24://电压越限记录
		if ( byDataCnt != 6 ) 
		{
			return FALSE;
		}
		uERC.pERC24Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC24Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC24Up->byYXFlag = (BYTE)pData[byDataInd++];
		for ( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT07ToDW( &uERC.pERC24Up->dtU[byInd], &pData[byDataInd++], TD21, M_10 );//0.01v
		}
		return TRUE;
	case ERC25://电流越限记录
		if ( byDataCnt != 6 ) 
		{
			return FALSE;
		}
		uERC.pERC25Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC25Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC25Up->byYXFlag = (BYTE)pData[byDataInd++];
		for ( byInd=0; byInd<3; ++byInd )
		{
			GB28_DT25ToLong( &uERC.pERC25Up->dtI[byInd], (long*)&pData[byDataInd++], TD21, M_1 );//0.001A
		}
		return TRUE;
	case ERC26://视在功率越限记录
		if ( byDataCnt != 5 ) 
		{
			return FALSE;
		}
		uERC.pERC26Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC26Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC26Up->byYXFlag = (BYTE)pData[byDataInd++];
		GB28_DT23ToDW( &uERC.pERC26Up->dtSZGL, &pData[byDataInd++], TD21, M_1 );
		GB28_DT23ToDW( &uERC.pERC26Up->dtSZGLLmt, &pData[byDataInd++], TD21, M_1 );
		return TRUE;
	case ERC27://电能表示度下降记录
		if ( byDataCnt != 4 ) 
		{
			return FALSE;
		}
		uERC.pERC27Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC27Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		GB28_DT14ToDW( &uERC.pERC27Up->dtYGZBefore, &pData[byDataInd++], TD21 );
		GB28_DT14ToDW( &uERC.pERC27Up->dtYGZAfter, &pData[byDataInd++], TD21 );
		return TRUE;
	case ERC28://电能量超差记录
		if ( byDataCnt != 5 ) 
		{
			return FALSE;
		}
		uERC.pERC28Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC28Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		GB28_DT14ToDW( &uERC.pERC28Up->dtDYYGZ, &pData[byDataInd++], TD21 );
		GB28_DT14ToDW( &uERC.pERC28Up->dtYGZ, &pData[byDataInd++], TD21 );
		GB28_DT22ToDW( &uERC.pERC28Up->dtCCFZ, &pData[byDataInd++], TD21, M_100 );//0.001
		return TRUE;
	case ERC29://电能表飞走记录
		if ( byDataCnt != 5 ) 
		{
			return FALSE;
		}
		uERC.pERC29Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC29Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		GB28_DT14ToDW( &uERC.pERC29Up->dtPrvYGZ, &pData[byDataInd++], TD21 );
		GB28_DT14ToDW( &uERC.pERC29Up->dtNowYGZ, &pData[byDataInd++], TD21 );
//		uERC.pERC29Up->byFZFZ = (BYTE)pData[byDataInd++];
		GB28_DT22ToDW( &uERC.pERC29Up->dtFZFZ, &pData[byDataInd++], TD21, M_100 );//0.001
		return TRUE;
	case ERC30://电能表停走记录
		if ( byDataCnt != 4 ) 
		{
			return FALSE;
		}
//		Trace( "pn=%d", pData[1] );
		uERC.pERC30Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC30Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		GB28_DT14ToDW( &uERC.pERC30Up->dtYGZ, &pData[byDataInd++], TD21 );
		uERC.pERC30Up->byTZFZ = (BYTE)pData[byDataInd++];
//		Trace( "uERC.pERC30Up->byPn=%d", uERC.pERC30Up->byPn );
		return TRUE;
	case ERC31://485抄表失败事件记录
		if ( byDataCnt != 5 ) 
		{
			return FALSE;
		}
		uERC.pERC31Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC31Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		Sec2Time( pData[byDataInd++], &time );
		GB28_DT15ToTime( &uERC.pERC31Up->dtCBTime, &time, TD21 );
		GB28_DT14ToDW( &uERC.pERC31Up->dtAP, &pData[byDataInd++], TD21 );
		GB28_DT11ToDW( &uERC.pERC31Up->dtRP, &pData[byDataInd++], TD21, M_10 );
		return TRUE;
	case ERC32://月通信超流量记录
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
		uERC.pERC32Up->dwCurFlow = pData[byDataInd++];
		uERC.pERC32Up->dwMonFlowLmt = pData[byDataInd++];
		return TRUE;
	case ERC33://电能表运行状态字变位事件记录
		if ( byDataCnt != 16 ) 
		{
			return FALSE;
		}
		uERC.pERC33Up->wPn = (WORD)pData[byDataInd++];
		for ( byInd=0; byInd<7; ++byInd )
		{
			uERC.pERC33Up->wStatCFlag[byInd] = (WORD)pData[byDataInd++];
		}
		for ( byInd=0; byInd<7; ++byInd )
		{
			uERC.pERC33Up->wStat[byInd] = (WORD)pData[byDataInd++];
		}
		return TRUE;

	case ERC34://CT异常事件记录
		if ( byDataCnt != 3 ) 
		{
			return FALSE;
		}
		uERC.pERC34Up->wPn = (WORD)pData[byDataInd++];
		uERC.pERC34Up->wPn |= ( (dwFlag==ON) ? BIT15 : 0 );
		uERC.pERC34Up->byFlag = (BYTE)pData[byDataInd++];
		return TRUE;
	case ERC35://发现未知电表事件记录
		if ( byDataCnt < 3 ) 
		{
			return FALSE;
		}
		uERC.pERC35Up->byPortNo = (BYTE)pData[byDataInd++];
		uERC.pERC35Up->byNum = (BYTE)pData[byDataInd++];
		uGBEvt.pE35Arry = (GB28_DATA_AFN0E_ERC35_UP_ARRAY*)&uERC.pERC3Up->_byArrayStartAddr;
		byCnt = 0;
		for( byDataInd=0; byDataInd<uERC.pERC35Up->byNum; ++byDataInd )
		{
			uGBEvt.pE35Arry->byProt = (BYTE)pData[byDataInd++];
			uGBEvt.pE35Arry->bySign = (BYTE)pData[byDataInd++];
			wMeterAddrEx = (WORD)pData[byDataInd++];
			dwMeterAddr = pData[byDataInd++];
			if ( !GB28_DT12ToDWW( &uGBEvt.pE35Arry->dtMeterAddr, &dwMeterAddr, &wMeterAddrEx, TD21 ) )
			{
				return FALSE;
			}
		}
		uERC.pERC3Up->base.byLe = uERC.pERC35Up->byNum*sizeof(GB28_DATA_AFN0E_ERC35_UP_ARRAY) 
								+ sizeof(GB28_DATA_AFN0E_ERC35_UP)
								- 2 - sizeof(BYTE);
		return TRUE;
#if(MUSER == MAR_JIANG_SU)
	case ERC36:
		if(byDataCnt < 33)
			return FALSE;
		GB28_DT14ToDW( &uERC.pERC36Up->dtZY, &pData[byDataInd++], TD21 );
		GB28_DT14ToDW( &uERC.pERC36Up->dtFY, &pData[byDataInd++], TD21 );
		GB28_DT11ToDW( &uERC.pERC36Up->dtWG1,&pData[byDataInd++], TD21 ,M_10);
		GB28_DT11ToDW( &uERC.pERC36Up->dtWG2,&pData[byDataInd++], TD21 ,M_10);
		GB28_DT11ToDW( &uERC.pERC36Up->dtWG3,&pData[byDataInd++], TD21 ,M_10);
		GB28_DT11ToDW( &uERC.pERC36Up->dtWG4,&pData[byDataInd++], TD21 ,M_10);
        GB28_DT07ToDW( &uERC.pERC36Up->Va,&pData[byDataInd++],TD21,M_10);
        GB28_DT07ToDW( &uERC.pERC36Up->Vb,&pData[byDataInd++],TD21,M_10);
        GB28_DT07ToDW( &uERC.pERC36Up->Vc,&pData[byDataInd++],TD21,M_10);
        GB28_DT25ToLong( &uERC.pERC36Up->Ia, (long*)&pData[byDataInd++], TD21, M_1 );//0.001A
        GB28_DT25ToLong( &uERC.pERC36Up->Ib, (long*)&pData[byDataInd++], TD21, M_1 );//0.001A
        GB28_DT25ToLong( &uERC.pERC36Up->Ic, (long*)&pData[byDataInd++], TD21, M_1 );//0.001A
		GB28_DT09ToLong( &uERC.pERC36Up->P0,(long*)&pData[byDataInd++],TD21,M_1);
		GB28_DT09ToLong( &uERC.pERC36Up->Pa,(long*)&pData[byDataInd++],TD21,M_1);
		GB28_DT09ToLong( &uERC.pERC36Up->Pb,(long*)&pData[byDataInd++],TD21,M_1);	
		GB28_DT09ToLong( &uERC.pERC36Up->Pc,(long*)&pData[byDataInd++],TD21,M_1);
		GB28_DT09ToLong( &uERC.pERC36Up->Q0,(long*)&pData[byDataInd++],TD21,M_1);
		GB28_DT09ToLong( &uERC.pERC36Up->Qa,(long*)&pData[byDataInd++],TD21,M_1);
		GB28_DT09ToLong( &uERC.pERC36Up->Qb,(long*)&pData[byDataInd++],TD21,M_1);
		GB28_DT09ToLong( &uERC.pERC36Up->Qc,(long*)&pData[byDataInd++],TD21,M_1);
        GB28_DT05ToLong( &uERC.pERC36Up->PE0, (long*)&pData[byDataInd++], TD21, M_10 );
        GB28_DT05ToLong( &uERC.pERC36Up->PEa, (long*)&pData[byDataInd++], TD21, M_10 );
        GB28_DT05ToLong( &uERC.pERC36Up->PEb, (long*)&pData[byDataInd++], TD21, M_10 );	
        GB28_DT05ToLong( &uERC.pERC36Up->PEc, (long*)&pData[byDataInd++], TD21, M_10 );	
		for ( byInd=0; byInd<7; ++byInd )
		{
			uERC.pERC36Up->wStat[byInd] = (WORD)pData[byDataInd++];
		}		
		uERC.pERC36Up->byZTL = (BYTE)pData[byDataInd++];
		return TRUE;
#endif
    case ERC37:
		if(byDataCnt < 17)
			return FALSE;
		uERC.pERC37Up->wPn = (WORD)pData[byDataInd++];
		GB28_DT10ToDW(&uERC.pERC37Up->dtNum,(long *)&pData[byDataInd++],TD21,M_1);
#if(MUSER==MAR_AN_HUI)
		if(pData[byDataInd] == 0)
		{
			memset(&uERC.pERC37Up->dtStime, 0, sizeof(GB28_DATA_TYPE_01));
			byDataInd ++;
		}
		else
#endif
		{
			Sec2Time(pData[byDataInd++],&time);
			GB28_DT01ToTime(&uERC.pERC37Up->dtStime,&time,TD21);
		}
#if(MUSER==MAR_AN_HUI)
		if(pData[byDataInd] == 0)
		{
			memset(&uERC.pERC37Up->dtEtime, 0, sizeof(GB28_DATA_TYPE_01));
			byDataInd ++;
		}
		else
#endif
		{
			Sec2Time(pData[byDataInd++],&time);
			GB28_DT01ToTime(&uERC.pERC37Up->dtEtime,&time,TD21);
		}
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtFAP,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtFAP,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtFAR,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtFAR,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtFR1,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtFR1,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtFR2,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtFR2,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtFR3,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtFR3,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtFR4,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtFR4,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtEAP,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtEAP,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtEAR,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtEAR,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtER1,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtER1,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtER2,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtER2,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtER3,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtER3,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC37Up->dtER4,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC37Up->dtER4,0xEE,sizeof(GB28_DATA_TYPE_11));
		return TRUE;

    case ERC38:
		if(byDataCnt < 17)
			return FALSE;
		uERC.pERC38Up->wPn = (WORD)pData[byDataInd++];
		GB28_DT10ToDW(&uERC.pERC38Up->dtNum,(long *)&pData[byDataInd++],TD21,M_1);
#if(MUSER==MAR_AN_HUI)
		if(pData[byDataInd] == 0)
		{
			memset(&uERC.pERC38Up->dtStime, 0, sizeof(GB28_DATA_TYPE_01));
			byDataInd ++;
		}
		else
#endif
		{
			Sec2Time(pData[byDataInd++],&time);
			GB28_DT01ToTime(&uERC.pERC38Up->dtStime,&time,TD21);
		}
#if(MUSER==MAR_AN_HUI)
		if(pData[byDataInd] == 0)
		{
			memset(&uERC.pERC38Up->dtEtime, 0, sizeof(GB28_DATA_TYPE_01));
			byDataInd ++;
		}
		else
#endif
		{
			Sec2Time(pData[byDataInd++],&time);
			GB28_DT01ToTime(&uERC.pERC38Up->dtEtime,&time,TD21);
		}
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtFAP,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtFAP,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtFAR,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtFAR,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtFR1,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtFR1,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtFR2,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtFR2,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtFR3,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtFR3,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtFR4,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtFR4,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtEAP,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtEAP,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtEAR,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtEAR,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtER1,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtER1,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtER2,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtER2,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtER3,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtER3,0xEE,sizeof(GB28_DATA_TYPE_11));
        if(!GB28_DT11ToDW(&uERC.pERC38Up->dtER4,&pData[byDataInd++],TD21,M_10))	
			memset(&uERC.pERC38Up->dtER4,0xEE,sizeof(GB28_DATA_TYPE_11));
		return TRUE;
	case ERC39:
		if(byDataCnt != 5)
			return FALSE;
		uERC.pERC39Up->wMPNo = (WORD)pData[byDataInd++];
		uERC.pERC39Up->wMPNo |= ( (dwFlag==ON) ? BIT15 : 0 );
		Sec2Time( pData[byDataInd++], &time );
		GB28_DT15ToTime( &uERC.pERC39Up->dtCBTime, &time, TD21 );
        GB28_DT14ToDW(&uERC.pERC39Up->dtAP,&pData[byDataInd++],TD21);	
        GB28_DT11ToDW(&uERC.pERC39Up->dtRP,&pData[byDataInd++],TD21,M_10);
		return TRUE;        
	case ERC40:
		if(byDataCnt != 6)
			return FALSE;
		uERC.pERC40Up->wMPNo = (WORD)pData[byDataInd++];
        uERC.pERC40Up->byDevType = (BYTE)pData[byDataInd++];
		wMeterAddrEx = (WORD)pData[byDataInd++];
		dwMeterAddr = pData[byDataInd++];
		if ( !GB28_DT12ToDWW( &uERC.pERC40Up->dtAddr, &dwMeterAddr, &wMeterAddrEx, TD21 ) )
		{
			return FALSE;
		}
		uERC.pERC40Up->byMagType = (BYTE)pData[byDataInd++];
		return TRUE;        
	case ERC41:
		if(byDataCnt != 3)
		{
			return FALSE;
		}
		uERC.pERC41Up->wPn = (WORD)(pData[byDataInd++]&0xFFF);
		Sec2Time(pData[byDataInd++],&time);
		GB28_DT01ToTime( &uERC.pERC41Up->dtBeforeTime, &time, TD21);
		Sec2Time(pData[byDataInd++],&time);
        GB28_DT01ToTime( &uERC.pERC41Up->dtAfterTime, &time, TD21);
		return TRUE;
	case ERC45://zdzh
		if( byDataCnt!=1 )
		{
			return FALSE;
		}
		return TRUE;
#if(MUSER == MAR_AN_HUI)
    case ERC52: //安徽扩展采集器开箱门事件
		if(byDataCnt < 7)
			return FALSE;
		uERC.pERC52Up->dtCllAddr.by1 = LLBYTE(pData[0]);
		uERC.pERC52Up->dtCllAddr.by2 = LHBYTE(pData[0]);
		uERC.pERC52Up->dtCllAddr.by3 = HLBYTE(pData[0]);
		uERC.pERC52Up->dtCllAddr.by4 = HHBYTE(pData[0]);
		uERC.pERC52Up->dtCllAddr.by5 = LOBYTE((WORD)pData[1]);
		uERC.pERC52Up->dtCllAddr.by6 = HIBYTE((WORD)pData[1]);
		uERC.pERC52Up->byNum = (BYTE)pData[2];
		//第1次开合发生时间
		if(pData[3] > 1)
		{
			Sec2Time(pData[3],&time);
			GB28_DT15ToTime(&uERC.pERC52Up->dtStime,&time,TD21);
		}
		else
		{
			memset(&uERC.pERC52Up->dtStime, 0xEE, sizeof(GB28_DATA_TYPE_15));
		}
		//第1次开合结束时间
		if(pData[4] > 1)
		{
			Sec2Time(pData[4],&time);
			GB28_DT15ToTime(&uERC.pERC52Up->dtEtime,&time,TD21);
		}
		else
		{
			memset(&uERC.pERC52Up->dtEtime, 0xEE, sizeof(GB28_DATA_TYPE_15));
		}
		//最近1次开合发生时间
		if(pData[5] > 1)
		{
			Sec2Time(pData[5],&time);
			GB28_DT15ToTime(&uERC.pERC52Up->dtOStime,&time,TD21);
		}
		else
		{
			memset(&uERC.pERC52Up->dtOStime, 0xEE, sizeof(GB28_DATA_TYPE_15));
		}
		//最近1次开合结束时间
		if(pData[6] > 1)
		{
			Sec2Time(pData[6],&time);
			GB28_DT15ToTime(&uERC.pERC52Up->dtOEtime,&time,TD21);
		}
		else
		{
			memset(&uERC.pERC52Up->dtOEtime, 0xEE, sizeof(GB28_DATA_TYPE_15));
		}
		return TRUE;
    case ERC51: //安徽扩展电表停上电事件
		if(byDataCnt < 5)
			return FALSE;
		uERC.pERC51Up->dtMeterAddr.by1 = LLBYTE(pData[0]);
		uERC.pERC51Up->dtMeterAddr.by2 = LHBYTE(pData[0]);
		uERC.pERC51Up->dtMeterAddr.by3 = HLBYTE(pData[0]);
		uERC.pERC51Up->dtMeterAddr.by4 = HHBYTE(pData[0]);
		uERC.pERC51Up->dtMeterAddr.by5 = LOBYTE((WORD)pData[1]);
		uERC.pERC51Up->dtMeterAddr.by6 = HIBYTE((WORD)pData[1]);
		//GB28_DT10ToDW(&uERC.pERC51Up->dtNum,(long *)&pData[2],TD21,M_1);
		uERC.pERC51Up->aNum[0] = LLBYTE(pData[2]);
		uERC.pERC51Up->aNum[1] = LHBYTE(pData[2]);
		uERC.pERC51Up->aNum[2] = HLBYTE(pData[2]);
		Sec2Time(pData[3],&time);
		GB28_DT15ToTime(&uERC.pERC51Up->dtStime,&time,TD21);
		Sec2Time(pData[4],&time);
		GB28_DT15ToTime(&uERC.pERC51Up->dtEtime,&time,TD21);
		return TRUE;
#endif
#if(MUSER==MAR_ZHE_JIANG)
		case ERC51://
		if ( byDataCnt!=5 )
		{
			return FALSE;
		}
		uERC.pERC51Up->wPn = (WORD)(pData[byDataInd++]&0xFFF);
		uERC.pERC51Up->dtBeforeTimeErr = (WORD)(pData[byDataInd++]&0xFFFF);
		uERC.pERC51Up->dtAfterTimeErr = (WORD)(pData[byDataInd++]&0xFFFF);
		uERC.pERC51Up->byDSResult = (BYTE)(pData[byDataInd++]&0xFF);
		return TRUE;
#endif	
	default:
		break;
	} 
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadOldYXRec
//	函数功能 : 读最近10次遥信记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2006年10月12日
//	返 回 值 : BOOL TRUE--有该条遥信纪录，FALSE--无该条遥信记录
//	参数说明 : BYTE byYXNo,--遥信节点号(3--尾盖节点1,1--遥信1节点2,2--遥信2节点3)
//				BYTE byNo,--0--最近第一条，1--最近2条，2--最近第3条...
//				BYTE *pbyStatus,-1--由合到开，0--由开到合
//				TTime *pTime,--发生时间	
///////////////////////////////////////////////////////////////
BOOL ReadOldYXRecBIEx(BYTE *pbyYXNo,BYTE byType,BYTE byNo,BYTE *pbyStatus,TTime *pTime)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byJ,byCount=0,byMask=0xBF;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	if(byType == 1)
		byMask	= BIT6;
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 4)
			continue;
		if(pEvent->Buf[5]&byMask)
		{
			if(byCount == byNo)
			{
				if(pEvent->Buf[6]&byMask)
					*pbyStatus	= 0;
				else
					*pbyStatus	= 1;
				for(byJ=0;byJ<8;byJ++)
					if(pEvent->Buf[5] & (1<<byJ))
					{
						*pbyYXNo	= byJ+1;
						break;
					}
				ShBaseUp._pCursor = pEvent;
				uERC.pERCBase = ShBaseUp._pCursor;
				GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
				return TRUE;
			}
			else
				byCount++;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadOldPowerRec
//	函数功能 : 读最近10次停上电记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2006年10月12日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,
//					TTime *pStartTime--上电时间
//			TTime *pStopTime,--停电时间
///////////////////////////////////////////////////////////////
BOOL ReadOldPowerRec(BYTE byNo,TTime *pStartTime,TTime *pStopTime)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 14)
			continue;
		if(byCount == byNo)
		{
			ShBaseUp._pCursor = pEvent;
			uERC.pERCBase = ShBaseUp._pCursor;
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pStopTime, TD12 );
			GB28_DT15ToTime( &uERC.pERC14Up->dtSDTime, pStartTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadOldComErrRec
//	函数功能 : 读最近10次通信记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2006年10月12日
//	返 回 值 : BOOL TRUE--有该条纪录，FALSE--无该条记录
//	参数说明 : 
//				BYTE byNo,--0--最近第一条，1--最近2条，2--最近第3条...
//				BYTE *pbyStatus,-0--恢复，0--故障
//				TTime *pTime,--发生时间	
///////////////////////////////////////////////////////////////
BOOL ReadOldComErrRec(BYTE byNo,BYTE *pbyStatus,TTime *pTime)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	*pbyStatus	= 1;
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 21)
			continue;
		if(byCount == byNo)
		{
			ShBaseUp._pCursor = pEvent;
			uERC.pERCBase = ShBaseUp._pCursor;
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadOldDXSRec
//	函数功能 : 读最近10次断相起始记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2006年10月12日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,--0--最近第一条，1--最近2条，2--最近第3条...
//				BYTE byMPNo,--测量点号
//				TTime *pTime
//*pbyPhase 0~2---A/B/C
///////////////////////////////////////////////////////////////
BOOL ReadOldDXSRec(WORD byMPNo,BYTE byNo,TTime *pTime,BYTE *pbyPhase)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0,byTmp;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 10)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if((uERC.pERC9Up->byExpFlag & 0xC0) != 0x40)
			continue;
		if((uERC.pERC9Up->wPn&BIT15) == 0)
		{
			continue;
		}
		if((uERC.pERC9Up->wPn&0x1F) != byMPNo)
			continue;
		byTmp	= uERC.pERC9Up->byExpFlag&0x07;
		if(byTmp == 7)
			continue;
		if(byCount == byNo)
		{
			if(uERC.pERC9Up->byExpFlag & BIT0)
				*pbyPhase	= 0;
			else if(uERC.pERC9Up->byExpFlag & BIT1)
				*pbyPhase	= 1;
			else
				*pbyPhase	= 2;
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

BOOL ReadOldDXERec(WORD byMPNo,BYTE byNo,TTime *pTime,BYTE *pbyPhase)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0,byTmp;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 10)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if((uERC.pERC9Up->byExpFlag & 0xC0) != 0x40)
			continue;
		if(uERC.pERC9Up->wPn&BIT15)
		{
			continue;
		}
		if((uERC.pERC9Up->wPn&0x1F) != byMPNo)
			continue;
		byTmp	= uERC.pERC9Up->byExpFlag&0x07;
		if(byTmp == 7)
			continue;
		if(byCount == byNo)
		{
			if(uERC.pERC9Up->byExpFlag & BIT0)
				*pbyPhase	= 0;
			else if(uERC.pERC9Up->byExpFlag & BIT1)
				*pbyPhase	= 1;
			else
				*pbyPhase	= 2;
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadOldSySRec
//	函数功能 : 读最近10次失压起始记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2006年10月12日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,--0--最近第一条，1--最近2条，2--最近第3条...
//				BYTE byMPNo,--测量点号
//				TTime *pTime
//*pbyPhase 0~2---A/B/C
///////////////////////////////////////////////////////////////
BOOL ReadOldSySRec(WORD byMPNo,BYTE byNo,TTime *pTime,BYTE *pbyPhase)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0,byTmp;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 10)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if((uERC.pERC9Up->byExpFlag & 0xC0) != 0x80)
			continue;
		if((uERC.pERC9Up->wPn&BIT15) == 0)
		{
			continue;
		}
		if((uERC.pERC9Up->wPn&0x1F) != byMPNo)
			continue;
		byTmp	= uERC.pERC9Up->byExpFlag&0x07;
		if(byTmp == 7)
			continue;
		if(byCount == byNo)
		{
			if(uERC.pERC9Up->byExpFlag & BIT0)
				*pbyPhase	= 0;
			else if(uERC.pERC9Up->byExpFlag & BIT1)
				*pbyPhase	= 1;
			else
				*pbyPhase	= 2;
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

BOOL ReadOldSyERec(WORD byMPNo,BYTE byNo,TTime *pTime,BYTE *pbyPhase)
{
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0,byTmp;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 10)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if((uERC.pERC9Up->byExpFlag & 0xC0) != 0x80)
			continue;
		if(uERC.pERC9Up->wPn&BIT15)
			continue;
		if((uERC.pERC9Up->wPn&0x1F) != byMPNo)
			continue;
		byTmp	= uERC.pERC9Up->byExpFlag&0x07;
		if(byTmp == 7)
			continue;
		if(byCount == byNo)
		{
			if(uERC.pERC9Up->byExpFlag & BIT0)
				*pbyPhase	= 0;
			else if(uERC.pERC9Up->byExpFlag & BIT1)
				*pbyPhase	= 1;
			else
				*pbyPhase	= 2;
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}
BOOL ReadOldPKRec(BYTE byNo,TTime *pTime,DWORD *pRes)
{//最近2条功控记录
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 6)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if(byCount == byNo)
		{
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			pRes[0]	= uERC.pERC6Up->byPn;
			pRes[1]	= uERC.pERC6Up->byTZLC;
			pRes[2]	= uERC.pERC6Up->byGKLB;
			GB28_DT02ToLong(&uERC.pERC6Up->dtGLBefore,(long*)&pRes[3],TD12,M_1);
			GB28_DT02ToLong(&uERC.pERC6Up->dtGLAfter,(long*)&pRes[4],TD12,M_1);
			GB28_DT02ToLong(&uERC.pERC6Up->dtGLDZ,(long*)&pRes[5],TD12,M_1);
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

BOOL ReadOldEKRec(BYTE byNo,TTime *pTime,DWORD *pRes)
{//最近2条电控记录
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 7)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if(byCount == byNo)
		{
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			pRes[0]	= uERC.pERC7Up->byPn;
			pRes[1]	= uERC.pERC7Up->byTZLC;
			pRes[2]	= uERC.pERC7Up->byDKLB;
			GB28_DT03ToLong(&uERC.pERC7Up->dtDL,(long*)&pRes[3],DU_KWH_LI,TD12,M_1);
			GB28_DT03ToLong(&uERC.pERC7Up->dtDLDZ,(long*)&pRes[4],DU_KWH_LI,TD12,M_1);
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

BOOL ReadOldYKRec(BYTE byNo,TTime *pTime,DWORD *pRes)
{//最近2条遥控记录
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 5)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if(byCount == byNo)
		{
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			pRes[0]	= uERC.pERC5Up->byTZLC;
			GB28_DT02ToLong(&uERC.pERC5Up->dtGL,(long*)&pRes[1],TD12,M_1);
			GB28_DT02ToLong(&uERC.pERC5Up->dtGLAfter2,(long*)&pRes[2],TD12,M_1);
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}
/**************************************************************
 *	函 数 名 : almSave
 *	函数功能 : 掉电存贮告警事件
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月12日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void almSave(void)
{
TGBEvent	*p=gpGBEvent;
TFileWrite FW;
DWORD dwFileLen=sizeof(TGBEvent);
char szName[]=DATA_PATH"/NVRAM/SYSEVENT.NVM";

	p->dwImagicB = IMAGIC_END;
	p->dwImagicE = IMAGIC_START;
	FW.iszName	 = szName;
	FW.idwOffset = 0;
	FW.idwBufLen = dwFileLen;
	FW.ipvBuf	 = p;
	FileWrite(&FW);
}
BOOL ReadOldBcRec(WORD byMPNo,BYTE byNo,TTime *pTime)
{//编程事件
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 8)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if((uERC.pERC8Up->byChangeFlag & BIT1) != BIT1)
			continue;
		if((uERC.pERC8Up->wPn&0x1F) != byMPNo)
			continue;
		if(byCount == byNo)
		{
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}
BOOL ReadOldXLRec(WORD byMPNo,BYTE byNo,TTime *pTime)
{//编程事件
TGBEvent *p=gpGBEvent;
BYTE byI,byCount=0;
WORD wJ;
TGBEvent2 *pEvent;
DATA_TYPE_ERC_UNION uERC;
GB28_DATA_SHELL_BASE ShBaseUp;
	
	for(byI=p->byMainWPtr-1,wJ=0;wJ<256;byI--,wJ++)
	{
		pEvent	= &p->MainEvent[byI];
		if(ERC_VALUE(pEvent->byERC) != 8)
			continue;
		ShBaseUp._pCursor = pEvent;
		uERC.pERCBase = ShBaseUp._pCursor;
		if((uERC.pERC8Up->byChangeFlag & BIT5) != BIT5)
			continue;
		if((uERC.pERC8Up->wPn&0x1F) != byMPNo)
			continue;
		if(byCount == byNo)
		{
			GB28_DT15ToTime( &uERC.pERCBase->dtOccurTime, pTime, TD12 );
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}
BOOL eventIsNeedRec(BYTE byEventNo)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(byEventNo-1)/8,byTmp2=(byEventNo-1)%8;

	return ((pSysCfg->Flag_EventRec[byTmp] & (1<<byTmp2)) != 0);
}
/*
void testAlam(void)
{
	BYTE byInx = 0;
	DWORD Para[200];
	BYTE byInxNum[]={4,2,10,3,4,7,6,3,10,10,  9,2,3,2,23,4,11,7,9,3 ,   2,30,6,6,6,5,4,5,5,4 ,  5,3,16,3,20,3,17,17,5,6,3,};
	Para[0] = indw(MREG_Y2KSECS);
	for (byInx = 1;byInx<200;byInx++)
	{
		Para[byInx]=byInx*10;
	}
	for (byInx = 37;byInx<42;byInx++)
	{
		WriteEvent(byInx,0,Para,byInxNum[byInx-1]);
	}
}

*/
#if FUNC_POWERDWNCHK || FUNC_METEREVENT//zdzh
///////////////////////////////////////////////////////////////
//	函 数 名 : ReadEventCount
//	函数功能 : 按事件代码从小到大统计各类事件发生的总数量及事件总类数
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2013年12月8日
//	返 回 值 : void
//	参数说明 : *dwErcFlag—事件标志数组,D0--D63,对位表示ERC1~64, 置"1" 该类事件发生
//             *pData—事件的数量数组,下标0~63,对应存放ERC1~64发生的个数
///////////////////////////////////////////////////////////////
void ReadEventCount(DWORD *dwErcFlag,BYTE *pData)
{
TGBEvent *p=gpGBEvent;
TGBEvent2 *pEvent2;
BYTE byERCNo;
WORD wJ;
	//清空数据标识
	memset(dwErcFlag,0,sizeof(DWORD)*2);
	memset(pData,0,64);
	//重要
	//.for( byJ=p->byMainRPtr; byJ!=p->byMainWPtr; byJ++ )
	for( wJ= 0; wJ<256; wJ++ )
	{
		pEvent2 = &p->MainEvent[wJ];
		byERCNo = ERC_VALUE(pEvent2->byERC);
		if(byERCNo && (byERCNo < 64))
		{
			dwErcFlag[(byERCNo-1)/32] |= 1<< (byERCNo-1)%32;//根据事件代码将相应位置1,
			pData[byERCNo-1] += 1; //事件发生的个数
		}			
	}
	//一般
	//.for( byJ=p->bySlaveRPtr; byJ!=p->bySlaveWPtr; byJ++ )
	for( wJ= 0; wJ<256; wJ++ )
	{
		pEvent2 = &p->SlaveEvent[wJ];
		byERCNo = ERC_VALUE(pEvent2->byERC);
		if(byERCNo && (byERCNo < 64))
		{
			dwErcFlag[(byERCNo-1)/32] |= 1<< (byERCNo-1)%32;//根据事件代码将相应位置1,
			pData[byERCNo-1] += 1; //事件发生的个数
		}			
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ReadSpecialEveCnt
//	函数功能 : 读指定事件的数量,并指出该事件是否为重要事件
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2013年12月8日
//	返 回 值 : BOOL
//	参数说明 : byERCNo--事件代码,*byCnt--事件数量 
///////////////////////////////////////////////////////////////
BOOL ReadSpecialEveCnt(BYTE byERCNo,BYTE *byCnt)
{
TGBEvent *p=gpGBEvent;
TGBEvent2 *pEvent;
WORD wInd,wJ=0;

	for( wInd=0; wInd<256; wInd++ )
	{//重要事件
		pEvent = &p->MainEvent[wInd];
		if( ERC_VALUE(pEvent->byERC)==byERCNo )
		{
			wJ++;
		}
	}
	for( wInd=0; wInd<256; wInd++ )
	{
		pEvent = &p->SlaveEvent[wInd];
		if( ERC_VALUE(pEvent->byERC)==byERCNo )
		{
			wJ++;
		}
	}
	*byCnt = (BYTE)wJ;
	return (*byCnt > 0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadGivenEvent
//	函数功能 : 读指定事件的记录,从最早发生到最近发生
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013年12月8日
//	返 回 值 : BOOL
//	参数说明 : byERCNo, byType--事件属性,
//             byIndex--第几条该事件, *pEvent--事件内容 
//////////////////////////////////////////////////////////////
BOOL ReadGivenEvent(BYTE byERCNo,BYTE byIndex,TGBEvent2 *pEvent)
{
TGBEvent *p=gpGBEvent;
BYTE byCount=0;
WORD wI;
TGBEvent2 *pEvent2;

	//重要事件
	for( wI=0; wI<256; wI++ )
	{
		pEvent2=&p->MainEvent[(BYTE)(p->byMainWPtr-wI-1)];
		if( ERC_VALUE(pEvent2->byERC)!= byERCNo )
			continue;
		if(byCount==byIndex)
		{
			memcpy(pEvent,&p->MainEvent[(BYTE)(p->byMainWPtr-wI-1)],sizeof(TGBEvent2));
			pEvent->byERC = ERC_VALUE(pEvent->byERC);
			return TRUE;
		}
		else
			byCount++;
	}
	for ( wI=0; wI<256; wI++ )
	{
		pEvent2=&p->SlaveEvent[(BYTE)(p->bySlaveWPtr-wI-1)];
		if( ERC_VALUE(pEvent2->byERC)!=byERCNo )
			continue;
		if(byCount==byIndex)
		{
			memcpy(pEvent,&p->SlaveEvent[(BYTE)(p->bySlaveWPtr-wI-1)],sizeof(TGBEvent2));
			pEvent->byERC = ERC_VALUE(pEvent->byERC);
			return TRUE;
		}
		else
			byCount++;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetEventCount
//	函数功能 : 读指定事件的数量
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013年12月8日
//	返 回 值 : WORD
//	参数说明 : byERCNo--事件代码,byType--事件属性 
///////////////////////////////////////////////////////////////
WORD GetEventCount(BYTE byERCNo,BYTE byType)
{
TGBEvent *p=gpGBEvent;
WORD wI,wCount=0;
TGBEvent2 *pEvent2;

	if( byType )
	{//重要事件
		for( wI=0; wI<256; wI++ )
		{
			pEvent2 = &p->MainEvent[wI];
			if( ERC_VALUE(pEvent2->byERC)==byERCNo )
				wCount++;
		}
	}
	else
	{//普通事件
		for( wI=0; wI<256; wI++ )
		{
			pEvent2 = &p->SlaveEvent[wI];
			if( ERC_VALUE(pEvent2->byERC)==byERCNo )
				wCount++;
		}
	}
	return wCount;
}

//////////////////////////////////////////////////////////////
//	函 数 名 : MoveEventRec
//	函数功能 : 将最早的事件覆盖（）
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2013年12月9日
//	返 回 值 : void
//	参数说明 : byERCNo--事件代码,byType--事件属性 
//////////////////////////////////////////////////////////////
void MoveEventRec(BYTE byERCNo,BYTE byType)
{
TGBEvent *p=gpGBEvent;
WORD wI=0,wJ=0;
WORD wCount=0;
TGBEvent2 *pEvent2;
	if( byType )
	{
		for( wI=0; wI<256; wI++ )
		{
			pEvent2 = &p->MainEvent[(BYTE)(p->byMainWPtr-1-wI)];
			if( ERC_VALUE(pEvent2->byERC) == byERCNo )
			{
				wCount++;
				if(wCount >= MAX_NUM_ERC)
				{
					for( wJ=wI; wJ<255; wJ++ ) //zhj 2014.6.19
					{						
						memcpy( &p->MainEvent[(BYTE)(p->byMainWPtr-1-wJ)], &p->MainEvent[(BYTE)(p->byMainWPtr-2-wJ)], sizeof(TGBEvent2) );
					}								



					break;
				}
			}
		}
	}
	else
	{
		for( wI=0; wI<256; wI++ )
		{
			pEvent2 = &p->SlaveEvent[(BYTE)(p->bySlaveWPtr-1-wI)];
			if( ERC_VALUE(pEvent2->byERC) == byERCNo )
			{
				wCount++;
				if(wCount >= MAX_NUM_ERC)
				{
					for( wJ=wI; wJ<255; wJ++ ) //zhj 2014.6.19
					{
						memcpy( &p->SlaveEvent[(BYTE)(p->bySlaveWPtr-1-wJ)], &p->SlaveEvent[(BYTE)(p->bySlaveWPtr-2-wJ)], sizeof(TGBEvent2) );						
					}															



					break;
				}
			}
		}
	}
}
#endif

#if FUNC_METEREVENT
void ClearERC(BYTE byERC) //zhj 2014.8.28移植（马玉可更改测试）
{
TGBEvent *p=gpGBEvent;
WORD wI=0,wJ=0,wK=0;
WORD wCount=0;
TGBEvent2 *pEvent2;
	
	if(byERC == 0)
	{
		ClearFKEvent();
		return;
	}
	wCount = GetEventCount(byERC,1);
	if(wCount)
	{
		for( wK=0; wK<wCount; wK++ )
		{//myk 2014.8.28  修改 如果连续两个相同的事件,则第二个不能删除
			for( wI=0; wI<256; wI++ )
			{
				pEvent2 = &p->MainEvent[wI];
				if( ERC_VALUE(pEvent2->byERC) == byERC )
				{
					for(wJ=wI;wJ<255;wJ++)
					{
						memcpy(pEvent2,&p->MainEvent[wJ+1],sizeof(TGBEvent2));
						pEvent2++;
					}
					memset((BYTE*)pEvent2,0,sizeof(TGBEvent2));
				}
			}
		}
		for( wI=0; wI<256; wI++ )
		{
			pEvent2 = &p->MainEvent[255-wI];
			if(pEvent2->byERC && (pEvent2->byERC < 65))		
			{
				p->byMainRPtr	= (BYTE)(255-wI+1);
				p->byMainWPtr	= (BYTE)(255-wI+1);
				break;
			}
		}
		if(wI>=256)
		{//myk 2014.8.28 只有一个事件时,删掉后指针无变化
			p->byMainRPtr = 0;
			p->byMainWPtr = 0;
		}
	}
	wCount = GetEventCount(byERC,0);
	if(wCount)
	{
		for( wK=0; wK<wCount; wK++ )
		{
			for( wI=0; wI<256; wI++ )
			{
				pEvent2 = &p->SlaveEvent[wI];
				if( ERC_VALUE(pEvent2->byERC) == byERC )
				{
					for(wJ=wI;wJ<255;wJ++)
					{
						memcpy(pEvent2,&p->SlaveEvent[wJ+1],sizeof(TGBEvent2));
						pEvent2++;
					}
					memset((BYTE*)pEvent2,0,sizeof(TGBEvent2));
				}
			}
		}
		for( wI=0; wI<256; wI++ )
		{
			pEvent2 = &p->SlaveEvent[255-wI];
			if(pEvent2->byERC && (pEvent2->byERC < 65))		
			{
				p->bySlaveRPtr	= (BYTE)(255-wI+1);
				p->bySlaveWPtr	= (BYTE)(255-wI+1);
				break;
			}
		}
		if(wI>=256)
		{
			p->bySlaveRPtr = 0;
			p->bySlaveWPtr = 0;
		}
	}
}
#endif

#if FUNC_METEREVENT
static TMeterEventBufCtrl *gpEventBufCtrl;
void InitMeterEventUpBuf(void)
{
	gpEventBufCtrl	= NvAlloc(sizeof(TMeterEventBufCtrl),0);
}

BOOL WriteMeterEvent(TMeterEventBuf *pEventBuf)
{//暂存645抄读事件
BYTE byNum;
WORD wNo;

	//公变考核测量点
	wNo	= MP2PubDev(pEventBuf->wMPNo);
	if(wNo < MAX_MULTIMETER_NUM) //zhj 2014.8.20 仅485总表
	{
		SM_P(MPV_METEREVENT);
		byNum	= gpEventBufCtrl->byWPtr-gpEventBufCtrl->byRPtr;
		if(byNum < MAX_METEREVNTBUF_NUM)
		{
			memcpy(&gpEventBufCtrl->EventBuf[gpEventBufCtrl->byWPtr%MAX_METEREVNTBUF_NUM],pEventBuf,sizeof(TMeterEventBuf));
			if(gpEventBufCtrl->IncEventNum[wNo][pEventBuf->byEventType] > pEventBuf->byEventNum)
				gpEventBufCtrl->IncEventNum[wNo][pEventBuf->byEventType]	-= pEventBuf->byEventNum;
			else
				gpEventBufCtrl->IncEventNum[wNo][pEventBuf->byEventType]	= 0;
			gpEventBufCtrl->byWPtr++;
		}
		SM_V(MPV_METEREVENT);
		return (byNum < MAX_METEREVNTBUF_NUM);
	}
	//载波表 zhj 2014.8.20增加
	SM_P(MPV_METEREVENT);
	byNum	= gpEventBufCtrl->byWPtr-gpEventBufCtrl->byRPtr;
	if(byNum < MAX_METEREVNTBUF_NUM)
	{
		memcpy(&gpEventBufCtrl->EventBuf[gpEventBufCtrl->byWPtr%MAX_METEREVNTBUF_NUM],pEventBuf,sizeof(TMeterEventBuf));
		gpEventBufCtrl->byWPtr++;
	}
	SM_V(MPV_METEREVENT);
	return (byNum < MAX_METEREVNTBUF_NUM);
}

BOOL IsHaveNewEventUp(void)
{
BYTE byNo;
#if(0)//.MOS_MSVC)
static BYTE byUpNum=5,byUpCount=0;
#endif

	SM_P(MPV_METEREVENT);
	byNo	= gpEventBufCtrl->byWPtr-gpEventBufCtrl->byRPtr;
	if(byNo > MAX_METEREVNTBUF_NUM)
		gpEventBufCtrl->byRPtr	= gpEventBufCtrl->byWPtr-MAX_METEREVNTBUF_NUM;
	SM_V(MPV_METEREVENT);
#if(0)//.MOS_MSVC)
	if(byUpCount < byUpNum)
	{
		byUpCount++;
		byNo	= 1;
	}
	else
		byNo	= 0;
#endif
	return (byNo != 0);
}

TMeterEventBuf *pGetMeterEventBuf(void)
{
TMeterEventBuf *pEventBuf;
BYTE byRPtr=gpEventBufCtrl->byRPtr;
#if(0)//.MOS_MSVC)
BYTE upGG[]={00,01,01,02,11,22,00,02,01,02,22,22};
BYTE byI;

	gpEventBufCtrl->EventBuf[0].byDINum	= 2;
	gpEventBufCtrl->EventBuf[0].wMPNo	= 1;
	gpEventBufCtrl->EventBuf[0].byTxLen	= 12;

	for(byI=0;byI<12;byI++) 
	{
		gpEventBufCtrl->EventBuf[0].Buf[byI]	= upGG[byI];
	}
#endif
	pEventBuf	= &gpEventBufCtrl->EventBuf[byRPtr%MAX_METEREVNTBUF_NUM];
	SM_P(MPV_METEREVENT);
	if(gpEventBufCtrl->byRPtr != gpEventBufCtrl->byWPtr)
		gpEventBufCtrl->byRPtr++;
	SM_V(MPV_METEREVENT);	
	return pEventBuf;
}

void WriteEventCount(WORD wMPNo,BYTE byEventType,WORD wCount)
{
BYTE byNum;
DWORD dwClass1=DB_GetEventClass(wMPNo,1);
WORD wNo;

	//公变考核测量点
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM) //zhj 2014.8.20 仅485总表
	{
		SM_P(MPV_METEREVENT);
		if(byEventType < MAX_METEREVENT_NUM)
		{
			if((gpEventBufCtrl->dwEventCountValid[wNo] & (1<<byEventType)) == 0)		
			{
				gpEventBufCtrl->dwEventCountValid[wNo]	|= (1<<byEventType);
				if(wCount && ((dwClass1&(1<<byEventType)) == 0))
					gpEventBufCtrl->IncEventNum[wNo][byEventType] = 1;
				else
					gpEventBufCtrl->IncEventNum[wNo][byEventType] = 0;
			}
			else
			{
				if(wCount > gpEventBufCtrl->EventCount[wNo][byEventType])
				{
					byNum	= wCount-gpEventBufCtrl->EventCount[wNo][byEventType];
					gpEventBufCtrl->IncEventNum[wNo][byEventType] += byNum;
					if(gpEventBufCtrl->IncEventNum[wNo][byEventType] > MAX_EVENT_CJ_NUM)
						gpEventBufCtrl->IncEventNum[wNo][byEventType]	= MAX_EVENT_CJ_NUM;
					gpEventBufCtrl->EventCount[wNo][byEventType]	= wCount;
				}			
			}
			gpEventBufCtrl->EventCount[wNo][byEventType]	= wCount;
		}
		SM_V(MPV_METEREVENT);	
	}
}

DWORD DB_GetEventClass(WORD wMPNo,BYTE byClass)
{
TMP *pMP=pGetMP(wMPNo);
TSysCfg *pCfg=&gSysCfg;
DWORD dwRc=0;

BYTE byI,byType=(BYTE)(pMP->Cfg.Met.byMeterLevel-1),byEventType;

	if(byType >= 4)
		return 0;
	for(byI=0;byI<MAX_METEREVENT_NUM;byI++)
	{
		if(pCfg->DILevel[byType][byI] == byClass)
		{
			byEventType	= MeterDI2EventType(pCfg->DI[byType][byI]);
			if(byEventType < MAX_METEREVENT_NUM)
			{
				dwRc	|= (1<<byEventType);
			}
		}
	}
	return dwRc;
}

BOOL IsExistNewEvent(WORD wMPNo,BYTE *pbyEventType,BYTE *pbyInc,DWORD *pdwSum)
{
BYTE byI;
WORD wNo;

	*pbyInc	= 0;
	//公变考核测量点
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM) //zhj 2014.8.20 仅485总表
	{
		SM_P(MPV_METEREVENT);
		for(byI=0;byI<MAX_METEREVENT_NUM;byI++)
		{
			if(gpEventBufCtrl->dwEventCountValid[wNo] & (1<<byI))		
			{
				if(gpEventBufCtrl->IncEventNum[wNo][byI])
				{
					*pbyEventType = byI;
					*pbyInc	= gpEventBufCtrl->IncEventNum[wNo][byI];
					*pdwSum	= gpEventBufCtrl->EventCount[wNo][byI];
					break;
				}
			}		
		}
		SM_V(MPV_METEREVENT);	
		return (*pbyInc != 0);
	}
	return FALSE;
}
#endif
#endif
