 ///////////////////////////////////////////////////////////////
//	文 件 名 :grpPara.c
//	文件功能 :总加组参数配置
//	作    者 : jjy
//	创建时间 : 2007年11月14日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

/**************************************************************
 *	函 数 名 : grp_IsValid
 *	函数功能 : 总加组是否有效标志
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月4日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo
**************************************************************/
BOOL grp_IsValid(BYTE byGRPNo)
{
TSysCfg *pSysCfg=&gSysCfg;	
TGrp *p=pGetGrp(byGRPNo);

	VAR_RESERVATION(pSysCfg);

	if((BYTE)(byGRPNo-1) >= MAX_GRP_NUM)
		return FALSE;
	if(p->byValid)
		return TRUE;
	return FALSE;
}

BYTE grp_NumRead(void)
{
TSysCfg *pSysCfg=&gSysCfg;

	return pSysCfg->byGRPNum;
}

/**************************************************************
 *	函 数 名 : grp_Add
 *	函数功能 : 添加一个总加组设备
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : 
//				TGrpCfg *pGrpCfg
**************************************************************/
BOOL grp_Add(TGrpCfg *pGrpCfg)
{
BYTE byGRPNo=pGrpCfg->byNo;
TGrp *p=pGetGrp(byGRPNo),*pTmp;
BYTE byFlag=0,byI,byOldGrpNo;
TSysCfg *pSysCfg=&gSysCfg;
	
	if((BYTE)(byGRPNo-1) >= MAX_GRP_NUM)
		return FALSE;
	byOldGrpNo	= pSysCfg->byGRPNum; 
	if(byGRPNo > byOldGrpNo)
	{
		byFlag	= 1;
		for(byI=byOldGrpNo+1;byI<=byGRPNo;byI++)	
		{
			pTmp	= pGetGrp(byI);
			pTmp->byValid	= 0;
		}
	}
	if(pGrpCfg->byMPNum == 0)
	{//删除测量点
		memset(p,0,sizeof(TGrp));
		FreshPara(FLAG_GRP);
		return TRUE;
	}
	if((memcmp(&p->Cfg,pGrpCfg,sizeof(TGrpCfg)) != 0)||(p->byValid == 0))
	{//配置改变
		byFlag		= 1;
		p->byValid	= 1;
		memcpy(&p->Cfg,pGrpCfg,sizeof(TGrpCfg));
	}
	if((byGRPNo > pSysCfg->byGRPNum)||byFlag)
	{
		pSysCfg->byGRPNum	= byGRPNo;
		FreshPara(FLAG_GRP);	
	}	
	return TRUE;
}

BOOL grp_Get(BYTE byGRPNo,TGrpCfg *pGrpCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
TGrp *p;

	VAR_RESERVATION(pSysCfg);

	if((BYTE)(byGRPNo-1) >= MAX_GRP_NUM)
	{
		pGrpCfg->byMPNum	= 0;
		return FALSE;
	}
	p	= pGetGrp(byGRPNo);
	if(p->byValid == 0)
		return FALSE;
	memcpy(pGrpCfg,&p->Cfg,sizeof(TGrpCfg));
	return TRUE;
}
#if(MAX_YK_NUM)
/**************************************************************
 *	函 数 名 : grp_ParaWrite
 *	函数功能 : 总加组参数写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0--功率控制的功率计算滑差时间(分)
//				BIT1-功控轮次有效标识
//				BIT2-月电控轮次有效标识
//				BIT3--购电控轮次有效标识
//				DWORD * pPara
**************************************************************/
BOOL grp_ParaWrite(BYTE byGRPNo,WORD wFlag, DWORD *pPara)
{
TGrp *p;
BYTE byI=0;

	if((BYTE)(byGRPNo-1)>=MAX_GRP_NUM)
		return FALSE;
	p	= pGetGrp(byGRPNo);
	if(wFlag & BIT0)
		p->byMin_Slide	= (BYTE)pPara[byI++];
	if(wFlag & BIT1)
	{
		p->byFlag_PKSw	= (BYTE)pPara[byI++];
		popInfoWrite(9,p->byFlag_PKSw,0);
	}
	if(wFlag & BIT2)
	{
		p->byFlag_MEKSw	= (BYTE)pPara[byI++];
		popInfoWrite(10,p->byFlag_MEKSw,0);
	}
	if(wFlag & BIT3)
	{
		p->byFlag_BEKSw	= (BYTE)pPara[byI++];
		popInfoWrite(11,p->byFlag_BEKSw,0);
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_GRP);
	return TRUE;
}

