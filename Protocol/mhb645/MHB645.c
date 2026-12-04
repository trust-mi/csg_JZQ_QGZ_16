#include "user.h"
#if (MD_MHB645==YES)
#include "MHB645.h"
extern BOOL TimeEnable(void);
void Tx_SynHB645Time(void);
static BOOL MeterSet_Tx(void);
static void SetAlmStatus( BYTE byStat1, BYTE byStat2 );
static void SaveAutoDay( BYTE byAutoDay );
///////////////////////////////////////////////////////////////
//	函 数 名 : TK_HBM645
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_HBM645(void)
{
	StdTaskEntry(Init, sizeof(TMHB645));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 初始化规约
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init  (void)
{
TGyCfg *pGyCfg=GetGyCfg();

	pGyCfg->wGyMode			= MGYM_MASTER;
	pGyCfg->wMinDevNum		= 1;
	pGyCfg->wRxdBufSize		= MAX_RX645FM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TX645FM_SIZE;
	pGyCfg->wTxdIdleTime	= 100;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 300;	//字符最大间隔 
	pGyCfg->wRxDelayMax		= 1500; //对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;
	
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)Search645Frame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);

	return TRUE;
}



///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
TMHB645 *p=(TMHB645 *)GethApp();
WORD wID = GetDriveID();	

	//设置电表
	if(MeterSet_Tx())
		return;

	if (26==wID)
	{//鄂网电子式
		if(SwitchToSFlag(MSF_DDZ,MTP_CI))
		{//不含分相数据
			p->m_byXLFlag = 0;
			Tx_Fm645(REQ_DD10);
			return ;
		}

		if(SwitchToSFlag(MSF_DDF,MTP_CI))
		{//含分相数据
			Tx_Fm645(REQ_DD11);
			return ;
		}
	}
	else
	{
		//检查正向数据是否结束
		if(SwitchToSFlag(MSF_DDZ,MTP_CI))
		{//正向数据
			p->m_byXLFlag = 0;
			Tx_Fm645(REQ_DDZ);
			return ;
		}

		//检查反向数据是否结束
		if(SwitchToSFlag(MSF_DDF,MTP_CI))
		{//反向数据
			Tx_Fm645(REQ_DDF);
			return ;
		}

		//检查当前实时数据是否结束
		if(SwitchToSFlag(MSF_SS,MTP_AI))
		{//当前实时数据
			Tx_Fm645(REQ_SS);
			return ;
		}

//		//检查合格率数据是否结束
//		if(SwitchToSFlag(MSF_HG,MTP_HG))
//		{//当前实时数据
//			Tx_Fm645(REQ_HG);
//			return ;
//		}
	}

	//重新初始化标志位
	SetAllSFlag(MSF_DDZ,MTP_CI);
	SetAllSFlag(MSF_DDF,MTP_CI);
	SetAllSFlag(MSF_SS,MTP_AI);
}

