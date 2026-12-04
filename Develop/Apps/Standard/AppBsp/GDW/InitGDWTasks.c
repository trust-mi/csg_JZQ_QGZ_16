///////////////////////////////////////////////////////////////
//	文 件 名 :InitTasks.c
//	文件功能 :负控任务配置
//	作    者 : jjy
//	创建时间 : 2007年11月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

#if(MD_GB2008)
TFKTask gFKTask[MAX_FKTASK_NUM];

/**************************************************************
 *	函 数 名 : GBTaskInfoRead
 *	函数功能 : 国标任务配置读
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月13日
 *	返 回 值 : BOOL
 *	参数说明 : HPARA hAR,
//				HPARA hPara,
//				HPARA hDH
**************************************************************/
BOOL GBTaskInfoRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TFKTask *pCfg=gFKTask;
int i,j;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 413)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_FKTASK_NUM);i++,pCfg++)
	{
		pCfg->byTaskNo		= AR_RB(hAR);
		pCfg->byType		= AR_RB(hAR);
		pCfg->byFlag_Ctrl	= AR_RB(hAR);
		
		pCfg->Cfg.BaseTime.wYear= AR_RW(hAR);
		pCfg->Cfg.BaseTime.Mon	= AR_RB(hAR);
		pCfg->Cfg.BaseTime.Day	= AR_RB(hAR);
		pCfg->Cfg.BaseTime.Hour	= AR_RB(hAR);
		pCfg->Cfg.BaseTime.Min	= AR_RB(hAR);
		pCfg->Cfg.Interval_Up.byTime	= AR_RB(hAR);
		pCfg->Cfg.Interval_Up.byUnit	= AR_RB(hAR);

		pCfg->Cfg.byFre_Up	= AR_RB(hAR);
		pCfg->Cfg.byDataNum	= AR_RB(hAR);
		for(j=0;j<100;j++)
		{
			if(j<MAX_GBTASK_DINUM)
			{
				pCfg->Cfg.Cfg2[j].wDA	= AR_RW(hAR);
				pCfg->Cfg.Cfg2[j].wDT	= AR_RW(hAR);
			}
			else
				AR_Skip(hAR,4);
		}
	}
	return TRUE;
}

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return GBTaskInfoRead(hAR,hPara,hDH);		//一类任务
	}
	return TRUE;
}

void InitTaskCfgs(void)
{
TParaRead PR;
TFKTask *pCfg=gFKTask;

	memset(pCfg,0,sizeof(TFKTask)*MAX_FKTASK_NUM);
	//初始化任务配置参数
	PR.ipszFileName = "TASKCFGS.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
}

static BOOL GBTaskInfoWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TFKTask *pCfg=gFKTask;
int i,j;

	AR_WW(hAR,413);
	for(i=0;i<MAX_FKTASK_NUM;i++,pCfg++)
	{
		AR_WB(hAR,pCfg->byTaskNo);
		AR_WB(hAR,pCfg->byType);
		AR_WB(hAR,pCfg->byFlag_Ctrl);
		AR_WW(hAR,pCfg->Cfg.BaseTime.wYear);
		AR_WB(hAR,pCfg->Cfg.BaseTime.Mon);
		AR_WB(hAR,pCfg->Cfg.BaseTime.Day);
		AR_WB(hAR,pCfg->Cfg.BaseTime.Hour);
		AR_WB(hAR,pCfg->Cfg.BaseTime.Min);
		AR_WB(hAR,pCfg->Cfg.Interval_Up.byTime);
		AR_WB(hAR,pCfg->Cfg.Interval_Up.byUnit);
		AR_WB(hAR,pCfg->Cfg.byFre_Up);
		AR_WB(hAR,pCfg->Cfg.byDataNum);
		for(j=0;j<100;j++)
		{
			AR_WW(hAR,pCfg->Cfg.Cfg2[j].wDA);
			AR_WW(hAR,pCfg->Cfg.Cfg2[j].wDT);
		}
	}
	return TRUE;
}

static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return GBTaskInfoWrite(hAR,hPara,hDH); 
	}
	return TRUE;

}

static BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: 
		pDH->wNum		= MAX_FKTASK_NUM;
		return TRUE;
	default:
		pDH->wNum = 0;
		return TRUE;
	}
}

void WriteGDWTaskCfgs(void)
{
TParaWrite PW;
	
	PW.ipszFileName = "/PARA/TASKCFGS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	PW.ipszFileName = "/PARABAK/TASKCFGS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}

