///////////////////////////////////////////////////////////////
//	文 件 名 :mpReal.c
//	文件功能 :测量点实时数据
//	作    者 : 蒋剑跃
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
void mpGDWInit(void)
{
WORD wI;	
		//初始化停走状态
	InitStopAlmStatus();
	//停走、飞走初始化
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
		_InitMetErrDD2(wI);
#if(MUSER==MAR_ZHE_JIANG)
//.	mpTimeRecInit();
#endif
}

void mp_GDWMeterStopCI(WORD wNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TMPData1 *pData1=&p->mpData1[wNo];
TMPData2 *pData2=&p->mpData2[wNo];
TMPCIXL2 *pCIXL=&p->mpData1[wNo].RCIXL;
TMPStatus *pMPStatus=&p->mpData1[wNo].MPStatus;
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwdWCI = 0,dwTime_min = 0,dwDD = 0,dwFlag = 0;
DWORD dwP = 0,dwW = 0;
DWORD Para[5];
TTime Time;
WORD wMPNo=PubDev2MP(wNo);
TMP *pMP= pGetMP(wMPNo);
BYTE byMin_Gather = max(pSysCfg->CJCfg[0].byCjInterval,1);

	if(!IsMeter(wMPNo,NULLP,NULLP))
		return;
	if (pData2->wRxNum >= max((DWORD)(pSysCfg->wMin_MetStop/byMin_Gather),3))
	{
		GetTime(&Time);
		dwTime_min	= (Time2Min(&Time)/byMin_Gather)*byMin_Gather;
		dwTime_min	-= ((pSysCfg->wMin_MetStop/byMin_Gather)-1)*byMin_Gather;
		Min2Time(dwTime_min,&Time);
		dwTime_min	= (Time2Min(&Time)/AI_SAVE_STEP)*AI_SAVE_STEP;
		Min2Time(dwTime_min,&Time);
		//读正向有功电量
		if(!mpReadDData(wMPNo, MTP_CI,&Time, 0, &dwDD))
			return;
		dwdWCI		= dwCI - dwDD; //判断周期内正向有功电能增量
		if (pData1->dwPA[1])
		{
			dwP		=  (pData1->dwPA[0]/pData1->dwPA[1]);
			dwW		=  ((pSysCfg->wMin_MetStop*dwP/60));//理论电能量
			if (dwW > 100)
			{
				if (dwdWCI >0)
				{
					if (pMPStatus->dwAlmFlag &(1<<ALMNO_METSTOP))
					{
						pMPStatus->dwAlmFlag	&= ~(1<<ALMNO_METSTOP);
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pCIXL->CI[0];
						Para[3]	= pSysCfg->wMin_MetStop/15;
						WriteEvent(30,OFF,Para,4);	
					}
				}
				if (dwdWCI == 0)
				{
					if ((pMPStatus->dwAlmFlag &(1<<ALMNO_METSTOP)) == 0)
					{
						pMPStatus->dwAlmFlag	|= (1<<ALMNO_METSTOP);
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pCIXL->CI[0];
						Para[3]	= pSysCfg->wMin_MetStop/15;
						WriteEvent(30,ON,Para,4);
					}							
				}
			}
		}//if (pData1->dwPA[1])
	}
}

void mp_GDWWriteCI(DWORD dwNo,DWORD dwCI)
{
#if 0
#if(MUSER == MAR_SHAN_DONG)
	if(dwNo == 0)
	{//检测是否有电度下降事件

		if(pCIXL->FlagCIValid[dwI] & (1<<dwJ))
		{
			if(pCIXL->CI[dwNo] > dwCI)		
			{
				if(eventIsNeedRec(27))
				{
					if((pMPStatus->dwAlmFlagEx&(1<<(ALMNOEX_METREDUCE+dwNo/5)))==0)
					{
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pCIXL->CI[dwNo];
						Para[3]	= dwCI;
						WriteEvent(27,ON,Para,4);
						pMPStatus->AlmPara[ALMNO_METFLAY]	= 0;
			            pMPStatus->dwAlmFlagEx |= 1<<(ALMNOEX_METREDUCE+dwNo/5);
					}
				}
				else
					pMPStatus->dwAlmFlagEx		&= ~(1<<(ALMNOEX_METREDUCE+dwNo/5));

			}
			else if((pMPStatus->dwAlmFlagEx&(1<<(ALMNOEX_METREDUCE+dwNo/5))) && (pCIXL->CI[dwNo] < dwCI))
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= pCIXL->CI[dwNo];
				Para[3]	= dwCI;
				WriteEvent(27,OFF,Para,4);
				pMPStatus->dwAlmFlagEx &= ~(1<<(ALMNOEX_METREDUCE+dwNo/5));
			}
			else
				pMPStatus->dwAlmFlagEx &= ~(1<<(ALMNOEX_METREDUCE+dwNo/5));
			pData2->dwFreshDDCount++;

			if (dwNo == 0 && pSysCfg->wMin_MetStop)
			{
				//山东停走事件
				MeterStopCI(wNo,dwCI);
			}
		}
	}
