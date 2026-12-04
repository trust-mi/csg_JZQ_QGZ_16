#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :grpReal.c
//	文件功能 :总加组实时数据处理
//	作    者 : jjy
//	创建时间 : 2009年3月25日
//	项目名称 : 版本管理
//	操作系统 : 
//	备    注 :
/*	历史记录 :
ZD  2015-10-08 若购电控投入，则总价组刷新电量时刷现剩余电量
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008 || MD_CSG2015)
TGRPSData *gpGRPSData;
#if(MUSER == MAR_NING_XIA)
static DWORD  grpGetIncDD(BYTE byGRPNo,BYTE byStartMin,BYTE byMins);
#endif

/**************************************************************
 *	函 数 名 : grpReadAI
 *	函数功能 : 总加组当前遥测数据
 *	处理过程 : 
 *	备    注 : 0有功功率、1无功功率
 *	作    者 : jjy
 *	时    间 : 2007年11月19日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				DWORD dwNo,
//				int *pAI
**************************************************************/
BOOL grpReadAI(BYTE byGRPNo,DWORD dwNo,long *pAI)
{
TGRPSData *p=gpGRPSData;
TGRPRData2 *pData2=&p->RData[byGRPNo-1];

	*pAI	= pData2->Power[dwNo];
	return TRUE; 
}

