#include "user.h"
#if (MD_MYD645==YES)
#include "MBJ645Scode.h"
#include "MBJ645S.h"

void TK_MYD645(void)
{
	StdTaskEntry(Init, sizeof(TMBJ645S));
}

BOOL Init(void)
{
TGyCfg *pGyCfg=GetGyCfg();

	pGyCfg->wGyMode			= MGYM_MASTER;
	pGyCfg->wMinDevNum		= 1;
	pGyCfg->wRxdBufSize		= MAX_RX645FM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TX645FM_SIZE;
	pGyCfg->wTxdIdleTime	= 100;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 500;	//字符最大间隔 
	pGyCfg->wRxDelayMax		= 2000; //对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)Search645Frame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	
	MYD645_SetAllSFlag();
	return TRUE;
}

void TxMonitor(void)
{
	if(DD_Txd())
		return ;
	//检查瞬时量是否结束
	if(SS_Txd())
		return ;
	//检查需量是否结束
	if(XL_Txd())
		return ;
	if(SD_Txd())
		return;
 	MYD645_SetAllSFlag();
}

BOOL SD_Txd(void)
{
WORD wDrvID=GetDriveID();

	if(CheckClearFlag(MSFTMP_DXNUM))
	{//断相次数
		Tx_Fm645(REQ_DXNUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTMSUM))
	{//断相累计时间
		Tx_Fm645(REQ_DXTMSUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXETM))
	{//断相结束时间
		Tx_Fm645(REQ_DXETM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXSTM))
	{//断相起始时间
		Tx_Fm645(REQ_DXSTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXANUM))
	{//A断相次数
		Tx_Fm645(REQ_DXANUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTMASUM))
	{//A断相累计时间
		Tx_Fm645(REQ_DXATMSUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXAETM))
	{//A断相结束时间
		Tx_Fm645(REQ_DXAETM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXASTM))
	{//A断相起始时间
		Tx_Fm645(REQ_DXASTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXBNUM))
	{//B断相次数
		Tx_Fm645(REQ_DXBNUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTMBSUM))
	{//B断相累计时间
		Tx_Fm645(REQ_DXBTMSUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXBETM))
	{//B断相结束时间
		Tx_Fm645(REQ_DXBETM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXBSTM))
	{//B断相起始时间
		Tx_Fm645(REQ_DXBSTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCNUM))
	{//断相次数
		Tx_Fm645(REQ_DXCNUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTMCSUM))
	{//C断相累计时间
		Tx_Fm645(REQ_DXCTMSUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCETM))
	{//C断相结束时间
		Tx_Fm645(REQ_DXCETM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCSTM))
	{//C断相起始时间
		Tx_Fm645(REQ_DXCSTM);
		return TRUE;
	}
	if(wDrvID == DRV_BJ645S)
	{
		if(CheckClearFlag(MSFTMP_SYSTM1))
		{//失压起始项
			Tx_Fm645(REQ_SYSTM1);
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_SYETM1))
		{//失压结束项
			Tx_Fm645(REQ_SYETM1);
			return TRUE;
		}
	}
	if(SwitchToSFlag(MSF_DWSTS,MTP_AI))
	{//召唤状态字
		Tx_Fm645(REQ_DWSTATUS);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DD_Txd
//	函数功能 : 召唤电度
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL DD_Txd(void)
{
	if(CheckClearFlag(MSFTMP_AP1))
	{//正向有功费率1
		Tx_Fm645(REQ_AP1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AP2))
	{//正向有功费率2
		Tx_Fm645(REQ_AP2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AP3))
	{//正向有功费率3
		Tx_Fm645(REQ_AP3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AP4))
	{//正向有功费率4
		Tx_Fm645(REQ_AP4);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AP,MTP_CI))
	{//正向有功总
		Tx_Fm645(REQ_AP0);
		SetFlag(MSFTMP_AP1);
		SetFlag(MSFTMP_AP2);
		SetFlag(MSFTMP_AP3);
		SetFlag(MSFTMP_AP4);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AR1))
	{//反向有功费率1
		Tx_Fm645(REQ_AR1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AR2))
	{//反向有功费率2
		Tx_Fm645(REQ_AR2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AR3))
	{//反向有功费率3
		Tx_Fm645(REQ_AR3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AR4))
	{//反向有功费率4
		Tx_Fm645(REQ_AR4);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AR,MTP_CI))
	{//反向有功总
		Tx_Fm645(REQ_AR0);
		SetFlag(MSFTMP_AR1);
		SetFlag(MSFTMP_AR2);
		SetFlag(MSFTMP_AR3);
		SetFlag(MSFTMP_AR4);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RP1))
	{//正向无功
		Tx_Fm645(REQ_RP1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RP2))
	{//正向无功
		Tx_Fm645(REQ_RP2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RP3))
	{//正向无功
		Tx_Fm645(REQ_RP3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RP4))
	{//正向无功
		Tx_Fm645(REQ_RP4);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RP,MTP_CI))
	{//正向无功
		Tx_Fm645(REQ_RP0);
		SetFlag(MSFTMP_RP1);
		SetFlag(MSFTMP_RP2);
		SetFlag(MSFTMP_RP3);
		SetFlag(MSFTMP_RP4);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RR1))
	{//反向无功
		Tx_Fm645(REQ_RR1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RR2))
	{//反向无功
		Tx_Fm645(REQ_RR2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RR3))
	{//反向无功
		Tx_Fm645(REQ_RR3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RR4))
	{//反向无功
		Tx_Fm645(REQ_RR4);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RR,MTP_CI))
	{//反向无功
		Tx_Fm645(REQ_RR0);
		SetFlag(MSFTMP_RR1);
		SetFlag(MSFTMP_RR2);
		SetFlag(MSFTMP_RR3);
		SetFlag(MSFTMP_RR4);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SS_Txd
//	函数功能 : 召唤瞬时量
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SS_Txd(void)
{
TMBJ645S *p=(TMBJ645S *)GethApp();

	if(CheckClearSFlag(MSF_VA,MTP_AI))
	{//A相电压
		Tx_Fm645(REQ_VA);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_VB,MTP_AI))
	{//B相电压
		Tx_Fm645(REQ_VB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_VC,MTP_AI))
	{//C相电压
		Tx_Fm645(REQ_VC);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CA,MTP_AI))
	{//A相电流
		Tx_Fm645(REQ_CA);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CB,MTP_AI))
	{//B相电流
		Tx_Fm645(REQ_CB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CC,MTP_AI))
	{//C相电流
		Tx_Fm645(REQ_CC);
		return TRUE;
	}
	if(p->m_bySignFlag & 0x80)
	{
		if(CheckClearFlag(MSFTMP_PA0))
		{//有功功率
			Tx_Fm645(REQ_PA0);
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PAA))
		{//A相有功功率
			Tx_Fm645(REQ_PAA);
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PAB))
		{//B相有功功率
			Tx_Fm645(REQ_PAB);
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PAC))
		{//C相有功功率
			Tx_Fm645(REQ_PAC);
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PR0))
		{//无功功率 
			if(p->byReqPREx	& BIT0)
				Tx_Fm645(REQ_PR0);
			else
			{
				Tx_Fm645(REQ_PR0);
				p->byReqPREx	|= BIT0;
				SetFlag(MSFTMP_PR0);
			}
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PRA))
		{//A相无功功率 
			if(p->byReqPREx	& BIT1)
				Tx_Fm645(REQ_PRA);
			else
			{
				Tx_Fm645(REQ_PRA);
				p->byReqPREx	|= BIT1;
				SetFlag(MSFTMP_PRA);
			}
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PRB))
		{//B相无功功率 
			if(p->byReqPREx	& BIT2)
				Tx_Fm645(REQ_PRB);
			else
			{
				Tx_Fm645(REQ_PRB);
				p->byReqPREx	|= BIT2;
				SetFlag(MSFTMP_PRB);
			}
			return TRUE;
		}
		if(CheckClearFlag(MSFTMP_PRC))
		{//C相无功功率 
			if(p->byReqPREx	& BIT3)
				Tx_Fm645(REQ_PRC);
			else
			{
				Tx_Fm645(REQ_PRC);
				p->byReqPREx	|= BIT3;
				SetFlag(MSFTMP_PRC);
			}
			return TRUE;
		}
		p->m_bySignFlag	= 0;
	}
	if(SwitchToSFlag(MSF_STSMET,MTP_AI))
	{//召唤状态字
		Tx_Fm645(REQ_MSTATUS);
		p->m_bySignFlag	= 0;
		return TRUE;
	}
	if(CheckClearSFlag(MSF_PE0,MTP_AI))
	{//功率因数
		Tx_Fm645(REQ_PE0);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_PEA,MTP_AI))
	{//A相功率因数
		Tx_Fm645(REQ_PE1);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_PEB,MTP_AI))
	{//B相功率因数
		Tx_Fm645(REQ_PE2);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PEC,MTP_AI))
	{//C相功率因数
		Tx_Fm645(REQ_PE3);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : XL_Txd
//	函数功能 : 召唤需量
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL XL_Txd(void)
{	
	if(CheckClearFlag(MSFTMP_APXLTM))
	{
		Tx_Fm645(REQ_XLAPTM0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_APXL,MTP_XL))
	{
		Tx_Fm645(REQ_XLAP0);
		SetFlag(MSFTMP_APXLTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_ARXLTM))
	{//反向有功时间
		Tx_Fm645(REQ_XLARTM0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_ARXL,MTP_XL))
	{//反向有功
		Tx_Fm645(REQ_XLAR0);
		SetFlag(MSFTMP_ARXLTM);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MYD645_SetAllSFlag
//	函数功能 : 设置采集标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void MYD645_SetAllSFlag(void)
{
	SetAllDDSFlag();
	SetAllSSSFlag();
	SetAllXLSFlag();
	SetAllSDSFlag();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllDDSFlag
//	函数功能 : 设置所有电度采集标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllDDSFlag(void)
{
int i;

	for(i=MSF_AP;i<=MSF_R4;i++)
	{
		SetAllSFlag(i,MTP_CI);
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllSSSFlag
//	函数功能 : 设置所有瞬时量采集标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllSSSFlag(void)
{
BYTE i;

	for(i=MSF_VA;i<=MSF_DWSTS;i++)
	{
		SetAllSFlag(i,MTP_AI);
	}
}

void SetAllSDSFlag(void)
{
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllXLSFlag
//	函数功能 : 设置所有需量采集标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllXLSFlag(void)
{
BYTE i;

	for(i=MSF_APXL;i<=MSF_R4XL;i++)
	{
		SetAllSFlag(i,MTP_XL);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 张春华
//	时    间 : 2005年8月02日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void  RxMonitor(void)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
WORD wDataType;
BYTE byHi,byLo;

	//无所请求的数据
	if(pRxFm->byCtrl&NODATA)
		return;
	byHi	= (BYTE)(HIBYTE(pRxFm->wDI)-0x33);
	byLo	= (BYTE)(LOBYTE(pRxFm->wDI)-0x33);
	wDataType	= MW(byHi,byLo);
	//恢复数据类型
	wDataType = WX86(wDataType);
	switch(wDataType)
	{
	case REQ_AP0:		Rx_DD645(0);  return;//正向有功总
	case REQ_AP1:		Rx_DD645(1);  return;//正向有功费率1
	case REQ_AP2:		Rx_DD645(2);  return;//正向有功费率2
	case REQ_AP3:		Rx_DD645(3);  return;//正向有功费率3
	case REQ_AP4:		Rx_DD645(4);  return;//正向有功费率4

	case REQ_AR0:		Rx_DD645(5);  return;//反向有功总
	case REQ_AR1:		Rx_DD645(6);  return;//反向有功费率1
	case REQ_AR2:		Rx_DD645(7);  return;//反向有功费率2
	case REQ_AR3:		Rx_DD645(8);  return;//反向有功费率3
	case REQ_AR4:		Rx_DD645(9);  return;//反向有功费率4

	case REQ_RP0:		Rx_DD645(10);  return;//正向无功总
	case REQ_RP1:		Rx_DD645(11);  return;//正向无功总
	case REQ_RP2:		Rx_DD645(12);  return;//正向无功总
	case REQ_RP3:		Rx_DD645(13);  return;//正向无功总
	case REQ_RP4:		Rx_DD645(14);  return;//正向无功总

	case REQ_RR0:		Rx_DD645(15);  return;//反向无功总
	case REQ_RR1:		Rx_DD645(16);  return;//反向无功总
	case REQ_RR2:		Rx_DD645(17);  return;//反向无功总
	case REQ_RR3:		Rx_DD645(18);  return;//反向无功总
	case REQ_RR4:		Rx_DD645(19);  return;//反向无功总

	case REQ_VA:		Rx_VC645(0);  return;//A相电压
	case REQ_VB:		Rx_VC645(1);  return;//B相电压
	case REQ_VC:		Rx_VC645(2);  return;//C相电压
	case REQ_CA:		Rx_VC645(3);  return;//A相电流
	case REQ_CB:		Rx_VC645(4);  return;//B相电流
	case REQ_CC:		Rx_VC645(5);  return;//C相电流
	case REQ_PA0:		Rx_PA645(0); return;//有功功率
	case REQ_PAA:		Rx_PA645(1);  return;//A相有功功率
	case REQ_PAB:		Rx_PA645(2);  return;//B相有功功率
	case REQ_PAC:		Rx_PA645(3);  return;//C相有功功率
	case REQ_PR0:		Rx_PR645(0);  return;//无功功率
	case REQ_PRA:		Rx_PR645(1);  return;//A相无功功率
	case REQ_PRB:		Rx_PR645(2);  return;//B相无功功率
	case REQ_PRC:		Rx_PR645(3);  return;//C相无功功率

	case REQ_PR02:		Rx_PRBJ6452(0);  return;//无功功率(Extend)
	case REQ_PRA2:		Rx_PRBJ6452(1);  return;//A相无功功率(Extend)
	case REQ_PRB2:		Rx_PRBJ6452(2);  return;//B相无功功率(Extend)
	case REQ_PRC2:		Rx_PRBJ6452(3);  return;//C相无功功率(Extend)

	case REQ_PE0:		Rx_PE645(0);  return;//功率因素
	case REQ_PE1:		Rx_PE645(1);  return;//功率因素
	case REQ_PE2:		Rx_PE645(2);  return;//功率因素
	case REQ_PE3:		Rx_PE645(3);  return;//功率因素
	
	case REQ_XLAP0   :	Rx_XL(0);   return;//正向有功需量
	case REQ_XLAPTM0 :	Rx_XLTM(0); return;//正向有功需量
	case REQ_XLAP1   :	Rx_XL(1);   return;//正向有功需量
	case REQ_XLAPTM1 :	Rx_XLTM(1); return;//正向有功需量
	case REQ_XLAP2   :	Rx_XL(2);   return;//正向有功需量
	case REQ_XLAPTM2 :	Rx_XLTM(2); return;//正向有功需量
	case REQ_XLAP3   :	Rx_XL(3);   return;//正向有功需量
	case REQ_XLAPTM3 :	Rx_XLTM(3); return;//正向有功需量
	case REQ_XLAP4   :	Rx_XL(4);   return;//正向有功需量
	case REQ_XLAPTM4 :	Rx_XLTM(4); return;//正向有功需量

	case REQ_XLAR0   :	Rx_XL(5);   return;//反向有功需量  
	case REQ_XLARTM0 :	Rx_XLTM(5); return;//反向有功需量  
	case REQ_XLAR1   :	Rx_XL(6);   return;//反向有功需量  
	case REQ_XLARTM1 :	Rx_XLTM(6); return;//反向有功需量
	case REQ_XLAR2   :	Rx_XL(7);   return;//反向有功需量  
	case REQ_XLARTM2 :	Rx_XLTM(7); return;//反向有功需量  
	case REQ_XLAR3   :	Rx_XL(8);   return;//反向有功需量  
	case REQ_XLARTM3 :	Rx_XLTM(8); return;//反向有功需量  
	case REQ_XLAR4   :	Rx_XL(9);   return;//反向有功需量  
	case REQ_XLARTM4 :	Rx_XLTM(9); return;//反向有功需量  
		
	case REQ_XLRP0   :	Rx_XL(10);   return;//正向无功需量 
	case REQ_XLRPTM0 :	Rx_XLTM(10); return;//正向无功需量
	case REQ_XLRP1   :	Rx_XL(11);   return;//正向无功需量 
	case REQ_XLRPTM1 :	Rx_XLTM(11); return;//正向无功需量
	case REQ_XLRP2   :	Rx_XL(12);   return;//正向无功需量 
	case REQ_XLRPTM2 :	Rx_XLTM(12); return;//正向无功需量
	case REQ_XLRP3   :	Rx_XL(13);   return;//正向无功需量 
	case REQ_XLRPTM3 :	Rx_XLTM(13); return;//正向无功需量
	case REQ_XLRP4   :	Rx_XL(14);   return;//正向无功需量 
	case REQ_XLRPTM4 :	Rx_XLTM(14); return;//正向无功需量

	case REQ_XLRR0   :	Rx_XL(15);   return;//反向无功需量 
	case REQ_XLRRTM0 :	Rx_XLTM(15); return;//反向无功需量  
	case REQ_XLRR1   :	Rx_XL(16);   return;//反向无功需量 
	case REQ_XLRRTM1 :	Rx_XLTM(16); return;//反向无功需量  
	case REQ_XLRR2   :	Rx_XL(17);   return;//反向无功需量 
	case REQ_XLRRTM2 :	Rx_XLTM(17); return;//反向无功需量  
	case REQ_XLRR3   :	Rx_XL(18);   return;//反向无功需量 
	case REQ_XLRRTM3 :	Rx_XLTM(18); return;//反向无功需量  
	case REQ_XLRR4   :	Rx_XL(19);   return;//反向无功需量 
	case REQ_XLRRTM4 :	Rx_XLTM(19); return;//反向无功需量  

	case REQ_DXNUM		:	Rx_DXCOUNT(0);	return;	//总断相次数
	case REQ_DXANUM		:	Rx_DXCOUNT(1);	return;	//A断相次数
	case REQ_DXBNUM		:	Rx_DXCOUNT(2);	return;	//B断相次数
	case REQ_DXCNUM		:	Rx_DXCOUNT(3);	return;	//C断相次数
	case REQ_DXTMSUM	:   Rx_DXTMSUM(0);	return; //全断相累计时间
	case REQ_DXATMSUM	:	Rx_DXTMSUM(1);	return;	//A断相累计时间
	case REQ_DXBTMSUM	:	Rx_DXTMSUM(2);	return;	//B断相累计时间
	case REQ_DXCTMSUM	:	Rx_DXTMSUM(3);	return;	//C断相累计时间
	case REQ_DXSTM		:	Rx_DXSTM(0);	return;	//全断相起始时间
	case REQ_DXETM		:	Rx_DXETM(0);	return;	//全断相结束时间
	case REQ_DXASTM		:	Rx_DXSTM(1);	return;	//A断相起始时间
	case REQ_DXAETM		:	Rx_DXETM(1);	return;	//A断相结束时间
	case REQ_DXBSTM		:	Rx_DXSTM(2);	return;	//B断相起始时间
	case REQ_DXBETM		:	Rx_DXETM(2);	return;	//B断相结束时间
	case REQ_DXCSTM		:	Rx_DXSTM(3);	return;	//C断相起始时间
	case REQ_DXCETM		:	Rx_DXETM(3);	return;	//C断相结束时间

	case REQ_MSTATUS : Rx_Status(0);	return;	//电表状态字
	case REQ_DWSTATUS: Rx_Status(1);	return;	//电网状态字

	case REQ_TIME2		: Rx_Time(0);	    return; //时间
	case REQ_TIME1		: Rx_Time(1);	    return; //日期
	}
}

void Rx_Time(BYTE byNo)
{
TMBJ645S *p=(TMBJ645S*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;

	if(byNo == 0)
	{//时间
		p->Time.Hour= Bcd2Bin((BYTE)(pBuf[2]-0x33));
		p->Time.Min	= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		p->Time.Sec	= Bcd2Bin((BYTE)(pBuf[0]-0x33));
		if((p->Time.Hour==23)&&(p->Time.Min == 59))
		{
			p->bTimeFlag	= FALSE;
			return;
		}
		p->bTimeFlag	= TRUE;
	}
	else if(p->bTimeFlag)
	{//日期
		p->Time.wYear	= 2000+Bcd2Bin((BYTE)(pBuf[3]-0x33));
		p->Time.Mon		= Bcd2Bin((BYTE)(pBuf[2]-0x33));
		p->Time.Day		= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		if(!TimeIsValid(&p->Time))
			return;
		dwTmp			= Time2Sec(&p->Time);
		WriteOther(6,dwTmp);
	}	
}

void Rx_Status(BYTE byNo)
{
TMBJ645S *p=(TMBJ645S*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byStatus,byTmp;
DWORD dwVal;

	byStatus	= (BYTE)(pBuf[0] - 0x33);
	switch(byNo)
	{
	case 0: //电表状态字
		p->byReqPREx	= 0;
		p->m_bySignFlag	= byStatus| 0x80; 
		SetFlag(MSFTMP_PA0);
		SetFlag(MSFTMP_PR0);
		SetFlag(MSFTMP_PAA);
		SetFlag(MSFTMP_PAB);
		SetFlag(MSFTMP_PAC);
		SetFlag(MSFTMP_PRA);
		SetFlag(MSFTMP_PRB);
		SetFlag(MSFTMP_PRC);
		break;	
	case 1: //电网状态字(发生断相时)
		SetFlag(MSFTMP_DXSTM	);  //断相起始时间	
		SetFlag( MSFTMP_DXETM	);   //断相结束时间	
		SetFlag( MSFTMP_DXASTM	);   //A相断相起始时间	
		SetFlag( MSFTMP_DXAETM	);   //A相断相结束时间	
		SetFlag( MSFTMP_DXBSTM	);   //B相断相起始时间	
		SetFlag( MSFTMP_DXBETM	);   //B相断相结束时间	
		SetFlag( MSFTMP_DXCSTM	);   //C相断相起始时间	
		SetFlag( MSFTMP_DXCETM	);   //C相断相结束时间	
		SetFlag( MSFTMP_DXNUM	);   //断相次数	
		SetFlag( MSFTMP_DXANUM	);   //A 断相次数	
		SetFlag( MSFTMP_DXBNUM	);   //B 断相次数	
		SetFlag( MSFTMP_DXCNUM	);   //C 断相次数
		SetFlag( MSFTMP_DXTMSUM	);   //断相时间累计值
		SetFlag( MSFTMP_DXTMASUM);	//A 断相时间累计值
		SetFlag( MSFTMP_DXTMBSUM);	//B 断相时间累计值
		SetFlag( MSFTMP_DXTMCSUM);	 //C 断相时间累计值
		
		SetFlag( MSFTMP_SYSTM1);	//最近1次失压起始数据项
		SetFlag( MSFTMP_SYETM1);	//最近1次失压结束数据项 
		break;	
	}
	if(byNo <= 1)
		WriteOther(byNo+4,byStatus);
	else if(byNo == 2)
		WriteOther(8,byStatus);
}

void Rx_PRBJ6452(WORD wNo)
{//北京扩展
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
TMBJ645S *p=(TMBJ645S*)GethApp();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
int sYC;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//还原原始表码
		pBuf[0]	    -= 0x33;
		pBuf[1]		-= 0x33;
		pBuf[2]		-= 0x33;
		//将BCD转化为二进制
		dwData		= MDW(0,pBuf[2],pBuf[1],pBuf[0]);
		sYC			= (int)DWBcd2Bin(dwData);
		//保存功率
		if(GetDriveID() == DRV_BJ645S)
		{//北京645
			if((p->m_bySignFlag & 0x80) == 0)
				return;
			if(p->m_bySignFlag & BIT5)
				sYC	= 0-sYC;
		}
		WriteYC(byNo+wNo+10,sYC);
		//指向下一数据块
		pBuf += 3;
	}
}

void Rx_XL(BYTE byNo)
{
TMBJ645S *p=(TMBJ645S *)GethApp();

	p->m_dwXLFlag = 1<<byNo;
	TempSaveXL();
}
void Rx_XLTM(BYTE byNo)
{
TMBJ645S *p=(TMBJ645S *)GethApp();

	if(p->m_dwXLFlag & (1<<byNo))
		SaveXL(byNo);	
	p->m_dwXLFlag = 0;
}

void TempSaveXL(void)
{
TMBJ645S *p=(TMBJ645S *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwXLValue;

	//还原原始表码
	pBuf[0] -= 0x33;
	pBuf[1] -= 0x33;
	pBuf[2] -= 0x33;
		//将BCD转化为二进制
	dwXLValue = MDW(0,pBuf[2],pBuf[1],pBuf[0]);
	dwXLValue = DWBcd2Bin(dwXLValue);
		//临时保存需量
	p->m_dwXLValue = dwXLValue;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SaveXL
//	函数功能 : 需量存贮
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : void
//	参数说明 : WORD wStartNo
///////////////////////////////////////////////////////////////
void SaveXL(BYTE byNo)
{
TMBJ645S *p=(TMBJ645S *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TXL XL;
TTime Time;
DWORD dwTime1,dwTime2;

	GetTime(&Time);
	dwTime1	= MDW(Time.Mon,Time.Day,Time.Hour,Time.Min);
	//还原原始表码
	pBuf[0] -= 0x33;
	pBuf[1] -= 0x33;
	pBuf[2] -= 0x33;
	pBuf[3] -= 0x33;
	//保存需量
	XL.dwValue = p->m_dwXLValue;//p->m_dwXLValue[byNo][0];
	XL.Time.Mon = Bcd2Bin(pBuf[3]);
	XL.Time.Day = Bcd2Bin(pBuf[2]);
	XL.Time.Hour = Bcd2Bin(pBuf[1]);
	XL.Time.Min = Bcd2Bin(pBuf[0]);
	XL.Time.Sec = 0;//CM 20060512
	XL.Time.wMSec = 0;
	dwTime2 = MDW(XL.Time.Mon,XL.Time.Day,XL.Time.Hour,XL.Time.Min);//..
	if(dwTime2>dwTime1)
	XL.Time.wYear	= Time.wYear-1;
	else 
	{
		if(dwTime2!=0)
			XL.Time.wYear	= Time.wYear;
		else
			XL.Time.wYear	= 0;
	}
	WriteXL(byNo,&XL);
}

void Rx_DXCOUNT(BYTE byPhase)
{
TMBJ645S *p=(TMBJ645S*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
WORD wData,wOldData;
DWORD dwData;

	wData = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	wData = WBcd2Bin(wData);
	ReadMPDx(GetMP(),byPhase,BIT0,&dwData);
	wOldData	= (WORD)dwData;
	p->DxNum[byPhase]	= wData;
	p->dwDxDataFlag		|= 1<<byPhase;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXTMSUM
//	函数功能 : 断相累计时间处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年10月10日
//	返 回 值 : void
//	参数说明 : BYTE byPhase
///////////////////////////////////////////////////////////////
void Rx_DXTMSUM(BYTE byPhase)
{
TMBJ645S *p=(TMBJ645S*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwData;
	
	//保存断相累计时间
	dwData = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	p->dwDxDataFlag	|= (1<<(byPhase+12));
	WriteDX(byPhase+4,DWBcd2Bin(dwData));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXSTM
//	函数功能 : 断相起始时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年10月10日
//	返 回 值 : void
//	参数说明 : BYTE byPhase
///////////////////////////////////////////////////////////////
void Rx_DXSTM(BYTE byPhase)
{
TMBJ645S *p=(TMBJ645S*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTime,dwTime2;
TTime Time,Time2;
	
	GetTime(&Time2);
	dwTime2	= Time2Sec(&Time2)+1800;
	Sec2Time(dwTime2,&Time);
	dwTime2	= MDW(Time.Mon,Time.Day,Time.Hour,Time.Min);
	//还原原始表码
	pBuf[0] = Bcd2Bin((BYTE)(pBuf[0]-0x33));
	pBuf[1] = Bcd2Bin((BYTE)(pBuf[1]-0x33));
	pBuf[2] = Bcd2Bin((BYTE)(pBuf[2]-0x33));
	pBuf[3] = Bcd2Bin((BYTE)(pBuf[3]-0x33));
	//保存断相起始时间
	dwTime = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
	if(dwTime > dwTime2)
		Time.wYear--;
	Time.Mon		= HHBYTE(dwTime);
	Time.Day		= HLBYTE(dwTime);
	Time.Hour		= LHBYTE(dwTime);
	Time.Min		= LLBYTE(dwTime);
	Time.Sec		= 0;
	Time.wMSec		= 0;
	p->dwDxDataFlag	|= (1<<(byPhase+4));
	WriteDX(8+byPhase,Time2Sec(&Time));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXETM
//	函数功能 : 断相结束时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年10月10日
//	返 回 值 : void
//	参数说明 : BYTE byPhase
///////////////////////////////////////////////////////////////
void Rx_DXETM(BYTE byPhase)
{
TMBJ645S *p=(TMBJ645S*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTime,dwTime2;
TTime Time,Time2;
BYTE byNo;

	GetTime(&Time2);
	dwTime2	= Time2Sec(&Time2)+1800;
	Sec2Time(dwTime2,&Time);
	dwTime2	= MDW(Time.Mon,Time.Day,Time.Hour,Time.Min);
	//还原原始表码
	pBuf[0] = Bcd2Bin((BYTE)(pBuf[0]-0x33));
	pBuf[1] = Bcd2Bin((BYTE)(pBuf[1]-0x33));
	pBuf[2] = Bcd2Bin((BYTE)(pBuf[2]-0x33));
	pBuf[3] = Bcd2Bin((BYTE)(pBuf[3]-0x33));
	//保存断相结束时间
	dwTime = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
	if(dwTime > dwTime2)
		Time.wYear--;
	Time.Mon		= HHBYTE(dwTime);
	Time.Day		= HLBYTE(dwTime);
	Time.Hour		= LHBYTE(dwTime);
	Time.Min		= LLBYTE(dwTime);
	Time.Sec		= 0;
	Time.wMSec		= 0;
	WriteDX(12+byPhase,Time2Sec(&Time));
	//修改状态
	p->dwDxDataFlag	|= (1<<(byPhase+8));
	if(byPhase != 3)
		return;
	for(byNo=0;byNo<4;byNo++)
		WriteDX(byNo,p->DxNum[byNo]);
	p->dwDxDataFlag		= 0;
}
#endif