#else
	if((dwNo == 0)||(dwNo == 5))
	{//检测是否有电度下降事件
/*		if(pCIXL->FlagCIValid[dwI] & (1<<dwJ))
		{
			if(pCIXL->CI[dwNo] > dwCI)		
			{
				if(eventIsNeedRec(27))
				{
					if((pMPStatus->dwAlmFlagEx&(1<<(ALMNOEX_METREDUCE+dwNo/5)))==0)
					{
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pCIXL->CI[dwNo];
						Para[3]	= dwCI;
						WriteEvent(27,ON,Para,4);
						pMPStatus->AlmPara[ALMNO_METFLAY]	= 0;
			            pMPStatus->dwAlmFlagEx |= 1<<(ALMNOEX_METREDUCE+dwNo/5);
					}
				}
				else
					pMPStatus->dwAlmFlagEx		&= ~(1<<(ALMNOEX_METREDUCE+dwNo/5));

			}
			else if((pMPStatus->dwAlmFlagEx&(1<<(ALMNOEX_METREDUCE+dwNo/5))) && (pCIXL->CI[dwNo] < dwCI))
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= pCIXL->CI[dwNo];
				Para[3]	= dwCI;
				WriteEvent(27,OFF,Para,4);
				pMPStatus->dwAlmFlagEx &= ~(1<<(ALMNOEX_METREDUCE+dwNo/5));
			}
			else
				pMPStatus->dwAlmFlagEx &= ~(1<<(ALMNOEX_METREDUCE+dwNo/5));
			pData2->dwFreshDDCount++;
			if(dwCI != pCIXL->CI[dwNo])
			{//停走恢复
				GetTime(&Time);					
				pData2->byInitStop		= 0;
				pMPStatus->AlmPara[ALMNO_METSTOP]	= 0;
				if(pMPStatus->dwAlmFlag&(1<<ALMNO_METSTOP))
				{
					pMPStatus->AlmPara[ALMNO_METFLAY]	= 0;
					pMPStatus->dwAlmFlag &= ~(1<<ALMNO_METSTOP);

					pData2->dwStopCalDD		= 0;
					pData2->dwStopCalTime	= 0;			
					pData2->dwStopLastRunCount= gdwRunCount;
					pData2->dwStopLastRunCount2= gdwRunCount;
		#if(MUSER == MAR_NING_XIA)									
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= pCIXL->CI[0];
					Para[3]	= pSysCfg->wMin_MetStop/15;
					WriteEvent(30,OFF,Para,4);
		#endif
				}
			}//电度刷新时间
			if(dwNo	== 0)
				pData2->DD_Min2[pData2->dwMetErrWPtr%MAX_MIN_DD]	+= (dwCI-pCIXL->CI[dwNo]);
		}*/
	}
#endif
	//保存数据
	pCIXL->CI[dwNo]			= dwCI;
	pCIXL->FlagCIValid[dwI] |= (1<<dwJ);
	pCIXL->dwCIFreshTM[byTNo]		= indw(MREG_Y2KSECS);
#if(MUSER == MAR_SHAN_DONG)
	if (dwNo == 0)
	{
		pData2->wRxNum ++;		
	}
