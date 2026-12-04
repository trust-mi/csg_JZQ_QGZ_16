///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2013TaskFunc.c
//	文件功能 :任务读取、上报等相关函数。
//	作    者 :YBJ
//	创建时间 :2015.5.6
//	项目名称 :
//	操作系统 :Linux
//	备    注 :
//	历史记录 :
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
extern BOOL sys_CSGCfgGTask(BYTE byTaskNo,TCSGGTaskCfg *pCfg);
extern BOOL sys_CSGGetGTaskCfg(BYTE byTaskNo,TCSGGTaskCfg *pCfg);
extern BOOL sys_CSGCfgFwdTask(BYTE byTaskNo,TCSGFwdTaskCfg *pCfg);
extern BOOL sys_CSGGetFwdTaskCfg(BYTE byTaskNo,TCSGFwdTaskCfg *pCfg);

extern BOOL sys_CSGGTask2No(BYTE byTaskNo,BYTE *pbyNo);
extern BOOL sys_CSGNo2GTask(BYTE byNo,BYTE *pbyTaskNo);
extern BOOL sys_CSGFwdTask2No(BYTE byTaskNo,BYTE *pbyNo);
extern BOOL sys_CSGNo2FwdTask(BYTE byNo,BYTE *pbyTaskNo);

extern void taskCSGWriteUpTime(BYTE byTaskNo,BYTE byType,DWORD dwTime);
extern void taskCSGReadUpTime(BYTE byTaskNo,BYTE byType,DWORD *pdwTime);

static BOOL IsUpTime(BYTE  byUpUnit,BYTE byUpGap,BYTE byTaskId,DWORD dwUpBaseMin,TASK_PARA_TYPE tpType)
{
	
TTime tmpTime,tUpBaseTime;
DWORD  dwInc;
DWORD dwMins;
DWORD dwSecs;	
DWORD  dwTimeDiff;					
DWORD curTimes = 0;

    GetTime(&tmpTime);
    dwMins = Time2Min(&tmpTime);
	if(dwUpBaseMin > dwMins)
	{//未到上报基准时间
		return FALSE;
	}
	dwSecs = Time2Sec(&tmpTime);
	taskCSGReadUpTime(byTaskId,(BYTE)(tpType-COMMTASK),&curTimes);
	if(byUpUnit == 3)
	{//月份按别的方法处理
//		Min2Time(dwUpBaseMin,&tUpBaseTime);
		Sec2Time(curTimes,&tUpBaseTime);
		dwTimeDiff = (tmpTime.Mon-tUpBaseTime.Mon);
		if((dwTimeDiff != 0||curTimes == 0)&&
			(dwTimeDiff%byUpGap == 0) )	
		{//如果当前时间差不等于0，且时间差等于上报间隔的整数倍
			if((tmpTime.Day*24*3600+tmpTime.Hour*3600+tmpTime.Min*60+tmpTime.Sec) > 
				(tUpBaseTime.Day*24*3600+tUpBaseTime.Hour*3600+tUpBaseTime.Min*60+tUpBaseTime.Sec))
				return TRUE;
		}
	}
	else
	{//分时天
		if(byUpUnit == 0)
		{
			dwInc = 60;
		}
		if(byUpUnit == 1)
		{
			dwInc = 3600;
		}
		if(byUpUnit == 2)
		{
			dwInc = (WORD)24*3600;
		}
		/*if (0 == curTimes)
		{//初始化时间记录
			curTimes = dwUpBaseMin*60;	
		}*/
		if(dwSecs < curTimes)
			return FALSE;

		if(	(DWORD)(dwSecs - curTimes) >= dwInc*byUpGap)								
		{//到上报时间
			return TRUE;
		}
	}
	return FALSE;
}
//根据当前任务参数规整时间
void CaliTimeByPara(DWORD *pLastSendT,BYTE byUpUnit,BYTE byPeriod)
{
DWORD dwCurSecs;
TTime CurTime;
DWORD dwInc = 0;
	
	GetTime(&CurTime);
	dwCurSecs = Time2Sec(&CurTime);

	switch(byUpUnit)
	{
	default:
	case 0:
		dwInc = byPeriod*60;
		break;
	case 1:
		dwInc = byPeriod*3600;
		break;
	case 2:
		dwInc = byPeriod*24*3600;
		break;
	case 3:
		{//月不用规整
			*pLastSendT = dwCurSecs;
			return;
		}
		break;
	}
	if((0 ==  *pLastSendT)
		||(dwCurSecs - *pLastSendT > AUTO_UP_DATA_POINT*dwInc))
	{//当前时间为空或者当前时间大于AUTO_UP_DATA_POINT(最多补报次数)
		*pLastSendT = dwCurSecs;
		return;
	}
	*pLastSendT += dwInc;
}

