///////////////////////////////////////////////////////////////
//	文 件 名 :sysPara.c
//	文件功能 :终端通用参数接口
//	作    者 : jjy
//	创建时间 : 2007年11月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

extern TSysData *gpSysData;
extern void InversionBuf(DWORD BufLen, BYTE *pBuf);
extern BOOL ZBSetMPSFlag(WORD wMPNo,BYTE byCJType);

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CfgApp
//	函数功能 : 配置应用程序
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月17日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL sys_CfgApp(BYTE *pBuf)
{
WORD Addr[]={EEPROM_SYSAPPCFG,(EEPROM_BAK_OFFSET+EEPROM_SYSAPPCFG)};
WORD wCalCrc;
BYTE byI,Buf[4];

	for(byI=0;byI<2;byI++)
	{
		if(eepromWrite(Addr[byI],pBuf,60))
		{//读出数据体
			wCalCrc	= Crc16(0x6203,pBuf,60);
			Buf[0]	= Buf[2]	= LOBYTE(wCalCrc);
			Buf[1]	= Buf[3]	= HIBYTE(wCalCrc);	
			eepromWrite(Addr[byI],Buf,4);
		}
	}
	//更新内存配置
	memcpy(&Var.AppCfg,pBuf,60);
	return TRUE;	
}

BOOL sys_InitAppCfg(BYTE *pBuf)
{
WORD Addr[]={EEPROM_SYSAPPCFG,(EEPROM_BAK_OFFSET+EEPROM_SYSAPPCFG)};
WORD wCrc,wCrc2,wCalCrc;
BYTE byI,Buf[4];

	for(byI=0;byI<2;byI++)
	{
		if(eepromRead(Addr[byI],60,pBuf))
		{//读出数据体
			wCalCrc	= Crc16(0x6203,pBuf,60);
			if(eepromRead((WORD)(Addr[byI]+60),4,Buf))
			{
				wCrc	= MW(Buf[1],Buf[0]);
				wCrc2	= MW(Buf[3],Buf[2]);
				if((wCrc == wCrc2) && (wCalCrc == wCrc))
					return TRUE;
			}			
		}
	}
	return FALSE;	
}

