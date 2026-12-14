#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :mpReal.c
//	文件功能 :测量点实时数据
//	作    者 : 蒋剑跃
//	创建时间 : 2009年3月13日
//	项目名称 : 版本管理
//	操作系统 : 
//	备    注 : 
/*	历史记录 : 
zd  2015-10-08 修改终端上电初始化时，终端是否补存的判断条件，以及补存时从什么时候开始，初始化什么参数
				增加当日断相次数的采集存储及查询
YBJ 2015-10-08 增加潮流反向的判断
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include <stdlib.h>
TMPSData *gMPSData;
#define MAX_FILE_NAME 100    /*路径+文件名最大长度*/
const BYTE PMax[]={10,11,12,13,22,23,24,25};//对应MM表中的项目
const BYTE PMin[]={18,19,20,21,26,27,28,29};//对应MM表中的项目
const BYTE VipOtherTab[]={
	0,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0xFF,0xFF,1,2,3,4,5,6,
	7,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0xFF,0xFF,0xFF,0xFF,0xFF,10,11,12};

const BYTE SigOtherTab[]={
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0xFF,0xFF,1,2,3,4,5,6,
	7,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0xFF,0xFF,0xFF,0xFF,0xFF,8,9,10};
extern void mpSaveDayDataEx(DWORD dwTimeNew,BYTE byPortNo);
extern void mpSaveVipDayDataEx(DWORD dwTimeNew,BYTE byPortNo);
extern void mpSaveSingDataEx(DWORD dwTimeNew,BYTE byPortNo);
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
extern  void mpMeasureDifferJuger(void);
#endif
WORD SortMaxToMin( WORD wValue, BYTE bySize, WORD *pWArray);
void InitMpLoadData(void);
static TMpLoadData MpLoadData;

static void mpLoadDataInit(void)
{
DWORD dwBlockLen;
DWORD dwFileLen;
char iszName[MAX_FILE_NAME];
BOOL bRc;
TFileInfo FI;

	dwBlockLen = sizeof(THDMpLoadData);
	dwFileLen = (DWORD)(dwBlockLen*LOAD_SAVE_DAYS*24);
	DF_sprintf(iszName,DATA_PATH"/CURV/LOADDATAMP.AI");
	bRc = TRUE;
	if(FileGetInfo(iszName,&FI))
	{
		if (FI.FileLen == dwFileLen)
			bRc = FALSE;
	}
	if (bRc)
		CreateFixed(iszName,dwFileLen,FALSE);
}

static void _mpInitPMPHData2(void)
{//公变计量点数据
DWORD dwBlockLen=sizeof(TMPHData);
DWORD dwFileLen=dwBlockLen*CURV_POINT_NUM;
char iszName[MAX_FILE_NAME];
TFileInfo FI;

	//公变曲线数据
	DF_sprintf(iszName,DATA_PATH"/CURV/PULICMP.AI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	//公变日数据
	dwBlockLen		= sizeof(TMPHDayData);
	dwFileLen		= dwBlockLen*DAYS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/DAYS/PULICMP.DAI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	//公变自动抄表日数据
	dwBlockLen		= sizeof(TMPHAutoDayData);
	dwFileLen		= dwBlockLen*DAYS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/DAYS/PULIMPEX.DCI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	//公变月数据
	dwBlockLen		= sizeof(TMPHMonData);
	dwFileLen		= dwBlockLen*MONS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/MONS/PULICMP.MAI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
}

#if(MAX_ZBMULTIMETER_NUM)
static void _mpInitVipHData2(void)
{
DWORD dwBlockLen=sizeof(TMPVIPHYCData);              //遥测曲线数据块
DWORD dwFileLen=dwBlockLen*CURV_POINT_NUM;
char iszName[MAX_FILE_NAME];
TFileInfo FI;

	//曲线数据
	DF_sprintf(iszName,DATA_PATH"/CURV/VIPMP.AI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	//日数据
	dwBlockLen=sizeof(TMPVIPHDMData);
	dwFileLen	= dwBlockLen*DAYS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/DAYS/VIPMP.DAI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	//自动抄表日数据
	dwBlockLen	= sizeof(TMPVIPHDMData);
	dwFileLen	= dwBlockLen*DAYS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/DAYS/VIPMPEX.DCI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	//月数据
	dwBlockLen	= sizeof(TMPVIPHDMData);
	dwFileLen	= dwBlockLen*MONS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/MONS/VIPMP.MAI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
}
#endif

static void _mpInitSigHData2(void)
{
DWORD dwBlockLen,dwFileLen;
char iszName[MAX_FILE_NAME];
TFileInfo FI;

	//日数据
	dwBlockLen	= sizeof(TSingMPHData);
	dwFileLen	= dwBlockLen*DAYS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/DAYS/SIGMP.DAI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
  	//月数据
	dwBlockLen	= sizeof(TSingMPHData);
	dwFileLen	= dwBlockLen*MONS_SAVE;
	DF_sprintf(iszName,DATA_PATH"/MONS/SIGMPMP.MAI");
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
}

static BOOL _mpDataInit2(void)
{
DWORD dwFileLen=sizeof(TMPSData);
TFileRead FR;
TFileInfo FI;
char szName[]=DATA_PATH"/NVRAM/MPDATA.NVM";	

	gMPSData = NvAlloc(sizeof(TMPSData),MMID_MPCI);
	if((gMPSData->dwImagicB == IMAGIC_START) 
		&& (gMPSData->dwImagicE == IMAGIC_END))
		return TRUE;
	if(!FileGetInfo(szName,&FI))
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(gMPSData,0,sizeof(TMPSData));
		return FALSE;
	}
	FR.iszName	= szName;
	FR.idwOffset= 0;
	FR.idwBufLen= min(FI.FileLen,sizeof(TMPSData));
	FR.ipvBuf	= gMPSData;
	FileRead(&FR);
	if(FI.FileLen != dwFileLen)
		CreateFixed(szName,dwFileLen,FALSE);
	return FALSE;
}

static void _mpDataInit(void)
{
TMPSData *pMPSData;
TTime Time;
WORD wI,wMPNo,wTmp;

	_mpDataInit2();
	pMPSData	= gMPSData;
	//检查内存中最近一次存盘时间
	if((Var.OldRunTime.dwTime)&&(DWORD)(Var.OldRunTime.dwTime/60-pMPSData->dwPubMPLastSTM) > 15)
	{//公变测量点数据检查(防止异常复位)
		Sec2Time(Var.OldRunTime.dwTime,&Time);
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
		pMPSData->dwPubMPLastSTM	= (Var.OldRunTime.dwTime/(15*60)-1)*15;		
		pMPSData->dwPubMPLastDSTM	= (Var.OldRunTime.dwTime/(1440*60))*1440;		
		pMPSData->dwPubMPLastMSTM	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);

		for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
		{
			wMPNo	= PubDev2MP(wI);
			if(mp_IsValid(wMPNo))
				mpInitData(wMPNo,2);
		}
	}	
	if((Var.OldRunTime.dwTime)&&(DWORD)(Var.OldRunTime.dwTime/60-pMPSData->dwVipMPLastSTM) > 60)
	{//重点用户测量点数据检查(防止异常复位)
		Sec2Time(Var.OldRunTime.dwTime,&Time);
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
		pMPSData->dwVipMPLastSTM	= (Var.OldRunTime.dwTime/(60*60))*60;		
		pMPSData->dwVipMPLastDSTM	= (Var.OldRunTime.dwTime/(1440*60))*1440;		
		pMPSData->dwVipMPLastMSTM	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
		for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
		{
			wMPNo	= VipDev2MP(wI);
			if(mp_IsValid(wMPNo))
				mpInitData(wMPNo,2);
		}
	}	
	if((Var.OldRunTime.dwTime)&&(DWORD)(Var.OldRunTime.dwTime/60-pMPSData->dwSingMPLastDSTM) > 1440)
	{//普通用户测量点数据检查(防止异常复位)
		Sec2Time(Var.OldRunTime.dwTime,&Time);
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
		pMPSData->dwSingMPLastDSTM	= (Var.OldRunTime.dwTime/(1440*60)-1)*1440;		
		pMPSData->dwSingMPLastMSTM	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
		for(wI=0;wI<MAX_MP_NUM;wI++)
		{
			wMPNo	= (WORD)(wI+MP_STARTNO);
			wTmp	= MP2PubDev(wMPNo);
			if(wTmp < MAX_MULTIMETER_NUM)
				continue;
			wTmp	= MP2VipDev(wMPNo);
			if(wTmp < MAX_ZBMULTIMETER_NUM)
				continue;
			if(mp_IsValid(wMPNo))
				mpInitData(wMPNo,3);
		}
	}	
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		pMPSData->mpDataEx2[wI].dwLastOKTime = gdwRunCount;	//初始化最后一次通信时间
		pMPSData->mpDataEx2[wI].OldTxNum = pMPSData->mpDataEx2[wI].TxNum;
		pMPSData->adwCalDD[wI]		= 0;					//累加电度
		pMPSData->abyWDDCount[wI]	= 0;
		pMPSData->abyFDDCount[wI]	= 0;
		pMPSData->adwLastTime[wI]	= gdwRunCount;			//上次运算时间
	}	
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
	memset(pMPSData->CSGDDErr,0,sizeof(pMPSData->CSGDDErr));
#endif
	mpLoadDataInit();
	InitMpLoadData();
}

static void _mpPubWriteCI2(WORD wNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL=&p->mpData1[wNo].RCIXL;
TMPCIXL2 *pDCIXL=&p->mpData1[wNo].DCIXL[0];
TMPCIXL2 *pMCIXL=&p->mpData1[wNo].MonCIXL;
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
WORD wMPNo=PubDev2MP(wNo);
TMP *pMP=pGetMP(wMPNo);

	if(dwNo >= MAX_DD_NUM) 
		return;
	if(((pDCIXL->FlagCIValid[dwI] & (1<<dwJ)) == 0)
		&&((pDCIXL->FlagCIValidEx[dwI] & (1<<dwJ)) == 0))
	{//无对应的日初数据
		pDCIXL->CI[dwNo]			= dwCI;
		//日冻结由实时数据顶
		pDCIXL->FlagCIValid[dwI]	|= (1<<dwJ);
		pDCIXL->FlagCIValidEx[dwI]	|= (1<<dwJ);
		if(dwNo < 20)
			pDCIXL->dwCIFreshTM[dwNo/5]	= indw(MREG_Y2KSECS);
	}
	if(((pMCIXL->FlagCIValid[dwI] & (1<<dwJ)) == 0)
		&&((pMCIXL->FlagCIValidEx[dwI] & (1<<dwJ)) == 0))
	{//无对应的月初数据
		pMCIXL->CI[dwNo]		= dwCI;
		pMCIXL->FlagCIValid[dwI]	|= (1<<dwJ);
		//月冻结由实时数据顶
		pMCIXL->FlagCIValidEx[dwI] |= (1<<dwJ);
		if(dwNo < 20)
			pMCIXL->dwCIFreshTM[dwNo/5]	= indw(MREG_Y2KSECS);
	}
	pCIXL->CI[dwNo]		= dwCI;
	pCIXL->FlagCIValid[dwI] |= (1<<dwJ);
	if(dwNo < 20)
		pCIXL->dwCIFreshTM[dwNo/5]	= indw(MREG_Y2KSECS);
}

#if(MAX_ZBMULTIMETER_NUM)
static void _mpVipUsrWriteCI2(WORD wNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TVipMPCIXL2 *pVipCIXL=&p->mpVipMetData1[wNo].RVipMPCIXL;
TVipMPCIXL2 *pVipDCIXL=&p->mpVipMetData1[wNo].DVipMPCIXL[0];
TVipMPCIXL2 *pVipMCIXL=&p->mpVipMetData1[wNo].MonVipMPCIXL;
WORD wMPNo=VipDev2MP(wNo); 
TMP *pMP=pGetMP(wMPNo);
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
BYTE byTNo=0,byInitFlag=0,byComType,byMeterType;
DWORD dwDMDataMode=sys_CSGGetDMDataMode();
	
	byTNo	= (BYTE)(dwNo/5);
	if(dwNo >= MAX_VIPDD_NUM) 
		return;
	if(!IsMeter(wMPNo,&byComType,&byMeterType))
		byInitFlag	|= (BYTE)(BIT0 | BIT1);
	else if(byMeterType	== 2)//非97、07表
		byInitFlag	|= (BYTE)(BIT0 | BIT1);		
	else if(byMeterType	== 1)//97表
	{
		byInitFlag	|= (BYTE)BIT0;
		if(!IsCfgMPMonFrz(wMPNo,MTP_CI))
		{//没有指定抄月冻结,由实时数据冻结
			byInitFlag	|= (BYTE)BIT1;
		}
	}	
	else if(byMeterType == 0)//07规约电表实时数据转存
	{
		if(dwDMDataMode & BIT0)
		{
			byInitFlag |= BIT0;
		}
	}

	if(byInitFlag & BIT0)
	{
		if(pVipDCIXL->CI[dwNo] > dwCI)
			pVipDCIXL->CI[dwNo]	= dwCI;		
		if((pVipDCIXL->dwValidFlag[dwI] & (1<<dwJ)) == 0)	
		{//无对应的日初数据
			pVipDCIXL->CI[dwNo]	= dwCI;
			pVipDCIXL->dwValidFlag[dwI] |= (1<<dwJ);
			if(byTNo < MAX_VIPTIME_NUM)
				pVipDCIXL->dwCIFreshTime[byTNo]	= indw(MREG_Y2KSECS);
		}
	}
	if(byInitFlag & BIT1)
	{
		if(pVipMCIXL->CI[dwNo] > dwCI)
			pVipMCIXL->CI[dwNo]	= dwCI;
		if((pVipMCIXL->dwValidFlag[dwI] & (1<<dwJ)) == 0)
		{//无对应的月初数据
			pVipMCIXL->CI[dwNo]	= dwCI;
			pVipMCIXL->dwValidFlag[dwI] |= (1<<dwJ);
			if(byTNo < MAX_VIPTIME_NUM)
				pVipMCIXL->dwCIFreshTime[byTNo]	= indw(MREG_Y2KSECS);
		}
	}
	//保存数据
	pVipCIXL->CI[dwNo]			= dwCI;
	pVipCIXL->dwValidFlag[dwI]	|= (1<<dwJ);
	if(byTNo < MAX_VIPTIME_NUM)
		pVipCIXL->dwCIFreshTime[byTNo]= indw(MREG_Y2KSECS);		
}
#endif

void _mpSingUsrWriteCI2(WORD wMPNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TSingMPCI2 *pCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI;
TSingMPCI2 *pDCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0];
TSingMPCI2 *pMCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI;
TMP *pMP=pGetMP(wMPNo);
BYTE byTNo=0,byInitFlag=0,byComType,byMeterType;
DWORD dwDMDataMode=sys_CSGGetDMDataMode();

    byTNo	= (BYTE)(dwNo/5);
	if(dwNo >= MAX_SIGDD_NUM)
		return;	
	if(!IsMeter(wMPNo,&byComType,&byMeterType))
		byInitFlag	|= (BYTE)(BIT0 | BIT1);
	else if(byMeterType	== 2)//非97、07表
		byInitFlag	|= (BYTE)(BIT0 | BIT1);		
	else if(byMeterType	== 1)//97表
	{
		byInitFlag	|= (BYTE)BIT0;
		if(!IsCfgMPMonFrz(wMPNo,MTP_CI))
		{//载波表，而且没有指定抄月冻结,由实时数据冻结
			byInitFlag	|= (BYTE)BIT1;
		}
	}
	else if(byMeterType == 0)//07规约电表实时数据转存
	{
		if(dwDMDataMode & BIT0)
		{
			byInitFlag |= BIT0;
		}
	}

	//日冻结数据覆盖
	if(byInitFlag & BIT0) //07规约不覆盖
	{
		if(pDCIXL->CI[dwNo] > dwCI)
			pDCIXL->CI[dwNo]	= dwCI;
		if((pDCIXL->dwValidFlag & (1<<dwNo)) == 0)
		{//无对应的日初数据
			pDCIXL->CI[dwNo]	= dwCI;
			pDCIXL->dwValidFlag |= (1<<dwNo);
			if(byTNo < MAX_SINGTIME_NUM)
				pDCIXL->dwFreshTime[byTNo]	= indw(MREG_Y2KSECS);
		}
	}
	//月冻结数据覆盖
	if(byInitFlag & BIT1) 
	{
		if(pMCIXL->CI[dwNo] > dwCI)
			pMCIXL->CI[dwNo]	= dwCI;
		if( (pMCIXL->dwValidFlag & (1<<dwNo)) == 0)
		{//97表无对应的月初数据，用最早抄到的实时数据抵用		
			pMCIXL->CI[dwNo]	= dwCI;
			pMCIXL->dwValidFlag |= (1<<dwNo);
			if(byTNo < MAX_SINGTIME_NUM)
				pMCIXL->dwFreshTime[byTNo]	= indw(MREG_Y2KSECS);
		}
	}
	//保存数据
	pCIXL->CI[dwNo]		= dwCI;
	pCIXL->dwValidFlag	|= (1<<dwNo);	
	if(byTNo < MAX_SINGTIME_NUM)
		pCIXL->dwFreshTime[byTNo]	= indw(MREG_Y2KSECS);
}

