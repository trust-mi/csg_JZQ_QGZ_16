///////////////////////////////////////////////////////////////
//	文 件 名 :InitGDWSystem.c
//	文件功能 :国网专用参数
//	作    者 : jiangjy
//	创建时间 : 2015年3月28日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
TSysCfg gSysCfg;

static BOOL SysCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 126)	
		return FALSE;	
	pSysCfg->wMs_RTSDelay	= AR_RW(hAR);			//终端数传机延时时间
	pSysCfg->wSecs_TxDelay	= AR_RW(hAR);			//终端作为启动站允许的发送延时
	pSysCfg->wSec_AckTimeOut= AR_RW(hAR);			//确认超时时间
	pSysCfg->byRetryNum		= AR_RB(hAR);			//重发次数
	pSysCfg->byFlag_SOEAck	= AR_RB(hAR);			//需要主站确认的通信服务标志
	//中继
	pSysCfg->byState_FWD	= AR_RB(hAR);			//中继使能禁止标志
	pSysCfg->byFlag_FWD		= AR_RB(hAR);			//中继地址有效标识
	for(byI=0;byI<16;byI++)
		pSysCfg->Addr_FWD[byI]	= AR_RW(hAR);		//中继地址
	//总加组
	for(byI=0;byI<8;byI++)
		pSysCfg->Addr_Group[byI]= AR_RW(hAR);		//组地址
	pSysCfg->byProxyType	= AR_RB(hAR);			//代理类型
	pSysCfg->byProxyConMode = AR_RB(hAR);			//代理服务器连接方式

	AR_Read(hAR,pSysCfg->szProxyUsr,20);		
	AR_Read(hAR,pSysCfg->szProxyPwd,20);	
	
	pSysCfg->byJLType		= AR_RB(hAR);			//级联类型0x5a-为从终端
	pSysCfg->byJLPortNo		= AR_RB(hAR);			//终端级联通信端口号
	pSysCfg->byJLCtrl		= AR_RB(hAR);			//级联通信控制字
	pSysCfg->wJLReportTmLmt	= AR_RW(hAR);			//接收等待报文超时时间	ms	
	pSysCfg->wJLByteTmLmt	= AR_RW(hAR);			//接收等待字节超时时间	ms
	pSysCfg->byJLReCnt		= AR_RB(hAR);			//级联方（主动站）接收失败重发次数 次
	pSysCfg->byJLPeriod		= AR_RB(hAR);			//级联巡测周期min
	pSysCfg->byJLNum		= AR_RB(hAR);			//终端级联个数
	for(byI=0;byI<4;byI++)
	{
		pSysCfg->Addr_SlavePB[byI]	= AR_RW(hAR);	//从配变终端地址列表
		pSysCfg->ACode_SlavePB[byI]	= AR_RW(hAR);	//从配变终端行政区码
	}
	return TRUE;
}

static BOOL CjCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 106)	
		return FALSE;	
	for(byI=0;(byI<MAX_DWONPORT_NUM) && (byI<pDH->wNum);byI++)
	{
		pSysCfg->CJCfg[byI].wCBRunFlag	= AR_RW(hAR);	//台区集中抄表运行控制字
		pSysCfg->CJCfg[byI].dwCBTimeFlag= AR_RB(hAR);	
		pSysCfg->CJCfg[byI].wCBStartTime= AR_RW(hAR);	//抄表时间
		pSysCfg->CJCfg[byI].byCjInterval= AR_RB(hAR);	//抄表间隔

		pSysCfg->CJCfg[byI].bySetTimeDay= AR_RB(hAR);	//对钟日 0代表每日
		pSysCfg->CJCfg[byI].wGBSetTime	= AR_RW(hAR);	//广播对钟时间
		pSysCfg->CJCfg[byI].byCBPerdNum	= AR_RB(hAR);	//允许抄表时段数m（0≤m≤24）
		for(byJ=0;byJ<24;byJ++)
		{
			pSysCfg->CJCfg[byI].wCBStartTm[byJ]	= AR_RW(hAR);			//第1~24个允许抄表时段开始时间
			pSysCfg->CJCfg[byI].wCBEndTm[byJ]	= AR_RW(hAR);			//第1~24个允许抄表时段结束时间
		}
	}
	return TRUE;
}

