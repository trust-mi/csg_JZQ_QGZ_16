///////////////////////////////////////////////////////////////
//	文 件 名 : dbf.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

#define DELAY_PARASAVE		60000		//参数存贮延时(1分钟)
extern void WriteBaseCfg(void);			//系统基本参数写
extern void WriteCSGSystem(void);
extern void WriteGDWSystem(void);
extern void WriteCSGTaskCfgs(void);
extern void WriteGDWTaskCfgs(void);
extern void WriteCSGMPCfgs(void);
extern void WriteGDWMPCfgs(void);
extern void CSGSaveTaskInfo(void);
static DWORD gdwFlag_FKFileSave=0;
static DWORD dwParaFreshTime=0;	//参数刷新时间
extern void InitSysParas(BYTE byType);
extern void ClearFKEvent(void);
extern void FreshIDPara(BOOL bThisTime);
extern void FreshIDPara_CSG(BOOL bThisTime);
extern void MDByte2DWW(BYTE* pBuf, DWORD* pdwAddr, WORD* pwAddrEx);
extern void MDDWW2Byte(DWORD dwAddr, WORD wAddrEx,BYTE* pBuf);
extern BOOL IsVirtualMP(DWORD dwAddr,WORD wAddrEx);
extern TMP *pGetVirtualMP(BYTE CLL[6]);
extern BOOL IsExistCLL(BYTE CLL[6]);
extern TMP *pGetMPEx(DWORD dwAddr, WORD wAddrEx);
extern TSysData *gpSysData;
extern WORD gWPortStat;

///////////////////////////////////////////////////////////////
//	函 数 名 : IsVipMP
//	函数功能 : 判断一个测量点号是否是重点用户
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年7月8日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL IsVipMP(WORD wMPNo)
{
#if(MAX_ZBMULTIMETER_NUM)	
TSysCfg *pSysCfg=&gSysCfg;
WORD wIndex;
	
	
	for(wIndex=0;wIndex<MAX_ZBMULTIMETER_NUM;wIndex++)
	{
		if(pSysCfg->awVipDev[wIndex] == wMPNo)
			return TRUE;
	}
#endif
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MP2VipDev
//	函数功能 : 根据测量点号找到重点用户内部序号
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年4月26日
//	返 回 值 : WORD
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
WORD MP2VipDev(WORD wMPNo)
{
#if(MAX_ZBMULTIMETER_NUM)
TSysCfg *pCfg=&gSysCfg;
WORD wI;

	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		if(pCfg->awVipDev[wI] == wMPNo)
			return wI;
	}
#endif
	return 0xFFFF;
}

WORD VipDev2MP(WORD wI)
{
#if(MAX_ZBMULTIMETER_NUM)
TSysCfg *pCfg=&gSysCfg;
	
	if(wI < MAX_ZBMULTIMETER_NUM)
		return pCfg->awVipDev[wI];
#endif
	return 0xFFFF;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MP2PubDev
//	函数功能 : 根据公变测量点号找到数据存贮的内部序号
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年4月26日
//	返 回 值 : WORD
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
WORD MP2PubDev(WORD wMPNo)
{
TSysCfg *pCfg=&gSysCfg;
WORD wI;
	
	if(!mp_IsValid(wMPNo))//防止终端采集电能表时，液晶修改测量点为无效，存储时出现指针无效而死机
		return 0xFFFF;
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if(pCfg->awPubDev[wI] == wMPNo)
			return wI;
	}
	return 0xFFFF;
}

WORD PubDev2MP(WORD wNo)
{
TSysCfg *pCfg=&gSysCfg;
	
	if(wNo >= MAX_MULTIMETER_NUM)
		return 0xFFFF;
	return pCfg->awPubDev[wNo];
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsMeter
//	函数功能 : 判断测量点是否是电表
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
//					BYTE *pbyType, 0-485表,1-载波表
//					BYTE *pMeterType 0-07表，1-97表 2~..-其他
///////////////////////////////////////////////////////////////
BOOL IsMeter(WORD wMPNo,BYTE *pbyType,BYTE *pMeterType)
{
TMP *pMP=pGetMP(wMPNo);	

	if(!mp_IsValid(wMPNo))
		return FALSE;
	if(pMP->byType != MP_METER) 
		return FALSE;
	if((pMP->Cfg.Met.wDrvID < 10) || (pMP->Cfg.Met.wDrvID > 50))
		return FALSE;

	if(pMP->Cfg.Met.byPortNo <= PORT_ZB)
	{
		if(NULLP != pbyType)
		{
			if(pMP->Cfg.Met.byPortNo != PORT_ZB)
				*pbyType	= 0;
			else
				*pbyType	= 1;
		}
		if(NULLP != pMeterType)
		{
#if(MUSER == MAR_GUI_ZHOU)
			return FALSE;
#endif
			if(IsDlt645_07(pMP->Cfg.Met.wDrvID))
				*pMeterType	= 0;
			else if(IsDlt645_97(pMP->Cfg.Met.wDrvID)) 				
				*pMeterType	= 1;
			else
				*pMeterType	= 2;
		}
		return TRUE;
	}	
	return FALSE;
}

/**************************************************************
 *	函 数 名 : GetMetIdleNo
 *	函数功能 : 取一个未占用的电表/交采排序号
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月8日
 *	返 回 值 : BYTE
 *	参数说明 : void
**************************************************************/
WORD GetMetIdleNo(WORD wMPNo)  
{
TSysCfg *pCfg=&gSysCfg;
WORD wNo;
TMP *pMP;
	
	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return 0xFFFF;
	pMP	= pGetMP(wMPNo); //测量点号已经存在 LCD
	if(pMP->byValid)
	{
		if((WORD)(pMP->Cfg.Met.wNo-1) < MAX_MP_NUM)
			return pMP->Cfg.Met.wNo;
	}	
	//找到一个空闲的
	if((WORD)(pCfg->MetNoMP[wMPNo-MP_STARTNO]-MP_STARTNO) >= MAX_MP_NUM)
		return (WORD)(wMPNo+1-MP_STARTNO);
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		if ((WORD)(pCfg->MetNoMP[wNo]-MP_STARTNO) >= MAX_MP_NUM)
			return (WORD)(wNo+1);
	}
	return 0xFFFF;
}