static void _VMaxMinDaemon(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TMPAIDaySta *pAIDaySta;
TMPAIMonSta *pAIMonSta;
TMutiMetCfgEx *pCfgEx;
WORD wStartV,wNo;

	wNo		= MP2PubDev(wMPNo);
	pCfgEx	= pGetMetCfgEx(wMPNo);
	if(( wNo>= MAX_MULTIMETER_NUM)
		||(NULLP == pCfgEx))
		return;
	pAIDaySta=&p->mpData1[wNo].AIDaySta;
	pAIMonSta=&p->mpData1[wNo].AIMonSta;
	wStartV	= pCfgEx->wV_Rated/5;//(20% 额定电压)	
	if(wStartV == 0)
		wStartV	= 3000;
	if(((DWORD)nAI > pAIDaySta->MM[dwNo].dwVal) 
		|| (pAIDaySta->MM[dwNo].dwTime == 0))
	{//日最大电压
		pAIDaySta->MM[dwNo].dwVal	= (DWORD)nAI;
		pAIDaySta->MM[dwNo].dwTime	= indw(MREG_Y2KSECS);
	}
	if(((DWORD)nAI > pAIMonSta->MM[dwNo].dwVal)
		|| (pAIMonSta->MM[dwNo].dwTime==0))
	{//月最大电压
		pAIMonSta->MM[dwNo].dwVal	= (DWORD)nAI;
		pAIMonSta->MM[dwNo].dwTime	= indw(MREG_Y2KSECS);
	}
	if((WORD)nAI >= wStartV)		
	{
		if(((DWORD)nAI < pAIDaySta->MM[dwNo+3].dwVal)
			||(pAIDaySta->MM[3+dwNo].dwTime == 0))
		{//日最小电压
			pAIDaySta->MM[3+dwNo].dwVal	= nAI;
			pAIDaySta->MM[3+dwNo].dwTime= indw(MREG_Y2KSECS);
		}
		if(((DWORD)nAI < pAIMonSta->MM[3+dwNo].dwVal)
			||(pAIMonSta->MM[3+dwNo].dwTime == 0))
		{//月最小电压
			pAIMonSta->MM[3+dwNo].dwVal	= nAI;
			pAIMonSta->MM[3+dwNo].dwTime= indw(MREG_Y2KSECS);
		}
	}
}

static void _PMaxMinDaemon(WORD wMPNo,DWORD dwNo,long nAI)
{
DWORD dwI=dwNo-6;
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
TMPAIDaySta *pAIDaySta;
TMPAIMonSta *pAIMonSta;
DWORD dwPower,dwAI=(DWORD)nAI;
TMutiMetCfgEx *pCfgEx;
TMPYC2 *pAI;
int nPowerTmp,nPowerS=0;
BYTE byI;
WORD wNo;

	wNo		= MP2PubDev(wMPNo);
	pCfgEx	= pGetMetCfgEx(wMPNo);
	if(( wNo>= MAX_MULTIMETER_NUM)
		||(NULLP == pCfgEx))
		return;
	pMPStatus=&p->mpData1[wNo].MPStatus;
	pAIDaySta=&p->mpData1[wNo].AIDaySta;
	pAIMonSta=&p->mpData1[wNo].AIMonSta;
	pAI=&p->mpData2[wNo].AI;
	if(nAI < 0)
	{
		dwAI	= (DWORD)(0-nAI);
	}
	if((dwAI > (DWORD)abs((long)pAIDaySta->MM[PMax[dwI]].dwVal)) 
		|| pAIDaySta->MM[PMax[dwI]].dwTime == 0 )
	{//日最大有功功率
		pAIDaySta->MM[PMax[dwI]].dwVal	= nAI;
		pAIDaySta->MM[PMax[dwI]].dwTime	= indw(MREG_Y2KSECS);
	}
	if((dwAI > (DWORD)abs((long)pAIMonSta->MM[PMax[dwI]].dwVal))
		|| (pAIMonSta->MM[PMax[dwI]].dwTime==0))
	{//月最大有功功率
		pAIMonSta->MM[PMax[dwI]].dwVal	= nAI;
		pAIMonSta->MM[PMax[dwI]].dwTime	= indw(MREG_Y2KSECS);
	}
	dwPower	= (pCfgEx->dwI_Rated_CON*pCfgEx->wV_Rated)/200;//(5% 额定电电流)	
	dwPower	/= 1000;
	if((dwPower && (dwAI > dwPower))
		||(dwNo>=10))
	{
		if((dwAI < (DWORD)abs((long)pAIDaySta->MM[PMin[dwI]].dwVal))
			||(pAIDaySta->MM[PMin[dwI]].dwTime == 0))
		{//日最小功率
			pAIDaySta->MM[PMin[dwI]].dwVal	= nAI;
			pAIDaySta->MM[PMin[dwI]].dwTime	= indw(MREG_Y2KSECS);
		}
		if((dwAI < (DWORD)abs((long)pAIMonSta->MM[PMin[dwI]].dwVal))
			||(pAIMonSta->MM[PMin[dwI]].dwTime == 0))
		{//月最小功率
			pAIMonSta->MM[PMin[dwI]].dwVal	= nAI;
			pAIMonSta->MM[PMin[dwI]].dwTime	= indw(MREG_Y2KSECS);
		}
		if(dwPower)
		{
			for(byI=0;byI<3;byI++)
			{
				if(byI == 1)
				{
					if(pCfgEx->byConnectMode == 0x33)
						continue;
				}
				if((DWORD)(pAI->dwFlagValid & (9<<byI)) == (DWORD)(9<<byI))
				{
					nPowerTmp	= pAI->YC[byI]*pAI->YC[byI+3]/10000;//0.1VA
					if(nPowerTmp < 0)
						nPowerS	-= nPowerTmp;
					else
						nPowerS	+= nPowerTmp;
				}
			}
			nPowerS = max( nPowerS, max(pAI->YC[25],pAI->YC[6]) ); //取大者（兼容测试）
			if (pCfgEx->dwW_Rated!=0)
			{//额定负荷
				if((DWORD)nPowerS>pAIDaySta->MM_BP[2].dwVal || pAIDaySta->MM_BP[2].dwTime==0)
				{//日最大负载率
					pAIDaySta->MM_BP[2].dwVal = nPowerS*10000/pCfgEx->dwW_Rated;
					pAIDaySta->MM_BP[2].dwTime= indw(MREG_Y2KSECS);
				}
				if((DWORD)nPowerS<pAIDaySta->MM_BP[3].dwVal || pAIDaySta->MM_BP[3].dwTime==0)
				{//日最小负载率
					pAIDaySta->MM_BP[3].dwVal = nPowerS*10000/pCfgEx->dwW_Rated;
					pAIDaySta->MM_BP[3].dwTime= indw(MREG_Y2KSECS);
				}
				if((DWORD)nPowerS>pAIMonSta->MM_BP[2].dwVal || pAIMonSta->MM_BP[2].dwTime==0)
				{//月最大负载率
					pAIMonSta->MM_BP[2].dwVal = nPowerS*10000/pCfgEx->dwW_Rated;
					pAIMonSta->MM_BP[2].dwTime= indw(MREG_Y2KSECS);
				}
				if((DWORD)nPowerS<pAIMonSta->MM_BP[3].dwVal || pAIMonSta->MM_BP[3].dwTime==0)
				{//月最小负载率
					pAIMonSta->MM_BP[3].dwVal = nPowerS*10000/pCfgEx->dwW_Rated;
					pAIMonSta->MM_BP[3].dwTime= indw(MREG_Y2KSECS);
				}
			}
		}
	}
	if(dwNo < 10)
	{
		if(dwAI == 0)
			pMPStatus->dwYXFlag	|= 1<<(dwNo-6);
		else
			pMPStatus->dwYXFlag	&= ~(1<<(dwNo-6));
	}
}

