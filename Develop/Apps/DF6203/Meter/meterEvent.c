        ///////////////////////////////////////////////////////////////
//	文 件 名 :meterEvent.c
//	文件功能 :失压\失流\需量清零
//	作    者 : jjy
//	创建时间 : 2009年4月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if( MDB_METER == YES )
#include "meter.h"
#define		SECS_SYSL				30		//失压失流判断时间
static DWORD SySlLJTime[8] = {0};

static void SaveSyEvent(BYTE byPhase,BYTE byFlag,DWORD *pDD);
static void SaveSlEvent(BYTE byPhase,BYTE byFlag,DWORD *pDD);
WORD Read645Event( WORD Type,BYTE *pBuf,BYTE BufLen );
///////////////////////////////////////////////////////////////
//	函 数 名 : JudgeSySl
//	函数功能 : 失压失流检测
//	处理过程 : (5秒进入一次)
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void JudgeSySl(void)
{
#define SEC_INTERVAL	5
TMeterData *pData=pMeterData;
TMeterPara *pPara=&MeterPara;
TStdSySl *pStdSySl = &pData->MeterEvent.StdSySl;
WORD wStartV,wStartI,wResumeV,wMaxV,wMaxPhaseI=0, wSYI=1500/20;
DWORD DDEvent[4];
BYTE byI; 
BYTE byNeedLJ=0;	//失压BIT0失流BIT1是否需要总累计时间
static int nSyLJEnterCnt = 0, nSlLJEnterCnt = 0;
static BYTE s_bySySlInit = 0; //第一次进入标志，初始化失压失流累计时间
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(GetJCMPNo());
	
    if ( pCfgEx!=NULLP )
	{
		wSYI = DEFAULT_VAL(pCfgEx->dwI_Rated_CON,1500)/20;
	}
	if ( s_bySySlInit == 0)
	{
		s_bySySlInit = 1;
		memcpy( SySlLJTime, pStdSySl->SySlLJTime, sizeof(SySlLJTime) );
	}

	wStartV = pPara->VolZero*100; //转换至0.001v
	wStartI = pPara->CurrZero/10; //转换至1mA
	wResumeV= wStartV+1000;
	wMaxV   = pPara->VolOver*100; //转换至0.001v

	for(byI=0;byI<4;++byI)
	{
		DDEvent[byI] = pData->EnergyAccu[0][0].Data[byI];
	}
	
	for(byI=0;byI<3;byI++)
	{
#if(MTP_JC	== MJC_33)
		if(byI == 1)
			continue;
#endif
		if(RamDBase.RemoteData.I[byI][0] > wMaxPhaseI)
			wMaxPhaseI = (WORD)RamDBase.RemoteData.I[byI][0];
	}

	for(byI=0;byI<3;byI++)
	{
#if(MTP_JC	== MJC_33)
		if(byI == 1)
			continue;
#endif
		//处理电网状态字
		if(RamDBase.RemoteData.U[byI][0] > wMaxV)
			RamDBase.FlagByte.ElectricNetStatus |= (0x10<<byI);
		else
			RamDBase.FlagByte.ElectricNetStatus &= ~(0x10<<byI);

	//失压
		if(pData->dwMeterEventStatus & (1<<(V_A_LOST+byI)))
		{
			if(RamDBase.RemoteData.U[byI][0]>wResumeV)
			{
				pData->EventCount[V_A_LOST+byI]++;
				if(pData->EventCount[V_A_LOST+byI] >= SECS_SYSL/SEC_INTERVAL)
				{
					pData->EventCount[V_A_LOST+byI]	= 0;
					pData->dwMeterEventStatus &= ~(1<<(V_A_LOST+byI));
					SaveSyEvent(byI,0x81,DDEvent );
				}
			}
			else
			{
				pData->EventCount[V_A_LOST+byI]	= 0;
				byNeedLJ |= BIT0;
				SySlLJTime[byI+1] += SEC_INTERVAL;
			}
		}
		else 
		{
			if((RamDBase.RemoteData.U[byI][0]<wStartV) &&  (RamDBase.RemoteData.I[byI][0]>wStartI))
			{
				pData->EventCount[V_A_LOST+byI]++;
				if(pData->EventCount[V_A_LOST+byI] >= SECS_SYSL/SEC_INTERVAL)
				{
					pData->EventCount[V_A_LOST+byI]	= 0;
					pData->dwMeterEventStatus |= (1<<(V_A_LOST+byI));
					SaveSyEvent(byI,0x18,DDEvent );
				}
			}
			else
			{
				pData->EventCount[V_A_LOST+byI]	= 0;
			}
		}
		//判断失流
		if(pData->dwMeterEventStatus & (1<<(I_A_LOST+byI)))
		{
			if(RamDBase.RemoteData.I[byI][0]>wStartI)
			{
				pData->EventCount[I_A_LOST+byI]++;
				if(pData->EventCount[I_A_LOST+byI] >= SECS_SYSL/SEC_INTERVAL)
				{//失流结束
					pData->EventCount[I_A_LOST+byI]	= 0;
					pData->dwMeterEventStatus &= ~(1<<(I_A_LOST+byI));
					SaveSlEvent(byI,0x81,DDEvent );
				}
			}
			else
			{
				pData->EventCount[I_A_LOST+byI]	= 0;
				byNeedLJ |= BIT1;
				SySlLJTime[4+byI+1] += SEC_INTERVAL;
			}
		}
		else 
		{
			if( RamDBase.RemoteData.I[0][0]>=wSYI || RamDBase.RemoteData.I[1][0]>=wSYI || RamDBase.RemoteData.I[2][0]>=wSYI )
			{//至少有一相大于5%额定电流，才开始判断失流
				if((RamDBase.RemoteData.U[byI][0]>wStartV) && (RamDBase.RemoteData.I[byI][0]<wStartI) )
				{
					pData->EventCount[I_A_LOST+byI]++;
					if(pData->EventCount[I_A_LOST+byI] >= SECS_SYSL/SEC_INTERVAL)
					{//失流开始
						pData->EventCount[I_A_LOST+byI]	= 0;
						pData->dwMeterEventStatus |= (1<<(I_A_LOST+byI));
						SaveSlEvent(byI,0x18,DDEvent );
					}
				}
				else
				{
					pData->EventCount[I_A_LOST+byI]	= 0;
				}
			}
		}
	}
	if(byNeedLJ&BIT0)
	{
		SySlLJTime[0] += SEC_INTERVAL;
		nSyLJEnterCnt++;
	}
	if (byNeedLJ&BIT1)
	{
		SySlLJTime[4] += SEC_INTERVAL;
		nSlLJEnterCnt++;
	}
	if (nSyLJEnterCnt>=60/SEC_INTERVAL || nSlLJEnterCnt>=60/SEC_INTERVAL )
	{//1分钟保存一次失流失压累计时间
		memcpy(pStdSySl->SySlLJTime, SySlLJTime, sizeof(pStdSySl->SySlLJTime) );
		eepromEventWrite( CS_EVENT_ADDR+((DWORD)pStdSySl->SySlLJTime-(DWORD)&pData->MeterEvent), 
			(BYTE*)SySlLJTime, sizeof(SySlLJTime) );
		nSyLJEnterCnt = nSlLJEnterCnt = 0;
	}

}
/*byPhase 0-总；1-3:ABC
//dwFlag - BIT0: 失压次数
		   BIT1: 失压累计时间
		   BIT2: 最近一次失压开始时间（相对2000年秒）
		   BIT3: 最近一次失压结束时间（相对2000年秒）
*/
BOOL ReadSyEvent( BYTE byPhase, DWORD dwFlag, DWORD *rpdwVal )
{
BYTE byI=0;
TStdSySl *pSySl = &pMeterData->MeterEvent.StdSySl;
	if (byPhase>3)
	{
		return FALSE;
	}
	if ( dwFlag&BIT0 )
	{
		rpdwVal[byI++] = pSySl->SyNum[byPhase];
	}
	if ( dwFlag&BIT1 )
	{
		rpdwVal[byI++] = pSySl->SySlLJTime[byPhase];
	}
	if ( dwFlag&BIT2 )
	{
		rpdwVal[byI++] = pSySl->SyTime[0][byPhase];
	}
	if ( dwFlag&BIT3 )
	{
		rpdwVal[byI++] = pSySl->SyTime[1][byPhase];
	}
	return TRUE;
}
void SaveSyEvent(BYTE byPhase,BYTE byFlag,DWORD *pDD)
{
TMeterData *pData=pMeterData;
TMeterEvent *p=0;
TStdSySl *pSySl;
TSyEvent2 *pEvt;
DWORD dwAddr,dwSize,dwTime = Time2Sec(&gSysTime);

	dwAddr = ( CS_EVENT_ADDR + (DWORD)(&p->StdSySl) );
	dwSize = sizeof(TSySlEvent) + sizeof(TStdSySl);
	p	   = &pData->MeterEvent;
	pSySl  = &p->StdSySl;
	pEvt   = &p->SySlEvent.SyEvent[pSySl->SyNum[0]%10];
	
	pEvt->byFlag	= byFlag;
	pEvt->byPhase	= 1<<byPhase;
	pEvt->dwTime	= dwTime;
	memcpy(pEvt->SyDD,pDD,16);
	pEvt->Valid[0] = 0x5A;

	if(byFlag==0x18)
	{
		pSySl->SyNum[0]++;
		pSySl->SyNum[byPhase+1]++;
		pSySl->SyTime[0][byPhase+1] = pSySl->SyTime[0][0] = dwTime;
		pSySl->SyTime[1][byPhase+1] = pSySl->SyTime[1][0] = 0;
	}
	else
	{
		pSySl->SyTime[1][byPhase+1] = pSySl->SyTime[1][0] = dwTime;
	}
	eepromEventWrite(dwAddr,(BYTE *)pSySl,dwSize);
}