#endif
#if(MD_GB2008)	
	#if(MUSER != MAR_SHAN_DONG)
	//电表飞走判断
	if((dwNo != 0) || (pMP->byType != MP_METER))
		return;
	if(0==pCfgEx->wI_Max)
		pCfgEx->wI_Max = pCfgEx->wI_Rated_CON;
	if(pData2->dwOldMetErrDD == 0)
	{
		pData2->dwOldMetErrTime		= indw(MREG_Y2KSECS);
		pData2->dwOldMetErrDD		= dwCI;
		if(dwNo == 5)
			pMPStatus->dwAlmFlagEx &= ~(1<<ALMNOEX_METFLAY);
		else
			pMPStatus->dwAlmFlag &= ~BIT32_R1[ALMNO_METFLAY];
	}
	else
	{
		if(indw(MREG_Y2KSECS) < pData2->dwOldMetErrTime)
			pData2->dwOldMetErrTime	= indw(MREG_Y2KSECS);
		dwTmp	= (indw(MREG_Y2KSECS)-pData2->dwOldMetErrTime);
		if(dwTmp >= 60)
		{//1分钟
			if(pCfgEx->byConnectMode == 0x33)
			{
				dwTmp3	= (173*(pCfgEx->wV_Rated/100)*(pCfgEx->wI_Max/100)*dwTmp)/3600000;
				dwTmp2	= (dwTmp3*pSysCfg->nDD_FlyErr+1000)/1000;
				dwTmp5	= (dwTmp3*pSysCfg->nDD_MaxErr+1000)/1000;
			}
			else
			{
				dwTmp3	= (3*(pCfgEx->wV_Rated/100)*(pCfgEx->wI_Max/100)*dwTmp)/36000;
				dwTmp2	= (dwTmp3*pSysCfg->nDD_FlyErr+1000)/1000;
				dwTmp5	= (dwTmp3*pSysCfg->nDD_MaxErr+1000)/1000;
			}
			if (dwCI<pData2->dwOldMetErrDD)
			{//测试台会重新设表码，新设的表码可能比原来的小
				pData2->dwOldMetErrDD = dwCI;
			}
			Sum			= dwCI - pData2->dwOldMetErrDD;
			if(pSysCfg->nDD_FlyErr && (Sum>dwTmp2) && dwTmp2 && pCfgEx->wI_Max)
			{
				if(eventIsNeedRec(29))
				{
					if( (pMPStatus->dwAlmFlag & BIT32_R1[ALMNO_METFLAY]) == 0 )
					{
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pData2->dwOldMetErrDD;
						Para[3]	= dwCI;
						Para[4]	= pSysCfg->nDD_FlyErr;
						WriteEvent(29,ON,Para,5);
						pMPStatus->dwAlmFlag |= BIT32_R1[ALMNO_METFLAY];
					}	
				}
				else
					pMPStatus->dwAlmFlag &= ~BIT32_R1[ALMNO_METFLAY];
			}	
	#if(MUSER == MAR_NING_XIA)
			else if(Sum<dwTmp2)
			{
				pMPStatus->AlmPara[ALMNO_METFLAY]++;//防止台体很快生成恢复事件
				//.if(pMPStatus->AlmPara[ALMNO_METFLAY] >= 3)
				{
					if( (pMPStatus->dwAlmFlag & BIT32_R1[ALMNO_METFLAY]) )
					{
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pData2->dwOldMetErrDD;
						Para[3]	= dwCI;
						Para[4]	= pSysCfg->nDD_FlyErr;
						WriteEvent(29,OFF,Para,5);
						pMPStatus->dwAlmFlag &= ~BIT32_R1[ALMNO_METFLAY];
					}
					pMPStatus->AlmPara[ALMNO_METFLAY] = 0;
				}
			}
	#endif
			if(pSysCfg->nDD_MaxErr && dwTmp5 && (Sum>dwTmp5) && pCfgEx->wI_Max)
			{
				if(eventIsNeedRec(28))
				{
					if( (pMPStatus->dwAlmFlag & BIT32_R1[ALMNO_METERR]) == 0 )
					{
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= wMPNo;
						Para[2]	= pData2->dwOldMetErrDD;
						Para[3]	= dwCI;
						Para[4]	= pSysCfg->nDD_MaxErr;
						WriteEvent(28,ON,Para,5);
						pMPStatus->dwAlmFlag |= BIT32_R1[ALMNO_METERR];	
					}	
				}
				else
					pMPStatus->dwAlmFlag &= ~BIT32_R1[ALMNO_METERR];	
			}
			else if(Sum < dwTmp5 && Sum)
			{
				if( (pMPStatus->dwAlmFlag & BIT32_R1[ALMNO_METERR]) )
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= pData2->dwOldMetErrDD;
					Para[3]	= dwCI;
					Para[4]	= pSysCfg->nDD_MaxErr;
					WriteEvent(28,OFF,Para,5);
					pMPStatus->dwAlmFlag &= ~BIT32_R1[ALMNO_METERR];
				}
			}
			pData2->dwOldMetErrTime		= indw(MREG_Y2KSECS);
			pData2->dwOldMetErrDD		= dwCI;
		}
	}
	#endif
#endif

#endif
}


BOOL mpReadRDCI(WORD wMPNo,DWORD dwNo,DWORD *pCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL,*pDCIXL;
TVipMPCIXL2 *pVipCIXL,*pDVipCIXL;
TSingMPCI2 *pSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI;
TSingMPCI2 *pDSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0];
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pCIXL	= &p->mpData1[wNo].RCIXL;
		pDCIXL	= &p->mpData1[wNo].DCIXL[0];
		if(pDCIXL->CI[dwNo] <= pCIXL->CI[dwNo])
		{
			*pCI	= pCIXL->CI[dwNo]-pDCIXL->CI[dwNo];
			if(((pDCIXL->FlagCIValid[dwI]&(1<<dwJ)) != 0))
				return TRUE;
		}	
		return FALSE;
	}
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		pVipCIXL	= &p->mpVipMetData1[wNo].RVipMPCIXL;
		pDVipCIXL	= &p->mpVipMetData1[wNo].DVipMPCIXL[0];
		if(dwNo >= MAX_VIPDD_NUM)
			return FALSE;
		if(pVipCIXL->CI[dwNo] < pDVipCIXL->CI[dwNo])
		{
			*pCI	= 0;
			return FALSE;
		}
		*pCI	= pVipCIXL->CI[dwNo]-pDVipCIXL->CI[dwNo];
		return ((pDVipCIXL->dwValidFlag[dwI]&(1<<dwJ)) != 0);
	}
	if(dwNo >= MAX_SIGDD_NUM)
		return FALSE;
	if( pSingCIXL->CI[dwNo] <  pDSingCIXL->CI[dwNo])
	{
		*pCI	= 0;
		return FALSE;
	}
	*pCI	= pSingCIXL->CI[dwNo]-pDSingCIXL->CI[dwNo];
	return ((pDSingCIXL->dwValidFlag&(1<<dwNo)) != 0);
}