/**************************************************************
 *	函 数 名 : task_ReadStatus
 *	函数功能 : 读任务工作状态(启动/停止)
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月24日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byTaskNo,
//				BYTE byType,
//				BYTE *pFlagBuf//1--启动、0停止
**************************************************************/
BOOL task_ReadStatus(BYTE byTaskNo,BYTE byType,BYTE *pFlagBuf)
{
TFKTask *pTask=gFKTask;
BYTE byNo;

	*pFlagBuf	= 0;
	if(byTaskNo == 0)
		return FALSE;
	for(byNo=1;byNo<=MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if((pTask->byTaskNo == byTaskNo)&&(pTask->byType == byType))
		{
			if(pTask->byFlag_Ctrl == 0x55)
				*pFlagBuf	= 1;
			return TRUE;
		}
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : task_Add
 *	函数功能 : 向系统中添加一个任务
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月13日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byTaskNo,
//				BYTE byType,
//				TTkGBCfg *pCfg
**************************************************************/
BOOL task_Add(BYTE byTaskNo,BYTE byType,TTkGBCfg *pCfg)
{
TFKTask *pTask=gFKTask;
BYTE byNo,byStop=1;

	if((byTaskNo > MAX_FKTASK_NUM)||(byTaskNo == 0))
		return FALSE;
	for(byNo=1;byNo<=MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if(( pTask->byTaskNo == byTaskNo) && (pTask->byType == byType ) )
		{//清空
			pTask->byTaskNo	= 0;
			byStop			= 0;
		}	
	}
	pTask	= gFKTask;
	for(byNo=1;byNo<=MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if(pTask->byTaskNo == 0 )
		{//空闲，或相同修改
			if(byStop)
				pTask->byFlag_Ctrl = 0xAA;			
			pTask->byTaskNo = byTaskNo;
			pTask->byType	= byType;
			memcpy(&pTask->Cfg,pCfg,sizeof(TTkGBCfg));
			FreshPara(FLAG_TASK);
			return TRUE;
		}	
	}
	return FALSE;
}

BOOL task_ReadCfg(BYTE byTaskNo,BYTE *pbyType,TTkGBCfg *pCfg)
{
TFKTask *pTask=gFKTask;
BYTE byNo;

	if((byTaskNo > MAX_FKTASK_NUM)||(byTaskNo == 0))
		return FALSE;

	for(byNo=1;byNo<=MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if((pTask->byTaskNo == byTaskNo)&&(pTask->byType == (*pbyType)))
		{//找到任务
			*pbyType = pTask->byType;
			memcpy(pCfg,&pTask->Cfg,sizeof(TTkGBCfg));
			return TRUE;
		}	
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : task_Start
 *	函数功能 : 启动任务
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月13日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byTaskNo,BYTE byType
**************************************************************/
BOOL task_Start(BYTE byTaskNo,BYTE byType)
{
TFKTask *pTask=gFKTask;
BYTE byNo;
TTkGBCfg GBCfg;

	if(byTaskNo == 0)
		return FALSE;
	
	for(byNo=0;byNo<=MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if((pTask->byTaskNo == byTaskNo)&&(pTask->byType == byType))
		{//空闲
			pTask->byFlag_Ctrl = 0x55;
			FreshPara(FLAG_TASK);
			return TRUE;
		}	
	}
	//不存在，加一个空任务
	memset(&GBCfg,0,sizeof(TTkGBCfg));
	task_Add(byTaskNo,byType,&GBCfg);
	return FALSE;
}

BOOL task_Stop(BYTE byTaskNo,BYTE byType)
{
TFKTask *pTask=gFKTask;
BYTE byNo;

	for(byNo=1;byNo<=MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if((pTask->byTaskNo == byTaskNo)&&(pTask->byType == byType))
		{//空闲
			pTask->byFlag_Ctrl = 0xAA;
			FreshPara(FLAG_TASK);
			return TRUE;
		}	
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : task_GetNum
 *	函数功能 : 指定类型任务个数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月13日
 *	返 回 值 : BYTE
 *	参数说明 : BYTE byType
**************************************************************/
BYTE task_GetNum(BYTE byType)
{
TFKTask *pTask=gFKTask;
BYTE byNum=0;
int i;

	for(i=0;i<MAX_FKTASK_NUM;i++,pTask++)
	{
		if((pTask->byType == byType)&&pTask->byTaskNo)
			byNum++;
	}
	return byNum;
}

BOOL task_IsValid(BYTE byType, BYTE byTaskNo)
{
TFKTask *pTask=gFKTask;
BYTE byNo;

	for(byNo=0;byNo<MAX_FKTASK_NUM;byNo++,pTask++)
	{
		if((pTask->byTaskNo == byTaskNo)&&(pTask->byType == byType))
			return TRUE;
	}
	return FALSE;
}
#endif