BOOL grp_ParaRead(BYTE byGRPNo,WORD wFlag, DWORD *pPara)
{
TGrp *p;
BYTE byI=0;

	if((BYTE)(byGRPNo-1)>=MAX_GRP_NUM)
		return FALSE;
	p	= pGetGrp(byGRPNo);
	if(wFlag & BIT0)
		pPara[byI++]	= (DWORD)p->byMin_Slide;
	if(wFlag & BIT1)
		pPara[byI++]	= p->byFlag_PKSw;
	if(wFlag & BIT2)
		pPara[byI++]	= p->byFlag_MEKSw;
	if(wFlag & BIT3)
		pPara[byI++]	= p->byFlag_BEKSw;
	if(byI == 0)
		return FALSE;
	return TRUE;
}

/**************************************************************
 *	函 数 名 : grp_BEKParaWrite
 *	函数功能 : 购电控参数设置
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0--购电单号,BIT1--追加/刷新标志（0x55/0xAA）
//				BIT2--购电量（1kwh），BIT3--报警门限(1kwh)
//				BIT4--跳闸门限(1kwh),BIT5--跳闸轮次电量
//				DWORD *pPara
**************************************************************/
BOOL grp_BEKParaWrite(BYTE byGRPNo,WORD wFlag,DWORD *pPara)
{
#if(MD_GB2008)
TGRPSData *pSData=gpGRPSData;
TGrp *p;
BYTE byI=0;
DWORD Para[10];

	if((BYTE)(byGRPNo-1)>=MAX_GRP_NUM)
		return FALSE;
	p	= pGetGrp(byGRPNo);
	if(wFlag&BIT0)
	{
		if(p->dwBEKSheetNo	== pPara[byI])
			return FALSE;
		else
			p->dwBEKSheetNo	= pPara[byI++];
	}
	if(wFlag&BIT1)
		p->byBEKFlag	= (BYTE)pPara[byI++];
	if(wFlag&BIT2)
		p->nDD_BEK		= (int)pPara[byI++];
	if(wFlag&BIT3)
		p->nDD_BEKAlarm	= (int)pPara[byI++];
	if(wFlag&BIT4)
		p->nDD_BEKSkp	= (int)pPara[byI++];
	if(wFlag&BIT5)
		p->nDD_SWSkp	= (int)pPara[byI++];
	if(byI == 0)
		return FALSE;
	if((wFlag & 0x06) == 0x06)
	{//有购电事件
		Para[7]	= pSData->LeftDD[byGRPNo-1];
		p->nDD_BeforeBuyDD	= pSData->LeftDD[byGRPNo-1];
		if(p->byBEKFlag == 0x55)
		{
			pSData->LeftDD[byGRPNo-1]	+= p->nDD_BEK;
		}
		else
			pSData->LeftDD[byGRPNo-1]	= p->nDD_BEK;
		grpWriteLeftDD(byGRPNo,pSData->LeftDD[byGRPNo-1]);
		Para[0]	= indw(MREG_Y2KSECS);
		Para[1]	= byGRPNo;
		Para[2]	= p->dwBEKSheetNo;
		Para[3]	= p->byBEKFlag;
		Para[4]	= p->nDD_BEK;
		Para[5]	= p->nDD_BEKAlarm;
		Para[6]	= p->nDD_BEKSkp;
		Para[8]	= pSData->LeftDD[byGRPNo-1];
		WriteEvent(19,ON,Para,9);
		p->nDD_AfterBuyDD	= pSData->LeftDD[byGRPNo-1];
	}
	popInfoWrite(22,byGRPNo,0);
	FreshPara(FLAG_GRP);
#endif
	return TRUE;
}

