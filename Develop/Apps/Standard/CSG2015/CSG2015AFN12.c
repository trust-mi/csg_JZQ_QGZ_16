#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN12.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :
/*	历史记录 :
YBJ 
*/
#endif///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
extern const TDI2Size afn0CDI2Size[];
extern const TDI2Size afnComDI2Size[] ;
extern const TDI2Size afn0DDayDI2Size[];
extern const TDI2Size afn0DMonDI2Size[];
extern const TDI2Size afn0DCurvDI2Size[];
extern BOOL taskCSGReadFwd(TTime *pTime,BYTE byTaskNo,BYTE *pBuf,BYTE *pbyLen);
extern BOOL GetTaskData(WORD wPn,DWORD dwDI,TTime *pTime,TCSG_DATA_SHELL_BASE *pShBaseUp);

void DealAfn12(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
TCSG_DATA_UNIT_ID tmpDUId;											//存储的临时的测量点信息和数据标识
TCSG_DTField	*pDTFiled;
TASK_PARA_TYPE	curTaskParaType = COMMTASK;

	
	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_12 ))
	{
		return;	
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_12, pAfnBaseDwn ) )
	{
		tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);
		if(!MoveNext(&shBaseDwn,ATE_UNIT_ID,0))
		{    
			AllDeny(&shBaseUp);
			return;
		}
		pDTFiled = (TCSG_DTField*)Data(&shBaseDwn);
		//数据密度如果为默认，终端上传有效数据，且不带时间(华立处理方式)
		if(!MoveNext(&shBaseDwn,ATE_DTFIELD,0))
		{
			AllDeny(&shBaseUp);
			return;
		}
		if((tmpDUId.dwDI >= 0xE0000301)&&(tmpDUId.dwDI <= 0xE00003FE))
		{
			curTaskParaType = COMMTASK;
		}
		else if((tmpDUId.dwDI >= 0xE0000401)&&(tmpDUId.dwDI <= 0xE00004FE))
		{
			curTaskParaType = RELAYTASK;
		}
		else
		{//当前数据标识不存在
			AllDeny(&shBaseUp);
			return;
		}
		if(!csgTaskDataProcess(tmpDUId,&shBaseUp,pAfnBaseDwn,curTaskParaType,pDTFiled,p->pnArray))
		{
			AllDeny(&shBaseUp);
			return;
		}
		AddTail( pAfnBaseDwn, &shBaseUp );
	}
}

void SetSelfTaskDataArr(TCSG_DATA_SHELL_BASE * pShBase,WORD wCnt)
{//设置自描述任务数据组数
BYTE *pByte;
	
	CHECKPTR0(pShBase);
	pByte = (BYTE*)((DWORD)&pShBase->_pFullFrame->pFrame->dataUnitID+sizeof(TCSG_DATA_UNIT_ID)+1);
	pByte[0] = LOBYTE(wCnt);
	pByte[1] = HIBYTE(wCnt);
}

void SetSelfDesDataHead(TCSG_DATA_SHELL_BASE * pShBase,WORD wData)
{//设置自描述任务数据头
	//数据结构方式自描述
	*(BYTE*)Data(pShBase) = 0;
	pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+1);
	//数据组数
	*(WORD*)Data(pShBase) = wData;
	pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+2);
}