/**************************************************************
 *	函 数 名 : MeterSet_Tx
 *	函数功能 : 设置电表
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : BOOL
 *	参数说明 : void
**************************************************************/
BOOL MeterSet_Tx(void)
{
TTime Time;
BYTE Buf[8];
DWORD dwAddr;
WORD wExAddr;
WORD wJSdata[2];
DWORD dwTmp;

	//设置表地址
	if(GetAddrSetInfo(&dwAddr,&wExAddr))
	{
		Buf[0]	= LLBYTE(dwAddr);	
		Buf[1]	= LHBYTE(dwAddr);
		Buf[2]	= HLBYTE(dwAddr);
		Buf[3]	= HHBYTE(dwAddr);
		Buf[4]	= LOBYTE(wExAddr);
		Buf[5]	= HIBYTE(wExAddr);
		DisRetry();
		Tx_645Broadcast(BROADCAST_SETADDR,Buf,6);
		return TRUE;
	}
	//系统对钟
	if(TimeEnable()) 
	{
#if(MD_CSG2015)//主站校时（当前模式只支持广播校时，所以无所谓测量点号,应该有???????，不对应测量点所在端口）
		dwTmp = indw(MREG_Y2KSECS);
		sys_CSGJSCfgRead(wJSdata);
		if(wJSdata[1] & BIT15)
			dwTmp -= (wJSdata[1]&0x7FFF);
		else
			dwTmp += (wJSdata[1]&0x7FFF);
		Sec2Time(dwTmp,&Time);
#else
		if(GetTime(&Time))
#endif
		{
			Buf[0]	= Time.Sec;
			Buf[1]	= Time.Min;
			Buf[2]	= Time.Hour;
			Buf[3]	= Time.Day;
			Buf[4]	= Time.Mon;
			Buf[5]	= (BYTE)(Time.wYear%100);			
			DisRetry();
			Tx_645Broadcast(BROADCAST_TIME,Buf,6);
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void  RxMonitor(void)
{
//TMHB645 *p=(TMHB645 *)GethApp();
WORD wDataType;
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();

	//无所请求的数据
	if(pRxFm->byCtrl&NODATA)
		return;
	
	//恢复数据类型
	wDataType = WX86(pRxFm->wDI);
	wDataType -= 0x3333;
	
//	Trace("wDataType %04X",wDataType);
	switch(wDataType)
	{
	case REQ_DDZ:		Rx_DDZ();  return;//正向数据
	case REQ_DDF:		Rx_DDF();  return;//反向数据
	case REQ_SS:		Rx_SS();   return;//实时数据
//	case REQ_HG:		Rx_HG();   return;//合格率数据
	case REQ_DD10:		Rx_DD10();  return;//电子式电能表10号数据包
	case REQ_DD11:		Rx_DD11();  return;//电子式电能表11号数据包
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DD10
//	函数功能 : 电子式电能表10号数据包接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年3月9日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void Rx_DD10()
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
TMHB645 *p=(TMHB645 *)GethApp();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwDDValue;

	//电表时间
	p->Time.Sec	= Bcd2Bin(DisCard33(pBuf[0]));
	p->Time.Min	= Bcd2Bin(DisCard33(pBuf[1]));
	p->Time.Hour= Bcd2Bin(DisCard33(pBuf[2]));
	p->Time.Day	= Bcd2Bin(DisCard33(pBuf[3]));	
	p->Time.Mon	= Bcd2Bin(DisCard33(pBuf[4])&0x1F);	
	p->Time.wYear	= 2000+Bcd2Bin(DisCard33(pBuf[5]));
	if(TimeIsValid(&p->Time))
	{
		dwDDValue	= Time2Sec(&p->Time);
		WriteOther(6,dwDDValue);
	}

	//上月电量数据
	dwDDValue = GetRxValue(&pBuf[6], 4, FALSE);
	WriteMonDD(0,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[10], 4, FALSE);
	WriteMonDD(10,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[14], 4, FALSE);
	WriteMonDD(20,dwDDValue*10);
	//保存当前电度
	dwDDValue = GetRxValue(&pBuf[18], 4, FALSE);
	WriteDD(0,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[22], 4, FALSE);
	WriteDD(10,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[26], 4, FALSE);
	WriteDD(20,dwDDValue*10);


	//告警状态
	SetAlmStatus(pBuf[42],pBuf[43]);
	//抄表日
	SaveAutoDay( Bcd2Bin(DisCard33(pBuf[46])) );

}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DD11
//	函数功能 : 电子式电能表11号数据包接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年3月9日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void Rx_DD11()
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
TMHB645 *p=(TMHB645 *)GethApp();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwDDValue;

	//电表时间
	p->Time.Sec	= Bcd2Bin(DisCard33(pBuf[0]));
	p->Time.Min	= Bcd2Bin(DisCard33(pBuf[1]));
	p->Time.Hour= Bcd2Bin(DisCard33(pBuf[2]));
	p->Time.Day	= Bcd2Bin(DisCard33(pBuf[3]));	
	p->Time.Mon	= Bcd2Bin(DisCard33(pBuf[4])&0x1F);	
	p->Time.wYear	= 2000+Bcd2Bin(DisCard33(pBuf[5]));
	if(TimeIsValid(&p->Time))
	{
		dwDDValue	= Time2Sec(&p->Time);
		WriteOther(6,dwDDValue);
	}

	//月电量数据
	dwDDValue = GetRxValue(&pBuf[6], 4, FALSE);
	WriteMonDD(0,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[10], 4, FALSE);
	WriteMonDD(10,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[14], 4, FALSE);
	WriteMonDD(20,dwDDValue*10);

	//保存当前电度
	dwDDValue = GetRxValue(&pBuf[18], 4, FALSE);
	WriteDD(0,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[22], 4, FALSE);
	WriteDD(10,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[26], 4, FALSE);
	WriteDD(20,dwDDValue*10);


	//告警状态
	SetAlmStatus(pBuf[54],pBuf[44]);
	//抄表日
	SaveAutoDay( Bcd2Bin(DisCard33(pBuf[58])) );
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DDZ
//	函数功能 : 正向数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void Rx_DDZ()
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
TMHB645 *p=(TMHB645 *)GethApp();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwDDValue, dwTotal;
TXL XL;

	//电表时间
	p->Time.Sec	= Bcd2Bin(DisCard33(pBuf[0]));
	p->Time.Min	= Bcd2Bin(DisCard33(pBuf[1]));
	p->Time.Hour= Bcd2Bin(DisCard33(pBuf[2]));
	p->Time.Day	= Bcd2Bin(DisCard33(pBuf[3]));	
	p->Time.Mon	= Bcd2Bin(DisCard33(pBuf[4])&0x1F);	
	p->Time.wYear	= 2000+Bcd2Bin(DisCard33(pBuf[5]));
	if(TimeIsValid(&p->Time))
	{
		dwDDValue	= Time2Sec(&p->Time);
		WriteOther(6,dwDDValue);
	}
	

	//上月正向需量总
	XL.dwValue = GetRxValue(&pBuf[6], 3, FALSE);//0.1W
	GetTime(&XL.Time);
	XL.Time.wMSec = 0;
	XL.Time.Sec = 0;
	XL.Time.Min = Bcd2Bin(DisCard33(pBuf[9]));
	XL.Time.Hour = Bcd2Bin(DisCard33(pBuf[10]));
	XL.Time.Day = Bcd2Bin(DisCard33(pBuf[11]));
	WriteMonXL(0,&XL);
	
	//上月电量数据
	dwTotal = 0;
	dwDDValue = GetRxValue(&pBuf[18], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(1,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[22], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(2,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[26], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(3,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[30], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(4,dwDDValue*10);

	WriteMonDD(0,dwTotal*10);

	dwDDValue = GetRxValue(&pBuf[34], 4, FALSE);
	WriteMonDD(10,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[38], 4, FALSE);
	WriteMonDD(20,dwDDValue*10);

	p->m_byXLFlag = 1;
	//本月正向需量总
	XL.dwValue = GetRxValue(&pBuf[42], 3, FALSE);
	GetTime(&XL.Time);
	XL.Time.wMSec = 0;
	XL.Time.Sec = 0;
	XL.Time.Min = Bcd2Bin(DisCard33(pBuf[45]));
	XL.Time.Hour = Bcd2Bin(DisCard33(pBuf[46]));
	XL.Time.Day = Bcd2Bin(DisCard33(pBuf[47]));

	WriteXL(0,&XL);
	
	///保存当前电度
	dwTotal = 0;
	dwDDValue = GetRxValue(&pBuf[54], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(1,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[58], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(2,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[62], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(3,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[66], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(4,dwDDValue*10);

	WriteDD(0, dwTotal*10);

	dwDDValue = GetRxValue(&pBuf[70], 4, FALSE);
	WriteDD(10,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[74], 4, FALSE);
	WriteDD(20,dwDDValue*10);

	//告警状态
	SetAlmStatus(pBuf[78],pBuf[79]);
	//抄表日
	SaveAutoDay( Bcd2Bin(DisCard33(pBuf[82])) );

}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DDF
//	函数功能 : 反向数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void Rx_DDF()
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwDDValue, dwTotal;
TXL XL;
	
	//正向处理电表时间，反向不再处理
	//上月反向需量总
	XL.dwValue = GetRxValue(&pBuf[6], 3, FALSE);//0.1W
	GetTime(&XL.Time);
	XL.Time.wMSec = 0;
	XL.Time.Sec = 0;
	XL.Time.Min = Bcd2Bin(DisCard33(pBuf[9]));
	XL.Time.Hour = Bcd2Bin(DisCard33(pBuf[10]));
	XL.Time.Day = Bcd2Bin(DisCard33(pBuf[11]));
	WriteMonXL(5,&XL);

	//上月电量数据
	dwTotal = 0;
	dwDDValue = GetRxValue(&pBuf[18], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(6,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[22], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(7,dwDDValue*10);
	
	dwDDValue = GetRxValue(&pBuf[26], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(8,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[30], 4, FALSE);
	dwTotal += dwDDValue;
	WriteMonDD(9,dwDDValue*10);

	WriteMonDD(5,dwTotal*10);


	dwDDValue = GetRxValue(&pBuf[34], 4, FALSE);
	WriteMonDD(15,dwDDValue*10);

	dwDDValue = GetRxValue(&pBuf[38], 4, FALSE);
	WriteMonDD(30,dwDDValue*10);

	//本月反向需量总
	XL.dwValue = GetRxValue(&pBuf[42], 3, FALSE);
	GetTime(&XL.Time);
	XL.Time.wMSec = 0;
	XL.Time.Sec = 0;
	XL.Time.Min = Bcd2Bin(DisCard33(pBuf[45]));
	XL.Time.Hour = Bcd2Bin(DisCard33(pBuf[46]));
	XL.Time.Day = Bcd2Bin(DisCard33(pBuf[47]));

	WriteXL(5,&XL);
	
	///保存当前电度
	dwTotal = 0;
	dwDDValue = GetRxValue(&pBuf[54], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(6,dwDDValue*10);
	dwDDValue = GetRxValue(&pBuf[58], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(7,dwDDValue*10);
	dwDDValue = GetRxValue(&pBuf[62], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(8,dwDDValue*10);
	dwDDValue = GetRxValue(&pBuf[66], 4, FALSE);
	dwTotal += dwDDValue;
	WriteDD(9,dwDDValue*10);
	WriteDD(5, dwTotal*10);
	dwDDValue = GetRxValue(&pBuf[70], 4, FALSE);
	WriteDD(15,dwDDValue*10);
	dwDDValue = GetRxValue(&pBuf[74], 4, FALSE);
	WriteDD(30,dwDDValue*10);

	//抄表日在正向中处理
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_SS
//	函数功能 : 实时数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void Rx_SS()
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwDDValue;

	dwDDValue = GetRxValue(&pBuf[3], 3, TRUE);//0.1w
	WriteYC(6,dwDDValue); //有功功率
	dwDDValue = GetRxValue(&pBuf[6], 3, TRUE);
	WriteYC(10,dwDDValue); //无功功率
	dwDDValue = GetRxValue(&pBuf[9], 2, FALSE);//0.1v
	WriteYC(0,dwDDValue*10);  //A相电压
	dwDDValue = GetRxValue(&pBuf[11], 2, FALSE);
	WriteYC(1,dwDDValue*10);  //B相电压
	dwDDValue = GetRxValue(&pBuf[13], 2, FALSE);
	WriteYC(2,dwDDValue*10);  //C相电压
	dwDDValue = GetRxValue(&pBuf[15], 2, TRUE);//0.01A
	WriteYC(3,dwDDValue*10);  //A相电流
	dwDDValue = GetRxValue(&pBuf[17], 2, TRUE);
	WriteYC(4,dwDDValue*10);  //B相电流
	dwDDValue = GetRxValue(&pBuf[19], 2, TRUE);
	WriteYC(5,dwDDValue*10);  //C相电流
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_HG
//	函数功能 : 实时数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
//void Rx_HG()
//{
//T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
//BYTE *pBuf=(BYTE*)(pRxFm+1);
//THg   tHG;
//
//	tHG.VHg[0].wUpRunTM   = (WORD)GetRxValue(&pBuf[4], 3, FALSE);
//	tHG.VHg[0].wDownRunTM = (WORD)GetRxValue(&pBuf[7], 3, FALSE);
//	tHG.VHg[0].wRunTM     = (WORD)GetRxValue(&pBuf[10], 3, FALSE);
//	tHG.VHg[0].wMax       = (WORD)GetRxValue(&pBuf[13], 3, FALSE);
//	tHG.VHg[0].MaxTime.Min  = Bcd2Bin(DisCard33(pBuf[15]));
//	tHG.VHg[0].MaxTime.Hour = Bcd2Bin(DisCard33(pBuf[16]));
//	tHG.VHg[0].MaxTime.Day  = Bcd2Bin(DisCard33(pBuf[17]));
//	tHG.VHg[0].wMin         = (WORD)GetRxValue(&pBuf[18], 3, FALSE);
//	tHG.VHg[0].MinTime.Min  = Bcd2Bin(DisCard33(pBuf[20]));
//	tHG.VHg[0].MinTime.Hour = Bcd2Bin(DisCard33(pBuf[21]));
//	tHG.VHg[0].MinTime.Day  = Bcd2Bin(DisCard33(pBuf[22]));
//	WriteHg(2,&tHG);
//
//	tHG.VHg[0].wUpRunTM   = (WORD)GetRxValue(&pBuf[23], 3, FALSE);
//	tHG.VHg[0].wDownRunTM = (WORD)GetRxValue(&pBuf[26], 3, FALSE);
//	tHG.VHg[0].wRunTM     = (WORD)GetRxValue(&pBuf[29], 3, FALSE);
//	tHG.VHg[0].wMax       = (WORD)GetRxValue(&pBuf[32], 3, FALSE);
//	tHG.VHg[0].MaxTime.Min  = Bcd2Bin(DisCard33(pBuf[34]));
//	tHG.VHg[0].MaxTime.Hour = Bcd2Bin(DisCard33(pBuf[35]));
//	tHG.VHg[0].MaxTime.Day  = Bcd2Bin(DisCard33(pBuf[36]));
//	tHG.VHg[0].wMin         = (WORD)GetRxValue(&pBuf[37], 3, FALSE);
//	tHG.VHg[0].MinTime.Min  = Bcd2Bin(DisCard33(pBuf[39]));
//	tHG.VHg[0].MinTime.Hour = Bcd2Bin(DisCard33(pBuf[40]));
//	tHG.VHg[0].MinTime.Day  = Bcd2Bin(DisCard33(pBuf[41]));
//	WriteHg(1,&tHG);
//}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetRxValue
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年6月9日
//	返 回 值 : DWORD
//	参数说明 : BYTE* pBuf,
//			   BYTE byLen
//			   BOOL bSigned - 是否带符号(最高位)，带符号位将符号去掉，返回没有符号
///////////////////////////////////////////////////////////////
DWORD GetRxValue(BYTE* pBuf, BYTE byLen, BOOL bSigned)
{
BYTE byNo;
BYTE byBuf[4]={0,0,0,0};
DWORD dwDDValue=0;

	if(byLen > 4)
		return 0;
	if (byLen==0)
		return 0;
	//还原原始表码
	for(byNo=0; byNo<byLen-1; byNo++)
	{
		byBuf[byNo] = pBuf[byNo] - 0x33;
	}
	if (bSigned)
	{
		byBuf[byLen-1] = (pBuf[byLen-1]-0x33)&0x7F;
	}
	else
	{
		byBuf[byLen-1] = pBuf[byLen-1]-0x33;
	}
	//将BCD转化为二进制
	dwDDValue = MDW(byBuf[3],byBuf[2],byBuf[1],byBuf[0]);
	dwDDValue = DWBcd2Bin(dwDDValue);

	return dwDDValue;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DisCard33
//	函数功能 : 去除33
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : BYTE
//	参数说明 : BYTE byData
///////////////////////////////////////////////////////////////
BYTE DisCard33(BYTE byData)
{
BYTE byRc=0;
	
	byRc = byData-0x33;
	return byRc;
}

//抄表日 byAutoDay-日期(BIN)
void SaveAutoDay( BYTE byAutoDay )
{
WORD wTmp,wYear, wAutoDay = (byAutoDay<<8);//只有日期没有时间
DWORD dwTmp,dwTmp2,Flag[5];
TMHB645 *p=(TMHB645 *)GethApp();
BYTE byMon;
TTime Time, MonTime;		//上月自动抄表时间

	WriteMeterCfg(0,wAutoDay);
	
	dwTmp	= wAutoDay<<16;
	dwTmp2	= MDW(p->Time.Day,p->Time.Hour,p->Time.Min,p->Time.Sec);

	wYear	= p->Time.wYear;
	if(dwTmp2 < dwTmp)
	{
		byMon	= p->Time.Mon-1;
		if(byMon == 0)
		{
			wYear--;
			byMon	= 12;
		}	
	}
	else
		byMon	= p->Time.Mon;

	MonTime.wYear= wYear;
	MonTime.Mon	= byMon;
	MonTime.Day	= byAutoDay;
	MonTime.Hour	= 0;
	MonTime.Min	= 0;
	MonTime.Sec	= 0;

	//设置冻结数据标识
	if(GetMetMonInfo(&Time,Flag))
	{
		wTmp	= MW(Time.Day,Time.Hour);
		if((Time.wYear != wYear) || (Time.Mon != byMon) || (wTmp != wAutoDay))
		{//时间发生变更
			memset(Flag,0,sizeof(DWORD)*5);
			WriteMetMonInfo(Time2Min(&MonTime));
		}
	}
}
//告警状态
//byStat1 - BIT0:1-A/AB相失压；BIT1:1-B相失压;BIT2:1-C/CB相失压
//byStat2 - BIT0:1-逆相序报警；BIT1:1-电池失压;BIT2:1-电池使用超时
void SetAlmStatus( BYTE byStat1, BYTE byStat2 )
{
//BYTE byMpNo = GetMP();
//static WORD 	
}
#endif