static BOOL DiffCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 17)	
		return FALSE;	
	for(byI=0;(byI<MAX_DIFF_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->DiffCfgs[byI].byValid		= AR_RB(hAR);
		pSysCfg->DiffCfgs[byI].byDiffNo		= AR_RB(hAR);			//差动组号
		pSysCfg->DiffCfgs[byI].byGRP_Contrast	= AR_RB(hAR);			//对比总加组号/对比测量点号
		pSysCfg->DiffCfgs[byI].byGRP_Ref		= AR_RB(hAR);			//参照总加组号/比较测量点号
		pSysCfg->DiffCfgs[byI].byDifType		= AR_RB(hAR);			//差动类型/差动规则
		pSysCfg->DiffCfgs[byI].byMin_Interal	= AR_RB(hAR);			//差动间隔
		pSysCfg->DiffCfgs[byI].byLmtRelVal	= AR_RB(hAR);			//越限相对偏差值
		pSysCfg->DiffCfgs[byI].lLmtAbsVal		= AR_RDW(hAR);			//越限绝对偏差值，缺省kWh/差动报警的最小绝对偏差
		pSysCfg->DiffCfgs[byI].wPer_AlmOn		= AR_RW(hAR);			//报警阀值(0.01%)
		pSysCfg->DiffCfgs[byI].wPer_AlmOff	= AR_RW(hAR);			//报警恢复阀值
		pSysCfg->DiffCfgs[byI].byDataType		= AR_RB(hAR);			//差动数据类型
		pSysCfg->DiffCfgs[byI].byDataNo		= AR_RB(hAR);			//差动数据编号
	}
	return TRUE;
}

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return SysCfgRead(hAR,hPara,hDH);			//基本通信信息读
	case 2: return CjCfgRead(hAR,hPara,hDH);			//采集配置参数
	case 3: return DiffCfgRead(hAR,hPara,hDH);			//差动配置参数
	}
	return TRUE;
}

void InitGDWSysCfg(void)
{
TSysCfg *pCfg=&gSysCfg;
TParaRead PR;

	memset(pCfg->MetNoMP,0xFF,sizeof(WORD)*MAX_MP_NUM);
	PR.ipszFileName = "GDWCFG.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
}

static BOOL SysCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	AR_WW(hAR,126);	
	AR_WW(hAR,pSysCfg->wMs_RTSDelay);				//终端数传机延时时间
	AR_WW(hAR,pSysCfg->wSecs_TxDelay);				//终端作为启动站允许的发送延时
	AR_WW(hAR,pSysCfg->wSec_AckTimeOut);			//确认超时时间
	AR_WB(hAR,pSysCfg->byRetryNum);					//重发次数
	AR_WB(hAR,pSysCfg->byFlag_SOEAck);				//需要主站确认的通信服务标志
	//中继
	AR_WB(hAR,pSysCfg->byState_FWD);				//中继使能禁止标志
	AR_WB(hAR,pSysCfg->byFlag_FWD);					//中继地址有效标识
	for(byI=0;byI<16;byI++)
		AR_WW(hAR,pSysCfg->Addr_FWD[byI]);			//中继地址
	//总加组
	for(byI=0;byI<8;byI++)
		AR_WW(hAR,pSysCfg->Addr_Group[byI]);		//组地址
	AR_WB(hAR,pSysCfg->byProxyType);				//代理类型
	AR_WB(hAR,pSysCfg->byProxyConMode);				//代理服务器连接方式
	AR_Write(hAR,pSysCfg->szProxyUsr,20);		
	AR_Write(hAR,pSysCfg->szProxyPwd,20);
	
	AR_WB(hAR,pSysCfg->byJLType);					//级联类型0x5a-为从终端
	AR_WB(hAR,pSysCfg->byJLPortNo);					//终端级联通信端口号
	AR_WB(hAR,pSysCfg->byJLCtrl);					//级联通信控制字
	AR_WW(hAR,pSysCfg->wJLReportTmLmt);				//接收等待报文超时时间	ms	
	AR_WW(hAR,pSysCfg->wJLByteTmLmt);				//接收等待字节超时时间	ms
	AR_WB(hAR,pSysCfg->byJLReCnt);					//级联方（主动站）接收失败重发次数 次
	AR_WB(hAR,pSysCfg->byJLPeriod);					//级联巡测周期min
	AR_WB(hAR,pSysCfg->byJLNum);					//终端级联个数
	for(byI=0;byI<4;byI++)
	{
		AR_WW(hAR,pSysCfg->Addr_SlavePB[byI]);		//从配变终端地址列表
		AR_WW(hAR,pSysCfg->ACode_SlavePB[byI]);		//从配变终端行政区码
	}
	return TRUE;
}

