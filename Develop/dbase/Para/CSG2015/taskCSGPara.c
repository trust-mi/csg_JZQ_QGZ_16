///////////////////////////////////////////////////////////////
//	文 件 名 :taskCSGPara.c
//	文件功能 :南网任务参数配置
//	作    者 : jiangjy
//	创建时间 : 2015年5月7日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern TCSGTaskCtrl gCSGTaskCtrl;

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgGTask
//	函数功能 : 配置普通任务
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月7日
//	返 回 值 : BOOL
//	参数说明 : BYTE byTaskNo,
//				TCSGGTaskCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgGTask(BYTE byTaskNo,TCSGGTaskCfg *pCfg)
{
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pGCfg[byI].byTaskNo == byTaskNo)
		{
			memcpy(&pGCfg[byI],pCfg,sizeof(TCSGGTaskCfg));
			pGCfg[byI].byTaskNo	= byTaskNo;
			FreshPara(FLAG_TASK_CSG);
			return TRUE;
		}		
	}	
	//从来没有配置过的
	if((BYTE)(byTaskNo-1) < MAX_FKTASK_NUM)
	{
		if((pGCfg[byTaskNo-1].byTaskNo == 0)
			||(pGCfg[byTaskNo-1].byTaskNo == 0xFF))
		{
			memcpy(&pGCfg[byTaskNo-1],pCfg,sizeof(TCSGGTaskCfg));
			pGCfg[byTaskNo-1].byTaskNo	= byTaskNo;
			FreshPara(FLAG_TASK_CSG);
			return TRUE;
		}		
	}
	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if((pGCfg[byI].byTaskNo == 0)
			||(pGCfg[byI].byTaskNo == 0xFF))
		{
			memcpy(&pGCfg[byI],pCfg,sizeof(TCSGGTaskCfg));
			pGCfg[byI].byTaskNo	= byTaskNo;
			FreshPara(FLAG_TASK_CSG);
			return TRUE;
		}		
	}
	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pGCfg[byI].byValid == 0)
		{
			memcpy(&pGCfg[byI],pCfg,sizeof(TCSGGTaskCfg));
			FreshPara(FLAG_TASK_CSG);
			pGCfg[byI].byTaskNo	= byTaskNo;
			return TRUE;
		}		
	}
	return FALSE;
}

BOOL sys_CSGGetGTaskCfg(BYTE byTaskNo,TCSGGTaskCfg *pCfg)
{
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pGCfg[byI].byTaskNo == byTaskNo)
		{
			memcpy(pCfg,&pGCfg[byI],sizeof(TCSGGTaskCfg));
			return TRUE;
		}		
	}	
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgFwdTask
//	函数功能 : 配置南网中继任务
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月7日
//	返 回 值 : BOOL
//	参数说明 : BYTE byTaskNo,
//				TCSGFwdTaskCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgFwdTask(BYTE byTaskNo,TCSGFwdTaskCfg *pCfg)
{
TCSGFwdTaskCfg *pFwdCfg=gCSGTaskCtrl.FwCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pFwdCfg[byI].byTaskNo == byTaskNo)
		{
			memcpy(&pFwdCfg[byI],pCfg,sizeof(TCSGFwdTaskCfg));
			pFwdCfg[byI].byTaskNo	= byTaskNo;
			FreshPara(FLAG_TASK_CSG);
			return TRUE;
		}		
	}	
	//从来没有配置过的
	if((BYTE)(byTaskNo-1) < MAX_FKTASK_NUM)
	{
		if((pFwdCfg[byTaskNo-1].byTaskNo == 0)
			||(pFwdCfg[byTaskNo-1].byTaskNo == 0xFF))
		{
			memcpy(&pFwdCfg[byTaskNo-1],pCfg,sizeof(TCSGFwdTaskCfg));
			pFwdCfg[byTaskNo-1].byTaskNo	= byTaskNo;
			FreshPara(FLAG_TASK_CSG);
			return TRUE;
		}		
	}
	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if((pFwdCfg[byI].byTaskNo == 0)
			||(pFwdCfg[byI].byTaskNo == 0xFF))
		{
			memcpy(&pFwdCfg[byI],pCfg,sizeof(TCSGFwdTaskCfg));
			pFwdCfg[byI].byTaskNo	= byTaskNo;
			FreshPara(FLAG_TASK_CSG);
			return TRUE;
		}		
	}
	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pFwdCfg[byI].byValid == 0)
		{
			memcpy(&pFwdCfg[byI],pCfg,sizeof(TCSGFwdTaskCfg));
			FreshPara(FLAG_TASK_CSG);
			pFwdCfg[byI].byTaskNo	= byTaskNo;
			return TRUE;
		}		
	}
	return FALSE;
}

