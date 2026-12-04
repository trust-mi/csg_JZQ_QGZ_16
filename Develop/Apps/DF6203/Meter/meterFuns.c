///////////////////////////////////////////////////////////////
//	文 件 名 :meterFuns.c
//	文件功能 :电表计量功能处理
//	作    者 : jjy
//	创建时间 : 2009年4月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
/*	历史记录 :
2015年9月29日 zd 修改交采需量计算按照要求的周期及滑差时间计算
2015年9月29日 zd 增加交采需量结算日自动清零功能
*///////////////////////////////////////////////////////////////
#include "Flats.h"
#define ACTIVE_MD_PRECISION		10
#define REACTIVE_MD_PRECISION	10
#if(MDB_METER)
#include "meter.h"
static void ChangeCount(BYTE byI,BYTE byJ);
static void NoChangeCount(BYTE byI,BYTE byJ);
//需量计算用变量
static BYTE	byDemandMultiple,byOldRecTariff,byOldMeterStatus;
static BYTE	MinuteStep[3][2];
static BYTE	CalPoint[3][2];//秒计数器
static WORD	wSecondLength;//步长的秒数
static BOOL nXLFlag = FALSE;//需量计算使用
//有功、无功、各相限无功的总的及各费率的分步需量累积单元
static DWORD gStepDemand[3][2][15];
//步长的累积功率
//0：有功
//1：无功
//2：相限无功
static DWORD gCumulatePower[3][2];
//电表数据
TMeterData *pMeterData=NULL;
BYTE	gSaveArea=1;		

///////////////////////////////////////////////////////////////
//	函 数 名 : demandInit
//	函数功能 : 需量初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void demandInit(void)
{
TMeterPara *pPara=&MeterPara;
BYTE byStep,byPeriod,byI,byJ;
TMPSData *p=gMPSData;
WORD wJCNo = GetJCMPNo();

	byStep	= pPara->FSubPara12.DemandControl;
	byPeriod= pPara->FSubPara12.DemandPeriod;
	if((byStep == 0)||(byStep > 60))
	{
		byDemandMultiple	= 15;//需量周期(单位:分钟)
		wSecondLength	= 60;//滑差时间(单位:秒)
	}
	else if((byPeriod == 0)||(byPeriod > 60))
	{
		byDemandMultiple	= 15;
		wSecondLength	= 60;
	}
	else if(byPeriod < byStep)
	{
		byDemandMultiple	= 15;
		wSecondLength	= 60;
	}
	else if((byPeriod/byStep) > 15)
	{
		byDemandMultiple	= 15;
		wSecondLength	= byStep*60;
	}
	else
	{
		byDemandMultiple	= byPeriod/byStep;
		wSecondLength	= byStep*60;
	}
	memset(gStepDemand,0,sizeof(gStepDemand));
	for(byI=0;byI<3;byI++)
	{
		for(byJ=0;byJ<2;byJ++)
		{
			gCumulatePower[byI][byJ]= 0;
			CalPoint[byI][byJ]		= 0;
			MinuteStep[byI][byJ]	= 0;
		}
	}
	//电表初始费率和状态
	byOldMeterStatus= RamDBase.FlagByte.MeterStatus&0x30;
	byOldRecTariff	= gSaveArea;
	//按照南网规范，终端需量上电在需量周期内不应该有数据
	memset(p->mpData1[wJCNo].RCIXL.XL,0,sizeof(TXL2)*MAX_XL_NUM);
	p->mpData1[wJCNo].RCIXL.dwFlagXLValid = 0;

}