BOOL mpReadRMCI(WORD wMPNo,DWORD dwNo,DWORD *pCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL,*pMCIXL;
TVipMPCIXL2 *pVipCIXL,*pVipMCIXL;
TSingMPCI2 *pSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI;
TSingMPCI2 *pSingMCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI;
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pCIXL=&p->mpData1[wNo].RCIXL;
		pMCIXL=&p->mpData1[wNo].MonCIXL;
		if(pMCIXL->CI[dwNo]> pCIXL->CI[dwNo])
		{
			*pCI	= 0;
			return FALSE;
		}
		*pCI	= pCIXL->CI[dwNo]-pMCIXL->CI[dwNo];
		return ((pMCIXL->FlagCIValid[dwI]&(1<<dwJ)) != 0);
	}
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		pVipCIXL=&p->mpVipMetData1[wNo].RVipMPCIXL;
		pVipMCIXL=&p->mpVipMetData1[wNo].MonVipMPCIXL;
		if(((pVipMCIXL->dwValidFlag[dwI]&(1<<dwJ)) == 0)
			||(dwNo >= MAX_VIPDD_NUM))		
			return FALSE;
		if(pVipMCIXL->CI[dwNo] > pVipCIXL->CI[dwNo])
		{
			*pCI	= 0;
			return FALSE;
		}
		*pCI	= pVipCIXL->CI[dwNo]-pVipMCIXL->CI[dwNo];
		return ((pVipCIXL->dwValidFlag[dwI]&(1<<dwJ)) != 0);
	}
	if(dwNo >= MAX_SIGDD_NUM)
		return FALSE;	
	if((pSingCIXL->dwValidFlag&(1<<dwNo)) == 0)
		return FALSE;	
	if( pSingMCIXL->CI[dwNo] >  pSingCIXL->CI[dwNo])
	{
		*pCI	= 0;
		return FALSE;
	}
	*pCI	= pSingCIXL->CI[dwNo]-pSingMCIXL->CI[dwNo];
	return ((pSingCIXL->dwValidFlag&(1<<dwNo)) != 0);
}

#if(MUSER == MAR_SHAN_DONG)
void MeterPAverage(WORD wMPNo,long nAI)
{
TMPSData *pSData=gMPSData;
TMP *pMP= pGetMP(wMPNo);
TMPData1 *pData1;//.MPStatus;
DWORD dwSecs=indw(MREG_Y2KSECS),PP;
WORD wNo;

	if(pMP->byType != MP_METER)
		return;
	wNo		= MP2PubDev(wMPNo);
	if (wNo >= MAX_MULTIMETER_NUM)
		return;
	pData1	= &pSData->mpData1[wNo];	
	if (nAI < 0) 
		return;
	if(!pData1->dwPA[2])
		pData1->dwPA[2] = dwSecs/(1440*60);
	if((dwSecs/(1440*60)) < pData1->dwPA[2])
		pData1->dwPA[2] = dwSecs/(1440*60);
	if((dwSecs/(1440*60)) == pData1->dwPA[2]+1)
		return;//等待抄完日冻结判断
	else if((dwSecs/(1440*60)) > pData1->dwPA[2]+1)
	{
		pData1->PaCount	= 0;
		pData1->dwPA[0]	= 0;
		pData1->dwPA[1]	= 0;
		pData1->dwPA[2] = dwSecs/(1440*60);
	}
	else
	{
		PP = pData1->dwPA[0]*pData1->PaCount+pData1->dwPA[1]+(DWORD)nAI;
		pData1->PaCount++;
		if(pData1->PaCount)
		{
			pData1->dwPA[0] = PP/pData1->PaCount;
			pData1->dwPA[1] = PP%pData1->PaCount;	
		}
	}
}