BOOL sys_CSGGetFwdTaskCfg(BYTE byTaskNo,TCSGFwdTaskCfg *pCfg)
{
TCSGFwdTaskCfg *pFCfg=gCSGTaskCtrl.FwCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pFCfg[byI].byTaskNo == byTaskNo)
		{
			memcpy(pCfg,&pFCfg[byI],sizeof(TCSGFwdTaskCfg));
			return TRUE;
		}		
	}	
	return FALSE;
}

static BOOL IsUpTime(BYTE  byUpUnit,BYTE byUpGap,BYTE byTaskId,DWORD dwUpBaseMin,BYTE tpType)
{
TTime Time,Time2;
DWORD dwTime=Var.dwRunTime,dwOldUpTime;
DWORD dwTime2;
WORD wInterval;

   	taskCSGReadUpTime(byTaskId,tpType,&dwOldUpTime);
	if ((0 == dwOldUpTime)//未初始化
		||(dwOldUpTime > dwTime))//上报时间大于当前时间
	{//初始化时上次上报基准时间
		if(byUpUnit == 3)
		{//月采集
			Min2Time(dwOldUpTime,&Time);
			Min2Time(dwTime,&Time2);
			if(dwUpBaseMin < dwTime)
			{				
				Time.wYear	= Time2.wYear;
				Time.Mon	= Time2.Mon;
				if((Time.Day*1440+Time.Hour*60+Time.Min) >= (Time2.Day*1440+Time2.Hour*60+Time2.Min))
				{
					Time.Mon--;
					if(Time.Mon == 0)
					{
						Time.Mon	= 12;
						Time.wYear--;
					}	
				}
			}
			else
			{	
				Time.Mon--;
				if(Time.Mon == 0)
				{
					Time.Mon	= 12;
					Time.wYear--;
				}				
			}	
			dwOldUpTime	= Time2Min(&Time);				
		}
		else if(byUpUnit == 2)
		{//日采集
			wInterval	= 1440;
			if(dwUpBaseMin < dwTime)
				dwOldUpTime	= ((dwTime/1440)*1440)-1440+dwUpBaseMin%1440;
			else
				dwOldUpTime	= dwUpBaseMin-1440;
		}	
		else 
		{//小时、分钟采集
			if(byUpUnit)
				wInterval	= byUpGap*60;
			if(wInterval == 0)
				wInterval	= 15;
			if(dwUpBaseMin < dwTime)
				dwOldUpTime	= ((dwTime/wInterval)*wInterval)-wInterval+dwUpBaseMin%wInterval;
			else
				dwOldUpTime	= dwUpBaseMin-wInterval;
		}
		taskCSGWriteUpTime(byTaskId,tpType,dwOldUpTime);
		return TRUE;
	}
	//小于采集基准时间，不采
	if(dwTime < dwUpBaseMin)
		return FALSE;
	if(byUpUnit == 3)
	{//月采集
		Min2Time(dwOldUpTime,&Time2);
		Min2Time(dwTime,&Time);
		if((Time2.Mon != Time.Mon)
			&&((Time.Day*1440+Time.Hour*60+Time.Min) >= (Time2.Day*1440+Time2.Hour*60+Time2.Min)))
		{
			//.taskCSGFwd(dwTime,byNo);
			//开始采集
			Time2.wYear	= Time.wYear;
			Time2.Mon	= Time.Mon;
			dwOldUpTime	= Time2Min(&Time2);
		}
	}
	else if(byUpUnit == 2)
	{
		wInterval	= 1440;
		dwTime2		= (dwTime-dwOldUpTime);
		if(dwTime2 >= wInterval)
		{			
			//.taskCSGFwd(dwTime,byNo);
			//中继采集
			dwOldUpTime	= ((dwTime/1440)*1440)+dwUpBaseMin%1440;
		}
	}	
	else //1 0 时分
	{
		if(byUpUnit)
			wInterval	= byUpGap*60;
		if(wInterval == 0)
			wInterval	= 15;
		dwTime2		= (dwTime-dwOldUpTime);
		if(dwTime2 >= wInterval)
		{
		//.	taskCSGFwd(dwTime,byNo);
			//中继采集
			dwOldUpTime	= ((dwTime/wInterval)*wInterval)+dwUpBaseMin%wInterval;
		}		
	}
	return FALSE;
}