/**************************************************************
 *	函 数 名 : sys_IPPortWrite
 *	函数功能 : 主站IP地址和端口写
 *	处理过程 : 
 *	备    注 : 对南网终端电话号码等通信参数直接转换为IP、端口存贮，
 *				由上行模块决定如何使用参数
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wFlag,
//				BIT0--主用IP、BIT1--主用端口、BIT2--备用IP、BIT3--备用端口
//			    BIT4--网关IP、BIT5--网关端口、BIT6--代理IP、BIT7--代理端口
//				BIT8--备用IP2、BIT9--备用端口2 
//				BIT10--本地IP BIT11-本地侦听端口
//				BIT12--子网掩码 
//				DWORD *pPara
**************************************************************/
BOOL sys_IPPortWrite(WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->dwIP	= pPara[byI++];
	if(wFlag & BIT1)
		p->wPortNo= (WORD)pPara[byI++];
	if(wFlag & BIT2)
		p->dwIP_Bak	= pPara[byI++];
	if(wFlag & BIT3)
		p->wPortNo_Bak	= (WORD)pPara[byI++];
	if(wFlag & BIT4)
		p->dwIP_Gate	= pPara[byI++];
	if(wFlag & BIT6)
		p->dwIP_Proxy	= pPara[byI++];
	if(wFlag & BIT7)
		p->wPortNo_Proxy= (WORD)pPara[byI++];
	if(wFlag & BIT8)
		p->dwIP_Bak2	= pPara[byI++];
	if(wFlag & BIT9)
		p->wPortNo_Bak2	= (WORD)pPara[byI++];
	if(wFlag & BIT10)
		p->dwNetLIP		= pPara[byI++];
	if(wFlag & BIT11)
		p->wLocalPort	= (WORD)pPara[byI++]; //bit13换位
	if(wFlag & BIT12)
		p->dwNetLMask	= pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_IPPortRead(WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pPara[byI++]	= p->dwIP;
	if(wFlag & BIT1)
		pPara[byI++]	= (WORD)p->wPortNo;
	if(wFlag & BIT2)
		pPara[byI++]	= p->dwIP_Bak;
	if(wFlag & BIT3)
		pPara[byI++]	= (WORD)p->wPortNo_Bak;
	if(wFlag & BIT4)
		pPara[byI++]	= p->dwIP_Gate;
	if(wFlag & BIT6)
		pPara[byI++]	= p->dwIP_Proxy;
	if(wFlag & BIT7)
		pPara[byI++]	= (WORD)p->wPortNo_Proxy;
	if(wFlag & BIT8)
		pPara[byI++]	= p->dwIP_Bak2;
	if(wFlag & BIT9)
		pPara[byI++]	= (WORD)p->wPortNo_Bak2;
	if(wFlag & BIT10)
		pPara[byI++]	= p->dwNetLIP;
	if(wFlag & BIT11)
		pPara[byI++]	= p->wLocalPort;
	if(wFlag & BIT12)
		pPara[byI++]	= p->dwNetLMask;

	if(byI == 0)
		return FALSE;
	return TRUE;
}

/**************************************************************
 *	函 数 名 : sys_APNParaWrite
 *	函数功能 : 设置APN相关参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wFlag,
//				BIT0--APN、BIT1--APN用户名、BIT2--APN登录密码
//				char *pPara (每个标志32个字节)
**************************************************************/
BOOL sys_APNParaWrite(WORD wFlag,char *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(p->APN,&pPara[0],16);
		p->APN[16]	= 0;
		byI++;
	}
	if(wFlag & BIT1)
	{
		memcpy(p->LogUser,&pPara[byI*32],32);
		p->LogUser[32]	= 0;
		byI++;
	}
	if(wFlag & BIT2)
	{
		memcpy(p->LogPswd,&pPara[byI*32],32);
		p->LogPswd[32]	= 0;
		byI++;
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_APNParaRead(WORD wFlag,char *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(&pPara[0],p->APN,16);
		byI++;
	}
	if(wFlag & BIT1)
	{
		memcpy(&pPara[byI*32],p->LogUser,32);
		byI++;
	}
	if(wFlag & BIT2)
	{
		memcpy(&pPara[byI*32],p->LogPswd,32);
		byI++;
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_SysParaWrite
//	函数功能 : 写终端相关参数
//	处理过程 : 
//	备    注 : 
//			BIT0--心跳间隔(分钟)、BIT1--掉线后重拨间隔(秒)、
//			BIT2--日最大重拨次数、BIT3--TCP、UDP模式（1为UDP）
//			BIT4--虚拟专网工作模式（0-混合，1-客户，2-服务）、BIT5--终端行政区码(BCD码)
//			BIT6--终端地址 BIT7-有线网络IP地址获取方式
//			BIT8-消息认证方案号,BIT9-密码认证方案参数,BIT10-遥信属性参数(每位代表1路遥信)
//			BIT11--直流模拟量接入参数
//			BIT12--MAC地址,BIT13--MAC地址高字节,BIT14--心跳帧时标开关
//	作    者 : jiangjy
//	时    间 : 2015年3月28日
//	返 回 值 : BOOL
//	参数说明 : WORD wFlag,
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL sys_SysParaWrite(WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->byMin_Tick	= (BYTE)pPara[byI++];
	if(wFlag & BIT1)
		p->wSecs_ReDialInterval	= (WORD)pPara[byI++];
	if(wFlag & BIT2)
		p->byMaxReDialNum	= (BYTE)pPara[byI++];	
	if(wFlag & BIT3)
	 	p->byTCPUDPMode	= (BYTE)pPara[byI++];
	if(wFlag & BIT4)
		p->byVMode		= (BYTE)pPara[byI++];
	if(wFlag & BIT5)
		p->dwCityCode	= pPara[byI++];
	if(wFlag & BIT6)
		p->dwFKAddr		= pPara[byI++];
	if(wFlag & BIT7)
		p->byIPMode		= (BYTE)pPara[byI++];
	if(wFlag & BIT8)
		p->byPSWDNo		= (BYTE)pPara[byI++];
	if(wFlag & BIT9)
		p->wPSWD		= (WORD)pPara[byI++];
	if(wFlag & BIT10)
		p->byFlag_YXType= (BYTE)pPara[byI++];
	if(wFlag & BIT11)
		p->dwAnalogValid= (BYTE)pPara[byI++];
	if(wFlag & BIT12)
		p->dwMAC		= pPara[byI++];
	if(wFlag & BIT13)
		p->wMACEx		= (WORD)pPara[byI++];
	if(wFlag & BIT14)
		p->byHreatTPFlag = (BYTE)pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_SysParaRead(WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pPara[byI++]	= p->byMin_Tick;
	if(wFlag & BIT1)
		pPara[byI++]	= p->wSecs_ReDialInterval;
	if(wFlag & BIT2)
		pPara[byI++]	= p->byMaxReDialNum;	
	if(wFlag & BIT3)
	 	pPara[byI++]	= p->byTCPUDPMode;
	if(wFlag & BIT4)
		pPara[byI++]	= p->byVMode;
	if(wFlag & BIT5)
		pPara[byI++]	= p->dwCityCode;
	if(wFlag & BIT6)
		pPara[byI++]	= p->dwFKAddr;
	if(wFlag & BIT7)
		pPara[byI++]	= p->byIPMode;
	if(wFlag & BIT8)
		pPara[byI++]	= p->byPSWDNo;
	if(wFlag & BIT9)
		pPara[byI++]	= p->wPSWD;
	if(wFlag & BIT10)
		pPara[byI++]	= p->byFlag_YXType;
	if(wFlag & BIT11)
		pPara[byI++]	= p->dwAnalogValid;
	if(wFlag & BIT12)
		pPara[byI++]	= p->dwMAC;
	if(wFlag & BIT13)
		pPara[byI++]	= p->wMACEx;
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_SysParaWriteEx
//	函数功能 : 扩充系统配置参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月28日
//	返 回 值 : BOOL
//	参数说明 : DWORD wFlag,BIT0-月最大流量,BIT1-液晶密码
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL sys_SysParaWriteEx(DWORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
#if(MD_CSG2015)
		p->dwMaxMonFlow	= pPara[byI++];
#else
		p->dwMaxMonFlow	= pPara[byI++];
#endif		
	}		
	if(wFlag & BIT1)
		p->dwLcdPass	= pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_SysParaReadEx(DWORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
#if(MD_CSG2015)
		pPara[byI++]	= p->dwMaxMonFlow;
#else
		pPara[byI++]	= p->dwMaxMonFlow;
#endif
	}	
	if(wFlag & BIT1)
		pPara[byI++]	= p->dwLcdPass;
	if(byI == 0)
		return FALSE;	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_AnalogAdd
//	函数功能 : 向系统中添加一个模拟量
//	处理过程 : 
//	备    注 : 目前无对应硬件实现
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : BYTE byAnalogNo,
//				BYTE byYCType,
//				WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL sys_AnalogAdd(BYTE byAnalogNo,BYTE byYCType,WORD wMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	if((BYTE)(byAnalogNo-1) >= MAX_ANALOG_NUM)
		return FALSE;
	pSysCfg->AnalogCfg[byAnalogNo-1].byYCType	= byYCType;
	pSysCfg->AnalogCfg[byAnalogNo-1].wMPNo		= wMPNo;
	if(wMPNo == 0)
	{
		pSysCfg->dwAnalogValid		&= (1<<(byAnalogNo-1));
	}
	else
		pSysCfg->dwAnalogValid		|= (1<<(byAnalogNo-1));
	FreshPara(FLAG_SYS);	
	return TRUE;
}

BOOL sys_AnalogCfgRead(BYTE byAnalogNo,WORD *pwMPNo,BYTE *pbyYCType)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byAnalogNo-1) >= MAX_ANALOG_NUM)
		return FALSE;
	*pwMPNo		= pSysCfg->AnalogCfg[byAnalogNo-1].wMPNo;
	*pbyYCType	= pSysCfg->AnalogCfg[byAnalogNo-1].byYCType;
	return ((pSysCfg->dwAnalogValid&(1<<(byAnalogNo-1))) != 0);
}

void sys_SetAnalogNum(BYTE byMaxNum)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	pSysCfg->byAnalogNum	= byMaxNum;
	FreshPara(FLAG_SYS);
}

