///////////////////////////////////////////////////////////////
//	文 件 名 :sysPara.c
//	文件功能 :负控终端参数接口
//	作    者 : jjy
//	创建时间 : 2007年11月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
extern TSysData *gpSysData;
extern void InversionBuf(DWORD BufLen, BYTE *pBuf);
extern BOOL ZBSetMPSFlag(WORD wMPNo,BYTE byCJType);

/**************************************************************
 *	函 数 名 : sys_GDWSysParaWrite
 *	函数功能 : 写终端参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wFlag,
//			BIT0--终端数传机延时(ms)、BIT1--终端作为启动站的发送延时(秒)、
//			BIT2--终端等待从动站响应的超时时间(秒)、BIT3--重发次数
//			BIT4--需要主站确认的通信服务
//			BIT5--代理类型(0~3，依次表示：不使用代理、http connect代理、socks4代理、socks5代理)
//			BIT6--代理服务器连接方式(数值范围0~1，依次表示：无需验证、需要用户名/密码)
//			BIT7--遥信接入标识
//				DWORD *pPara
**************************************************************/
BOOL sys_GDWSysParaWrite(WORD wFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->wMs_RTSDelay	= pPara[byI++];
	if(wFlag & BIT1)
		p->wSecs_TxDelay= pPara[byI++];
	if(wFlag & BIT2)	
		p->wSec_AckTimeOut	= pPara[byI++];
	if(wFlag & BIT3)
		p->byRetryNum	= (BYTE)pPara[byI++];
	if(wFlag & BIT4)
		p->byFlag_SOEAck	= (BYTE)pPara[byI++];
	if(wFlag & BIT5)
		p->byProxyType	= (BYTE)pPara[byI++];
	if(wFlag & BIT6)
		p->byProxyConMode = (BYTE)pPara[byI++];
	if(wFlag & BIT7)
		p->byFlag_YXValid = (BYTE)pPara[byI++];
	
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWSysParaRead(WORD wFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pPara[byI++]	= p->wMs_RTSDelay;
	if(wFlag & BIT1)
		pPara[byI++]	= p->wSecs_TxDelay;
	if(wFlag & BIT2)	
		pPara[byI++]	= p->wSec_AckTimeOut;
	if(wFlag & BIT3)
		pPara[byI++]	= (WORD)p->byRetryNum;
	if(wFlag & BIT4)
		pPara[byI++]	= (WORD)p->byFlag_SOEAck;	
	if(wFlag & BIT5)
		pPara[byI++]	= (WORD)p->byProxyType;
	if(wFlag & BIT6)
		pPara[byI++]	= (WORD)p->byProxyConMode;
	if(wFlag & BIT7)
		pPara[byI++]	= p->byFlag_YXValid;
	if(byI == 0)
		return FALSE;
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_GDWFwdParaWrite
 *	函数功能 : 终端中继转发设置
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwFlag,
//				BIT0--允许/禁止，BIT1--被转发的地址数(数值0-16),BIT2-BIT17--被转发的地址
//				WORD *pPara
**************************************************************/
BOOL sys_GDWFwdParaWrite(DWORD dwFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if(dwFlag & BIT0)
		p->byState_FWD	= (BYTE)pPara[byI++];
	if(dwFlag & BIT1)
		p->byFlag_FWD	= (BYTE)pPara[byI++];
	for(byJ=2;byJ<18;byJ++)
	{
		if(dwFlag & (1<<byJ))
			p->Addr_FWD[byJ-2]	= pPara[byI++];
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWFwdParaRead(DWORD dwFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if(dwFlag & BIT0)
		pPara[byI++]	= (WORD)p->byState_FWD;
	if(dwFlag & BIT1)
		pPara[byI++]	= (WORD)p->byFlag_FWD;
	for(byJ=2;byJ<18;byJ++)
	{
		if(dwFlag & (1<<byJ))
			pPara[byI++]= p->Addr_FWD[byJ-2];
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GDWPhoneWrite
//	函数功能 : 设置主站、短信中心电话号码
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : WORD wFlag,
//				char *pPara
///////////////////////////////////////////////////////////////
BOOL sys_GDWPhoneWrite(WORD wFlag,char *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(p->SMS,&pPara[byI*16],16);
		byI++;
	}
	if(wFlag & BIT1)
	{
		memcpy(p->Phone,&pPara[byI*16],16);
		byI++;
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWPhoneRead(WORD wFlag,char *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(&pPara[byI*16],p->SMS,16);
		byI++;
	}
	if(wFlag & BIT1)
	{
		memcpy(&pPara[byI*16],p->Phone,16);
		byI++;
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GDWGAddrWrite
//	函数功能 : 更新终端组地址
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : WORD *pPara
///////////////////////////////////////////////////////////////
BOOL sys_GDWGAddrWrite(WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI;

	for(byI=0;byI<8;byI++)
	{
		p->Addr_Group[byI]	= pPara[byI];
	}
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWGAddrRead(WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI;

	for(byI=0;byI<8;byI++)
	{
		pPara[byI]	= p->Addr_Group[byI];
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GDWProxyInfoWrite
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : 
//				char *pUsr,
//				char *pPsw
///////////////////////////////////////////////////////////////
BOOL sys_GDWProxyInfoWrite(char *pUsr,char *pPsw)
{
TSysCfg *p=&gSysCfg;

	memcpy(p->szProxyUsr,pUsr,sizeof(p->szProxyUsr));
	p->szProxyUsr[sizeof(p->szProxyUsr)-1] = '\0';
	memcpy(p->szProxyPwd,pPsw,sizeof(p->szProxyPwd));
	p->szProxyPwd[sizeof(p->szProxyPwd)-1] = '\0';
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWProxyInfoRead(char *pUsr,char *pPsw)
{
TSysCfg *p=&gSysCfg;

	memcpy(pUsr,p->szProxyUsr,sizeof(p->szProxyUsr)-1);
	memcpy(pPsw,p->szProxyPwd,sizeof(p->szProxyPwd)-1);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GDWCfgAlmMask
//	函数功能 : 配置告警屏蔽字
//	处理过程 : 
//	备    注 : 每个固定8个字节
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : WORD wFlag,BIT0-事件记录有效标识,BIT1-事件重要性等级标识
//				BYTE *pMask
///////////////////////////////////////////////////////////////
BOOL sys_GDWCfgAlmMask(WORD wFlag,BYTE *pMask)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(p->Flag_EventRec,pMask,8);
		byI++;
	}	
	if(wFlag & BIT0)
	{
		memcpy(p->Flag_EventLev,&pMask[byI*8],8);
		byI++;
	}	
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWGetAlmMask(WORD wFlag,BYTE *pMask)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(pMask,p->Flag_EventRec,8);
		byI++;
	}	
	if(wFlag & BIT0)
	{
		memcpy(&pMask[byI*8],p->Flag_EventLev,8);
		byI++;
	}	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GDWComParaWrite
//	函数功能 : 通讯参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : DWORD wFlag,BIT0-被动激活重拨次数,BIT1-被动模式连续无通信自动断线时间(分),BIT2-D0~D23(0~23h) 允许在线时段
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL sys_GDWComParaWrite(DWORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->byVRetryNum	= (BYTE)pPara[byI++];
	if(wFlag & BIT1)
		p->byMins_NoComData= (BYTE)pPara[byI++];
	if(wFlag & BIT2)	
		p->dwPerdFlag	= pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWComParaRead(DWORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pPara[byI++]	= p->byVRetryNum;
	if(wFlag & BIT1)
		pPara[byI++]	= p->byMins_NoComData;
	if(wFlag & BIT2)	
		pPara[byI++]	= p->dwPerdFlag;
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GDWCjCfgWrite
//	函数功能 : 配置端口采集配置参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : BYTE byPortNo,1~31 
//				TGDWCJCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_GDWCjCfgWrite(BYTE byPortNo,TGDWCJCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(BYTE)(byPortNo-1);

	if(byPortNo == 31)
		byTmp	= (BYTE)(MAX_DWONPORT_NUM-1);
	if(byTmp >= MAX_DWONPORT_NUM)
		return	FALSE;
	memcpy(&pSysCfg->CJCfg[byTmp],pCfg,sizeof(TGDWCJCfg));
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWCjCfgRead(BYTE byPortNo,TGDWCJCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(BYTE)(byPortNo-1);

	if(byPortNo == 31)
		byTmp	= (BYTE)(MAX_DWONPORT_NUM-1);
	if(byTmp >= MAX_DWONPORT_NUM)
		return	FALSE;
	memcpy(pCfg,&pSysCfg->CJCfg[byTmp],sizeof(TGDWCJCfg));
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_GDWDifCfgWrite
 *	函数功能 : 写差动配置
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byDiffNo,
//				TDiffCfg *pCfg
**************************************************************/
BOOL sys_GDWDifCfgWrite(TDiffCfg *pCfg)
{
TSysCfg *p=&gSysCfg;

	if((BYTE)(pCfg->byDiffNo-1) >= MAX_DIFF_NUM)
		return FALSE;
	memcpy(&p->DiffCfgs[pCfg->byDiffNo-1],pCfg,sizeof(TDiffCfg));
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWDifCfgRead(BYTE byDiffNo,TDiffCfg *pCfg)
{
TSysCfg *p=&gSysCfg;

	if((BYTE)(pCfg->byDiffNo-1) >= MAX_DIFF_NUM)
		return FALSE;
	
	memcpy(pCfg,&p->DiffCfgs[byDiffNo-1],sizeof(TDiffCfg));
	if(pCfg->byValid == 0)
		return FALSE;
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_JiLianCfgWrite
 *	函数功能 : 级联配置写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月12日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwFlag,
//				BIT0 -- 级联通信端口
//				BIT1 -- 级联通信控制字
//				BIT2 -- 接收等待报文超时时间	ms	
//				BIT3 -- 接收等待字节超时时间	ms
//				BIT4 -- 级联方（主动站）接收失败重发次数 次
//				BIT5 -- 级联巡测周期min
//				BIT6 -- 级联类型：0x5A-从级联 其他-主级联
//				BIT7 -- 级联从配变终端配置个数
//				BIT8~BIT11 -- 级联从配变终端行政区码表
//				BIT12~BIT15--级联从配变终端地址表
//				DWORD *pPara
**************************************************************/
BOOL sys_GDWJLCfgWrite(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if(dwFlag & BIT0)
 		p->byJLPortNo	= (BYTE)pPara[byI++];
	if(dwFlag & BIT1)
	{
		p->byJLCtrl		= (BYTE)pPara[byI++];
	}	
	if(dwFlag & BIT2)
		p->wJLReportTmLmt = (WORD)pPara[byI++];	
	if(dwFlag & BIT3)
		p->wJLByteTmLmt = (WORD)pPara[byI++];		
	if(dwFlag & BIT4)
		p->byJLReCnt	= (BYTE)pPara[byI++];		
	if(dwFlag & BIT5)
		p->byJLPeriod	= (BYTE)pPara[byI++];	
	if(dwFlag & BIT6)
		p->byJLType		= (BYTE)pPara[byI++];	
	if(dwFlag & BIT7)
		p->byJLNum		= (BYTE)pPara[byI++];	
	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<(byJ+8)))
			p->ACode_SlavePB[byJ]	= pPara[byI++];
	}
	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<(byJ+12)))
			p->Addr_SlavePB[byJ]	= pPara[byI++];
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_GDW);
	return TRUE;
}

BOOL sys_GDWJLCfgRead(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if(dwFlag & BIT0)
 		pPara[byI++]	= p->byJLPortNo;
	if(dwFlag & BIT1)
	{
		pPara[byI++]	= p->byJLCtrl;
	}	
	if(dwFlag & BIT2)
		pPara[byI++]	= p->wJLReportTmLmt;	
	if(dwFlag & BIT3)
		pPara[byI++]	= p->wJLByteTmLmt;		
	if(dwFlag & BIT4)
		pPara[byI++]	= p->byJLReCnt;		
	if(dwFlag & BIT5)
		pPara[byI++]	= p->byJLPeriod;	
	if(dwFlag & BIT6)
		pPara[byI++]	= p->byJLType;	
	if(dwFlag & BIT7)
		pPara[byI++]	= p->byJLNum;	
	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<(byJ+8)))
			pPara[byI++]	= p->ACode_SlavePB[byJ];
	}
	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<(byJ+12)))
			pPara[byI++]	= p->Addr_SlavePB[byJ];
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

























///////////////////////////////////////////////////////////////
//	函 数 名 : sys_VIPUsrWrite
//	函数功能 : 重点用户信息设置
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年4月25日
//	返 回 值 : BOOL
//	参数说明 : BYTE byVipNum,-重点用户个数
//				WORD *pPara-重点用户测量点列表
///////////////////////////////////////////////////////////////
BOOL sys_VIPUsrWrite(BYTE byVipNum,WORD *pPara)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byMaxVipNum=pSysCfg->byVipNum;
BYTE byi;

	if(byVipNum == 0)
	{//删除重点用户
       	pSysCfg->byVipNum=0;		
		FreshPara(FLAG_SYS);
		return TRUE;
	}
	if(byVipNum > MAX_VIPMET_NUM) 
		byVipNum	= MAX_VIPMET_NUM;
	memset(pSysCfg->awVipDev,0xff,sizeof(WORD)*MAX_VIPMET_NUM);
	//memcpy(pSysCfg->awVipDev,pPara,sizeof(WORD)*byVipNum);
	for(byi=0; byi<byVipNum; byi++,pPara++)
	{
		pSysCfg->awVipDev[byi] = GetMPNo(*pPara); 
		ZBSetMPSFlag(pSysCfg->awVipDev[byi],3);
	}
    pSysCfg->byVipNum	= byVipNum;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_VIPUsrRead(WORD *pPara)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE i,byNum=pSysCfg->byVipNum;
TMP* pMP;
 
	if(pSysCfg->byVipNum > MAX_VIPMET_NUM)
		byNum	= MAX_VIPMET_NUM;
    pPara[0]	= byNum;
	for(i=0;i<byNum;i++)
	{
		if( pSysCfg->awVipDev[i]>=MAX_MP_NUM )
		{
			pPara[i+1]=0;
			continue;
		}
		pMP = pGetMP(pSysCfg->awVipDev[i]);
		pPara[i+1]= pMP->Cfg.Met.wNo;
	}
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_CfgWriteEx
 *	函数功能 : 终端配置扩展
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : wfg
 *	时    间 : 2008年4月29日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwFlag,
//				BIT7--下浮控的控制时间（分钟）
//				BIT9-16  1-8路轮次对应的开关号 山东规约
//				BIT17--WORD[33]: WORD[0]:用户大类号;WORD[1]:用户小类号WORD[2...32]用户小类信息标示
//				BIT18--同BIT17,2类数据
//				BIT19--台区集中抄表运行控制字
//				BIT20--对电表广播校时定时时间 HL-day LH-hour LL-min
//				BIT21--允许抄表时段数m（0≤m≤24）
//				BIT22--第1~24个允许抄表时段开始时间
//				BIT23--第1~24个允许抄表时段结束时间
//				BIT24--终端声音告警
//				BIT25--	搜索持续时间（分钟）
//				BIT26--	抄表时间（分钟）
//				BIT27-- 学习路由时间（分钟）
//				BIT28-- 自维护定时任务启停标志(江苏）
//				BIT29-- 自维护起始时间(4字节：预留|日|时|分)(江苏）
//				BIT30-- 自维护允许执行时间(小时数)(江苏）

//				DWORD *pPara
**************************************************************/
BOOL sys_CfgWriteEx(DWORD dwFlag,DWORD *pPara)
{
#if 0	
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if (dwFlag&BIT19)
		p->wCBRunFlag = (WORD)pPara[byI++];
	if (dwFlag&BIT20)
		p->dwSetTmTime = pPara[byI++];
	if (dwFlag&BIT21)
		p->byCBPerdNum = (BYTE)pPara[byI++];
	if (dwFlag&BIT22)
	{
		for(byJ=0; byJ<24; ++byJ )
		{
			p->wCBStartTm[byJ] = (WORD)pPara[byI++];
		}
	}
	if (dwFlag&BIT23)
	{
		for(byJ=0; byJ<24; ++byJ )
		{
			p->wCBEndTm[byJ] = (WORD)pPara[byI++];
		}
	}
    if (dwFlag&BIT24)  //终端声音告警
	{
		p->dwFlag_VoiceAlarm = (DWORD)pPara[byI++];
	}
	if (dwFlag&BIT25)  //搜索持续时间（分钟）
	{
		p->wSeachingTime = (WORD)pPara[byI++];
	}
	if (dwFlag&BIT26)  //抄表时间(分钟)
	{
		p->wWorkingTime = (WORD)pPara[byI++];
	}
	if (dwFlag&BIT27)  //学习路由时间
	{
		p->wLeaningTime = (WORD)pPara[byI++];
	}
	if (dwFlag&BIT28)  //自维护定时任务启停标志(江苏）
	{
		p->bySearchOnOff = (BYTE)pPara[byI++];
	}
	if (dwFlag&BIT29)  //自维护起始时间(4字节：预留|日|时|分)(江苏）
	{
		p->dwSearchTime = (DWORD)pPara[byI++];
	}
	if (dwFlag&BIT30)  //自维护允许执行时间(小时数)(江苏）
	{
		p->bySearchHour = (BYTE)pPara[byI++];
	}
	if(byI == 0)
		return FALSE;
#endif
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_CfgWriteF38F39(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType)
{
	TSysCfg *p=&gSysCfg;
	TSysCfgEx *pex=&gSysCfgEx;
	BYTE byI=0,byJ;
 	if (byFn == 38)
 	{
		switch(byBigType)
		{
			case 3:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrTypeF3[bySmallType][byJ] = pPara[byI++];
 				}
			   break;
			case 4:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrTypeF4[bySmallType][byJ] = pPara[byI++];
 				}
				break;
			case 5:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrTypeF5[bySmallType][byJ] = pPara[byI++];
 				}
				break;
			case 1:
			case 2:
			case 6:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrTypeF6[bySmallType][byJ] = pPara[byI++];
 				}
				break;
		}
 			
 	}
 	if (byFn == 39)
 	{
		switch(byBigType)
		{
			case 3:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrType2F3[bySmallType][byJ] = pPara[byI++];
 				}
			   break;
			case 4:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrType2F4[bySmallType][byJ] = pPara[byI++];
 				}
				break;
			case 5:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrType2F5[bySmallType][byJ] = pPara[byI++];
 				}
				break;
			case 1:
			case 2:
			case 6:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					p->byUsrType2F6[bySmallType][byJ] = pPara[byI++];
 				}
				break;
		}
 	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_CfgWriteF38F39Ex(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType,BYTE byNum)
{
	TSysCfgEx *p=&gSysCfgEx;
	BYTE byI=0,byJ;
 	if (byFn == 38)
 	{
		for( byJ=0; byJ<33; ++byJ )
 		{
 			p->byArray1[byBigType][bySmallType][byJ] = pPara[byI++];
		}
		p->byArray1[byBigType][bySmallType][33]=byNum;
 	}
 	if (byFn == 39)
 	{
		for( byJ=0; byJ<33; ++byJ )
 		{
 			p->byArray2[byBigType][bySmallType][byJ] = pPara[byI++];
		}
		p->byArray2[byBigType][bySmallType][33]=byNum;
 	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_EX);
	return TRUE;
}

void sys_CfgWriteF91(BYTE *byLong,BYTE *byLat)
{
TSysCfgEx *p=&gSysCfgEx;

    memcpy(p->byLong,byLong,5);
	memcpy(p->byLat,byLat,5);
	FreshPara(FLAG_SYS_EX);
}

void sys_CfgReadF91(BYTE *byLong,BYTE *byLat)
{
TSysCfgEx *p=&gSysCfgEx;

    memcpy(byLong,p->byLong,5);
	memcpy(byLat,p->byLat,5);
}

BOOL sys_CfgReadEx(DWORD dwFlag,DWORD *pPara)
{
#if 0
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	for(byJ=9;byJ<17;byJ++)
	{
		if(dwFlag&(1<<byJ))
			pPara[byI++] = p->Sw2YK[byJ-9];
	}

	if (dwFlag&BIT19)
		pPara[byI++] = p->wCBRunFlag;
	if (dwFlag&BIT20)
		pPara[byI++] = p->dwSetTmTime;
	if (dwFlag&BIT21)
		pPara[byI++] = p->byCBPerdNum;
	if (dwFlag&BIT22)
	{
		for(byJ=0; byJ<24; ++byJ )
		{
			pPara[byI++] = p->wCBStartTm[byJ];	//第1~24个允许抄表时段开始时间
		}
	}
	if (dwFlag&BIT23)
	{
		for(byJ=0; byJ<24; ++byJ )
		{
			pPara[byI++] = p->wCBEndTm[byJ];	//第1~24个允许抄表时段结束时间
		}
	}
	if (dwFlag&BIT24)
	{
	   	pPara[byI++] = p->dwFlag_VoiceAlarm;
	}
#if(MUSER!=MAR_JIANG_XI)	
	if (dwFlag&BIT25)  //搜索持续时间（分钟）
	{
		pPara[byI++] = p->wSeachingTime;
	}
	if (dwFlag&BIT26)  //抄表时间(分钟)
	{
		pPara[byI++] = p->wWorkingTime;
	}
	if (dwFlag&BIT27)  //学习路由时间
	{
		pPara[byI++] = p->wLeaningTime;
	}
	if (dwFlag&BIT28)  //自维护定时任务启停标志(江苏）
	{
		pPara[byI++] = p->bySearchOnOff;
	}
	if (dwFlag&BIT29)  //自维护起始时间(4字节：预留|日|时|分)(江苏）
	{
		pPara[byI++] = 	p->dwSearchTime;
	}
	if (dwFlag&BIT30)  //自维护允许执行时间(小时数)(江苏）
	{
		pPara[byI++] = p->bySearchHour;
	}
#endif
	if(byI == 0)
		return FALSE;
#endif
	return TRUE;
}
BOOL sys_CfgReadF38F39(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;
	if (byFn == 38)
	{
	 switch(byBigType)
		{
			case 3:
			for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrTypeF3[bySmallType][byJ];
 				}
			   break;
			case 4:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrTypeF4[bySmallType][byJ];
 				}
				break;
			case 5:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrTypeF5[bySmallType][byJ];
 				}
				break;
			case 1:
			case 2:
			case 6:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrTypeF6[bySmallType][byJ];
 				}
				break;
		}
	}
	if (byFn == 39)
	{
	    switch(byBigType)
		{
			case 3:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrType2F3[bySmallType][byJ];
 				}
			   break;
			case 4:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrType2F4[bySmallType][byJ];
 				}
				break;
			case 5:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrType2F5[bySmallType][byJ];
 				}
				break;
			case 1:
			case 2:
			case 6:
				for( byJ=0; byJ<33; ++byJ )
 				{
 					pPara[byI++]=p->byUsrType2F6[bySmallType][byJ];
 				}
				break;
		}
	}
	if(byI == 0)
    	return FALSE;
	return TRUE;
}

