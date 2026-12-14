///////////////////////////////////////////////////////////////
//	文 件 名 :InitCSGTasks.c
//	文件功能 :南网任务配置
//	作    者 : jiangjy
//	创建时间 : 2015年3月31日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if MD_CSG2015
TCSGTaskCtrl gCSGTaskCtrl;
extern BOOL InitCSGTaskData(void);

static BOOL GTaskCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TCSGGTaskCfg *pCfg=gCSGTaskCtrl.GCfg;
int i,j;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 620)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_FKTASK_NUM);i++,pCfg++)
	{		
		pCfg->byValid		= AR_RB(hAR);				//有效标识
		pCfg->byTaskNo		= AR_RB(hAR);				//任务号
		pCfg->dwUpBaseTime	= AR_RDW(hAR);				//上报基准时间
		pCfg->wUpInterval	= AR_RW(hAR);				//上报间隔(高字节单位0~3 低字节时间间隔)				
		pCfg->byUpAttr		= AR_RB(hAR);				//上报属性
		pCfg->dwCjBaseTime	= AR_RDW(hAR);				//采集基准时间
		pCfg->wCjInterval	= AR_RW(hAR);				//上报间隔(高字节单位0~3 低字节时间间隔)				
		pCfg->byFre_Up		= AR_RB(hAR);				//数据抽取频率
		pCfg->wExeTimes		= AR_RW(hAR);				//任务执行次数
		pCfg->byDANum		= AR_RB(hAR);				//信息点组数
		pCfg->byDINum		= AR_RB(hAR);				//DI个数
		for(j=0;j<100;j++)
		{
			pCfg->awDA[j]	= AR_RW(hAR);				//信息点组
			pCfg->adwDI[j]	= AR_RDW(hAR);				//DI点组
		}
	}
	return TRUE;
}

static BOOL FwdTaskCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TCSGFwdTaskCfg *pCfg=gCSGTaskCtrl.FwCfg;
int i;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 125)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_FKTASK_NUM);i++,pCfg++)
	{
		pCfg->byValid		= AR_RB(hAR);			//有效标识
		pCfg->byTaskNo		= AR_RB(hAR);			//任务号
		pCfg->dwUpBaseTime	= AR_RDW(hAR);			//上报基准时间
		pCfg->wUpInterval	= AR_RW(hAR);			//上报间隔(高字节单位0~3 低字节时间间隔)				
		pCfg->byUpAttr		= AR_RB(hAR);			//上报属性
		pCfg->dwCjBaseTime	= AR_RDW(hAR);			//采集基准时间
		pCfg->wCjInterval	= AR_RW(hAR);			//上报间隔(高字节单位0~3 低字节时间间隔)				
		pCfg->byFre_Up		= AR_RB(hAR);			//数据抽取频率
		pCfg->wExeTimes		= AR_RW(hAR);			//任务执行次数

		pCfg->byPortNo		= AR_RB(hAR);			//端口号
		pCfg->byBaud		= AR_RB(hAR);			//端口波特率
		pCfg->byChkMode		= AR_RB(hAR);			//校验方式
		pCfg->byCharSize	= AR_RB(hAR);			//字符大小
		pCfg->byStopBits	= AR_RB(hAR);
		pCfg->byTimeOut		= AR_RB(hAR);			//超时时间（秒）
		pCfg->byLen			= AR_RB(hAR);
		AR_Read(hAR,pCfg->FwdData,100);				//中继数据
	}
	return TRUE;
}

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return GTaskCfgRead(hAR,hPara,hDH);	//普通任务
	case 2: return FwdTaskCfgRead(hAR,hPara,hDH);	//中继任务
	}
	return TRUE;
}

void InitCSGTaskCfgs(void)
{
TParaRead PR;

	memset(&gCSGTaskCtrl,0,sizeof(TCSGTaskCtrl));
	//初始化任务配置参数
	PR.ipszFileName = "CSGTASKS.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
	//初始化任务数据
	InitCSGTaskData();
}