BOOL grp_BEKParaRead(BYTE byGRPNo,WORD wFlag,DWORD *pPara)
{
#if(MD_GB2008)
TGrp *p;
BYTE byI=0;

	if((byGRPNo>MAX_GRP_NUM)||(byGRPNo==0))
		return FALSE;
	p	= pGetGrp(byGRPNo);
	if(wFlag&BIT0)
		pPara[byI++]	= (DWORD)p->dwBEKSheetNo;
	if(wFlag&BIT1)
		pPara[byI++]	= (DWORD)p->byBEKFlag;
	if(wFlag&BIT2)
		pPara[byI++]	= (DWORD)p->nDD_BEK;
	if(wFlag&BIT3)
		pPara[byI++]	= (DWORD)p->nDD_BEKAlarm;
	if(wFlag&BIT4)
		pPara[byI++]	= (DWORD)p->nDD_BEKSkp;
	if(wFlag&BIT5)
		pPara[byI++]	= (DWORD)p->nDD_SWSkp;
	if(byI == 0)
		return FALSE;
#endif
	return TRUE;
}

/**************************************************************
 *	函 数 名 : grp_CfgCtrlStatus
 *	函数功能 : 设置终端控制状态
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月3日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo,
//				0--时段控（dwArg0次高位--功控方案号）
//				1--厂休控
//				2--营业报停控
//				3--当前功率下浮控（dwArg0最高位-下浮控滑差时间(分)，dwArg0次高位-下浮控浮动系数,
//									dwArg0次次高位-浮动系数方向(0/1反向)，dwArg0最低位-下浮控总加有功功率冻结延时）
//								南网（dwArg0最高位-无效，dwArg0次高位-下浮控浮动系数,
//									下浮控时间(小时)，下浮控时间(分钟)）
//				4--月电控投入
//				5--购电控投入
//				BYTE byStatus 0-无效，1-有效
//				dwArg0
**************************************************************/
BOOL grp_CfgCtrlStatus(BYTE byGRPNo,DWORD dwNo,BYTE byStatus,DWORD dwArg0)
{
TSysCfg *pSysCfg=&gSysCfg;
TGrp *p;
DWORD *pdwTmp;

	

	if((byGRPNo>min(MAX_GRP_NUM,pSysCfg->byGRPNum))||(byGRPNo==0))
		return FALSE;
	p	= pGetGrp(byGRPNo);
	if(dwNo == 0)
	{//时段控
		if(byStatus)
		{
			p->byFlag_PK	|= BIT0;
			popInfoWrite(3,0,0);
		}
		else
		{
			p->byFlag_PK	&= ~BIT0;
			popInfoWrite(4,0,0);
		}
#if(MD_GB2008)
		p->byTmPKSchNo	= HLBYTE(dwArg0);
		p->byFlag_TMPK	= LLBYTE(dwArg0);
#endif
	//.	popInfoWrite(13,byGRPNo,0);
	}
	else if(dwNo == 1)
	{//厂休
		if(byStatus)
			p->byFlag_PK	|= BIT1;
		else
			p->byFlag_PK	&= ~BIT1;
	//.	popInfoWrite(10,byGRPNo,0);
	}
	else if(dwNo == 2)
	{//报停	
		if(byStatus)	
			p->byFlag_PK	|= BIT2;
		else
			p->byFlag_PK	&= ~BIT2;
	//.	popInfoWrite(7,byGRPNo,0);
	}
	else if(dwNo == 3)
	{//当前功率下浮控
		BYTE byMin_PDPKSlide;
		if(byStatus)
			p->byFlag_PK	|= BIT3;
		else
			p->byFlag_PK	&= ~BIT3;
		pdwTmp	= (DWORD *)dwArg0;
		if(NULLP != pdwTmp)
		{
	#if(MD_GB2008)	
			p->byMin_PDPKSlide	= HHBYTE(pdwTmp[0]);
			byMin_PDPKSlide		= p->byMin_PDPKSlide;
			p->byMin_PDDelay	= LLBYTE(pdwTmp[0]);
			p->byCoftDir_PDPK	= LHBYTE(pdwTmp[0]);
	#else
			byMin_PDPKSlide		= p->byMin_Slide;
			p->wMins_PD			= LHBYTE(dwArg0)*60+LLBYTE(dwArg0);
	#endif
			p->byCoft_PDPK		= HLBYTE(dwArg0);		
			p->nPower_PDPKFix	= grpGetAvgPower(byGRPNo,byMin_PDPKSlide);
			p->dwPDOnTime		= indw(MREG_Y2KSECS);			
		}
		//.popInfoWrite(5,byGRPNo,0);
	}
	else if(dwNo == 4)
	{
		if(byStatus)
		{
			p->byFlag_EK	|= BIT0;
			popInfoWrite(5,0,0);
		}
		else
		{
			p->byFlag_EK	&= ~BIT0;
			popInfoWrite(6,0,0);
		}
	}
	else if(dwNo == 5)
	{
		if(byStatus)
		{
			p->byFlag_EK	|= BIT1;
			popInfoWrite(7,0,0);
		}
		else
		{
			p->byFlag_EK	&= ~BIT1;
			popInfoWrite(8,0,0);
		}
	}
	FreshPara(FLAG_GRP);
	return TRUE;
}