//根据时间密度来规整时间
BOOL AlignTimeByDDE(TTime * pTime,DWORD dwStartMins,DWORD dwEndMins,BYTE byDDE,AFN_TYPE at)
{
DWORD dwMins ; 
	
	switch(byDDE)
	{//开始默认向后规整
	case DDE_ONE_MIN:	
		{
			pTime->Sec = 0;
		}
		break;
	case DDE_FIVE_MIN:	
		{
			pTime->Sec = 0;
			pTime->Min = (pTime->Min/5)*5;							//最小查询时间.
		}
		break;
	default:
	case DDE_QUARTER:		
		{
			pTime->Sec = 0;
			pTime->Min = (pTime->Min/15)*15;							//最小查询时间.
		}					
		break;
	case DDE_THRTY_MIN:		
		{
			pTime->Sec = 0;
			pTime->Min = (pTime->Min/30)*30;							
		}
		break;
	case DDE_OHOUR:		
		{
			pTime->Sec = 0;
			pTime->Min = 0;
		}
		break;
	case DDE_ODAY:		
		{
			pTime->Sec = 0;
			pTime->Min = 0;
			pTime->Hour = 0;
		}
		break;
	case DDE_OMON:
		{
			pTime->Sec = 0;
			pTime->Min = 0;
			pTime->Hour = 0;
			pTime->Day = 1;
		}
		break;
	}
	dwMins = Time2Min(pTime);
	if(dwMins < dwStartMins)
	{//向前规整(不能小于开始时间)
		switch(byDDE)
		{
		case DDE_ONE_MIN:	
			{
				dwMins += 1;
			}
			break;
		case DDE_FIVE_MIN:
			{
				dwMins += 5;
			}
			break;
		default:
		case DDE_QUARTER:		

			{
				dwMins += 15;
			}					
			break;
		case DDE_THRTY_MIN:		
			{
				dwMins += 30;						
			}
			break;
		case DDE_OHOUR:		
			{
				dwMins += 60;
			}
			break;
		case DDE_ODAY:		
			{
				dwMins += 60*24;
			}
			break;
		case DDE_OMON:
			{
				pTime->Sec = 0;
				pTime->Hour = 0;
				pTime->Day = 1;
				pTime->Mon += 1;
				if(pTime->Mon > 12)
				{
					pTime->wYear += 1;
					pTime->Mon = 1;
				}
				dwMins = Time2Min(pTime);
			}
			break;
		}
		if (dwMins >= dwEndMins )
		{//规整失败(前闭后开)
			return FALSE;
		}
		Min2Time(dwMins,pTime);
	}
	return TRUE;
}

BOOL CurTaskIsUpTime(TCSG2015 *p,BYTE *CurTaskId,TASK_PARA_TYPE tpType)
{
TCSGGTaskCfg GTaskCfg;
TCSGFwdTaskCfg FwTaskCfg;
DWORD dwBaseRTime;
BYTE  byUpUnit;							//上报时间单位
BYTE  byUpGap;
BYTE byI;								//上报的间隔
	
	for (byI = p->byLastAskedTaskNo[(BYTE)(tpType - COMMTASK)]; byI <= CSG_MAX_TASK_NO; byI++)
	{
		if (tpType == COMMTASK)
		{
			if (sys_CSGGetGTaskCfg(byI,&GTaskCfg))
			{
				if(GTaskCfg.byValid)
				{
					dwBaseRTime = GTaskCfg.dwUpBaseTime;
					byUpUnit = (GTaskCfg.wUpInterval >> 8)&0xff;
					byUpGap = (GTaskCfg.wUpInterval & 0xff);
					if(byUpGap == 0)//上报间隔为0时，不上报
						continue;
					*CurTaskId = GTaskCfg.byTaskNo;
					if(IsUpTime(byUpUnit,byUpGap,*CurTaskId,dwBaseRTime,tpType))
					{
						return TRUE;
					}
				}
				else
				{
					continue;
				}
			}
		}
		else
		{
			if (sys_CSGGetFwdTaskCfg(byI,&FwTaskCfg))
			{
				if(FwTaskCfg.byValid)
				{
					dwBaseRTime = FwTaskCfg.dwUpBaseTime;
					byUpUnit = (FwTaskCfg.wUpInterval >> 8)&0xff;
					byUpGap = (FwTaskCfg.wUpInterval & 0xff);
					if(byUpGap == 0)
						continue;
					*CurTaskId = FwTaskCfg.byTaskNo;
					if(IsUpTime(byUpUnit,byUpGap,*CurTaskId,dwBaseRTime,tpType))
					{
						return TRUE;
					}
				}
				else
				{
					continue;
				}
			}
		}
	}
	p->byLastAskedTaskNo[(BYTE)(tpType - COMMTASK)] = 0;			//遍历到末尾都没有任务上报，所以从头开始
	return FALSE;
}