static DWORD GetMetPortID(TMetCfg *pMetCfg)
{
TPort *pPort=gpPort; 
TSerialCfg *pSerCfg;
WORD wNo;
WORD wBaud;
BYTE byCharSize;
DWORD dwFlags;	

	for(wNo=0;wNo<Var.wPortNum;wNo++,pPort++)
	{
		if(!pPort->bOpenFlag)
			continue;
		if(HLBYTE(pPort->Cfg.dwID) != pMetCfg->byPortNo)
			continue;
		//载波口不需判断驱动要
		if(pMetCfg->byPortNo == PORT_ZB)
			return pPort->Cfg.dwID;
		if(pPort->Cfg.wDriverID != pMetCfg->wDrvID)
			continue;
		pSerCfg	= &pPort->Cfg.Cfg.SerialCfg;
		if (pMetCfg->dwBaud == 0)
		{
			GetGyComInfo(pMetCfg->wDrvID,&wBaud,&byCharSize,&dwFlags); //qinghai
		}
		else
			wBaud	= (WORD)pMetCfg->dwBaud;
		if(((WORD)pSerCfg->dwBaud	== wBaud)
			&&(pSerCfg->dwFlags	== pMetCfg->dwFlags)&&(pSerCfg->byCharSize == pMetCfg->byCharSize))
			return pPort->Cfg.dwID;
	}
	return 0xFFFFFFFF;
}

static BOOL MakeMetPortCfg(TMetCfg *pMetCfg,TPortCfg *pPortCfg)
{
BYTE byLinkNo;
WORD wNo;
TPort *pPort=gpPort; 
DWORD dwPortID;
WORD wBaud;
BYTE byCharSize;
DWORD dwFlags;	

	memset(pPortCfg,0,sizeof(TPortCfg));
	pPortCfg->RetryCnt	= 2;	
	pPortCfg->wDriverID	= pMetCfg->wDrvID;	
	pPortCfg->dwCtrl	= 1;
	if (pMetCfg->dwBaud==0)
	{
		GetGyComInfo(pMetCfg->wDrvID,&wBaud,&byCharSize,&dwFlags); //qinghai
	}
	else
		wBaud	= (WORD)pMetCfg->dwBaud;
	pPortCfg->Cfg.SerialCfg.dwBaud		= wBaud;//波特率
	pPortCfg->Cfg.SerialCfg.byCharSize	= pMetCfg->byCharSize;
	pPortCfg->Cfg.SerialCfg.dwFlags		= pMetCfg->dwFlags;
	for(byLinkNo=1;byLinkNo<32;byLinkNo++)
	{
		dwPortID	= MDW(MPT_SERIAL,pMetCfg->byPortNo,byLinkNo,0);
		pPort		= gpPort;
		for(wNo=0;wNo<Var.wPortNum;wNo++,pPort++)
		{
			if(!pPort->bOpenFlag)
				continue;
			if(pPort->Cfg.dwID == dwPortID)
				break;
		}
		if(wNo >= Var.wPortNum)
		{
			pPortCfg->dwID	= dwPortID;
			DF_sprintf(pPortCfg->szName,"连接%d",byLinkNo);
			return TRUE;
		}
	}
	return FALSE;
}