BOOL grp_GetCtrlStatus(BYTE byGRPNo,DWORD dwNo,BYTE *pbyStatus,DWORD *pdwArg0)
{
TSysCfg *pSysCfg=&gSysCfg;
TGrp *p;

	VAR_RESERVATION(pSysCfg);

	*pbyStatus	= 0;
	if((BYTE)(byGRPNo-1) >= MAX_GRP_NUM)
		return FALSE;
	p	= pGetGrp(byGRPNo);
	if(dwNo == 0)
	{//时段控
		if(p->byFlag_PK	& BIT0)
			*pbyStatus	= 1;
#if(MD_GB2008)
		if(NULLP != pdwArg0)
		{
			*pdwArg0	= MDW(0,p->byTmPKSchNo,0,p->byFlag_TMPK);
		}		
#endif
	}
	else if(dwNo == 1)
	{//厂休
		if(p->byFlag_PK	& BIT1)
			*pbyStatus	= 1;
	}
	else if(dwNo == 2)
	{//报停	
		if(p->byFlag_PK	& BIT2)
			*pbyStatus	= 1;
	}
	else if(dwNo == 3)
	{//当前功率下浮控
		if(p->byFlag_PK & BIT3)
			*pbyStatus	= 1;	
		if(NULLP != pdwArg0)
		{
	#if(MD_GB2008)	
			*pdwArg0	= MDW(p->byMin_PDPKSlide,p->byCoft_PDPK,p->byCoftDir_PDPK,p->byMin_PDDelay);
	#else
			*pdwArg0	= MDW(0,p->byCoft_PDPK,(BYTE)(p->wMins_PD/60),(BYTE)(p->wMins_PD%60));
	#endif
		}
	}
	else if(dwNo == 4)
	{
		if(p->byFlag_EK & BIT0)
			*pbyStatus	= 1;		
	}
	else if(dwNo == 5)
	{
		if(p->byFlag_EK & BIT1)
			*pbyStatus	= 1;		
	}
	return TRUE;
}

DWORD grp_GetCtrlSwStat(BYTE byGRPNo)
{
TGrp *p = pGetGrp(byGRPNo);

	if(byGRPNo == GRP_PK)
		return MDW(0,0,p->byFlag_PKSw,p->byFlag_PK);
	else 
		return MDW(0,p->byFlag_MEKSw,p->byFlag_BEKSw,p->byFlag_EK);
}