BOOL IsGTaskUpTime(BYTE *CurTaskId)
{
DWORD dwBaseRTime;
BYTE  byUpUnit;						//上报时间单位
BYTE  byUpGap;						//上报的间隔
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++,pGCfg++)
	{
		if(pGCfg->byValid)
		{
			dwBaseRTime	= pGCfg->dwUpBaseTime;
			byUpUnit	= (pGCfg->wUpInterval >> 8)&0xff;
			byUpGap		= (pGCfg->wUpInterval & 0xff);
			if(byUpGap == 0)
				continue;
			*CurTaskId	= pGCfg->byTaskNo;
			if(IsUpTime(byUpUnit,byUpGap,*CurTaskId,dwBaseRTime,0))
			{
				return TRUE;
			}
		}
	}	
	return FALSE;
}

TCSGFwdTaskCfg *pGetCSGFwdTaskCfg(BYTE byNo)
{
TCSGFwdTaskCfg *pFCfg=gCSGTaskCtrl.FwCfg;

	return &pFCfg[byNo];	
}

BOOL sys_CSGGTask2No(BYTE byTaskNo,BYTE *pbyNo)
{//任务号到序号
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pGCfg[byI].byTaskNo == byTaskNo)
		{
			*pbyNo	= byI;
			return TRUE;
		}
	}
	*pbyNo	= 0xFF;
	return FALSE;
}

TCSGGTaskCfg *pGetCSGGTaskCfg(BYTE byNo)
{
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;

	return &pGCfg[byNo];	
}

BOOL sys_CSGNo2GTask(BYTE byNo,BYTE *pbyTaskNo)
{//序号到任务号
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;

	if(pGCfg[byNo].byValid)
	{
		*pbyTaskNo	= pGCfg[byNo].byTaskNo;
		return TRUE;
	}
	*pbyTaskNo	= 0xFF;
	return FALSE;
}

BOOL sys_CSGFwdTask2No(BYTE byTaskNo,BYTE *pbyNo)
{//任务号到序号
TCSGFwdTaskCfg *pFwCfg=gCSGTaskCtrl.FwCfg;
BYTE byI;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pFwCfg[byI].byTaskNo == byTaskNo)
		{
			*pbyNo	= byI;
			return TRUE;
		}
	}
	*pbyNo	= 0xFF;
	return FALSE;
}

BOOL sys_CSGNo2FwdTask(BYTE byNo,BYTE *pbyTaskNo)
{//序号到任务号
TCSGFwdTaskCfg *pFwCfg=gCSGTaskCtrl.FwCfg;

	if(pFwCfg[byNo].byValid)
	{
		*pbyTaskNo	= pFwCfg[byNo].byTaskNo;
		return TRUE;
	}
	*pbyTaskNo	= 0xFF;
	return FALSE;
}
//有效的普通任务总数
BYTE sys_CSGGetValidGTaskCnt(void)
{
TCSGGTaskCfg *pGCfg=gCSGTaskCtrl.GCfg;
BYTE byI;
BYTE byRet = 0;

	for (byI = 0; byI < MAX_FKTASK_NUM; byI++)
	{
		if (pGCfg[byI].byValid)
		{
			byRet++;
		}
	}
	return byRet;
}
//有效的中继任务总数
BYTE sys_CSGGetValidFwdTaskCnt(void)
{
TCSGFwdTaskCfg *pFwCfg=gCSGTaskCtrl.FwCfg;
BYTE byI;
BYTE byRet = 0;

	for (byI = 0; byI < MAX_FKTASK_NUM; byI++)
	{
		if (pFwCfg[byI].byValid)
		{
			byRet++;
		}
	}
	return byRet;
}
#endif