/*byPhase 0-总；1-3:ABC
//dwFlag - BIT0: 失流次数
		   BIT1: 失流累计时间
		   BIT2: 最近一次失流开始时间（相对2000年秒）
		   BIT3: 最近一次失流结束时间（相对2000年秒）
*/
BOOL ReadSlEvent( BYTE byPhase, DWORD dwFlag, DWORD *rpdwVal )
{
BYTE byI=0;
TStdSySl *pSySl = &pMeterData->MeterEvent.StdSySl;
	if (byPhase>3)
	{
		return FALSE;
	}
	if ( dwFlag&BIT0 )
	{
		rpdwVal[byI++] = pSySl->SlNum[byPhase];
	}
	if ( dwFlag&BIT1 )
	{
		rpdwVal[byI++] = pSySl->SySlLJTime[byPhase+4];
	}
	if ( dwFlag&BIT2 )
	{
		rpdwVal[byI++] = pSySl->SlTime[0][byPhase];
	}
	if ( dwFlag&BIT3 )
	{
		rpdwVal[byI++] = pSySl->SlTime[1][byPhase];
	}
	return TRUE;
}

void SaveSlEvent(BYTE byPhase,BYTE byFlag,DWORD *pDD)
{
TMeterData *pData=pMeterData;
TMeterEvent *p=0;
TStdSySl *pSySl;
TSlEvent2 *pEvt;
DWORD dwAddr,dwSize,dwTime = Time2Sec(&gSysTime);

	dwAddr = ( CS_EVENT_ADDR + (DWORD)(&p->StdSySl) );
	dwSize = sizeof(TSySlEvent) + sizeof(TStdSySl);
	p	   = &pData->MeterEvent;
	pSySl  = &p->StdSySl;
	pEvt   = &p->SySlEvent.SlEvent[pSySl->SyNum[0]%10];
	
	pEvt->byFlag	= byFlag;
	pEvt->byPhase	= 1<<byPhase;
	pEvt->dwTime	= dwTime;
	memcpy(pEvt->SlDD,pDD,16);
	pEvt->Valid[0] = 0x5A;

	if(byFlag==0x18)
	{
		pSySl->SlNum[0]++;
		pSySl->SlNum[byPhase+1]++;
		pSySl->SlTime[0][byPhase+1] = pSySl->SlTime[0][0] = dwTime;
		pSySl->SlTime[1][byPhase+1] = pSySl->SlTime[1][0] = 0;
	}
	else
	{
		pSySl->SlTime[1][byPhase+1] = pSySl->SlTime[1][0] = dwTime;
	}
	eepromEventWrite(dwAddr,(BYTE *)pSySl,dwSize);
}
#endif
//入口必须是ProBuf+12,不能是p->ProBuf
BYTE ReadEventOfB2Std(BYTE Type,BYTE * pBuf)
{
TMeterData *pData=pMeterData;
DWORD Temp;
BYTE j,Len,Size,ReadType=0;
	
	if((Type == 0x1f)||(Type >= 0xf0 ))
	{//90f0 等同于90ff 都是读数据集合 规约6.3.2.3规定
		Type = 0x1f;
	}
	else
	{//这样移完后Type的D0--D4分别对应B210--B214,而全读时0x1f正好这几位都为1
		Type = (0x1 << (Type&0x0f));
	}
	//Type D3--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
	//	   D7--D4 0--编程次数(BCD) 1--发生时间(返月日时分BCD)) f--全读整个结构(次数为HEX，其余为BCD)
	//	   D15-D8 0--最近第1次, 1--最近第2次
	//lcd.c 显示的是月日时分,返回所读字节数，
	Len = 0;
	for(j=0;j<5;j++)
	{
		if( Type & (0x1<<j) )
		{
			Size = 4;
			if( j == 0 )//最近一次编程时间
			{
				ReadType = 0x10;
			}
			//最近一次最大需量清零时间
			else if( j == 1 )
			{
				ReadType = 0x11;
			}
			//编程次数
			else if( j == 2 )
			{
				Size = 2;
				ReadType = 0;
			}
			//最大需量清零次数
			else if( j == 3 )
			{
				Size = 2;
				ReadType = 1;
			}
			if( j == 4 )
			{//电池工作时间 3个字节
				Temp	= pData->MeterEvent.OtherEvent.BatteryTime;
				Temp	= DWBin2Bcd(Temp);
				pBuf[Len++]	= LLBYTE(Temp);
				pBuf[Len++]	= LHBYTE(Temp);
				pBuf[Len++]	= HLBYTE(Temp);
			}
			else// j = 0,1,2,3的情况
			{
				Read645Event( ReadType, (pBuf+Len),128 );
				Len += Size;
			}
		}
	}
	return Len;
}