/**************************************************************
 *	函 数 名 : grp_GetStatusInfo
 *	函数功能 : 读总加组控制设置状态
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月4日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				DWORD dwFlag
//				BIT0--功控方案号
//				BIT1--功控时段有效标志
//				BIT2--功控状态
//				BIT3--电控状态
//				BIT4--功控轮次状态
//				BIT5--电控轮次状态		
//				BIT6--功控跳闸输出状态
//				BIT7--月电控跳闸输出状态
//				BIT8--购电控跳闸输出状态
//				BIT9--功控越限告警状态
//				BIT10--电控越限告警状态
//				BIT11--当前功率下浮控控后冻结值
//				DWORD *pData
**************************************************************/
DWORD grp_GetStatusInfo(BYTE byGRPNo,DWORD dwFlag,DWORD *pData)
{
/*
TSysCfg *pSysCfg=&gSysCfg;
TGrp *p;
DWORD dwRc=dwFlag;
BYTE byI=0;
 
	if((byGRPNo>min(MAX_GRP_NUM,pSysCfg->byGRPNum))||(byGRPNo==0))
		return 0;
	p	= pGetGrp(byGRPNo);
	if(dwFlag & BIT0)
		pData[byI++]	= (DWORD)p->byTmPKSchNo;
	if(dwFlag & BIT1)
		pData[byI++]	= (DWORD)p->Flag_TmPKFix[p->byTmPKSchNo];
	if(dwFlag & BIT2)
		pData[byI++]	= (DWORD)p->byFlag_PK;
	if(dwFlag & BIT3)
		pData[byI++]	= (DWORD)p->byFlag_EK;
	if(dwFlag & BIT4)
		pData[byI++]	= (DWORD)p->byFlag_PKSw;
	if(dwFlag & BIT5)
		pData[byI++]	= (DWORD)p->byFlag_EKSw;
	if(dwFlag & BIT6)
	{
#if(MFK_EK || MFK_PK)
		pData[byI++]	= (DWORD)grpStatusRead2(byGRPNo,0);
#else
		dwRc	&=	~BIT6;
#endif
	}	
	if(dwFlag & BIT7)
	{
#if(MFK_EK || MFK_PK)
		pData[byI++]	= (DWORD)grpStatusRead2(byGRPNo,1);
#else
		dwRc	&=	~BIT7;
#endif
	}
	if(dwFlag & BIT8)
	{
#if(MFK_EK || MFK_PK)
		pData[byI++]	= (DWORD)grpStatusRead2(byGRPNo,2);
#else
		dwRc	&=	~BIT8;
#endif
	}
	if(dwFlag & BIT9)
	{
#if(MFK_EK || MFK_PK)
		pData[byI++]	= (DWORD)grpStatusRead2(byGRPNo,3);
#else
		dwRc	&=	~BIT9;
#endif
	}
	if(dwFlag & BIT10)
	{
#if(MFK_EK || MFK_PK)
		pData[byI++]	= (DWORD)grpStatusRead2(byGRPNo,4);
#else
		dwRc	&=	~BIT10;
#endif
	}
	if(dwFlag & BIT11)
		pData[byI++]	= (DWORD)p->nPower_PDFrz;
	return dwRc;
	*/
	return 0;
}