static void _IMaxMinDaemon(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TMPAIDaySta *pAIDaySta;
TMPAIMonSta *pAIMonSta;
TMutiMetCfgEx *pCfgEx;
DWORD dwAI=(DWORD)nAI,dwStartI;
WORD wNo;


	wNo		= MP2PubDev(wMPNo);
	pCfgEx	= pGetMetCfgEx(wMPNo);
	if(( wNo>= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pAIDaySta=&p->mpData1[wNo].AIDaySta;
	pAIMonSta=&p->mpData1[wNo].AIMonSta;
	dwStartI	= (pCfgEx->dwI_Rated_CON)/20;//(5% 额定电电流)	
	if(nAI < 0)
	{
		dwAI	= (DWORD)(0-nAI);
	}
	if(dwAI > pAIDaySta->MM[dwNo+3].dwVal || pAIDaySta->MM[dwNo+3].dwTime==0 )
	{//日最大电流
		pAIDaySta->MM[dwNo+3].dwVal	= dwAI;
		pAIDaySta->MM[dwNo+3].dwTime= indw(MREG_Y2KSECS);
	}
	if(dwAI > pAIMonSta->MM[dwNo+3].dwVal || pAIMonSta->MM[dwNo+3].dwTime==0 )
	{//月最大电流
		pAIMonSta->MM[dwNo+3].dwVal	= dwAI;
		pAIMonSta->MM[dwNo+3].dwTime= indw(MREG_Y2KSECS);
	}
	if(dwStartI && (dwAI >= dwStartI))
	{
		if((dwAI < pAIDaySta->MM[29+dwNo].dwVal)||(pAIDaySta->MM[29+dwNo].dwTime == 0))
		{//日最小电流
			pAIDaySta->MM[29+dwNo].dwVal	= dwAI;
			pAIDaySta->MM[29+dwNo].dwTime	= indw(MREG_Y2KSECS);
		}
		if((dwAI < pAIMonSta->MM[29+dwNo].dwVal)||(pAIMonSta->MM[29+dwNo].dwTime == 0))
		{//月最小电流
			pAIMonSta->MM[29+dwNo].dwVal	= dwAI;
			pAIMonSta->MM[29+dwNo].dwTime	= indw(MREG_Y2KSECS);
		}
	}
}

static void _PEMaxMinDaemon(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TMPYC2 *pAI;
TMPAIDaySta *pAIDaySta;
TMPAIMonSta *pAIMonSta;
TMutiMetCfgEx *pCfgEx;
DWORD dwAI;
long nPower,nPower2;
WORD wNo;
	
	if(dwNo != 14)
		return;
	wNo		= MP2PubDev(wMPNo);
	pCfgEx	= pGetMetCfgEx(wMPNo);
	if(( wNo>= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pAI		= &p->mpData2[wNo].AI;
	pAIDaySta=&p->mpData1[wNo].AIDaySta;
	pAIMonSta=&p->mpData1[wNo].AIMonSta;
	if(nAI < 0)
		dwAI	= (DWORD)(0-nAI);
	else
		dwAI	= (DWORD)nAI;
	if(pAI->YC[6] < 0)
		nPower2	= 0-pAI->YC[6];
	else
		nPower2	= pAI->YC[6];
	nPower	= (long)((pCfgEx->dwI_Rated_CON*pCfgEx->wV_Rated)/200);//(5% 额定电电流)	
	nPower	/= 1000;
	if(nPower && (nPower2 > nPower))
	{//至少1相正常工作时才能计算最大最小功率因素
		if(dwNo == 14)
		{
			if(dwAI > pAIDaySta->MM[30].dwVal || pAIDaySta->MM[30].dwTime==0 )
			{//日最大功率因素
				pAIDaySta->MM[30].dwVal	= dwAI;
				pAIDaySta->MM[30].dwTime= indw(MREG_Y2KSECS);
			}
			if(dwAI > pAIMonSta->MM[30].dwVal || pAIMonSta->MM[30].dwTime==0 )
			{//月最大功率因素
				pAIMonSta->MM[30].dwVal	= dwAI;
				pAIMonSta->MM[30].dwTime= indw(MREG_Y2KSECS);
			}
			if((dwAI < pAIDaySta->MM[31].dwVal)||(pAIDaySta->MM[31].dwTime == 0))
			{//日最小功率因素
				pAIDaySta->MM[31].dwVal	= dwAI;
				pAIDaySta->MM[31].dwTime= indw(MREG_Y2KSECS);
			}
			if((dwAI < pAIMonSta->MM[31].dwVal)||(pAIMonSta->MM[31].dwTime == 0))
			{//月最小功率因素
				pAIMonSta->MM[31].dwVal	= dwAI;
				pAIMonSta->MM[31].dwTime= indw(MREG_Y2KSECS);
			}
		}
	}
}

static void _I0MaxMinDaemon(WORD wMPNo,long nAI)
{
TMPSData *p=gMPSData;
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
TMPAIDaySta *pAIDaySta;
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwAI=(DWORD)nAI;
WORD wNo;

	wNo		= MP2PubDev(wMPNo);
	if((NULLP == pCfgEx)
		||(wNo >= MAX_MULTIMETER_NUM))
		return;
	pAIDaySta	= &p->mpData1[wNo].AIDaySta;
	if(nAI < 0)
	{
		dwAI	= (DWORD)(0-nAI);
	}
	if(dwAI > pAIDaySta->MM[9].dwVal || pAIDaySta->MM[9].dwTime==0 )
	{//日最大电流
		pAIDaySta->MM[9].dwVal	= dwAI;
		pAIDaySta->MM[9].dwTime= indw(MREG_Y2KSECS);
	}
}

static void _mpPubWriteAI2(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TMPYC2 *pAI;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo >= MAX_MULTIMETER_NUM)
		return;
	pAI			= &p->mpData2[wNo].AI;
	if(dwNo < 31)
	{
		pAI->YC[dwNo]	= nAI;
		pAI->dwFlagValid|= (1<<dwNo);	
		pAI->dwFreshTM	= indw(MREG_Y2KSECS);	
	}
	if(dwNo < 3)
		_VMaxMinDaemon(wMPNo,dwNo,nAI);
	else if(dwNo < 6)
		_IMaxMinDaemon(wMPNo,dwNo,nAI);
	else if(dwNo < 14)
		_PMaxMinDaemon(wMPNo,dwNo,nAI);
	else if(dwNo < 18)//(dwNo == 14)
		_PEMaxMinDaemon(wMPNo,dwNo,nAI);
	else if(dwNo == 18)
		_I0MaxMinDaemon(wMPNo,nAI);
}

#if(MAX_ZBMULTIMETER_NUM)
static void _mpVipUsrWriteAI2(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TVipMPYC2 *pVipAI;
TMPVipMetData1 *pVipData1;
WORD wNo;

	wNo	= MP2VipDev(wMPNo);
	if(wNo >= MAX_ZBMULTIMETER_NUM)
		return;
	pVipData1	= &p->mpVipMetData1[wNo];
	pVipAI		= &pVipData1->VipAI;
	if ((dwNo>=25) && (dwNo<=28))
	{
		dwNo	-= 6;
	}
	else if(dwNo > 18)
		return;
 	pVipAI->YC[dwNo]	= nAI;
	pVipAI->dwFlagValid|= (1<<dwNo);	
	pVipAI->dwFreshTM	= indw(MREG_Y2KSECS);	
}
#endif
extern BOOL ISResumEnV(WORD wMPNo);
static void _mpSingUsrWriteAI2(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TSingMPYC2 *pSingAI=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPAI;
DWORD dwTmp=gdwRunCount,dwTmp2;
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(wMPNo >= MAX_MP_NUM)
		return;
	if((dwNo==0) || (dwNo==3) || (dwNo==6))
	{
		if(dwNo == 6)
		{
			if(((pSingAI->dwFlagValid & (1<<dwNo)) == 0)||(nAI <= 3000))//功率小于0.3KW不判断
			{
				p->adwCalDD[wNo]	= 0;		//累加电度
				p->abyWDDCount[wNo]	= 0;
				p->abyFDDCount[wNo]	= 0;
				p->adwLastTime[wNo]	= dwTmp;	//上次运算时间
			}
			else
			{//计算累加电度
				dwTmp2	= abs(pSingAI->YC[2])*((DWORD)(dwTmp-p->adwLastTime[wNo])/1000);
				p->adwCalDD[wNo]	+= dwTmp2;
				p->adwLastTime[wNo]	= dwTmp-(dwTmp-p->adwLastTime[wNo])%1000;
		#if(MD_CSG2015)
				{
					TSysCfg *pSysCfg=&gSysCfg;
					DWORD dwMaxDD=max(pSysCfg->wDD_MetStop,10);//最小0.1Kwh
					if((p->adwCalDD[wNo]/36000 >= dwMaxDD) 
						&& p->abyWDDCount[wNo]
						&& p->abyFDDCount[wNo]
						&&ISResumEnV(wMPNo))	//反向
					{
						if((p->abyStop[wNo/8] & (1<<(wNo&0x07))) == 0)
						{
#if(CSG_PROVINCE != _CGS_GUIZHOU_)
							if(p->abStopCnt[wMPNo-MP_STARTNO] >= 3)
							{
#endif
								pSingAI->YC[dwNo/3]	= nAI;
								if(0 != wMPNo)									
								{//交流采样不生成电能表停走。
									mpCSGWriteAlmARD2(wMPNo,0x2E,indw(MREG_Y2KSECS),1);
							#if(MT_MODULE != MT_DF6203_JZQ)//集中器无交采，故无差动
									mpCSGWriteAlmARD3Ex(wMPNo,0x30,1);
							#endif
								} 
								p->abyStop[wNo/8] |= (1<<(wNo&0x07));
								p->abStopCnt[wMPNo-MP_STARTNO] = 0;
#if(CSG_PROVINCE != _CGS_GUIZHOU_)
							}
							else
								p->abStopCnt[wMPNo-MP_STARTNO] ++;
#endif
						}
#if(CSG_PROVINCE != _CGS_GUIZHOU_)
						else
							p->abStopCnt[wMPNo-MP_STARTNO] = 0;
#endif
						p->adwCalDD[wNo]		= 0;			//累加电度
						p->abyWDDCount[wNo]		= 0;
						p->abyFDDCount[wNo]		= 0;
						p->adwLastTime[wNo]		= gdwRunCount;	//上次运算时间	
					}				
				}				
		#endif				
			}
		}
		pSingAI->YC[dwNo/3]	= nAI;			//AI对齐 存的数据的时候转换
		pSingAI->dwFlagValid|= (1<<dwNo);	//标志位对应不变	
		pSingAI->dwFreshTM	= indw(MREG_Y2KSECS);		
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpDataInit
//	函数功能 : 测量点数据初始化
//	处理过程 : 分公变、重点用户、普通用户分别创建历史数据文件以及实时数据空间
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月7日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void mpDataInit(void)
{
	//初始化公变计量点数据
	_mpInitPMPHData2();
	//初始化重点用户表数据
#if(MAX_ZBMULTIMETER_NUM)
	_mpInitVipHData2();
#endif
	//初始化单相用户表数据
	_mpInitSigHData2();
	//初始化实时数据
	_mpDataInit();
#if(MD_GB2008)
	mpGDWInit();
#elif(MD_CSG2015)
	//.
#endif
}

void mpResetData(void)
{//初始化测量点数据
TMPSData *pMPSData=gMPSData;
WORD wI;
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
	}
	dwTime2	= MDW(byYear,byMon,0,0);
	memset(pMPSData,0,sizeof(TMPSData));
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		pMPSData->mpDataEx2[wI].dwLastOKTime = gdwRunCount;	//初始化最后一次通信时间
		pMPSData->mpDataEx2[wI].OldTxNum = pMPSData->mpDataEx2[wI].TxNum;
		pMPSData->adwCalDD[wI]		= 0;					//累加电度
		pMPSData->abyWDDCount[wI]	= 0;
		pMPSData->abyFDDCount[wI]	= 0;
		pMPSData->adwLastTime[wI]	= gdwRunCount;			//上次运算时间
	}
	//1、配变
	pMPSData->dwPubMPLastSTM	= (dwTime/15)*15;
	pMPSData->dwPubMPLastDSTM	= (dwTime/1440)*1440;
	pMPSData->dwPubMPLastMSTM	= dwTime2;
	//2、重点用户
	pMPSData->dwVipMPLastSTM	= (dwTime/15)*15;
	pMPSData->dwVipMPLastDSTM	= (dwTime/1440)*1440;
	pMPSData->dwVipMPLastMSTM	= dwTime2;
	//3、居民用户
	pMPSData->dwSingMPLastDSTM	= (dwTime/1440)*1440;
	pMPSData->dwSingMPLastMSTM	= dwTime2;
	//后来加的用于判断抄表失败的标识
	memset(pMPSData->CallMeterErr,0,3*100);
	memset(pMPSData->CallMeterSucc,0,3*100);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpDataNvRam2File
//	函数功能 : 在掉电时将NvRam中的数据保存到文件中
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月13日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void mpDataNvRam2File(void)
{
TMPSData *p=gMPSData;
DWORD dwFileLen;
TFileWrite FW;
char szName[]=DATA_PATH"/NVRAM/MPDATA.NVM";

	p->dwImagicB	= IMAGIC_START;
	p->dwImagicE	= IMAGIC_END;
	dwFileLen		= sizeof(TMPSData);
	FW.iszName		= szName;
	FW.idwOffset	= 0;
	FW.idwBufLen	= dwFileLen;
	FW.ipvBuf		= gMPSData;
	FileWrite(&FW);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpInitData
//	函数功能 : 初始化测量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月8日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
//				BYTE byType 0-上电初始化,1-电量，2-遥测，3-所有数据
///////////////////////////////////////////////////////////////
void mpInitData(WORD wMPNo,BYTE byType)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);
#if(MAX_ZBMULTIMETER_NUM)
WORD wNo2=MP2VipDev(wMPNo);
#endif

	p->mpDataEx2[wMPNo-MP_STARTNO].dwLastOKTime = gdwRunCount;
	p->mpDataEx2[wMPNo-MP_STARTNO].OldTxNum = p->mpDataEx2[wMPNo-MP_STARTNO].TxNum;
	if(wNo < MAX_MULTIMETER_NUM)
	{
		if((byType == 1) || (byType == 3))
		{
			memset(&p->mpData1[wNo],0,sizeof(TMPData1));
		}
		memset(&p->mpData2[wNo],0,sizeof(TMPData2));
	}
#if(MAX_ZBMULTIMETER_NUM)
	if(wNo2 < MAX_ZBMULTIMETER_NUM)
	{
		if((byType == 1) || (byType == 3))
			memset(&p->mpVipMetData1[wNo2],0,sizeof(TMPVipMetData1));	
		else if((byType == 0) || (byType == 2))
			memset(&p->mpVipMetData1[wNo2].VipAI,0,sizeof(TVipMPYC2));	
	}
#endif
	if((byType == 1) || (byType == 3))
	{
		memset(&p->mpSingData1[wMPNo-MP_STARTNO],0,sizeof(TMPSingData1));
		memset(&p->mpStatusEx[wMPNo-MP_STARTNO],0,sizeof(TMPStatusEx));
		mpInitBCDays(wMPNo,MAX_BUCAI_DAYS);
	}
	memset(&p->mpDataEx2[wMPNo-MP_STARTNO],0,sizeof(TMPDataEx2));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteCI
//	函数功能 : 保存测量点当前电量数据
//	处理过程 : 
//	备    注 : 电度序号0~4正有、5~9反有、10~14正无、15~19反无
//20~39 1~4象限无功、40~42A~C相正有、43~45A~C反有、46~48A~C相正无、49~51A~C反无	、52铜损、53铁损\54-剩余电度
// 55-59组合有功	
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				DWORD dwCI
///////////////////////////////////////////////////////////////
void mpWriteCI(WORD wMPNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
DWORD dwOldCI=dwCI;
WORD wNo;
	
	if((dwNo == 0) || (dwNo == 5))
	{//生成电能表停走事件,示度下降
		mpReadCI(wMPNo,dwNo,&dwOldCI);
	}		
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		_mpPubWriteCI2(wNo,dwNo,dwCI);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		_mpVipUsrWriteCI2(wNo,dwNo,dwCI);		
	}
#endif
	_mpSingUsrWriteCI2(wMPNo,dwNo,dwCI);
	if((dwNo == 0) || (dwNo == 5))
	{//生成电能表停走事件,示度下降
		if (dwCI == dwOldCI)
		{//相等的电度刷新次数
			if(0 == dwNo)
				p->abyWDDCount[wMPNo-MP_STARTNO]   += 1;
			if(5 == dwNo)
				p->abyFDDCount[wMPNo-MP_STARTNO]   += 1;
		}
		if(dwCI != dwOldCI)
		{
			p->adwCalDD[wMPNo-MP_STARTNO]		= 0;			//累加电度
			p->adwLastTime[wMPNo-MP_STARTNO]	= gdwRunCount;	//上次运算时间	
			p->abyWDDCount[wMPNo-MP_STARTNO]	= 0;
			p->abyFDDCount[wMPNo-MP_STARTNO]	= 0;
#if(MD_CSG2015)		
			if(p->abyStop[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07)))
			{	
					if(0 != wMPNo)									
					{//交流采样不生成电能表停走。
#if(_CGS_GUIZHOU_ == CSG_PROVINCE)
						//没有停走恢复
						mpCSGWriteAlmARD2(wMPNo,0x2E,indw(MREG_Y2KSECS),0);
					#if(MT_MODULE != MT_DF6203_JZQ)//集中器无交采，故无差动
						mpCSGWriteAlmARD3Ex(wMPNo,0x30,0);
					#endif
#endif
					}
					p->abyStop[(wMPNo-MP_STARTNO)/8] &= ~(1<<((wMPNo-MP_STARTNO)&0x07));
					p->abStopCnt[wMPNo-MP_STARTNO] = 0;	
			}
  #endif
		}
		if((0!=wMPNo) &&(0 == dwNo))
		{
			if((dwCI < dwOldCI)				
				&&(0 == (p->abCIDrop[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07)))))
			{//示度下降
#if(MD_CSG2015)
				mpCSGWriteAlmARD3(wMPNo,44,dwNo,dwCI);
				p->abCIDrop[(wMPNo-MP_STARTNO)/8] |= (1<<((wMPNo-MP_STARTNO)&0x07));
#endif
			}
			else if((dwCI >= dwOldCI))//示度下降恢复
				p->abCIDrop[(wMPNo-MP_STARTNO)/8] &= ~(1<<((wMPNo-MP_STARTNO)&0x07));
		}

	}		
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteAI
//	函数功能 : 写测量点遥测数据
//	处理过程 : 
//	备    注 : 0~2A~C电压、3~5A~C电流、6~9总及A~C有、10~13无功率、14~17总及A~C功率因素、
//             18零序电流、19~21A~C电压相位角、22~24A~C电流相位角、25~28视在功率、29-频率(0.001Hz) 30~33 15分钟平均功率
//	作    者 : 蒋剑跃
//	时    间 : 2009年3月13日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				long nAI
///////////////////////////////////////////////////////////////
void mpWriteAI(WORD wMPNo,DWORD dwNo,long nAI)
{
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		_mpPubWriteAI2(wMPNo,dwNo,nAI);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		_mpVipUsrWriteAI2(wMPNo,dwNo,nAI);
	}
#endif
	_mpSingUsrWriteAI2(wMPNo,dwNo,nAI);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteDayCI
//	函数功能 : 保存表计测量点上日冻结电量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年7月6日
//	返 回 值 : void
//	参数说明 : BYTE byDay, -- 1:昨日 2：前日 3：大前日
//				WORD wMPNo,DWORD dwNo,DWORD dwCI
///////////////////////////////////////////////////////////////
void mpWriteDayCI(BYTE byDay,WORD wMPNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pDCIXL;
TSingMPCI2 *pDaySingCIXL;
TSingMPCI2 *pMonSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI;
BYTE byI=(BYTE)dwNo/32;
BYTE byJ=(BYTE)dwNo%32;
WORD wNo;

	//上日数据存在数组0位置，其他存在1位置
	if(byDay == 1)
		byDay	= 0;	
	else
		byDay	= 1;	
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{//公变考核测量点
		if(dwNo >= MAX_DD_NUM)
			return;
		pDCIXL	= &p->mpData1[wNo].DCIXL[byDay];
		pDCIXL->CI[dwNo]  = dwCI;
		pDCIXL->FlagCIValid[byI]	|= (1<<byJ);
		if(dwNo < 20) 
		{
			pDCIXL->dwCIFreshTM[dwNo/5]	= indw(MREG_Y2KSECS);
		}	
	}	
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{//三相工商用户及重点用户
		TVipMPCIXL2 *pVipDCIXL;
		TVipMPCIXL2 *pVipMCIXL;
		
	    if(dwNo >= MAX_VIPDD_NUM)
			return;
		pVipDCIXL	= &p->mpVipMetData1[wNo].DVipMPCIXL[byDay];
		pVipDCIXL->CI[dwNo]  = dwCI;
		pVipDCIXL->dwValidFlag[byI] |= (1<<byJ);
		if(dwNo < 20)
			pVipDCIXL->dwCIFreshTime[dwNo/5] = indw(MREG_Y2KSECS);
		if((BYTE)(gSysTime.Day-byDay) == 1)
		{
			if(!IsCfgMPMonFrz(wMPNo,MTP_CI))
			{//只用上日数据存贮
				pVipMCIXL=&p->mpVipMetData1[wNo].MonVipMPCIXL;
				pVipMCIXL->CI[dwNo]  =dwCI;
				pVipMCIXL->dwValidFlag[byI] |= (1<<byJ);
				if(dwNo<20) 
					pVipMCIXL->dwCIFreshTime[dwNo/5] = indw(MREG_Y2KSECS);
			}
		}
	}	
#endif
	if(dwNo<MAX_SIGDD_NUM) 
	{//普通用户
		pDaySingCIXL = &p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[byDay];
		pDaySingCIXL->CI[dwNo]		= dwCI;
		pDaySingCIXL->dwFreshTime[dwNo/5] = indw(MREG_Y2KSECS);
		pDaySingCIXL->dwValidFlag	|= (1<<dwNo);
		if((BYTE)(gSysTime.Day-byDay) == 1)
		{
			if(!IsCfgMPMonFrz(wMPNo,MTP_CI))
			{
				pMonSingCIXL->CI[dwNo]		= dwCI;
				pMonSingCIXL->dwValidFlag	|= (1<<dwNo);
				pMonSingCIXL->dwFreshTime[dwNo/5] = indw(MREG_Y2KSECS);
			}
		}		
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteMCI
//	函数功能 : 保存表计测量点上月冻结电量数据(上一结算日)
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,DWORD dwNo,DWORD dwCI
///////////////////////////////////////////////////////////////
void mpWriteMCI(WORD wMPNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 * pMonCIXL;
TSingMPCI2 *pMonSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI;
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
WORD wNo;
  
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMonCIXL=&p->mpData1[wNo].MonCIXL;
		pMonCIXL->CI[dwNo]			= dwCI;
		pMonCIXL->FlagCIValid[dwI] |= (1<<dwJ);
		if(dwNo < 20)
			pMonCIXL->dwCIFreshTM[dwNo/5]	= indw(MREG_Y2KSECS);
	}
#if(MAX_ZBMULTIMETER_NUM)
	//三相用户(江苏用户要求取上一结算日电量)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pVipMonCIXL;
		if(dwNo>=MAX_VIPDD_NUM)
			return;	
		pVipMonCIXL	= &p->mpVipMetData1[wNo].MonVipMPCIXL;
		pVipMonCIXL->CI[dwNo]			= dwCI;
		pVipMonCIXL->dwValidFlag[dwNo/32] |= (1<<(dwNo & 0x1F));
		if(dwNo < 20)
			pVipMonCIXL->dwCIFreshTime[dwNo/5]	= indw(MREG_Y2KSECS);
	}
#endif
	if(dwNo >= MAX_SIGDD_NUM)
		return;
	pMonSingCIXL->CI[dwNo]		= dwCI;
	pMonSingCIXL->dwValidFlag	|= (1<<dwNo);
	pMonSingCIXL->dwFreshTime[dwNo/5]	= indw(MREG_Y2KSECS);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadCI
//	函数功能 : 读测量点实时电量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月8日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				DWORD *pCI
///////////////////////////////////////////////////////////////
BOOL mpReadCI(WORD wMPNo,DWORD dwNo,DWORD *pCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL;
TSingMPCI2 *pSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI;
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pCIXL	= &p->mpData1[wNo].RCIXL;
		*pCI	= pCIXL->CI[dwNo];
		return ((pCIXL->FlagCIValid[dwI]&(1<<dwJ)) != 0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pVipCIXL;
		pVipCIXL=&p->mpVipMetData1[wNo].RVipMPCIXL;
		if(dwNo >= MAX_VIPDD_NUM)
			return FALSE;
		*pCI	= pVipCIXL->CI[dwNo];
		return ((pVipCIXL->dwValidFlag[dwI]&(1<<dwJ)) != 0);
	}
#endif
	if(dwNo >= MAX_SIGDD_NUM)
		return FALSE;
	*pCI	= pSingCIXL->CI[dwNo];	
	return ((pSingCIXL->dwValidFlag&(1<<dwNo)) != 0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadMCI
//	函数功能 : 终端存储的月冻结数据(月末表计日冻结数据)
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,DWORD dwNo,DWORD dwCI
///////////////////////////////////////////////////////////////
BOOL mpReadMCI(WORD wMPNo,DWORD dwNo,DWORD *pCI)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pMonCIXL;
TSingMPCI2 *pMonSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI;
DWORD dwI=dwNo/32;	
DWORD dwJ=dwNo%32;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMonCIXL=&p->mpData1[wNo].MonCIXL;
		*pCI	= pMonCIXL->CI[dwNo];
		return ((pMonCIXL->FlagCIValid[dwI]&(1<<dwJ)) != 0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pMonVipCIXL;
		pMonVipCIXL=&p->mpVipMetData1[wNo].MonVipMPCIXL;
		if(dwNo >= MAX_VIPDD_NUM)
			return FALSE;
		*pCI	= pMonVipCIXL->CI[dwNo];
		if((pMonVipCIXL->dwValidFlag[dwI]&(1<<dwJ)) != 0)
			return TRUE;
	}
#endif
	if(dwNo >= MAX_SIGDD_NUM)
		return FALSE;
	*pCI	= pMonSingCIXL->CI[dwNo];
	return ((pMonSingCIXL->dwValidFlag & (1<<dwNo)) != 0);	
}

BOOL mpReadAI(WORD wMPNo,DWORD dwNo,long *pAI)
{
TMPSData *p=gMPSData;
TMPYC2 *pMPAI;
TSingMPYC2 *pSingMPAI;
WORD wNo=MP2PubDev(wMPNo);
	
	if(wNo < MAX_MULTIMETER_NUM)
	{//公变用户
		pMPAI	= &p->mpData2[wNo].AI;
		*pAI	= pMPAI->YC[dwNo];
		if(dwNo > 29)
			return FALSE;
		return ((pMPAI->dwFlagValid & (1<<dwNo))!=0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo=MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{//25~28//视在功率	
		TVipMPYC2 *pVipMPAI;
		pVipMPAI=&p->mpVipMetData1[wNo].VipAI;
		//点号
		if ((dwNo>=25) && (dwNo<=28))
			dwNo	= dwNo-6;
		else if(dwNo >= 18)
			return FALSE;		
		*pAI	= pVipMPAI->YC[dwNo];		
		return ((pVipMPAI->dwFlagValid & (1<<dwNo))!=0);
	}
#endif
	if(dwNo > 6)
		return FALSE;
	pSingMPAI=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPAI;
	if(dwNo%3 == 0)
		*pAI	= pSingMPAI->YC[dwNo/3];
	else
		return FALSE;
	return ((pSingMPAI->dwFlagValid & (1<<dwNo))!=0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteXL
//	函数功能 : 保存当前需量数据
//	处理过程 : 
//	备    注 : 0~4正有、5~9反有、10~14正无、15~19反无
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				TXL *pXL
///////////////////////////////////////////////////////////////
void mpWriteXL(WORD wMPNo,DWORD dwNo,TXL *pXL)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL;
TMPCIXL2 *pDCIXL;
DWORD dwTime=Time2Sec(&pXL->Time);
WORD wNo;
BYTE byTNo=0;
TMP *pMP=pGetMP(wMPNo);

	//公变考核测量点
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
	    if(dwNo>=MAX_XL_NUM) 
			return;
		else
			byTNo=(BYTE)dwNo/5;
		pCIXL	= &p->mpData1[wNo].RCIXL;
		pDCIXL	= &p->mpData1[wNo].DCIXL[0];
		//当前需量
		if(dwNo == 0)
		{
			if((pCIXL->XL[dwNo].dwValue)&&(pCIXL->XL[dwNo].dwTime)&&(pCIXL->dwFlagXLValid&(1<<dwNo))
				&&(pXL->dwValue==0)&&(dwTime==0)&&(p->mpData1[wNo].byXLclean == 0))
				mpCSGWriteERD2(2,wNo,indw(MREG_Y2KSECS));
		}

		pCIXL->XL[dwNo].dwValue	= pXL->dwValue;
		pCIXL->XL[dwNo].dwTime	= dwTime;
		pCIXL->dwFlagXLValid	|= (1<<dwNo);
		pCIXL->dwXLFreshTM[byTNo]	= indw(MREG_Y2KSECS);
		//日需量(预置)(目前非载波表用实时冻结冻)
		if((pDCIXL->dwFlagXLValid & (1<<dwNo)) == 0)
		{//日需量(预置)
			pDCIXL->XL[dwNo].dwValue= pXL->dwValue;
			pDCIXL->XL[dwNo].dwTime	= dwTime;
			pDCIXL->dwFlagXLValid	 |= (1<<dwNo);
			pDCIXL->dwXLFreshTM[byTNo]	= indw(MREG_Y2KSECS);
		}	
	}
#if(MAX_ZBMULTIMETER_NUM)
	//三相工商用户及重点用户
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pVipMPCIXL2;
		TVipMPCIXL2 *pDVipMPCIXL2;
		TVipMPCIXL2 *pMVipMPCIXL2;
		if(dwNo>=MAX_VIPXL_NUM)
		    return;
		else
           	byTNo=(BYTE)dwNo/5;

		pVipMPCIXL2	= &p->mpVipMetData1[wNo].RVipMPCIXL;
		pDVipMPCIXL2= &p->mpVipMetData1[wNo].DVipMPCIXL[0];
		pMVipMPCIXL2= &p->mpVipMetData1[wNo].MonVipMPCIXL;
		//当前需量
		pVipMPCIXL2->XL[dwNo].dwValue	= pXL->dwValue;
		pVipMPCIXL2->XL[dwNo].dwTime	= dwTime;
		pVipMPCIXL2->dwXLValidFlag|= (1<<dwNo);
		pVipMPCIXL2->dwXLFreshTime[byTNo]= indw(MREG_Y2KSECS);
		pMP	= pGetMP(wMPNo);
		if(!IsDlt645_07(pMP->Cfg.Met.wDrvID))
		{//97规约需量		
			if((pDVipMPCIXL2->dwXLValidFlag & (1<<dwNo)) == 0)			
			{//日需量(预置)
				pDVipMPCIXL2->XL[dwNo].dwValue	= pXL->dwValue;
				pDVipMPCIXL2->XL[dwNo].dwTime	= dwTime;
				pDVipMPCIXL2->dwXLValidFlag|= (1<<dwNo);
				pDVipMPCIXL2->dwXLFreshTime[byTNo]= indw(MREG_Y2KSECS);
			}		
		}
	}
#endif
}

BOOL mpReadXL(WORD wMPNo,DWORD dwNo,TXL *pXL)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		if(dwNo >= MAX_XL_NUM)
			return FALSE;
		pCIXL=&p->mpData1[wNo].RCIXL;
		pXL->dwValue	= pCIXL->XL[dwNo].dwValue;
		Sec2Time(pCIXL->XL[dwNo].dwTime,&pXL->Time);
		return ((pCIXL->dwFlagXLValid&(1<<dwNo)) != 0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo		= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pVipMPCIXL2;
		if (dwNo>=MAX_VIPXL_NUM)
			return FALSE;
        pVipMPCIXL2	= &p->mpVipMetData1[wNo].RVipMPCIXL;
		pXL->dwValue	= pVipMPCIXL2->XL[dwNo].dwValue;
		Sec2Time(pVipMPCIXL2->XL[dwNo].dwTime,&pXL->Time);
		return ((pVipMPCIXL2->dwXLValidFlag&(1<<dwNo)) != 0);
	}
#endif
	return FALSE;
}

void mpWriteDayXL(WORD wMPNo,DWORD dwNo,TXL *pXL)
{
#if(MAX_ZBMULTIMETER_NUM)
TMPSData *p=gMPSData;
TVipMPCIXL2 *pVipMPCIXL2;
WORD wNo;
BYTE byTNo;

	//三相工商用户及重点用户
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		if (dwNo>=MAX_VIPXL_NUM)
			return;
		else
           	byTNo=(BYTE)dwNo/5;
        pVipMPCIXL2	= &p->mpVipMetData1[wNo].DVipMPCIXL[0];
		pVipMPCIXL2->XL[dwNo].dwValue = pXL->dwValue;
		pVipMPCIXL2->XL[dwNo].dwTime = Time2Sec(&pXL->Time);
		pVipMPCIXL2->dwXLValidFlag |= (1<<dwNo);
		pVipMPCIXL2->dwXLFreshTime[byTNo]= indw(MREG_Y2KSECS);
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteMonXL
//	函数功能 : 保存表计上月冻结需量数据
//	处理过程 : 
//	备    注 : 0~4正有、5~9反有、10~14正无、15~19反无
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				TXL *pXL
///////////////////////////////////////////////////////////////
void mpWriteMonXL(WORD wMPNo,DWORD dwNo,TXL *pXL)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pMonCIXL;
DWORD dwTime=Time2Sec(&pXL->Time);
WORD wNo;
BYTE byNo;
	wNo		= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		if (dwNo>=MAX_XL_NUM) 
			return;
		byNo		= (BYTE)(dwNo/5);
		pMonCIXL	= &p->mpData1[wNo].MonCIXL;
		pMonCIXL->XL[dwNo].dwValue= pXL->dwValue;
		pMonCIXL->XL[dwNo].dwTime	= dwTime;
		pMonCIXL->dwFlagXLValid		|= (1<<dwNo);
		pMonCIXL->dwXLFreshTM[byNo]	= indw(MREG_Y2KSECS);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo		= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pMonVipMPCIXL2;
		if (dwNo>=MAX_VIPXL_NUM) 
			return;
		byNo=(BYTE)(dwNo/5);	
		pMonVipMPCIXL2= &p->mpVipMetData1[wNo].MonVipMPCIXL;
		pMonVipMPCIXL2->XL[dwNo].dwValue	= pXL->dwValue;
		pMonVipMPCIXL2->XL[dwNo].dwTime	= dwTime;
		pMonVipMPCIXL2->dwXLValidFlag|= 1<<dwNo;
		pMonVipMPCIXL2->dwXLFreshTime[byNo]= indw(MREG_Y2KSECS);
	}
#endif
}

BOOL mpReadMonXL(WORD wMPNo,DWORD dwNo,TXL *pXL)
{
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		if (dwNo>=MAX_XL_NUM) 
			return FALSE;
		pCIXL=&p->mpData1[wNo].MonCIXL;
		pXL->dwValue	= pCIXL->XL[dwNo].dwValue;
		Sec2Time(pCIXL->XL[dwNo].dwTime,&pXL->Time);
		return ((pCIXL->dwFlagXLValid&(1<<dwNo)) != 0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TVipMPCIXL2 *pVipMPCIXL2;
		if (dwNo>=MAX_VIPXL_NUM) 
			return FALSE;
		pVipMPCIXL2	= &p->mpVipMetData1[wNo].MonVipMPCIXL;
		pXL->dwValue	= pVipMPCIXL2->XL[dwNo].dwValue;
		Sec2Time(pVipMPCIXL2->XL[dwNo].dwTime,&pXL->Time);
		return ((pVipMPCIXL2->dwXLValidFlag&(1<<dwNo)) != 0);
	}
#endif
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpIsMFrzReqOver
//	函数功能 : 上月数据冻结是否已请求完毕
//	处理过程 : 根据抄读到的电表时间，判断是否超过
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月8日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL mpIsMFrzReqOver(WORD wMPNo)
{
TMPSData *p=gMPSData;
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		return ((p->mpData1[wNo].MonCIXL.FlagCIValid[0]&BIT0) != 0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		return ((p->mpVipMetData1[wNo].MonVipMPCIXL.dwValidFlag[0]&BIT0) != 0);
	}
#endif
	wNo	= (WORD)(wMPNo-MP_STARTNO);
	return ((p->mpSingData1[wNo].MSingMPCI.dwValidFlag & BIT0) != 0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpSetRxDFrzFlag
//	函数功能 : 接收数据冻结标识
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月8日
//	返 回 值 : void
//	参数说明 : BYTE byPortNo,
//				WORD wMPNo,
///////////////////////////////////////////////////////////////
void mpSetRxDFrzFlag(BYTE byPortNo,WORD wMPNo)
{//抄收到正向有功电能调用
TMPSData *p=gMPSData;
DWORD dwTime=(Time2Min(&gSysTime)/1440)*1440;

	dwTime	-= p->adwBCTime[byPortNo-1];		
	dwTime	/= 1440;
	if(dwTime >= MAX_BUCAI_DAYS)
		return;
	//数据标识有效
	if(dwTime)
	{
		if((p->abyBuCaiFlag[wMPNo-MP_STARTNO][dwTime/8] & (1<<(dwTime&0x07))) == 0)
		{//数据是否有更新的
			p->abySaveAcess[(wMPNo-MP_STARTNO)/8]	|= (1<<((wMPNo-MP_STARTNO)&0x07));
		}
	}
	p->abyBuCaiFlag[wMPNo-MP_STARTNO][dwTime/8]	|= (1<<(dwTime&0x07));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteXB
//	函数功能 : 保存测量点谐波数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				long nAI
///////////////////////////////////////////////////////////////
#define MAX_XBMM				6*19
void mpWriteXB(WORD wMPNo,DWORD dwNo,long nAI)
{
TMPSData *p=gMPSData;
TMPAIDaySta *pDayAI;
TMPAIMonSta *pMonAI;
TMPYC2 *pAI;
DWORD dwTmp=0xFF,dwTmp2=0;
WORD wNo=MP2PubDev(wMPNo);

	if(wNo >= MAX_MULTIMETER_NUM)
		return;
	if (dwNo>=ArraySize(pAI->XB) )
	{//超出的谐波不存
		return;
	}
	pDayAI	= &p->mpData1[wNo].AIDaySta;
	pMonAI  = &p->mpData1[wNo].AIMonSta;
	pAI		= &p->mpData2[wNo].AI;

	pAI->XB[dwNo]	= (WORD)nAI;
	pAI->dwFreshTM	= indw(MREG_Y2KSECS);
	pAI->FlagXBValid[dwNo/32]	|= (1<<dwNo%32);
	if(nAI < 0)
		nAI	= -nAI;

	if(dwNo < 3)
	{//总谐波电压含有率最大值
		dwTmp	= dwNo+3;
		if(dwTmp >= MAX_XBMM)
		{
			return;
		}
		if((pDayAI->XBMM[dwTmp].dwVal < (DWORD)nAI)
			|| (pDayAI->XBMM[dwTmp].dwTime == 0 ) )
		{
			pDayAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
			pDayAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
		}
		if((pMonAI->XBMM[dwTmp].dwVal < (DWORD)nAI) 
			|| (pMonAI->XBMM[dwTmp].dwTime == 0) )
		{
			pMonAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
			pMonAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
		}
		return;
	}
	else if(dwNo >= 3 && dwNo < 6)
	{//总谐波电流最大值
		dwTmp	= dwNo - 3;
		if(dwTmp >= MAX_XBMM)
		{
			return;
		}
		if((pDayAI->XBMM[dwTmp].dwVal < (DWORD)nAI)
			|| (pDayAI->XBMM[dwTmp].dwTime == 0 ))
		{
			pDayAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
			pDayAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
		}
		if((pMonAI->XBMM[dwTmp].dwVal < (DWORD)nAI) 
			|| (pMonAI->XBMM[dwTmp].dwTime == 0 ))
		{
			pMonAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
			pMonAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
		}
		return;
	}
	else if( dwNo >= 6 )
	{//2-19次
		dwTmp	= (dwNo-6)%12;
		dwTmp2	= (dwNo-6)/12+1;
		if(dwTmp>=3&&dwTmp<6)
		{//谐波电流最大值
			dwTmp	= dwTmp2*6+dwTmp-3;
			if(dwTmp >= MAX_XBMM)
			{
				return;
			}
			if(pDayAI->XBMM[dwTmp].dwVal < (DWORD)nAI || pDayAI->XBMM[dwTmp].dwTime==0 )
			{
				pDayAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
				pDayAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
			}
			if(pMonAI->XBMM[dwTmp].dwVal < (DWORD)nAI || pMonAI->XBMM[dwTmp].dwTime==0 )
			{
				pMonAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
				pMonAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
			}
			return;
		}
		else if(dwTmp >= 6)
		{//谐波电压含有率最大值
			
			dwTmp	= dwTmp2*6+dwTmp-3;
			if(dwTmp >= MAX_XBMM)
			{
				return;
			}
			if(pDayAI->XBMM[dwTmp].dwVal < (DWORD)nAI || pDayAI->XBMM[dwTmp].dwTime==0 )
			{
				pDayAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
				pDayAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
			}
			if(pMonAI->XBMM[dwTmp].dwVal < (DWORD)nAI || pMonAI->XBMM[dwTmp].dwTime==0 )
			{
				pMonAI->XBMM[dwTmp].dwVal = (DWORD)nAI;
				pMonAI->XBMM[dwTmp].dwTime= indw(MREG_Y2KSECS);	
			}
			return;
		}
	}	
}

BOOL mpReadXB(WORD wMPNo,DWORD dwNo,long *pAI)
{
TMPSData *p=gMPSData;
TMPYC2 *pMPAI;
WORD wNo=MP2PubDev(wMPNo);	
	if(wNo < MAX_MULTIMETER_NUM)
	{//公变用户
		pMPAI	= &p->mpData2[wNo].AI;
		*pAI	= pMPAI->XB[dwNo];
		if(dwNo > 221)//12*18+6
			return FALSE;
		return ((pMPAI->FlagXBValid[dwNo/32] & (1<<dwNo%32))!=0);
	}
	return FALSE;
}


BOOL mpReadDMXB(WORD wMPNo,BYTE byType,DWORD dwNo,long *pnAI)
{//byType : 0 当日数据  1：当月数据
TMPSData *p=gMPSData;
TMPAIDaySta *pDayAI;
WORD wNo=MP2PubDev(wMPNo);
#if(MOS_MSVC)
WORD XB[6]={762,787,556,110,984,94};
#endif	
	if(wNo < MAX_MULTIMETER_NUM)
	{//公变用户
		if(byType == 0)
		{
			pDayAI	= &p->mpData1[wNo].AIDaySta;
	#if(MOS_MSVC)
			if(dwNo>99)
				*pnAI = 0;
			else
				*pnAI =XB[dwNo];
			return TRUE;
	#else
			*pnAI	= pDayAI->XBMM[dwNo].dwVal;
			if(dwNo >= MAX_XBMM)//6*19
				*pnAI = 0;
			return TRUE;
	#endif
		}
		else if(byType == 1)
		{
			pDayAI	= &p->mpData1[wNo].AIDaySta;
	#if(MOS_MSVC)
			if(dwNo>99)
				*pnAI = 0;
			else
				*pnAI =XB[dwNo];
			return TRUE;
	#else
			*pnAI	= pDayAI->XBMM[dwNo].dwVal;
			if(dwNo >= MAX_XBMM)//6*19
				*pnAI = 0;
			return TRUE;
	#endif
		}
	}	
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteDx
//	函数功能 : 保存测量点断相数据
//	处理过程 : 
//	备    注 : 0~3--断相次数,4~~7断相累计时间(分)
//8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数)
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				DWORD dwData
///////////////////////////////////////////////////////////////
void mpWriteDx(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
TMPSData *p=gMPSData;
TMPAIDaySta *pAIDaySta;
TMPAIMonSta *pAIMonSta;
TMPData1 *pMPData1;
WORD wNo=MP2PubDev(wMPNo);

	if(wNo < MAX_MULTIMETER_NUM)
	{
		pAIDaySta	= &p->mpData1[wNo].AIDaySta;
		pAIMonSta	= &p->mpData1[wNo].AIMonSta;
		pMPData1	= &p->mpData1[wNo];

		if((dwNo>=1) && (dwNo<=3)
			&&(pMPData1->Other[dwNo] != dwData)
			&&(pMPData1->dwFlagOther[dwNo/32]&(1<<(dwNo%32)))
			)
		{
			mpCSGWriteAlmARD2(wMPNo,(BYTE)(dwNo -1 +0x1D),indw(MREG_Y2KSECS),1);
		}

		pAIDaySta->Other[dwNo]	= dwData;
		pAIDaySta->dwFlagOther[dwNo/32] |= (1<<(dwNo%32)); 
		pAIMonSta->Other[dwNo]	= dwData;
		pAIMonSta->dwFlagOther[dwNo/32] |= (1<<(dwNo%32)); 
		pMPData1->Other[dwNo]	= dwData;
		pMPData1->dwFlagOther[dwNo/32]	|= (1<<(dwNo%32));
		return;
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo=MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TMPVipMetData1 *pVipMPData;
		pVipMPData=&p->mpVipMetData1[wNo];
		pVipMPData->Other[dwNo] = dwData;
	}
#endif
}
void mpWriteDxSySl(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
	mpWriteDx(wMPNo,dwNo,dwData);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadMDx
//	函数功能 : 读断相数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月8日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				DWORD *pdwData
///////////////////////////////////////////////////////////////
BOOL mpReadMDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData)
{//当月断相数据
TMPSData *p=gMPSData;
TMPAIMonSta *pMPAIMonSta;
WORD wNo=MP2PubDev(wMPNo);
	
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMPAIMonSta=&p->mpData1[wNo].AIMonSta;
		*pdwData	= pMPAIMonSta->Other[dwNo];
		return ((pMPAIMonSta->dwFlagOther[dwNo/32]&(1<<(dwNo%32))) != 0);
	}
	return FALSE;
}
BOOL mpReadDDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData)
{//当日断相数据
TMPSData *p=gMPSData;
TMPAIDaySta *pMPAIDaySta;
WORD wNo=MP2PubDev(wMPNo);
	
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMPAIDaySta=&p->mpData1[wNo].AIDaySta;
		*pdwData	= pMPAIDaySta->Other[dwNo];
		return ((pMPAIDaySta->dwFlagOther[dwNo/32]&(1<<(dwNo%32))) != 0);
	}
	return FALSE;
}

BOOL mpReadDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData)
{//
TMPSData *p=gMPSData;
TMPData1 *pMPData1;
WORD wNo=MP2PubDev(wMPNo);
	
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMPData1=&p->mpData1[wNo];
		*pdwData	= pMPData1->Other[dwNo];
		return ((pMPData1->dwFlagOther[dwNo/32]&(1<<(dwNo%32))) != 0);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo=MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		TMPVipMetData1 *pVipMPData;
		pVipMPData=&p->mpVipMetData1[wNo];
		*pdwData	= pVipMPData->Other[dwNo];
		return TRUE;
	}
#endif
	return FALSE;
}

BOOL mpReadDxSySl(BYTE byType,WORD wMPNo,DWORD dwNo,DWORD *pdwData)
{
	if(0 == byType)//日
		mpReadDDx(wMPNo,dwNo,pdwData);
	else //月
		mpReadMDx(wMPNo,dwNo,pdwData);
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteMetCfg
//	函数功能 : 从电表中读取的一些参数
//	处理过程 : 
//	备    注 : 0自动抄表日、1~2当前电表常数、3~10时段参数、11~12起始电度 13自动抄表日2 14自动抄表日3 15~16电能表互感器变更
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				DWORD dwPara
///////////////////////////////////////////////////////////////
void mpWriteMetCfg(WORD wMPNo,DWORD dwNo,DWORD dwPara)
{
TMPSData *p=gMPSData;
TMetPara *pMetPara=&p->MetPara[wMPNo-MP_STARTNO];

#if(MD_CSG2015)
	if(dwNo && (dwNo < 3))
	{//脉冲常数
		if((pMetPara->MPPara[dwNo] != dwPara)
			&&(pMetPara->dwValidFlag & (1<<dwNo)))
		{
			DWORD Para[4];	
			if(pMetPara->dwValidFlag & BIT1)
				Para[0]	= pMetPara->MPPara[1];
			else
				Para[0]	= 0xFFFFFFFF;
			if(pMetPara->dwValidFlag & BIT2)
				Para[1]	= pMetPara->MPPara[2];
			else
				Para[1]	= 0xFFFFFFFF;

			Para[2]		= Para[0];
			Para[3]		= Para[1];
			if(dwNo == 1)
				Para[2]	= dwPara;	
			else
				Para[3]	= dwPara;	
			mpCSGWriteAlmARD6(wMPNo,0x37,Para);		
		}			
	}
	if((dwNo > 2) && (dwNo < 11))
	{
		if((pMetPara->MPPara[dwNo] != dwPara)
			&&(pMetPara->dwValidFlag	& (1<<dwNo)))
			p->abySegBG[(wMPNo-MP_STARTNO)/8]	|= 1<<((wMPNo-MP_STARTNO)&0x07);
		if((dwNo == 10)
			&&(p->abySegBG[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07))))
		{			
			mpCSGWriteAlmARD1(wMPNo,54,1);		
			p->abySegBG[(wMPNo-MP_STARTNO)/8] &=  ~(1<<((wMPNo-MP_STARTNO)&0x07));
		}
	}
	if((dwNo == 15)||(dwNo == 16))
	{//互感器
		if((pMetPara->MPPara[dwNo] != dwPara)
			&&(pMetPara->dwValidFlag & (1<<dwNo)))
		{
			WORD Para[4];
			if(pMetPara->dwValidFlag & (1<<16))
				Para[0]	= (WORD)pMetPara->MPPara[16];
			else
				Para[0]	= 0xFFFF;
			if(pMetPara->dwValidFlag & (1<<15))
				Para[1]	= (WORD)pMetPara->MPPara[15];
			else
				Para[1]	= 0xFFFF;

			Para[2]		= Para[0];
			Para[3]		= Para[1];
			if(dwNo == 16)
				Para[2]	= (WORD)dwPara;	
			else
				Para[3]	= (WORD)dwPara;	
			mpCSGWriteAlmARD5(wMPNo,0x38,Para);		
		}		
	}
#endif
	pMetPara->MPPara[dwNo]	= dwPara;
	pMetPara->dwValidFlag	|= (1<<dwNo);
}

BOOL mpReadMetCfg(WORD wMPNo,DWORD dwNo,DWORD *pdwPara)
{
TMPSData *p=gMPSData;
TMetPara *pMetPara=&p->MetPara[wMPNo-MP_STARTNO];

	*pdwPara	= pMetPara->MPPara[dwNo];
	return (pMetPara->dwValidFlag & (1<<dwNo));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpClearDx
//	函数功能 : 清测量点断相数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月9日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL mpClearDx(WORD wMPNo)
{//清断相数据
TMPSData *p=gMPSData;
TMPAIMonSta *pMPAIMonSta;
TMPStatus *pMPStatus;
WORD wNo=MP2PubDev(wMPNo);

	if(wNo >= MAX_MULTIMETER_NUM)
		return FALSE;
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	pMPAIMonSta	= &p->mpData1[wNo].AIMonSta;
	memset( pMPAIMonSta->Other, 0, sizeof(DWORD)*16 );
	pMPStatus->dwAlmFlag &= ~((1<<ALMNO_DX)|(1<<(ALMNO_DX+1))|(1<<(ALMNO_DX+2)));//清判断断相标志
	return TRUE;
}

static BOOL _mpReadPubCJTime(WORD wMPNo,DWORD dwNo,DWORD *pdwTime)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);

	if(dwNo < 4)
	{//电量刷新时间
		*pdwTime	= p->mpData1[wNo].RCIXL.dwCIFreshTM[dwNo];
		return ((p->mpData1[wNo].RCIXL.FlagCIValid[0] & (1<<(dwNo*5))) != 0);
	}
	else if(dwNo < 8)
	{//需量
		*pdwTime	= p->mpData1[wNo].RCIXL.dwXLFreshTM[dwNo-4];
		return ((p->mpData1[wNo].RCIXL.dwFlagXLValid & (1<<((dwNo-4)*5))) != 0);
	}
	else if(dwNo == 8)
	{//遥测刷新时间
		*pdwTime	= p->mpData2[wNo].AI.dwFreshTM;
		return (p->mpData2[wNo].AI.dwFlagValid != 0);
	}
	else if(dwNo < 13)
	{//上月电量刷新时间
		*pdwTime	= p->mpData1[wNo].MonCIXL.dwCIFreshTM[dwNo];
		return ((p->mpData1[wNo].MonCIXL.FlagCIValid[0] & (1<<((dwNo-9)*5))) != 0);
	}
	else if(dwNo < 17)
	{//需量
		*pdwTime	= p->mpData1[wNo].MonCIXL.dwXLFreshTM[dwNo-4];
		return ((p->mpData1[wNo].MonCIXL.dwFlagXLValid & (1<<((dwNo-13)*5))) != 0);
	}
	return FALSE;
}

#if(MAX_ZBMULTIMETER_NUM)
static BOOL _mpReadVipCJTime(WORD wMPNo,DWORD dwNo,DWORD *pdwTime)
{
TMPSData *p=gMPSData;
WORD wNo=MP2VipDev(wMPNo);

	if(dwNo < 4)
	{//电量刷新时间
		*pdwTime	= p->mpVipMetData1[wNo].RVipMPCIXL.dwCIFreshTime[dwNo];
		return ((p->mpVipMetData1[wNo].RVipMPCIXL.dwValidFlag[0] & (1<<(dwNo*5))) != 0);
	}
	else if(dwNo < 8)
	{//需量
		*pdwTime	= p->mpVipMetData1[wNo].RVipMPCIXL.dwXLFreshTime[dwNo-4];
		return ((p->mpVipMetData1[wNo].RVipMPCIXL.dwXLValidFlag & (1<<((dwNo-4)*5))) != 0);
	}
	else if(dwNo == 8)
	{//遥测刷新时间
		*pdwTime	= p->mpVipMetData1[wNo].VipAI.dwFreshTM;
		return (p->mpVipMetData1[wNo].VipAI.dwFlagValid != 0);
	}
	else if(dwNo < 13)
	{//上月电量刷新时间
		*pdwTime	= p->mpVipMetData1[wNo].MonVipMPCIXL.dwCIFreshTime[dwNo];
		return ((p->mpVipMetData1[wNo].MonVipMPCIXL.dwValidFlag[0] & (1<<((dwNo-9)*5))) != 0);
	}
	else if(dwNo < 15)
	{//需量
		*pdwTime	= p->mpVipMetData1[wNo].MonVipMPCIXL.dwXLFreshTime[dwNo-4];
		return ((p->mpVipMetData1[wNo].MonVipMPCIXL.dwXLValidFlag & (1<<((dwNo-13)*5))) != 0);
	}
	return FALSE;
}
#endif

static BOOL _mpReadSigCJTime(WORD wMPNo,DWORD dwNo,DWORD *pdwTime)
{
TMPSData *p=gMPSData;

	if(dwNo < 2)
	{//电量刷新时间
		*pdwTime	= p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.dwFreshTime[0];
		return ((p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.dwValidFlag&BIT0) != 0);
	}
	else if(dwNo == 8)
	{//遥测
		*pdwTime	= p->mpSingData1[wMPNo-MP_STARTNO].RSingMPAI.dwFreshTM;
		return (p->mpSingData1[wMPNo-MP_STARTNO].RSingMPAI.dwFlagValid != 0);
	}
	else if((dwNo >= 9)&&(dwNo < 11))
	{//上月电量刷新时间
		*pdwTime	= p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI.dwFreshTime[0];		
		return ((p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI.dwValidFlag&BIT0) != 0);
	}
	else if((dwNo > 20) && (dwNo < 28))
	{//预付费采集时间
		//20-通断电抄表时间 21-预付费抄表时间 22- 开盖次数抄表时间 24-时段编程次数抄表时间
		*pdwTime	= p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI.dwPrepaidFreshTime[dwNo-20];
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadCJTime
//	函数功能 : 读测量点实时数据采集时间
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月18日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,0~3 实时电量采集时间(正有、反有、正无、反无)
//							4~7 实时需量量采集时间(正有、反有、正无、反无)
//							8-遥测刷新时间 9~12上月电量采集时间(正有、反有、正无、反无)
//							13~16上月需量采集时间(正有、反有、正无、反无)
//							..
//							20~27-预付费采集时间(20-通断电抄表时间 21-预付费抄表时间 22- 开盖次数抄表时间 24-时段编程次数抄表时间)
//				DWORD *pdwTime
///////////////////////////////////////////////////////////////
BOOL mpReadCJTime(WORD wMPNo,DWORD dwNo,DWORD *pdwTime)
{
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		if(dwNo < 20)
			return _mpReadPubCJTime(wMPNo,dwNo,pdwTime);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		if(dwNo < 20)
			return _mpReadVipCJTime(wMPNo,dwNo,pdwTime);
	}
#endif
	return _mpReadSigCJTime(wMPNo,dwNo,pdwTime);
}

static void _mpWritePubOther(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);
DWORD pData[6] = {0};
#if(MD_CSG2015)
	if(dwNo == 2)
		p->mpData1[wNo].byXLclean = 0;
	if((dwNo == 0)
		&&(p->mpData1[wNo].ValidMetData[dwNo/8] & (1<<(dwNo&0x07)))
		&&(p->mpData1[wNo].MetData[dwNo] != dwData)
		)
	{//电表编程时间变化
		p->mpData1[wNo].MetData[dwNo]	= dwData;
		mpCSGWriteAlmARD2(wMPNo,53,indw(MREG_Y2KSECS),1);
	}
	else if((dwNo == 2)
		&&(p->mpData1[wNo].ValidMetData[dwNo/8] & (1<<(dwNo&0x07)))
		&&(p->mpData1[wNo].MetData[dwNo] != dwData)
		)
	{//需量清0次数变化
		p->mpData1[wNo].MetData[dwNo]	= dwData;
		mpCSGWriteAlmARD7(wMPNo,0x31);
		p->mpData1[wNo].byXLclean = 1;
	}
	else if((dwNo == 12)
		&&(p->mpData1[wNo].ValidMetData[dwNo/8] & (1<<(dwNo&0x07)))
		&&((p->mpData1[wNo].MetData[dwNo]^dwData)&BIT4)
		)
	{//继电器变位
		p->mpData1[wNo].MetData[dwNo]	= dwData;
		mpCSGWriteAlmARD12(wMPNo,59);
	}
	else if((dwNo == 21)
		&&(p->mpData1[wNo].ValidMetData[dwNo/8] & (1<<(dwNo&0x07)))
		&&(p->mpData1[wNo].MetData[dwNo]!= dwData))
	{//校时记录
		p->mpData1[wNo].MetData[dwNo]	= dwData;
		mpCSGWriteERD9CaliTime(wMPNo,dwData);
	}
	else if((dwNo == 18)
		&&(p->mpData1[wNo].ValidMetData[dwNo/8] & (1<<(dwNo&0x07)))
		&&(p->mpData1[wNo].MetData[dwNo]!= dwData))
	{//电表清零

		p->mpData1[wNo].MetData[dwNo]	= dwData;
		pData[0] = indw(MREG_Y2KSECS);
		pData[1] = dwData;
		mpCSGWriteERD3(0x0f,wMPNo,pData);
	}
	if ((dwNo>=13) && (dwNo<=15))
	{		
		if((!(dwData & BIT0)) && (p->mpData1[wNo].MetData[dwNo]&BIT0))
		{//失压恢复
			mpCSGWriteAlmARD2(wMPNo,(BYTE)(dwNo -13 +0x16),indw(MREG_Y2KSECS),0);
		}
		if((!(dwData & BIT3)) && (p->mpData1[wNo].MetData[dwNo]&BIT3))
		{//失流恢复
			mpCSGWriteAlmARD2(wMPNo,(BYTE)(dwNo -13 +0x13),indw(MREG_Y2KSECS),0);
		}
		if((!(dwData & BIT6)) && (p->mpData1[wNo].MetData[dwNo]&BIT6))
		{//潮流反向恢复
			mpCSGWriteAlmARD2(wMPNo,(BYTE)(dwNo -13 +0x0D),indw(MREG_Y2KSECS),0);
		}
		if((!(dwData & BIT7)) && (p->mpData1[wNo].MetData[dwNo]&BIT7))
		{//断相恢复
			mpCSGWriteAlmARD2(wMPNo,(BYTE)(dwNo -13 +0x1D),indw(MREG_Y2KSECS),0);
		}		
	}
	#if(MT_MODULE != MT_DF6203_JZQ)
	if((dwNo>=26) && (dwNo<=28)
		&&(p->mpData1[wNo].ValidMetData[dwNo/8] & (1<<(dwNo&0x07)))
		&&(p->mpData1[wNo].MetData[dwNo] != dwData)	
		)
	{
		mpCSGWriteAlmARD2(wMPNo,(BYTE)(dwNo -26 +0x1A),indw(MREG_Y2KSECS),1);		
	}
	#endif
#endif
	p->mpData1[wNo].MetData[dwNo]	= dwData;
	p->mpData1[wNo].ValidMetData[dwNo/8]	|= (1<<(dwNo&0x07));
	if(dwNo == 11)
	{
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
		if(Var.AppCfg.byUserID != MAR_SHAN_DONG)
		{//电流反向
			mpIerrPolarDaemon(wMPNo,0);
			mpIerrPolarDaemon(wMPNo,1);
			mpIerrPolarDaemon(wMPNo,2);
		}
#endif
	}
	else if(dwNo == 16)
	{//逆相序
		//mpErrPhaseDaemon(wMPNo);
	}
}

#if(MAX_ZBMULTIMETER_NUM)
static void _mpWriteVipOther(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
TMPSData *p=gMPSData;
WORD wNo=MP2VipDev(wMPNo);
WORD wNo2=VipOtherTab[dwNo];

	if(dwNo	== 6)
	{//电表时间
		p->mpVipMetData1[wNo].dwMetTime		= dwData;
		p->mpVipMetData1[wNo].wValidFlag	|= BIT15;
	}	
	if(wNo2 > 31)
		return;
	if(wNo2 < 8)
	{
		p->mpVipMetData1[wNo].awMetStatus[wNo2]	= (WORD)dwData;			
	}
	else
	{
#if(MD_CSG2015)
		if((dwNo == 0)
			&&(p->mpVipMetData1[wNo].OtherEx[wNo2-8] != dwData)
			&&(p->mpVipMetData1[wNo].wValidFlag & (1<<wNo2))
			)
		{//电表编程时间变化
			p->mpVipMetData1[wNo].OtherEx[wNo2-8]	= dwData;	
			mpCSGWriteAlmARD2(wMPNo,53,indw(MREG_Y2KSECS),1);
		}
#endif
		p->mpVipMetData1[wNo].OtherEx[wNo2-8]	= dwData;				
	}
	p->mpVipMetData1[wNo].wValidFlag		|= (1<<wNo2);
}
#endif

static void _mpSigWriteOther(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
TMPSData *p=gMPSData;
WORD wNo=SigOtherTab[dwNo];

	if(dwNo	== 6)
	{//电表时间
		p->mpSingData1[wMPNo-MP_STARTNO].dwMetTime	= dwData;
		p->mpSingData1[wMPNo-MP_STARTNO].wValidFlag	|= BIT15;
	}
	if((wNo >= 8)&&(wNo <= 10))
	{
		p->mpSingData1[wMPNo-MP_STARTNO].dwdiffTime[wNo-8]= dwData;
		p->mpSingData1[wMPNo-MP_STARTNO].wValidFlag		|= (1<<wNo);
	}
	if(wNo > 31)
		return;
	p->mpSingData1[wMPNo-MP_STARTNO].awMetStatus[wNo]= (WORD)dwData;
	p->mpSingData1[wMPNo-MP_STARTNO].wValidFlag		|= (1<<wNo);
}

/**************************************************************
 *	函 数 名 : mpWriteOther
 *	函数功能 : 写表的一些特殊数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月17日
 *	返 回 值 : void
 *	参数说明 : WORD wMPNo,
//				DWORD dwNo, 0--最近一次编程时间、1--最近一次编程次数
//				2--最近一次需量清零时间、3--最近一次需量清零次数
//				4--电表状态字（时钟电池电压(内部)），5--电网状态字，6--电表时间(相对于2000年的秒数)
//				7--电池工作时间,8--周休日状态字,9--剩余电量、10~16新645规约电表状态字
//				17--电表清零时间(相对于2000年的秒数)，18-电表清零次数
//				19-电表事件清零时间(相对于2000年的秒数)，20-电表事件清零次数
//				21-电表最近校时时间(相对于2000年的秒数)，22-电表校时次数,23-电表校时前时间(相对于2000年的秒数)
//				24-时段表编程总次数，25-最近一次时段表编程时间 26~28 ABC过压总次数
//				DWORD dwData
**************************************************************/
void mpWriteOther(WORD wMPNo,DWORD dwNo,DWORD dwData)
{
WORD wNo;
#if(MD_CSG2015)
	if(dwNo == 6)
		mpCSGTimeErrDaemon(wMPNo,dwData);
	else if(dwNo == 10)//电能表时钟电池异常监控
		mpCSGBatErrDaemon(wMPNo,dwData);	
#endif
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		_mpWritePubOther(wMPNo,dwNo,dwData);
		return;
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		_mpWriteVipOther(wMPNo,dwNo,dwData);
		return;
	}
#endif
	_mpSigWriteOther(wMPNo,dwNo,dwData);
}

static BOOL _mpPubReadOther(WORD wMPNo,DWORD dwNo,DWORD *pData)
{
TMPSData *p=gMPSData;
TMPData1 *pMPData1;
WORD wNo=MP2PubDev(wMPNo);

	pMPData1	= &p->mpData1[wNo];
	*pData		= pMPData1->MetData[dwNo];
	return ((pMPData1->ValidMetData[dwNo/8] & (1<<(dwNo&0x07))) != 0);
}

#if(MAX_ZBMULTIMETER_NUM)
static BOOL _mpVipReadOther(WORD wMPNo,DWORD dwNo,DWORD *pData)
{
TMPSData *p=gMPSData;
WORD wNo=MP2VipDev(wMPNo);
WORD wNo2=VipOtherTab[dwNo];

	if(dwNo == 6)
	{//电表时间
		*pData	= p->mpVipMetData1[wNo].dwMetTime;	
		return ((p->mpVipMetData1[wNo].wValidFlag & BIT15) != 0);
	}
	if(wNo2 > 31)
		return FALSE;
	if ((wNo2>=10) && (wNo2<=12))
	{
		*pData = p->mpVipMetData1[wNo].OtherEx[wNo2-8];				
		return ((p->mpVipMetData1[wNo].wValidFlag & (1<<wNo2)) != 0);
	}
	*pData	= p->mpVipMetData1[wNo].awMetStatus[wNo2];	
	return ((p->mpVipMetData1[wNo].wValidFlag & (1<<wNo2)) != 0);
}
#endif

static BOOL _mpSigReadOther(WORD wMPNo,DWORD dwNo,DWORD *pData)
{
TMPSData *p=gMPSData;
TMPSingData1 *pSingMPData=&p->mpSingData1[wMPNo-MP_STARTNO];
WORD wNo=SigOtherTab[dwNo];

	if(dwNo == 6)
	{//电表时间
		*pData	= pSingMPData->dwMetTime;	
		return ((pSingMPData->wValidFlag & BIT15) != 0);
	}
	if(wNo > 31)
		return FALSE;
	if ((wNo >= 8) && (wNo <= 10))
	{
		*pData = pSingMPData->dwdiffTime[wNo-8];
		return ((pSingMPData->wValidFlag &(1<<wNo)) != 0);
	}
	*pData		= pSingMPData->awMetStatus[wNo];
	return ((pSingMPData->wValidFlag & (1<<wNo)) != 0);
}

/**************************************************************
 *	函 数 名 : mpReadOther
 *	函数功能 : 读测量点一些数据特殊
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月16日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wMPNo,
//				DWORD dwNo,
//				DWORD dwNo, 0--最近一次编程时间、1--最近一次编程次数
//				2--最近一次需量清零时间、3--最近一次需量清零次数
//				4--电表状态字（时钟电池电压(内部)），5--电网状态字，6--电表时间(相对于2000年的秒数)
//				7--电池工作时间,8--周休日状态字,9--剩余电量、10~16新645规约电表状态字
//				17--电表清零时间(相对于2000年的秒数)，18-电表清零次数
//				19-电表事件清零时间(相对于2000年的秒数)，20-电表事件清零次数
//				21-电表最近校时时间(相对于2000年的秒数)，22-电表校时次数,23-电表校时前时间(相对于2000年的秒数)
//				24-时段表编程总次数，25-最近一次时段表编程时间
//				DWORD *pData
**************************************************************/
BOOL mpReadOther(WORD wMPNo,DWORD dwNo,DWORD *pData)
{
WORD wNo;

	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
		return _mpPubReadOther(wMPNo,dwNo,pData);
#if(MAX_ZBMULTIMETER_NUM)		
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
		return _mpVipReadOther(wMPNo,dwNo,pData);
#endif
	return _mpSigReadOther(wMPNo,dwNo,pData);
}

#if(MD_CSG2015)
static void mpCSGVHgSta(WORD wMPNo,DWORD dwAddMins)
{//南网电压合格率越限统计
TMPSData *p=gMPSData;
WORD wMinV,wMaxV,wUpHgV,wDownHgV,wVRated;
BYTE byI,byRun=0,byUp=0,byDwn=0,byHg=0;
WORD wNo=MP2PubDev(wMPNo);
TMPData1 *pMPData1;
TMPData2 *pMPData2;
long nYC;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);

	if((wNo >= MAX_MULTIMETER_NUM) || (NULLP == pCfg))
		return;
	pMPData1= &p->mpData1[wNo];
	pMPData2= &p->mpData2[wNo];
	if(pCfg->wV_Rated == 0)
	{
		if(MTP_JC == MJC_34_220)
			wVRated = 22000;
		else if(MTP_JC == MJC_34_57)
			wVRated = 5770;
		else if(MTP_JC == MJC_33)
			wVRated = 10000;
	}
	else
		wVRated = pCfg->wV_Rated;
	wMinV	= (WORD)((wVRated*78)/100);
	wMaxV	= (WORD)((wVRated*130)/100);
	//计算合格电压上下限
	if(pCfg->wV_MaxHg)
		wUpHgV	= (pCfg->wV_MaxHg*wVRated)/100;
	else
		wUpHgV	= (107*wVRated)/100;
	if(pCfg->wV_MinHg)
		wDownHgV	= (pCfg->wV_MinHg*wVRated)/100;
	else
		wDownHgV	= (93*wVRated)/100;
	for(byI=0;byI<3;byI++)
	{
		if((pMPData2->AI.dwFlagValid & (1<<byI)) == 0)
			continue;
		nYC	= pMPData2->AI.YC[byI];
		//电压在>=78% <=1.3Un条件下判断
		if(((WORD)nYC < wMinV) || ((WORD)nYC > wMaxV))
			continue;	
		byRun++;																//只有三相都合格才进行总次数累加
		if((WORD)nYC >= wUpHgV)
		{//超上限
			pMPData1->AIDaySta.Other[47+byI]++;
			pMPData1->AIMonSta.Other[47+byI]++;	
			byUp	= 1;
		}
		else if((WORD)nYC < wDownHgV)
		{//越下限
			pMPData1->AIDaySta.Other[50+byI]++;		
			pMPData1->AIMonSta.Other[50+byI]++;	
			byDwn	= 1;
		}
		//总运行时间
		pMPData1->AIDaySta.Other[53+byI]	+= dwAddMins;	
		if(pMPData1->AIDaySta.Other[53+byI] > 1440)
			pMPData1->AIDaySta.Other[53+byI]	= 1440;
		pMPData1->AIMonSta.Other[53+byI]	+= dwAddMins;
		if(pMPData1->AIMonSta.Other[53+byI] > (DWORD)((gSysTime.Day-1)*1440+gSysTime.Hour*60+gSysTime.Min))
			pMPData1->AIMonSta.Other[53+byI] = (DWORD)((gSysTime.Day-1)*1440+gSysTime.Hour*60+gSysTime.Min);
	}
	if(byRun >= 3)	
	{//总的电压合格率
		pMPData1->AIDaySta.Other[41]	+= dwAddMins;	//运行总时间
		if(pMPData1->AIDaySta.Other[41] > 1440)
			pMPData1->AIDaySta.Other[41]= 1440;
		pMPData1->AIMonSta.Other[41]	+= dwAddMins;
		if(pMPData1->AIMonSta.Other[41] > (DWORD)((gSysTime.Day-1)*1440+gSysTime.Hour*60+gSysTime.Min))
			pMPData1->AIMonSta.Other[41] = (DWORD)((gSysTime.Day-1)*1440+gSysTime.Hour*60+gSysTime.Min);
		if((byUp == 0)&&(byDwn == 0))
		{//合格运行时间
			pMPData1->AIDaySta.Other[42]+= dwAddMins;	
			if(pMPData1->AIDaySta.Other[42] > 1440)
				pMPData1->AIDaySta.Other[42]= 1440;
			pMPData1->AIMonSta.Other[42]	+= dwAddMins;
			if(pMPData1->AIMonSta.Other[42] > (DWORD)((gSysTime.Day-1)*1440+gSysTime.Hour*60+gSysTime.Min))
				pMPData1->AIMonSta.Other[42] = (DWORD)((gSysTime.Day-1)*1440+gSysTime.Hour*60+gSysTime.Min);
		}
		if(byUp)	//越上限
		{
			pMPData1->AIDaySta.Other[43]++;	
			pMPData1->AIMonSta.Other[43]++;	
		}	
		if(byDwn)	//越下限
		{
			pMPData1->AIDaySta.Other[44]++;		
			pMPData1->AIMonSta.Other[44]++;		
		}
	}	
}
#endif