long grpGetAvgPower(BYTE byGRPNo,BYTE byMins)
{
TGRPSData *p=gpGRPSData;
TGRPRData2 *pData2=&p->RData[byGRPNo-1];
long nPa=0;
WORD wNo,wTmp=byMins*4;

	if(wTmp == 0)
		wTmp	= 1;
	else if(wTmp > 256)
		wTmp	= 256;
	for(wNo=0;wNo<wTmp;wNo++)
		nPa	+= pData2->PowerBuf[0][(pData2->byPaWPtr-wNo-1)&0xFF];
	nPa		/= wTmp;
	return nPa;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : grpSetStatus
//	函数功能 : 设置总加组状态
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月17日
//	返 回 值 : void
//	参数说明 : BYTE byGRPNo,
//				DWORD dwNo 0功率为0、1功率越限、2电量越限
///////////////////////////////////////////////////////////////
void grpSetStatus(BYTE byGRPNo,DWORD dwNo)
{
TGRPSData *p=gpGRPSData;
TGRPRData2 *pData2=&p->RData[byGRPNo-1];

	pData2->dwFlag	|= (1<<dwNo);
}

void grpClrStatus(BYTE byGRPNo,DWORD dwNo)
{
TGRPSData *p=gpGRPSData;
TGRPRData2 *pData2=&p->RData[byGRPNo-1];

	pData2->dwFlag	&= ~(1<<dwNo);
}

BOOL grpReadDCI(BYTE byGRPNo,DWORD dwNo,long *pCI)
{
TGRPSData *p=gpGRPSData;
TGRPData2 *pData2=&p->StaData[byGRPNo-1];

	*pCI	= pData2->DayData.CI[dwNo];
	return TRUE;
}

/**************************************************************
 *	函 数 名 : grpReadMCI
 *	函数功能 : 总加组当月用电量
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月19日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				DWORD dwNo,
//				long *pCI
**************************************************************/
BOOL grpReadMCI(BYTE byGRPNo,DWORD dwNo,long *pCI)
{
TGRPSData *p=gpGRPSData;
TGRPData2 *pData2=&p->StaData[byGRPNo-1];

	if(dwNo < 10)
		*pCI	= pData2->MonData.CI[dwNo];
	else
		*pCI	= p->LeftDD[byGRPNo-1];
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : _grpFreshSta
//	函数功能 : 刷新终端统计数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月21日
//	返 回 值 : void
//	参数说明 : BYTE byGRPNo
///////////////////////////////////////////////////////////////
void _grpFreshSta(BYTE byGRPNo)
{//刷新超定量定值标志(1分钟调用1次)
TGRPSData *p=gpGRPSData;
TGRPRData2 *pRData2=&p->RData[byGRPNo-1];
TGRPData2 *pData2=&p->StaData[byGRPNo-1];
DWORD dwDD;

	if(pRData2->dwFlag & BIT0)
	{//功率为0
		pData2->DayData.Mins_Sta[0]++;
		pData2->MonData.Mins_Sta[0]++;
	}
	if(pRData2->dwFlag & BIT1)
	{//超功率定值
		pData2->DayData.Mins_Sta[1]++;
		pData2->MonData.Mins_Sta[1]++;
		if(pData2->MonData.CI[0] > pRData2->DDTmp[0])
			dwDD	= pData2->MonData.CI[0] - pRData2->DDTmp[0];	
		else
			dwDD	= 0;
		pData2->DayData.DDOver[0]	+= dwDD;
		pData2->MonData.DDOver[0]	+= dwDD;
		
		pRData2->DDTmp[0]	= pData2->MonData.CI[0];
		pRData2->dwFlag &= ~BIT1;
	}
	if(pRData2->dwFlag & BIT2)
	{//超电量定值
		pData2->DayData.Mins_Sta[2]++;
		pData2->MonData.Mins_Sta[2]++;
		if(pData2->MonData.CI[0] > pRData2->DDTmp[1])
			dwDD	= pData2->MonData.CI[0] - pRData2->DDTmp[1];	
		else
			dwDD	= 0;
		pData2->DayData.DDOver[1]	+= dwDD;
		pData2->MonData.DDOver[1]	+= dwDD;	
		pRData2->DDTmp[1]	= pData2->MonData.CI[0];
		pRData2->dwFlag &= ~BIT2;
	}
}

static BYTE grpMP2No(BYTE byGRPNo,WORD wMPNo)
{
TGrp *pGrp=pGetGrp(byGRPNo);
TGrpCfg *pCfg=&pGrp->Cfg;
BYTE byI;

	for(byI=0;byI<min(16,pCfg->byMPNum);byI++)
	{
		if(wMPNo == pCfg->MP[byI])
			return byI;
	}
	return 15;
}

static void _grpFreshData(BYTE byGRPNo)
{//15秒调用1次(交流供电进入)
TGrp *pGrp=pGetGrp(byGRPNo);
TGrpCfg *pCfg=&pGrp->Cfg;
TGRPSData *p=gpGRPSData;
#if(MT_MODULE != MT_DF6203_JZQ)
TMutiMetCfgEx *pCfgEx;
#endif
TGRPRData2 *pRData2=&p->RData[byGRPNo-1];
TGRPData2 *pData2=&p->StaData[byGRPNo-1];
TMP *pMP;
//TSysCfg *pSysCfg=&gSysCfg;
long Pa,Pq;
DLONG TempAI[2],DD[10],nDD;
DWORD dwStartNo,OldDD[10];
long AI[2];
WORD wNo,wMPNo,wTmp,wTmp2,wFlag,wPT,wCT;
BYTE byI,byJ;
TTime Time;

	Pa	= Pq	= 0;
	memset(DD,0,sizeof(DLONG)*10);
	for(byI=0;byI<min(16,pCfg->byMPNum);byI++)
	{
		wMPNo	= pCfg->MP[byI];
		if(wMPNo >= MAX_MP_NUM)
			continue;
		pMP	= pGetMP(wMPNo);
		if(pMP->byValid == 0)
			continue;
#if(MT_MODULE != MT_DF6203_JZQ)//zd
		pCfgEx	=pGetMetCfgEx(wMPNo);
		if(NULLP == pCfgEx)
		{
			wPT	= 1;
			wCT	= 1;
		}
		else
		{
			wPT	= pCfgEx->wPT;//0.1w
			wCT	= pMP->wCT;//0.1w
		}
#else
		{
			wPT	= pMP->wPT;//0.1w
			wCT	= pMP->wCT;//0.1w
		}
#endif
		if(!mpReadAI(wMPNo,6,&AI[0]))
			AI[0]	= 0;
		if(!mpReadAI(wMPNo,10,&AI[1])) 
			AI[1]	= 0;
		if(pCfg->AddFlag[byI] & BIT6)
			dwStartNo	= 5;	//反向总加
		else
			dwStartNo	= 0;	//正向总加
		if(AI[0] < 0)
			AI[0]	= -AI[0];	
		if(AI[1] < 0)
			AI[1]	= -AI[1];	
		wFlag	= 0;
		for(byJ=0;byJ<5;byJ++)
		{
			if(mpReadCI(wMPNo,dwStartNo+byJ,&OldDD[byJ]))
			{//分费率有功
				wFlag	|= 1<<byJ;
			}
			if(mpReadCI(wMPNo,dwStartNo+10+byJ,&OldDD[byJ+5]))
			{//分费率无功
				wFlag	|= 1<<(byJ+5);
			}
		}
		if(wCT && wPT)
		{//加入PT、CT
			TempAI[0]	= (DLONG)(AI[0]*wCT*wPT);//0.1w
			TempAI[1]	= (DLONG)(AI[1]*wCT*wPT);//0.1w
			AI[0]		= (long)(TempAI[0]/10);//1w
			AI[1]		= (long)(TempAI[1]/10);//1w
		}
		else
		{
			AI[0]		/= 10;//1w
			AI[1]		/= 10;//1w
		}
		if(pCfg->AddFlag[byI] & BIT7)
		{
			Pa	-= AI[0];
			Pq	-= AI[1];
		}
		else
		{
			Pa	+= AI[0];
			Pq	+= AI[1];
		}
		if(wFlag == 0)
			continue;
		wTmp2	= grpMP2No(byGRPNo,wMPNo);
		for(byJ=0;byJ<10;byJ++)
		{
			if((wFlag & (1<<byJ)) == 0)
				continue;
			if(pRData2->FlagValid[wTmp2] & (1<<byJ))
			{
				nDD	= (DLONG)OldDD[byJ]-pRData2->OldVal[wTmp2][byJ];
				if(wCT && wPT)
					nDD	*= (DLONG)wCT*wPT;
				if(nDD > 0)
				{
					if(pCfg->AddFlag[byI] & BIT7)
						DD[byJ]	-= nDD;
					else
						DD[byJ]	+= nDD;
				}	
			}
			else
				pRData2->FlagValid[wTmp2]	|= (1<<byJ);
			pRData2->OldVal[wTmp2][byJ]	= (long)OldDD[byJ]; 
		}
	}
	if(Pa < 0)
		Pa	= -Pa;
	if(Pq < 0)
		Pq	= -Pq;
	pRData2->PowerBuf[0][pRData2->byPaWPtr]	= Pa;
	pRData2->PowerBuf[1][pRData2->byPqWPtr]	= Pq;
	if(pGrp->byMin_Slide)
	{
		Pa	= Pq	= 0;
		wTmp	= pGrp->byMin_Slide*4;
		if(wTmp > 256)
			wTmp	= 256;
		for(wNo=0;wNo<wTmp;wNo++)
		{
			Pa	+= pRData2->PowerBuf[0][(pRData2->byPaWPtr-wNo)&0xFF];
			Pq	+= pRData2->PowerBuf[1][(pRData2->byPqWPtr-wNo)&0xFF];
		}
		Pa	/= wTmp;
		Pq	/= wTmp;
	}
	//刷新日最大，日最小
	if((long)pData2->DayData.MM[0].dwVal < Pa || pData2->DayData.MM[0].dwTime==0 )
	{//日最大
		pData2->DayData.MM[0].dwVal = (DWORD)Pa;
		pData2->DayData.MM[0].dwTime= indw(MREG_Y2KSECS);
	}
	if((long)pData2->MonData.MM[0].dwVal < Pa || pData2->MonData.MM[0].dwTime==0 )
	{//月最大
		pData2->MonData.MM[0].dwVal = (DWORD)Pa;
		pData2->MonData.MM[0].dwTime= indw(MREG_Y2KSECS);
	}
	if(((long)pData2->DayData.MM[1].dwVal > Pa)||(pData2->DayData.MM[1].dwTime == 0))
	{//日最小功率
		pData2->DayData.MM[1].dwVal = (DWORD)Pa;
		pData2->DayData.MM[1].dwTime= indw(MREG_Y2KSECS);
	}
	if(((long)pData2->MonData.MM[1].dwVal > Pa)||(pData2->MonData.MM[1].dwTime == 0))
	{//月最小功率
		pData2->MonData.MM[1].dwVal = (DWORD)Pa;
		pData2->MonData.MM[1].dwTime= indw(MREG_Y2KSECS);
	}
	if(Pa == 0)
	{//功率为0
		pRData2->dwFlag |= BIT0;
	}
	else
		pRData2->dwFlag &= ~BIT0;
	pRData2->Power[0]	= Pa;
	pRData2->Power[1]	= Pq;
	pRData2->byPaWPtr++;
	pRData2->byPqWPtr++;
	for(byJ=0;byJ<10;byJ++)
	{
		DD[byJ]	+= pRData2->LeftDD[byJ];
		pRData2->LeftDD[byJ]	= (WORD)(DD[byJ]%1000);//0.001kwh
		DD[byJ]	/= 1000;//1kwh
	}
	for(byJ=0;byJ<10;byJ++)
	{//更新月数据
		pData2->DayData.CI[byJ]	+= (long)DD[byJ];//1kwh
		pData2->MonData.CI[byJ]	+= (long)DD[byJ];//1kwh
	}
	GetTime(&Time);
	pRData2->DDInc[Time.Min]	+= (long)DD[0];//1kwh
#if(MAX_YK_NUM)
	if(pGrp->byFlag_EK & BIT1)
	{//购电控投入 
		if(DD[0])
		{
			p->LeftDD[byGRPNo-1] -= (long)DD[0];
			grpWriteLeftDD(byGRPNo,p->LeftDD[byGRPNo-1]);
		}
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : grpFreshDataDaemon
//	函数功能 : 总加组数据监控
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void grpFreshDataDaemon(void)
{
BYTE byI;
TGRPSData *p=gpGRPSData;
DWORD dwTime=indw(MREG_Y2KSECS);
	
	dwTime	= (dwTime/15);
	if(p->dwLastFreshTime == dwTime)
		return;
	for(byI=1;byI<=MAX_GRP_NUM;byI++)
	{
		if(grp_IsValid(byI))
		{
			//15秒刷新一次数据
			_grpFreshData(byI);
			//1分钟刷新一次统计值
			if((dwTime % 4) == 0)
				_grpFreshSta(byI);	
		}	
	}		
	p->dwLastFreshTime	= dwTime;
}

#if(MUSER == MAR_NING_XIA)
void grpDiffDaemon(void)
{//一分钟进入一次
TGRPSData *p=gpGRPSData;
TSysCfg *pSysCfg=&gSysCfg;
TDiffCfg *pDiffCfg=pSysCfg->DiffCfg;
BYTE byNo,byI,byCount,byDiff,byMins,bySMin,byStartMin;
DWORD dwSumConst,dwSumRel,dwDiff,dwTmp,dwTmp2;
TGrp *pGrp;
DWORD Para[20];
TTime Time;
DWORD CI;

	GetTime(&Time);
	bySMin		= Time.Min;
	byStartMin	= (Time.Min+59)%60;//上一分钟
	dwTmp		= p->dwDiffFlag;
	for(byNo=0;(byNo<pSysCfg->byDiffNum)&&(byNo<32);byNo++,pDiffCfg++)
	{
		if(pDiffCfg->byValid == 0)
			continue;
		if((!grp_IsValid(pDiffCfg->byGRP_Contrast)) || (!grp_IsValid(pDiffCfg->byGRP_Ref)))
			continue;
		byMins		= pDiffCfg->byMin_Interal;
		byI	= (BYTE)(pDiffCfg->byDiffNo-1);
		if(byMins == 0)
			continue;
		dwTmp2	= (gdwRunCount-p->LastDiffTime[byI%MAX_DIFF_NUM2])/60000;
		if(dwTmp2 < byMins)
			continue;
		p->LastDiffTime[(pDiffCfg->byDiffNo-1)%MAX_DIFF_NUM2]	= gdwRunCount;
		dwSumConst	= grpGetIncDD(pDiffCfg->byGRP_Contrast,byStartMin,byMins);
		dwSumRel	= grpGetIncDD(pDiffCfg->byGRP_Ref,byStartMin,byMins);
		if(dwSumConst > dwSumRel)
			dwDiff	= dwSumConst-dwSumRel;
		else
			dwDiff	= dwSumRel-dwSumConst;
		if(pDiffCfg->byDifType)	
		{//绝对对比
			if(dwTmp & (1<<pDiffCfg->byDiffNo))
			{//已发生了差动
				if(dwDiff < (DWORD)pDiffCfg->lLmtAbsVal)
				{
					byCount	= 0;
					dwTmp	&= ~(1<<pDiffCfg->byDiffNo);
					Para[byCount++]	= indw(MREG_Y2KSECS);
					Para[byCount++]	= pDiffCfg->byDiffNo;
					Para[byCount++]	= dwSumConst;
					Para[byCount++]	= dwSumRel;
					if(dwSumRel)
						Para[byCount++]	= (dwDiff*100)/dwSumRel;
					else
						Para[byCount++]	= 0xEE;
					Para[byCount++]	= dwDiff;
					pGrp	= pGetGrp(pDiffCfg->byGRP_Contrast);
					Para[byCount++]	= pGrp->Cfg.byMPNum;
					for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
					{
						if(byCount>18)
							break;
						if(pGrp->Cfg.AddFlag[byI] & BIT6)
							mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
						else
							mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
						Para[byCount++]	= CI;
					}
					pGrp	= pGetGrp(pDiffCfg->byGRP_Ref);
					Para[byCount++]	= pGrp->Cfg.byMPNum;
					for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
					{
						if(byCount>18)
							break;
						if(pGrp->Cfg.AddFlag[byI] & BIT6)
							mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
						else
							mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
						Para[byCount++]	= CI;
					}
					WriteEvent(22,OFF,Para,byCount);
				}
			}//if(dwTmp & (1<<pDiffCfg->byDiffNo))
			else if((dwDiff > (DWORD)pDiffCfg->lLmtAbsVal)&&pDiffCfg->lLmtAbsVal)
			{
				byCount	= 0;
				dwTmp |= (1<<pDiffCfg->byDiffNo);
				Para[byCount++]	= indw(MREG_Y2KSECS);
				Para[byCount++]	= pDiffCfg->byDiffNo;
				Para[byCount++]	= dwSumConst;
				Para[byCount++]	= dwSumRel;
				if(dwSumRel)
					Para[byCount++]	= (dwDiff*100)/dwSumRel;
				else
					Para[byCount++]	= 0xEE;
				Para[byCount++]	= dwDiff;
				pGrp	= pGetGrp(pDiffCfg->byGRP_Contrast);
				Para[byCount++]	= pGrp->Cfg.byMPNum;
				for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
				{
					if(byCount>18)
						break;
					if(pGrp->Cfg.AddFlag[byI] & BIT6)
						mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
					else
						mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
					Para[byCount++]	= CI;
				}
				pGrp	= pGetGrp(pDiffCfg->byGRP_Ref);
				Para[byCount++]	= pGrp->Cfg.byMPNum;
				for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
				{
					if(byCount>18)
						break;
					if(pGrp->Cfg.AddFlag[byI] & BIT6)
						mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
					else
						mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
					Para[byCount++]	= CI;
				}
				WriteEvent(22,ON,Para,byCount);
			}
		}
		else
		{//相对对比
			if(dwSumRel < 2)	//2kwh	
				continue;
			byDiff	= (BYTE)((dwDiff*100)/dwSumRel);
			if(dwTmp & (1<<pDiffCfg->byDiffNo))
			{//已发生了差动
				if(byDiff<pDiffCfg->byLmtRelVal)
				{
					byCount	 = 0;
					dwTmp &= ~(1<<pDiffCfg->byDiffNo);
					Para[byCount++]	= indw(MREG_Y2KSECS);
					Para[byCount++]	= pDiffCfg->byDiffNo;
					Para[byCount++]	= dwSumConst;
					Para[byCount++]	= dwSumRel;
					Para[byCount++]	= byDiff;
					Para[byCount++]	= dwDiff;
					pGrp	= pGetGrp(pDiffCfg->byGRP_Contrast);
					Para[byCount++]	= pGrp->Cfg.byMPNum;
					for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
					{
						if(byCount>18)
							break;
						if(pGrp->Cfg.AddFlag[byI] & BIT6)
							mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
						else
							mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
						Para[byCount++]	= CI;
					}
					pGrp	= pGetGrp(pDiffCfg->byGRP_Ref);
					Para[byCount++]	= pGrp->Cfg.byMPNum;
					for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
					{
						if(byCount>18)
							break;
						if(pGrp->Cfg.AddFlag[byI] & BIT6)
							mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
						else
							mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
						Para[byCount++]	= CI;
					}
					WriteEvent(22,OFF,Para,byCount);
				}
			}
			else if((byDiff>pDiffCfg->byLmtRelVal)&&pDiffCfg->byLmtRelVal)
			{
				byCount	= 0;
				dwTmp |= (1<<pDiffCfg->byDiffNo);
				Para[byCount++]	= indw(MREG_Y2KSECS);
				Para[byCount++]	= pDiffCfg->byDiffNo;
				Para[byCount++]	= dwSumConst;
				Para[byCount++]	= dwSumRel;
				Para[byCount++]	= byDiff;
				Para[byCount++]	= dwDiff;
				pGrp	= pGetGrp(pDiffCfg->byGRP_Contrast);
				Para[byCount++]	= pGrp->Cfg.byMPNum;
				for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
				{
					if(byCount>18)
						break;
					if(pGrp->Cfg.AddFlag[byI] & BIT6)
						mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
					else
						mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
					Para[byCount++]	= CI;
				}
				pGrp	= pGetGrp(pDiffCfg->byGRP_Ref);
				Para[byCount++]	= pGrp->Cfg.byMPNum;
				for(byI=0;byI<pGrp->Cfg.byMPNum;byI++)
				{
					if(byCount>18)
						break;
					if(pGrp->Cfg.AddFlag[byI] & BIT6)
						mpReadCI(pGrp->Cfg.MP[byI],5,&CI);
					else
						mpReadCI(pGrp->Cfg.MP[byI],0,&CI);
					Para[byCount++]	= CI;
				}
				WriteEvent(22,ON,Para,byCount);
			}
		}
	}
	//清除进入下一轮计数
	p->dwDiffFlag	= dwTmp;
	for(byNo=0;byNo<min(MAX_GRP_NUM,pSysCfg->byGRPNum);byNo++)
		p->RData[byNo].DDInc[bySMin]	= 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : grpGetIncDD
//	函数功能 : 读最近byMins分钟的
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月18日
//	返 回 值 : DWORD
//	参数说明 : BYTE byGRPNo,
//				BYTE byStartMin,
//				BYTE byMins
///////////////////////////////////////////////////////////////
DWORD  grpGetIncDD(BYTE byGRPNo,BYTE byStartMin,BYTE byMins)	
{
TGRPSData *p=gpGRPSData;
TGRPRData2 *pRData=&p->RData[byGRPNo-1];
DWORD dwSum=0,dwNo;
	
	if(byMins > 60)
		byMins	= 60;
	for(dwNo=0;dwNo<byMins;dwNo++)
		dwSum	+= pRData->DDInc[(byStartMin+60-dwNo)%60];
	return dwSum;
}
#endif

void grpResetData(void)
{//数据区初始化
TGRPSData *p=gpGRPSData;
TTime Time;
DWORD dwTime,dwTime2;
BYTE byMon,byYear;

	GetTime(&Time);	
	dwTime		= Time2Min(&Time);
	byMon		= Time.Mon;
	byYear		= (BYTE)(Time.wYear%100);
	byMon--;
	if(byMon == 0)
	{
		byMon	= 12;
		byYear--;
		dwTime2	= MDW(byYear,byMon,0,0);
	}
	memset(p,0,sizeof(TGRPSData));
	p->dwLastSTM	= (dwTime/15)*15;
	p->dwLastDSTM	= (dwTime/1440)*1440;
	p->dwLastMSTM	= dwTime2;
}

#if(MAX_YK_NUM)
long grpGetPower(void)
{
TGRPSData *p=gpGRPSData;
TGrp *pGrp;
BYTE byNo,byGRPNo=1;

	for(byNo=1;byNo<=MAX_GRP_NUM;byNo++)
	{
		if(!grp_IsValid(byNo))
			continue;
		pGrp	= pGetGrp(byNo);
		byGRPNo = byNo;
		if(pGrp->byFlag_PKSw)
			break;
	}
	return p->RData[byGRPNo-1].Power[0];
}
#endif
#endif