/**************************************************************
 *	函 数 名 : grp_GetPKFixVal
 *	函数功能 : 获取总加组功控定值
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2008年1月22日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				TTime *pTime,--时间（输入）
//				BYTE *pbyType,--控制类型
//				long *pnFixVal,--定值
//				DWORD *pdwRc--时段控的一些特殊数据MDW（0，0，时段，时段类型）
**************************************************************/
BOOL grp_GetPKFixVal(BYTE byGRPNo,TTime *pTime,BYTE *pbyType,long *pnFixVal,DWORD *pdwRc)
{
TSysCfg *pSysCfg=&gSysCfg;
TGrp *pGrp=pGetGrp(byGRPNo);
WORD wTime;
BYTE byWeek;
DWORD dwTmp;

#if(MD_CSG2015)	
	if(byGRPNo != GRP_PK)
		return FALSE;
#endif
	if((pGrp->byFlag_PK & 0x0F) == 0)
		return FALSE;
	if(pGrp->byFlag_PK & BIT3)
	{//当前功率下浮控
		*pbyType	= MT_PDPK;
	#if(MD_GB2008)
		if(pGrp->byCoftDir_PDPK)
			*pnFixVal	= pGrp->nPower_PDPKFix-(pGrp->nPower_PDPKFix*pGrp->byCoft_PDPK)/100;
		else
			*pnFixVal	= pGrp->nPower_PDPKFix+(pGrp->nPower_PDPKFix*pGrp->byCoft_PDPK)/100;
	#else
			*pnFixVal	= pGrp->nPower_PDPKFix-(pGrp->nPower_PDPKFix*pGrp->byCoft_PDPK)/100;
	#endif
		dwTmp			= (indw(MREG_Y2KSECS)-pGrp->dwPDOnTime)/60;
		if((dwTmp < (DWORD)pGrp->wMins_PD)||(pGrp->wMins_PD == 0))
		{
			if(*pnFixVal < pSysCfg->nPower_Safe)
				*pnFixVal = pSysCfg->nPower_Safe;
			return TRUE;
		}
	}
#if(MD_GB2008)
	if(pGrp->byFlag_PK & BIT2)
	{//营业报停控
		*pbyType	= MT_BTPK;
		*pnFixVal	= pGrp->nPower_BTFix;
		if((TimeComp(pTime,&pGrp->Time_BTStart) >= 0)&&(TimeComp(pTime,&pGrp->Time_BTEnd) < 0))
		{
			if(*pnFixVal == 0)
			{
				if(*pnFixVal < pSysCfg->nPower_Safe)
					*pnFixVal = pSysCfg->nPower_Safe;	
				return FALSE;
			}
			if(*pnFixVal < pSysCfg->nPower_Safe)
				*pnFixVal = pSysCfg->nPower_Safe;
			return TRUE;
		}
	}
#endif
	else if(pGrp->byFlag_PK & BIT1)
	{//厂休控
		*pbyType	= MT_FRPK;
		*pnFixVal	= pGrp->nPower_FRFix;
		byWeek		= GetWeek(pTime);
		if(byWeek == 0)
			byWeek	= 7;
		if(pGrp->byFlag_FRXD & (1<<(byWeek)))
		{
			wTime	= pTime->Hour*60+pTime->Min;
			if((wTime>=pGrp->wMins_FRStart) && (wTime<(WORD)(pGrp->wMins_FRStart+pGrp->wMins_XD)))
			{
				if(*pnFixVal == 0)
				{
					*pnFixVal = pSysCfg->nPower_Safe;	
					return FALSE;
				}
				if(*pnFixVal < pSysCfg->nPower_Safe)
					*pnFixVal = pSysCfg->nPower_Safe;
				return TRUE;
			}
		}
	}
	else if(pGrp->byFlag_PK & BIT0)
	{//时段控
#if(MD_GB2008)
		WORD wNo,wNo2;
		*pbyType	= MT_TMPK;
		if(pGrp->byTmPKSchNo > 2)
			return FALSE;
		if((pGrp->byFlag_TmPKSch&(1<<pGrp->byTmPKSchNo)) == 0)
			return FALSE;
		wNo2	= 0;
		wTime	= pTime->Hour*60+pTime->Min;
		for(wNo=0;(wNo<pSysCfg->PkTM[0].byTmNum)&&(wNo<19);wNo++)
		{
			if(wTime < pSysCfg->PkTM[0].Mins_TMEnd[wNo])
			{
				if((pGrp->Flag_TmPKFix[pGrp->byTmPKSchNo] & (1<<wNo2)) == 0)
					return FALSE;
				if(pSysCfg->PkTM[0].Type_TM[wNo] == 0)
					return FALSE;
				if((pGrp->byFlag_TMPK & (1<<wNo2)) == 0)
					return FALSE;
				*pnFixVal	= pGrp->Power_TmPK[pGrp->byTmPKSchNo][wNo2];
				if(pSysCfg->byDir_PKCoft)
					*pnFixVal	-= ((*pnFixVal)/100)*(pSysCfg->wPer_PKCoft/100);
				else
					*pnFixVal	+= ((*pnFixVal)/100)*(pSysCfg->wPer_PKCoft/100);
				*pdwRc		= MDW(0,0,(BYTE)wNo2,pSysCfg->PkTM[0].Type_TM[wNo]);
				if(*pnFixVal == 0)
				{
					if(*pnFixVal < pSysCfg->nPower_Safe)
						*pnFixVal = pSysCfg->nPower_Safe;	
					return FALSE;
				}
				if(*pnFixVal < pSysCfg->nPower_Safe)
					*pnFixVal = pSysCfg->nPower_Safe;
				return TRUE;
			}
			if(pSysCfg->PkTM[0].Type_TM[wNo])
				wNo2++;
			if(wNo2 >= 8)
				return FALSE;
		}
		return FALSE;
#elif(MD_CSG2015)
		BYTE byI,byJ,byWeek;
		DWORD dwTime= Time2Min(pTime),dwTmp;
		*pbyType	= MT_TMPK;
		for(byI=0;byI<4;byI++)
		{
			DWORD dwStart,dwEnd;
			pSysCfg->PkTM[byI].TimeStart.wYear = pTime->wYear;
			pSysCfg->PkTM[byI].TimeEnd.wYear   = pTime->wYear;
			dwStart	= Time2Min(&pSysCfg->PkTM[byI].TimeStart);
			dwEnd	= Time2Min(&pSysCfg->PkTM[byI].TimeEnd);
			if((dwTime >= dwStart)&&(dwTime < dwEnd))
			{
				switch(pSysCfg->PkTM[byI].byFreq)
				{
				case 4://按日
					if(LLBYTE(pSysCfg->PkTM[byI].dwFlag))
					{
						dwTmp	= (dwStart/1440)*1440-(dwTime/1440)*1440;
						if(dwTmp%LLBYTE(pSysCfg->PkTM[byI].dwFlag)) //修改部分
							return FALSE;
					}					
					break;
				case 5://按周
					byWeek	= GetWeek(pTime);
					if(byWeek == 7)
						byWeek	= 0;
					if((pSysCfg->PkTM[byI].dwFlag & (1<<byWeek)) == 0)
						return FALSE;
					break;
				default:
				case 6://按月
					if((pSysCfg->PkTM[byI].dwFlag & (1<<(pTime->Day-1))) == 0)
						return FALSE;
					break;
				}
				wTime	= (WORD)(pTime->Hour*60+pTime->Min);
				for(byJ=0;(byJ<7)&&(byJ<(pSysCfg->PkTM[byI].byTmNum-1));byJ++)
				{
					if((wTime >= pSysCfg->PkTM[byI].awStartMin[byJ])
						&&(wTime < pSysCfg->PkTM[byI].awStartMin[byJ+1]))
					{//找到对应时段
						break;
					}
				}
				*pnFixVal	= pSysCfg->PkTM[byI].adwFixVal[byJ];				
				if(*pnFixVal < pSysCfg->nPower_Safe)
					*pnFixVal = pSysCfg->nPower_Safe;
				*pdwRc		= MDW(0,0,byI,0);
				return TRUE;
			}
		}
#endif
	}
	return FALSE;
}