static void FreshMetInfo(DWORD dwPortID)
{
TTask *pTask=gpTask;
TPort *pPort;
WORD wNo;

	for(wNo=0;wNo<Var.wTaskNum;wNo++,pTask++)
	{
		if((!pTask->bValid)||(pTask->hPort == NULLP))
			continue;
		pPort	= (TPort *)pTask->hPort;
		if(pPort->Cfg.dwID == dwPortID)
		{
			pTask->dwFlag_Ctrl	|= (FLAG_TK_PORT | FLAG_TK_GYDBASE);
			break;
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DB_AddMeter
//	函数功能 : 更新数据库中电表
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL DB_AddMeter(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
TPortCfg PortCfg;
DWORD dwPortID;
	
	if((pMP->Cfg.Met.byPortNo > 0)&&(pMP->Cfg.Met.byPortNo < PORT_ZB))
	{
		dwPortID	= GetMetPortID(&pMP->Cfg.Met);
		if(dwPortID == 0xFFFFFFFF)
		{//无同种类型连接			
			if(MakeMetPortCfg(&pMP->Cfg.Met,&PortCfg))
			{
				pMP->dwPortID	= PortCfg.dwID;
				PT_AddPort(&PortCfg);
			}
		}
		else
		{//该端口驱动已经存在
			pMP->dwPortID = dwPortID;		
			FreshMetInfo(pMP->dwPortID);
		}
	}
	else if(pMP->Cfg.Met.byPortNo == PORT_ZB)
	{
		pMP->dwPortID = MDW(MPT_SERIAL,PORT_ZB,1,0);
		FreshMetInfo(pMP->dwPortID);
	#if(MT_MODULE == MT_DF6203_JZQ)
		FreshIDPara_CSG(FALSE);	
	#endif
	}	
	//重新初始化所有数据
	mpInitData(wMPNo,2);//1、3会初始化统计数据
	return TRUE;
}

void DB_DelMeter(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
	
	if(NULLP == pMP)
		return;

#if(MT_MODULE == MT_DF6203_JZQ)
	if(pMP->Cfg.Met.byPortNo == PORT_ZB)
	{
		FreshIDPara_CSG(FALSE);
		pMP->bySynFlag &= ~BIT0;
	}
#endif
	FreshMetInfo(pMP->dwPortID);

	mpInitData(wMPNo,3);
}

WORD GetJCMPNo(void)
{
#if((MTP_JC != NULLP)||MD_CSG2015)
TSysCfg *pSysCfg=&gSysCfg;
TMP *pMP;
WORD wI,wMPNo;
#endif
#if(MD_GB2008 && (MTP_JC != NULLP))	

	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		wMPNo	= pSysCfg->awPubDev[wI];		
		if(!mp_IsValid(wMPNo))
			continue;
		pMP	= pGetMP(wMPNo);
		if(pMP->byType == MP_SAMPLE)
			return wMPNo;
	}
#elif(MD_CSG2015)
	pMP	= pGetMP(MP_STARTNO);
	if((pMP->byValid !=0) && (pMP->byType == MP_SAMPLE))
	{
		for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
		{
			wMPNo	= pSysCfg->awPubDev[wI];		
			if(wMPNo == MP_STARTNO)
				return MP_STARTNO;
		}		
	}	
#endif
	return 0xFFFF;
}
	
#if(MD_CSG2015)
DWORD GetPortCJInterval(BYTE byPortNo)
{
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwTmp;

	if(byPortNo >= MAX_DWONPORT_NUM )
		return 1440;
	if((byPortNo < MAX_DWONPORT_NUM)&&byPortNo)
		dwTmp	= pSysCfg->CJCfg[byPortNo].byCjInterval;
	if(dwTmp == 0)
	{
		if(byPortNo >= (MAX_DWONPORT_NUM-2))
			return 1440;//默认一天
		else
		{//非载波和无线接口
			if (pSysCfg->CJCfg[byPortNo].byCjUnit == 0)
				dwTmp = 15;//15分钟
			else//非分钟级别的按照1个单位时间默认
				dwTmp = 1;//1个单位
		}
	}
	switch (pSysCfg->CJCfg[byPortNo].byCjUnit)
	{
	case 1: dwTmp *= 60; break;
	case 2: 
	case 3:	dwTmp = 1440; break;
	}
	return dwTmp;
}
WORD GetLastPortMPNo(BYTE byPortNo)
{
TMP *pMP;
WORD wNo,wNum=0,wMPNo;

	for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= wNo;
		if(mp_IsValid(wMPNo))
		{
			pMP	= pGetMP(wMPNo);
			if(pMP->byType != MP_METER)
				continue;
			if(pMP->Cfg.Met.byPortNo == byPortNo)
				wNum = wMPNo;
		}		
	}
	return wNum;
}
#endif

WORD GetMPNumByPort(BYTE byPortNo)
{
	TMP *pMP;
	WORD wNo,wNum=0,wMPNo;
	
	SM_P(MPV_MP);
	for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= wNo;
		if(mp_IsValid(wMPNo))
		{
			pMP	= pGetMP(wMPNo);
			if(pMP->byType != MP_METER)
				continue;
#if(MT_MODULE == MT_DF6203_JZQ)		
			if(IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
				continue;
#endif
			if(HLBYTE(pMP->dwPortID) == byPortNo)
				wNum++;
		}		
	}
	SM_V(MPV_MP);
	return wNum;		
}
BOOL GetMPNoArrByFPType(WORD *pMPNoArr,DWORD *pCount)
{
TMP *pMP;
WORD wNo,wNum=0,wMPNo;

	CHECKPTR(pMPNoArr,FALSE);	
	SM_P(MPV_MP);
	for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(mp_IsValid(wMPNo))
		{
			pMP	= pGetMP(wMPNo);
			if(pMP->byType != MP_FPOINTER)
				continue;
#if(MT_MODULE == MT_DF6203_JZQ)		
			if(IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
				continue;
#endif
			pMPNoArr[wNum++] = wMPNo;
			if (wNum >= 8)
			{
				*pCount = wNum;
				SM_V(MPV_MP);
				return TRUE;
			}
		}		
	}
	SM_V(MPV_MP);
	if(0 != wNum)
	{
		*pCount = wNum;
		return TRUE;
	}
	return FALSE;
}
void MeterFail(WORD wMPNo)
{//抄表失败时，清除瞬时数据
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL;//=&p->mpData1[wNo].RCIXL;
TVipMPCIXL2 *pVipCIXL;///=&p->mpVipMetData1[wNo].RVipMPCIXL;
TMP *pMP;
WORD wNo;

	pMP = pGetMP(wMPNo);
	CHECKPTR0(pMP);
	if(pMP->byValid == 0)
		return;
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pCIXL = &p->mpData1[wNo].RCIXL;
		memset(pCIXL->FlagCIValid,0,4*(MAX_DD_NUM+31)/32);
		memset(pCIXL->FlagCIValidEx,0,8);
		pCIXL->dwFlagXLValid = 0;
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		pVipCIXL= &p->mpVipMetData1[wNo].RVipMPCIXL;
		pVipCIXL->dwXLValidFlag = 0;
		memset(pVipCIXL->dwValidFlag,0,8);
		pVipCIXL->dwXLValidFlag = 0;
	}
#endif
	p->mpSingData1[wMPNo-MP_STARTNO].RSingMPAI.dwFlagValid = 0;
	p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.dwValidFlag = 0;
}
BOOL MeterIsOK(WORD wMPNo)
{//电表通信正常
TMPSData *p=gMPSData;
TMP *pMP;

	pMP = pGetMP(wMPNo);
	CHECKPTR(pMP,FALSE);
	if(pMP->byValid == 0)
		return FALSE;
	if(HLBYTE(pMP->dwPortID)==PORT_ZB)
	{
		if((p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.dwValidFlag & 0x01) != 0x01)
			return FALSE;
		if(pMP->Cfg.Met.wDrvID==28) //07规约判日冻结表码
		{
			if((p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0].dwValidFlag & 0x01) != 0x01)
				return FALSE;
		}
		return TRUE;
	}
	if((p->mpStatusEx[wMPNo-MP_STARTNO].dwYXFlag & (BIT30|BIT31)) == (BIT30|BIT31))
		return FALSE;
	return TRUE;
}