//任务参数获取
BOOL TaskInfoGet(DWORD dwDI,void* pPara ,TASK_PARA_TYPE tpType)
{
TCSGGTaskCfg GTaskCfg;
TCSGFwdTaskCfg FwTaskCfg;
TTask_Para	 taskPara;
BYTE		 byIndex = (BYTE)dwDI -1;
TTime		 tmpTime;
	
	if(tpType == COMMTASK)	
	{
		if(!sys_CSGGetGTaskCfg((BYTE)dwDI,&GTaskCfg))
		{
			return FALSE;
		}
	}
	else
	{
		if(!sys_CSGGetFwdTaskCfg((BYTE)dwDI,&FwTaskCfg))
		{
			return FALSE;
		}
	}
	switch(tpType)
	{
	case COMMTASK:
		taskPara.CommTaskPara.byIsValid = GTaskCfg.byValid;												//有效标志
		taskPara.CommTaskPara.bySamplePeriod = (BYTE)(GTaskCfg.wCjInterval&0xff);						//采集周期单位
		taskPara.CommTaskPara.bySamplePeriodUnit = (BYTE)((GTaskCfg.wCjInterval>>8)&0xff);				//采样周期
		taskPara.CommTaskPara.byUpPeriod = (BYTE)(GTaskCfg.wUpInterval&0xff);							//上报周期单位
		taskPara.CommTaskPara.byUpPeriodUnit = (BYTE)((GTaskCfg.wUpInterval>>8)&0xff);					//上报周期
		taskPara.CommTaskPara.bySampleRatio = (BYTE)((GTaskCfg.byFre_Up));							//采样率
		taskPara.CommTaskPara.byUpDataType = GTaskCfg.byUpAttr;											//上报属性
		Min2Time(GTaskCfg.dwCjBaseTime,&tmpTime);							
		CSG_DTToTimeYDMHm(&taskPara.CommTaskPara.sampleBaseTime,&tmpTime,TD21);							//采样基准时间
		Min2Time(GTaskCfg.dwUpBaseTime,&tmpTime);
		CSG_DTToTimeYDMHm(&taskPara.CommTaskPara.upBaseTime,&tmpTime,TD21);								//上报基准时间
		taskPara.CommTaskPara.wExeCnt = GTaskCfg.wExeTimes;												//执行次数
		//拷贝任务参数
		memcpy(pPara,&taskPara.CommTaskPara,sizeof(TCSG_CommTaskPara));
		break;
	case RELAYTASK:
		taskPara.RealyTaskPara.byIsValid = FwTaskCfg.byValid;									//有效标志
		taskPara.RealyTaskPara.bySamplePeriod = (BYTE)(FwTaskCfg.wCjInterval&0xff);				//采集周期单位
		taskPara.RealyTaskPara.bySamplePeriodUnit = (BYTE)((FwTaskCfg.wCjInterval>>8)&0xff);	//采样周期
		taskPara.RealyTaskPara.byUpPeriod = (BYTE)(FwTaskCfg.wUpInterval&0xff);					//上报周期单位
		taskPara.RealyTaskPara.byUpPeriodUnit = (BYTE)((FwTaskCfg.wUpInterval>>8)&0xff);		//上报周期
		taskPara.RealyTaskPara.bySampleRatio= (BYTE)((FwTaskCfg.byFre_Up));				//采样率
		taskPara.RealyTaskPara.byRelayType = FwTaskCfg.byUpAttr;								//上报属性
		Min2Time(FwTaskCfg.dwCjBaseTime,&tmpTime);							
		CSG_DTToTimeYDMHm(&taskPara.RealyTaskPara.sampleBaseTime,&tmpTime,TD21);				//采样基准时间
		Min2Time(FwTaskCfg.dwUpBaseTime,&tmpTime);
		CSG_DTToTimeYDMHm(&taskPara.RealyTaskPara.upBaseTime,&tmpTime,TD21);					//上报基准时间
		taskPara.RealyTaskPara.wExeCnt = FwTaskCfg.wExeTimes;									//执行次数
		
		taskPara.RealyTaskPara.byPortNum = FwTaskCfg.byPortNo -1 ;								//此处应当-1
		taskPara.RealyTaskPara.byBudNum = FwTaskCfg.byBaud;
		taskPara.RealyTaskPara.byCsType = FwTaskCfg.byChkMode;
		taskPara.RealyTaskPara.byStopBits = FwTaskCfg.byStopBits;
		taskPara.RealyTaskPara.byDataBits = FwTaskCfg.byCharSize;
		taskPara.RealyTaskPara.byRMessageLen = FwTaskCfg.byLen;
		taskPara.RealyTaskPara.byTimeout = FwTaskCfg.byTimeOut;
		//拷贝中继参数
		memcpy(pPara,&taskPara.RealyTaskPara,sizeof(TCSG_RelayTaskPara));
		break;
	default:
		break;
	}
	return TRUE;
}
//获取中继报文
BOOL GetRelayMessage(DWORD dwDI,void * message)
{
TCSGFwdTaskCfg FwTaskCfg;
	
	CHECKPTR(message,0);
	if (!sys_CSGGetFwdTaskCfg((BYTE)dwDI,&FwTaskCfg))
	{
		return FALSE;
	}
	memcpy(message,FwTaskCfg.FwdData,FwTaskCfg.byLen);
	return TRUE;
}
//获取信息点和数据标识
BOOL GetTaskDIPNByTaskID(DWORD dwTaskId,DWORD DIArray[],BYTE *pDICnt,WORD pnArray[],BYTE* pPnCnt)
{
TCSGGTaskCfg GTaskCfg;
WORD		 byJ,byIndex = 0;
DWORD dwTmp;
TMP	*pMP;
	
	if(!sys_CSGGetGTaskCfg((BYTE)dwTaskId,&GTaskCfg))
	{
		return FALSE;
	}
	for (byJ = 0; (byJ < GTaskCfg.byDANum)&&(byJ<32);byJ++)
	{//得到信息点
		TCSG_DATA_UNIT_ID *	pDataUnitID = (TCSG_DATA_UNIT_ID*)&GTaskCfg.awDA[byJ];
		pnArray[byJ]  = DA2Pn(pDataUnitID->byDA1,pDataUnitID->byDA2);					//转化成测量点号
		if((pDataUnitID->byDA1 == 0xFF) && (pDataUnitID->byDA2==0xFF))
		{//如果当前测量点为全部测量点，记录终端中所有测量点，并退出。
			for(dwTmp=MP_STARTNO;dwTmp<MAX_MP_NUM;dwTmp++)
			{
				pMP = pGetMP((WORD)(dwTmp));
				if((pMP == NULL) || (pMP->byValid == 0))
					continue;
				pnArray[byIndex++] = (WORD)dwTmp;
			}
			break;
		}
	}
	*pPnCnt =	(byIndex == 0)?byJ:byIndex;
	for (byJ = 0; (byJ < GTaskCfg.byDINum)&&(byJ<64);byJ++)//?64是参数组的最大
	{
		DIArray[byJ] = GTaskCfg.adwDI[byJ];
	}
	*pDICnt = (BYTE)byJ;
	return TRUE;
}
//设置任务参数
void SetTaskInfo(DWORD dwDI,void *para)
{
TASK_PARA_TYPE tpType;
TCSGGTaskCfg GTaskCfg;
TCSGFwdTaskCfg FwTaskCfg;
TTask_Para	*pTaskPara = (TTask_Para*)para;
BYTE byJ;
TTime tmpTime;
BYTE *pByte;

	CHECKPTR0(para);

	tpType = (TASK_PARA_TYPE)((dwDI>>8)&0xff);
	switch(tpType)
	{
	case COMMTASK:
		GTaskCfg.byValid = pTaskPara->CommTaskPara.byIsValid;							//有效标志
		GTaskCfg.byTaskNo = (BYTE)dwDI;
		GTaskCfg.wCjInterval = (pTaskPara->CommTaskPara.bySamplePeriod|
												(pTaskPara->CommTaskPara.bySamplePeriodUnit<<8));			//采样周期/单位
		GTaskCfg.wUpInterval = (pTaskPara->CommTaskPara.byUpPeriod|
												(pTaskPara->CommTaskPara.byUpPeriodUnit<<8));			//采样周期/单位
		GTaskCfg.byFre_Up = pTaskPara->CommTaskPara.bySampleRatio;				//采样率
		GTaskCfg.byUpAttr = pTaskPara->CommTaskPara.byUpDataType;								//上报属性
		CSG_DTToTimeYDMHm(&pTaskPara->CommTaskPara.sampleBaseTime,&tmpTime,TD12);	
		GTaskCfg.dwCjBaseTime = Time2Min(&tmpTime);							//采样基准时间
		CSG_DTToTimeYDMHm(&pTaskPara->CommTaskPara.upBaseTime,&tmpTime,TD12);	
		GTaskCfg.dwUpBaseTime = Time2Min(&tmpTime);							//采样基准时间									//上报基准时间
		GTaskCfg.wExeTimes = pTaskPara->CommTaskPara.wExeCnt;																					
		//信息点个数
		pByte = &pTaskPara->CommTaskPara.byContent;
		GTaskCfg.byDANum = pByte[0];
		for (byJ = 0; (byJ < pByte[0])&&(byJ<sizeof(GTaskCfg.awDA)/sizeof(WORD)); byJ++)
		{//各个信息点
			GTaskCfg.awDA[byJ] = MW(pByte[byJ*2+2],pByte[byJ*2+1]);
		}
		pByte	+= 2*byJ+1;
		//数据标识个数
		GTaskCfg.byDINum = pByte[0];		
		for (byJ = 0; (byJ < pByte[0])&&(byJ<sizeof(GTaskCfg.adwDI)/sizeof(DWORD)); byJ++)
		{//各个数据标识
			GTaskCfg.adwDI[byJ] = MDW(pByte[byJ*4+4],pByte[byJ*4+3],pByte[byJ*4+2],pByte[byJ*4+1]);
		}
		sys_CSGCfgGTask((BYTE)dwDI,&GTaskCfg);
		taskCSGWriteUpTime((BYTE)dwDI,0,GTaskCfg.dwUpBaseTime*60);
		break;
	case RELAYTASK:
		FwTaskCfg.byValid = pTaskPara->RealyTaskPara.byIsValid;						//有效标志
		FwTaskCfg.byTaskNo = (BYTE)dwDI;
		FwTaskCfg.wCjInterval = (pTaskPara->RealyTaskPara.bySamplePeriod|
												(pTaskPara->RealyTaskPara.bySamplePeriodUnit<<8));			//采样周期/单位
		FwTaskCfg.wUpInterval = (pTaskPara->RealyTaskPara.byUpPeriod|
												(pTaskPara->RealyTaskPara.byUpPeriodUnit<<8));			//采样周期/单位
		FwTaskCfg.byFre_Up = pTaskPara->RealyTaskPara.bySampleRatio;				//采样率
		FwTaskCfg.byUpAttr = pTaskPara->RealyTaskPara.byRelayType;								//上报属性
		CSG_DTToTimeYDMHm(&pTaskPara->RealyTaskPara.sampleBaseTime,&tmpTime,TD12);	
		FwTaskCfg.dwCjBaseTime = Time2Min(&tmpTime);							//采样基准时间
		CSG_DTToTimeYDMHm(&pTaskPara->RealyTaskPara.upBaseTime,&tmpTime,TD12);	
		FwTaskCfg.dwUpBaseTime = Time2Min(&tmpTime);							//采样基准时间									//上报基准时间
		FwTaskCfg.wExeTimes = pTaskPara->RealyTaskPara.wExeCnt;	
		
		FwTaskCfg.byPortNo = pTaskPara->RealyTaskPara.byPortNum+1;				//此处应当加1
		FwTaskCfg.byBaud = pTaskPara->RealyTaskPara.byBudNum;
		FwTaskCfg.byChkMode = pTaskPara->RealyTaskPara.byCsType;
		FwTaskCfg.byCharSize = pTaskPara->RealyTaskPara.byDataBits;
		FwTaskCfg.byStopBits = pTaskPara->RealyTaskPara.byStopBits;
		FwTaskCfg.byLen = pTaskPara->RealyTaskPara.byRMessageLen;
		FwTaskCfg.byTimeOut = pTaskPara->RealyTaskPara.byTimeout;
		//中继报文
		memcpy(FwTaskCfg.FwdData,
				&pTaskPara->RealyTaskPara.byContent,
				pTaskPara->RealyTaskPara.byRMessageLen);
		sys_CSGCfgFwdTask((BYTE)dwDI,&FwTaskCfg);
		taskCSGWriteUpTime((BYTE)dwDI,1,FwTaskCfg.dwUpBaseTime*60);
		break;
	default:
		break;
	}	
}
#endif