void mpFreshSta(WORD wMPNo,DWORD dwAddMins)
{//一分钟进入一次
TMPSData *p=gMPSData;
TMPData1 *pMPData1;
TMPData2 *pMPData2;
long nPFact;
BYTE byI;
TMutiMetCfgEx *pCfgEx;
WORD wNo;

	wNo		= MP2PubDev(wMPNo);
	pCfgEx	= pGetMetCfgEx(wMPNo);
	if(( wNo>= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return;
	pMPData1=&p->mpData1[wNo];
	pMPData2=&p->mpData2[wNo];
	for(byI=0;byI<4;byI++)
	{
		if(pMPData1->MPStatus.dwYXFlag & (1<<byI))
		{//功率为0时间
			pMPData1->AIDaySta.Other[byI+30]++;
			pMPData1->AIMonSta.Other[byI+30]++;
		}
	}
	if(pMPData2->AI.dwFlagValid & (1<<14))
	{
		if(pMPData2->AI.YC[14] < 0)
			nPFact	= 0-pMPData2->AI.YC[14];
		else
			nPFact	= pMPData2->AI.YC[14];
#if(MD_GB2008)		
		if(nPFact < pCfgEx->wPer_Factor1)
		{//区段1
			pMPData1->AIDaySta.Other[38]++;
			pMPData1->AIMonSta.Other[38]++;
		}
		else if(nPFact < pCfgEx->wPer_Factor2)
		{//区段2
			pMPData1->AIDaySta.Other[39]++;
			pMPData1->AIMonSta.Other[39]++;
		}
		else
		{//区段3
			pMPData1->AIDaySta.Other[40]++;
			pMPData1->AIMonSta.Other[40]++;
		}
#endif
	}
	//电压合格率判断
#if(MD_CSG2015)
	mpCSGVHgSta(wMPNo,dwAddMins);
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWritePrepaid
//	函数功能 : 写入预付费信息函数
//				最近一次远程控制通电时间、断电时间
//				开盖次数、最近一次开盖时间
//				时段编程次数、最近一次时段编程时间
//              23组合有功总
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月14日
//	返 回 值 : void
//	参数说明 : WORD wNo,DWORD dwNo,DWORD dwCI
//0 状态、(上1次)跳闸 合闸发生时刻 上1次总购电数、(当前)剩余金额、上1次累计购电金额、(当前)透支金额
//8 开盖次数 9最近一次开盖时间 10 时段编程次数 11最近一次时段编程时间 12 电池工作时间 13编程总次数
//14最近一次编程发生时刻 15电表清零总次数 16最近一次清零发生时刻 17需量清零总次数 18最近一次清零发生时刻 
//19事件清零总次数 20最近一次清零发生时刻 21 校时总次数 22 最近一次校时前时刻 23最近一次校时后时间
//24最近一次开盖结束时间 25开端钮盒次数 26最近一次开端钮盒时间 27最近一次开端钮盒结束时间
//28电表掉电次数 29最近一次掉电时间 30最近一次掉电结束时间
///////////////////////////////////////////////////////////////
void mpWritePrepaid(WORD wMPNo,DWORD dwNo,DWORD dwCI)
{
TMPSData *p=gMPSData;
TSingMPCI2 *pCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI;
TSingMPCI2 *pDCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0];
TSingMPCI2 *pMCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].MSingMPCI;

#if(MD_CSG2015)
	if(dwNo == 4)
	{//预付费告警
		mpCSGPayAlmDaemon(wMPNo,dwCI);
	}
#endif
	if (dwNo >= MAX_PREPAID_NUM)
		return;
	pCIXL->dwPrepaid[dwNo]		= dwCI;
	pCIXL->dwPrepaidValidFlag	|= (1<<dwNo);
	//zhj 2014.3.24 购用电信息
	if(dwNo < 3)
		pCIXL->dwPrepaidFreshTime[0]	= indw(MREG_Y2KSECS);
	else if(dwNo<8)
	{
		if((pDCIXL->dwPrepaidValidFlag & (1<<dwNo)) == 0)
		{//无对应的日初数据
			pDCIXL->dwPrepaid[dwNo]	= dwCI;
			pDCIXL->dwPrepaidValidFlag |= (1<<dwNo);
			pDCIXL->dwPrepaidFreshTime[1]	= indw(MREG_Y2KSECS);
		}
		if(((pMCIXL->dwPrepaidValidFlag & (1<<dwNo)) == 0)
			&&(gSysTime.Day == 1))
		{//无对应的月初数据
			pMCIXL->dwPrepaid[dwNo]	= dwCI;
			pMCIXL->dwPrepaidValidFlag |= (1<<dwNo);
			pMCIXL->dwPrepaidFreshTime[1]	= indw(MREG_Y2KSECS);
		}
		pCIXL->dwPrepaidFreshTime[1]	= indw(MREG_Y2KSECS);
	}
	else if(dwNo < 14)
		pCIXL->dwPrepaidFreshTime[dwNo-6]	= indw(MREG_Y2KSECS);
	else if(dwNo > 23)
		pCIXL->dwPrepaidFreshTime[3]	= indw(MREG_Y2KSECS);
	if (dwNo >= 28)
	{
		if((pDCIXL->dwPrepaidValidFlag & (1<<dwNo)) == 0)
		{
			pDCIXL->dwPrepaid[dwNo]	= dwCI;
			pDCIXL->dwPrepaidValidFlag |= (1<<dwNo);
			pDCIXL->dwPrepaidFreshTime[1]	= indw(MREG_Y2KSECS);
		}
	}
}

BOOL mpReadPrepaid(WORD wMPNo,DWORD dwNo,DWORD *pCI)
{
TMPSData *p=gMPSData;
TSingMPCI2 *pSingCIXL=&p->mpSingData1[wMPNo-MP_STARTNO].RSingMPCI;

	*pCI	= pSingCIXL->dwPrepaid[dwNo];	
	return ((pSingCIXL->dwPrepaidValidFlag&(1<<dwNo)) != 0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpWriteAIEx
//	函数功能 : 写扩充遥测数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月23日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,0~1,A相失压次数、时间,...,6~7A相失流次数、时间,...,
//					12~13A相潮流反向次数、时间...16~17C相潮流反向次数、时间
//				DWORD dwAI
///////////////////////////////////////////////////////////////
void mpWriteAIEx(WORD wMPNo,DWORD dwNo,DWORD dwAI)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);

#if(MD_CSG2015)
	mpCSGWriteAIEx(wMPNo,dwNo,dwAI);
#endif
	if(wNo < MAX_MULTIMETER_NUM)
	{
		p->mpData2[wNo].AI.AIEx[dwNo]	= dwAI;
		p->mpData2[wNo].AI.AIExValidFlag[dwNo/8]	|= (1<<(dwNo&0x07));
	}
}

BOOL mpReadAIEx(WORD wMPNo,DWORD dwNo,DWORD *pdwAI)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);

	if(wNo < MAX_MULTIMETER_NUM)
	{
		*pdwAI	= p->mpData2[wNo].AI.AIEx[dwNo];
		return ((p->mpData2[wNo].AI.AIExValidFlag[dwNo/8] & (1<<(dwNo&0x07))) != 0);
	}
	return FALSE;
}
extern BOOL ISResumEnV(WORD wMPNo);
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
void CSGDDErrDaemon(WORD wMPNo)
{//1分钟进来一次
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);
DWORD dwTmp,dwTmp2;
BYTE byI;

	if(wNo >= MAX_MULTIMETER_NUM)
		return;
	for(byI=0;byI<2;byI++)
	{
		if((p->CSGDDErr[wNo].byFlag & (1<<byI)) == 0)
		{
			if(p->mpData1[wNo].RCIXL.FlagCIValid[0] & (1<<byI*5))
				p->CSGDDErr[wNo].OldDD[byI]	= p->mpData1[wNo].RCIXL.CI[byI*5];
			p->CSGDDErr[wNo].byFlag |= (1<<byI);
		}
		else if(p->mpData1[wNo].RCIXL.FlagCIValid[0] & (1<<byI*5))
		{
			if(p->mpData1[wNo].RCIXL.CI[byI*5] > p->CSGDDErr[wNo].OldDD[byI])
				p->CSGDDErr[wNo].adwIncDD[byI]	+= p->mpData1[wNo].RCIXL.CI[byI*5]-p->CSGDDErr[wNo].OldDD[byI];	
			p->CSGDDErr[wNo].OldDD[byI]	= p->mpData1[wNo].RCIXL.CI[byI*5];
		}
	}
	if((p->mpData2[wNo].AI.dwFlagValid & BIT6)
		&&ISResumEnV(wMPNo))
	{
		p->CSGDDErr[wNo].dwIncDD1		+= p->mpData2[wNo].AI.YC[6];				//应该累加实时值
		dwTmp	= (DWORD)(p->CSGDDErr[wNo].dwIncDD1/60);							//每分钟+1次然后
		if(dwTmp > 1000)
		{//判断是否			
			TSysCfg *pSysCfg=&gSysCfg;
			DWORD dwFlyErr=pSysCfg->byFlyErr;
			if(dwFlyErr == 0)
				dwFlyErr	= 10;
			dwTmp2	= (p->CSGDDErr[wNo].adwIncDD[0]*10)/dwTmp;
			dwTmp	= (p->CSGDDErr[wNo].adwIncDD[1]*10)/dwTmp;
			if(dwTmp < dwTmp2)
				dwTmp = dwTmp2;
			if((p->abyFlyErr[wNo/8] & (1<<(wNo&0x07))) == 0)	
			{
				if(dwTmp >= dwFlyErr)
				{
					p->abyFlyErr[wNo/8] |= (1<<(wNo&0x07));
					mpCSGWriteAlmARD3Ex(PubDev2MP(wNo),0x2d,1);
					mpCSGWriteAlmARD3Ex(PubDev2MP(wNo),0x30,1);		//同时产生差动告警
				}
			}
			else if(dwTmp < (dwFlyErr*4)/5)			//小于就已经恢复不然恢复得太慢影响测试
			{

				p->abyFlyErr[wNo/8] &= ~(1<<(wNo&0x07));
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
				mpCSGWriteAlmARD3Ex(PubDev2MP(wNo),0x2d,0);
				mpCSGWriteAlmARD3Ex(PubDev2MP(wNo),0x30,0);
#endif
			}
			p->CSGDDErr[wNo].adwIncDD[0]= 0;
			p->CSGDDErr[wNo].adwIncDD[1]= 0;
			p->CSGDDErr[wNo].dwIncDD1	= 0;
		}
	}
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : mpFreshDataDaemon
//	函数功能 : 测量点数据刷新
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月13日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
extern void mpSYSLDXDaemon(WORD wMPNo,BYTE byPhase);