BOOL sys_CfgReadF38F39Ex(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType)
{
TSysCfgEx *pEx=&gSysCfgEx;
BYTE byI=0,byJ;
	if (byBigType>=16)
	{
		byBigType=0;
	}
	if (bySmallType>=16)
	{
		bySmallType=0;
	}
	if (byFn == 38)
	{
		for( byJ=0; byJ<33; ++byJ )
 		{
 			pPara[byI++]=pEx->byArray1[byBigType][bySmallType][byJ];
 		}
		pPara[byI++]=pEx->byArray1[byBigType][bySmallType][33];
	}
	if (byFn == 39)
	{
	    for( byJ=0; byJ<33; ++byJ )
 		{
 			pPara[byI++]=pEx->byArray2[byBigType][bySmallType][byJ];
 		}
		pPara[byI++]=pEx->byArray2[byBigType][bySmallType][33];
	}
	if(byI == 0)
    	return FALSE;
	return TRUE;
}



/**************************************************************
 *	函 数 名 : sys_AnalogWrite
 *	函数功能 : 写直流模拟量参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byAnalogNo,--直流模拟量号
//				WORD wFlag,
//				BIT0--直流模拟量变比(X1000)，BIT1--直流模拟量上限、BIT2--直流模拟量下限
//				BIT3--直流模拟量冻结密度
//				BIT4--直流模拟量量程起始值
//				BIT5--直流模拟量量程终止值
//				DWORD *pPara
**************************************************************/
BOOL sys_AnalogWrite(BYTE byAnalogNo,WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if((byAnalogNo == 0)||(byAnalogNo > p->byAnalogNum))
		return FALSE;
	if(wFlag & BIT0)
		p->AnExCfg[byAnalogNo-1].wCoft	= (WORD)pPara[byI++];
	if(wFlag & BIT1)
		p->AnExCfg[byAnalogNo-1].wMax_Hg= (WORD)pPara[byI++];
	if(wFlag & BIT2)
		p->AnExCfg[byAnalogNo-1].wMin_Hg= (WORD)pPara[byI++];
	if(wFlag & BIT3)
		p->AnExCfg[byAnalogNo-1].byFrzInterval= (BYTE)pPara[byI++];
	if(wFlag & BIT4)
		p->AnExCfg[byAnalogNo-1].wZLStart= (WORD)pPara[byI++];
	if(wFlag & BIT5)
		p->AnExCfg[byAnalogNo-1].wZLEnd= (WORD)pPara[byI++];

	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_AnalogRead(BYTE byAnalogNo,WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if((byAnalogNo == 0)||(byAnalogNo > p->byAnalogNum))
		return FALSE;
	if(wFlag & BIT0)
		pPara[byI++]	= (DWORD)p->AnExCfg[byAnalogNo-1].wCoft;
	if(wFlag & BIT1)
		pPara[byI++]	= (DWORD)p->AnExCfg[byAnalogNo-1].wMax_Hg;
	if(wFlag & BIT2)
		pPara[byI++]	= (DWORD)p->AnExCfg[byAnalogNo-1].wMin_Hg;
	if(wFlag & BIT3)
	{
		pPara[byI]	= (DWORD)p->AnExCfg[byAnalogNo-1].byFrzInterval;
		if (0==pPara[byI])
		{//如果没冻结，缺省15分钟
			pPara[byI] = 1;
		}
		++byI;
	}
	if(wFlag & BIT4)
		pPara[byI++]	= (DWORD)p->AnExCfg[byAnalogNo-1].wZLStart;
	if(wFlag & BIT5)
		pPara[byI++]	= (DWORD)p->AnExCfg[byAnalogNo-1].wZLEnd;

	if(byI == 0)
		return FALSE;
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_HarmonyMaxWrite
 *	函数功能 : 谐波含有率上限
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwFlag,
//				BIT0--总畸变电压含有率上限(单位:0.01%),BIT1--奇次谐波电压含有率上限
//				BIT2--偶次谐波电压含有率上限，
//				BIT3-BIT21谐波电流有效值上限(单位:0.001A) BIT3:总; BIT4-BIT21: 2-19次
//				DWORD *pPara
**************************************************************/
BOOL sys_HarmonyMaxWrite(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if(dwFlag & BIT0)
		p->dwPer_Vxb0	= pPara[byI++];
	if(dwFlag & BIT1)
		p->dwPer_VxbJ	= pPara[byI++];
	if(dwFlag & BIT2)
		p->dwPer_VxbO	= pPara[byI++];
	for(byJ=3;byJ<22;byJ++)
	{
		if(dwFlag & (1<<byJ))
			p->Imaxxb[byJ-3]	= (WORD)pPara[byI++];
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}
/**************************************************************
 *	函 数 名 : sys_HarmonyMaxWriteEx
 *	函数功能 : 谐波含有率上限
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : wfg
 *	时    间 : 2008年4月25日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwFlag,
//				BIT0-17 2-19次谐波电压含有率上限 0.01%
//				DWORD *pPara
**************************************************************/
BOOL sys_HarmonyMaxWriteEx(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	for(byJ=0;byJ<18;byJ++)
	{
		if(dwFlag & (1<<byJ))
			p->dwPer_VxbLmt[byJ]	= pPara[byI++];
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}
BOOL sys_HarmonyMaxReadEx(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	for(byJ=0;byJ<18;byJ++)
	{
		if(dwFlag & (1<<byJ))
			pPara[byI++] = p->dwPer_VxbLmt[byJ];
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

BOOL sys_HarmonyMaxRead(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	if(dwFlag & BIT0)
		pPara[byI++]	= p->dwPer_Vxb0;
	if(dwFlag & BIT1)
		pPara[byI++]	= p->dwPer_VxbJ;
	if(dwFlag & BIT2)
		pPara[byI++]	= p->dwPer_VxbO;
	for(byJ=3;byJ<22;byJ++)
	{
		if(dwFlag & (1<<byJ))
			pPara[byI++]	= p->Imaxxb[byJ-3];
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}



/**************************************************************
 *	函 数 名 : sys_AlmCfgWrite
 *	函数功能 : 告警配置参数写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月12日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wFlag,
//				BIT0--判断断相、缺相时间(分)，BIT1--判断断相、缺相恢复时间(分)
//				BIT2--判断电压逆相序时间(分)，BIT3--判断电压逆相序恢复时间(分)
//				BIT4--判断电流反极性时间(分), BIT5--判断电流反极性恢复时间(分)
//				BIT6--电表时钟误差阀值(分),
//				BIT8--判断过负荷、电流过负荷、不平衡欠压过压恢复时间(分)
//				BIT9--电能量超差阈值(0.001) 
//              BIT10--电能表飞走阈值(0.001)(CM20090113广东定义成NN倍)
//				BIT11--电能表停走阈值(分) (CM20090113广东定义成00.00kWh)
//              BIT12--电能表校时阈值
//				BIT13--零序电流越限值 、BIT14--零序电流越限返回值
//				BIT15--零序电流越限告警时间、BIT16--零序电流越限告警返回时间
//				DWORD *dpPara
**************************************************************/
BOOL sys_AlmCfgWrite(DWORD dwFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
TMPSData *pgMP=gMPSData;

BYTE byI=0;
WORD wJ,wNo;
TMPStatus *pMPStatus;
TMPData2 *pData2;

	if(dwFlag & BIT6)
		p->wMin_MetTimeErr	= pPara[byI++];
	if(dwFlag & BIT9)
		p->nDD_MaxErr	= (int)pPara[byI++];
	if(dwFlag & BIT10)
	{
		p->nDD_FlyErr	= (int)pPara[byI++];
		for (wJ=MP_STARTNO; wJ<MAX_MP_NUM; ++wJ)
		{//飞走阀值修改，初始化测量点飞走状态
			wNo=MP2PubDev(wJ);
			if (wNo<MAX_MULTIMETER_NUM)
			{
				pData2 = &pgMP->mpData2[wNo];
				pData2->dwOldMetErrTime = 0;				
				pData2->dwOldMetErrDD	= 0;				
				pMPStatus = &pgMP->mpData1[wNo].MPStatus;
				pMPStatus->dwAlmFlagEx &= ~(1<<ALMNOEX_METFLAY);
				pMPStatus->dwAlmFlag &= ~BIT32_R1[ALMNO_METFLAY];
			}
		}
	}
	if(dwFlag & BIT11)
		p->wMin_MetStop	= pPara[byI++];
	if(dwFlag & BIT12)
		p->wSec_SetTimeMax	= pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_AlmCfgRead(DWORD dwFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(dwFlag & BIT6)
		pPara[byI++]	= p->wMin_MetTimeErr;
	if(dwFlag & BIT9)
		pPara[byI++]	= (WORD)p->nDD_MaxErr;
	if(dwFlag & BIT10)
		pPara[byI++]	= (WORD)p->nDD_FlyErr;
	if(dwFlag & BIT11)
		pPara[byI++]	= p->wMin_MetStop;
	if(dwFlag & BIT12)
		pPara[byI++]	= p->wSec_SetTimeMax;
	if(byI == 0)
		return FALSE;
	return TRUE;
}




/**************************************************************
 *	函 数 名 : sys_SetYK
 *	函数功能 : 设置遥控命令
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月4日
 *	返 回 值 : void
 *	参数说明 : BYTE bySwNo,
//				DWORD dwAlmTime,(分钟)
//				DWORD dwXDTime(分钟)
**************************************************************/
BOOL sys_SetYK(BYTE bySwNo,DWORD dwAlmTime,DWORD dwXDTime)
{
	return FALSE;
}

BOOL sys_CloseYK(BYTE bySwNo)
{
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_SetStatus
 *	函数功能 : 系统状态投入
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月4日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo,
//				0--保电投入
//				1--催费告警投入
//				2--允许终端与主站通话
//				3--终端剔除投入
//				4--允许终端主动上报
//				5--投运状态（投运/未投）(重庆)
//				6--允许终端对电表对时
//				DWORD dwArg0
**************************************************************/
void sys_SetStatus(DWORD dwNo,DWORD dwArg0)
{
TSysCfg *p=&gSysCfg;

	if(dwNo == 0)
	{
		p->wFlag_Ctrl	|= BIT0;
		p->dwMins_BD	= dwArg0;
		p->dwSecs_BDStart	= indw(MREG_Y2KSECS);	
	}
	else
		p->wFlag_Ctrl	|= (1<<dwNo);
	FreshPara(FLAG_SYS);
}

void sys_ClrStatus(DWORD dwNo,BYTE byFlag)
{
TSysCfg *p=&gSysCfg;

	p->wFlag_Ctrl	&= ~(1<<dwNo);
	FreshPara(FLAG_SYS);
}

BOOL sys_StatusIsOn(DWORD dwNo)
{
TSysCfg *p=&gSysCfg;

	return (p->wFlag_Ctrl & (1<<dwNo));
}



/**************************************************************
 *	函 数 名 : chinaInfoWrite
 *	函数功能 : 下发中文信息
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月4日
 *	返 回 值 : void
 *	参数说明 : BYTE byType,--中文信息类型
//				BYTE byBNo,--中文信息编号
//				char *pszInfo--汉字信息
**************************************************************/
void chinaInfoWrite(BYTE byType,BYTE byBNo,char *pszInfo, BYTE byLen )
{
int nInd=0;
TChinaInfo *pChinaInfo = &gpSysData->ChinaInfo[0][0];
	
	if (byType==1)
	{//重要信息
		pChinaInfo = &gpSysData->ChinaInfo[1][0];
	}
	if (byBNo!=0)
	{
		for( nInd=0; nInd<CHINA_INFO_MAX; ++nInd )
		{
			if (pChinaInfo[nInd].byBNo == byBNo)
			{//替换
				pChinaInfo[nInd].bRead	= 0;
				pChinaInfo[nInd].byBNo	= byBNo;
				memcpy(pChinaInfo[nInd].Info,pszInfo,min(byLen, 200));
				pChinaInfo[nInd].Info[min(byLen, 200)]= 0;	
				pChinaInfo[nInd].dwTime	= indw(MREG_Y2KSECS);
			//.	popInfoWrite(0,0,(DWORD)pChinaInfo[nInd].Info );
				break;
			}
		}
	}
	if (byBNo==0 || nInd==CHINA_INFO_MAX)
	{//编号为0,或没有找到相同编号，压栈处理
		for( nInd=CHINA_INFO_MAX-1; nInd>0; --nInd )
		{
			memcpy( &pChinaInfo[nInd], &pChinaInfo[nInd-1], sizeof(TChinaInfo) );
		}
		pChinaInfo[0].bRead	= 0;
		pChinaInfo[0].byBNo	= byBNo;
		memcpy(pChinaInfo[0].Info,pszInfo,min(byLen, 200));
		pChinaInfo[0].Info[min(byLen, 200)]= 0;	
		pChinaInfo[0].dwTime	= indw(MREG_Y2KSECS);
//.		popInfoWrite(0,0,(DWORD)pChinaInfo[0].Info );
	}
}

BYTE chinaInfoRead(BYTE byOffset,DWORD *pdwTime,BYTE *pbyType, BYTE *bRead, BYTE *pbyBNo,char *pszInfo)
{
BYTE byTmp=byOffset%CHINA_INFO_MAX;
TChinaInfo *pChinaInfo = &gpSysData->ChinaInfo[0][0];

	CHECKPTR(pbyType, 0);
	if (*pbyType==1)
	{//重要信息
		pChinaInfo = &gpSysData->ChinaInfo[1][0];
	}
	pChinaInfo[byTmp].bRead = 1;
	*pbyType = pChinaInfo[byTmp].byType;
	if (pbyBNo!=NULLP)
		*pbyBNo = pChinaInfo[byTmp].byBNo;
	if (pdwTime!=NULLP)
		*pdwTime = pChinaInfo[byTmp].dwTime;
	if (bRead!=NULLP)
		*bRead = pChinaInfo[byTmp].bRead;
	if (pszInfo!=NULLP)
		memcpy(pszInfo,pChinaInfo[byTmp].Info,200);
	return min( 200, strlen(pszInfo) );
}

/**************************************************************
 *	函 数 名 : sys_EKTmParaWrite
 *	函数功能 : 电控时段写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : TEkTM *pEkTM
**************************************************************/
BOOL sys_EKTmParaWrite(TEkTM *pEkTM)
{
TSysCfg *p=&gSysCfg;

	memcpy(&p->EkTM,pEkTM,sizeof(TEkTM));
	pulseFvWrite(pEkTM->Type_TM);
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_EKTmParaRead(TEkTM *pEkTM)
{
TSysCfg *p=&gSysCfg;

	memcpy(pEkTM,&p->EkTM,sizeof(TEkTM));
	return TRUE;
}

//读取新增表计数量（重庆规范）读取搜索到的表计数量（江苏规范）
BOOL newMeterNum_Read(WORD *pPara)
{
	pPara[0]=gpSysData->addNewMeterNum;
	return TRUE;
}

BYTE* strReverse( BYTE *pStr,BYTE byLen)
{
BYTE *start = pStr;
BYTE *left = pStr;
char ch;
	pStr += (byLen-1);
	while (left < pStr)
	{
		ch = *left;
		*left++ = *pStr;
		*pStr-- = ch;
	}
	return(start);
}

WORD getTaskExCfgNum(BYTE byType)
{
TSysCfgEx *pSysCfg = &gSysCfgEx;

	return pSysCfg->wCheckTimeTaskNum;
}
BOOL TaskExCfgSuccess(WORD wMetIndex,BYTE byType,BYTE *pBuf)
{
TSysCfgEx *pSysCfg = &gSysCfgEx;
BYTE byResult = 0;
	if( byType == 0 )
		byResult = 2;
	else
		byResult = 3;
    if (pSysCfg->meterTask[wMetIndex].byStatus >= byResult)
    {
	 	memcpy(pBuf,pSysCfg->meterTask[wMetIndex].byMeterNo,8);
		return TRUE;
	}
	return FALSE;
}
//BYTE byType  0 身份认证 1 电表对时
BOOL sys_CfgTaskEx(WORD byP1p2,BYTE byType,WORD wlen,BYTE *pBuf)
{ 
TSysCfgEx *pSysCfg = &gSysCfgEx;

	if(byType > 2) 
		return FALSE;
	if(byType == 1)
	{
		pSysCfg->wP0P1 = byP1p2;
    	pSysCfg->wTaskType = byType;
	}

	pSysCfg->wTaskLen[byType]  = wlen;
	memcpy(pSysCfg->byTaskContent[byType],pBuf,wlen);
	InversionBuf(wlen,pSysCfg->byTaskContent[byType]);//zs 13.4.8
	return TRUE;	
}
//BYTE byType  0 身份认证 1 电表对时
BOOL sys_CfgTaskMeterEx(BYTE byType,WORD wMetNum, BYTE *pBuf)
{
TSysCfgEx *pSysCfgEx = &gSysCfgEx;
WORD wInd = 0,wInd2 = 0;
WORD wNum1 = 0, wNum2 = 0,wMaxNum =0 ;
BYTE byAddr[8]={0};
BOOL FindSameMeterFlag=FALSE;
	
	if(byType >= 2) //任务类型错误
		return FALSE;
	memcpy(byAddr,pBuf,8);
	if((byType == 0) && (wMetNum==1))
	{
		if(byAddr[0]==0xAA && byAddr[1]==0xAA && byAddr[2]==0xAA && byAddr[3]==0xAA && byAddr[4]==0xAA && byAddr[5]==0xAA)
		{
			pBuf += 8;
			memcpy(pSysCfgEx->byAllMeterAuth,pBuf,32);
			InversionBuf(32,pSysCfgEx->byAllMeterAuth);//zs 13.4.9
			pBuf += 32;
			pSysCfgEx->byAAStatus = 1; //全AA
			//.FreshPara(FLAG_SYS);
			return TRUE;
		}
		else
			pSysCfgEx->byAAStatus = 0;			
	}

	wNum1 = pSysCfgEx->wCheckTimeTaskNum;
	FindSameMeterFlag=FALSE;
	for (wInd=0;wInd<wMetNum;wInd++)
	{
		FindSameMeterFlag=FALSE;
		for (wInd2=0;wInd2<wNum1;wInd2++)
		{
           if(0==memcmp(pBuf,pSysCfgEx->meterTask[wInd2].byMeterNo,8)) //有重复表号
			{//有一样的表号时，仅把秘钥拷过来，认证或校时数量不增加
				if(byType == 0)
				{//认证
					pBuf += 8;
					memcpy(pSysCfgEx->meterTask[wInd2].byAuth,pBuf,32);
					InversionBuf(32,pSysCfgEx->meterTask[wInd2].byAuth);//zs 13.4.8
					pSysCfgEx->byAAStatus=0;// lg chg
					pBuf += 32;
				}
				else
				{//校时
					pBuf+=8;
					memcpy(pSysCfgEx->meterTask[wInd2].byMeterKey,pBuf,32);
					InversionBuf(32,pSysCfgEx->meterTask[wInd2].byMeterKey);//zs 13.4.8
					pBuf += 32;
					pSysCfgEx->meterTask[wInd2].byStatus=1;
				}
				FindSameMeterFlag = TRUE;
				break;
			}//same      
		}
		if(FindSameMeterFlag==FALSE)
		{
			if(byType == 0)
			{//认证				
				if(pSysCfgEx->wAuthTaskNum>=MAX_METERTASK_NUM)
					return FALSE ;
				memcpy(pSysCfgEx->meterTask[pSysCfgEx->wAuthTaskNum].byMeterNo,pBuf,8);//拷贝表号
				pBuf += 8;
				memcpy(pSysCfgEx->meterTask[pSysCfgEx->wAuthTaskNum].byAuth,pBuf,32);//拷贝认证秘钥
				InversionBuf(32,pSysCfgEx->meterTask[pSysCfgEx->wAuthTaskNum].byAuth);//zs 13.4.8
				pBuf += 32;
				pSysCfgEx->wAuthTaskNum++;
				pSysCfgEx->byAAStatus=0;// lg chg
			}
			else
			{//校时
				 if(pSysCfgEx->wCheckTimeTaskNum>=MAX_METERTASK_NUM)
					return FALSE ;
				memcpy(pSysCfgEx->meterTask[pSysCfgEx->wCheckTimeTaskNum].byMeterNo,pBuf,8);//拷贝表号
				memcpy(pSysCfgEx->meterTask[pSysCfgEx->wCheckTimeTaskNum].byMeterKey,pBuf+8,32);//拷贝认证秘钥
				InversionBuf(32,pSysCfgEx->meterTask[pSysCfgEx->wCheckTimeTaskNum].byMeterKey);// zs 13.4.8
				pBuf = pBuf+40;
				pSysCfgEx->meterTask[pSysCfgEx->wCheckTimeTaskNum].byStatus = 1;
				pSysCfgEx->wCheckTimeTaskNum++;	
			}
		}
	}
	if( (pSysCfgEx->byAAStatus==1&&pSysCfgEx->wCheckTimeTaskNum>0) 
		|| (pSysCfgEx->byAAStatus==0 && (pSysCfgEx->wCheckTimeTaskNum>0) && (pSysCfgEx->wCheckTimeTaskNum==pSysCfgEx->wAuthTaskNum)) )
	{
		pSysCfgEx->byFinished = 1; //允许电表校时认证标志
		FreshPara(FLAG_SYS_EX);
	}
	return TRUE;
}
//zdzh
/**************************************************************
 *	函 数 名 : sys_CfgWriteEEx
 *	函数功能 : 
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : myk
 *	时    间 : 2013年10月24日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwFlag,
//				BIT0--
//				BIT1--
//				BIT2--
//				DWORD *pPara
**************************************************************/
BOOL sys_CfgWriteEEx(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

    if(dwFlag&BIT0)
		p->TdCJCfg.wTDMinGap = (WORD)pPara[byI++];
	if(dwFlag&BIT1)
		p->TdCJCfg.wTDMaxGap = (WORD)pPara[byI++];
	if(dwFlag&BIT2)
		p->TdCJCfg.wBETMLmt  = (WORD)pPara[byI++];
	if(dwFlag&BIT3)
		p->TdCJCfg.wTDSectLmt = (WORD)pPara[byI++];
	if(dwFlag&BIT4)
		p->TdCJCfg.wVOffLmt  = (WORD)pPara[byI++];
	if(dwFlag&BIT5)
		p->TdCJCfg.wVOnLmt  = (WORD)pPara[byI++];
	if(dwFlag&BIT6)
		p->TdCJCfg.byUpFlag = (BYTE)pPara[byI++];
	if(dwFlag&BIT7)
		p->TdCJCfg.byCJFlag = (BYTE)pPara[byI++];
	if(dwFlag&BIT8)
		p->TdCJCfg.byCJGap = (BYTE)pPara[byI++];
	if(dwFlag&BIT9)
		p->TdCJCfg.byTmLmt = (BYTE)pPara[byI++];
	if(dwFlag&BIT10)
		p->TdCJCfg.wMPCnt = (WORD)pPara[byI++];
	if(dwFlag&BIT11)
	{ //wbw 2014.10.21默认第一个测量点是公变考核测量点
		for( byJ=0; (byJ<p->TdCJCfg.wMPCnt+1)&&(byJ<6); byJ++ )
		{
			p->TdCJCfg.wMPNo[byJ] = (BYTE)pPara[byI++];
		}
	}	
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_CfgReadEEx(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

    if(dwFlag&BIT0)
		pPara[byI++] = p->TdCJCfg.wTDMinGap;
	if(dwFlag&BIT1)
		pPara[byI++] = p->TdCJCfg.wTDMaxGap;
	if(dwFlag&BIT2)
		pPara[byI++] = p->TdCJCfg.wBETMLmt;
	if(dwFlag&BIT3)
		pPara[byI++] = p->TdCJCfg.wTDSectLmt;
	if(dwFlag&BIT4)
		pPara[byI++] = p->TdCJCfg.wVOffLmt;
	if(dwFlag&BIT5)
		pPara[byI++] = p->TdCJCfg.wVOnLmt;
	if(dwFlag&BIT6)
		pPara[byI++] = p->TdCJCfg.byUpFlag;
	if(dwFlag&BIT7)
		pPara[byI++] = p->TdCJCfg.byCJFlag;
	if(dwFlag&BIT8)
		pPara[byI++] = p->TdCJCfg.byCJGap;
	if(dwFlag&BIT9)
		pPara[byI++] = p->TdCJCfg.byTmLmt;
	if(dwFlag&BIT10)
		pPara[byI++] = p->TdCJCfg.wMPCnt;
	if(dwFlag&BIT11)
	{
		if(p->TdCJCfg.wMPCnt+1) //wbw 2014.10.21默认第一个测量点是公变考核测量点
		{
			for( byJ=0; (byJ<p->TdCJCfg.wMPCnt+1)&&(byJ<6); byJ++)
				pPara[byI++] = p->TdCJCfg.wMPNo[byJ];
		}
	}	
	if(byI==0)
		return FALSE;
//	FreshPara(FLAG_SYS);
	return TRUE;
}
BOOL sys_CfgWriteIni(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
TSysCfgEx *pEx=&gSysCfgEx;
BYTE byI=0;
    if(dwFlag&BIT0)
	{
		p->byRouter &= ~pPara[byI];
		if(pPara[byI+1])
		p->byRouter |= pPara[byI];
		byI++;
	}
	if(dwFlag&BIT1)
	{
		pEx->dwBitConsole &= ~pPara[byI];
		if(pPara[byI+1])
			pEx->dwBitConsole |= pPara[byI];
		byI++;
	}
	if(byI==0)
		return FALSE;
	FreshPara(FLAG_SYS);
	FreshPara(FLAG_SYS_EX);
	return TRUE;
}
BOOL sys_CfgReadIni(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
TSysCfgEx *pEx=&gSysCfgEx;
BYTE byI=0;
	if(dwFlag&BIT0)
	{
		pPara[byI++] = p->byRouter;
	}
	if(dwFlag&BIT1)
	{
		pPara[byI++] = pEx->dwBitConsole;
	}
	if(byI==0)
		return FALSE;
	return TRUE;
}


#if(MUSER==MAR_ZHE_JIANG)
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CfgWriteJQDSEx
//	函数功能 : 精确对时参数设置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2014年12月26日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwFlag, BIT0-主站对终端
//				DWORD *pPara BIT1-对电表精确对时 
///////////////////////////////////////////////////////////////
BOOL sys_CfgWriteJQDSEx(DWORD dwFlag,DWORD *pPara)
{
TSysCfgEx *p=&gSysCfgEx;
BYTE byI=0,byJ;
    
	if(dwFlag&BIT0)
	{
		p->JQDSCfg.bySTEnFlag[0]	= (BYTE)pPara[byI++];
		p->JQDSCfg.bySTCyc[0]		= (BYTE)pPara[byI++];
		p->JQDSCfg.wSTS[0]			= (WORD)pPara[byI++];
		p->JQDSCfg.wSTE[0]			= (WORD)pPara[byI++];
		p->JQDSCfg.bySTTime_Min		= (BYTE)pPara[byI++];
		p->JQDSCfg.bySetTime_Count[0] = (BYTE)pPara[byI++];
		p->JQDSCfg.byRTCLmt[0]		= (BYTE)pPara[byI++];
		p->JQDSCfg.byMax_TSD		= (BYTE)pPara[byI++];
	}
	if(dwFlag&BIT1)
	{
		p->JQDSCfg.bySTEnFlag[1]	= (BYTE)pPara[byI++];
		p->JQDSCfg.bySTCyc[1]		= (BYTE)pPara[byI++];
		p->JQDSCfg.wSTS[1]			= (WORD)pPara[byI++];
		p->JQDSCfg.wSTE[1]			= (WORD)pPara[byI++];
		p->JQDSCfg.bySetTime_Count[1] = (BYTE)pPara[byI++];
		p->JQDSCfg.byRTCLmt[1]		= (BYTE)pPara[byI++];
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_EX);
	return TRUE;
}

BOOL sys_CfgReadJQDSEx(DWORD dwFlag,DWORD *pPara)
{
TSysCfgEx *p=&gSysCfgEx;
BYTE byI=0,byJ;
    if(dwFlag&BIT0)
	{
		pPara[byI++] = p->JQDSCfg.bySTEnFlag[0];
		pPara[byI++] = p->JQDSCfg.bySTCyc[0];
		pPara[byI++] = p->JQDSCfg.wSTS[0];
		pPara[byI++] = p->JQDSCfg.wSTE[0];
		pPara[byI++] = p->JQDSCfg.bySTTime_Min;
		pPara[byI++] = p->JQDSCfg.bySetTime_Count[0];
		pPara[byI++] = p->JQDSCfg.byRTCLmt[0];
		pPara[byI++] = p->JQDSCfg.byMax_TSD;
	}
	if(dwFlag&BIT1)
	{		
		pPara[byI++] = p->JQDSCfg.bySTEnFlag[1];
		pPara[byI++] = p->JQDSCfg.bySTCyc[1];
		pPara[byI++] = p->JQDSCfg.wSTS[1];
		pPara[byI++] = p->JQDSCfg.wSTE[1];
		pPara[byI++] = p->JQDSCfg.bySetTime_Count[1];
		pPara[byI++] = p->JQDSCfg.byRTCLmt[1];
	}
	if(byI==0)
		return FALSE;
	return TRUE;
}
#endif

//电能表事件分级上报相关 zhj 2014.7.21
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CfgWriteLeveleDI
//	函数功能 : 电能表分级数据参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2014年6月26日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLevel,（1~4）
//				DWORD dwDI 
///////////////////////////////////////////////////////////////
BOOL sys_CfgWriteLeveleDI(BYTE byDataType,DWORD dwDI,BYTE byLevel)
{
BYTE byI,byNN=(BYTE)(byDataType-1);
TSysCfg *p=&gSysCfg;

	if((byNN >= 4)||(byLevel>3))	
		return FALSE;
	for(byI=0;byI<28;byI++)
	{
		if(p->DI[byNN][byI] == dwDI)
		{
			p->DILevel[byNN][byI]	= byLevel;
			if(byLevel == 0)
				p->DI[byNN][byI]	= 0;
			break;
		}
	}
	if(byI >= 28)
	{
		for(byI=0;byI<28;byI++)
		{
			if(p->DI[byNN][byI] == 0)
			{				
				if(byLevel)
				{
					p->DILevel[byNN][byI]	= byLevel;
					p->DI[byNN][byI]	= dwDI;
				}
				break;
			}
		}
	}
	FreshPara(FLAG_SYS);
	return TRUE;
}	

BYTE sys_CfgReadTypeDINum(BYTE byDataType)
{
BYTE byI,byNN=(BYTE)(byDataType-1),byNum=0;
TSysCfg *p=&gSysCfg;

	if(byNN >= 4)
		return 0;
	for(byI=0;byI<28;byI++)
	{
		if(p->DI[byNN][byI])
		{
			byNum++;			
		}
	}	
	return byNum;
}

BOOL sys_CfgReadNoDI(BYTE byDataType,BYTE byNo,DWORD *pdwDI,BYTE *pbyLevel)
{
BYTE byNN=(BYTE)(byDataType-1);
TSysCfg *p=&gSysCfg;

	if((byNN >= 4)||((BYTE)(byNo-1) >= 28))
		return FALSE;
	*pdwDI		= p->DI[byNN][byNo-1];
	*pbyLevel	= p->DILevel[byNN][byNo-1];
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CfgEventCJPara
//	函数功能 : 配置事件周期采集参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2014年6月27日
//	返 回 值 : BOOL
//	参数说明 : BYTE byEventLevel,(1~3)
//				BYTE byPeriod,
//				BYTE byUnit
///////////////////////////////////////////////////////////////
BOOL sys_CfgEventCJPara(BYTE byEventLevel,BYTE byPeriod,BYTE byUnit)
{
BYTE byI=(BYTE)(byEventLevel-1);
TSysCfg *p=&gSysCfg;

	if(byI >= 3)
		return FALSE;
	p->awEventCjUnit[byI]	= MW(byPeriod,byUnit);
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_ReadEventCJPara(BYTE byEventLevel,BYTE *pbyPeriod,BYTE *pbyUnit)
{
BYTE byI=(BYTE)(byEventLevel-1);
TSysCfg *p=&gSysCfg;

	if(byI >= 3)
		return FALSE;

	*pbyPeriod	= HIBYTE(p->awEventCjUnit[byI]);
	*pbyUnit	= LOBYTE(p->awEventCjUnit[byI]);
	return TRUE;
}
#endif