DWORD gdwInitData=0;
void InitFKData(void)
{
	//系统数据初始化
	ResetSysData();
	//初始化测量点数据
	mpResetData();
	//初始化总加组数据
	grpResetData();
	//清告警及事件
	ClearFKEvent();
	gdwInitData	= 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : InitPara
//	函数功能 : 初始化系统参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月13日
//	返 回 值 : void
//	参数说明 : BYTE byType 0-所有参数，1-除通信参数的所有参数
///////////////////////////////////////////////////////////////
void InitPara(BYTE byType)
{//参数区初始化
	InitSysParas(byType);
	//初始化测量点参数
	InitMPParas();
	//初始化总加组参数
	InitGrpParas();
#if(MOS_LINUX)	
	system("rm -rf /DF6203FS/DAYS/*");
	system("rm -rf /DF6203FS/FWD/*");
	system("rm -rf /DF6203FS/MONS/*");
	system("rm -rf /DF6203FS/CURV/*");
	system("rm -rf /DF6203FS/INFO/*");
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetHisOffset
//	函数功能 : 获取历史数据的存盘点偏移量
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月21日
//	返 回 值 : DWORD 偏移量
//	参数说明 : DWORD dwTime, 相对于2000/1/1的分钟数
//				DWORD dwBlockSize, 数据库大小
//				DWORD dwStep，存盘间隔数（分钟）
///////////////////////////////////////////////////////////////
DWORD GetHisOffset(DWORD dwTime,DWORD dwBlockSize,DWORD dwStep)
{
DWORD dwTmp=dwTime/dwStep;
DWORD dwOffset=CURV_POINT_NUM;
	
	dwOffset = dwTmp%dwOffset;
	return dwOffset*dwBlockSize;
}

/**************************************************************
 *	函 数 名 : FreshPara
 *	函数功能 : 刷新指定类型参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月15日
 *	返 回 值 : void
 *	参数说明 : DWORD dwType
**************************************************************/
void FreshPara(DWORD dwType)
{
	SM_P(MPV_SYS);
	gdwFlag_FKFileSave	|= dwType;
	dwParaFreshTime	= gdwRunCount;
	SM_V(MPV_SYS);
}

void ReqRebootSystem(void)
{//看门狗调用时会出错
DWORD dwNo,dwFlag=0;

	for(dwNo=0;dwNo<100;dwNo++)
	{//10秒保证终端存参数
		if(gdwFlag_FKFileSave == 0)
			return;
		if(dwFlag == 0)
		{//保证参数存贮超时以便于在SAVE任务中能及时存贮
			dwFlag	= 1;
			dwParaFreshTime	= gdwRunCount-DELAY_PARASAVE-10;
		}
		MySleep(200);  //
	}
}

/**************************************************************
 *	函 数 名 : paraSaveDaemon
 *	函数功能 : 参数存贮检查
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月14日
 *	返 回 值 : void
 *	参数说明 : BOOL bFlag FALSE--不延时存贮,TRUE--延时存贮
**************************************************************/
void paraSaveDaemon(BOOL bFlag)
{
#if(!MOS_MSVC)
DWORD dwDelay;
#endif

	if(gdwFlag_FKFileSave == 0)
		return;
#if(!MOS_MSVC)
	if(bFlag)
	{//延时存贮(1分钟无数据操作则存贮)
		dwDelay	= gdwRunCount-dwParaFreshTime;
		if(dwDelay < DELAY_PARASAVE)
			return;
	}
#endif
	SM_P(MPV_SYS);
	if(gdwFlag_FKFileSave & FLAG_SYS)
	{//保存终端配置文件
		WriteBaseCfg();		
	}
	if(gdwFlag_FKFileSave & FLAG_MP)
	{//测量点配置文件
		WriteMPCfgs();
		gdwFlag_FKFileSave &= ~FLAG_MP;
	}
#if(MD_CSG2015)
	if(gdwFlag_FKFileSave & FLAG_SYS_CSG)
	{//保存终端配置文件
		WriteCSGSystem();		
	}
	if(gdwFlag_FKFileSave & FLAG_TASK_CSG)
	{//任务配置文件
		WriteCSGTaskCfgs();
		gdwFlag_FKFileSave &= ~FLAG_TASK_CSG;
	}
	if(gdwFlag_FKFileSave & FLAG_MP_CSG)
	{//测量点扩充配置文件
		WriteCSGMPCfgs();
		gdwFlag_FKFileSave &= ~FLAG_MP_CSG;
	}
#elif(MD_GB2008)
	if(gdwFlag_FKFileSave & FLAG_SYS_GDW)
	{//保存终端配置文件
		WriteGDWSystem();		
	}
	if(gdwFlag_FKFileSave & FLAG_TASK_GDW)
	{//任务配置文件
		WriteGDWTaskCfgs();
		gdwFlag_FKFileSave &= ~FLAG_TASK_GDW;
	}
	if(gdwFlag_FKFileSave & FLAG_MP_GDW)
	{//测量点扩充配置文件
		WriteGDWMPCfgs();
		gdwFlag_FKFileSave &= ~FLAG_MP_GDW;
	}
	
#endif
#if(MTP_JC != MJC_NULL)
	if(gdwFlag_FKFileSave & FLAG_METER)
	{//电表参数
		meterParaSave();
		gdwFlag_FKFileSave &= ~FLAG_METER;
	}
#endif
	if(gdwFlag_FKFileSave & FLAG_GRP)
	{//总加组配置文件
		WriteGRPCfgs();
		gdwFlag_FKFileSave &= ~FLAG_GRP;
	}
	gdwFlag_FKFileSave	= 0;
	SM_V(MPV_SYS);
#if(MOS_LINUX)
	sync(); 
#endif
}

/**************************************************************
 *	函 数 名 : SaveSysNvRam
 *	函数功能 : 掉电存贮NvRam
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月20日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void SaveSysNvRam(void)
{
	sysSaveNvRam();
	almSave();
	mpDataNvRam2File();
	grpNvRam2File();
#if(MD_CSG2015)
	CSGSaveTaskInfo();
#endif
	SaveMpLoadData();
}

/**************************************************************
 *	函 数 名 : IsEnGPRSOnLine
 *	函数功能 : 判断当前时间是否允许GPRS在线
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : bst
 *	时    间 : 2007年12月17日
 *	返 回 值 : WORD
 *	参数说明 : void
**************************************************************/		
BOOL IsEnGPRSOnLine(void)
{
#if(MFUN_PERIOD_ONLINE == YES)
TSysCfg *pSysCfg=&gSysCfg;

	if(pSysCfg->dwPerdFlag & (1<<gSysTime.Hour))
		return TRUE;
	return FALSE;
#else
	return TRUE;
#endif
}
//获取集中器内所有表的数量
WORD GetAllMeterSum(void)
{
WORD wNo,wNum=0,wMPNo;
	
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(mp_IsValid(wMPNo))		
			wNum++;
	}
	return wNum;		
}

//保存新搜索到的电表信息
BOOL WriteNewFound(DWORD dwAddr,WORD wAddrEx,DWORD dwCllAddr,WORD wCllAddrEx,BYTE byRule)
{
#if(MT_MODULE == MT_DF6203_JZQ)		
TSysData *pSysData=gpSysData;
WORD wI,wJ,wNo=pSysData->addNewMeterNum;
BYTE Addr[6]={0};
BYTE CllAddr[6]={0};
BYTE VirAddr[6]={0xEE,0xEE,0xEE,0xEE,0xEE,0xEE};

	if(wNo>=MAX_MP_NUM) 
		return FALSE;
	MDDWW2Byte(dwCllAddr,wCllAddrEx,&CllAddr[0]);
	if(IsVirtualMP(dwAddr,wAddrEx))
	{
		if((dwCllAddr==0) && (wCllAddrEx==0))
			return FALSE;	
		for(wI=0;wI<wNo;wI++)
		{
			if(memcmp(&pSysData->NewMeter[wI].byCLLNo[0],&CllAddr[0],6) == 0)
			{
				return FALSE;
			}
		}
	}
	else
	{
		for(wI=0;wI<wNo;wI++)
		{
			if(memcmp(&pSysData->NewMeter[wI].byCLLNo[0],&CllAddr[0],6) == 0)
			{//相同采集器地址
				if(memcmp(&pSysData->NewMeter[wI].byAddress[0],&VirAddr[0],6) == 0)
				{//以前存在虚拟表					
					for(wJ=wI+1;wJ<wNo;wJ++)
					{
						memcpy(&pSysData->NewMeter[wJ-1],&pSysData->NewMeter[wJ],sizeof(TNewMeter));						
					}
					pSysData->addNewMeterNum--;
					break;
				}
			}			
		}
		MDDWW2Byte(dwAddr,wAddrEx,&Addr[0]);
		for(wI=0;wI<pSysData->addNewMeterNum;wI++)
		{
			if(memcmp(&pSysData->NewMeter[wI].byAddress[0],&Addr[0],6) == 0)
				return FALSE;
		}
	}
	pSysData->NewMeter[wNo].byAddress[0] = LLBYTE(dwAddr);
	pSysData->NewMeter[wNo].byAddress[1] = LHBYTE(dwAddr);
	pSysData->NewMeter[wNo].byAddress[2] = HLBYTE(dwAddr);
	pSysData->NewMeter[wNo].byAddress[3] = HHBYTE(dwAddr);
	pSysData->NewMeter[wNo].byAddress[4] = LOBYTE(wAddrEx);
	pSysData->NewMeter[wNo].byAddress[5] = HIBYTE(wAddrEx);
	pSysData->NewMeter[wNo].byCLLNo[0] = LLBYTE(dwCllAddr);
	pSysData->NewMeter[wNo].byCLLNo[1] = LHBYTE(dwCllAddr);
	pSysData->NewMeter[wNo].byCLLNo[2] = HLBYTE(dwCllAddr);
	pSysData->NewMeter[wNo].byCLLNo[3] = HHBYTE(dwCllAddr);
	pSysData->NewMeter[wNo].byCLLNo[4] = LOBYTE(wCllAddrEx);
	pSysData->NewMeter[wNo].byCLLNo[5] = HIBYTE(wCllAddrEx);
	pSysData->NewMeter[wNo].byRule = byRule;
	pSysData->addNewMeterNum++;
#endif
	return TRUE;
}

//清除搜到的电表信息
void ClearAllNewFound(void)
{
TSysData *pSysData=gpSysData;

	pSysData->addNewMeterNum = 0;
	memset(&pSysData->NewMeter[0], 0, sizeof(pSysData->NewMeter));
}

//保存搜索到的电表和采集器对应关系（江苏规范）
BOOL WriteNewFoundJS(DWORD dwAddr, WORD wAddrEx, BYTE byRule, BYTE byBaud, DWORD dwCllAddr, WORD wCllAddrEx)
{
TSysData *pSysData=gpSysData;
WORD wI,wNo=0xFFFF;

	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		if(!pSysData->NewMeter[wI].bValid)
		{
			if( wNo == 0xFFFF ) //记录第一个空闲位置
				wNo = wI;
			continue;
		}
		if( memcmp(&pSysData->NewMeter[wI].byAddress[0],(BYTE *)&dwAddr,sizeof(DWORD)) != 0 )
			continue;
		if( memcmp(&pSysData->NewMeter[wI].byAddress[4],(BYTE *)&wAddrEx,sizeof(WORD)) != 0 )
			continue;
		if( memcmp(&pSysData->NewMeter[wI].byCLLNo[0],(BYTE *)&dwCllAddr,sizeof(DWORD)) != 0 )
			continue;
		if( memcmp(&pSysData->NewMeter[wI].byCLLNo[4],(BYTE *)&wCllAddrEx,sizeof(WORD)) == 0 )
			return FALSE;
	}
	if(wNo<MAX_MP_NUM)
	{
		pSysData->NewMeter[wNo].bValid = TRUE;
		pSysData->NewMeter[wNo].byAddress[0] = LLBYTE(dwAddr);
		pSysData->NewMeter[wNo].byAddress[1] = LHBYTE(dwAddr);
		pSysData->NewMeter[wNo].byAddress[2] = HLBYTE(dwAddr);
		pSysData->NewMeter[wNo].byAddress[3] = HHBYTE(dwAddr);
		pSysData->NewMeter[wNo].byAddress[4] = LOBYTE(wAddrEx);
		pSysData->NewMeter[wNo].byAddress[5] = HIBYTE(wAddrEx);
		pSysData->NewMeter[wNo].byRule = byRule;
		pSysData->NewMeter[wNo].byBaud = byBaud;
		pSysData->NewMeter[wNo].byCLLNo[0] = LLBYTE(dwCllAddr);
		pSysData->NewMeter[wNo].byCLLNo[1] = LHBYTE(dwCllAddr);
		pSysData->NewMeter[wNo].byCLLNo[2] = HLBYTE(dwCllAddr);
		pSysData->NewMeter[wNo].byCLLNo[3] = HHBYTE(dwCllAddr);
		pSysData->NewMeter[wNo].byCLLNo[4] = LOBYTE(wCllAddrEx);
		pSysData->NewMeter[wNo].byCLLNo[5] = HIBYTE(wCllAddrEx);
		pSysData->NewMeter[wNo].byDelFlag = 5;
		pSysData->addNewMeterNum ++;
		Trace("WriteNewFoundJS[%d],总表数达%d",wNo,pSysData->addNewMeterNum);
		return TRUE;
	}
	return FALSE;
}

