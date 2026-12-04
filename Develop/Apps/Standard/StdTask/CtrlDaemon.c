///////////////////////////////////////////////////////////////
//	文 件 名 :CtrlDaemon.c
//	文件功能 :控制模块
//	作    者 : jiangjy
//	创建时间 : 2015年6月18日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MAX_YK_NUM)
#define	STS_IDLE		1			//空闲
#define	STS_ALARM		2			//告警
#define	STS_JUMP		3			//跳闸
#define GRP_MASK		((1<<MAX_GRP_NUM)-1)	//总加组屏蔽码
#define TMID_YKPRE		101			//遥控预制定时器
#define TMID_YKEXE		102			//遥控执行定时器

#define	PREP_YK			0x01	
#define	EXE_YK			0x02	
#define	SUCCESS			0x00
#define FAILURE			0x01
extern BOOL grpReadLeftDD(BYTE byGRPNo,long *pnLeftDD);

static BOOL OnYKSet(DWORD dwCmd,WORD wYKName,BYTE byType);
static BOOL OpenAllYK(BOOL bFYFlag);
static BOOL CloseYK(WORD wYkNo);
static DWORD PrepYK(WORD wYkNo);
static DWORD CancelYK(WORD wYkNo);
//..static DWORD DExecYK(WORD wYkNo);
static void SetYKReturn(DWORD dwCmd,WORD wYkNo,DWORD dwResult);
static BOOL CloseExec(WORD wYkNo);
static BOOL DExecYK(WORD wYkNo)
{//执行跳闸输出
TGRPSData *p=gpGRPSData;
TSwStatus *pSwStatus=&p->SwStatus[wYkNo];
WORD LedYKRed[]={LED_YK1,LED_YK2,LED_YK3,LED_YK4};
#if(MODE_YK	== MODE_YK_IO)
BYTE Type[]={YK_ALARM,YK_EXE_1,YK_EXE_2,YK_EXE_3,YK_EXE_4};
#endif
	Var.wLedStatus	|= LedYKRed[wYkNo];
	pSwStatus->dwSecs_Jump	= indw(MREG_Y2KSECS);
	//.
#if(MODE_YK	== MODE_YK_IO)
	gpioSet(Type[wYkNo],ON);
	//产生一个上升沿锁存输出()
	gpioSet(YK_EXE,OFF);
	MySleep(10);
	gpioSet(YK_EXE,ON);	
	return  SUCCESS;
#endif
	PrepYK(wYkNo);
    if(!CloseExec(wYkNo))
	{
		return FAILURE;
	}
	return  SUCCESS;
}
BOOL CloseExec(WORD wYkNo)
{
	TGRPSData *p=gpGRPSData;
	TSwStatus *pSwStatus=&p->SwStatus[wYkNo];
	gpioSet(YK_CHK_1,ON);
	gpioSet(YK_CHK_2,OFF);
	//产生一个上升沿锁存输出
	gpioSet(YK_EXE,OFF);
	MySleep(10);
	gpioSet(YK_EXE,ON);
	if(wYkNo == 0)
		return TRUE;
	p->dwYKStatus |= EXE_YK;
/////////////??????????????不用定时，在函数循环里查询，
	p->YKLastTime[wYkNo] = gdwRunCount; //..???????????? 开始计时
	p->YKStatus[wYkNo] =0xA5;
	return TRUE;
}
static BOOL CloseYK(WORD wYkNo)
{
BYTE Type[]={YK_ALARM,YK_EXE_1,YK_EXE_2,YK_EXE_3,YK_EXE_4};
	if(wYkNo >= 5)
		return FALSE;
	//打开输出  
	gpioSet(Type[wYkNo],ON);
	return TRUE;
}
//..已验证
static DWORD PrepYK(WORD wYkNo)
{
TGRPSData *p=gpGRPSData;
TSwStatus *pSwStatus=&p->SwStatus[wYkNo];
	
	OpenAllYK(1<<(BYTE)wYkNo);
	if(!CloseYK(wYkNo))
		return	FAILURE;
	p->dwYKStatus	|= PREP_YK;
    return SUCCESS;			
}
//..已验证
BOOL OpenAllYK(BOOL bFYFlag)
{
TGRPSData *p=gpGRPSData;
	
	p->dwYKStatus = 0;
	//使能输出有效
	gpioSet(YK_CHK_1,ON);
	gpioSet(YK_CHK_2,OFF);
	//遥控预制为低电平
	
	if(bFYFlag == 0)
		bFYFlag = 0x1E;
	if(bFYFlag&BIT1)
		gpioSet(YK_EXE_1,OFF);
	if(bFYFlag&BIT2)
		gpioSet(YK_EXE_2,OFF);
	if(bFYFlag&BIT3)
		gpioSet(YK_EXE_3,OFF);
	if(bFYFlag&BIT4)
		gpioSet(YK_EXE_4,OFF);
	//产生一个上升沿锁存输出
	gpioSet(YK_EXE,OFF);
	MySleep(10);
	gpioSet(YK_EXE,ON);
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : BDDaemon
//	函数功能 : 保电状态变更检查
//	处理过程 : 在保电时间到取消保电
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月18日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void BDDaemon(void)
{
TGRPSData *p=gpGRPSData;
TSysCfg *pCfg=&gSysCfg;
DWORD dwTime;

	if(pCfg->wFlag_Ctrl&BIT0)
	{//保电状态
		Var.wLedStatus	|= LED_BD;
		if(pCfg->dwMins_BD)	
		{//保电指定时间
			dwTime	= indw(MREG_Y2KSECS);
			if(pCfg->dwSecs_BDStart > dwTime)
				pCfg->dwSecs_BDStart	= dwTime;	
			dwTime	= (dwTime-pCfg->dwSecs_BDStart)/60;
			if(dwTime >= pCfg->dwMins_BD)
			{
				pCfg->dwMins_BD		= 0; 
				pCfg->wFlag_Ctrl	&= ~BIT0;
				//弹出显示保电解除
				popInfoWrite(2,0,0);
				FreshPara(FLAG_SYS);		
			}
		}
	}//if(pCfg->wFlag_Ctrl&BIT0)		
	else//非保电状态
		Var.wLedStatus	&= ~LED_BD;
}

/**************************************************************
 *	函 数 名 : YKDaemon2
 *	函数功能 : 遥控跳闸监视
 *	处理过程 : 
 *	备    注 : 轮次状态指示灯，红绿双色，红灯亮表示终端相应轮次处于拉闸状态
 * 绿灯亮表示终端相应轮次的跳闸回路正常，具备跳闸条件，
 * 灯红一秒绿一秒交替闪烁表示控制回路开关接入异常，灯灭表示该轮次未投入控制；
 *	作    者 : jjy
 *	时    间 : 2007年12月3日
 *	返 回 值 : void
 *	参数说明 : BYTE bySwNo
**************************************************************/
static void YKDaemon2(BYTE bySwNo)
{
TGRPSData *p=gpGRPSData;
TYk *pYk=&p->Yk[bySwNo-1];
DWORD dwTime,Para[2];
WORD LedYKGREEN[]={LED_YK1,LED_YK2,LED_YK3,LED_YK4};
WORD LedYKRED[]={LED_YK1,LED_YK2,LED_YK3,LED_YK4};

	if(pYk->dwStatus == STS_IDLE)
	{
		pYk->dwStatus	= STS_ALARM;
		//从开始执行开始计算，重庆为收到跳闸命令开始计算
		pYk->dwTime	= gdwRunCount;
		//跳闸轮次投入
		Var.wLedStatus	|= LedYKGREEN[bySwNo-1];
	}
	else if(pYk->dwStatus == STS_ALARM)
	{//拉闸告警中
		dwTime	= ((DWORD)(gdwRunCount-pYk->dwTime))/1000;
		if(dwTime >= pYk->dwATime)
		{//告警时间到
			//.AlmInfoWrite(MT_YK|0x80,0,Para);		
			popInfoWrite(23,bySwNo,1);
			DExecYK(bySwNo);
			//遥控跳闸成功
			sys_AddSta(5,1);		//增加遥控跳闸次数	
			mpCSGWriteCtrlEvent(0,0);
			if(pYk->dwXDTime == 0)	
				p->SwStatus[bySwNo-1].byXDFlag	= 1;
			else	
				p->SwStatus[bySwNo-1].byXDFlag	= 0;
			p->SwStatus[bySwNo-1].dwSecs_XDStart= indw(MREG_Y2KSECS);
			p->SwStatus[bySwNo-1].dwMins_XD		= pYk->dwXDTime;
			p->SwStatus[bySwNo-1].byStatus		= 1;
			p->SwStatus[bySwNo-1].byYKFlag		= 1;
			p->SwStatus[bySwNo-1].byYKJump		= MT_YK;
			p->SwStatus[bySwNo-1].byEventRecFlag= 1;
			p->SwStatus[bySwNo-1].dwCount_Jump	= gdwRunCount;
			p->SwStatus[bySwNo-1].dwSecs_Jump	= indw(MREG_Y2KSECS);
			p->SwStatus[bySwNo-1].nJumpPower	= grpGetPower();		
			p->byFlag_YKSW		&= ~(1<<(bySwNo-1));
			p->byYKRPtr++;
			pYk->dwStatus		= STS_IDLE;			
			Var.wLedStatus		&= ~LedYKGREEN[bySwNo-1];
			Var.wLedStatus		|= LedYKRED[bySwNo-1];
		}
		else
		{//液晶显示告警信息
			Var.wLedStatus		^= LedYKGREEN[bySwNo-1];
			Para[0]	= pYk->dwATime-dwTime;
			Para[1]	= bySwNo;
			AlmInfoWrite(MT_YK,0,Para);
		}
	}
	else
		pYk->dwStatus = STS_IDLE;
}

static void YKDaemon(void)
{//遥控执行
TGRPSData *p=gpGRPSData;
TSwStatus *pSwStatus=p->SwStatus;
TSysCfg *pSysCfg=&gSysCfg;
WORD LedYKRed[]={LED_YK1,LED_YK2,LED_YK3,LED_YK4};
BYTE byI,bySwNo;
DWORD dwTime;

	if(pSysCfg->wFlag_Ctrl&BIT0)
	{//保电状态下遥控的处理方式
		p->byYKRPtr	= p->byYKWPtr	= 0;
		for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
			pSwStatus->byStatus		= 0;
	}
	if(p->byYKRPtr!=p->byYKWPtr)
	{
		bySwNo	= p->YkSeq[p->byYKRPtr%MAX_YK_NUM];
		if(p->byFlag_YKSW & (1<<(bySwNo-1)))
		{//该轮次有效
			YKDaemon2(bySwNo);
		}
		else p->byYKRPtr++;
	}
	pSwStatus	= p->SwStatus;
	for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
	{		
	#if(MD_GB2008)
		if(pSwStatus->byEventRecFlag && (pSwStatus->byYKJump == MT_YK))
		{//尚未记录事件
			dwTime	= ((DWORD)(gdwRunCount-pSwStatus->dwCount_Jump))/1000;
			if(dwTime >= 120)
			{
				DWORD Para[4];
				Para[0]		= indw(MREG_Y2KSECS);
				Para[1]		= byI+1;
				Para[2]		= pSwStatus->nJumpPower;
				Para[3]		= grpGetPower();
				WriteEvent(5, ON, Para, 4);
				pSwStatus->byEventRecFlag	= 0;
			}
		}
	#endif	
		if(pSwStatus->byStatus)
		{//当前轮次已跳闸
			Var.wLedStatus	|= LedYKRed[byI];
			if(pSwStatus->byYKFlag)
			{//遥控目前还有效
				if(pSwStatus->byXDFlag == 0)
				{//限电一段时间(1代表一直限电)
					dwTime	= (DWORD)(indw(MREG_Y2KSECS)-pSwStatus->dwSecs_XDStart);
					if(dwTime >= (DWORD)(pSwStatus->dwMins_XD*60))
					{
						pSwStatus->byYKFlag	= 0;
						popInfoWrite(24,byI+1,0);
					}
				}
			}
			//判断开关是否可以合闸
			if(((pSwStatus->dwGRPBEKFlag&GRP_MASK) == 0) 
				&&((pSwStatus->dwGRPMEKFlag&GRP_MASK) == 0) 
				&&((pSwStatus->GRPPKFlag[0]&GRP_MASK) == 0) 
				&&((pSwStatus->GRPPKFlag[0]&GRP_MASK) == 0) 
				&&((pSwStatus->GRPPKFlag[2]&GRP_MASK) == 0) 
				&&((pSwStatus->GRPPKFlag[3]&GRP_MASK) == 0)
				&&(pSwStatus->byYKFlag == 0))
			{
				pSwStatus->byStatus	= 0;
				mpCSGWriteCtrlEvent(0,1);
			}
			else if(Var.AppCfg.byMin_ReYK)
			{//定时补跳
				dwTime	= indw(MREG_Y2KSECS)-pSwStatus->dwSecs_Jump;
				if(dwTime >= (DWORD)(Var.AppCfg.byMin_ReYK*60))
				{
					DExecYK((BYTE)(byI+1));
				}
			}
		}
	}
}

static void BEKDaemon2(BYTE byGRPNo) 
{//购电控执行
TGRPSData *p=gpGRPSData;
TGrp *pGrp=pGetGrp(byGRPNo);
TGrpStatus2 *pStatus=&p->GrpStatus[byGRPNo-1];
TSysCfg *pCfg=&gSysCfg;
long nDD,nAlmDD,nFixVal;
BYTE byI;
BOOL bRc=grpReadMCI(byGRPNo,10,&nDD);
DWORD Para[10],dwDelay;

	grp_GetEKFixVal(byGRPNo,MT_BEK,&nFixVal);
	if((pGrp->byFlag_EK & BIT1) && bRc)
	{
		grp_GetEKAlmVal(byGRPNo,MT_BEK,&nAlmDD);
		if(pStatus->dwBEKStatus == STS_IDLE)
		{//空闲
			if(nDD > nAlmDD)
				pStatus->byEKAlm	&= ~BIT1;
			else 
			{
				pStatus->byEKAlm	|= BIT1;
				pStatus->dwBEKStatus = STS_ALARM;
				pStatus->dwAlarmCount	= gdwRunCount;
				Para[0]	= nDD;//kwh
				Para[1]	= nAlmDD;
				Para[2]	= 0;
				if((pCfg->wFlag_Ctrl&BIT0) == 0)//保电状态下不告警提示
					AlmInfoWrite(MT_BEK,byGRPNo,Para);
			#if(MD_GB2008)
				{
					GetTime(&Time);
					pStatus->byOldBEKAlmDay = Time.Day;
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= byGRPNo;
					Para[2]	= 0;
					Para[3]	= 2;//MT_BEK;
					Para[4]	= nDD;
					Para[5]	= nFixVal;
					WriteEvent(23,ON,Para,6);
				}				
			#endif
			}	
		}
		else if(pStatus->dwBEKStatus == STS_ALARM)
		{//告警	
			if((nDD <= nFixVal)&&((pCfg->wFlag_Ctrl&BIT0) == 0))
			{//超过跳闸值
				AlmInfoWrite(MT_BEK | 0x80,byGRPNo,Para);	//关闭告警
				for(byI=0;byI<MAX_YK_NUM;byI++)
				{
					if(pGrp->byFlag_BEKSw & (1<<byI))
					{
						pStatus->byEKAlm	&= ~BIT1;
						DExecYK((WORD)(byI+1));
						sys_AddSta(3,1);		//增加购电控跳闸次数
						#if(MD_GB2008)
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= byGRPNo;
						Para[2]	= byI+1;
						Para[3]	= MT_BEK;
						Para[4]	= nDD;
						Para[5]	= nFixVal;
						WriteEvent(7,ON,Para,6);
						#endif
						popInfoWrite(25,byGRPNo,MDW(MT_BEK,(byI+1),0,0));
						p->SwStatus[byI].byStatus		= 1;
						p->SwStatus[byI].byYKJump		= MT_BEK;
						p->SwStatus[byI].dwSecs_Jump	= indw(MREG_Y2KSECS);
						p->SwStatus[byI].dwCount_Jump	= gdwRunCount;
						p->SwStatus[byI].dwGRPBEKFlag	|= (1<<(byGRPNo-1));
					}
				}
				pStatus->dwBEKStatus	= STS_JUMP;	
			}
			else
			{//购电控恢复
				for(byI=0;byI<MAX_YK_NUM;byI++)
				{//购电控开关允许合闸
					p->SwStatus[byI].dwGRPBEKFlag &= ~(1<<(byGRPNo-1));	
				}
//				grp_GetEKAlmVal(byGRPNo,MT_BEK,&nAlmDD);
//				if(nDD > nFixVal)
//				{
					pStatus->dwBEKStatus = STS_IDLE;
//				}				
			}
		}
		else if(pStatus->dwBEKStatus == STS_JUMP)
		{//跳闸	
			if((nDD > nFixVal) || (pCfg->wFlag_Ctrl & BIT0))
			{//剩余电量大于门槛或保电投入
				pStatus->dwBEKStatus = STS_ALARM;
			}	
		}
		else
			pStatus->dwBEKStatus = STS_IDLE;
	}
	else
		pStatus->dwBEKStatus = STS_IDLE;
	for(byI=0;byI<MAX_YK_NUM;byI++)
	{//恢复开关轮次
		if(p->SwStatus[byI].byStatus)
		{
			if((pGrp->byFlag_BEKSw & (1<<byI))&&(pGrp->byFlag_EK & BIT1))
			{//购电控投入且轮次有效
				if(p->SwStatus[byI].dwGRPBEKFlag & (1<<(byGRPNo-1)))
				{					
					if((nDD > nFixVal)&&bRc)
					{//恢复					
						p->SwStatus[byI].dwGRPBEKFlag &= ~(1<<(byGRPNo-1));
					}					
				}
			}
			else
				p->SwStatus[byI].dwGRPBEKFlag &= ~(1<<(byGRPNo-1));
		}		
	}
}

static void BEKDaemon(void)
{//购电控处理
TGRPSData *p=gpGRPSData;
TSwStatus *pSwStatus=p->SwStatus;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byGRPNo,byNo;
BYTE byEKOn=0;

	if(pSysCfg->wFlag_Ctrl&BIT0)
	{//保电状态下遥控的处理方式
		for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
		{
			pSwStatus->byStatus		= 0;
			pSwStatus->dwGRPBEKFlag	= 0;
		}
		p->GrpStatus[1].byEKAlm &=~BIT1;		
	}
	for(byNo=0;byNo<MAX_GRP_NUM;byNo++)	
	{
		byGRPNo	= (BYTE)(byNo+1);
		if(grp_IsValid(byGRPNo)
	#if(MD_CSG2015)
			&&(byGRPNo == GRP_EK)
	#endif
			)
		{
			TGrp *pGrp=pGetGrp(byGRPNo);
			if(pGrp->byFlag_EK & (BIT1 | BIT0))
				byEKOn	= 1;
			p->bySwValid |= pGrp->byFlag_BEKSw;
			BEKDaemon2(byGRPNo);
		}	
		else
		{//清除该测量点所有相关控制标识
			pSwStatus	= p->SwStatus;
			for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
			{
				if(pSwStatus->byStatus)
					pSwStatus->dwGRPBEKFlag	&= ~(1<<byNo);
			}		
		}
	}
	if(byEKOn)//更新指示灯
		Var.wLedStatus	|= LED_EK;
	else
		Var.wLedStatus	&= ~LED_EK;
}

void MEKDaemon2(BYTE byGRPNo)
{//月电控
TGRPSData *p=gpGRPSData;
TGrp *pGrp=pGetGrp(byGRPNo);
TGrpStatus2 *pStatus=&p->GrpStatus[byGRPNo-1];
TSysCfg *pCfg=&gSysCfg;
long nDD,nDD1,nFixVal,nAlmVal,nLCDD=0;
DWORD Para[6];
BYTE byNo,byLCNum=0;
BOOL bRc=grpReadMCI(byGRPNo,0,&nDD);

	if((pGrp->byFlag_EK & BIT0) 
		&& bRc 
		&& ((pCfg->wFlag_Ctrl&BIT0) == 0))
	{
		p->bySwValid |= pGrp->byFlag_MEKSw;
		grp_GetEKFixVal(byGRPNo,MT_MEK,&nFixVal);
		if(pStatus->dwMEKStatus == STS_IDLE)
		{
			grp_GetEKAlmVal(byGRPNo,MT_MEK,&nAlmVal);
			byLCNum	= 0;
			for(byNo=0;byNo<MAX_YK_NUM;byNo++)
			{
				if(pGrp->byFlag_MEKSw & (1<<byNo))
				{
					if((p->SwStatus[byNo].dwGRPMEKFlag & (1<<(byGRPNo-1))) == 0)
					{//部分轮次没跳						
						break;
					}
					else
						byLCNum++;
				}
			}
			pStatus->byMEKSwNo	= byNo;
		#if(MD_CSG2015)	
			if(byLCNum)//轮次电量的80%
				nAlmVal	= nFixVal+(byLCNum-1)*pGrp->nDD_SWSkp/10+(pGrp->nDD_SWSkp/10*4)/5;			
		#endif
			if(nDD >= nAlmVal)
			{	
		#if(MD_GB2008)
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= byGRPNo;
				if(byNo < MAX_YK_NUM)
					Para[2]	= (pStatus->byMEKSwNo+1);
				else
					Para[2]	= 0;
				Para[3]	= 1;//MT_MEK;
				Para[4]	= nDD;
				Para[5]	= nFixVal;		
				WriteEvent(23,ON,Para,6);
				pStatus->byOldMEKAlmDay = Time.Day;
		#endif					
				pStatus->byEKAlm	|= BIT0;
				pStatus->dwMEKStatus = STS_ALARM;
			}
//			else
//				pStatus->byEKAlm	&= ~BIT0;

		}
		else if(pStatus->dwMEKStatus == STS_ALARM)
		{
			grp_GetEKAlmVal(byGRPNo,MT_MEK,&nAlmVal);
			byLCNum	= 0;
			for(byNo=0;byNo<MAX_YK_NUM;byNo++)
			{
				if(pGrp->byFlag_MEKSw & (1<<byNo))
				{
					if((p->SwStatus[byNo].dwGRPMEKFlag & (1<<(byGRPNo-1))) == 0)
					{//部分轮次没跳						
						break;
					}
					else
						byLCNum++;
				}
			}
			pStatus->byMEKSwNo	= byNo;
		#if(MD_CSG2015)	
			if(byLCNum)//轮次电量的80%
				nAlmVal	= nFixVal+(byLCNum-1)*pGrp->nDD_SWSkp/10+(pGrp->nDD_SWSkp/10*4)/5;			
		#endif					
			if(nDD < nAlmVal)
			{
				pStatus->dwMEKStatus = STS_IDLE;
				pStatus->byEKAlm	&= ~BIT0;
				AlmInfoWrite(MT_MEK | 0x80,byGRPNo,Para);	//关闭告警
			}
			else if(pGrp->byFlag_MEKSw & (1<<pStatus->byMEKSwNo))
			{
				pStatus->byEKAlm	|= BIT0;
		#if(MD_CSG2015)
				//获得轮次电量
				if(byLCNum)
					nFixVal	+= byLCNum*pGrp->nDD_SWSkp/10;
				Para[0]	= nDD;//kwh
				Para[1]	= nFixVal;
				Para[2]	= pStatus->byMEKSwNo+1;
				AlmInfoWrite(MT_MEK,byGRPNo,Para);
		#endif	
				if(nDD >= nFixVal)
				{
					pStatus->byEKAlm	&= ~BIT0;
		#if(MD_GB2008)
					Para[0]	= nDD;//kwh
					Para[1]	= nFixVal;
					Para[2]	= pStatus->byMEKSwNo+1;
					AlmInfoWrite(MT_MEK,byGRPNo,Para);
		#elif(MD_CSG2015)
					AlmInfoWrite(MT_MEK | 0x80,byGRPNo,Para);	//关闭告警			
		#endif
					//置超电量定值标识
					grpSetStatus(byGRPNo,2);
					DExecYK((WORD)(pStatus->byMEKSwNo+1));
					sys_AddSta(2,1);		//增加月电控跳闸次数
				#if(MD_GB2008)
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= byGRPNo;
					Para[2]	= pStatus->byMEKSwNo+1;
					Para[3]	= MT_MEK;
					Para[4]	= nDD;
					Para[5]	= nFixVal;
					WriteEvent(7,ON,Para,6);
				#endif
					p->SwStatus[pStatus->byMEKSwNo].byStatus		= 1;
					p->SwStatus[pStatus->byMEKSwNo].byYKJump		= MT_MEK;
					p->SwStatus[pStatus->byMEKSwNo].dwSecs_Jump		= indw(MREG_Y2KSECS);
					p->SwStatus[pStatus->byMEKSwNo].dwCount_Jump	= gdwRunCount;
					p->SwStatus[pStatus->byMEKSwNo].dwGRPMEKFlag	|= (1<<(byGRPNo-1));	
					popInfoWrite(25,byGRPNo,MDW(MT_MEK,(BYTE)(pStatus->byMEKSwNo+1),0,0));
				}
			}
			else
			{
				//后续没有可跳闸的轮次
				if(pGrp->byFlag_MEKSw)
					pStatus->byEKAlm	&= ~BIT0;
			}
		}
		else
			pStatus->dwMEKStatus = STS_IDLE;
	}
	byLCNum	= 0;
	grp_GetEKFixVal(byGRPNo,MT_MEK,&nFixVal);
	for(byNo=0;byNo<MAX_YK_NUM;byNo++)
	{//恢复开关轮次
		if(p->SwStatus[byNo].byStatus)
		{
			if((pGrp->byFlag_MEKSw & (1<<byNo))&&(pGrp->byFlag_EK & BIT0))
			{			
				if(p->SwStatus[byNo].dwGRPMEKFlag & (1<<(byGRPNo-1)))
				{					
					if(nDD < nFixVal)
					{					
						p->SwStatus[byNo].dwGRPMEKFlag &= ~(1<<(byGRPNo-1));
					}					
				}
		#if(MD_CSG2015)//获得轮次电量				
				nFixVal		+= pGrp->nDD_SWSkp/10;
		#endif
			}
			else
			{
				p->SwStatus[byNo].dwGRPMEKFlag	&= ~(1<<(byGRPNo-1));
			}
		}		
	}
}

static void MEKDaemon(void)
{//月电控
TGRPSData *p=gpGRPSData;
TSwStatus *pSwStatus=p->SwStatus;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byGRPNo,byNo;

	if(pSysCfg->wFlag_Ctrl&BIT0)
	{//保电状态下遥控的处理方式
		for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
		{
			pSwStatus->byStatus		= 0;
			pSwStatus->dwGRPMEKFlag	= 0;
		}
		p->GrpStatus[1].byEKAlm &= ~BIT0;
	}
	for(byNo=0;byNo<MAX_GRP_NUM;byNo++)	
	{
		byGRPNo	= (BYTE)(byNo+1);
		if(grp_IsValid(byGRPNo)
	#if(MD_CSG2015)
			&&(byGRPNo == GRP_EK)
	#endif
			)
		{
			MEKDaemon2(byGRPNo);
		}	
		else
		{//清除该测量点所有相关控制标识
			pSwStatus	= p->SwStatus;
			for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
			{
				if(pSwStatus->byStatus)
				{
					pSwStatus->dwGRPMEKFlag	&= ~(1<<byNo);
				}
			}		
		}
	}
}

static void PKDaemon2(BYTE byGRPNo)
{//功率控制
TGRPSData *p=gpGRPSData;
TGrpStatus2 *pStatus=&p->GrpStatus[byGRPNo-1];
TGrp *pGrp=pGetGrp(byGRPNo);
TSysCfg *pSysCfg=&gSysCfg; 
long nFixVal,nPower;
DWORD dwRc,dwDelay,Para[4];
BYTE byPKType,byNo,byI;

	if((pSysCfg->wFlag_Ctrl&BIT0) == 0)
	{//非保电状态
		if(grp_GetPKFixVal(byGRPNo,&gSysTime,&byPKType,&nFixVal,&dwRc))
		{
			pStatus->byPKType	= byPKType;
			grpReadAI(byGRPNo,0,&nPower);
			if(pStatus->dwPKStatus == STS_IDLE)
			{		
				if(nPower >= nFixVal)
				{//功率越限				
					pStatus->dwAlarmCount	= gdwRunCount;
					pStatus->dwPKStatus		= STS_ALARM;
				}
				else
				{
					pStatus->byPKAlm	= 0;
	#if(MD_CSG2015)//跳闸后恢复处理
					for(byNo=0;byNo<MAX_YK_NUM;byNo++)
					{
						if(pGrp->byFlag_PKSw & (1<<(byNo)))
						{
							if(p->SwStatus[byNo].GRPPKFlag[byPKType-MT_PDPK] & (1<<(byGRPNo-1)))
							{//判断该轮次是否该恢复							
								Para[3]	= ((DWORD)(gdwRunCount-pStatus->dwAlarmCount))/1000;
								dwDelay	= pSysCfg->dwSecs_PKResume;
								if(dwDelay == 0)//缺省10分钟
									dwDelay	= 600;
								if(Para[3] >= dwDelay)
								{			
									p->SwStatus[byNo].GRPPKFlag[byPKType-MT_PDPK] &= ~(1<<(byGRPNo-1));
								}
							}
						}
					}
	#endif
				}
			}
			else if(pStatus->dwPKStatus == STS_ALARM)
			{
				if(nPower < nFixVal)
				{
					AlmInfoWrite((BYTE)(byPKType|0x80),byGRPNo,Para);	//关闭告警显示
					pStatus->dwPKStatus = STS_IDLE;	
					pStatus->byPKAlm	= 0;
					pStatus->dwAlarmCount = gdwRunCount;
				}
				else 
				{//超定值
					grpSetStatus(byGRPNo,1);				
					for(byNo=0;byNo<MAX_YK_NUM;byNo++)
					{
						if(pGrp->byFlag_PKSw & (1<<byNo))
						{
							if((p->SwStatus[byNo].GRPPKFlag[byPKType-MT_PDPK] & (1<<(byGRPNo-1))) == 0)
							{//部分轮次没跳							
								break;
							}
						}
					}
					pStatus->byPKSwNo	= byNo;				
					if(byNo < MAX_YK_NUM)
					{//判断告警时间					
						pStatus->byPKAlm   = (1<<(7-byPKType));					
						Para[0]	= nPower/1000;
						Para[1]	= nFixVal/1000;
						Para[2]	= byNo+1;
						Para[3]	= ((DWORD)(gdwRunCount-pStatus->dwAlarmCount))/1000;
					#if(MD_CSG2015)
						dwDelay	= pSysCfg->dwSecs_PKJumpAlm;
						if(dwDelay == 0)//缺省3分钟
							dwDelay	= 3*60;
					#elif(MD_GB2008)
						dwDelay	= (pSysCfg->Min_PKAlarm[byNo]*60);	
						if((Var.AppCfg.byUserID != MAR_JI_BEI)
							&&(Var.AppCfg.byUserID != MAR_HEI_LONG_JIANG))
						{
							if(dwDelay == 0)
								dwDelay	= 300;
						}
					#endif					
						if(byPKType == MT_PDPK)
						{//功率下浮控，按照05F12告警时间
						#if(MD_GB2008)
							dwDelay	= (pGrp->Min_PDAlm[byNo]*60);
						#endif
							if(dwDelay == 0)
								dwDelay	= 240;      //..300此系数告警合格，但一轮跳闸没有 适应冀北三晖台体
						}					
						if(dwDelay < Para[3])
							Para[3]	= 0;
						else
							Para[3]	= dwDelay-Para[3];
//						Trace("%d轮次，时间%d",byNo,Para[3]);
						AlmInfoWrite(byPKType,byGRPNo,Para);					
						if(Para[3] == 0)
						{
							AlmInfoWrite((BYTE)(byPKType|0x80),byGRPNo,Para);	//关闭告警显示
							pStatus->byPKAlm	= 0;						
							p->SwStatus[pStatus->byPKSwNo].nPKFix		= nFixVal;
							p->SwStatus[pStatus->byPKSwNo].byJumpGRPNo	= byGRPNo;
							p->SwStatus[pStatus->byPKSwNo].nJumpPower	= nPower;
							DExecYK((WORD)(pStatus->byPKSwNo+1));
//							popInfoWrite(26,0,MDW(byPKType,pStatus->byPKSwNo,0,0));
							sys_AddSta(4,1);		//增加功控跳闸次数
							p->SwStatus[pStatus->byPKSwNo].byStatus			= 1;
							p->SwStatus[pStatus->byPKSwNo].byYKJump			= byPKType;
							p->SwStatus[pStatus->byPKSwNo].TMNo[byGRPNo-1]	= LHBYTE(dwRc);
							p->SwStatus[pStatus->byPKSwNo].byEventRecFlag	= 1;
							p->SwStatus[pStatus->byPKSwNo].dwSecs_Jump		= indw(MREG_Y2KSECS);
							p->SwStatus[pStatus->byPKSwNo].dwCount_Jump		= gdwRunCount;
							p->SwStatus[pStatus->byPKSwNo].GRPPKFlag[byPKType-MT_PDPK] |= (1<<(byGRPNo-1));
							p->SwStatus[pStatus->byPKSwNo].dwSecs_AckResume	= 0;
							popInfoWrite(26,byGRPNo,MDW(byPKType,(BYTE)(pStatus->byPKSwNo+1),0,0));
							if(byPKType == MT_TMPK)
								p->SwStatus[pStatus->byPKSwNo].TMNo[byGRPNo-1]	= LHBYTE(dwRc);
							else if(byPKType == MT_PDPK)
								p->SwStatus[byNo].byPDPKRecFlag	= 1;
							//.pStatus->dwPKStatus = STS_IDLE;
							pStatus->dwPKStatus = STS_JUMP;
							pStatus->dwJumpTime	= gdwRunCount;
						}
					}
				}	
				//恢复遥控轮次
				for(byNo=0;byNo<MAX_YK_NUM;byNo++)
				{
					if(pGrp->byFlag_PKSw & (1<<byNo))
					{
						if(p->SwStatus[byNo].byStatus)
						{//已跳闸
							for(byI=0;byI<4;byI++)
							{
								if(byI != (BYTE)(byPKType-MT_PDPK))
								{
									p->SwStatus[byNo].GRPPKFlag[byI] &= ~(1<<(byGRPNo-1));
								}
							}							
							if((LHBYTE(dwRc) != p->SwStatus[byNo].TMNo[byI]) 
								&& (byPKType == MT_TMPK))
							{
								p->SwStatus[byNo].GRPPKFlag[3]		&= ~(1<<byNo);
								if(LHBYTE(dwRc) != p->SwStatus[byNo].TMNo[byGRPNo-1])
									popInfoWrite(15,byGRPNo,(BYTE)(byNo+1));
							}	
						}					
					}
					else
					{//对应轮次不再控制范围
						p->SwStatus[byNo].GRPPKFlag[0] &= ~(1<<(byGRPNo-1));
						p->SwStatus[byNo].GRPPKFlag[1] &= ~(1<<(byGRPNo-1));
						p->SwStatus[byNo].GRPPKFlag[2] &= ~(1<<(byGRPNo-1));
						p->SwStatus[byNo].GRPPKFlag[3] &= ~(1<<(byGRPNo-1));
					}
				}
			} 
			else if(STS_JUMP == pStatus->dwPKStatus)
			{//跳闸状态
				if((DWORD)(gdwRunCount-pStatus->dwJumpTime) > 60000)
				{//一轮跳完后等待1分钟
					pStatus->dwAlarmCount	= gdwRunCount;
					pStatus->dwPKStatus = STS_IDLE;
				}
			}
			else
				pStatus->dwPKStatus = STS_IDLE;
		}
		else
		{//功率控制无效		
			pStatus->byPKAlm	= 0;
			pStatus->byPKType	= 0xFF;
			pStatus->dwPKStatus = STS_IDLE;
			for(byI=0;byI<MAX_YK_NUM;byI++)
			{
				p->SwStatus[byI].GRPPKFlag[0]	&= ~(1<<(byGRPNo-1));
				p->SwStatus[byI].GRPPKFlag[1]	&= ~(1<<(byGRPNo-1));
				p->SwStatus[byI].GRPPKFlag[2]	&= ~(1<<(byGRPNo-1));
				p->SwStatus[byI].GRPPKFlag[3]	&= ~(1<<(byGRPNo-1));
			}
		}
	}
	else
	{
		pStatus->byPKAlm	= 0x00;
	}
}

static void PKDaemon(void)
{//功率控制处理
TGRPSData *p=gpGRPSData;
TSwStatus *pSwStatus=p->SwStatus;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byGRPNo,byNo,byPKOn=0;
#if(MD_GB2008)
BYTE byJ;

	for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
	{
		if(pSwStatus->byPDPKRecFlag)
		{//下浮控控后冻结值计算
			dwTime	= ((DWORD)(gdwRunCount-pSwStatus->dwCount_Jump))/1000;
			if(grp_IsValid(p->byJumpGRPNo))
			{
				TGrp *pGrp;
				DWORD dwTime;
				pGrp	= pGetGrp(p->byJumpGRPNo);
				if(dwTime >= (DWORD)(pGrp->byMin_PDDelay*60))
				{
					p->byPDPKRecFlag	= 0;
//..					grpReadAI(p->byJumpGRPNo,0,&pGrp->nPower_PDFrz);
					FreshPara(FLAG_GRP);
				}	
			}
			else
				p->byPDPKRecFlag	= 0;
		}
		if(pSwStatus->byEventRecFlag 
			&&((pSwStatus->byYKJump == MT_PDPK)||(pSwStatus->byYKJump == MT_BTPK)||(pSwStatus->byYKJump == MT_FRPK)||(pSwStatus->byYKJump == MT_TMPK)))
		{
			dwTime	= ((DWORD)(gdwRunCount-pSwStatus->dwCount_Jump))/1000;
			if(dwTime >= 120)
			{
				DWORD Para[8];
				Para[0]		= indw(MREG_Y2KSECS);
				Para[1]		= pSwStatus->byJumpGRPNo;
				Para[2]		= (BYTE)(byI+1);
				Para[3]		= pSwStatus->byYKJump;
				Para[4]		= pSwStatus->nJumpPower;
				grpReadAI(pSwStatus->byJumpGRPNo,0,(long*)&Para[5]);
				Para[6]		= pSwStatus->nPKFix;
				WriteEvent(6, ON, Para, 7);
				pSwStatus->byEventRecFlag	= 0;
			}
		}
	}
#endif
	if(pSysCfg->wFlag_Ctrl&BIT0)
	{//保电状态下功控的处理方式
		pSwStatus	= p->SwStatus;
		for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
		{
			pSwStatus->byStatus		= 0;
			memset(pSwStatus->GRPPKFlag,0,sizeof(pSwStatus->GRPPKFlag));
		}
//		return;
	}
	for(byNo=0;byNo<MAX_GRP_NUM;byNo++)	
	{
		byGRPNo	= (BYTE)(byNo+1);
		if(grp_IsValid(byGRPNo)
	#if(MD_CSG2015)
			&&(byGRPNo == GRP_PK)
	#endif
			)
		{
			TGrp *pGrp=pGetGrp(byGRPNo);
			if(pGrp->byFlag_PK & BIT0)//0f
				byPKOn	= 1;
			if(byPKOn == 1)
			{//功控投入状态下才进入
				p->bySwValid |= pGrp->byFlag_PKSw;
				PKDaemon2(byGRPNo);
			}
		}
#if(MD_CSG2015)
		if((byPKOn == 0) || (byGRPNo != GRP_PK))
#else
		else
#endif
		{//清除该测量点所有相关控制标识
			pSwStatus	= p->SwStatus;
			for(byI=0;byI<MAX_YK_NUM;byI++,pSwStatus++)
			{
				if(pSwStatus->byStatus)
				{
					pSwStatus->GRPPKFlag[0]	&= ~(1<<byNo);
					pSwStatus->GRPPKFlag[1]	&= ~(1<<byNo);
					pSwStatus->GRPPKFlag[2]	&= ~(1<<byNo);
					pSwStatus->GRPPKFlag[3]	&= ~(1<<byNo);
				}	
			}		
		}
	}
	if(byPKOn)
		Var.wLedStatus	|= LED_PK;
	else
		Var.wLedStatus	&= ~LED_PK;		
}

BOOL IsAlmStatusEX(void)
{
TGRPSData *p=gpGRPSData;

	if(NULLP == p)
		return FALSE;
	if((p->GrpStatus[0].byPKAlm)||(p->GrpStatus[1].byEKAlm&0x03))
		return TRUE;
	else
		return FALSE;
}

static void LedDaemon(void)
{
BYTE byNo;
BYTE LedNo[] = {LED_YK1,LED_YK2,LED_YK3,LED_YK4,LED_BD,LED_PK,LED_EK};
TGRPSData *p=gpGRPSData;	
/*	for(byNo=0;byNo<MAX_YK_NUM;byNo++)
	{
		if(p->SwStatus[byNo].byStatus && p->SwStatus[byNo].byYKFlag)
		{//遥控状态指示
			p->byGREENLedStatus	|= BIT4;
			break;
		}
	}*/
	p->byGREENLedStatus	 = Var.wLedStatus;
	p->byREDLedStatus		&= p->byREDLedGliStatus;
	p->byREDLedStatus		^= p->byREDLedGliStatus;
	if(p->byGREENLedStatus & LED_PK)
		LedOn_GX(LED_PK);
	else
		LedOff_GX(LED_PK);
	if(p->byGREENLedStatus & LED_EK)
		LedOn_GX(LED_EK);
	else
		LedOff_GX(LED_EK);
	if((p->GrpStatus[0].byPKAlm)||(p->GrpStatus[1].byEKAlm&0x03))
		LedOn_GX(LED_ALM_MOUDULE);
	else
		LedOff_GX(LED_ALM_MOUDULE);
	for(byNo=1;byNo<5;byNo++)
	{//状态指示
		if(p->byREDLedGliStatus & (1<<byNo))
		{//闪烁的指示灯
			LedFlicker_GX(LedNo[byNo-1]);
		}	
		else if(p->SwStatus[byNo-1].byStatus)
		{
			LedOn_GX(LedNo[byNo-1]);
		}
		else
		{
			LedOff_GX(LedNo[byNo-1]);
		}
	}
}
//..未验证
void SWDaemon(void)
{//5秒钟检测1次
	TGRPSData *p=gpGRPSData;
	TSwStatus *pSwStatus=&p->SwStatus[MAX_YK_NUM-1];
//..	TGrpStatus2 *pGrpStatus;
	static DWORD dwCount=0;
	DWORD dwTime,dwRc,Tmp[4];
	TGrp *pGrp;
	long mDD,nTime,nFixVal,nPower;
//..	DWORD Para[8];
	BYTE byNo,byI,byJ,byGRPNo,byPKType,bySwNo;
	TTime Time;

	if((dwCount % 5) == 0)
	{
		for(byNo=0;byNo<MAX_YK_NUM;byNo++,pSwStatus--)
		{
			bySwNo	= MAX_YK_NUM-byNo;
			if(pSwStatus->byPDPKRecFlag)
			{//下浮控控后冻结值计算
				dwTime	= ((DWORD)(gdwRunCount-pSwStatus->dwCount_Jump))/1000;
				pGrp	= pGetGrp(pSwStatus->byJumpGRPNo);
// 				if(dwTime >= (DWORD)(pGrp->byMin_PDDelay*60))
// 				{
// 					pSwStatus->byPDPKRecFlag	= 0;
// 					if(grp_IsValid(pSwStatus->byJumpGRPNo))
// 					{
// 					//..	grpReadAI(pSwStatus->byJumpGRPNo,0,&pGrp->nPower_PDFrz);
// 						FreshPara(FLAG_GRP);
// 					}
// 				}
			}
			if(pSwStatus->byEventRecFlag)
			{//未记录事件
				if(pSwStatus->byYKJump == MT_YK)
				{//记录遥控跳闸事件
					dwTime	= ((DWORD)(gdwRunCount-pSwStatus->dwCount_Jump))/1000;
					if(dwTime >= 120)
					{
// 						Para[0]		= indw(MREG_Y2KSECS);
// 						Para[1]		= bySwNo;
// 						Para[2]		= p->nJumpPower;
// 						Para[3]		= grpGetPower();
// 						WriteEvent(5, ON, Para, 4);
						pSwStatus->byEventRecFlag	= 0;
					}
				}
				else if((pSwStatus->byYKJump == MT_PDPK)||(pSwStatus->byYKJump == MT_BTPK)||(pSwStatus->byYKJump == MT_FRPK)||(pSwStatus->byYKJump == MT_TMPK))
				{//功控跳闸事件
					dwTime	= ((DWORD)(gdwRunCount-pSwStatus->dwCount_Jump))/1000;
					if(dwTime >= 120)
					{
// 						Para[0]		= indw(MREG_Y2KSECS);
// 						Para[1]		= p->byJumpGRPNo;
// 						Para[2]		= bySwNo;
// 						Para[3]		= p->byYKJump;
// 						Para[4]		= p->nJumpPower;
// 						grpReadAI(pSwStatus->byJumpGRPNo,0,(long*)&Para[5]);
// 						Para[6]		= p->nPKFix;
// 						WriteEvent(6, ON, Para, 7);
						pSwStatus->byEventRecFlag	= 0;
					}
				}
				else
					pSwStatus->byEventRecFlag	= 0;
			}//if(p->byEventRecFlag)
			if(pSwStatus->byStatus == 0)
			{
				continue;
			}
			if(pSwStatus->byYKFlag)
			{//遥控目前还有效
				if(pSwStatus->byXDFlag == 0)
				{
					nTime	= indw(MREG_Y2KSECS)-pSwStatus->dwSecs_XDStart;
					if(nTime > (long)(pSwStatus->dwMins_XD*60))
					{
						pSwStatus->byYKFlag	= 0;
						//..popInfoWrite(24,bySwNo,0);
					}
				}
			}
			else if((p->bySwValid & (1<<(bySwNo-1))) == 0)
			{//检查功控/电控轮次是否有效
				memset(pSwStatus,0,sizeof(TSwStatus));
				continue;
			}
			for(byI=0;byI<MAX_GRP_NUM;byI++)
			{
				byGRPNo	= (BYTE)(byI+1);
				if(pSwStatus->dwGRPMEKFlag & (1<<byI))	
				{//检查月电控跳闸标识
					pGrp	= pGetGrp(byGRPNo);
					if(pGrp->byValid == 0)
					{
						pSwStatus->dwGRPMEKFlag &= ~(1<<byI);
					}
					else
					{
						grp_GetEKFixVal(byGRPNo,MT_MEK,&nFixVal);
						grpReadMCI(byGRPNo,0,&mDD);
					#if(MD_CSG2015)
 						if((mDD < nFixVal)||((pGrp->byFlag_EK & BIT0) == 0)
 							||(!(pGrp->byFlag_MEKSw & (1<<(bySwNo-1)))))
 							pSwStatus->dwGRPMEKFlag &= ~(1<<byI);

					#elif(MD_GB2008)
 						if((mDD < nFixVal)||((pGrp->byFlag_EK & BIT0) == 0)
 							||(!(pGrp->byFlag_EKSw & (1<<(bySwNo-1)))))
 							pSwStatus->dwGRPMEKFlag &= ~(1<<byI);
					#endif
					}
				}
				if(pSwStatus->dwGRPBEKFlag & (1<<byI))	
				{//检查购电控跳闸标识
					pGrp	= pGetGrp(byGRPNo);
					if(pGrp->byValid == 0)
						pSwStatus->dwGRPBEKFlag &= ~(1<<byI);
					else
					{
						grpReadMCI(byGRPNo,10,&mDD);
					#if(MD_CSG2015)
						grp_GetEKFixVal(byGRPNo,MT_MEK,&nFixVal);
						if((mDD > nFixVal)||((pGrp->byFlag_EK & BIT1) == 0)
 							||(!(pGrp->byFlag_BEKSw & (1<<(bySwNo-1)))))
 							pSwStatus->dwGRPBEKFlag &= ~(1<<byI);

					#elif(MD_GB2008)
						grp_GetEKResumFixVal(byGRPNo,MT_BEK,bySwNo,&nFixVal);
 						if((mDD > nFixVal)||((pGrp->byFlag_EK & BIT1) == 0)
 							||(!(pGrp->byFlag_EKSw & (1<<(bySwNo-1)))))
 							pSwStatus->dwGRPBEKFlag &= ~(1<<byI);
					#endif
					}
				}
			}
			Tmp[0]	= Tmp[1]	= Tmp[2] = Tmp[3]	= 0;
			for(byI=0;byI<MAX_GRP_NUM;byI++)
			{
				if((pSwStatus->GRPPKFlag[0] & (1<<byI))
			#if(MD_GB2008)
					||(pSwStatus->GRPPKFlag[1] & (1<<byI))
			#endif
					||(pSwStatus->GRPPKFlag[2] & (1<<byI))||(pSwStatus->GRPPKFlag[3] & (1<<byI)))
				{//以前发生过跳闸
					byGRPNo	= (BYTE)(byI+1);
					grpReadAI(byGRPNo,0,&nPower);
					pGrp	= pGetGrp(byGRPNo);
					GetTime(&Time);
					if((!grp_GetPKFixVal(byGRPNo,&Time,&byPKType,&nFixVal,&dwRc))
						||(!(pGrp->byFlag_PKSw & (1<<(bySwNo-1)))))
					{
						pSwStatus->GRPPKFlag[0]		&= ~(1<<byI);
			#if(MD_GB2008)
						pSwStatus->GRPPKFlag[1]		&= ~(1<<byI);
			#endif
						pSwStatus->GRPPKFlag[2]		&= ~(1<<byI);
						pSwStatus->GRPPKFlag[3]		&= ~(1<<byI);
					}
					else
					{
						for(byJ=MT_PDPK;byJ<=MT_TMPK;byJ++)
						{
							if(byPKType != byJ)
							{
								pSwStatus->GRPPKFlag[byJ-MT_PDPK]		&= ~(1<<byI);
							}
						}
						if(byPKType == MT_TMPK)
						{
							if((LHBYTE(dwRc) != pSwStatus->TMNo[byI]))//||(LLBYTE(dwRc) == 0))
							{
								pSwStatus->GRPPKFlag[3]		&= ~(1<<byI);
								if(LHBYTE(dwRc) != pSwStatus->TMNo[byI])
									popInfoWrite(15,byGRPNo,bySwNo);
							}

						}
						if(nPower < nFixVal)
						{
							Tmp[byPKType-MT_PDPK]	|= 1<<byI;
						}
					}
				}
			}//for(byI=0;byI<MAX_GRP_NUM;byI++)
			if((pSwStatus->dwGRPBEKFlag==0)&&(pSwStatus->dwGRPMEKFlag==0)&&(pSwStatus->byYKFlag == 0)
				&&(pSwStatus->GRPPKFlag[0]==0)
		#if(MD_GB2008)
				&&(pSwStatus->GRPPKFlag[1]==0)
		#endif
				&&(pSwStatus->GRPPKFlag[2]==0)&&(pSwStatus->GRPPKFlag[3]==0))
			{//置开关状态为闭合
				pSwStatus->byStatus	= 0;
			}
			else if(pSwStatus->dwGRPBEKFlag || pSwStatus->dwGRPMEKFlag || pSwStatus->byYKFlag)
			{//输出脉冲信号//检查(1分钟定时跳闸)
				dwTime	= indw(MREG_Y2KSECS); 
				if(dwTime < pSwStatus->dwSecs_Jump)
					pSwStatus->dwSecs_Jump	= dwTime;
				nTime	= dwTime-pSwStatus->dwSecs_Jump;
				if((nTime >= 60)&&((p->dwYKStatus & EXE_YK) == 0))
				{
					DExecYK((WORD)(bySwNo));
					pSwStatus->dwSecs_Jump	= dwTime;
				}
			}
			else if(pSwStatus->GRPPKFlag[0] 
		#if(MD_GB2008)
				|| pSwStatus->GRPPKFlag[1] 
		#endif
				|| pSwStatus->GRPPKFlag[2] || pSwStatus->GRPPKFlag[3])
			{//检查
				if((pSwStatus->GRPPKFlag[0] != Tmp[0]) 
		#if(MD_GB2008)
					|| (pSwStatus->GRPPKFlag[1] != Tmp[1]) 
		#endif
					|| (pSwStatus->GRPPKFlag[2] != Tmp[2]) || (pSwStatus->GRPPKFlag[3] != Tmp[3]))
				{//在所有功率均小于定值时不再输出跳闸信号
					dwTime	= indw(MREG_Y2KSECS); 
					if(dwTime < pSwStatus->dwSecs_Jump)
						pSwStatus->dwSecs_Jump	= dwTime;
					nTime	= dwTime-pSwStatus->dwSecs_Jump;
				if((nTime >= 60)&&((p->dwYKStatus & EXE_YK) == 0))
					{
						DExecYK(bySwNo);
						pSwStatus->dwSecs_Jump	= dwTime;
					}
				}
			}
		}
			//告警输出判断
 		if(gdwAlmFlag)
 			gpioSet(YK_ALARM,ON);
 		else
 			gpioSet(YK_ALARM,OFF);
	#if(MODE_YK	== MODE_YK_IO)	
		pSwStatus=&p->SwStatus[0];
		for(byNo=0;byNo<MAX_YK_NUM;byNo++,pSwStatus++)
		{
			if(pSwStatus->byStatus)
				gpioSet(Type[byNo],ON);
			else
				gpioSet(Type[byNo],OFF);
		}
	#endif		
		//产生一个上升沿锁存输出()
		gpioSet(YK_EXE,OFF);
		MySleep(10);
		gpioSet(YK_EXE,ON);

	}	
}
//..已验证
void CloseYKDaemon(void)
{//..暂时定为2s
	TGRPSData *p=gpGRPSData;
	BYTE byYKNum;
	for(byYKNum = 0; byYKNum<MAX_YK_NUM;byYKNum++)
	{
		if((p->YKStatus[byYKNum] ==0xA5)&&((gdwRunCount-p->YKLastTime[byYKNum])>2000))
		{
			p->YKLastTime[byYKNum] = 0; //..???????????? 开始计时
			p->YKStatus[byYKNum] =0x0;
			OpenAllYK(1<<byYKNum);
//			Trace("close Yk");
		}
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : CtrlDaemon
//	函数功能 : 控制执行
//	处理过程 : 
//	备    注 : 1秒进入1次
//	作    者 : jiangjy
//	时    间 : 2015年6月16日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void CtrlDaemon(void)
{
	//保电状态变更检查
	BDDaemon();
	//遥控处理
	YKDaemon();		
	//购电控处理
	BEKDaemon();
	//月电控处理
	MEKDaemon();
	//功控处理
	PKDaemon();	
	//指示灯输出控制
	LedDaemon();	
	SWDaemon();
	//..执行时间到，取消遥控
	CloseYKDaemon();
	//..YKtest
//..	YKTestDaemon();
}
//0-功控跳闸输出状态,1-月电控跳闸输出状态,2-购电控跳闸输出状态,
//3-功控越限告警状态,4-电控越限告警状态
static DWORD grpStatusRead2(BYTE byGRPNo,DWORD dwNo)
{
TGRPSData *p=gpGRPSData;
TGrpStatus2 *pGrpStatus;
DWORD dwTmp=0;
BYTE byNo;

	if((NULLP == p) || ((BYTE)(byGRPNo-1)>=MAX_GRP_NUM))
		return 0;
	pGrpStatus		= &p->GrpStatus[byGRPNo-1];
	if(dwNo < 3)
	{
		for(byNo=0;byNo<MAX_YK_NUM;byNo++)
		{
			if(p->SwStatus[byNo].byStatus == 0)
				continue;
			if(dwNo == 0)
			{//功控跳闸输出状态
				if(p->SwStatus[byNo].GRPPKFlag[0] & (1<<(byGRPNo-1)))
					dwTmp	|= (1<<byNo);
				if(p->SwStatus[byNo].GRPPKFlag[1] & (1<<(byGRPNo-1)))
					dwTmp	|= (1<<byNo);
				if(p->SwStatus[byNo].GRPPKFlag[2] & (1<<(byGRPNo-1)))
					dwTmp	|= (1<<byNo);
				if(p->SwStatus[byNo].GRPPKFlag[3] & (1<<(byGRPNo-1)))
					dwTmp	|= (1<<byNo);
			}
			else if(dwNo == 1)
			{//月电控跳闸输出状态
				if(p->SwStatus[byNo].dwGRPMEKFlag & (1<<(byGRPNo-1)))
					dwTmp	|= (1<<byNo);
			}
			else if(dwNo == 2)
			{//购电控跳闸输出状态
				if(p->SwStatus[byNo].dwGRPBEKFlag & (1<<(byGRPNo-1)))
					dwTmp	|= (1<<byNo);
			}
		}
		return dwTmp;
	}
	else if(dwNo == 3)
		return (DWORD)(pGrpStatus->byPKAlm&0x7F);
	else if(dwNo == 4)
		return (DWORD)pGrpStatus->byEKAlm;
	return 0;
}

void InitCtrlModule(void)
{//初始化控制功能模块
TGRPSData *p=gpGRPSData;
TSysCfg *pCfg=&gSysCfg;
long nLeftDD;
TGrp *pGrp;
long nAlmDD,nFixVal;
DWORD dwgrpStatus;
BYTE byI,byJ,byGRPNo,byInBD=0;

	p->byEnBHCtrl	= 0;
	for(byI=0;byI<MAX_GRP_NUM;byI++)
	{
		byGRPNo	= (BYTE)(byI+1);
		if(!grp_IsValid(byGRPNo))
			continue;
		pGrp	= pGetGrp(byGRPNo);		
		if((pGrp->byFlag_EK & BIT1) == 0)
			continue;
		if(grpReadLeftDD(byGRPNo,&nLeftDD))
		{
			nLeftDD /= 10;
			if(!grp_GetEKAlmVal(byGRPNo,MT_BEK,&nAlmDD))
				byInBD	= 1;
			else if(!grp_GetEKFixVal(byGRPNo,MT_BEK,&nFixVal))
				byInBD	= 1;
			else if((nLeftDD<nAlmDD)&&(nLeftDD<=nFixVal))
			{//是否已执行遥控了？如果是已经执行了遥控的，一上电时补跳的则可能剩余电量的确是同时小于报警门限和跳闸门限，则允许跳闸
				//判断是已经是跳闸状态下。
				for(byJ=0;byJ<3;byJ++)
				{
					dwgrpStatus = grpStatusRead2(byGRPNo,byJ);
					if(dwgrpStatus)
						break;
				}
				if(byJ >= 3)
					byInBD	= 1;
			}
			else
			{//..保电
				byInBD	= 1;
			}
		}
	}
	if(byInBD)
	{//进入保电状态
		pCfg->wFlag_Ctrl	|= BIT0;
		pCfg->dwMins_BD		= 0;
	}

	for(byI = 0; byI<MAX_YK_NUM;byI++)
	{
		if((p->YKStatus[byI] ==0xA5)&&((gdwRunCount-p->YKLastTime[byI])>2000))
		{
			p->YKLastTime[byI] = 0;
			p->YKStatus[byI] =0x0;
			OpenAllYK(1<<byI);
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ykSet
//	函数功能 : 设置遥控
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月25日
//	返 回 值 : BOOL
//	参数说明 : BYTE byYKNo,
//				DWORD dwAlmTime,
//				DWORD dwXDTime
///////////////////////////////////////////////////////////////
BOOL ykSet(BYTE byYKNo,DWORD dwAlmTime,DWORD dwXDTime)
{
TGRPSData *p=gpGRPSData;
TSysCfg *pSysCfg=&gSysCfg;
BYTE bySwNo=sys_Yk2LC(byYKNo);

	if(bySwNo == 0)
		return FALSE;
	bySwNo	-= 1;
	if(bySwNo >= MAX_YK_NUM)
		return FALSE;
	if(p == NULLP)
		return FALSE;
	if(pSysCfg->wFlag_Ctrl&BIT0)
	{//保电投入状态
		return FALSE;
	}
// 	if(dwAlmTime == 0)
// 		dwAlmTime = 10;//默认10分钟  默认十分钟放在初始化的时候，0还是无告警时间
	p->Yk[bySwNo].dwATime	= dwAlmTime*60;
	p->Yk[bySwNo].dwXDTime	= dwXDTime;	
	if(p->byFlag_YKSW	& (1<<bySwNo))		//已投入遥控开关
		return TRUE;
	p->Yk[bySwNo].dwStatus	= STS_IDLE;
	p->Yk[bySwNo].dwTime	= gdwRunCount;
	p->YkSeq[p->byYKWPtr%MAX_YK_NUM] = (BYTE)(bySwNo+1);
	p->byFlag_YKSW			|= (1<<bySwNo);
	p->byYKWPtr++;
	return TRUE;
}

BOOL ykClr(BYTE byYKNo)
{//清除遥控
TGRPSData *p=gpGRPSData;
BYTE byTmp,bySwNo=(BYTE)sys_Yk2LC(byYKNo);
DWORD dwTmp;

	if(bySwNo == 0)
		return FALSE;
	byTmp	= bySwNo-1;
	if(byTmp >= MAX_YK_NUM)
		return FALSE;
	if(p->SwStatus[byTmp].byStatus)
	{		
		p->byFlag_YKSW	&= ~(1<<byTmp);
		p->SwStatus[byTmp].byYKFlag	= 0;
		popInfoWrite(24,bySwNo,0);
		//此开关不是购电控或月电控跳的
		if((p->SwStatus[byTmp].dwGRPBEKFlag&GRP_MASK) 
			|| (p->SwStatus[byTmp].dwGRPMEKFlag&GRP_MASK))
			return TRUE;
		//此开关不是功率控制跳的
		if((p->SwStatus[byTmp].GRPPKFlag[0]&GRP_MASK) 
			|| (p->SwStatus[byTmp].GRPPKFlag[1]&GRP_MASK) 
			|| (p->SwStatus[byTmp].GRPPKFlag[2]&GRP_MASK) 
			|| (p->SwStatus[byTmp].GRPPKFlag[3]&GRP_MASK))
			return TRUE;
		p->SwStatus[byTmp].byStatus	= 0;
	}
	else 
	{
		dwTmp	= (DWORD)(gdwRunCount-p->Yk[byTmp].dwTime)/10;
		if(dwTmp < 500)
		{//防止连续发跳闸、合闸时无法执行(测试用)
			MySleep(5000-dwTmp*10);
		}
		p->byFlag_YKSW	&= ~(1<<byTmp);
		p->SwStatus[byTmp].byYKFlag	= 0;
	}
	return TRUE;
}

/**************************************************************
 *	函 数 名 : ykJumpStatus
 *	函数功能 : 获取遥控跳闸状态
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月5日
 *	返 回 值 : BYTE 0-遥控跳闸开关状态，1-控制输出回路开关接入状态量，2-控制输出回路开关接入状态变位标识
 *	参数说明 : void
**************************************************************/
BYTE ykJumpStatus(BYTE byType)	
{
TGRPSData *p=gpGRPSData;
BYTE byStatus=0,byNo;
	
	if(byType == 0)
	{
		for(byNo=0;byNo<MAX_YK_NUM;byNo++)
		{
			if(p->SwStatus[byNo].byStatus)
			{
				if((p->SwStatus[byNo].byYKFlag)//遥控
					||(p->SwStatus[byNo].dwGRPBEKFlag&BIT1)//购电控
					||(p->SwStatus[byNo].dwGRPMEKFlag&BIT1)//月电控
					||(p->SwStatus[byNo].GRPPKFlag[0]&BIT0)//临时限电
					||(p->SwStatus[byNo].GRPPKFlag[2]&BIT0)//厂休控
					||(p->SwStatus[byNo].GRPPKFlag[3]&BIT0)//时段控
					)
					byStatus	|= (1<<byNo);
			}
		}
	}
	else if(byType==1)
		byStatus = p->bySwStatusOk;
	else
	{
		byStatus = p->bySwBWRemark;
		p->bySwBWRemark = 0;
	}
	return byStatus;
}
BOOL IsYKJump(void)	
{
TGRPSData *p=gpGRPSData;
BYTE byNo;

	for(byNo=0;byNo<MAX_YK_NUM;byNo++)
	{
		if(p->SwStatus[byNo].byYKFlag == 1)
			return TRUE;
		else
			return FALSE;
	}
	return FALSE;
}
#endif