void MeterFlySurpas(WORD wMPNo)
{
TSysCfg *p=&gSysCfg;
TMPSData *pSData=gMPSData;
TTime time1,time2;
TMP *pMP= pGetMP(wMPNo);
TMPData1 *pData1;
TMPData2 *pData2;
DWORD dwSecs=indw(MREG_Y2KSECS),dwDay1CI,dwDay2CI;
DWORD dwTmp,dwTmp1,dwTmp2,dwTmp3,Para[6];
WORD wNo;

	if(pMP->byType != MP_METER)
		return;
	//只有多功能表才判断
	wNo		= MP2PubDev(wMPNo);
	if (wNo >= MAX_MULTIMETER_NUM)
		return;
	pData1	= &pSData->mpData1[wNo];	
	pData2	= &pSData->mpData2[wNo];	
	//电能表超差、飞走判断
	if((dwSecs/(1440*60)) == pData1->dwPA[2]+1)
	{
		GetTime( &time1 );
		if((time1.Hour*60+time1.Min) < 3)
			return;
		dwSecs = Time2Sec( &time1 )/(1440*60)*1440*60;
		Sec2Time( (dwSecs-1440*60), &time1 ); //上1日
		Sec2Time( (dwSecs-1440*60*2), &time2 );   //上2日
		if( !(mpReadDData(wMPNo,MTP_CI,&time1,0,&dwDay1CI)) )
		{
			pData1->dwPA[2]	= dwSecs/(1440*60);//没有上1日日冻结时，设置时间重新计算平均功率
			pData1->dwPA[0]	= 0;
			pData1->dwPA[1] = 0;
			pData1->PaCount = 0;
			return;
		}
		if( !(mpReadDData(wMPNo,MTP_CI,&time2,0,&dwDay2CI)) )
		{
			pData1->dwPA[2]	= dwSecs/(1440*60);//没有上2日日冻结时，设置时间重新计算平均功率
			pData1->dwPA[0]	= 0;
			pData1->dwPA[1] = 0;
			pData1->PaCount = 0;
			return;
		}
		Para[3]		= dwDay1CI;
		dwDay1CI	= dwDay1CI-dwDay2CI;// W1
		dwTmp		= (pData1->dwPA[0]*24)/10;
		dwTmp1		= dwTmp*p->nDD_MaxErr/1000;
		dwTmp2		= dwTmp*p->nDD_FlyErr/1000;;
		dwTmp3		= pData1->dwPA[2]*(1440*60);
		pData1->dwPA[2]	= dwSecs/(1440*60);
		if(pData2->AI.YC[6]<0)//每日0点15采集表日冻结，此时已采集完瞬时量
		{
			pData1->dwPA[0]	= 0;
			pData1->dwPA[1] = 0;
			pData1->PaCount = 0;			
		}
		else
		{
			pData1->dwPA[0]	= (DWORD)pData2->AI.YC[6];
			pData1->dwPA[1] = 0;
			pData1->PaCount = 1;		
		}
		//飞走
		if(p->nDD_FlyErr && (dwDay1CI>=dwTmp2) && dwTmp2)
		{
			if( (pData1->MPStatus.dwAlmFlagEx & (1<<ALMNOEX_METFLAY))==0 )
			{
				Para[0] = dwTmp3;//indw(MREG_Y2KSECS);
				Para[1] = wMPNo;
				Para[2] = dwDay2CI;
				Para[4] = p->nDD_FlyErr;
				WriteEvent(29,ON,Para,5);
				pData1->MPStatus.dwAlmFlagEx |= (1<<ALMNOEX_METFLAY);
			}
		}
		else if(dwDay1CI < dwTmp2)
		{
			if(pData1->MPStatus.dwAlmFlagEx&(1<<ALMNOEX_METFLAY))
			{
				pData1->MPStatus.dwAlmFlagEx &= ~(1<<ALMNOEX_METFLAY);
				Para[0] = dwTmp3;//indw(MREG_Y2KSECS);
				Para[1] = wMPNo;
				Para[2] = dwDay2CI;
				Para[4] = p->nDD_FlyErr;
				WriteEvent(29,OFF,Para,5);
			}
		}
		//能量超差
		if(p->nDD_MaxErr&&dwTmp3&&(dwDay1CI>=dwTmp1&&dwDay1CI<dwTmp2))
		{
			if( (pData1->MPStatus.dwAlmFlagEx & (1<<ALMNO_METERR)) ==0 )
			{
				Para[0] = dwTmp3;//indw(MREG_Y2KSECS);
				Para[1] = wMPNo;
				Para[2] = dwDay2CI;
				Para[4] = p->nDD_MaxErr;
				WriteEvent(28,ON,Para,5);
				pData1->MPStatus.dwAlmFlagEx |= (1<<ALMNO_METERR);
			}
		}
		else if(dwDay1CI<dwTmp1)
		{
			if(pData1->MPStatus.dwAlmFlagEx&(1<<ALMNO_METERR))
			{
				pData1->MPStatus.dwAlmFlagEx &= ~(1<<ALMNO_METERR);
				Para[0] = dwTmp3;//indw(MREG_Y2KSECS);
				Para[1] = wMPNo;
				Para[2] = dwDay2CI;
				Para[4] = p->nDD_MaxErr;
				WriteEvent(28,OFF,Para,5);
			}
		}
	}
}
#endif

