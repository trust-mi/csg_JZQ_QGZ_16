///////////////////////////////////////////////////////////////
//	文 件 名 :mws645.c
//	文件功能 :威胜645规约
//	作    者 : 蒋剑跃
//	创建时间 : 2005年8月22日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//电度数据3个小数点（0.001KWH）、需量/功率4个小数点(0.0001Kw)
//电压(0.01v)电流(0.001A)
// 06.08.17 加入抄收剩余电费、修改断相、失压存入方法 jjy
///////////////////////////////////////////////////////////////
#include "user.h"
#include "Flats.h"
#if (MD_MWS645==YES)
#include "mwscode.h"
#include "mws645.h"
extern BOOL IsEnSetTime(void);
void TK_MWs645(void)
{
	StdTaskEntry(Init, sizeof(TMWs645));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 规约初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init(void)
{
TGyCfg *pGyCfg=GetGyCfg();

	pGyCfg->wGyMode			= MGYM_MASTER;
	pGyCfg->wMinDevNum		= 1;
	pGyCfg->wRxdBufSize		= MAX_RX645FM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TX645FM_SIZE;
	pGyCfg->wTxdIdleTime	= 500;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 300;	//字符最大间隔 
	pGyCfg->wRxDelayMax		= 3500; //对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)Search645Frame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	WS645SetAllSFlag();
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 数据召测
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
	//设置电表
	if(MeterSet_Tx())
		return;
	//电表月冻结数据
	if(MonData_Tx())
		return;
	//检查电度是否结束
	if(DD_Txd())
		return;
	//检查瞬时量是否结束
	if(SS_Txd())
		return ;
	//检查需量是否结束
	if(XL_Txd())
		return;
	//召唤断相数据
	if(Dx_Tx())
		return;
	//召唤负控要求的一些特殊量
	if(Other_Txd())
		return;
	//重新初始化标志位
	WS645SetAllSFlag();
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
DWORD dwAddr;
WORD wExAddr;
BYTE Buf[8];
TTime Time;
WORD wJSdata[2];
DWORD dwTmp;

	if(GetAddrSetInfo(&dwAddr,&wExAddr))
	{//设置表地址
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
	if(IsEnSetTime())
	{//是否允许对钟
		MySleep(200);
#if(MD_CSG2015)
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
			Tx_645Broadcast(8,Buf,6);
			return TRUE;
		}		
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : MonDD_Tx
 *	函数功能 : 月冻结电量召唤（只按表要）
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : BOOL
 *	参数说明 : void
**************************************************************/
BOOL MonDD_Tx(void)
{
	if(CheckClearFlag(MSFTMP_AP))
	{//正向有功	
		Tx_Fm645(REQ_MON_AP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AR))
	{//反向有功	
		Tx_Fm645(REQ_MON_AR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RP))
	{//正向无功	
		Tx_Fm645(REQ_MON_RP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RR))
	{//反向无功	
		Tx_Fm645(REQ_MON_RR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R1))
	{//一象限无功	
		Tx_Fm645(REQ_MON_R1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R2))
	{//二象限无功	
		Tx_Fm645(REQ_MON_R2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R3))
	{//三象限无功	
		Tx_Fm645(REQ_MON_R3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R4))
	{//四象限无功	
		Tx_Fm645(REQ_MON_R4);
		return TRUE;
	}
	return FALSE;
}

BOOL MonXL_Tx(void)
{
	if(CheckClearFlag(MSFTMP_APXLTM))
	{//正向有功时间	
		Tx_Fm645(REQ_MON_APXLTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_APXL))
	{//正向有功	
		Tx_Fm645(REQ_MON_APXL);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_ARXLTM))
	{//反向有功时间	
		Tx_Fm645(REQ_MON_ARXLTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_ARXL))
	{//反向有功	
		Tx_Fm645(REQ_MON_ARXL);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RPXLTM))
	{//正向无功时间	
		Tx_Fm645(REQ_MON_RPXLTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RPXL))
	{//正向无功	
		Tx_Fm645(REQ_MON_RPXL);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RRXLTM))
	{//反向无功时间	
		Tx_Fm645(REQ_MON_RRXLTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RRXL))
	{//反向无功	
		Tx_Fm645(REQ_MON_RRXL);
		return TRUE;
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : MonData_Tx
 *	函数功能 : 召唤月冻结数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : BOOL
 *	参数说明 : void
**************************************************************/
BOOL MonData_Tx(void)
{
TMWs645 *p=(TMWs645 *)GethApp();

	if(CheckClearFlag(MSFTMP_TIME))
	{//请求时间 	
		Tx_Fm645(REQ_TIME);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AUTODAY))
	{//请求自动抄表日	
		Tx_Fm645(REQ_AUTODAY);
		return TRUE;
	}
	if(p->wAutoDay != 0xFFFF)
	{//时间有效则召唤月冻结数据
		//月冻结电量
		if(MonDD_Tx())
			return TRUE;
		//月冻结需量
		if(MonXL_Tx())
			return TRUE;
	}
	if(SwitchToSFlag(MSF_DATE,MTP_CI))
	{//请求日期	
		p->wAutoDay = 0xFFFF;
		memset(&p->Time,0,sizeof(TTime));
		Tx_Fm645(REQ_DATE);		
		return TRUE;
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : DD_Txd
 *	函数功能 : 召唤当前电度
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : BOOL
 *	参数说明 : void
**************************************************************/
BOOL DD_Txd(void)
{
	if(SwitchToSFlag(MSF_AP,MTP_CI))
	{//正向有功	
		Tx_Fm645(REQ_AP);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AP_0,MTP_CI))
	{//正向有功(总)	
		Tx_Fm645(REQ_AP_0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AR,MTP_CI))
	{//反向有功	
		Tx_Fm645(REQ_AR);
		if(IsMutiMeter(GetMP()))
		{
			SetSFlag(MSF_RP,0);
			SetSFlag(MSF_RR,0);
			SetSFlag(MSF_R1,0);
			SetSFlag(MSF_R2,0);
			SetSFlag(MSF_R3,0);
			SetSFlag(MSF_R4,0);
			SetSFlag(MSF_LEFTDD,0);		
			SetSFlag(MSF_RP_0,0);
			SetSFlag(MSF_RR_0,0);
			SetSFlag(MSF_APXL,0);
			SetSFlag(MSF_ARXL,0);
			SetSFlag(MSF_RPXL,0);
			SetSFlag(MSF_RRXL,0);
		}	
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AR_0,MTP_CI))
	{//反向有功(总)	
		Tx_Fm645(REQ_AR_0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RP,0))
	{//正向无功	
		Tx_Fm645(REQ_RP);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RP_0,0))
	{//正向无功(总)	
		Tx_Fm645(REQ_RP_0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RR,0))
	{//反向无功	
		Tx_Fm645(REQ_RR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RR_0,0))
	{//反向无功(总)	
		Tx_Fm645(REQ_RR_0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R1,0))
	{//一象限无功	
		Tx_Fm645(REQ_R1);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R2,0))
	{//二象限无功	
		Tx_Fm645(REQ_R2);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R3,0))
	{//三象限无功	
		Tx_Fm645(REQ_R3);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R4,0))
	{//四象限无功	
		Tx_Fm645(REQ_R4);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_LEFTDD,0))
	{//剩余电度
		Tx_Fm645(REQ_LEFTDD);
		return TRUE;
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : Dx_Tx
 *	函数功能 : 召唤断相数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月30日
 *	返 回 值 : BOOL
 *	参数说明 : void
**************************************************************/
BOOL Dx_Tx(void)
{
TMWs645 *p=(TMWs645 *)GethApp();

	if(CheckClearFlag(MSFTMP_DXTMSUM))
	{//断相累计时间	
		Tx_Fm645(REQ_DXTMSUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXSTM))
	{//断相起始时间	
		Tx_Fm645(REQ_DXSTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXETM))
	{//断相结束时间	
		Tx_Fm645(REQ_DXETM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXNUM))
	{//断相次数	
		Tx_Fm645(REQ_DXNUM);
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
	if(CheckClearFlag(MSFTMP_DXASTM))
	{//A断相起始时间	
		Tx_Fm645(REQ_DXASTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXAETM))
	{//A断相结束时间	
		Tx_Fm645(REQ_DXAETM);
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
	if(CheckClearFlag(MSFTMP_DXBSTM))
	{//B断相起始时间	
		Tx_Fm645(REQ_DXBSTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXBETM))
	{//B断相结束时间	
		Tx_Fm645(REQ_DXBETM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCNUM))
	{//C断相次数	
		Tx_Fm645(REQ_DXCNUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTMCSUM))
	{//C断相累计时间	
		Tx_Fm645(REQ_DXCTMSUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCSTM))
	{//C断相起始时间	
		Tx_Fm645(REQ_DXCSTM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCETM))
	{//C断相结束时间	
		Tx_Fm645(REQ_DXCETM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_DWSTS,0))
	{//召唤电网状态字	
		p->dwDxDataFlag	= 0;
		Tx_Fm645(REQ_DWSTS);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SS_Txd
//	函数功能 : 召唤瞬时量
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SS_Txd(void)
{
TMWs645 *p;

	if(SwitchToSFlag(MSF_VA,MTP_AI))
	{//A相电压	
		Tx_Fm645(REQ_VA);
		if(IsMutiMeter(GetMP()))
		{
			SetSFlag(MSF_VB,0);
			SetSFlag(MSF_VC,0);
			SetSFlag(MSF_CB,0);
			SetSFlag(MSF_CC,0);
			SetSFlag(MSF_PEA,0);
			SetSFlag(MSF_PEB,0);
			SetSFlag(MSF_PEC,0);
			SetSFlag(MSF_STSREST,0);  
			SetSFlag(MSF_DWSTS,0);  
			SetSFlag(MSF_CO,0);
		}	
		return TRUE;
	}
	if(SwitchToSFlag(MSF_VB,0))
	{//B相电压	
		Tx_Fm645(REQ_VB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_VC,0))
	{//C相电压	
		Tx_Fm645(REQ_VC);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CA,MTP_AI))
	{//A相电流
		Tx_Fm645(REQ_CA);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CB,0))
	{//B相电流
		Tx_Fm645(REQ_CB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CC,0))
	{//C相电流
		Tx_Fm645(REQ_CC);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PE0,MTP_AI))
	{//功率因数
		Tx_Fm645(REQ_PE0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PEA,0))
	{//A相功率因数
		Tx_Fm645(REQ_PEA);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PEB,0))
	{//B相功率因数
		Tx_Fm645(REQ_PEB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PEC,0))
	{//C相功率因数
		Tx_Fm645(REQ_PEC);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSREST,0))
	{//周休日状态字
		Tx_Fm645(REQ_RESTSTS);
		return TRUE;
	}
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
		Tx_Fm645(REQ_PR0);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_PRA))
	{//A相无功功率 
		Tx_Fm645(REQ_PRA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_PRB))
	{//B相无功功率 
		Tx_Fm645(REQ_PRB);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_PRC))
	{//C相无功功率 
		Tx_Fm645(REQ_PRC);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET,MTP_AI))
	{//电表状态字
		p	= (TMWs645 *)GethApp();
		p->byMetStatus = 0;
		Tx_Fm645(REQ_METSTS);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_VANGLE,MTP_AI))
	{
		Tx_Fm645(REQ_VANGLE);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CANGLE,MTP_AI))
	{
		Tx_Fm645(REQ_CANGLE);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CO,0))
	{
		Tx_Fm645(REQ_CO);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : XL_Txd
//	函数功能 : 召唤需量
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL XL_Txd(void)
{
	if(CheckClearFlag(MSFTMP2_APXLTM))
	{//正向有功时间
		Tx_Fm645(REQ_XLAPTM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_APXL,0))
	{//正向有功
		Tx_Fm645(REQ_XLAP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP2_ARXLTM))
	{//反向有功时间
		Tx_Fm645(REQ_XLARTM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_ARXL,0))
	{//反向有功
		Tx_Fm645(REQ_XLAR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP2_RPXLTM))
	{//正向无功时间
		Tx_Fm645(REQ_XLRPTM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RPXL,0))
	{//正向无功
		Tx_Fm645(REQ_XLRP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP2_RRXLTM))
	{//反向无功时间
		Tx_Fm645(REQ_XLRRTM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RRXL,0))
	{//反向无功
		Tx_Fm645(REQ_XLRR);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Other_Txd
//	函数功能 : 召唤朝阳电表的一些特殊数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2005年8月23日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Other_Txd(void)
{
TMWs645 *p=(TMWs645 *)GethApp();

	//召唤最大需量清零时间
	if(CheckClearFlag(MSFTMP_XLCLRTM))
	{		
		Tx_Fm645(REQ_XLCLRTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_XLCLRNUM,MTP_CI))
	{//最大需量量清零次数
		Tx_Fm645(REQ_CLRXLNUM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_BATTIME,MTP_AI))
	{//电池工作时间
		Tx_Fm645(REQ_BATTIME);
		return TRUE;
	}
#if(0)	
	if(CheckClearFlag(MSFTMP_STARTA))
	{//有功电能起始读数
		Tx_Fm645(REQ_STARTA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_STARTR))
	{//无功电能起始读数
		Tx_Fm645(REQ_STARTR);
		return TRUE;
	}
#endif
	if(CheckClearFlag(MSFTMP_CONSTANTA))
	{//有功常数
		Tx_Fm645(REQ_CONSTANTA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_CONSTANTR))
	{//无功常数
		Tx_Fm645(REQ_CONSTANTR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_1))
	{//第1时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_2))
	{//第2时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_3))
	{//第3时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_4))
	{//第4时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_4);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_5))
	{//第5时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_5);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_6))
	{//第6时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_6);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_7))
	{//第7时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_7);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG_8))
	{//第8时段起始时间及费率号
		Tx_Fm645(REQ_TIMESEG_8);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_PROGTM))
	{//最近一次编程时间		
		Tx_Fm645(REQ_PROTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PROGNUM,MTP_CI))
	{//最近一次编程次数
		p->dwProgFlag		= 0;
		Tx_Fm645(REQ_PRONUM);
		return TRUE;
	}
	return FALSE;

}


/**************************************************************
 *	函 数 名 : WS645SetAllSFlag
 *	函数功能 : 设置所有召唤数据标识
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void WS645SetAllSFlag(void)
{//电表时间	
	SetAllSFlag(MSF_DATE,MTP_CI);
	SetAllDDSFlag();
	SetAllSSSFlag();	
	SetAllOtherSFlags();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllDDSFlag
//	函数功能 : 设置所有电度采集标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllDDSFlag(void)
{
	SetAllSFlag(MSF_AP,MTP_CI);
	SetAllSFlag(MSF_AR,MTP_CI);
	SetAllSFlag(MSF_AP_0,MTP_CI);
	SetAllSFlag(MSF_AR_0,MTP_CI);	
}

void SetFKSFlag(void)
{
	SetFlag(MSFTMP_TIMESEG_1);
	SetFlag(MSFTMP_TIMESEG_2);
	SetFlag(MSFTMP_TIMESEG_3);
	SetFlag(MSFTMP_TIMESEG_4);
	SetFlag(MSFTMP_TIMESEG_5);
	SetFlag(MSFTMP_TIMESEG_6);
	SetFlag(MSFTMP_TIMESEG_7);
	SetFlag(MSFTMP_TIMESEG_8);
	if(IsMutiMeter(GetMP()))
	{
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)		
		SetFlag(MSFTMP_STARTA);
		SetFlag(MSFTMP_STARTR);
		SetFlag(MSFTMP_CONSTANTA);
		SetFlag(MSFTMP_CONSTANTR);
#endif
		SetFlag(MSFTMP_PROGTM);
		SetFlag(MSFTMP_XB);	//内蒙谐波数据
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllSSSFlag
//	函数功能 : 设置所有瞬时量采集标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllSSSFlag(void)
{
	SetAllSFlag(MSF_VA,MTP_AI);
	SetAllSFlag(MSF_CA,MTP_AI);
	SetAllSFlag(MSF_PE0,MTP_AI);
	SetAllSFlag(MSF_VANGLE,MTP_AI);
	SetAllSFlag(MSF_CANGLE,MTP_AI);
	SetAllSFlag(MSF_STSMET,MTP_AI);     	
}

void SetAllOtherSFlags(void)
{
	SetAllSFlag(MSF_XLCLRNUM,MTP_CI);		
	SetAllSFlag(MSF_BATTIME,MTP_CI);		
	SetAllSFlag(MSF_PROGNUM,MTP_CI);		
}

void SetMonFlag(void)
{
	SetFlag(MSFTMP_AP);
	SetFlag(MSFTMP_AR);
	if(IsMutiMeter(GetMP()))
	{
		SetFlag(MSFTMP_RP);
		SetFlag(MSFTMP_RR);
		SetFlag(MSFTMP_R1);
		SetFlag(MSFTMP_R2);
		SetFlag(MSFTMP_R3);
		SetFlag(MSFTMP_R4);
		SetFlag(MSFTMP_APXL);
		SetFlag(MSFTMP_ARXL);
		SetFlag(MSFTMP_RPXL);
		SetFlag(MSFTMP_RRXL);
	}	
}

/**************************************************************
 *	函 数 名 : Rx_Time
 *	函数功能 : 电表时间
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void Rx_Time(void)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;

	p->Time.Hour= Bcd2Bin((BYTE)(pBuf[2]-0x33));
	p->Time.Min	= Bcd2Bin((BYTE)(pBuf[1]-0x33));
	p->Time.Sec	= Bcd2Bin((BYTE)(pBuf[0]-0x33));
	if(!TimeIsValid(&p->Time))
		return;
	dwTmp	= Time2Sec(&p->Time);
	WriteOther(6,dwTmp);
	SetFlag(MSFTMP_AUTODAY);
}

void Rx_Date(void)
{//日期
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);


	p->Time.wYear	= 2000+Bcd2Bin((BYTE)(pBuf[3]-0x33));
	p->Time.Mon		= Bcd2Bin((BYTE)(pBuf[2]-0x33));
	p->Time.Day		= Bcd2Bin((BYTE)(pBuf[1]-0x33));
	SetFlag(MSFTMP_TIME);
}

void Rx_AutoDay(void)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
	
	//将BCD转化为二进制	
	p->wAutoDay	= MW(Bcd2Bin((BYTE)(pBuf[1]-0x33)),Bcd2Bin((BYTE)(pBuf[0]-0x33)));
	WriteMeterCfg(0,p->wAutoDay);
	if(p->Time.wYear != gSysTime.wYear)
		return;
	if(p->Time.Mon != gSysTime.Mon)
		return;
	//设置冻结数据标识
	if(!mpIsMFrzReqOver(GetMP()))
	{		
		SetMonFlag();		
	}
}

void Rx_MonDD(BYTE byStartNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwDD;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//将BCD转化为二进制
		dwDD = MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
		WriteMonDD((BYTE)(byStartNo+byNo),dwDD);
		//指向下一数据块
		pBuf += 4;
	}
}

void SaveTmpXL(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
BYTE *pBuf=(BYTE*)(pRxFm+1);
WORD  wDrvID = GetDriveID();
DWORD dwXLValue;
BYTE byNo;

	if(DRV_TJ645 == wDrvID)
		pBuf += 3;
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//将BCD转化为二进制
		dwXLValue = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		p->XLValue[byNo] = DWBcd2Bin(dwXLValue);
		//指向下一数据块
		pBuf += 3;
	}
}

void Rx_MonXLTM(BYTE byStartNo)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo;
TXL XL;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//保存需量
		XL.dwValue	= p->XLValue[byNo];
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.Time.wYear	= 2000; //后续不使用年
		WriteMonXL((BYTE)(byNo+byStartNo),&XL);
		//指向下一数据块
		pBuf += 4;
	}
}

void Rx_MonXL(BYTE byNo)	
{
	SaveTmpXL();
	if(byNo == 0)
		SetFlag(MSFTMP_APXLTM);
	else if(byNo == 5)
		SetFlag(MSFTMP_ARXLTM);
	else if(byNo == 10)
		SetFlag(MSFTMP_RPXLTM);
	else if(byNo == 15)
		SetFlag(MSFTMP_RRXLTM);
	else if(byNo == 20)
		SetFlag(MSFTMP_R1XLTM);
	else if(byNo == 25)
		SetFlag(MSFTMP_R2XLTM);
	else if(byNo == 30)
		SetFlag(MSFTMP_R3XLTM);
	else if(byNo == 35)
		SetFlag(MSFTMP_R4XLTM);
}

void Rx_Status(BYTE byNo)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byStatus,No[3]={4,5,8};

	byStatus	= (BYTE)(pBuf[0] - 0x33);
	WriteOther(No[byNo],byStatus);
	if(byNo == 0)
	{//电表状态字
		SetFlag(MSFTMP_PA0);
		SetFlag(MSFTMP_PR0);
		if(IsMutiMeter(GetMP()))
		{
			SetFlag(MSFTMP_PAA);
			SetFlag(MSFTMP_PAB);
			SetFlag(MSFTMP_PAC);			
			SetFlag(MSFTMP_PRA);
			SetFlag(MSFTMP_PRB);
			SetFlag(MSFTMP_PRC);
		}
		p->byMetStatus	= byStatus;
	}
	else if(byNo == 1)
	{//电网状态字(发生断相时)
		SetFlag(MSFTMP_DXNUM);	
		SetFlag(MSFTMP_DXANUM);
		SetFlag(MSFTMP_DXBNUM);
		SetFlag(MSFTMP_DXCNUM);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void  RxMonitor(void)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
WORD wDataType;
BYTE byHDI,byLDI;

	//无所请求的数据
	if(pRxFm->byCtrl&NODATA)
		return;
	//恢复数据类型
	byHDI = HIBYTE(pRxFm->wDI);
	byLDI = LOBYTE(pRxFm->wDI);
	byHDI -= 0x33;
	byLDI -= 0x33;
	pRxFm->wDI = MW(byHDI,byLDI);
	wDataType = WX86(pRxFm->wDI);
	switch(wDataType)
	{
	case REQ_DATE	: Rx_Date();	    return; //时间
	case REQ_TIME	: Rx_Time();	    return; //日期
	case REQ_AUTODAY: Rx_AutoDay();		return;	//自动抄表日

	case REQ_MON_AP : Rx_MonDD(0);		return;//月冻结电度
	case REQ_MON_AR : Rx_MonDD(5);		return;//月冻结电度
	case REQ_MON_RP : Rx_MonDD(10);		return;//月冻结电度
	case REQ_MON_RR	: Rx_MonDD(15);		return;//月冻结电度
	case REQ_MON_R1	: Rx_MonDD(20);		return;//月冻结电度
	case REQ_MON_R2	: Rx_MonDD(25);		return;//月冻结电度
	case REQ_MON_R3	: Rx_MonDD(30);		return;//月冻结电度
	case REQ_MON_R4	: Rx_MonDD(35);		return;//月冻结电度

	case REQ_MON_APXLTM	: Rx_MonXLTM(0);return;
	case REQ_MON_APXL	: Rx_MonXL(0);	return;	
	case REQ_MON_ARXLTM	: Rx_MonXLTM(5);return;
	case REQ_MON_ARXL	: Rx_MonXL(5);	return;		
	case REQ_MON_RPXLTM	: Rx_MonXLTM(10);return;
	case REQ_MON_RPXL	: Rx_MonXL(10);	return;		
	case REQ_MON_RRXLTM	: Rx_MonXLTM(15);return;
	case REQ_MON_RRXL	: Rx_MonXL(15);	return;		
	case REQ_MON_R1XLTM	: Rx_MonXLTM(20);return;
	case REQ_MON_R1XL	: Rx_MonXL(20);	return;		
	case REQ_MON_R2XLTM	: Rx_MonXLTM(25);return;
	case REQ_MON_R2XL	: Rx_MonXL(25);	return;		
	case REQ_MON_R3XLTM	: Rx_MonXLTM(30);return;
	case REQ_MON_R3XL	: Rx_MonXL(30);	return;		
	case REQ_MON_R4XLTM	: Rx_MonXLTM(35);return;
	case REQ_MON_R4XL	: Rx_MonXL(35);	return;		

//当前电度数据
	case REQ_AP_0:
	case REQ_AP:		Rx_DD645(0); ClearSFlag(MSF_AP_0,MTP_CI); return;//正向有功
	case REQ_AR_0:
	case REQ_AR:		Rx_DD645(5); ClearSFlag(MSF_AR_0,MTP_CI); return;//反向有功
	case REQ_RP_0:
	case REQ_RP:		Rx_DD645(10); ClearSFlag(MSF_RP_0,MTP_CI); return;//正向无功
	case REQ_RR_0:
	case REQ_RR:		Rx_DD645(15); ClearSFlag(MSF_RR_0,MTP_CI); return;//反向无功
	case REQ_R1:		Rx_DD645(20);  return;//一象限无功
	case REQ_R2:		Rx_DD645(25);  return;//二象限无功
	case REQ_R3:		Rx_DD645(30);  return;//三象限无功
	case REQ_R4:		Rx_DD645(35);  return;//四象限无功

//当前遥测数据	
	case REQ_VALL:
	case REQ_VA:		Rx_VC645(0);  return;//A相电压
	case REQ_VB:		Rx_VC645(1);  return;//B相电压
	case REQ_VC:		Rx_VC645(2);  return;//C相电压
	case REQ_CALL:
	case REQ_CA:		Rx_VC645(3);  return;//A相电流
	case REQ_CB:		Rx_VC645(4);  return;//B相电流
	case REQ_CC:		Rx_VC645(5);  return;//C相电流
	case REQ_PAALL:	
	case REQ_PA0:		Rx_PABJ645(0);  return;//有功功率
	case REQ_PAA:		Rx_PABJ645(1);  return;//A相有功功率
	case REQ_PAB:		Rx_PABJ645(2);  return;//B相有功功率
	case REQ_PAC:		Rx_PABJ645(3);  return;//C相有功功率
	case REQ_PRALL:	
	case REQ_PR0:		Rx_PRBJ645(0);  return;//无功功率
	case REQ_PRA:		Rx_PRBJ645(1);  return;//A相无功功率
	case REQ_PRB:		Rx_PRBJ645(2);  return;//B相无功功率
	case REQ_PRC:		Rx_PRBJ645(3);  return;//C相无功功率
	case REQ_PEALL:
	case REQ_PE0:		Rx_PE645(0);  return;//功率因素
	case REQ_PEA:		Rx_PE645(1);  return;//A相功率因素
	case REQ_PEB:		Rx_PE645(2);  return;//B相功率因素
	case REQ_PEC:		Rx_PE645(3);  return;//C相功率因素

	case REQ_METSTS:	Rx_Status(0);	return; //电表状态字
	case REQ_RESTSTS:	Rx_Status(2);	return; //周休日状态字	

	case REQ_VANGLE:	Rx_Angle645(0);  return;//电压相位角
	case REQ_CANGLE:	Rx_Angle645(3);  return;//电流相位角
	case REQ_CO:		Rx_VC645(18);    return;//零序电流
		
//当前需量数据
	case REQ_XLAP   :	Rx_XL(0);	 return;//正向有功需量
	case REQ_XLAPTM :	Rx_XLTM(0); return;//正向有功需量
	case REQ_XLAR   :	Rx_XL(5);   return;//反向有功需量  
	case REQ_XLARTM :	Rx_XLTM(5); return;//反向有功需量  
	case REQ_XLRP   :	Rx_XL(10);   return;//正向无功需量 
	case REQ_XLRPTM :	Rx_XLTM(10); return;//正向无功需量 
	case REQ_XLRR   :	Rx_XL(15);   return;//反向无功需量 
	case REQ_XLRRTM :	Rx_XLTM(15); return;//反向无功需量  
	case REQ_XLR1   :	Rx_XL(20);   return;//一象限无功需量  
	case REQ_XLR1TM :	Rx_XLTM(20); return;//一象限无功需量   
	case REQ_XLR2   :	Rx_XL(25);   return;//二象限无功需量   
	case REQ_XLR2TM :	Rx_XLTM(25); return;//二象限无功需量   
	case REQ_XLR3   :	Rx_XL(30);   return;//三象限无功需量    
	case REQ_XLR3TM :	Rx_XLTM(30); return;//三象限无功需量    
	case REQ_XLR4   :	Rx_XL(35);   return;//四象限无功需量    
	case REQ_XLR4TM :	Rx_XLTM(35); return;//四象限无功需量

//断相数据
	case REQ_DWSTS	:	Rx_Status(1);	return; //电网状态字
	case REQ_DXNUMALL:
   	case REQ_DXNUM	:	Rx_DXCOUNT(0);	return;	//总断相次数
	case REQ_DXANUM	:	Rx_DXCOUNT(1);	return;	//A断相次数
	case REQ_DXBNUM	:	Rx_DXCOUNT(2);	return;	//B断相次数
	case REQ_DXCNUM	:	Rx_DXCOUNT(3);	return;	//C断相次数
	case REQ_DXTMSUMALL: //断相累计时间
	case REQ_DXTMSUM:   Rx_DXTMSUM(0);	return; //全断相累计时间
	case REQ_DXATMSUM:	Rx_DXTMSUM(1);	return;	//A断相累计时间
	case REQ_DXBTMSUM:	Rx_DXTMSUM(2);	return;	//B断相累计时间
	case REQ_DXCTMSUM:	Rx_DXTMSUM(3);	return;	//C断相累计时间
	case REQ_DXSTMALL:	
	case REQ_DXSTM	:	Rx_DXSTM(0);	return;	//全断相起始时间
	case REQ_DXETMALL:		
	case REQ_DXETM	:	Rx_DXETM(0);	return;	//全断相结束时间
	case REQ_DXASTM	:	Rx_DXSTM(1);	return;	//A断相起始时间
	case REQ_DXAETM	:	Rx_DXETM(1);	return;	//A断相结束时间
	case REQ_DXBSTM	:	Rx_DXSTM(2);	return;	//B断相起始时间
	case REQ_DXBETM	:	Rx_DXETM(2);	return;	//B断相结束时间
	case REQ_DXCSTM	:	Rx_DXSTM(3);	return;	//C断相起始时间
	case REQ_DXCETM	:	Rx_DXETM(3);	return;	//C断相结束时间

//负控的一些特殊信息
	case REQ_XLPROALL	: Rx_XLProAll();	return;	//最近一次编程时间\需量清0时间\编程次数\需量量清零次数\电池工作时间
	case REQ_PROTIME	: Rx_ProTime();		return;	//最近一次编程时间
	case REQ_XLCLRTIME	: Rx_XLXlrTm();		return; //最大需量清0时间
	case REQ_PRONUM		: Rx_ProNum();		return;	//最近一次编程次数
	case REQ_CLRXLNUM	: Rx_ClrXLNum();	return;	//最大需量量清零次数
	case REQ_BATTIME	: Rx_BatTime();		return;	//电池工作时间

	case REQ_STARTA     : Rx_StartDD(0);    return; //有功电能起始读数
	case REQ_STARTR     : Rx_StartDD(1);	return; //无功电能起始读数
	case REQ_CONSTANT:
	case REQ_CONSTANTA  : Rx_Constant(0);	return; //有功常数
	case REQ_CONSTANTR  : Rx_Constant(1);	return; //无功常数
	
	case REQ_TIMESEG:
	case REQ_TIMESEG_1  : Rx_TimeSeg(0);    return;
	case REQ_TIMESEG_2  : Rx_TimeSeg(1);    return;
	case REQ_TIMESEG_3  : Rx_TimeSeg(2);    return;
	case REQ_TIMESEG_4  : Rx_TimeSeg(3);    return;
	case REQ_TIMESEG_5  : Rx_TimeSeg(4);    return;
	case REQ_TIMESEG_6  : Rx_TimeSeg(5);    return;
	case REQ_TIMESEG_7  : Rx_TimeSeg(6);    return;
	case REQ_TIMESEG_8  : Rx_TimeSeg(7);    return;

	//蓬莱表
	case REQ_LEFTDD	:	Rx_LeftDD();		return;		//剩余电度
	}
}

void Rx_TimeSeg(BYTE byNo)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byNum=(BYTE)((pRxFm->byDataLen-2)/3);
DWORD dwData,dwFlag,i;

	for(byI=0;((byI<8) && (byI<byNum));byI++)
	{
		p->dwProgFlag	|= 1<<(byNo+6);
		dwData = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData = DWBcd2Bin(dwData);
		p->Seg[byNo] = dwData;
	
		pBuf	+= 3;
		byNo++;
	}
	if(byNo < 7)
		return;
	dwFlag	= (p->dwProgFlag>>6)&0xFF;
	if(dwFlag == 0xFF)
	{
		for(i=0;i<8;i++)
			WriteMeterCfg(i+3,p->Seg[i]);
	}
}

void Rx_Constant(BYTE byNo)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byNum=(BYTE)((pRxFm->byDataLen-2)/3);
DWORD dwDD;
	
	for(byI=0;((byI<2)&&(byI<byNum));byI++)
	{
		p->dwProgFlag	|= 1<<(byNo+4);
		//将BCD转化为二进制
		dwDD = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD);
		WriteMeterCfg(1+byNo,dwDD);

		byNo++;
		pBuf	+= 3;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_XL
//	函数功能 : 接收需量
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月16日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void Rx_XL(BYTE byNo)
{
	SaveTmpXL();
	if(byNo == 0)
		SetFlag(MSFTMP2_APXLTM);
	else if(byNo == 5)
		SetFlag(MSFTMP2_ARXLTM);
	else if(byNo == 10)
		SetFlag(MSFTMP2_RPXLTM);
	else if(byNo == 15)
		SetFlag(MSFTMP2_RRXLTM);
	else if(byNo == 20)
		SetFlag(MSFTMP2_R1XLTM);
	else if(byNo == 25)
		SetFlag(MSFTMP2_R2XLTM);
	else if(byNo == 30)
		SetFlag(MSFTMP2_R3XLTM);
	else if(byNo == 35)
		SetFlag(MSFTMP2_R4XLTM);
}

void Rx_XLTM(BYTE byStartNo)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo;
DWORD dwTmp;
TXL XL;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		//保存需量
		XL.dwValue	= p->XLValue[byNo];
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		dwTmp	= MDW(XL.Time.Mon,XL.Time.Day,XL.Time.Hour,XL.Time.Min);
		XL.Time.wYear	= 2000;
		if(dwTmp == 0)
		{
			XL.Time.Mon = 1;
			XL.Time.Day = 1;
		}
		WriteXL((DWORD)(byNo+byStartNo),&XL);
		//指向下一数据块
		pBuf += 4;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXCOUNT
//	函数功能 : 断相次数处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年10月10日
//	返 回 值 : void
//	参数说明 : BYTE byPhase
///////////////////////////////////////////////////////////////
void Rx_DXCOUNT(BYTE byPhase)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
WORD wData;

	for(byI=0;((byI<4)&&(byI<byDataNum));byI++)
	{
		wData = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		wData = WBcd2Bin(wData);
		p->DxNum[byPhase+byI]	= wData;
		p->dwDxDataFlag		|= 1<<(byPhase+byI);
		pBuf	+= 2;
	}
	if(byPhase == 0)
	{
		SetFlag(MSFTMP_DXSTM);
		SetFlag(MSFTMP_DXETM);
		SetFlag(MSFTMP_DXTMSUM);
		SetFlag(MSFTMP_DXASTM);
		SetFlag(MSFTMP_DXAETM);
		SetFlag(MSFTMP_DXTMASUM);
		SetFlag(MSFTMP_DXBSTM);
		SetFlag(MSFTMP_DXBETM);
		SetFlag(MSFTMP_DXTMBSUM);
		SetFlag(MSFTMP_DXCSTM);
		SetFlag(MSFTMP_DXCETM);
		SetFlag(MSFTMP_DXTMCSUM);
	}
	else if(byPhase == 1)
	{
		SetFlag(MSFTMP_DXASTM);
		SetFlag(MSFTMP_DXAETM);
		SetFlag(MSFTMP_DXTMASUM);
	}
	else if(byPhase == 2)
	{
		SetFlag(MSFTMP_DXBSTM);
		SetFlag(MSFTMP_DXBETM);
		SetFlag(MSFTMP_DXTMBSUM);
	}
	else if(byPhase == 3)
	{
		SetFlag(MSFTMP_DXCSTM);
		SetFlag(MSFTMP_DXCETM);
		SetFlag(MSFTMP_DXTMCSUM);
	}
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
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
DWORD dwData;
	
	for(byI=0;(byI<4)&&(byI<byDataNum);byI++)
	{//保存断相累计时间
		dwData = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		p->dwDxDataFlag	|= (1<<(byPhase+12));
		WriteDX(byPhase+4,DWBcd2Bin(dwData));
		pBuf	+= 3;
		byPhase++;
	}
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
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
DWORD dwTime,dwTime2;
WORD wYear;
TTime Time,Time2;
	
	GetTime(&Time2);
	dwTime2	= Time2Sec(&Time2)+1800;
	Sec2Time(dwTime2,&Time);
	dwTime2	= MDW(Time.Mon,Time.Day,Time.Hour,Time.Min);
	wYear	= Time.wYear;
	for(byI=0;(byI<4)&&(byI<byDataNum);byI++)
	{//还原原始表码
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

		pBuf	+= 4;
		byPhase++;
		Time.wYear = wYear;
	}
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
TMWs645 *p=(TMWs645*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
DWORD dwTime,dwTime2;
WORD wYear;
TTime Time,Time2;
BYTE byNo;

	GetTime(&Time2);
	dwTime2	= Time2Sec(&Time2)+1800;
	Sec2Time(dwTime2,&Time);
	dwTime2	= MDW(Time.Mon,Time.Day,Time.Hour,Time.Min);
	wYear	= Time.wYear;
	for(byI=0;(byI<4)&&(byI<byDataNum);byI++)
	{//还原原始表码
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
		
		p->dwDxDataFlag	|= (1<<(byPhase+8));
		pBuf	+= 4;
		byPhase++;
		Time.wYear = wYear;
	}
	if(byPhase < 3)
		return;
	for(byNo=0;byNo<4;byNo++)
		WriteDX(byNo,p->DxNum[byNo]);
	p->dwDxDataFlag		= 0;
}

//////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PABJ645
//	函数功能 : 645功率带符号处理
//	处理过程 : 
//	备    注 : (0.0001kW)
//	作    者 : 蒋剑跃
//	时    间 : 2005年3月28日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PABJ645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
TMWs645 *p=(TMWs645*)GethApp();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
NAI YC;
BYTE byNo;
WORD wDrvID=GetDriveID();

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData		= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData		= DWBcd2Bin(dwData);
		//保存功率
		YC	= (NAI)dwData;
		if(DRV_BJ645 == wDrvID)
		{
			if(p->byMetStatus & BIT4)
				YC	= (NAI)(0-dwData);
		}
		WriteYC(byNo+wNo+6,YC);
		//指向下一数据块
		pBuf += 3;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PR645
//	函数功能 : 标准645规约无功功率接收处理
//	处理过程 : 
//	备    注 : 0.0001kVar
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PRBJ645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
TMWs645 *p=(TMWs645*)GethApp();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
NAI YC;
BYTE byNo;
WORD wDrvID=GetDriveID();

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData	= WBcd2Bin((WORD)dwData)*100;
		YC		= (NAI)dwData;
		if(DRV_BJ645 == wDrvID)
		{
			if(p->byMetStatus & BIT5)
				YC	= (NAI)(0-dwData);
		}
		//保存功率
		WriteYC(byNo+wNo+10,YC);
		//指向下一数据块
		pBuf += 2;
	}
}

//////////////////////////////////////////////////////////////
//	函 数 名 : Rx_Angle645
//	函数功能 : 
//	处理过程 : 
//	备    注 : (XXXX.XX)
//	作    者 : cm
//	时    间 : 2009年9月18日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_Angle645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
NAI YC;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData		= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData		= DWBcd2Bin(dwData);
		YC	= (NAI)dwData;
		WriteYC(byNo+wNo+19,YC);
		pBuf += 3;
	}
}

void Rx_StartDD(BYTE byNo)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwDD;
	
	p->dwProgFlag	|= 1<<(byNo+2);
	//将BCD转化为二进制
	dwDD = MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwDD = DWBcd2Bin(dwDD);
	WriteMeterCfg(11+byNo,dwDD);
}

void Rx_ProNum(void)	
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wCount;

	//将BCD转化为二进制
	wCount = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	wCount = WBcd2Bin(wCount);
	SetFKSFlag();
	p->dwProgNum	= (DWORD)wCount;
	p->dwProgFlag	= BIT0;
	WriteOther(1,p->dwProgNum);
}

void Rx_XLProAll(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwTime;
WORD wCount;
TTime Time;

	SetFKSFlag();
	ClearFlag(MSFTMP_PROGTM);
	//将BCD转化为二进制
	Time.Sec  = 0;
	Time.wMSec= 0;
	Time.wYear= 2000;
	Time.Min  = Bcd2Bin((BYTE)(pBuf[0]-0x33));
	Time.Hour = Bcd2Bin((BYTE)(pBuf[1]-0x33));
	Time.Day  = Bcd2Bin((BYTE)(pBuf[2]-0x33));
	Time.Mon  = Bcd2Bin((BYTE)(pBuf[3]-0x33));
	if(TimeIsValid(&Time))
	{
		p->dwProgFlag	|= BIT1;
		WriteOther(0,Time2Sec(&Time));
	}

	pBuf	+= 4;
	//将BCD转化为二进制
	Time.Sec  = 0;
	Time.wMSec= 0;
	Time.wYear= 2000;
	Time.Min  = Bcd2Bin((BYTE)(pBuf[0]-0x33));
	Time.Hour = Bcd2Bin((BYTE)(pBuf[1]-0x33));
	Time.Day  = Bcd2Bin((BYTE)(pBuf[2]-0x33));
	Time.Mon  = Bcd2Bin((BYTE)(pBuf[3]-0x33));
	if(TimeIsValid(&Time))
	{
		WriteOther(2,Time2Sec(&Time));
	}
	//编程次数
	pBuf	+= 4;
	wCount = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	wCount = WBcd2Bin(wCount);
	WriteOther(1,wCount);
	
	pBuf	+= 2;
	wCount	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	wCount	= WBcd2Bin(wCount);
	WriteOther(3,wCount);

	pBuf	+= 2;
	//将BCD转化为二进制
	dwTime	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTime	= DWBcd2Bin(dwTime);	
	WriteOther(7,dwTime);
}

void Rx_ProTime(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwTime;

	//将BCD转化为二进制
	dwTime = MDW(Bcd2Bin((BYTE)(pBuf[3]-0x33)),Bcd2Bin((BYTE)(pBuf[2]-0x33)),Bcd2Bin((BYTE)(pBuf[1]-0x33)),Bcd2Bin((BYTE)(pBuf[0]-0x33)));
	p->dwProgFlag	|= BIT1;
	WriteOther(0,dwTime);
}	

/**************************************************************
 *	函 数 名 : Rx_ClrXLNum
 *	函数功能 : 需量清零
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月30日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void Rx_ClrXLNum(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wCount;

	//将BCD转化为二进制
	wCount	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	wCount	= WBcd2Bin(wCount);
	p->wXLClrNum	= wCount;

	SetFlag(MSFTMP_XLCLRTM);
}

void Rx_XLXlrTm(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwTime;

	//将BCD转化为二进制
	dwTime = MDW(Bcd2Bin((BYTE)(pBuf[3]-0x33)),Bcd2Bin((BYTE)(pBuf[2]-0x33)),Bcd2Bin((BYTE)(pBuf[1]-0x33)),Bcd2Bin((BYTE)(pBuf[0]-0x33)));
	WriteOther(3,p->wXLClrNum);
	WriteOther(2,dwTime);
}

void Rx_BatTime(void)
{//将BCD转化为二进制
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwTime;
		
	dwTime	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTime	= DWBcd2Bin(dwTime);	
	WriteOther(7,dwTime);
}	

void Rx_LeftDD(void)
{//山东蓬莱
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwDD;

	//将BCD转化为二进制
	dwDD = MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwDD = DWBcd2Bin(dwDD);
	//保存电度
	WriteOther(9,dwDD);
}
#endif