//Type D3--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
//	   D7--D4 0--编程次数(BCD) 1--发生时间(返月日时分BCD)) 2--发生时间(返年月日时分BCD))f--全读整个结构(次数为HEX，其余为BCD)
//	   D15-D8 0--最近第1次, 1--最近第2次
//lcd.c 显示的是月日时分,返回所读字节数，
WORD Read645Event( WORD Type,BYTE *pBuf,BYTE BufLen )
{
TMeterData *pData=pMeterData;
WORD TempWord,wLen=0,wI,wJ;
BYTE Times,SubType;

	Times = ( ( Type >> 8 ) & 0x0f );
	SubType = (Type & 0x0f );
	switch( ((Type >> 4)&0xf) )
	{
	case 0:
		TempWord		= WBin2Bcd(pData->MeterEvent.PrgMsg[SubType].PrgCount);
		pBuf[wLen++]	= LOBYTE(TempWord);
		pBuf[wLen++]	= HIBYTE(TempWord);
		break;
	case 1:
		for(wI=0;wI<4;wI++)
		{
			pBuf[wLen++]	= Bin2Bcd(pData->MeterEvent.PrgMsg[SubType].LastPrgTime[Times][wI]);
		}
		break;
	case 2:
		for(wI=0;wI<5;wI++)
		{
			pBuf[wLen++]	= Bin2Bcd(pData->MeterEvent.PrgMsg[SubType].LastPrgTime[Times][wI]);
		}
		break;
	case 0xf:
//		TempWord		= WBin2Bcd(pData->MeterEvent.PrgMsg[SubType].PrgCount);
		TempWord		= pData->MeterEvent.PrgMsg[SubType].PrgCount;
		pBuf[wLen++]	= LOBYTE(TempWord);
		pBuf[wLen++]	= HIBYTE(TempWord);
		for(wI=0;wI<MAX_SAVE_PRG_TIME;wI++)
		{
			for(wJ=0;wJ<6;wJ++)
			{
				pBuf[wLen++]	= Bin2Bcd(pData->MeterEvent.PrgMsg[SubType].LastPrgTime[wI][wJ]);
			}		
		}
		break;
	default:	return 0;
	}
	return wLen;
}