#if(MUSER == MAR_BEI_JING)
BOOL mpWriteSy(WORD byMPNo,DWORD dwNo,DWORD *pwData)
{//0--最近一次失压起始时间(相对于2000年秒数),1--最近一次失压结束时间(相对于2000年秒数)
TMPSData *p=gMPSData;
TMPData2 *pMPData2;
DWORD Para[11];
BYTE byI;
WORD wNo;

	if(dwNo > 1)
		return FALSE;

	wNo	= MP2PubDev(byMPNo);
	if(wNo >= MAX_MULTIMETER_NUM)
		return FALSE;
    
	pMPData2 = &p->mpData2[wNo];
	if(pMPData2->SyEx[dwNo] < pwData[0])
	{
		pMPData2->SyEx[dwNo]	= pwData[0];
		Para[0]	= pwData[0];
		Para[1]	= byMPNo;
		Para[2]	= (1<<(pwData[1]-1))|0x80;
		if(dwNo == 0)
		{//起始
            for(byI=0;byI<6;byI++)
			{
				Para[3+byI] = pwData[3+byI];
			}
		}
		else
		{//结束
			for(byI=0;byI<6;byI++)
			{
				Para[3+byI]	= pMPData2->AI.YC[byI];
			}
		}
		Para[9]	= pwData[2];
		if(dwNo == 0)
			WriteEvent(10,ON,Para,10);
		else
			WriteEvent(10,OFF,Para,10);
	}
	return TRUE;
}
#endif

void mpWriteData_SD(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
	TMPSData *p=gMPSData;
	TMPData1 *pMPData1;
	TMPData2 *pMPData2;
	TMPYC2 *pMPYC;
	DWORD Para[10];
	BYTE byI;
//	TMP *pMP=pGetMP(wMPNo);
	WORD wNo=MP2PubDev(wMPNo);	

	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMPData2	= &p->mpData2[wNo];
		pMPData1	= &p->mpData1[wNo];
		pMPYC       = &p->mpData2[wNo].AI;
		if (pMPData2->MetInfo[dwNo] & 0x80000000)
		{
			if (dwData != (pMPData2->MetInfo[dwNo] & 0x7FFFFFFF))
			{
				if ((dwNo == 2) || (dwNo == 3))
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					if (dwNo == 3)
					{
						Para[2]	= BIT2;
					}
					else
					{
						Para[2]	= BIT3;
					}
					WriteEvent(13,ON,Para,3);
				}
				if((dwNo == 3) || (dwNo == 4) || (dwNo == 5))
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= BIT7|BIT0|BIT1|BIT2;
					for(byI=0;byI<6;byI++)
						Para[3+byI]	= pMPYC->YC[byI];
					Para[9]	= pMPData1->RCIXL.CI[0];
					WriteEvent(10,ON,Para,10);
				}
				if ((dwNo == 0) || (dwNo == 1))
				{
					Para[0]	= indw(MREG_Y2KSECS);
					Para[1]	= wMPNo;
					Para[2]	= BIT4;
					WriteEvent(8,ON,Para,3);
				}

			}
		}
		pMPData2->MetInfo[dwNo]	= dwData|0x80000000;
//.		pMPData2->MetInfo[dwNo]	= dwData|0x80000000;
		return;
	}
}

void mpWriteDx_BJ(WORD byMPNo,DWORD dwNo,DWORD dwData,long *pCI)
{
TMPSData *p=gMPSData;
TMPAIDaySta *pAIDaySta;
TMPAIMonSta *pAIMonSta;
TMPData2 *pMPData2;
DWORD Para[10];
TMP *pMP=pGetMP(byMPNo);
WORD wNo=MP2PubDev(byMPNo);
TMPVipMetData1 *pVipMPData;

	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMPData2 = &p->mpData2[wNo];
		pAIMonSta = &p->mpData1[wNo].AIMonSta;
		pAIDaySta = &p->mpData1[wNo].AIDaySta;
		if((dwNo == 0)&&(pMP->byType != MP_SAMPLE))
		{//断相次数发生变化
			if(dwData != pAIMonSta->Other[dwNo])
			{
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= byMPNo;
				Para[2]	= BIT1;
				WriteEvent(13,ON,Para,3);
			}
		}
#if(MUSER == MAR_BEI_JING)
		if(dwNo >= 8)
		{
			BYTE byI;
			if(pMPData2->DxEx[dwNo-8] < dwData)
			{
				if(dwNo < 12 && dwNo > 8)
				{//断相开始, wfg 8-总断相 不进行事件记录20090418
					Para[0]	= dwData;
					Para[1]	= byMPNo;
					if(dwNo == 8)
						Para[2]	= (7)|0x40;
					else
						Para[2]	= (1<<(dwNo-9))|0x40;
					for(byI=0;byI<6;byI++)
					{
						Para[3+byI]	= pCI[byI+1];
					}
					Para[9]	= pCI[0];
					WriteEvent(10,ON,Para,10);
				}
				else if (dwNo > 12) //wfg 12-总断相 不进行事件记录20090418
				{//断相结束
					Para[0]	= dwData;
					Para[1]	= byMPNo;
					if(dwNo == 12)
						Para[2]	= (7)|0x40;
					else
						Para[2]	= (1<<(dwNo-13))|0x40;
					for(byI=0;byI<6;byI++)
					{
//						Para[3+byI]	= pCI[byI+1];
				        Para[3+byI]	= pMPData2->AI.YC[byI];
					}
	//..				mpReadCI(byMPNo,0,&dwCI);
					Para[9]	= pCI[0];
					WriteEvent(10,OFF,Para,10);
				}
			}
			pMPData2->DxEx[dwNo-8] = dwData;
		}
#endif
		pAIDaySta->Other[dwNo]	= dwData;
		pAIMonSta->Other[dwNo]	= dwData;
		return ;
	}
	wNo=MP2VipDev(byMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		pVipMPData=&p->mpVipMetData1[wNo];
		pVipMPData->Other[dwNo] = dwData;
	}
}

