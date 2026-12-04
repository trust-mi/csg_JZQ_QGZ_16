///////////////////////////////////////////////////////////////
//	文 件 名 :meterEnergy.c
//	文件功能 :电表计量功能处理
//	作    者 : jjy
//	创建时间 : 2009年4月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 :2015年9月29日 zd 修改交采组合有功、无功I、无功II计算，按照设定的参数计算 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MDB_METER)
#include "meter.h"
DWORD GetQuadrantNow(void);
static void CalcRActiveEnergy(BYTE byNo,TDDDBase * pDBase);
static void CalcAActiveEnergy(BYTE byNo,DWORD *pData,TDDDBase * pDBase);
static BYTE GetActiveAccuMode(BYTE byNo);
//static DWORD dwEnergyCount=0;

///////////////////////////////////////////////////////////////
//	函 数 名 : energyDaemon2
//	函数功能 : 电能计算
//	处理过程 : 
//	备    注 : (5秒调用1次)
//	作    者 : 蒋剑跃
//	时    间 : 2009年4月5日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void energyDaemon2(void)
{
#if(!MOS_MSVC)
TMeterData *pData=pMeterData;
TSysCfg *pSysCfg=&gSysCfg;
DWORD i, j, k,RatioNow;
WORD wAddr;
BYTE byMode;
TDDDBase TempDBase[MAX_ENERGY_PHASE];
BOOL IsSwap[MAX_ENERGY_PHASE];
WORD wMPNo;
DWORD dwZHdata[MAX_RATIO+1] = {0};

	memset(&TempDBase[0], 0, sizeof(TDDDBase)*MAX_ENERGY_PHASE);
	for(j=0; j<MAX_ENERGY_PHASE; j++)
	{
		IsSwap[j] = FALSE;//是否处理转存
		for(i=0; i<8; i++)
		{//处理所有电能
			if( pData->RemainDBase[j].Data[i] < DD1_PULSE_NUM )
			{//小于0.01千瓦时
				continue;
			}
			//大于0.01千瓦时，需要转存
			//..zsm151208	TempDBase[j].Data[i] ++;
			TempDBase[j].Data[i] += pData->RemainDBase[j].Data[i]/DD1_PULSE_NUM;
			pData->RemainDBase[j].Data[i] %= DD1_PULSE_NUM;
			IsSwap[j] = TRUE;
		}
	}
	//当前费率，从1开始
	RatioNow	= GetRatioNow();
	wMPNo		= GetJCMPNo();
	for(j=0; j<MAX_ENERGY_PHASE; j++)
	{
		wAddr = SS_ENERGY_ADDR+ENERGY_ACCU_ADDR + j * sizeof(TDDDBase);
		MakeCrcCheck((BYTE*)pData->RemainDBase[j].Data,sizeof(TDDDBase)-4,(BYTE*)&pData->RemainDBase[j].CheckSum);
		safeEEPRomWrite(wAddr, sizeof(TDDDBase), (BYTE *)&pData->RemainDBase[j]);
		if(!IsSwap[j])
		{
			if(wMPNo != 0xFFFF)			
			{
				for(i=1;i<=3;i++)
				{
					if((i==2)||(i==3))
					{//组合无功计算
						CalcRActiveEnergy((BYTE)(i-1),&pData->EnergyAccu[j][0]);
						for(k=1;k<=MAX_RATIO;k++)
							CalcRActiveEnergy((BYTE)(i-1),&pData->EnergyAccu[j][k]);

					}
					else if((i==1)&&(j==0))
					{//组合有功计算
						pData->EnergyAccu[j][0].Data[i]			+= TempDBase[j].Data[i];
						pData->EnergyAccu[j][RatioNow].Data[i]	+= TempDBase[j].Data[i];
						CalcAActiveEnergy((BYTE)(i-1),&dwZHdata[0],&pData->EnergyAccu[j][0]);
						for(k=1;k<=MAX_RATIO;k++)
							CalcAActiveEnergy((BYTE)(i-1),&dwZHdata[k],&pData->EnergyAccu[j][k]);
					}
				}
				for(i=0; i<8; i++)
				{
					if(j == 0)
					{//J=0总写
						mpWriteCI(wMPNo,i*5,pData->EnergyAccu[j][0].Data[i]*10);
						//.mpWriteCI(wMPNo,i*5+RatioNow,pData->EnergyAccu[j][RatioNow].Data[i]*10);
						mpWriteCI(wMPNo,i*5+1,pData->EnergyAccu[j][1].Data[i]*10);
						mpWriteCI(wMPNo,i*5+2,pData->EnergyAccu[j][2].Data[i]*10);
						mpWriteCI(wMPNo,i*5+3,pData->EnergyAccu[j][3].Data[i]*10);
						mpWriteCI(wMPNo,i*5+4,pData->EnergyAccu[j][4].Data[i]*10);
						if(i==1)
						{//写完正有和反有之后在写组合有功
							for(k=0;k<5;k++)
								mpWriteCI(wMPNo,55+k,dwZHdata[k]*10);
						}
					}
					else if(i<4)
					{//分相电能（只写总）
						mpWriteCI(wMPNo,40+i*3+(j-1),pData->EnergyAccu[j][0].Data[i]*10);
					}
				}
			}
			continue;
		}
		//处理所有电能
		/* 电度序号0~4正有、5~9反有、10~14正无、15~19反无
			20~39 1~4象限无功、40~42A~C相正有、43~45A~C反有、46~48A~C相正无、49~51A~C反无	
			、52铜损、53铁损\54-剩余电度 55-59组合有功 */
		for(i=0; i<8; i++)
		{
			if((i==2)||(i==3))
			{
				CalcRActiveEnergy((BYTE)(i-1),&pData->EnergyAccu[j][0]);
				for(k=1;k<=MAX_RATIO;k++)
					CalcRActiveEnergy((BYTE)(i-1),&pData->EnergyAccu[j][k]);

			}
			else if((i==1)&&(j==0))
			{
				pData->EnergyAccu[j][0].Data[i]			+= TempDBase[j].Data[i];
				pData->EnergyAccu[j][RatioNow].Data[i]	+= TempDBase[j].Data[i];
				CalcAActiveEnergy((BYTE)(i-1),&dwZHdata[0],&pData->EnergyAccu[j][0]);
				for(k=1;k<=MAX_RATIO;k++)
					CalcAActiveEnergy((BYTE)(i-1),&dwZHdata[k],&pData->EnergyAccu[j][k]);
			}
			else		
			{	
				pData->EnergyAccu[j][0].Data[i]			+= TempDBase[j].Data[i];
				pData->EnergyAccu[j][RatioNow].Data[i]	+= TempDBase[j].Data[i];
			}
			if(wMPNo != 0xFFFF)
			{
				if(j == 0)
				{
					mpWriteCI(wMPNo,i*5,pData->EnergyAccu[j][0].Data[i]*10);
					//.mpWriteCI(wMPNo,i*5+RatioNow,pData->EnergyAccu[j][RatioNow].Data[i]*10);
					mpWriteCI(wMPNo,i*5+1,pData->EnergyAccu[j][1].Data[i]*10);
					mpWriteCI(wMPNo,i*5+2,pData->EnergyAccu[j][2].Data[i]*10);
					mpWriteCI(wMPNo,i*5+3,pData->EnergyAccu[j][3].Data[i]*10);
					mpWriteCI(wMPNo,i*5+4,pData->EnergyAccu[j][4].Data[i]*10);
					if(i==1)
					{
						for(k=0;k<5;k++)
							mpWriteCI(wMPNo,55+k,dwZHdata[k]*10);
					}
				}
				else if(i<4)
				{//分相电能（只写总）
					mpWriteCI(wMPNo,40+i*3+(j-1),pData->EnergyAccu[j][0].Data[i]*10);
				}
			}
		}
		//处理根据无功设置处理四象限
	//	CalcRActiveEnergy(&pData->EnergyAccu[j][0]);
	//	CalcRActiveEnergy(&pData->EnergyAccu[j][RatioNow]);
		MakeCrcCheck((BYTE*)pData->EnergyAccu[j][0].Data,sizeof(TDDDBase)-4,(BYTE*)&pData->EnergyAccu[j][0].CheckSum);
		MakeCrcCheck((BYTE*)pData->EnergyAccu[j][RatioNow].Data,sizeof(TDDDBase)-4,(BYTE*)&pData->EnergyAccu[j][RatioNow].CheckSum);
		//写入总电能
		wAddr = SS_ENERGY_ADDR+ENERGY_NOW_ADDR + j*(MAX_RATIO+1)*sizeof(TDDDBase);
		safeEEPRomWrite(wAddr, sizeof(TDDDBase), (BYTE *)&pData->EnergyAccu[j][0] );
		//写入费率电能
		wAddr = SS_ENERGY_ADDR+ENERGY_NOW_ADDR+RatioNow*sizeof(TDDDBase) + j * (MAX_RATIO+1) * sizeof(TDDDBase);
		safeEEPRomWrite( wAddr, sizeof(TDDDBase), (BYTE *)&pData->EnergyAccu[j][RatioNow] );
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : EnergySwapMon
//	函数功能 : 电量月转存
//	处理过程 : 
//	备    注 : 
//	作    者 : lzj
//	时    间 : 2009年4月7日
//	返 回 值 : void
//	参数说明 : DWORD MonPoint
///////////////////////////////////////////////////////////////
void EnergySwapMon(DWORD MonPoint)
{
TMeterData *pData=pMeterData;
WORD i,j,k;
WORD wAddr;
	
	SetSwapFlag((SS_PARA_ADDR+PARA_ENERGY_MON_SWAP_FLAG), 0x33553355);	//设置标志
	for(j=0;j<MAX_ENERGY_PHASE;j++)
	{
		k		= j*(MAX_RATIO+1)*sizeof(TDDDBase);
		wAddr	= (SS_ENERGY_ADDR+ENERGY_NOW_ADDR)+k + (((MAX_RATIO+1)*sizeof(TDDDBase))*(MonPoint+1)*MAX_ENERGY_PHASE);
		for(i=0; i<(MAX_RATIO+1); (i++,wAddr+=sizeof(TDDDBase)))
		{//写入历史数据
			MakeCrcCheck((BYTE*)pData->EnergyAccu[j][i].Data,sizeof(TDDDBase)-4,(BYTE*)&pData->EnergyAccu[j][i].CheckSum);
			safeEEPRomWrite(wAddr,sizeof(TDDDBase),(BYTE*)&pData->EnergyAccu[j][i]);
			memcpy(&pData->HisEnergyAccu[MonPoint][j][i],&pData->EnergyAccu[j][i],sizeof(TDDDBase));
		}
	}
	//清除标志
	SetSwapFlag((SS_PARA_ADDR+PARA_ENERGY_MON_SWAP_FLAG), 0);
}

BOOL ClearEnergy(void)
{
TMeterData *pData=pMeterData;
DWORD dwClearLen=((DWORD)pData->XL-(DWORD)pData->RemainDBase);
TDDDBase TmpDbase;
WORD wAddr;
#if(MTP_JC == MJC_NULL)
	return FALSE;
#endif
	memset(&TmpDbase,0,sizeof(TDDDBase));
	MakeCrcCheck((BYTE*)TmpDbase.Data,sizeof(TDDDBase)-4,(BYTE*)&TmpDbase.CheckSum);
	memset(pData->RemainDBase,0,dwClearLen);
	//清除交采
	for(wAddr=(WORD)(SS_ENERGY_ADDR+ENERGY_ACCU_ADDR);wAddr<(SS_ENERGY_ADDR+ENERGY_END_ADDR);wAddr+=sizeof(TDDDBase))
	{
		safeEEPRomWrite(wAddr, sizeof(TDDDBase),(BYTE *)&TmpDbase);
	}
	FreshJCData(GetJCMPNo());
	SaveMeterData();
	return TRUE;
}

void CalcRActiveEnergy(BYTE byNo,TDDDBase * pDBase)
{//计算无功电能
long Temp=0, Temp1;
BYTE byMode,j;
	
	//得到无功计算方式
	byMode = GetActiveAccuMode(byNo);
	for(j=0; j<4; j++)
	{//四象限
		//此象限是否有效
		if(byMode&(0x03<<(j*2)))
		{
			Temp1 = pDBase->Data[4+j];
			if(byMode&(0x01<<(j*2)))
				Temp += Temp1;
			if(byMode&(0x02<<(j*2)))
				Temp -= Temp1;
		}
	}
	pDBase->Data[byNo+1] = Temp;
}

void CalcAActiveEnergy(BYTE byNo,DWORD *pData,TDDDBase * pDBase)
{//计算有功电能
long Temp=0, Temp1;
BYTE byMode,j;
	
	//得到有功计算方式
	byMode = GetActiveAccuMode(byNo);
	for(j=0; j<2; j++)
	{
		//此象限是否有效
		if(byMode&(0x03<<(j*2)))
		{
			Temp1 = pDBase->Data[j];
			if(byMode&(0x01<<(j*2)))
				Temp += Temp1;
			if(byMode&(0x02<<(j*2)))
				Temp -= Temp1;
		}
	}
	*pData = Temp;
}
/*
			D7			D6			D5			D4			D3				D2				D1				D0
组合有功	保留		保留		保留		保留		反有(0不减1加)	反有(0不加1加)	正有(0不减1减)	正有(0不加1加)
组合无功12	Ⅳ(0不减1减)Ⅳ(0不叫1加)Ⅲ(0不减1减)Ⅲ(0不叫1加)Ⅱ(0不减1减)	Ⅱ(0不叫1加)	Ⅰ(0不减1减)	Ⅰ(0不叫1加)
*/
BYTE GetActiveAccuMode(BYTE byNo)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byMode;

	byMode = (pSysCfg->dwMode_APQ>>(8*byNo))&(byNo==0?0x0F:0xFF);
	if(byMode == 0)
	{//缺省参数
		switch(byNo) 
		{
		case 0:	byMode = 0x05;break;//组合有功
		case 1:	byMode = 0x41;break;//组合无功1
		case 2:	byMode = 0x14;break;//组合无功2
		}
	}
	return byMode;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetQuadrantNow
//	函数功能 : 当前无功相限
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2009年4月5日
//	返 回 值 : DWORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD GetQuadrantNow(void)
{
DWORD Type=1;
	
	if((RamDBase.FlagByte.MeterStatus&0x30) == 0)			//有正，无正
		Type = 1;
	else if((RamDBase.FlagByte.MeterStatus&0x30) == 0x20)	
		Type = 4;
	else if((RamDBase.FlagByte.MeterStatus&0x30) == 0x30)	
		Type = 3;
	else
		Type = 2;
	return Type;
}
/*当前分相无功象限*/
DWORD GetQuadrantNowABC(BYTE byPhaseType)
{
	BYTE byPhaseTypeTmp;
	DWORD Type=1;

	byPhaseTypeTmp = byPhaseType-EQA;
	
	if(RamDBase.FlagByte.ExtSysStatus1 & (BIT0<<byPhaseTypeTmp))		//有功为负
	{
		if(RamDBase.FlagByte.ExtSysStatus1 & (BIT3<<byPhaseTypeTmp))		//无功为负	3象限
			Type = 3;
		else																//			2象限
			Type = 2;
	}
	else																//有功为正
	{
		if(RamDBase.FlagByte.ExtSysStatus1 & (BIT3<<byPhaseTypeTmp))		//无功为负	4象限
			Type = 4;
		else																//			1象限
			Type = 1;
	}
	return Type;
}

//读电能，包括有功、无功、视在等
//Type:		
//Type:		D15-D10：保留
//
//			D9-D8：
//			0：总电能
//			1：A相电能
//			2：B相电能
//			3：C相电能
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
//Energy：	电能，以千瓦时位单位，保留两位小数
//BCD方式读电能，首先要处理，缓冲第一字节为低位
BOOL DbReadEnergyBCD(WORD Type, WORD Ratio, WORD Mon, BYTE *Energy)
{
TMeterData *pData=pMeterData;
DWORD dwDD;
long Temp;
BYTE byPhaseType=(Type>>8)&0x03;

	if(byPhaseType>=MAX_ENERGY_PHASE)
	{
		memset(Energy,0,4);
		return FALSE;
	}

	if(Mon)
	{
		Mon--;
		Temp = (long)pData->MonthBase[0] - Mon;
		if( Temp < 0 )
		{
			Temp += MAX_MONTH;
		}
		dwDD	= pData->HisEnergyAccu[Temp][byPhaseType][Ratio].Data[Type&0xFF];
	}
	else
		dwDD	= pData->EnergyAccu[byPhaseType][Ratio].Data[Type&0xFF];

	dwDD	= DWBin2Bcd(dwDD);
	Energy[0]	= LLBYTE(dwDD);
	Energy[1]	= LHBYTE(dwDD);
	Energy[2]	= HLBYTE(dwDD);
	Energy[3]	= HHBYTE(dwDD);
	return TRUE;
}
#endif