//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
//	D15--D8 编程时保存编程信息
void SaveEvent(WORD Type )
{
TMeterData *pData=pMeterData;
DWORD Addr;
TPrgMsg *pPrgMsg;
TMeterEvent *p=0;
WORD wMPNo;
BYTE i,SubType;
TTime Time;

	GetTime(&Time);
	SubType = (Type & 0x0ff );
	//Addr 已加CS_EVENT_ADDR,且不得再改动
	Addr = ( CS_EVENT_ADDR + (DWORD)&(p->PrgMsg[SubType]) );
	//Addr 已加CS_EVENT_ADDR,且不得再改动
	pPrgMsg = pData->MeterEvent.PrgMsg;
	pPrgMsg += SubType;
	//移动缓冲
	i = (MAX_SAVE_PRG_TIME-1);
	for(;;)
	{
		i --;//wei 03-03-06
		memcpy( pPrgMsg->LastPrgTime[i+1], pPrgMsg->LastPrgTime[i], 6);
		if( i == 0 )
			break;
	}
	pPrgMsg->PrgCount++;
	pPrgMsg->PrgCount	%= 10000;//cm080821
	//填充时间
	pPrgMsg->LastPrgTime[0][0]	= Time.Min;
	pPrgMsg->LastPrgTime[0][1]	= Time.Hour;
	pPrgMsg->LastPrgTime[0][2]	= Time.Day;
	pPrgMsg->LastPrgTime[0][3]	= Time.Mon;
	if((Type & 0xFF) == 0)
	{//编程记录
		wMPNo	= GetJCMPNo();
		if(wMPNo != 0xFFFF)
		{
			mpWriteOther(wMPNo,1,	pPrgMsg->PrgCount);
			mpWriteOther(wMPNo,0,MDW(pPrgMsg->LastPrgTime[0][3],pPrgMsg->LastPrgTime[0][2],pPrgMsg->LastPrgTime[0][1],pPrgMsg->LastPrgTime[0][0]));
		}
	}
	else if((Type & 0xFF) == 1)
	{//清需量
		wMPNo	= GetJCMPNo();
		if(wMPNo != 0xFFFF)
		{
			mpWriteOther(wMPNo,3,	pPrgMsg->PrgCount);//CM 2009.2.17 ////???? 解决交采第一次清需量不产生0x135
			mpWriteOther(wMPNo,2,MDW(pPrgMsg->LastPrgTime[0][3],pPrgMsg->LastPrgTime[0][2],pPrgMsg->LastPrgTime[0][1],pPrgMsg->LastPrgTime[0][0]));
		}
	}
	pPrgMsg->LastPrgTime[0][4] = (BYTE)(Time.wYear%100);

	//写类型//编程记录要保存类型
	pPrgMsg->LastPrgTime[0][5] = (Type>>8);
	//Addr 已加CS_EVENT_ADDR,且不得再改动
	eepromEventWrite(Addr,pPrgMsg,sizeof(TPrgMsg));
}