/**************************************************************
 *	函 数 名 : mpWriteDLInfo
 *	函数功能 : 写表的断流次数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : myk
 *	时    间 : 2013年11月28日
 *	返 回 值 : void
 *	参数说明 : BYTE byMPNo,
//			   WORD wNo, 0--总次数、1--A相总次数 1--B相总次数 1--C相总次数
//			   DWORD dwData
**************************************************************/
void mpWriteDLInfo(WORD wMPNo,WORD wNo,DWORD dwData)
{
TMPSData *p=gMPSData;
TMPData1 *pData1=NULLP;
TMPData2 *pData2=NULLP;
#if(MUSER == MAR_SHAN_DONG)
DWORD dwPara[11];
BYTE byI;
#endif

#if(MUSER==MAR_SHAN_DONG)
	WORD wNum=MP2PubDev(wMPNo);
	if (wNum>=MAX_MULTIMETER_NUM)
	{
		return;
	}
	pData1 = &p->mpData1[wNum];
	pData2 = &p->mpData2[wNum];
	CHECKPTR0(pData1);
	CHECKPTR0(pData2);
	if( pData2->DLCnt[wNo]&&(pData2->DLCnt[wNo]!=dwData) )
	{
		dwPara[0] = indw(MREG_Y2KSECS);
		dwPara[1] = wMPNo;
		dwPara[2] = BIT7|(1<<(wNo-1));
		for( byI=0; byI<6; byI++ )
			dwPara[3+byI] = pData2->AI.YC[byI];
		dwPara[9] = pData1->RCIXL.CI[0];
		WriteEvent(9,ON,dwPara,10);
	}
	pData2->DLCnt[wNo] = dwData;
	if(wNo==3)
	{
		pData2->DLCnt[0] = pData2->DLCnt[1] + pData2->DLCnt[2] + pData2->DLCnt[3];
	}
#endif
}

void mpCalcP15(WORD wMPNo)
{//计算15分钟平均功率
TMPSData *p=gMPSData;
#if(MD_GB2008)
TMPData1 *pMPData1;
long nVal;
TMPYC2 *pAI;
BYTE byI,byTmp,byJ;
#endif
static DWORD XLPtr[MAX_MULTIMETER_NUM+1]={0};//16
WORD wNo;
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
	wNo=MP2PubDev(wMPNo);
	if(pCfgEx==NULL || wNo >= MAX_MULTIMETER_NUM) 
		return;
#if(MD_GB2008)
	pMPData1= &p->mpData1[wNo];
	pAI		= &p->mpData2[wNo].AI;
	byTmp	= (BYTE)(XLPtr[wNo]%15);
	for(byI=0;byI<4;byI++)
	{
		nVal	= 0;
		if(IsACSupply())
			pAI->TmpPBuf[byI][byTmp]	= pAI->YC[byI+6];
		else
			pAI->TmpPBuf[byI][byTmp]	= 0;
		for(byJ=0;byJ<15;byJ++)
		{
			nVal	+= pAI->TmpPBuf[byI][byJ];
		}
		nVal	/= 15;
		pAI->YC[29+byI]	= nVal;
		//总及分相最大需量
		if((DWORD)nVal	>= pMPData1->AIDaySta.MM[14+byI].dwVal || pMPData1->AIDaySta.MM[14+byI].dwTime==0 )
		{
			pMPData1->AIDaySta.MM[14+byI].dwVal	= nVal;
			pMPData1->AIDaySta.MM[14+byI].dwTime = indw(MREG_Y2KSECS);
		}
		if((DWORD)nVal	>= pMPData1->AIMonSta.MM[14+byI].dwVal || pMPData1->AIMonSta.MM[14+byI].dwTime==0 )
		{
			pMPData1->AIMonSta.MM[14+byI].dwVal	= nVal;
			pMPData1->AIMonSta.MM[14+byI].dwTime = indw(MREG_Y2KSECS);
		}
	}
#endif
	XLPtr[wNo]++;
}