//检查搜索到的电表（江苏规范：搜索时减1，搜到置5，减到0时删除）
void FoundMeterCheckJS(void)
{
TSysData *pSysData=gpSysData;
WORD wI;

	for(wI=0; wI<MAX_MP_NUM; wI++)
	{
		if(!pSysData->NewMeter[wI].bValid)
			continue;
		if((--pSysData->NewMeter[wI].byDelFlag) >= 5)
			pSysData->NewMeter[wI].byDelFlag = 0;
		//连续5次没搜到则删除
		if(pSysData->NewMeter[wI].byDelFlag == 0) 
		{
			memset(&pSysData->NewMeter[wI], 0, sizeof(TNewMeter));
			if(pSysData->addNewMeterNum > 0)
			pSysData->addNewMeterNum --;
		}
	}
}


#if(MD_SK645)
void InitNew485MetInfo(void)
{
TSysData *pSysData=gpSysData;
WORD wI;
	
    for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		pSysData->new485Meter[wI].bValid = 0;
	}
}

BOOL WriteNew485Meter(DWORD dwAddr, WORD wAddrEx, BYTE byPortNo,BYTE byRule,DWORD dwBaud)
{
TSysData *pSysData=gpSysData;
WORD wI;
	
	SM_P(MPV_485SK);
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if(!pSysData->new485Meter[wI].bValid)
			continue;
		if( memcmp(&pSysData->new485Meter[wI].byAddress[0],(BYTE *)&dwAddr,sizeof(DWORD)) != 0 )
			continue;
		if( memcmp(&pSysData->new485Meter[wI].byAddress[4],(BYTE *)&wAddrEx,sizeof(WORD)) != 0 )
			continue;
		if( pSysData->new485Meter[wI].byPortNo != byPortNo)
			continue;
		if( pSysData->new485Meter[wI].byRule != byRule)
		{//以端口和表地址为唯一标准，07规约优先于97规约
			if(byRule == 28)
			{
				pSysData->new485Meter[wI].byRule = byRule;
				pSysData->new485Meter[wI].dwBaud = dwBaud;
			}
		}
		SM_V(MPV_485SK);
		return FALSE;
	}
	
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if(!pSysData->new485Meter[wI].bValid)
		{
			pSysData->new485Meter[wI].bValid = 1;
			pSysData->new485Meter[wI].byPortNo = byPortNo;
			pSysData->new485Meter[wI].byRule = byRule;
			pSysData->new485Meter[wI].dwBaud = dwBaud;
			pSysData->new485Meter[wI].byAddress[0] = LLBYTE(dwAddr);
			pSysData->new485Meter[wI].byAddress[1] = LHBYTE(dwAddr);
			pSysData->new485Meter[wI].byAddress[2] = HLBYTE(dwAddr);
			pSysData->new485Meter[wI].byAddress[3] = HHBYTE(dwAddr);
			pSysData->new485Meter[wI].byAddress[4] = LOBYTE(wAddrEx);
			pSysData->new485Meter[wI].byAddress[5] = HIBYTE(wAddrEx);
			SM_V(MPV_485SK);
			//.Trace("添加的电表序号:%d",wI);
			return TRUE;
		}
	}
	SM_V(MPV_485SK);
	return FALSE;
}