BYTE sys_GetAnalogNum(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->byAnalogNum;
}

DWORD sys_GetAnalogValid(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->dwAnalogValid;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_PulsAdd
//	函数功能 : 加入一个脉冲
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : BYTE byPulsNo,
//				BYTE byDDType,
//				WORD wConst,
//				WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL sys_PulsAdd(BYTE byPulsNo,BYTE byDDType,WORD wConst,WORD wMPNo)
{
#if(MAX_PULSE_INPUT)
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byPulsNo-1) >= MAX_PULSE_INPUT)
		return FALSE;
	pSysCfg->PulsCfg[byPulsNo-1].byDDType	= byDDType;
	pSysCfg->PulsCfg[byPulsNo-1].wConst		= wConst;
	pSysCfg->PulsCfg[byPulsNo-1].wMPNo		= wMPNo;
	if(wMPNo == 0)
	{//删除测量点
		pSysCfg->dwPulseValid	&= 1<<(byPulsNo-1);
	}
	else
		pSysCfg->dwPulseValid	|= 1<<(byPulsNo-1);
	FreshPara(FLAG_SYS);	
	return TRUE;
#else
	return FALSE;
#endif
}

BOOL sys_PulsCfgRead(BYTE byPulsNo,WORD *pwMPNo,BYTE *pbyDDType,WORD *pwConst)
{
#if(MAX_PULSE_INPUT)
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byPulsNo-1) >= MAX_PULSE_INPUT)
		return FALSE;
	*pbyDDType	= pSysCfg->PulsCfg[byPulsNo-1].byDDType;
	*pwConst	= pSysCfg->PulsCfg[byPulsNo-1].wConst;
	*pwMPNo		= pSysCfg->PulsCfg[byPulsNo-1].wMPNo;
	return ((pSysCfg->dwPulseValid&(1<<(byPulsNo-1))) != 0);