///////////////////////////////////////////////////////////////
//	函 数 名 : ClearMaxDemand
//	函数功能 : 清最大需量
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月8日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ClearMaxDemand(void)
{
TMeterData *pData=pMeterData;
DWORD dwClearLen=((DWORD)&pData->MeterEvent-(DWORD)pData->XL);
TXLDBase TmpDbase;
WORD wAddr;
	#if(MTP_JC == MJC_NULL)
		return FALSE;
	#endif
	demandInit();
	memset(&TmpDbase,0,sizeof(TXLDBase));
	MakeCrcCheck((BYTE*)TmpDbase.Data,sizeof(TXLDBase)-4,(BYTE*)&TmpDbase.CheckSum);
	memset(pData->XL,0,dwClearLen);
	//清除交采
	for(wAddr=SS_MAX_DEMAND_ADDR;wAddr<(SS_MAX_DEMAND_ADDR+MAX_DEMAND_SIZE);wAddr+=sizeof(TXLDBase))
	{
		safeEEPRomWrite(wAddr, sizeof(TXLDBase),(BYTE *)&TmpDbase);
	}
	FreshJCData(GetJCMPNo());
#if(MD_CSG2015)	
	//生成事件
	mpCSGWriteAlmARD7(0,0x31);
#endif
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : demandDaemon2
//	函数功能 : 需量计算
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void demandDaemon2(void)
{
BYTE byI,byJ;
TSysCfg *p=&gSysCfg;
TMeterPara *pPara=&MeterPara;	
TTime Time;
WORD wTime;
	
	GetTime(&Time);
	wTime = MW(Time.Hour,Time.Day);
	if((p->wAccountMDD == wTime)&&(pPara->byXLclean == BIT0))
	{
		pPara->byXLclean = BIT1;
		memset(gStepDemand,0,sizeof(gStepDemand));
		for(byI=0;byI<3;byI++)
		{
			for(byJ=0;byJ<2;byJ++)
			{
				gCumulatePower[byI][byJ]= 0;
				CalPoint[byI][byJ]		= 0;
				MinuteStep[byI][byJ]	= 0;
			}
		}
		mpCSGWriteERD2(2,GetJCMPNo(),indw(MREG_Y2KSECS));
	}
	else if(p->wAccountMDD != wTime)
	{
		pPara->byXLclean = BIT0;
	}
	if(byOldMeterStatus == (RamDBase.FlagByte.MeterStatus&0x30))
	{//如果电能方向没变
		if(byOldRecTariff == gSaveArea)
		{//如果费率没变
			for(byI=0;byI<3;byI++)
			{
				for(byJ=0;byJ<2;byJ++)
				{
					if(byI == 0)//有功	
					{//对于直通表精确到0.1w，否则当secondlength太大时累加单元会溢出
						gCumulatePower[byI][byJ] += RamDBase.RemoteData.P[0][0]/ACTIVE_MD_PRECISION;
					}
					else//无功
					{
						gCumulatePower[byI][byJ] += RamDBase.RemoteData.Q[0][0]/REACTIVE_MD_PRECISION;
					}
					NoChangeCount(byI,byJ);
				}
			}
		}
		else//如果费率变了
		{
			for(byI=0;byI<3;byI++)
			{
				for(byJ=0;byJ<2;byJ++)
				{//对各费率先结算以前的需量再清零
					if(byJ==1)//各费率的
					{
						ChangeCount(byI,byJ);
					}
					else//对总的来说变费率不用变
					{
						if(byI == 0)//有功	
						{//对于直通表精确到0.1w，否则当secondlength太大时累加单元会溢出
							gCumulatePower[byI][byJ] += RamDBase.RemoteData.P[0][0]/ACTIVE_MD_PRECISION;
						}
						else//无功
						{
							gCumulatePower[byI][byJ] += RamDBase.RemoteData.Q[0][0]/REACTIVE_MD_PRECISION;
						}
						NoChangeCount(byI,byJ);
					}
				}
			}
		}
	}//if((byOldMeterStatus&0x30) == (RamDBase.FlagByte.MeterStatus&0x30))
	else//如果电能方向变了
	{//如果有功没变则必定无功变了
		if((byOldMeterStatus&0x10) == (RamDBase.FlagByte.MeterStatus&0x10))
		{//如果费率没变
			if(byOldRecTariff == gSaveArea)
			{
				for(byI=0;byI<3;byI++)
				{
					for(byJ=0;byJ<2;byJ++)
					{
						if(byI==0)//因为有功没变所以单独处理
						{//对于直通表精确到0.1w，否则当secondlength太大时累加单元会溢出
							gCumulatePower[byI][byJ]+=RamDBase.RemoteData.P[0][0]/ACTIVE_MD_PRECISION;
							NoChangeCount(byI,byJ);
						}
						else//无功及各相限的
						{//先结算以前的再清零
							ChangeCount(byI,byJ);
						}
					}
				}
			}
			else//如果费率变了
			{
				for(byI=0;byI<3;byI++)
				{
					for(byJ=0;byJ<2;byJ++)
					{	//对有功总的单独处理
						if((byI==0)&&(byJ==0))
						{//对于直通表精确到0.1w，否则当secondlength太大时累加单元会溢出
							gCumulatePower[byI][byJ]+=RamDBase.RemoteData.P[0][0]/ACTIVE_MD_PRECISION;
							NoChangeCount(byI,byJ);
						}
						else
						{//否则的话对无功、相限无功、及有功各费率的进行先结算后清零
							ChangeCount(byI,byJ);
						}
					}
				}
			}
		}
		else
		{//如果无功没变则必定有功变了
			if((byOldMeterStatus&0x20)==(RamDBase.FlagByte.MeterStatus&0x20))
			{
				//如果费率没变
				if(byOldRecTariff==gSaveArea)
				{
					for(byI=0;byI<3;byI++)
					{
						for(byJ=0;byJ<2;byJ++)
						{
							if(byI==1)//因为无功没变所以单独处理
							{//对于直通表精确到0.1w，否则当secondlength太大时累加单元会溢出
								gCumulatePower[byI][byJ]+=RamDBase.RemoteData.Q[0][0]/REACTIVE_MD_PRECISION;
								NoChangeCount(byI,byJ);
							}
							else//有功及各相限的
							{//先结算以前的再清零
								ChangeCount(byI,byJ);
							}
						}
					}
				}
				else//如果费率变了
				{
					for(byI=0;byI<3;byI++)
					{
						for(byJ=0;byJ<2;byJ++)
						{	//对无功总的单独处理
							if((byI==1)&&(byJ==0))
							{
								//对于直通表精确到0.1w，否则当secondlength太大时累加单元会溢出
								gCumulatePower[byI][byJ]+=RamDBase.RemoteData.Q[0][0]/REACTIVE_MD_PRECISION;
								NoChangeCount(byI,byJ);
							}
							else
							{//否则的话对有功、相限无功、及无功各费率的进行先结算后清零
								ChangeCount(byI,byJ);
							}
						}
					}
				}
			}
			else//否则两个都变了
			{//所有的无论费率变了与否都先结算后清零
				for(byI=0;byI<3;byI++)
				{
					for(byJ=0;byJ<2;byJ++)
					{
						ChangeCount(byI,byJ);
					}
				}
			}
		}
	}//if((byOldMeterStatus&0x30) == (RamDBase.FlagByte.MeterStatus&0x30))
	//更新表计状态字
	byOldMeterStatus = RamDBase.FlagByte.MeterStatus&0x30;
	byOldRecTariff = gSaveArea;
}

void MaxDemandSwapMon(DWORD MonPoint)
{//月转存处理
TMeterData *pData=pMeterData;
DWORD dwClearLen=((DWORD)pData->HisXL-(DWORD)pData->XL);
TXLDBase TmpDbase;
WORD wAddr;
BYTE i;
WORD wMPNo;	
TXL XL;

	//设置开始转存标志
	SetSwapFlag( (SS_PARA_ADDR+PARA_MAX_DEMAND_MON_SWAP_FLAG), 0x33333333);
	wAddr	= (SS_MAX_DEMAND_ADDR+MAX_DEMAND_HISTORY_ADDR+MonPoint*(MAX_RATIO+1)*sizeof(TXLDBase));
	for(i=0; i<(MAX_RATIO+1); i++,wAddr+=sizeof(TXLDBase))
	{//写入历史数据
		MakeCrcCheck((BYTE*)pData->XL[i].Data,sizeof(TXLDBase)-4,(BYTE*)&pData->XL[i].CheckSum);
		safeEEPRomWrite(wAddr,sizeof(TXLDBase),(BYTE*)&pData->XL[i]);
//		Trace("MaxDemandSwapMon [M%d][A0x%x]",MonPoint,wAddr);
		memcpy(&pData->HisXL[MonPoint][i],&pData->XL[i],sizeof(TXLDBase));
	}
	//设置开始清数据库标志
	SetSwapFlag( (SS_PARA_ADDR+PARA_MAX_DEMAND_MON_SWAP_FLAG), 0x55555555);
	//执行清除当前最大需量
	memset(&TmpDbase,0,sizeof(TXLDBase));
	MakeCrcCheck((BYTE*)TmpDbase.Data,sizeof(TXLDBase)-4,(BYTE*)&TmpDbase.CheckSum);
	memset(pData->XL,0,dwClearLen);
	//清除交采
	for(wAddr=SS_MAX_DEMAND_ADDR;wAddr<(SS_MAX_DEMAND_ADDR+MAX_DEMAND_NOW_SIZE);wAddr+=sizeof(TXLDBase))
	{
		safeEEPRomWrite(wAddr, sizeof(TXLDBase),(BYTE *)&TmpDbase);
	}
	wMPNo	= GetJCMPNo();
	if(wMPNo != 0xFFFF)
	{
		memset(&XL,0,sizeof(TXL));
		for(i=0;i<20;i++)
			mpWriteXL(wMPNo,i,&XL);
	}	
	//清除标志
	SetSwapFlag( (SS_PARA_ADDR+PARA_MAX_DEMAND_MON_SWAP_FLAG), 0);
}

//读电能，包括有功、无功、视在等
//Type:		
//Type:		D15-D8：保留
//
//			D7-D0：
//			P_ACTIVE	1
//			N_ACTIVE	2
//			P_RACTIVE	3
//			N_RACTIVE	4
//			RACTIVE1	5
//			RACTIVE2	6
//			RACTIVE3	7
//			RACTIVE4	8
//Mon		时间
//			0   --   当前
//			1   --   上月
//			2   --   上上月
//Ratio		费率
//			1-(MAX_RATIO-1)	 其它个费率
//			0				 各费率总计
//BCD方式读电能，首先要处理，缓冲第一字节为低位
BOOL DbReadDemandBCD(WORD Type, WORD Ratio, WORD Mon, BYTE * Demand)
{//读最大需量(BCD格式)
TMeterData *pData=pMeterData;
DWORD dwXL;
long Temp;

	if(Mon)
	{
		Mon--;
		Temp = (long)pData->MonthBase[0] - Mon;
		if( Temp < 0 )
		{
			Temp += MAX_MONTH;
		}
		dwXL	= pData->HisXL[Temp][Ratio].Data[Type&0xFF];
	}
	else
		dwXL	= pData->XL[Ratio].Data[Type&0xFF];

	dwXL	= DWBin2Bcd(dwXL);
	Demand[0]	= LLBYTE(dwXL);
	Demand[1]	= LHBYTE(dwXL);
	Demand[2]	= HLBYTE(dwXL);
	return TRUE;
}

BOOL DbReadTDemandBCD(WORD Type, WORD Ratio, WORD Mon, BYTE * TDemand)
{
TMeterData *pData=pMeterData;
DWORD dwXLTime;
long Temp;
TTime Time;

	if(Mon)
	{
		Mon--;
		Temp = (long)pData->MonthBase[0] - Mon;
		if( Temp < 0 )
		{
			Temp += MAX_MONTH;
		}
		dwXLTime	= pData->HisXL[Temp][Ratio].Data[(Type&0xFF)+8];
	}
	else
		dwXLTime	= pData->XL[Ratio].Data[(Type&0xFF)+8];

	Sec2Time(dwXLTime,&Time);	
	TDemand[0]	= Bin2Bcd(Time.Min);
	TDemand[1]	= Bin2Bcd(Time.Hour);
	TDemand[2]	= Bin2Bcd(Time.Day);
	TDemand[3]	= Bin2Bcd(Time.Mon);
	TDemand[4]  = Bin2Bcd((BYTE)(Time.wYear%100));
	return TRUE;
}

//最大需量写入程序，一般为滑差结束时调用（滑差方式），或者周期结束后调用（周期方式）
//写入需量，增加其它费率的判断。
//无论是否为当前费率，都要处理总费率
//写入需量，在函数内部计算最大需量
//输入：Type:	P_ACTIVE	1
//				N_ACTIVE	2
//				P_RACTIVE	3
//				N_RACTIVE	4
//				RACTIVE1	5
//				RACTIVE2	6
//				RACTIVE3	7
//				RACTIVE4	8
//Radio：		当前费率
//				其它为真实费率
//      Demand：需量数据
//      TDemand：此需量时间(相对于200年的秒数)
//
BOOL DbWriteDemand(WORD Type, WORD Radio, DWORD Demand, DWORD TDemand)
{
TMeterData *pData=pMeterData;
DWORD Addr;
WORD wMPNo;	
TXL XL;

	Type--;
	Addr = SS_MAX_DEMAND_ADDR+MAX_DEMAND_NOW_ADDR;//+Type*(MAX_RATIO+1)*sizeof(TXLDBase);
	if( Radio == GetRatioNow() )
	{//判断是否为当前费率
		Addr += Radio * sizeof(TXLDBase);
	}
	else
	{
		//写入总瞬时需量，地址不用动
	}
	if( Demand > pData->XL[Radio].Data[Type] )
	{//最大需量
		pData->XL[Radio].Data[Type]		= Demand;
		//最大需量发生时间
		pData->XL[Radio].Data[Type+8]	= TDemand;
		MakeCrcCheck((BYTE*)pData->XL[Radio].Data,(WORD)(sizeof(TXLDBase)-4),(BYTE*)&pData->XL[Radio].CheckSum);
		//更新需量数据
		wMPNo	= GetJCMPNo();
		if(wMPNo != 0xFFFF)
		{
			XL.dwValue	= Demand;
			Sec2Time(TDemand,&XL.Time);
			if(Radio < 5)
				mpWriteXL(wMPNo,Type*5+Radio,&XL);
		}
		//写入
		safeEEPRomWrite((WORD)Addr, sizeof(TXLDBase), &pData->XL[Radio] );
		//判断分费率大于总的情况
		if(Radio 
			&& (pData->XL[Radio].Data[Type] > pData->XL[0].Data[Type]))
		{
			pData->XL[0].Data[Type]		= pData->XL[Radio].Data[Type];
			//最大需量发生时间
			pData->XL[0].Data[Type+8]	= pData->XL[Radio].Data[Type+8];
			MakeCrcCheck((BYTE*)pData->XL[0].Data,(WORD)(sizeof(TXLDBase)-4),(BYTE*)&pData->XL[0].CheckSum);		
			//更新需量数据
			wMPNo	= GetJCMPNo();
			if(wMPNo != 0xFFFF)
			{
				XL.dwValue	= pData->XL[0].Data[Type];
				Sec2Time(TDemand,&XL.Time);
				mpWriteXL(wMPNo,Type*5,&XL);
			}
			//写入
			Addr = SS_MAX_DEMAND_ADDR+MAX_DEMAND_NOW_ADDR;
			safeEEPRomWrite((WORD)Addr, sizeof(TXLDBase), &pData->XL[0] );
		}
	}
	return TRUE;
}

//erg 0:有功  1:无功  2:相限无功
//tar 0:总的  1:各费率的
void CountDemand(BYTE erg,BYTE tar)
{
DWORD	tempdemand;
BYTE	i,type;

	if(erg == 0)
	{//有功
		if(byOldMeterStatus&0x10)
		{
			type	= N_ACTIVE;
		}
		else
		{
			type	= P_ACTIVE;
		}
	}
	else if(erg==1)//无功
	{
		if(byOldMeterStatus&0x20)
		{
			type	= N_RACTIVE;
		}
		else
		{
			type	= P_RACTIVE;
		}
	}
	else//相限无功
	{
		switch(byOldMeterStatus&0x30)
		{
		case 0x00:	type=RACTIVE1; break; //一相限
		case 0x10:  type=RACTIVE2; break; //二相限
		case 0x20:  type=RACTIVE4; break; //四相限
		default:	type=RACTIVE3; break; //三相限
		}
	}
	tempdemand=0;
	for(i=0; i<byDemandMultiple; i++)
	{
		tempdemand+=gStepDemand[erg][tar][i];
	}	
	tempdemand /= 10;
	tempdemand /= byDemandMultiple;
	if(nXLFlag)//需量计算周期达到时开始写
	{
		DbWriteDemand(type,(WORD)(byOldRecTariff*tar),tempdemand, indw(MREG_Y2KSECS));
	}
}

void ChangeCount(BYTE byI,BYTE byJ)
{
BYTE byK;

	//单位步长的平均功率
	gStepDemand[byI][byJ][MinuteStep[byI][byJ]] = (DWORD)((gCumulatePower[byI][byJ]/wSecondLength));
	CountDemand(byI,byJ);
	//秒计数器清零
	CalPoint[byI][byJ]		= 0;
	MinuteStep[byI][byJ]	= 0;
	gCumulatePower[byI][byJ]= 0;
	for(byK=0; byK<15; byK++)
		gStepDemand[byI][byJ][byK] = 0;
}

void NoChangeCount(BYTE byI,BYTE byJ)
{
	CalPoint[byI][byJ]++;
	if(CalPoint[byI][byJ] == wSecondLength ) 
	{//到达一个滑差周期
		gStepDemand[byI][byJ][MinuteStep[byI][byJ]] = (DWORD)((gCumulatePower[byI][byJ]/CalPoint[byI][byJ]));
		CountDemand(byI,byJ);//结算
		MinuteStep[byI][byJ]++;
		if( MinuteStep[byI][byJ] == byDemandMultiple )
		{
			nXLFlag = TRUE;			//	第一个计算周期达到时，值有效，开始写需量
			MinuteStep[byI][byJ]	= 0;
		}
		gCumulatePower[byI][byJ]	= 0;//清寄存器
		CalPoint[byI][byJ]			= 0;//秒计数器清零
	}
}

DWORD GetRatioNow(void)
{
	return gSaveArea;
}

void CheckTimeTable(void)
{
TMeterPara *pPara=&MeterPara;
DWORD Addr;
DWORD i, j, k, l;
BYTE * p;
TTime Time;	
	
	GetTime(&Time);
	//时段表号
	k	= 0xff00;
	//公共假日处理
	//读公共假日数
	j	= pPara->FSubPara13.HolidayNum;
	p	= pPara->TimeTable.Holiday[0];
	//判断是否为公共假日
	for(i=0;(i<j)&&(i<MAX_HOLIDAY); i++)
	{
		if((Time.Mon == p[2]) && (Time.Day == p[1]))
		{
			k = p[0];
			break;
		}
		p+=3;
	}
	//没找到周修日
	if( k == 0xff00)
	{//时区处理
		//读年时区数
		j = pPara->FSubPara13.TimeZoneNum;
		//时区处理，判断是否到时区
		if( (j == 0)||(j>MAX_TIME_AREA))//为零或大于最大时区数均取第一时区
		{//读出时区表
			k = pPara->TimeTable.TimeArea[0][0];
		}
		else
		{
			l		= FALSE;
			Addr	= Time.Mon;
			Addr	<<= 8;
			Addr	+= Time.Day;
			p		= (BYTE*)pPara->TimeTable.TimeArea;
			i		= p[2];
			i		<<= 8;
			i		+= p[1];
			if( Addr < i )//处理掉最后一个时区
			{
				l = TRUE;
			}
			else
			{
				i = p[3*j-1];
				i <<= 8;
				i += p[3*j-2];
				if( Addr >= i )
				{
					l = TRUE;
				}
			}
			if( l == TRUE )
			{
				k = p[3*j-3];
			}
			else
			{
				//搜索整个表
				p	+= 3;//因为小于第一个时区的情况前面已经判断了
				for(i=1; i<j; i++)//因为前面已经处理了一个时区，所以这里应少判一个时区
				{
					l = p[2];
					l <<= 8;
					l += p[1];
					if( Addr < l )
					{
						p -= 3;
						k = p[0];
						l = TRUE;
						break;
					}
					p += 3;
				}
				//没找到时区，取第一个时区的时段表号
				if( l == FALSE )
				{
					k = pPara->TimeTable.TimeArea[0][0];
				}
			}
		}
	}
	//时段处理
	j	= pPara->FSubPara13.TimePeriodNum;
	if((j==0)||(j>MAX_TIME_SEG))//如果时段数为0或大于最大时段个数，则置为最大时段个数
		j=MAX_TIME_SEG;
	//读时段表
	if( (k==0)||(k>MAX_TIME_SEG_TABLE))//时段表号为0或大于最大时段表数时取第一时段表
	{
		k	= 0;
	}
	else
		k	-= 1;
	
	l		= FALSE;
	Addr	= Time.Hour;
	Addr	<<= 8;
	Addr	+= Time.Min;
	p		= (BYTE*)pPara->TimeTable.TimeSeg;
	i		= p[2];
	i		<<= 8;
	i		+= p[1];
	if( Addr < i )
	{
		l = TRUE;
	}
	else
	{
		i = p[3*j-1];
		i <<= 8;
		i += p[3*j-2];
		if( Addr >= i )
		{
			l = TRUE;
		}
	}
	if( l == TRUE )
	{
		k = p[3*j-3];
	}
	else
	{
		//搜索整个表
		p+=3;
		for(i=1; i<j; i++)//因为前面已经处理了一个时段，所以这里应少判一个时段
		{
			l = p[2];
			l <<= 8;
			l += p[1];
			if( Addr < l )
			{
				p -= 3;
				k = p[0];
				l = TRUE;
				break;
			}

			p += 3;
		}

		//没找到时段，取第一个时段费率
		if( l == FALSE )
		{
			k = pPara->TimeTable.TimeSeg[0].TimeSeg[0][0];
		}
	}
	//费率处理
	//如果费率号为0或大于最大费率数则当费率1处理
	if((k==0)||(k>MAX_RATIO))
	{
		k=1;
	}
	//若大于用户需要的最大费率数
	if( k > pPara->FSubPara13.RatioNumber)
	{
		k = 1;
	}
	if( gSaveArea != k )
	{
		//切换费率
		gSaveArea = (BYTE)k;
	}
}

DWORD GetSwapMonFlag(DWORD Addr)
{
TMonSwapFlag Flag;
	
	if(!safeEEPRomRead((WORD)Addr,sizeof(TMonSwapFlag), &Flag))
	{//清除标志
//		Trace("safeEEPRomRead(GetSwapMonFlag)->err");

		SetSwapFlag(Addr, 0);
		return 0;
	}
	return Flag.Flag;
}

BOOL SetSwapFlag(DWORD Addr, DWORD Flag)
{
TMonSwapFlag SwapFlag;

	SwapFlag.Flag = Flag;
	MakeCrcCheck((BYTE*)&SwapFlag.Flag,sizeof(DWORD),(BYTE*)&SwapFlag.CheckSum);
	safeEEPRomWrite((WORD)Addr,sizeof(TMonSwapFlag),(BYTE *)&SwapFlag);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : safeEEPRomWrite
//	函数功能 : 写参数、数据存贮区
//	处理过程 : 
//	备    注 : 带校验写入
//	作    者 : 蒋剑跃
//	时    间 : 2009年4月5日
//	返 回 值 : BOOL
//	参数说明 : WORD wAddr,
//				 WORD wLen,
//				 void * pBuf
///////////////////////////////////////////////////////////////
BOOL safeEEPRomWrite(WORD wAddr, WORD wLen, void * pBuf)
{
TMeterData *pData=pMeterData;

	if( (wAddr+wLen) > SS_END_ADDR )
	{//保护
		return FALSE;
	}
	//写入影子区
	pData->FRamShadow.Addr	= wAddr;
	pData->FRamShadow.Size	= wLen;
	memcpy(pData->FRamShadow.Buf,pBuf,wLen);
	MakeCrcCheck((BYTE*)&pData->FRamShadow,(WORD)(sizeof(TFRamShadow)-4),(BYTE*)&pData->FRamShadow.CheckSum);
	eepromWrite(FRAM_SHADOW_ADDR, (BYTE *)&pData->FRamShadow, sizeof(TFRamShadow));
	
	wAddr += METER_MEM_ADDR;
	//写数据区
	eepromWrite(wAddr, (BYTE *)pBuf, wLen);
	//指向备份区
	wAddr += (SS_END_ADDR-SS_PARA_ADDR);
	eepromWrite(wAddr, (BYTE *)pBuf, wLen);
	pData->FRamShadow.Addr	= 0xFFFFFFFF;
	pData->FRamShadow.Size	= 0;
	eepromWrite(FRAM_SHADOW_ADDR, (BYTE *)&pData->FRamShadow,12);
	return TRUE;
}

BOOL safeEEPRomRead(WORD wAddr, WORD wLen, void * pBuf)
{//读安全空间
BYTE byTest=0;

	wAddr += METER_MEM_ADDR;
	if(eepromRead(wAddr, wLen, (BYTE *)pBuf))
	{
		if(CheckData(pBuf,wLen))
			;//return TRUE;
		else
			byTest |= BIT0;
	}
	//读备份区
	wAddr += (SS_END_ADDR-SS_PARA_ADDR);
	if(eepromRead(wAddr, wLen, (BYTE *)pBuf))
	{
		if(CheckData(pBuf,wLen))
			;//return TRUE;
		else
			byTest |= BIT1;
	}
	if(byTest==0)
		return TRUE;
//	Trace("Err-safeEEPRomRead: Add[0x%x],Flag[0x%x]",wAddr-METER_MEM_ADDR-(SS_END_ADDR-SS_PARA_ADDR),byTest);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckData
//	函数功能 : 检查数据是否符合校验
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2009年4月5日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pBuf,
//				WORD wLen
///////////////////////////////////////////////////////////////
BOOL CheckData(BYTE *pBuf,WORD wLen)
{
WORD wCRCCheck,wCRCCheck2,wOffset=wLen-4;

	if(wLen <= 4)
		return FALSE;
	wCRCCheck	= Crc16(0x6203,pBuf, wOffset);
	wCRCCheck2	= MW(pBuf[wOffset+1],pBuf[wOffset]);
	if(wCRCCheck2 != wCRCCheck)
		return FALSE;
	wCRCCheck2	= MW(pBuf[wOffset+3],pBuf[wOffset+2]);
	return (wCRCCheck2 == wCRCCheck);
}

void MakeCrcCheck(BYTE *pBuf,WORD wLen,BYTE *pOutBuf)
{
WORD wCRCCheck;

	wCRCCheck	= Crc16(0x6203,pBuf, wLen);
	pOutBuf[0]	= LOBYTE(wCRCCheck);
	pOutBuf[1]	= HIBYTE(wCRCCheck);
	pOutBuf[2]	= LOBYTE(wCRCCheck);
	pOutBuf[3]	= HIBYTE(wCRCCheck);
}

DWORD Abs(long Value)
{
	if( Value < 0 )
		return (Value *(-1));
	return Value;
}

void FreshJCData(WORD wMPNo)
{
TMeterData *pData=pMeterData;
TXL XL;
WORD i,j;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return;
	for(i=0; i<40; i++)
		mpWriteCI(wMPNo,i,pData->EnergyAccu[0][i%5].Data[i/5]*10);
	for(j=1; j<MAX_ENERGY_PHASE; j++)
	{//分相电能（只写总）
		for(i=0;i<8;i++)
			mpWriteCI(wMPNo,40+i*3+(j-1),pData->EnergyAccu[j][0].Data[i]*10);
	}
	for(i=0; i<20; i++)
	{
		XL.dwValue	= pData->XL[i%5].Data[i/5];
		Sec2Time(pData->XL[i%5].Data[i/5+8],&XL.Time);
		mpWriteXL(wMPNo,i,&XL);
	}
}

BYTE ReadMetPara(BYTE byNo)
{
TMeterPara *pPara=&MeterPara;

	switch(byNo)
	{
	case 0:	return pPara->FSubPara12.EnergyFloat;
	case 1:	return pPara->FSubPara12.DemandFloat;
	case 2:	return pPara->FSubPara12.LcdSwitchTime;
	case 3:	return pPara->FSubPara12.MeterSwitchHour;
	case 4:	return pPara->FSubPara12.MeterSwitchDay;
	case 5:	return RamDBase.FlagByte.MeterStatus;
	default:return 0;
	}
}

#endif