//设置任务格式数据头
void SetTaskDataHead(TCSG_DATA_SHELL_BASE * pShBase)
{
	//数据结构方式为任务格式
	*(BYTE*)Data(pShBase) = 1;
	pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+1);
}
BOOL csgTaskDataProcess(TCSG_DATA_UNIT_ID tmpDUId,TCSG_DATA_SHELL_BASE * pShBaseUp,
					 TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn,
					 TASK_PARA_TYPE	curTaskParaType ,TCSG_DTField *pDTFiled,WORD* pnArray)
{
TTask_Para		 taskPara;
TDI2Size		 *pFirstTD2Size;												//用于判断的DI
WORD			 wDIInc;
DWORD			 DIArray[100];										//DI数组,中继信息临时缓冲区
WORD			 daArray[100];										//任务原始DA数组
DWORD			 dwNeedSize = 0;
BYTE			 byDISetsCnt,byDACnt,byDICnt;					//错误标识,DI个数统计
WORD			 wPn,wMPCnt,wMPNo;
BYTE			 byDA1,byDA2,byBit;
BYTE			 byTmpDensity;
TCSG_E3020001up	 *pUp;
TCSG_LoopInfo	 loopInfo;
WORD byI;
TTime			 tDwnS,tDwnE,tQuery;											//下行报文的开始时间和结束时间，以及查询的数据时间戳
DWORD			 dwSMins,dwEMins;
	if (TaskInfoGet(tmpDUId.dwDI,&taskPara,curTaskParaType))
	{//获取任务参数成功
		//采样周期转数据密度
		CSG_DDESwitch(&byTmpDensity,
			(curTaskParaType == COMMTASK)?(&taskPara.CommTaskPara.bySamplePeriod) : (&taskPara.RealyTaskPara.bySamplePeriod),									// 采样周期							
			(curTaskParaType == COMMTASK)?(&taskPara.CommTaskPara.bySamplePeriodUnit) : (&taskPara.RealyTaskPara.bySamplePeriodUnit),								// 采样
					(BYTE)((curTaskParaType == COMMTASK)?(taskPara.CommTaskPara.bySampleRatio) : (taskPara.RealyTaskPara.bySampleRatio)),	
					  TD21);
		if (pDTFiled->byDataDensity <byTmpDensity)
		{//数据密度小于采样周期
			return FALSE;
		}
		if (RELAYTASK == curTaskParaType)
		{//中继任务
			CSG_DTToTimeYYMDHm(&pDTFiled->StartTime,&tDwnS,TD12);
			dwSMins = Time2Min(&tDwnS);
			tQuery = tDwnS;
			CSG_DTToTimeYYMDHm(&pDTFiled->Deadline,&tDwnE,TD12);
			dwEMins = Time2Min(&tDwnE);
			if(dwSMins >= dwEMins)
			{//前后时间相等或大无意义
				dwSMins = dwEMins;
			}
			AddUnitID( pAfnBaseDwn, pShBaseUp,tmpDUId.dwDI, 0, sizeof(TCSG_E3020001up)+255);				//最大化配置检测
			MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );
			while(dwSMins < dwEMins)
			{
				if(!CSGBufIsEnough(pShBaseUp,sizeof(TCSG_E3020001up)+255))
				{//缓冲区满
					AddUnitID( pAfnBaseDwn, pShBaseUp,tmpDUId.dwDI, 0, sizeof(TCSG_E3020001up)+255);				//最大化配置检测
					MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );
				}
				pUp = (TCSG_E3020001up *)Data(pShBaseUp);
				pUp->byRelayType = taskPara.RealyTaskPara.byRelayType;
				if (!taskCSGReadFwd(&tQuery,(BYTE)tmpDUId.dwDI,&pUp->byContent,&pUp->byRMessageLen))
				{
					IncTime(&tQuery,pDTFiled,0);
					dwSMins = Time2Min(&tQuery);
					continue;
				}
				if((pUp->byRMessageLen == 0)
					||(pUp->byContent == 0xff)
					||(pUp->byRMessageLen == 0xff))
				{
					IncTime(&tQuery,pDTFiled,0);
					dwSMins = Time2Min(&tQuery);
					continue;
				}
				MoveNext(pShBaseUp,AT_AFN_10,0xE3020001);
				//中继任务添加时间标签
			/* CSG_DTToTimeYYMDHm(&tyymdhm,&tQuery,TD21);		
				memcpy(Data(pShBaseUp),&tyymdhm,sizeof(TCSG_DateTimeYYMDHM));
				MoveNext(pShBaseUp,ATE_DTIME,UNLIGAL_DI);*/
				IncTime(&tQuery,pDTFiled,0);
				dwSMins = Time2Min(&tQuery);
			}
		}
		else
		{//普通任务

			if(!GetTaskDIPNByTaskID(tmpDUId.dwDI,DIArray,&byDICnt,daArray,&byDACnt))
			{
				return FALSE;
			}
			wMPCnt = 0;
			for (byI = 0; byI < byDACnt; byI++)
			{
				if (daArray[byI] == 0xFFFF)
				{
					for (wMPNo = (WORD)(MP_STARTNO + 1); (wMPNo < MP_STARTNO + MAX_MP_NUM) && (wMPCnt < MAX_MP_NUM); wMPNo++)
					{
						if (mp_IsValid(wMPNo))
							pnArray[wMPCnt++] = wMPNo;
					}
				}
				else
				{
					byDA1 = LOBYTE(daArray[byI]);
					byDA2 = HIBYTE(daArray[byI]);
					if ((byDA1 == 0x00) || (byDA2 == 0x00))
					{
						if (wMPCnt < MAX_MP_NUM)
							pnArray[wMPCnt++] = 0;
					}
					else
					{
						for (byBit = 0; byBit < 8; byBit++)
						{
							if ((byDA1 & (BYTE)(1 << byBit)) && (wMPCnt < MAX_MP_NUM))
								pnArray[wMPCnt++] = (WORD)((byDA2 - 1) * 8 + byBit + 1);
						}
					}
				}
			}
			if (wMPCnt == 0)
			{
				return FALSE;
			}
			for (byI = 0 ; byI  < byDICnt; byI++)
			{//计算一个测量点循环的数据量
				dwNeedSize += GetAfn0DDISize(pShBaseUp,DIArray[byI]);
			}
			AddUnitID( pAfnBaseDwn, pShBaseUp,tmpDUId.dwDI, DA2Pn(tmpDUId.byDA1,tmpDUId.byDA2),
				GetAfn0DDISize( pShBaseUp, DIArray[0]));
			MoveNext(pShBaseUp,ATE_UNIT_ID,0);
			if(0 == taskPara.CommTaskPara.byUpDataType)
			{//自描述格式（与SCM601一致：00 byDI byPn + [DA DI Data YYMMDDHHMM] + 任务时间YYYYMMDDHHMM）
				DWORD dwTimeGap = 0;
				DWORD dwTmpTime;
				DWORD dwMpLen = 0;
				BYTE byUnit = taskPara.CommTaskPara.bySamplePeriodUnit;
				BYTE byPeriod = taskPara.CommTaskPara.bySamplePeriod;
				BYTE byRatio = taskPara.CommTaskPara.bySampleRatio;
				BYTE *pSelfHead;
				BYTE *pPosTime;
				TCSG_DATA_UNIT_ID *pDataUnit;
				WORD wDA;

				CSG_DTToTimeYYMDHm(&pDTFiled->StartTime,&tDwnS,TD12);
				dwSMins = Time2Min(&tDwnS);
				CSG_DTToTimeYYMDHm(&pDTFiled->Deadline,&tDwnE,TD12);
				dwEMins = Time2Min(&tDwnE);
				if (dwSMins >= dwEMins)
					return FALSE;

				switch(byUnit)
				{
				case 0: dwTimeGap = 1;    break;
				case 1: dwTimeGap = 60;   break;
				case 2: dwTimeGap = 1440; break;
				case 3: dwTimeGap = 43200;break;
				default: dwTimeGap = 0;   break;
				}
				if (byUnit <= 2)
				{
					dwTimeGap *= (byPeriod ? byPeriod : 1);
					dwTimeGap *= (byRatio ? byRatio : 1);
#if(MUSER == MAR_GUI_ZHOU)
					if (dwTimeGap == 60)
						dwTimeGap = 15;
#endif
				}
				if (dwTimeGap == 0)
					return FALSE;

				dwMpLen = dwNeedSize + byDICnt*(sizeof(TCSG_DATA_UNIT_ID) + 5) + sizeof(TCSG_DateTimeYYMDHM) + 3;
				while (dwSMins < dwEMins)
				{
					dwTmpTime = dwSMins;
					if (byUnit <= 2)
					{
						dwTmpTime /= dwTimeGap;
						dwTmpTime *= dwTimeGap;
						if (dwSMins % dwTimeGap)
							dwTmpTime += dwTimeGap;
					}
					Min2Time(dwTmpTime,&tQuery);

					if (!CSGBufIsEnough(pShBaseUp,dwMpLen))
					{
						StartNewFrame(pAfnBaseDwn,pShBaseUp);
						AddUnitID(pAfnBaseDwn,pShBaseUp,tmpDUId.dwDI,DA2Pn(tmpDUId.byDA1,tmpDUId.byDA2),0);
						MoveNext(pShBaseUp,ATE_UNIT_ID,0);
					}

					pSelfHead = (BYTE *)Data(pShBaseUp);
					pSelfHead[0] = 0x00;
					pSelfHead[1] = 0x00;
					pSelfHead[2] = 0x00;
					pShBaseUp->_pCursor = (void*)((DWORD)pShBaseUp->_pCursor + 3);

					for (wPn = 0; wPn < wMPCnt; wPn++)
					{
						if (!CSGBufIsEnough(pShBaseUp,dwMpLen))
						{
							CSG_DTToTimeYYMDHm((TCSG_DateTimeYYMDHM*)Data(pShBaseUp),&tQuery,TD21);
							MoveNext(pShBaseUp,ATE_DTIME,0);
							StartNewFrame(pAfnBaseDwn,pShBaseUp);
							AddUnitID(pAfnBaseDwn,pShBaseUp,tmpDUId.dwDI,DA2Pn(tmpDUId.byDA1,tmpDUId.byDA2),0);
							MoveNext(pShBaseUp,ATE_UNIT_ID,0);
							pSelfHead = (BYTE *)Data(pShBaseUp);
							pSelfHead[0] = 0x00;
							pSelfHead[1] = 0x00;
							pSelfHead[2] = 0x00;
							pShBaseUp->_pCursor = (void*)((DWORD)pShBaseUp->_pCursor + 3);
						}

						for (byI = 0; byI < byDICnt; byI++)
						{
							pDataUnit = (TCSG_DATA_UNIT_ID *)Data(pShBaseUp);
							wDA = Pn2DA(pnArray[wPn]);
							pDataUnit->byDA1 = LOBYTE(wDA);
							pDataUnit->byDA2 = HIBYTE(wDA);
							pDataUnit->dwDI = DIArray[byI];
							MoveNext(pShBaseUp,ATE_UNIT_ID,0);

							if (HaveRate(DIArray[byI]))
							{
								*(BYTE*)Data(pShBaseUp) = 0x04;
								MoveNext(pShBaseUp,ATE_RATECNT,0);
							}

							GetTaskData(pnArray[wPn],DIArray[byI],&tQuery,pShBaseUp);

							pPosTime = (BYTE *)Data(pShBaseUp);
							pPosTime[0] = Bin2Bcd((BYTE)(tQuery.wYear - 2000));
							pPosTime[1] = Bin2Bcd(tQuery.Mon);
							pPosTime[2] = Bin2Bcd(tQuery.Day);
							pPosTime[3] = Bin2Bcd(tQuery.Hour);
							pPosTime[4] = Bin2Bcd(tQuery.Min);
							MoveNext(pShBaseUp,ATE_DTYMDHM,0);
						}
						pSelfHead[1] = byDICnt;
						pSelfHead[2]++;
					}

					CSG_DTToTimeYYMDHm((TCSG_DateTimeYYMDHM*)Data(pShBaseUp),&tQuery,TD21);
					MoveNext(pShBaseUp,ATE_DTIME,0);
					dwSMins += dwTimeGap;
#if(MUSER == MAR_GUI_ZHOU)
					if (dwSMins < dwEMins)
					{
						StartNewFrame(pAfnBaseDwn,pShBaseUp);
						AddUnitID(pAfnBaseDwn,pShBaseUp,tmpDUId.dwDI,DA2Pn(tmpDUId.byDA1,tmpDUId.byDA2),0);
						MoveNext(pShBaseUp,ATE_UNIT_ID,0);
					}
#endif
				}
			}
			else
			{
				SetTaskDataHead(pShBaseUp);
				for (wPn = 0; wPn < wMPCnt; wPn++)
				{
					SetDataUnitID((TCSG_DATA_UNIT_ID*)(Data(pShBaseUp)),UNLIGAL_DI,pnArray[wPn]);		//实际只设置了测量点
					MoveNext(pShBaseUp,ATE_DA,0);
					for (byI = 0; byI < byDICnt;byI++)
					{
						if ((GetRealDIandCnt(afn0CDI2Size, DIArray[byI],&pFirstTD2Size,&byDISetsCnt,&wDIInc )||
							GetRealDIandCnt(afnComDI2Size, DIArray[byI],&pFirstTD2Size,&byDISetsCnt ,&wDIInc)||
							(GetRealDIandCnt(afn0DDayDI2Size, DIArray[byI],&pFirstTD2Size,&byDISetsCnt,&wDIInc )||
							GetRealDIandCnt(afn0DMonDI2Size, DIArray[byI],&pFirstTD2Size,&byDISetsCnt ,&wDIInc)||
							GetRealDIandCnt(afn0DCurvDI2Size, DIArray[byI],&pFirstTD2Size,&byDISetsCnt ,&wDIInc))))
						{//将数据在所有0C附录里都查询一遍
							loopInfo.at = AT_AFN_12;
							loopInfo.wCurFrameSelfCnt = wPn*byDICnt;
							loopInfo.wNextFrameSelfCnt = (wMPCnt - wPn)*byDICnt;
							loopInfo.dwNeedArrySize = dwNeedSize;
							loopInfo.pDTFiled = pDTFiled;
							loopInfo.wMPCnt = 1;
							loopInfo.pFirstDI2Size = pFirstTD2Size;
							loopInfo.tmpDI = DIArray[byI];
							loopInfo.pnArray = &pnArray[wPn];
							loopInfo.byDISetsCnt = byDISetsCnt;
							loopInfo.dwTaskNo = tmpDUId.dwDI;
							loopInfo.combinType = PNONLY;
							if(!LoopGetDataByTime(pAfnBaseDwn,pShBaseUp,&loopInfo))
							{
								continue;
							}
						}
						else
						{
							return FALSE;
						}
					}
				}
			}
		}
	}
	else
	{//当前任务未被启用
		return FALSE; 
	}
	if (NoData(pShBaseUp))
	{
		return FALSE;
	}
	return TRUE;
}
#endif