static BOOL GTaskCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TCSGGTaskCfg *pCfg=gCSGTaskCtrl.GCfg;
int i,j;

	AR_WW(hAR,620);
	for(i=0;(i<MAX_FKTASK_NUM);i++,pCfg++)
	{		
		AR_WB(hAR,pCfg->byValid);						//有效标识
		AR_WB(hAR,pCfg->byTaskNo);						//任务号
		AR_WDW(hAR,pCfg->dwUpBaseTime);					//上报基准时间
		AR_WW(hAR,pCfg->wUpInterval);					//上报间隔(高字节单位0~3 低字节时间间隔)				
		AR_WB(hAR,pCfg->byUpAttr);						//上报属性
		AR_WDW(hAR,pCfg->dwCjBaseTime);					//采集基准时间
		AR_WW(hAR,pCfg->wCjInterval);					//上报间隔(高字节单位0~3 低字节时间间隔)				
		AR_WB(hAR,pCfg->byFre_Up);						//数据抽取频率
		AR_WW(hAR,pCfg->wExeTimes);						//任务执行次数
		AR_WB(hAR,pCfg->byDANum);						//信息点组数
		AR_WB(hAR,pCfg->byDINum);						//DI个数
		for(j=0;j<100;j++)
		{
			AR_WW(hAR,pCfg->awDA[j]);					//信息点组
			AR_WDW(hAR,pCfg->adwDI[j]);					//DI点组
		}
	}
	return TRUE;
}

BOOL FwdTaskCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
int i;
TCSGFwdTaskCfg *pCfg=gCSGTaskCtrl.FwCfg;

	AR_WW(hAR,125);
	for(i=0;(i<MAX_FKTASK_NUM);i++,pCfg++)
	{
		AR_WB(hAR,pCfg->byValid);						//有效标识
		AR_WB(hAR,pCfg->byTaskNo);						//任务号
		AR_WDW(hAR,pCfg->dwUpBaseTime);					//上报基准时间
		AR_WW(hAR,pCfg->wUpInterval);					//上报间隔(高字节单位0~3 低字节时间间隔)				
		AR_WB(hAR,pCfg->byUpAttr);						//上报属性
		AR_WDW(hAR,pCfg->dwCjBaseTime);					//采集基准时间
		AR_WW(hAR,pCfg->wCjInterval);					//上报间隔(高字节单位0~3 低字节时间间隔)				
		AR_WB(hAR,pCfg->byFre_Up);						//数据抽取频率
		AR_WW(hAR,pCfg->wExeTimes);						//任务执行次数

		AR_WB(hAR,pCfg->byPortNo);						//端口号
		AR_WB(hAR,pCfg->byBaud);						//端口波特率
		AR_WB(hAR,pCfg->byChkMode);						//校验方式
		AR_WB(hAR,pCfg->byCharSize);					//字符大小
		AR_WB(hAR,pCfg->byStopBits);
		AR_WB(hAR,pCfg->byTimeOut);						//超时时间（秒）
		AR_WB(hAR,pCfg->byLen);
		AR_Write(hAR,pCfg->FwdData,100);				//中继数据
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
	case 2: 
		pDH->wNum		= MAX_FKTASK_NUM;
		return TRUE;
	default:
		pDH->wNum = 0;
		return TRUE;
	}
}

static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return GTaskCfgWrite(hAR,hPara,hDH); 
	case 2: return FwdTaskCfgWrite(hAR,hPara,hDH); 
	}
	return TRUE;

}

void WriteCSGTaskCfgs(void)
{
TParaWrite PW;
	
	PW.ipszFileName = "/PARA/CSGTASKS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	PW.ipszFileName = "/PARABAK/CSGTASKS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}

BYTE sys_CSGGetGTaskNum(void)
{//获得普通任务个数
TCSGGTaskCfg *pCfg=gCSGTaskCtrl.GCfg;
BYTE byI,byNum=0;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pCfg[byI].byValid)
			byNum++;
	}
	return byNum;
}

BYTE sys_CSGGetFwdTaskNum(void)
{//获得中继任务个数
TCSGFwdTaskCfg *pCfg=gCSGTaskCtrl.FwCfg;
BYTE byI,byNum=0;

	for(byI=0;byI<MAX_FKTASK_NUM;byI++)
	{
		if(pCfg[byI].byValid)
			byNum++;
	}
	return byNum;
}