BOOL grp_GetEKFixVal(BYTE byGRPNo,BYTE byType,long *pnFixVal)
{
TGrp *pGrp=pGetGrp(byGRPNo);
TSysCfg *pSysCfg=&gSysCfg;
int nFixVal;
BYTE byNum=0;

#if(MD_CSG2015)	
	if(byGRPNo != GRP_EK)
		return FALSE;
#endif
	if(byType == MT_BEK)
	{
#if(MD_CSG2015)	
		*pnFixVal	= 0;
#elif(MD_GB2008)
#endif
		return TRUE;
	}		
	else if(byType == MT_MEK)
	{
		nFixVal	= pGrp->nDD_MonFix;
		if(pSysCfg->byDir_MEKCoft)
			nFixVal	-= ((pSysCfg->wPer_MEKCoft/100)*nFixVal)/100;
		else
			nFixVal	+= ((pSysCfg->wPer_MEKCoft/100)*nFixVal)/100;
		*pnFixVal	= nFixVal;
		if(*pnFixVal == 0)
			return FALSE;
	}
	else return FALSE;
	return TRUE;
}

BOOL grp_GetEKAlmVal(BYTE byGRPNo,BYTE byType,long *pnAlmVal)
{
TGrp *pGrp=pGetGrp(byGRPNo);
TSysCfg *pSysCfg=&gSysCfg;
long nFixVal;
#if(MD_GB2008)
DLONG dwTmp;
#endif

#if(MD_CSG2015)	
	if(byGRPNo != GRP_EK)
		return FALSE;
#endif
	if(byType == MT_BEK)
	{
		*pnAlmVal	= pGrp->nDD_BEKAlarm;
	}
	else if(byType == MT_MEK)
	{
		nFixVal	= pGrp->nDD_MonFix;
		if(pSysCfg->byDir_MEKCoft)
			nFixVal	-= ((pSysCfg->wPer_MEKCoft/100)*nFixVal)/100;
		else
			nFixVal	+= ((pSysCfg->wPer_MEKCoft/100)*nFixVal)/100;
#if(MD_CSG2015)
		*pnAlmVal	= (long)(nFixVal/5);
#elif(MD_GB2008)
		dwTmp		= (DLONG)(nFixVal*pGrp->wCoft_MELM);
		*pnAlmVal	= (long)(dwTmp/100);
#endif
	}
	else return FALSE;
	return TRUE;
}
#endif