/**************************************************************
 *	函 数 名 : mpWriteOpen
 *	函数功能 : 写表的尾盖相关
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : myk
 *	时    间 : 2013年2月24日
 *	返 回 值 : void
 *	参数说明 : BYTE byMPNo,
//			   DWORD dwNo, 
//	0-尾盖打开次数,最近一次尾盖打开时间(相对于2000/1/1的秒数),尾盖打开结束时间
//	1-开表盖次数,最近一次开表盖时间(相对于2000/1/1的秒数),开表盖结束时间
//  2-磁场干扰次数,最近一次干扰时间(相对于2000/1/1的秒数),最近一次结束干扰时间
//			   DWORD *pData
**************************************************************/
void mpWriteOpen(WORD wMPNo,DWORD dwNo,DWORD *pdwData,DWORD *pEx)
{
TMPSData *p=gMPSData;
TMPData2 *pMPData2;
WORD wNo=MP2PubDev(wMPNo);
#if(MD_GB2008)
DWORD dwArray[17];
#endif
BYTE byInd;
TCsgEvent tmpEvent;

	if (wNo > MAX_MULTIMETER_NUM) 
		return;

	pMPData2 = &p->mpData2[wNo];
	if ( pMPData2->WgEx[3*dwNo+1]!=pdwData[1] )
	{
#if(MD_GB2008)
		dwArray[0] = indw(MREG_Y2KSECS);
		dwArray[1] = wMPNo;
		if(dwNo < 2)
		{

			dwArray[2] = pdwData[0];
			dwArray[3] = pdwData[1];
			dwArray[4] = pdwData[2];

			for(byInd=0;byInd<12;byInd++)
			{
				dwArray[byInd+5] = pEx[byInd];
			}
			if(dwNo == 0)
				WriteEvent(38,ON,dwArray,17);
			else if(dwNo == 1)
				WriteEvent(37,ON,dwArray,17);
		}
		else if(dwNo == 2)
		{
			for(byInd=0;byInd<4;byInd++)
				dwArray[byInd+2] = pEx[byInd];
			WriteEvent(40,ON,dwArray,6);
		}
#elif(MD_CSG2015)
	/*	if(0 == dwNo)
		{
			tmpEvent.byType = 0x11;
		}
		else if(1 == dwNo)
		{
			tmpEvent.byType = 0x12;
		}
		tmpEvent.dwTime = indw(MREG_Y2KSECS);
		tmpEvent.ERD.ERD3.dwSTime = pdwData[1];
		tmpEvent.ERD.ERD3.dwSTime = pdwData[2];
		for (byInd = 0; byInd < 4; byInd++)
		{
			
		}
		csgWriteEvent(wMPNo,&tmpEvent);
		*/
#endif
	}
	pMPData2->WgEx[3*dwNo]	= pdwData[0];
	pMPData2->WgEx[3*dwNo+1]= pdwData[1];
	pMPData2->WgEx[3*dwNo+2]= pdwData[2];
}

/**************************************************************
 *	函 数 名 : mpWriteZBEvent
 *	函数功能 : 写载波表的尾盖等事件
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : 
 *	时    间 : 2013年12月31日
 *	返 回 值 : void
 *	参数说明 : BYTE byMPNo,DWORD dwNo,  DWORD *pData
//	0-载波电表开盖事件 1-载波电表开端钮盒事件 2-载波电表掉电事件
**************************************************************/
void mpWriteZBEvent(WORD wMPNo,DWORD dwNo,DWORD *pdwData,DWORD *pEx)
{
DWORD dwArray[17];
BYTE byInd;

	if(dwNo < 2)
	{
		dwArray[0] = indw(MREG_Y2KSECS);
		dwArray[1] = wMPNo;
		dwArray[2] = pdwData[0];
		dwArray[3] = pdwData[1];
		dwArray[4] = pdwData[2];
		if(pEx)
		{
			for(byInd=0;byInd<12;byInd++)
			{
				dwArray[byInd+5] = pEx[byInd];
			}
		}
		if(dwNo == 0)
			WriteEvent(37,ON,dwArray,17);
		else if(dwNo == 1)
			WriteEvent(38,ON,dwArray,17);
	}
#if(MUSER==MAR_AN_HUI)
	else if(dwNo == 2)
	{
		dwArray[0] = pGetMP(wMPNo)->Cfg.Met.dwAddr;
		dwArray[1] = pGetMP(wMPNo)->Cfg.Met.wAddrEx;
		dwArray[2] = pdwData[0];
		dwArray[3] = pdwData[1];
		dwArray[4] = pdwData[2];
		WriteEvent(51,ON,dwArray,5);
	}
#endif
	else if(dwNo == 3)
	{
		dwArray[0] = indw(MREG_Y2KSECS);
		dwArray[1] = wMPNo;
		dwArray[2] = BIT3;
		WriteEvent(13,ON,dwArray,3);
	}
}

BOOL IsAutoFrzTime(DWORD dwTimeNew)
{

	return FALSE;
}
#endif