void InitTask_GZ(void)
{
//	const BYTE Task149[] = {0x00,0x00,0x04,0x01,0x01,0x20,0x02,0x01,0x00,0x00,0x00,0x01,0x01,0x20,0x02,0x01,0x01,0x00,0x00,0x01,0xFF,0xFF,0x01,0x00,0x60,0x00,0xE1};
// 	const BYTE Task151[] = {0x00,0x00,0x05,0x01,0x01,0x20,0x02,0x01,0x00,0x00,0x00,0x01,0x01,0x20,0x02,0x01,0x01,0x00,0x00,0x01,0xFF,0xFF,0x02,0x34,0x00,0x80,0xE1,0x35,0x00,0x80,0xE1};
	const BYTE Task171[] = {0x01,0x59,0x00,0x01,0x01,0x20,0x01,0x01,0x00,0x01,0x00,0x01,0x01,0x20,0x01,0x01,0x01,0x00,0x00,0x01,0xFF,0xFF,0x02,0xFF,0x01,0x10,0x06,0xFF,0x02,0x10,0x06};
	const BYTE Task172[] = {0x01,0x59,0x00,0x01,0x01,0x20,0x01,0x01,0x00,0x01,0x00,0x01,0x01,0x20,0x01,0x01,0x01,0x00,0x00,0x01,0xFF,0xFF,0x03,0xFF,0x03,0x10,0x06,0xFF,0x04,0x10,0x06,0xFF,0x05,0x10,0x06};
	const BYTE Task173[] = {0x01,0x59,0x00,0x01,0x01,0x20,0x01,0x01,0x00,0x01,0x00,0x01,0x01,0x20,0x01,0x01,0x01,0x00,0x00,0x01,0xFF,0xFF,0x02,0xFF,0x06,0x10,0x06,0xFF,0x07,0x10,0x06};
//	const BYTE Task175[] = {0x01,0x30,0x01,0x01,0x01,0x20,0x02,0x01,0x00,0x00,0x00,0x01,0x01,0x20,0x02,0x01,0x01,0x00,0x00,0x01,0xFF,0xFF,0x01,0xFF,0x04,0x80,0xE0};
//	const BYTE Task180[] = {0x01,0x15,0x00,0x01,0x01,0x20,0x00,0x0F,0x02,0x05,0x00,0x01,0x01,0x20,0x00,0x0F,0x01,0x00,0x00,0x01,0x02,0x01,0x02,0xFF,0x01,0x10,0x06,0xFF,0x02,0x10,0x06};
//	const BYTE Task181[] = {0x01,0x15,0x00,0x01,0x01,0x20,0x00,0x0F,0x02,0x05,0x00,0x01,0x01,0x20,0x00,0x0F,0x01,0x00,0x00,0x01,0x02,0x01,0x03,0xFF,0x03,0x10,0x06,0xFF,0x04,0x10,0x06,0xFF,0x05,0x10,0x06};
//	const BYTE Task182[] = {0x01,0x15,0x00,0x01,0x01,0x20,0x00,0x0F,0x02,0x05,0x00,0x01,0x01,0x20,0x00,0x0F,0x01,0x00,0x00,0x01,0x02,0x01,0x02,0xFF,0x06,0x10,0x06,0xFF,0x07,0x10,0x06};

//	SetTaskInfo(0xE0000395,(void *)Task149);
// 	SetTaskInfo(0xE0000397,(void *)Task151);
	SetTaskInfo(0xE00003AB,(void *)Task171);
	SetTaskInfo(0xE00003AC,(void *)Task172);
	SetTaskInfo(0xE00003AD,(void *)Task173);
//	SetTaskInfo(0xE00003AF,(void *)Task175);
//	SetTaskInfo(0xE00003B4,(void *)Task180);
//	SetTaskInfo(0xE00003B5,(void *)Task181);
//	SetTaskInfo(0xE00003B6,(void *)Task182);
}
void InitCSGTaskPara(void)
{//初始化任务参数
	memset(&gCSGTaskCtrl,0,sizeof(TCSGTaskCtrl));
	WriteCSGTaskCfgs();
#if (MUSER == MAR_GUI_ZHOU)
	InitTask_GZ();
#endif
}
#endif