void mpFreshDataDaemon(void)
{
TMutiMetCfgEx *pCfgEx;	
WORD wI,wMPNo;
DWORD dwTime=indw(MREG_Y2KSECS)/5;
TMPSData *p=gMPSData;
TSysCfg *pSysCfg=&gSysCfg;
TMP *pMP = NULL;
#if(MT_MODULE != MT_DF6203_JZQ)
BYTE byI;
#endif
		
	if(p->dwLastFreshTime == dwTime)
		return;

	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		wMPNo	= (WORD)(wI+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP = pGetMP(wMPNo);
		if (pMP == NULL)
			continue;
		if (pMP->Cfg.Met.byPortNo == PORT_ZB)
			continue;
		pCfgEx	= pGetMetCfgEx(wMPNo);
		if((dwTime %12) == 0)
		{//每分钟定时
			if(NULLP != pCfgEx)		
			{
			WORD wDevNo=MP2PubDev(wMPNo);
			#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
				CSGDDErrDaemon(wMPNo);

			#endif
				mpEventDaemon(wMPNo);
				mpFreshSta(wMPNo,1);
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
				if (wMPNo == GetJCMPNo())
				{
					mpMeasureDifferJuger();
				}
#endif
			}
			else
			{//非考核用户只更新瞬时数据
				if((p->mpStatusEx[wMPNo-MP_STARTNO].dwYXFlag&BIT30)==0)
					mpCommErr(wMPNo,NULLP);
			}
		}
#if(MT_MODULE != MT_DF6203_JZQ)
		if(wI == GetJCMPNo())
		{//失压失流断相，自己计算只适合终端本身
			for(byI = 0; byI < 3; byI++)
				mpSYSLDXDaemon(wMPNo,byI);			
		}
#endif
	}
	//脉冲数据刷新 10
	if(pSysCfg->byPulsNum)
	{
	/*	WORD wI;
		for(wI=MP_STARTNO;wI<MAX_MP_NUM;wI++)
		{
			pMP	= pGetMP(wI);
			if(pMP->byValid == 0)
				continue;
			if((pMP->byType == MP_PULSE)
				&&(Var.bySysInit & BIT1)
				&&(Var.bySysInit & BIT2))
				mpFreshPulseData(wI);
		}*/
		//保存脉冲电度
	//	SavePulseDD();
	}
	//运算量数据刷新

	//模拟量数据刷新
	//.
	p->dwLastFreshTime = dwTime;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpFreshPulseData
//	函数功能 : 刷新脉冲测量点电量及功率数据
//	处理过程 : 
//	备    注 : （5秒进入1次）
//	作    者 : jjy
//	时    间 : 2009年4月1日
//	返 回 值 : void
//	参数说明 : BYTE byMPNo
///////////////////////////////////////////////////////////////
void mpFreshPulseData(BYTE byMPNo)
{
}
/*
void mpFreshPulseData(BYTE byMPNo)
{
TMPSData *p=gMPSData;
TMPData1 *pMPData1=&p->mpData1[byMPNo-MP_STARTNO];
TMP *pMP=pGetMP(byMPNo);
DWORD dwNo;
long iPower,iPower2,iPowerR,iPowerR2,nVal;
TSysCfg *pSysCfg=&gSysCfg;
TXL XL;
BYTE byI,byJ,byFlag=0;

	iPower		= iPower2	= 0;
	iPowerR		= iPowerR2	= 0;
	for(byI=0;byI<MAX_PULSE_INPUT;byI++)
	{
		if((pMP->Cfg.Puls.byValid & (1<<byI)) == 0)
			continue;
		if(byI >= pSysCfg->byPulsNum)
			continue;
		pulseAdd2((BYTE)(byI+1));
		if(pMP->Cfg.Puls.DDType[byI] > 7)
			continue;
		if(pMP->Cfg.Puls.DDType[byI] == 0)		//正有
			dwNo	= 0;
		else if(pMP->Cfg.Puls.DDType[byI] == 1)	//正无
			dwNo	= 10;
		else if(pMP->Cfg.Puls.DDType[byI] == 2)	//反有
			dwNo	= 5;
		else 
			dwNo	= 15+(pMP->Cfg.Puls.DDType[byI]-3)*5;
		for(byJ=0;byJ<5;byJ++)
		{
			mpWriteCI(byMPNo,dwNo+byJ,pRI->DD[byI][byJ]);
		}
		if(pulseGetPower((BYTE)(byI+1),&nVal))
		{//功率
			if(pMP->Cfg.Puls.DDType[byI] == 0)
				iPower	= nVal;
			else if(pMP->Cfg.Puls.DDType[byI] == 2)
				iPower2	= nVal;
			else if(pMP->Cfg.Puls.DDType[byI] == 1)//正向无功
				iPowerR	= nVal;
			else
				iPowerR2= nVal;
			byFlag		|= (1<<pMP->Cfg.Puls.DDType[byI]);
		}
		//计算最大需量
		if(pulseGetAvgPower((BYTE)(byI+1),&nVal))
		{//总及分相最大需量
			if((pMP->Cfg.Puls.DDType[byI] == 0)||(pMP->Cfg.Puls.DDType[byI] == 2))
			{
				if((DWORD)nVal	> pMPData1->AIDaySta.MM[14+byI].dwVal || pMPData1->AIDaySta.MM[14+byI].dwTime==0 )
				{
					pMPData1->AIDaySta.MM[14+byI].dwVal	= nVal;
					pMPData1->AIDaySta.MM[14+byI].dwTime = indw(MREG_Y2KSECS);
				}
				if((DWORD)nVal	> pMPData1->AIMonSta.MM[14+byI].dwVal || pMPData1->AIMonSta.MM[14+byI].dwTime==0 )
				{
					pMPData1->AIMonSta.MM[14+byI].dwVal	= nVal;
					pMPData1->AIMonSta.MM[14+byI].dwTime = indw(MREG_Y2KSECS);
				}
			}
			if(mpReadXL(byMPNo,dwNo,&XL))
			{
				if((DWORD)nVal < XL.dwValue)
					continue;
			}
			XL.dwValue	= nVal;
			GetTime(&XL.Time);
			mpWriteXL(byMPNo,dwNo,&XL);
		}			
	}
	//功率因数
	if((byFlag&0x03)==0x03)
	{//正有正无都有，计算功率因数
		nVal = 0;
		if (iPower!=0||iPowerR!=0)
		{
			nVal = sqrt(iPower*iPower+iPowerR*iPowerR);
			if(nVal)
				nVal = (long)((iPower*10000)/nVal);
		}
		mpWriteAI(byMPNo, 14, nVal);
	}
	else if ((byFlag&0x0c)==0x0c)
	{//反有反无
		nVal = 0;
		if (iPower2!=0||iPowerR2!=0)
		{
			nVal = sqrt(iPower2*iPower2+iPowerR2*iPowerR2);
			if(nVal)
				nVal = (long)((iPower2*10000)/nVal);
		}
		mpWriteAI(byMPNo, 14, nVal);
	}
	if(byFlag&0x05)
	{
		if((byFlag&0x05) == 0x05)
		{
			if(iPower2 > iPower)
				iPower	= iPower2;
		}
		else if(byFlag&BIT2)
			iPower	= iPower2;
		mpWriteAI(byMPNo,6,iPower);
	}
	if(byFlag&0x0A)
	{
		if((byFlag&0x0A) == 0x0A)
		{
			if(iPowerR2 > iPowerR)
				iPowerR	= iPowerR2;
		}
		else if(byFlag&BIT3)
			iPowerR	= iPowerR2;
		mpWriteAI(byMPNo,10,iPowerR);
	}
}
*/
static BOOL IsMeterDayFrz(WORD wMPNo)
{//判断日冻结数据是否来自电表
TMP	*pMP=pGetMP(wMPNo);

	if(IsDlt645_07(pMP->Cfg.Met.wDrvID))
		return TRUE;
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpInitBCDays
//	函数功能 : 初始化历史数据补采天数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月13日
//	返 回 值 : void
//	参数说明 : BYTE byDays
///////////////////////////////////////////////////////////////
void mpInitBCDays(WORD wMPNo,BYTE byDays)
{
TMPSData *p=gMPSData;
TMP *pMP;
BYTE byJ;

	if(byDays > MAX_BUCAI_DAYS)
	{//从开机都需要补采
		byDays	= MAX_BUCAI_DAYS;
	}
	//至少补采1天
	if(byDays == 0)
		byDays	= 1;
	for(byJ=0;byJ<byDays;byJ++)
	{
		p->abyBuCaiFlag[wMPNo-MP_STARTNO][byJ/8] &= ~(1<<(byJ&0x07));
	}
	for(byJ=byDays;byJ<MAX_BUCAI_DAYS;byJ++)
		p->abyBuCaiFlag[wMPNo-MP_STARTNO][byJ/8] |= (1<<(byJ&0x07));
	if(IsMeterDayFrz(wMPNo))
	{
		pMP	= pGetMP(wMPNo);
		p->byResetDayFrzCJ	|= 1<<(pMP->Cfg.Met.byPortNo-1);
	}
}

BOOL mpDayFrzReqOver(BYTE byPortNo,WORD wMPNo,DWORD *pdwDays,DWORD *pdwCount)
{//测量点指定时间冻结数据抄读结束
TMPSData *p=gMPSData;
TMP *pMP=pGetMP(wMPNo);
DWORD dwTime=(Time2Min(&gSysTime)/1440)*1440;
BYTE byI;

	if((!mp_IsValid(wMPNo))
		||((BYTE)(byPortNo-1) >= MAX_DWONPORT_NUM))
		return FALSE;
	if(!IsDlt645_07(pMP->Cfg.Met.wDrvID))
	{//非07规约没有日冻结
		*pdwCount	= p->abyRound[wMPNo-MP_STARTNO];	
		*pdwDays	= MAX_BUCAI_DAYS+1;
		return TRUE;
	}
	if((gSysTime.Hour == 0)&&(gSysTime.Min == 0))
	{
		*pdwDays	= 1;
		*pdwCount	= 0;
		return TRUE;
	}
	*pdwCount		= p->abyRound[wMPNo-MP_STARTNO];	
	dwTime			-= p->adwBCTime[byPortNo-1];
	dwTime			/= 1440;
	if(dwTime >= MAX_BUCAI_DAYS)
	{
		*pdwDays	= dwTime+1;
		return TRUE;
	}
	if((p->abyBuCaiFlag[wMPNo-MP_STARTNO][dwTime/8] & (1<<(dwTime&0x07))) == 0)
	{//当前没抄到
		*pdwDays	= dwTime+1;
		return FALSE;
	}
	//判断以前这块有没有抄完
	for(byI=(BYTE)(dwTime+1);byI<MAX_BUCAI_DAYS;byI++)
	{
		if((p->abyBuCaiFlag[wMPNo-MP_STARTNO][byI/8] & (1<<(byI&0x07))) == 0)
			break;
	}
	if(byI >= MAX_BUCAI_DAYS)
		*pdwDays	= byI+1;
	else
		*pdwDays	= dwTime+1;	
	return TRUE;
}

BYTE mpGetBCFrzDays(BYTE byPortNo)
{//获取当前测量点前X日冻结
TMPSData *p=gMPSData;
DWORD dwTime=(Time2Min(&gSysTime)/1440)*1440;

	if((BYTE)(byPortNo-1) >= MAX_DWONPORT_NUM)
		return 1;
	dwTime	-= p->adwBCTime[byPortNo-1];
	dwTime	/= 1440;
	if(dwTime >= MAX_BUCAI_DAYS)
		return 1;
	return (BYTE)(dwTime+1);
}

//存贮任务和采集任务如何同步(每次抄完时间肯定不在零点，所以不存在同步问题)
void SaveHisDayFrz(BYTE byPortNo,DWORD dwTime)
{
TMPSData *p=gMPSData;
DWORD dwTT,dwTime2=(Time2Min(&gSysTime)/1440)*1440;
WORD wI,wMPNo,wFlag=0;
TMP *pMP;

	dwTT	= p->adwBCTime[byPortNo-1];
	dwTime2	-= dwTT;
	//上日数据有SAVE任务直接控制
	if((dwTime2 == 0)
		||((dwTime2/1440) >= MAX_BUCAI_DAYS))
		return;
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		wMPNo	= (WORD)(wI+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(byPortNo != pMP->Cfg.Met.byPortNo)
			continue;
		//是否是浙江用户的虚拟测量点
	#if(MT_MODULE == MT_DF6203_JZQ)
		if(IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
			continue;
	#endif
		if(p->abySaveAcess[wI/8]	& (1<<(wI&0x07)))
		{
#if(MAX_ZBMULTIMETER_NUM)
			if(MP2VipDev(wMPNo) < MAX_ZBMULTIMETER_NUM)
				wFlag	|= BIT0;
#endif
			wFlag	|= BIT1;
			break;
		}
	}
	if(wFlag)
	{
		if(byPortNo != PORT_ZB)
			mpSaveDayDataEx(dwTT,byPortNo);
#if(MAX_ZBMULTIMETER_NUM)
		if(wFlag & BIT0)
		{//重点用户数据需要补存
			mpSaveVipDayDataEx(dwTT,byPortNo);
		}
#endif
		if(wFlag & BIT1)
		{//普通数据需要补存
			mpSaveSingDataEx(dwTT,byPortNo);
		}
		for(wI=0;wI<MAX_MP_NUM;wI++)
		{
			wMPNo	= (WORD)(wI+MP_STARTNO);
			if(!mp_IsValid(wMPNo))
				continue;
			pMP		= pGetMP(wMPNo);
			if(byPortNo != pMP->Cfg.Met.byPortNo)
				continue;
			if(p->abySaveAcess[wI/8]	& (1<<(wI&0x07)))
			{
				p->abySaveAcess[wI/8]	&= ~(1<<(wI&0x07));	
			}
		}	
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpResetHisDayCJ
//	函数功能 : 复位指定端口历史数据采集
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月22日
//	返 回 值 : BOOL
//	参数说明 : BYTE byPhyNo
///////////////////////////////////////////////////////////////
BOOL mpResetHisDayCJ(BYTE byPhyNo)
{//0点复归数据采集标识(是同一天返回，其余均补抄一天)
TMPSData *p=gMPSData;
DWORD dwTmp=(Time2Min(&gSysTime)/1440)*1440;
DWORD dwTmp3;
WORD wI,wMPNo,wTmp,wJ;
TMP *pMP;
BYTE byRc2,byRc3;
BOOL bRc;

	if((gSysTime.Hour == 0) 
		&& (gSysTime.Min < 1))
		return FALSE;
	if((BYTE)(byPhyNo-1) >= MAX_DWONPORT_NUM)
		return FALSE;
	//判断是否同一日
	if(dwTmp == p->adwBCTime[byPhyNo-1])
		return TRUE;
	dwTmp3	= ((p->adwLastBCTime[byPhyNo-1]/60)/1440+1)*1440;
	if(dwTmp3 == dwTmp)
		bRc	= TRUE;
	else
		bRc	= FALSE;
	for(wI=0;wI<MAX_MP_NUM;wI++)	
	{
		wMPNo	= (wI+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(pMP->Cfg.Met.byPortNo != byPhyNo)
			continue;
		if(!IsMeterDayFrz(wMPNo))
			continue;
		p->abyRound[wI]		= 0;
		p->abyBCAcess[wI/8]|= (1<<(wI&0x07));
		wTmp		= (MAX_BUCAI_DAYS+7)/8;
		byRc2	= 0;
		//过日历史数据左移
		if(bRc)
		{
			for(wJ=0;wJ<wTmp;wJ++)
			{
				if(p->abyBuCaiFlag[wI][wJ] & BIT7)
					byRc3	= 1;
				else
					byRc3	= 0;
				p->abyBuCaiFlag[wI][wJ]	<<= 1;
				p->abyBuCaiFlag[wI][wJ]	&= 0xFE;
				if(byRc2)
					p->abyBuCaiFlag[wI][wJ]|= BIT0;
				byRc2		= byRc3;
			}
		}
	}
	p->adwBCTime[byPhyNo-1]		= dwTmp;
	p->adwLastBCTime[byPhyNo-1]	= indw(MREG_Y2KSECS);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpSwitchCheck
//	函数功能 : 切换检查
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月22日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void mpSwitchCheck(BYTE byPhyNo,WORD wMPNo)
{
TMPSData *p=gMPSData;
TMP *pMP2;
WORD wNo=(WORD)(wMPNo-MP_STARTNO);
DWORD dwTime=(Time2Min(&gSysTime)/1440)*1440;
DWORD dwTime2,dwTmp;
WORD wI,wJ,wMPNo2,wNum=0;

	if((BYTE)(byPhyNo-1) >= MAX_DWONPORT_NUM)
		return;
	p->abyRound[wNo]++;
	//1、判断是否所有补采周期已完成
	dwTime2	= p->adwBCTime[byPhyNo-1];
	dwTime	-= dwTime2;
	dwTime	/= 1440;
	if(p->byResetDayFrzCJ & (1<<(byPhyNo-1)))
	{
		p->byResetDayFrzCJ &= ~(1<<(byPhyNo-1));
		if((dwTime < MAX_BUCAI_DAYS)&&dwTime)
			SaveHisDayFrz(byPhyNo,dwTime2);	
		mpResetHisDayCJ(byPhyNo);
		return;
	}
	if(dwTime >= MAX_BUCAI_DAYS)
		return;	
	//2、如果本表已是第2轮采集，需判断补抄时间是否结束
	for(wI=0;wI<MAX_MP_NUM;wI++)	
	{
		wMPNo2	= (wI+MP_STARTNO);
		if(!mp_IsValid(wMPNo2))
			continue;
		pMP2	= pGetMP(wMPNo2);
		//是否是浙江用户的虚拟测量点
	#if(MT_MODULE == MT_DF6203_JZQ)	
		if(IsVirtualMP(pMP2->Cfg.Met.dwAddr,pMP2->Cfg.Met.wAddrEx))
			continue;
	#endif
		if(pMP2->Cfg.Met.byPortNo != byPhyNo)
			continue;
		//非07规约，不抄日冻结
		if(!IsMeterDayFrz(wMPNo2))
			continue;
		if((p->abyBuCaiFlag[wI][dwTime/8] & (1<<(dwTime&0x07))) == 0)
		{//该端口其他表有没有抄到的
			if(dwTime)
			{//判断该测量点上日冻结数据有无，无则说明本表数据抄不到							
				if(p->abyBuCaiFlag[wI][0] & BIT0)				
					wNum++;
			}
			else	wNum++;//上日数据
		}
	}
	//3、对上X日冻结没有抄读成功的表，系统有一个最长等待时间
	if(wNum)
	{//还有未抄到的	
		if(indw(MREG_Y2KSECS) < p->adwLastBCTime[byPhyNo-1])
			p->adwLastBCTime[byPhyNo-1]	= indw(MREG_Y2KSECS);
		dwTmp	= indw(MREG_Y2KSECS)-p->adwLastBCTime[byPhyNo-1];
		if(dwTime)
		{//补抄日冻结6个小时没有抄回来，自动进入下一轮
			if(dwTmp < 21600)	
				return;
		}
		else if(dwTmp < 43200)	
		{//上日冻结 12个小时没有抄回来，自动进入下一轮
			return;	
		}		
	}
	//4、一轮抄读结束存贮历史数据
	SaveHisDayFrz(byPhyNo,dwTime2);	
	//避免0点0分时，补抄日冻结导致上日冻结无法抄
	if((gSysTime.Hour == 0) && (gSysTime.Min < 10))
		return;
	//5、上一轮补采标识已经不存在，该切换补抄了
	p->adwBCTime[byPhyNo-1]		-= 1440;
	dwTime++;
	if(dwTime >= MAX_BUCAI_DAYS)
		return;	
	//6、判断上X日是否以前也已抄读完成过，完成过则直接跳过
	for(wI=0;wI<MAX_BUCAI_DAYS;wI++)
	{		
		for(wJ=0;wJ<MAX_MP_NUM;wJ++)	
		{
			wMPNo2	= (WORD)(wJ+MP_STARTNO);
			if(!mp_IsValid(wMPNo2))
				continue;
			pMP2		= pGetMP(wMPNo);
			//是否是浙江用户的虚拟测量点
		#if(MT_MODULE == MT_DF6203_JZQ)	
			if(IsVirtualMP(pMP2->Cfg.Met.dwAddr,pMP2->Cfg.Met.wAddrEx))
				continue;
		#endif
			if(byPhyNo != pMP2->Cfg.Met.byPortNo)
				continue;
			//非07规约，不抄日冻结
			if(!IsMeterDayFrz(wMPNo2))
				continue;			
			if(((p->abyBuCaiFlag[wJ][dwTime/8] & (1<<(dwTime&0x07))) == 0)
				&&(p->abyBuCaiFlag[wJ][0] & BIT0))
			{//当前没抄到，但上日的能抄到
				break;
			}
		}
		if(wJ < MAX_MP_NUM)
			break;
		dwTime	+= 1;
		p->adwBCTime[byPhyNo-1]		-= 1440;			
	}	
	if(wI >= MAX_BUCAI_DAYS)
		return;
	for(wI=0;wI<MAX_MP_NUM;wI++)	
	{
		wMPNo2	= (WORD)(wI+MP_STARTNO);
		if(!mp_IsValid(wMPNo2))
			continue;
		pMP2	= pGetMP(wMPNo2);
		//是否是浙江用户的虚拟测量点
	#if(MT_MODULE == MT_DF6203_JZQ)	
		if(IsVirtualMP(pMP2->Cfg.Met.dwAddr,pMP2->Cfg.Met.wAddrEx))
			continue;
	#endif
		//非07规约，不抄日冻结
		if(!IsMeterDayFrz(wMPNo2))
			continue;			
		if(byPhyNo != pMP2->Cfg.Met.byPortNo)
			continue;
		p->abyBCAcess[wI/8]		|= (1<<(wI & 0x07));
		p->abySaveAcess[wI/8]	&= ~(1<<(wI & 0x07));			
	}
	p->adwLastBCTime[byPhyNo-1]	= indw(MREG_Y2KSECS);	
}

void mpAddTxCount(WORD wMPNo)
{//发送次数
TMPSData *p=gMPSData;
	
	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return;
	p->mpDataEx2[wMPNo-MP_STARTNO].TxNum++;	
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
//	byNo BIT0 次数 BIT1 事件所有信息
//			   DWORD *pData
**************************************************************/
void mpWriteOpen(WORD wMPNo,DWORD dwNo,BYTE byNo,DWORD *pdwData,DWORD *pEx)
{
TMPSData *p=gMPSData;
TMPData2 *pMPData2;
WORD wNo=MP2PubDev(wMPNo);
DWORD dwArray[17]={0};
#if(MD_GB2008)
BYTE byInd;
#endif

	if (wNo > MAX_MULTIMETER_NUM) 
		return;

	pMPData2 = &p->mpData2[wNo];
#if(MD_GB2008)
	if ( pMPData2->WgEx[3*dwNo+1]!=pdwData[1] )
	{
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
	}
#elif(MD_CSG2015)

	
	if((((pMPData2->WgEx[3*dwNo]!=pdwData[0])&&(pMPData2->wWgExFlag & (1<<(dwNo*3))))//次数
		||((pMPData2->WgEx[3*dwNo+1]!=pdwData[1])&&(pMPData2->wWgExFlag & (1<<(dwNo*3+1)))))
		&&(byNo != BIT0)
		)//时间
	{//发生或恢复
		dwArray[0] = pdwData[1];
		if(pdwData[2])
		{
			dwArray[1] = pdwData[2];
			dwArray[2] = (DWORD)(pEx[6]-pEx[0]);
			dwArray[3] = (DWORD)(pEx[7]-pEx[1]);
			dwArray[4] = (DWORD)((pEx[8]+pEx[11])-(pEx[2]+pEx[5]));
			dwArray[5] = (DWORD)((pEx[9]+pEx[10])-(pEx[3]+pEx[4]));
		}
		if(dwNo == 0)
		{
			mpCSGWriteERD3(0x11,wMPNo,dwArray);
			mpCSGWriteAlmARD11(wMPNo,0x4D,1,1,pdwData[0],pEx);
		}
		else if(dwNo == 1)
		{	
			mpCSGWriteERD3(0x12,wMPNo,dwArray);
			mpCSGWriteAlmARD11(wMPNo,0x4E,1,1,pdwData[0],pEx);
		}
	}
	else if((pMPData2->WgEx[3*dwNo+2] != pdwData[2])&&((pMPData2->wWgExFlag & (1<<(3*dwNo+2))))
		&&((pMPData2->WgEx[3*dwNo]==pdwData[0])&&(pMPData2->wWgExFlag & (1<<(dwNo*3))))
		&&(byNo != BIT0))//此情况只是用于写时间所有信息时
	{//恢复
		if(pdwData[2])
		{
			dwArray[0] = pdwData[1];
			dwArray[1] = pdwData[2];
			dwArray[2] = (DWORD)(pEx[6]-pEx[0]);
			dwArray[3] = (DWORD)(pEx[7]-pEx[1]);
			dwArray[4] = (DWORD)((pEx[8]+pEx[11])-(pEx[2]+pEx[5]));
			dwArray[5] = (DWORD)((pEx[9]+pEx[10])-(pEx[3]+pEx[4]));
			if(dwNo == 0)
			{
				mpCSGWriteERD3(0x11,wMPNo,dwArray);
			}
			else if(dwNo == 1)
			{
				mpCSGWriteERD3(0x12,wMPNo,dwArray);
			}
		}
	}
	if(((pMPData2->WgEx[3*dwNo]!=pdwData[0])&&(pMPData2->wWgExFlag & (1<<(dwNo*3))))&&(byNo == BIT0))//次数
	{
		if(dwNo == 0)
			mpCSGWriteAlmARD11(wMPNo,0x4D,1,0,(WORD)pdwData[0],pEx);
		else if(dwNo == 1)	
			mpCSGWriteAlmARD11(wMPNo,0x4E,1,0,(WORD)pdwData[0],pEx);		
	}
#endif
	pMPData2->WgEx[3*dwNo]= pdwData[0];
	if(byNo == BIT0)
	{
		pMPData2->wWgExFlag |= 0x01<<(dwNo*3);
	}
	else
	{
		pMPData2->WgEx[3*dwNo+1]= pdwData[1];
		pMPData2->WgEx[3*dwNo+2]= pdwData[2];
		pMPData2->wWgExFlag		|= 0x07<<dwNo*3;
	}
}

/*BOOL mpReadOpenNum(WORD wMPNo,DWORD dwNo,DWORD *pdwData)
{
TMPSData *p=gMPSData;
TMPAIMonSta *pMPAIMonSta;
TMPData2 *pMPData2;
WORD wNo=MP2PubDev(wMPNo);
	
	if(wNo < MAX_MULTIMETER_NUM)
	{
		pMPData2 = &p->mpData2[wNo];
		*pdwData	= pMPData2->WgEx[3*dwNo];
		return ((pMPData2->wWgExFlag&(0x07<<dwNo)) != 0);
	}
	return FALSE;
}*/
//////////////////////////////////////////////////////////////
//	函 数 名 : SortMaxToMin
//	函数功能 : 按照从大到小排列
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013-1-16
//	返 回 值 : WORD
//	参数说明 : WORD wValue, 输入的数据
//             BYTE bySize, 数组的大小
//			   WORD *pWArray, 数组的指针
WORD SortMaxToMin( WORD wValue, BYTE bySize, WORD *pWArray)
{
BYTE byNo1,byNo2;
WORD wIN = wValue;
WORD wTmp;

	for (byNo1=0;byNo1<bySize;byNo1++)
	{
		if ( pWArray[byNo1] <= wIN )
		{
			wTmp = pWArray[byNo1];
			pWArray[byNo1] = wIN;
			wIN = wTmp;
			for( byNo2=byNo1+1;byNo2<bySize;byNo2++)
			{
				wTmp = pWArray[byNo2];
				pWArray[byNo2] = wIN;
				wIN = wTmp;
			}
			break;
		}
	}
	return pWArray[bySize-1];
}

//////////////////////////////////////////////////////////////
//	函 数 名 : CalAverage
//	函数功能 : 计算平均值
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015-07-13 
//	返 回 值 : WORD
//	参数说明 : WORD wValue, 输入的数据
//             BYTE bySize, 数组的大小
//			   WORD *pWArray, 数组的指针 0 整数 1 余数 2 计算次数
WORD CalAverage( WORD wValue, BYTE bySize, WORD *pWArray)
{
WORD wIN = wValue;
DWORD dwTmp;

	dwTmp = pWArray[0]*pWArray[2] +pWArray[1]+wValue;
	pWArray[2]++;
	if(pWArray[2])
	{
		pWArray[0] = (WORD)(dwTmp/pWArray[2]);
		pWArray[1] = (WORD)(dwTmp%pWArray[2]);
	}
	return pWArray[0];
}

BOOL mpReadALMStat(WORD wMPNo,BYTE byNo)
{
TMPSData *p=gMPSData;
TMPStatus *pMPStatus;
WORD wNo=MP2PubDev(wMPNo);
	
	pMPStatus	= &p->mpData1[wNo].MPStatus;
	if(pMPStatus->dwAlmFlag & (1<<byNo))
		return TRUE;
	return FALSE;
}
#if((MT_MODULE == MT_DF6203_FK)||(MT_MODULE == MT_DF6204))
WORD mpSuccessNum(void)	
{//抄表成功的数量
TMPSData *p=gMPSData;
TMPCIXL2 *pCIXL;
WORD wI,wMPNum=0,wMPNo;
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		wMPNo	= (WORD)(wI+MP_STARTNO);
		if(mp_IsValid(wMPNo))
		{
			pCIXL=&p->mpData1[wMPNo].RCIXL;
			if(pCIXL->FlagCIValid[0] & BIT0)//以正向有功为基准
				wMPNum++;
		}		
	}
	return wMPNum;
}
#endif

BOOL mpReadMetDiffInfo(WORD wMPNo,DWORD *dwValue)
{//p->mpData1[wNo].
	TMPSData *p=gMPSData;
	DWORD dwTmp[3];
	WORD wNo=MP2PubDev(wMPNo);
	TMPData1 *pData = &p->mpData1[wNo];
	BYTE byI = 0;
	for(byI = 0;byI<3;byI++)
	{
		if(!mpReadOther(wMPNo,29+byI,&dwTmp[byI]))
			return FALSE;
	}
	for(byI = 0;byI<3;byI++)
	{
		dwValue[byI] = dwTmp[byI];
	}
	return TRUE;
}


TMpLoadData *pGetMpLoadData(void)
{
	return &MpLoadData;
}

void InitMpLoadData(void)
{
TMpLoadData *pMpLoadData = NULL;
TFileRead FR;
TGetFileLen FL;
DWORD dwSize;
BOOL bRc;

	pMpLoadData = pGetMpLoadData();
	if (pMpLoadData)
	{
		dwSize = sizeof(TMpLoadData);
		FR.iszName = DATA_PATH"/NVRAM/LOADDATA.NVM";
		FL.iszName = FR.iszName;
		bRc = TRUE;
		if (GetFileLen(&FL))
		{
			if (dwSize == FL.odwLen)
			{
				FR.idwOffset = 0;
				FR.idwBufLen = dwSize;
				FR.ipvBuf = pMpLoadData;
				if (FileRead(&FR) == 0)
				{
					if ((pMpLoadData->dwImagicB==IMAGIC_START) && (pMpLoadData->dwImagicE==IMAGIC_END))
						bRc = FALSE;
				}
			}
			else
				FileSetLen(FL.iszName,dwSize,FALSE);
		}
		else
			FileSetLen(FL.iszName,dwSize,FALSE);

		if (bRc)
		{
			memset(pMpLoadData,0,dwSize);
			pMpLoadData->dwImagicB = IMAGIC_START;
			pMpLoadData->dwImagicE = IMAGIC_END;
		}
	}
}

void SaveMpLoadData(void)
{
TMpLoadData *pMpLoadData = NULL;
TFileWrite FW;
DWORD dwSize;

	pMpLoadData = pGetMpLoadData();
	CHECKPTR0(pMpLoadData);
	dwSize = sizeof(TMpLoadData);
	FW.iszName = DATA_PATH"/NVRAM/LOADDATA.NVM";
	FW.idwOffset = 0;
	FW.idwBufLen = dwSize;
	FW.ipvBuf = pMpLoadData;
	FileWrite(&FW);
}