#else
	return FALSE;
#endif
}

void sys_SetPulseNum(BYTE byMaxNum)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	pSysCfg->byPulsNum	= byMaxNum;
	FreshPara(FLAG_SYS);
}

BYTE sys_GetPulseNum(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->byPulsNum;
}

DWORD sys_GetPulseValid(void)
{
#if(MAX_PULSE_INPUT)	
TSysCfg *pSysCfg=&gSysCfg;

	return pSysCfg->dwPulseValid;
#else
	return 0;
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CfgDwnPort
//	函数功能 : 配置下行端口
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : BYTE byPortNo,1-交采，2-485_1,3-485_2,4-载波端口
//				BYTE byPortContrl,
//				   BIT1、BIT0	0~3对应数据位5~8,BIT2~0/1偶检验/奇校验，BIT3-0/1无/有检验,BIT5、BIT4-00(1停止位)、01(1.5位停止位) 10(2位停止位)
//
//				DWORD dwPortRate,
//				BYTE byFunc
///////////////////////////////////////////////////////////////
BOOL sys_CfgDwnPort(BYTE byPortNo,BYTE byPortContrl,DWORD dwPortRate,BYTE byFunc)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	if((BYTE)(byPortNo-1) >= MAX_DWONPORT_NUM)
		return FALSE;
    pSysCfg->PortSetCfg[byPortNo-1].byPortNo	= byPortNo;
	pSysCfg->PortSetCfg[byPortNo-1].byPortContrl= byPortContrl;
	pSysCfg->PortSetCfg[byPortNo-1].dwPortRate	= dwPortRate;
	pSysCfg->PortSetCfg[byPortNo-1].byFunc		= byFunc;
#if(MD_CSG2015)	
	if(byFunc == 2)
	{//645规约
#if(MJC_NULL != MTP_JC)	
		AddSDLT645ToPort(byPortNo);
#endif
	}
	else if((byFunc == 1)||(byFunc == 3))
	{//级联及从站规约
		AddCSG2015ToPort(byPortNo);
	}
#endif
	FreshPara(FLAG_SYS);		
	return TRUE;
}

BOOL sys_GetDwnPortCfg(BYTE byPortNo,TPortSetCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	if((BYTE)(byPortNo-1) >= MAX_DWONPORT_NUM)
		return FALSE;
	memcpy(pCfg,&pSysCfg->PortSetCfg[byPortNo-1],sizeof(TPortSetCfg));
	return TRUE;
}
#if(MAX_YK_NUM)
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_Yk2LC
//	函数功能 : 根据遥控开关号得到实际的轮次号
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月18日
//	返 回 值 : BYTE
//	参数说明 : BYTE byYKNo
///////////////////////////////////////////////////////////////
BYTE sys_Yk2LC(BYTE byYKNo)
{
BYTE bySWNo=byYKNo;
#if(MD_CSG2015)
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
	
	for(byI=0;byI<MAX_YK_NUM;byI++)	
	{
		//存的轮次号从2开始。。有点混乱
		if((pSysCfg->Sw2YK[byI]-1) == byYKNo)
		{
			bySWNo	= (BYTE)(byI+1);
			break;
		}
	}
#endif
	return	bySWNo;
}

BYTE sys_LC2Yk(BYTE bySWNo)
{
BYTE byYKNo=bySWNo;
#if(MD_CSG2015)
TSysCfg *pSysCfg=&gSysCfg;
	
	if((BYTE)(pSysCfg->Sw2YK[bySWNo-1]-1) < MAX_YK_NUM)
		byYKNo	= (BYTE)(pSysCfg->Sw2YK[bySWNo-1]-1);
#endif
	return	byYKNo;
}
#endif
#if(MT_MODULE!=MT_DF6203_JZQ)
/**************************************************************
 *	函 数 名 : sys_PKTmParaWrite
 *	函数功能 : 功控时段写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月2日
 *	返 回 值 : BOOL
 *	参数说明 : 
//				byNo	-- 时段序列
//				TPkTM *pPkTM
**************************************************************/
BOOL sys_PKTmParaWrite(BYTE byNo,TPkTM *pPkTM)
{
TSysCfg *p=&gSysCfg;
BYTE byI;

	if((BYTE)(byNo-1) >= 4)
		return FALSE;
	byI	= byNo-1;
	memcpy(&p->PkTM[byI],pPkTM,sizeof(TPkTM));
	FreshPara(FLAG_SYS);
	return TRUE;
}

BOOL sys_PKTmParaRead(BYTE byNo,TPkTM *pPkTM)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if((BYTE)(byNo-1) >= 4)
		return FALSE;
	byI	= byNo-1;
	memcpy(pPkTM,&p->PkTM[byI],sizeof(TPkTM));
	return TRUE;
}
#endif