WORD GetSpecific485MPNo(DWORD dwAddr, WORD wAddrEx, BYTE byPortNo)
{
WORD wI;
TMP *pMP=NULLP;	
	
	for(wI=MP_STARTNO; wI<(MP_STARTNO+MAX_MULTIMETER_NUM); wI++)
	{
		pMP	= pGetMP(wI);
		if(NULLP == pMP)
			continue;
		if((dwAddr == pMP->Cfg.Met.dwAddr)&&(wAddrEx == pMP->Cfg.Met.wAddrEx))
		{
			if((byPortNo == pMP->Cfg.Met.byPortNo))
				return wI;
		}
	}
	return 0xFFFF;
}

WORD GetFree485MPNo(void)
{
WORD wMPNo;
TMP *pMP;
	
	for(wMPNo=MP_STARTNO; wMPNo<(MP_STARTNO+MAX_MULTIMETER_NUM); wMPNo++)
	{
		pMP = pGetMP(wMPNo);
		if(pMP==NULLP)
			continue;
		if(pMP->byValid == FALSE)
			return wMPNo;
	}
	Trace("无空闲485表位置!!!");
	return 0xFFFF;
}

BOOL IsTimeToFreshMP(void)
{
#if(MD_GB2008)	
DWORD dwNow=indw(MREG_Y2KSECS);
	
	if(gdwLastAskF150Tm > dwNow)
		return FALSE;
	if(gdwLastAskF150Tm)
	{
		if((dwNow-gdwLastAskF150Tm) < 10*60)
			return FALSE;
	}
	return TRUE;
#else
	return FALSE;
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Fresh485MP
//	函数功能 : 用搜索到的485表库更新测量点档案F10
//	处理过程 : 
//	备    注 : 如果485表库中没有空闲位置就不再进行更新操作了。
//	作    者 : WKC
//	时    间 : 2014年10月22日
//	返 回 值 : void
//	参数说明 : TPort *pPort -当前更新档案的端口
///////////////////////////////////////////////////////////////
void Fresh485MP(TPort *pPort)
{
TSysData *pSysData=gpSysData;
TSysCfg *pSysCfg=&gSysCfg;
WORD wI,wMPNo,wAddrEx;
DWORD dwAddr,dwData[4];
TMetCfg MetCfg;
BOOL bChanged=0;
TMP *pMP;
	
    SM_P(MPV_485SK);
    CHECKPTR0(pPort);
	for(wI=0; wI<MAX_MULTIMETER_NUM; wI++)
	{
		if(!pSysData->new485Meter[wI].bValid)
			continue;
		if(pSysData->new485Meter[wI].byPortNo != pPort->byPhyNo)
			continue;
		MDByte2DWW(&pSysData->new485Meter[wI].byAddress[0],&dwAddr,&wAddrEx);
		wMPNo	= GetSpecific485MPNo(dwAddr,wAddrEx,pSysData->new485Meter[wI].byPortNo);
		if(wMPNo != 0xFFFF)
		{//档案中存在该表地址
			pMP = pGetMP(wMPNo);
			if(pMP->Cfg.Met.wDrvID == (WORD)(pSysData->new485Meter[wI].byRule))
				continue;
			else if(IsDlt645_07(pSysData->new485Meter[wI].byRule))
			{
				sys_DelMP(wMPNo);
			}
			else
				continue;
		}
		//新搜到的表
		wMPNo = GetFree485MPNo();
		if(wMPNo == 0xFFFF)
		{
			SM_V(MPV_485SK);
			return;
		}
		memset(&MetCfg, 0, sizeof(TMetCfg));
		MetCfg.wNo = wMPNo;
		MetCfg.byBits_Dec = 2;
		MetCfg.byBits_Int = 6;
		MetCfg.byCharSize = 0;
		memset(&MetCfg.byCHLAddr[0],0,6);
		MetCfg.byDrvInd = (pSysData->new485Meter[wI].byRule==28)?2:0;
		MetCfg.byFvNum = 4;
		MetCfg.byPortNo = pSysData->new485Meter[wI].byPortNo;
		MetCfg.byRunOrStop = 0; //zhj 2014.11.29 默认为投运状态
		MetCfg.byUserType = 0x60;
		MetCfg.dwAddr = dwAddr;
		MetCfg.wAddrEx = wAddrEx;
		MetCfg.dwBaud = pSysData->new485Meter[wI].dwBaud;
		MetCfg.dwFlags = 0;
		MetCfg.wDrvID = pSysData->new485Meter[wI].byRule;
		if (sys_AddMP(wMPNo, MP_METER, &MetCfg))
		{
			//Trace("添加485电表：MP%d",wMPNo);
			if(wMPNo < 1024) //F150测量点变更标志
				gpSysData->MPChange[wMPNo/8] |= 1<<(wMPNo%8);
		}
		FreshPara(FLAG_MP);
		bChanged = 1;
	}
	if(bChanged)
	{//参数变化写ERC3事件
		dwData[0] = indw(MREG_Y2KSECS);
		dwData[1] = pSysCfg->dwFKAddr;
		dwData[2] = 0x01020000; //00-F10
		dwData[3] = 0x12200000; //00-F150
		WriteEvent(3, ON, dwData, 4); //ERC3
	}
	SM_V(MPV_485SK);
}
#endif

WORD GetTheEarlestMP(void)
{
WORD wMPNo,wOldMPNo=0xFFFF;
DWORD dwEarlestTm=0xFFFFFFFF;
TMP *pMP;

	for(wMPNo=11; wMPNo<MAX_MP_NUM; wMPNo++)
	{
		pMP = pGetMP(wMPNo);
		if(pMP==NULLP)
			continue;
		if(pMP->byValid == 0)
			return wMPNo;
		if(pMP->byType!=MP_METER)
			continue;
		if(pMP->Cfg.Met.tMeterWork.dwSuccTime != 0)
		{
			if(pMP->Cfg.Met.tMeterWork.dwSuccTime < dwEarlestTm)
			{
				dwEarlestTm = pMP->Cfg.Met.tMeterWork.dwSuccTime;
				wOldMPNo = wMPNo;
			}
		}
	}
	return wOldMPNo;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetFreeMPNo
//	函数功能 : 获取档案中空闲（可用）的测量点号
//	处理过程 : 
//	备    注 : 没有空闲位置时取最近一次通信成功时间最早的测量点
//	作    者 : 赵红军
//	时    间 : 2014年10月15日
//	返 回 值 : WORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetFreeMPNo(void)
{
WORD wMPNo;
TMP *pMP;

	for(wMPNo=11; wMPNo<MAX_MP_NUM; wMPNo++)
	{
		pMP = pGetMP(wMPNo);
		if(pMP==NULLP)
			continue;
		if(pMP->byValid == FALSE)
			return wMPNo;
	}
	//测量点位置已用完
	return GetTheEarlestMP();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : FreshF10Para
//	函数功能 : 用搜索到的表库更新测量点档案F10
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年10月15日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void FreshF10Para(void)
{
#if(MT_MODULE == MT_DF6203_JZQ)		
WORD wMPNo,wAddrEx;
TMP *pMP,*pMP2;
TSysData *pSysData=gpSysData;
TSysCfg *pSysCfg=&gSysCfg;
WORD wI,wJ,wMeterNum=pSysData->addNewMeterNum,wCllAddrEx;
DWORD dwAddr,dwCllAddr,dwData[4];
TMetCfg MetCfg;
BOOL bChanged=0;

	for(wI=0; (wI<wMeterNum)&&(wI<MAX_MP_NUM); wI++)
	{
		MDByte2DWW(&pSysData->NewMeter[wI].byAddress[0],&dwAddr,&wAddrEx);
		if(IsVirtualMP(dwAddr,wAddrEx))
		{//虚拟表						
			//判断该采集器下面以前有没有表
			for(wJ=MP_STARTNO;wJ<MAX_MP_NUM;wJ++)
			{
				pMP2	= pGetMP(wJ);
				if(pMP2->byValid 
					&& (pMP2->byType == MP_METER)
					&& (pMP2->Cfg.Met.byPortNo == PORT_ZB))
				{
					if(memcmp(pMP2->Cfg.Met.byCHLAddr,&pSysData->NewMeter[wI].byCLLNo[0],6) == 0)
						break;
				}
			}
			if(wJ < MAX_MP_NUM)
				continue;
			MDByte2DWW(&pSysData->NewMeter[wI].byCLLNo[0],&dwCllAddr,&wCllAddrEx);
			pMP = pGetVirtualMP(pSysData->NewMeter[wI].byCLLNo);
			if(pMP != NULL)
			{//档案中已存在
				pMP->Cfg.Met.tMeterWork.bySuccFlag = 1; //最近一次抄表成功
				pMP->Cfg.Met.tMeterWork.dwSuccTime = indw(MREG_Y2KSECS); //虚拟表搜到（采集器）即认为抄到
				continue;
			}
		}
		else
		{//真实表
			//删除该采集器下的虚拟表
			for(wJ=MP_STARTNO;wJ<MAX_MP_NUM;wJ++)
			{
				pMP2	= pGetMP(wJ);
				if(pMP2->byValid 
					&& (pMP2->byType == MP_METER)
					&& (pMP2->Cfg.Met.byPortNo == PORT_ZB)
					&& IsVirtualMP(pMP2->Cfg.Met.dwAddr,pMP2->Cfg.Met.wAddrEx))
				{
					if(memcmp(pMP2->Cfg.Met.byCHLAddr,&pSysData->NewMeter[wI].byCLLNo[0],6) == 0)
					{//该测量点下存在的虚拟表
						sys_DelMP(wJ);						
					}
				}
			}			
			pMP = pGetMPEx(dwAddr,wAddrEx);
			if(pMP != NULL)
			{//档案中已存在
				if(0==memcmp(&pMP->Cfg.Met.byCHLAddr[0],&pSysData->NewMeter[wI].byCLLNo[0],6))
				{//采集器地址也相同
					continue;
				}
				//修改档案中的采集器地址
				memcpy(&pMP->Cfg.Met.byCHLAddr[0],&pSysData->NewMeter[wI].byCLLNo[0],6);
				FreshPara(FLAG_MP);
				bChanged = 1;
				continue;
			}
		}
		//新搜到的表
		wMPNo = GetFreeMPNo();
		if(wMPNo == 0xFFFF)
			continue;
		memset(&MetCfg, 0, sizeof(TMetCfg));
		MetCfg.wNo = wMPNo;
		MetCfg.byBits_Dec = 2;
		MetCfg.byBits_Int = 6;
		MetCfg.byCharSize = 0;
		memcpy(&MetCfg.byCHLAddr[0],&pSysData->NewMeter[wI].byCLLNo[0],6);
		MetCfg.byDrvInd = (pSysData->NewMeter[wI].byRule==2)?2:0;
		MetCfg.byFvNum = 4;
		MetCfg.byPortNo = PORT_ZB;
		MetCfg.byRunOrStop = 0; //zhj 2014.11.29 默认为投运状态
		MetCfg.byUserType = (5<<4)+1;
		MetCfg.dwAddr = dwAddr;
		MetCfg.wAddrEx = wAddrEx;
		MetCfg.dwFlags = 0;
		MetCfg.wDrvID = (pSysData->NewMeter[wI].byRule==2)?28:10;
		if (sys_AddMP(wMPNo, MP_METER, &MetCfg))
		{
			//.Trace("添加电表：MP%d",wMPNo);
			if(wMPNo < 1024) //F150测量点变更标志
				gpSysData->MPChange[wMPNo/8] |= 1<<(wMPNo%8);
		}
		FreshPara(FLAG_MP);
		bChanged = 1;
	}
	if(bChanged)
	{//参数变化写ERC3事件
		dwData[0] = indw(MREG_Y2KSECS);
		dwData[1] = pSysCfg->dwFKAddr;
		dwData[2] = 0x01020000; //00-F10
		dwData[3] = 0x12200000; //00-F150
		WriteEvent(3, ON, dwData, 4); //ERC3
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CanAutoFreshF10
//	函数功能 : 判断能否自动更新F10参数
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年10月17日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CanAutoFreshF10(void)
{
#if(MD_GB2008)	
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwNow=indw(MREG_Y2KSECS);

	if(pSysCfg->bySearchOnOff != 1)
		return FALSE;
//.	if(gdwLastAskF150Tm > dwNow)
//.		return FALSE;
//.	if((DWORD)(dwNow-gdwLastAskF150Tm) < 10*60)
//.		return FALSE;

	return TRUE;
#else
	return FALSE;
#endif
}

void InversionBuf(DWORD BufLen, BYTE *pBuf)
{//对缓冲中数据倒位
DWORD i, j;
BYTE b;

	if(pBuf == NULLP)
		return;
	j = BufLen / 2;
	for(i=0; i<j; i++)
	{
		b = pBuf[i];
		pBuf[i] = pBuf[BufLen-i-1];
		pBuf[BufLen-i-1] = b;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsCfgMPMonFrz
//	函数功能 : 是否配置了月冻结数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月12日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo ,
//				BYTE byType
///////////////////////////////////////////////////////////////
BOOL IsCfgMPMonFrz(WORD wMPNo ,BYTE byType)
{
TMP *pMP=pGetMP(wMPNo);

	if(!mp_IsValid(wMPNo))
		return FALSE;
	if(pMP->Cfg.Met.byPortNo 
		&& (pMP->Cfg.Met.byPortNo <= MAX_DWONPORT_NUM))
	{//485口
		if(IsDlt645_07(pMP->Cfg.Met.wDrvID)
			|| IsDlt645_97(pMP->Cfg.Met.wDrvID))
			return TRUE;		
	}
	//载波端口由日冻结数据转存
	//.
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Addr2MPNo
//	函数功能 : 根据地址获得测量点号
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月15日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwAddr,
//				WORD wAddrEx,
//				WORD *pwMPNo
///////////////////////////////////////////////////////////////
BOOL Addr2MPNo(DWORD dwAddr,WORD wAddrEx,WORD *pwMPNo)
{
WORD wNo,wMPNo;
TMP *pMP;
	
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(IsMeter(wMPNo,NULLP,NULLP))
		{
			pMP	= pGetMP(wMPNo);
			if((dwAddr == pMP->Cfg.Met.dwAddr)
				&&(wAddrEx == pMP->Cfg.Met.wAddrEx))
			{
				*pwMPNo	= wMPNo;
				return TRUE;
			}
		}
	}
	return FALSE;
}

WORD No2IdleMPNo(WORD wNo,BYTE byType)
{
WORD wI,wNum=0,wStartMP=0;
TMP *pMP;

	if(byType != MP_SAMPLE)
		wStartMP	= 1;
	for(wI=wStartMP;wI<MAX_MP_NUM;wI++)
	{
		pMP	= pGetMP((WORD)(wI+MP_STARTNO));
		if(pMP->byValid == 0)
		{
			if(wNo == wNum)
				return wI;
			wNum++;
		}
	}
	return 0xFFFF;
}
void GetMpLoadInfo(WORD wMPNo,BYTE byType,WORD *pData)
{
TMP *pMp = NULL;
BYTE byI;

	CHECKPTR0(pData);
	pMp = pGetMP(wMPNo);
	if (pMp)
	{
		if (byType == 0)
			*pData = pMp->Cfg.Met.tMeterWork.LoadInfo.wLoadMode;
		else if (byType == 1)
		{
			for (byI=0;byI<6;byI++)
				pData[byI] = pMp->Cfg.Met.tMeterWork.LoadInfo.wLoadGap[byI];
		}
		else if (byType == 2)
			*pData = pMp->Cfg.Met.tMeterWork.LoadInfo.wLoadFlag;
	}
}