static BOOL CjCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	AR_WW(hAR,106);	
	for(byI=0;(byI<MAX_DWONPORT_NUM);byI++)
	{
		AR_WW(hAR,pSysCfg->CJCfg[byI].wCBRunFlag);	//台区集中抄表运行控制字
		AR_WB(hAR,pSysCfg->CJCfg[byI].dwCBTimeFlag);	
		AR_WW(hAR,pSysCfg->CJCfg[byI].wCBStartTime);//抄表时间
		AR_WB(hAR,pSysCfg->CJCfg[byI].byCjInterval);//抄表间隔

		AR_WB(hAR,pSysCfg->CJCfg[byI].bySetTimeDay);//对钟日 0代表每日
		AR_WW(hAR,pSysCfg->CJCfg[byI].wGBSetTime);	//广播对钟时间
		AR_WB(hAR,pSysCfg->CJCfg[byI].byCBPerdNum);	//允许抄表时段数m（0≤m≤24）
		for(byJ=0;byJ<24;byJ++)
		{
			AR_WW(hAR,pSysCfg->CJCfg[byI].wCBStartTm[byJ]);			//第1~24个允许抄表时段开始时间
			AR_WW(hAR,pSysCfg->CJCfg[byI].wCBEndTm[byJ]);		//第1~24个允许抄表时段结束时间
		}
	}
	return TRUE;
}

static BOOL DiffCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	AR_WW(hAR,17);	
	for(byI=0;(byI<MAX_DIFF_NUM);byI++)
	{
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byValid);
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byDiffNo);				//差动组号
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byGRP_Contrast);		//对比总加组号/对比测量点号
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byGRP_Ref);			//参照总加组号/比较测量点号
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byDifType);			//差动类型/差动规则
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byMin_Interal);		//差动间隔
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byLmtRelVal);			//越限相对偏差值
		AR_WDW(hAR,pSysCfg->DiffCfgs[byI].lLmtAbsVal);			//越限绝对偏差值，缺省kWh/差动报警的最小绝对偏差
		AR_WW(hAR,pSysCfg->DiffCfgs[byI].wPer_AlmOn);			//报警阀值(0.01%)
		AR_WW(hAR,pSysCfg->DiffCfgs[byI].wPer_AlmOff);			//报警恢复阀值
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byDataType);			//差动数据类型
		AR_WB(hAR,pSysCfg->DiffCfgs[byI].byDataNo);				//差动数据编号
	}
	return TRUE;
}

BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return SysCfgWrite(hAR,hPara,hDH);	
	case 2: return CjCfgWrite(hAR,hPara,hDH);	
	case 3: return DiffCfgWrite(hAR,hPara,hDH);			//差动配置参数
	}
	return TRUE;
}

BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;
	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: //基本参数
		pDH->wNum		= 1;
		return TRUE;
	case 2:	//抄表参数
		pDH->wNum		= MAX_DWONPORT_NUM;
		return TRUE;
	case 3:	//差动配置参数
		pDH->wNum		= MAX_DIFF_NUM;
		return TRUE;
	default:
		pDH->wNum = 0;
		return TRUE;
	}
	return TRUE;
}

void WriteGDWSystem(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/GDWCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/GDWCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}
#endif
