///////////////////////////////////////////////////////////////
//	文 件 名 :meter.c
//	文件功能 :电表计量功能处理
//	作    者 : jjy
//	创建时间 : 2009年4月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MDB_METER == YES)
#include "meter.h"
static void meterDataInit(void);
static void monSwapDaemon(TTime *pTime);
const BYTE LeapYearDay[] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 0, 0, 0, 0, 0, 0, 31, 30, 31};
const BYTE NormalDay[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 0, 0, 0, 0, 0, 0, 31, 30, 31};
static BYTE byOldDay=0xFF;
#if(MUSER == MAR_JIANG_SU)
extern void JudgeSySl(void);
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : meterInit
//	函数功能 : 配变表上电初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void meterInit(void)
{
WORD wMPNo;

	//表计参数初始化
	meterParaInit();
	meterParaDeft();//
	//电表数据初始化
	meterDataInit();
	wMPNo	= GetJCMPNo();
	if(0xFFFF != wMPNo)
		FreshJCData(wMPNo);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckFRam
//	函数功能 : 检查影子区是否完整
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月3日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
static BOOL CheckFRam(void)
{//上电后检查FRAM的完整性，应该尽早执行
TFRamShadow *pFRamShadow=&pMeterData->FRamShadow;
BYTE *pBuf=(BYTE*)pFRamShadow;

	if(!eepromRead(FRAM_SHADOW_ADDR, sizeof(TFRamShadow), (BYTE *)pFRamShadow ))
		return FALSE;
	//检查地址和大小
	if((pFRamShadow->Size%4)||(pFRamShadow->Size==0)||(pFRamShadow->Size >= (sizeof(TFRamShadow)-12)))
		return FALSE;
	if((pFRamShadow->Addr > (SS_END_ADDR-pFRamShadow->Size))||(pFRamShadow->Addr < SS_ENERGY_ADDR))
		return FALSE;
	if(!CheckData(pBuf,sizeof(TFRamShadow)))
		return FALSE;
	safeEEPRomWrite((WORD)pFRamShadow->Addr,(WORD)pFRamShadow->Size,pFRamShadow->Buf);
	//影子完整，需要写入数据区
	pFRamShadow->Addr	= 0xffffffff;
	pFRamShadow->Size	= 0;
	eepromWrite(FRAM_SHADOW_ADDR,pBuf, 12);
	return TRUE;
}

static void CheckRam(void)
{
TMeterData *pData=pMeterData;
TMeterEvent MetEvt;
TDDDBase CIDbase;
TXLDBase XLDbase;
long Temp;//???? long?
WORD wAddr,wCrc;
BYTE byI,byJ,byK;
	
	for(byI=0;byI<MAX_ENERGY_PHASE;byI++)	
	{
		wAddr	= (WORD)(SS_ENERGY_ADDR+ENERGY_ACCU_ADDR+byI*sizeof(TDDDBase));
		if(safeEEPRomRead(wAddr,sizeof(TDDDBase),&CIDbase))
			memcpy(&pData->RemainDBase[byI],&CIDbase,sizeof(TDDDBase));
		//当前电能
		wAddr	= (WORD)(SS_ENERGY_ADDR+ENERGY_NOW_ADDR+byI*(MAX_RATIO+1)*sizeof(TDDDBase));
		for(byJ=0;byJ<(MAX_RATIO+1);byJ++,wAddr	+= sizeof(TDDDBase))
		{//总电能
			if(safeEEPRomRead(wAddr,sizeof(TDDDBase),&CIDbase))
				memcpy(&pData->EnergyAccu[byI][byJ],&CIDbase,sizeof(TDDDBase));
		}
		for(byK=0;byK<MAX_MONTH;byK++)
		{
			Temp = (long)pData->MonthBase[0]-byK-1;
			if( Temp < 0 )
			{
				Temp += MAX_MONTH;
			}
			wAddr	= (SS_ENERGY_ADDR+ENERGY_NOW_ADDR)+byI*(MAX_RATIO+1)*sizeof(TDDDBase);
			wAddr	+= (((MAX_RATIO+1)*sizeof(TDDDBase))*(Temp+1)*MAX_ENERGY_PHASE);
			for(byJ=0;byJ<(MAX_RATIO+1);byJ++,wAddr+=sizeof(TDDDBase))
			{//总电能
				memset(&CIDbase,0,sizeof(TDDDBase));
				if(safeEEPRomRead(wAddr,sizeof(TDDDBase),&CIDbase))
					memcpy(&pData->HisEnergyAccu[Temp][byI][byJ],&CIDbase,sizeof(TDDDBase));
			}
		}
	}
	//当前需量
	wAddr	= (WORD)(SS_MAX_DEMAND_ADDR+MAX_DEMAND_NOW_ADDR);
	for(byJ=0;byJ<(MAX_RATIO+1);byJ++,wAddr+=sizeof(TXLDBase))
	{
		memset(&XLDbase,0,sizeof(TXLDBase));
		if(safeEEPRomRead(wAddr,sizeof(TXLDBase),&XLDbase))
			memcpy(&pData->XL[byJ],&XLDbase,sizeof(TXLDBase));
	}
	for(byK=0;byK<MAX_MONTH;byK++)
	{
		Temp = (long)pData->MonthBase[0] - byK-1;
		if( Temp < 0 )
		{
			Temp += MAX_MONTH;
		}
		wAddr	= (SS_MAX_DEMAND_ADDR+MAX_DEMAND_HISTORY_ADDR);
		wAddr	+= (MAX_DEMAND_NOW_SIZE*Temp);
		for(byJ=0;byJ<(MAX_RATIO+1);byJ++,wAddr+=sizeof(TXLDBase))
		{//历史
			if(safeEEPRomRead(wAddr,sizeof(TXLDBase),&XLDbase))
				memcpy(&pData->HisXL[Temp][byJ],&XLDbase,sizeof(TXLDBase));
		}
	}
	//事项
	eepromRead(CS_EVENT_ADDR,EVENT_SIZE,(BYTE *)&MetEvt);
	wCrc = Crc16(0x6203,MetEvt.PrgMsg,sizeof(TMeterEvent)-4);
	if((wCrc == HIWORD(MetEvt.dwCrc))&&(wCrc == LOWORD(MetEvt.dwCrc)))
		memcpy(&pData->MeterEvent,&MetEvt,EVENT_SIZE);
	else
	{
		eepromEventWrite(CS_EVENT_ADDR,(BYTE*)&pData->MeterEvent.PrgMsg,EVENT_SIZE-4);
	}
}

void meterDataInit(void)
{
TMeterData *pData=pMeterData;
DWORD dwSwapFlag;
TXLDBase XLDbase;
TMonSwapFlag SwapFlag;
char szName[50]=DATA_PATH"/NVRAM/METDATA.NVM";
TFileRead FR;
WORD wMPNo;
TTime Time;

	GetTime(&Time);
	byOldDay	= Time.Day;
	//检查NVRAM
	pData	= NvAlloc(sizeof(TMeterData),MMID_METERDD);
	pMeterData	= pData;
	//检查EEPROM影子区
	CheckFRam();
	//读EEPROM
	if((pData->dwImagicB != IMAGIC_START)||(pData->dwImagicE != IMAGIC_END))
	{//读文件
		FR.iszName	= szName;
		FR.idwOffset= 0;
		FR.ipvBuf	= pData;
		FR.idwBufLen= sizeof(TMeterData);
		if(FileRead(&FR))
		{
			pData->dwImagicB = IMAGIC_END;	
		}
		if((pData->dwImagicB != IMAGIC_START)||(pData->dwImagicE != IMAGIC_END))
		{
			memset(pData,0,sizeof(TMeterData));
		}
	}
	//初始化月转存标识
	if(safeEEPRomRead(SS_PARA_ADDR+PARA_MON_SWAP_INFO,sizeof(TMonSwapFlag),&SwapFlag))
	{
		pData->MonthBase[0]	= LOWORD(SwapFlag.Flag);
		pData->MonthBase[1]	= HIWORD(SwapFlag.Flag);
	}
	if(pData->MonthBase[0] >= MAX_MONTH)
		pData->MonthBase[0]	= 0;
	CheckRam();
	//需量初始化
	demandInit();
	//月转存处理(电量、需量)
	//--------------------------------------
	dwSwapFlag = GetSwapMonFlag(SS_PARA_ADDR+PARA_ENERGY_MON_SWAP_FLAG);
	//判断月转存是否完成
	if(dwSwapFlag == 0x33553355)
	{
		EnergySwapMon(pData->MonthBase[0]);
	}
	else if(dwSwapFlag != 0)
	{
		SetSwapFlag( (SS_PARA_ADDR+PARA_ENERGY_MON_SWAP_FLAG), 0);
	}
	//需量--------------------------------------	
	dwSwapFlag = GetSwapMonFlag((SS_PARA_ADDR+PARA_MAX_DEMAND_MON_SWAP_FLAG));
	//掉电时月转存没有结束
	if(dwSwapFlag == 0x33333333 )
	{//执行月转存
		MaxDemandSwapMon(pData->MonthBase[0]);
	}
	//掉电时月转存清除当前缓冲没有完成
	else if( dwSwapFlag == 0x55555555 )
	{//执行清除当前最大需量
		memset(&XLDbase,0,sizeof(TXLDBase));
		MakeCrcCheck((BYTE*)XLDbase.Data,(WORD)(sizeof(TXLDBase)-4),(BYTE*)&XLDbase.CheckSum);
		safeEEPRomWrite((MAX_DEMAND_NOW_ADDR+SS_MAX_DEMAND_ADDR), sizeof(TXLDBase),&XLDbase);
	}
	//清除标志
	SetSwapFlag((SS_PARA_ADDR+PARA_MAX_DEMAND_MON_SWAP_FLAG),0);
	CheckTimeTable();
	wMPNo	= GetJCMPNo();
	if(wMPNo != 0xFFFF)
		FreshJCData(wMPNo);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : meterDaemon
//	函数功能 : 电能计量定时处理
//	处理过程 : 
//	备    注 : (由存贮任务定时调用)
//	作    者 : jjy
//	时    间 : 2009年4月7日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void meterDaemon(void)
{//电能计量处理
static BYTE bySec=0;
TTime Time;

	//需量计算
	demandDaemon2();
	bySec++;
	if((bySec%5)!=0)
		return;
	GetTime(&Time);
 	energyDaemon2();
	//月转存处理
	monSwapDaemon(&Time);
#if(MT_MODULE == MT_DF6204 || MUSER == MAR_JIANG_SU)
	JudgeSySl();
#endif
	if(byOldDay != Time.Day)
	{//跨日
		SaveMeterData();
		byOldDay	= Time.Day;
	}
}

void monSwapDaemon(TTime *pTime)
{
TMeterData *pData=pMeterData;
TMeterPara *pPara=&MeterPara;
WORD tempw1,tempw2;
WORD Status,tempb, TempDay;
WORD TempMonthBase[2];
TMonSwapFlag SwapFlag;
TMPSData *p=gMPSData;
DWORD dwTime = 0;
TTime Time;

	GetTime(&Time);
	Time.Mon--;
	if(Time.Mon == 0)
	{
		Time.Mon	= 12;
		Time.wYear--;
	}
	dwTime	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);

	if(p->dwPubMPLastMSTM != dwTime)
	{
		//Trace("保证存完再清%d %d",p->dwPubMPLastMSTM,dwTime);
		return;
	}
	tempb	= (WORD)(pTime->wYear%100)*12+pTime->Mon;
	if(pData->MonthBase[1] == tempb)
		return;
   	if(pPara->FSubPara12.MeterSwitchDay > 28)
   	{
		if( (pTime->wYear&0x03) != 0 )
		{
			TempDay = NormalDay[pTime->Mon];
		}
		else
		{
			TempDay = LeapYearDay[pTime->Mon];
		}
	}
	else
	{
		TempDay = pPara->FSubPara12.MeterSwitchDay;
	}
   	tempw1 = (TempDay <<8) + pPara->FSubPara12.MeterSwitchHour;
	tempw2 = (pTime->Day <<8) + pTime->Hour;
	Status = FALSE;
	if( tempw2 >= tempw1 )
	{
	    Status = TRUE;
	}
	else if( Abs(tempb - pData->MonthBase[1]) >= 2 )
    {
	   	Status = TRUE;
	   	tempb--;//这种情况下必须减一
	}
	//需要月转存
	if( Status != TRUE )
		return;
	TempMonthBase[0] = pData->MonthBase[0];
	TempMonthBase[1] = pData->MonthBase[1];

	//指针加加
	TempMonthBase[0] ++;
	if( TempMonthBase[0] >= MAX_MONTH )
	{
		TempMonthBase[0] = 0;
	}
	//记录当前月
	TempMonthBase[1] = tempb;
	SwapFlag.Flag	= (TempMonthBase[1]<<16)+TempMonthBase[0];
	MakeCrcCheck((BYTE*)&SwapFlag.Flag,sizeof(DWORD),(BYTE*)&SwapFlag.CheckSum);
	safeEEPRomWrite((WORD)(SS_PARA_ADDR+PARA_MON_SWAP_INFO),sizeof(TMonSwapFlag),&SwapFlag);
	pData->MonthBase[0] = TempMonthBase[0];
	pData->MonthBase[1] = TempMonthBase[1];
	//处理需量操作
	demandInit();
	//电能月转存
	EnergySwapMon(pData->MonthBase[0]);
	//需量月转存
	MaxDemandSwapMon(pData->MonthBase[0]);
}

void SaveMeterData(void)
{
TMeterData *pData=pMeterData;
char szName[50]=DATA_PATH"/NVRAM/METDATA.NVM";
TFileWrite FW;

	pData->dwImagicB	= IMAGIC_START;
	pData->dwImagicE	= IMAGIC_END;

	FW.iszName			= szName;
	FW.idwOffset		= 0;
	FW.ipvBuf			= pData;
	FW.idwBufLen		= sizeof(TMeterData);
	FileWrite(&FW);
}
#endif