//Type D0:清编程记录 D1:清清需量记录 D2:清广播校时记录 D3--清清电能记录 D4--清精度修正记录
void ClearEvent(BYTE Type)
{
TMeterData *pData=pMeterData;
WORD wMPNo = GetJCMPNo();
	
	memset( SySlLJTime, 0, sizeof(SySlLJTime) );
	memset(&pData->MeterEvent,0,sizeof(TMeterEvent));
	pData->dwMeterEventStatus	= 0;
	memset(pData->EventCount,0,sizeof(WORD)*32);
	eepromEventWrite(CS_EVENT_ADDR+4,pData->MeterEvent.PrgMsg,sizeof(TMeterEvent)-4);
	if( wMPNo != 0xFFFF )
		mpClearDx( wMPNo );
}
void eepromEventWrite(DWORD dwAddr,void *pBuf,DWORD dwSize)
{
TMeterData *pData=pMeterData;
DWORD dwCrc;
WORD wTmp;
//WORD wCrc;
//TMeterEvent MetEvt;

	if(dwSize > (sizeof(TMeterEvent)-4))
		return;
	if(dwAddr < CS_EVENT_ADDR)
		return;
	if((dwAddr+dwSize) > (CS_EVENT_ADDR+EVENT_SIZE))
		return;

	eepromWrite((WORD)dwAddr,pBuf,(WORD)dwSize);
	wTmp	= Crc16(0x6203,(BYTE*)(pData->MeterEvent.PrgMsg),sizeof(TMeterEvent)-4);
	dwCrc	= wTmp;
	pData->MeterEvent.dwCrc	= (dwCrc<<16)+wTmp;	
	eepromWrite(CS_EVENT_ADDR,(BYTE*)&pData->MeterEvent.dwCrc,4);
//	Trace("eepromWrite(%d,,%d)[0x%x]",dwAddr, dwSize, pData->MeterEvent.dwCrc);
/*
//wfg test
	eepromRead(CS_EVENT_ADDR,EVENT_SIZE,(BYTE *)&MetEvt);
	if ( memcmp( &MetEvt, &pData->MeterEvent, sizeof(TMeterEvent) ) != 0 )
	{
		Trace("eepromEventWrite 读写 不一致");
		if( memcmp( &MetEvt.PrgMsg[0], &pData->MeterEvent.PrgMsg[0], sizeof(TPrgMsg) ) != 0)
		{
			Trace("MetEvt.PrgMsg 0 不一致");
		}
		if( memcmp( &MetEvt.PrgMsg[1], &pData->MeterEvent.PrgMsg[1], sizeof(TPrgMsg) ) != 0)
		{
			Trace("MetEvt.PrgMsg 1 不一致");
		}
		if( memcmp( &MetEvt.PrgMsg[2], &pData->MeterEvent.PrgMsg[2], sizeof(TPrgMsg) ) != 0)
		{
			Trace("MetEvt.PrgMsg 2 不一致");
		}
		if( memcmp( &MetEvt.PrgMsg[3], &pData->MeterEvent.PrgMsg[3], sizeof(TPrgMsg) ) != 0)
		{
			Trace("MetEvt.PrgMsg 3 不一致");
		}
		if( memcmp( &MetEvt.PrgMsg[4], &pData->MeterEvent.PrgMsg[4], sizeof(TPrgMsg) ) != 0)
		{
			Trace("MetEvt.PrgMsg 4 不一致");
		}
		if( memcmp( &MetEvt.PrgMsg[5], &pData->MeterEvent.PrgMsg[5], sizeof(TPrgMsg) ) != 0)
		{
			Trace("MetEvt.PrgMsg 5 不一致");
		}
		if( memcmp( &MetEvt.OtherEvent, &pData->MeterEvent.OtherEvent, sizeof(TOtherEvent) ) != 0)
		{
			Trace("其他事件记录 不一致");
		}
		if( memcmp( &MetEvt.StdSySl, &pData->MeterEvent.StdSySl, sizeof(TStdSySl) ) != 0)
		{
			Trace("StdSySl 不一致");
		}
		if( memcmp( &MetEvt.SySlEvent, &pData->MeterEvent.SySlEvent, sizeof(TSySlEvent) ) != 0)
		{
			Trace("SySlEvent 不一致");
		}
	}
	wCrc = Crc16(0x6203,(BYTE*)(MetEvt.PrgMsg),sizeof(TMeterEvent)-4);
	if((wCrc == HIWORD(MetEvt.dwCrc))&&(wCrc == LOWORD(MetEvt.dwCrc)))
	{
//		Trace( "SyNum%d, SlNum=%d", MetEvt.StdSySl.SyNum[0], MetEvt.StdSySl.SlNum[0] );
	}
	else
	{
		Trace("!!!err[0x%x]-[0x%x]",MetEvt.dwCrc,wCrc);
	}
*/
}
