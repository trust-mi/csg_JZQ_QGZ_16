#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :sysai.c
//	文件功能 :系统数据接口
//	作    者 : jjy
//	创建时间 : 2007年11月15日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
/*	历史记录 : 

*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"
TSysData *gpSysData;
extern WORD SortMaxToMin( WORD wValue, BYTE bySize, WORD *pWArray);
extern WORD CalAverage( WORD wValue, BYTE bySize, WORD *pWArray);
extern BOOL IsAlm(BYTE byAlmType,BYTE byPhase);
static WORD wUUnbalDay[16] = {0};
static WORD wIUnbalDay[16] = {0};
static WORD wUUnbalMon[3] = {0};
static WORD wIUnbalMon[3] = {0};
static WORD wUUnbalAverageDay[3]={0};
static WORD wIUnbalAverageDay[3]={0};
static WORD wUUnbalAverageMon[3]={0};
static WORD wIUnbalAverageMon[3]={0};

static void _InitSysData(void)
{
TSysData *p;
DWORD dwFileLen;
TFileRead FR;
TFileInfo FI;
char szName[]=DATA_PATH"/NVRAM/SYSDATA.NVM";
	
	p = NvAlloc(sizeof(TSysData),MMID_FKDATA);
	gpSysData = p;
	if((p->dwImagicB == IMAGIC_START) && (p->dwImagicE == IMAGIC_END))
		return;
	dwFileLen = sizeof(TSysData);
	if(!FileGetInfo(szName,&FI))
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(p,0,dwFileLen);
		return;
	}
	FR.iszName = szName;
	FR.idwOffset = 0;
	FR.idwBufLen = min(FI.FileLen,dwFileLen);
	FR.ipvBuf = p;
	FileRead(&FR);
	p->DData.byTDMeterNum = 0;    //上电为0
	if(FI.FileLen != dwFileLen)
	{
		CreateFixed(szName,dwFileLen,FALSE);
	}	
}

/**************************************************************
 *	函 数 名 : sysInitHAI2
 *	函数功能 : 初始化历史数据文件
 *	处理过程 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月15日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
static void sysInitHAI2(void)
{
DWORD dwBlockLen;
DWORD dwFileLen;
char iszName[80]=DATA_PATH"/DAYS/SYSTEM.DAI";
TFileInfo FI;

	dwBlockLen	= sizeof(TSysDData);
	dwFileLen	= dwBlockLen*DAYS_SAVE;
	FileGetInfo(iszName,&FI);
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	dwBlockLen	= sizeof(TSysMData);
	dwFileLen	= dwBlockLen*12;
	strcpy(iszName,DATA_PATH"/MONS/SYSTEM.MAI");
	FileGetInfo(iszName,&FI);
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
}

void InitSysData(void)
{
TSysData *p;
TTime Time;

	//实时数据
	_InitSysData();	
	//历史数据
	sysInitHAI2();
	p	= gpSysData;
	//停电时间检查（根据铁电中最后一次的存贮时间，来确定终端是否异常复位）
	if(Var.OldRunTime.dwTime)
	{//更新日、月冻结数据时标
		if((DWORD)(Var.OldRunTime.dwTime/60 - p->dwLastDSTM) > 1440)
		{//发生了异常复位或无电池复位
			memset(&p->DData,0,sizeof(TSysDData));
			p->DData.Sta[0]	= Var.OldRunTime.wDayRunMin;
			p->dwLastDSTM	= (Var.OldRunTime.dwTime/(1440*60))*1440;
			Sec2Time(Var.OldRunTime.dwTime,&Time);
			Time.Mon--;
			if(Time.Mon == 0)
			{
				Time.Mon	= 12;
				Time.wYear--;
			}
			p->dwLastMSTM	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
			memset(&p->MData,0,sizeof(TSysMData));
			p->MData.Sta[0]	= Var.OldRunTime.wMonRunMin;
		}
	}	
	sys_AddSta(1,1);
}

/**************************************************************
 *	函 数 名 : sys_AddSta
 *	函数功能 : 负控系统所用的一些统计数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月15日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo
 //0供电时间，1复位次数，2电控跳闸次数
 //3购电控跳闸次数，4--功控跳闸次数，5遥控跳闸次数
 //6停电时间、7停电次数,8流量统计,9登录次数，10掉线次数
 **************************************************************/
void sys_AddSta(DWORD dwNo,DWORD dwInc)
{
TSysData *p=gpSysData;

	p->DData.Sta[dwNo]	+= dwInc;
	p->MData.Sta[dwNo]	+= dwInc;
	if((dwNo == 0)&&(p->DData.Sta[dwNo] > 1440))
	{//0供电时间
		p->DData.Sta[dwNo]	= 1440;
	}
	
	if(dwNo == 8)
	{
		TSysCfg *pSysCfg=&gSysCfg;
		if((p->MData.Sta[dwNo] >= pSysCfg->dwMaxMonFlow)
			&&pSysCfg->dwMaxMonFlow)
		{
#if(MD_CSG2015)
			if((p->byAlmStatus & BIT0) == 0)
			{
				p->byAlmStatus |= BIT0;
				mpCSGWriteAlmARD10(0,0x3A,p->MData.Sta[dwNo]);
			}
#endif
		}
		else
			p->byAlmStatus &= ~BIT0;
	}
}

/**************************************************************
 *	函 数 名 : sys_UIUnbal
 *	函数功能 : 统计电压电流不平衡数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : 张东
 *	时    间 : 2015年7月15日
 *	返 回 值 : void
 *	参数说明 : 	
 **************************************************************/
void sys_UIUnbal(void)
{
TSysData *p=gpSysData;
TSysDData *pDayAI;
TSysMData *pMonAI;
WORD wUUnbal,wIUnbal,wUILimit;
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(GetJCMPNo());
	
	if(NULLP == pCfgEx)
		return;
	pDayAI=&p->DData;
	pMonAI=&p->MData;
	wIUnbal = sys_GetIUnbal();
	if(wIUnbal != 0xEEEE)
	{
		if( pDayAI->MM[2].dwTime == 0)
		{//过日初始化数组
			memset(wIUnbalDay,0,sizeof(wIUnbalDay));
			memset(wIUnbalAverageDay,0,sizeof(wIUnbalAverageDay));
		}
		if(pMonAI->MM[0].dwTime == 0)
		{//过月初始化数组
			memset(wIUnbalMon,0,sizeof(wIUnbalMon));
			memset(wIUnbalAverageMon,0,sizeof(wIUnbalAverageMon));
		}
		if(wIUnbal > pDayAI->MM[2].dwVal||(pDayAI->MM[2].dwTime == 0))
		{//日最大值
			pDayAI->MM[2].dwVal = wIUnbal;
			pDayAI->MM[2].dwTime = indw(MREG_Y2KSECS);
		}
		if(wIUnbal < pDayAI->MM[4].dwVal||(pDayAI->MM[4].dwTime == 0))
		{//日最小值
			pDayAI->MM[4].dwVal = wIUnbal;
			pDayAI->MM[4].dwTime = indw(MREG_Y2KSECS);
		}
		if(wIUnbal > pMonAI->MM[0].dwVal||(pMonAI->MM[0].dwTime == 0))
		{//月最大值
			pMonAI->MM[0].dwVal = wIUnbal;
			pMonAI->MM[0].dwTime = indw(MREG_Y2KSECS);
		}
		if(wIUnbal < pMonAI->MM[2].dwVal||(pMonAI->MM[2].dwTime == 0))
		{//月最小值
			pMonAI->MM[2].dwVal = wIUnbal;
			pMonAI->MM[2].dwTime = indw(MREG_Y2KSECS);
		}
		//日、月95%值
		pDayAI->MM[6].dwVal = SortMaxToMin( wIUnbal, 16, &wIUnbalDay[0]);
		pMonAI->MM[4].dwVal = SortMaxToMin( (WORD)pDayAI->MM[6].dwVal, 3, &wIUnbalMon[0]);
		//日、月平均值
		pDayAI->Sta[15] = CalAverage( wIUnbal,3, &wIUnbalAverageDay[0]);
		pMonAI->Sta[15] = CalAverage( wIUnbal,3, &wIUnbalAverageMon[0]);
		if(pCfgEx->wPer_IUnbalOn)
			wUILimit = pCfgEx->wPer_IUnbalOn;
		else if((MTP_JC == MJC_34_220)||(MTP_JC == MJC_34_57))
			wUILimit = 5000;//默认50%
		else if(MTP_JC == MJC_33)
			wUILimit = 3000;//默认30%
		if(wIUnbal > wUILimit)
		{
			pDayAI->Sta[11]++;	
			pMonAI->Sta[11]++;	
		}
		//总运行时间
		pDayAI->Sta[13]	++;	
		if(pDayAI->Sta[13] > 1440)
			pDayAI->Sta[13]	= 1440;
		pMonAI->Sta[13]	++;
		if(gSysTime.Day>1)
		{
			if(pMonAI->Sta[13] > (gSysTime.Day*1440+gSysTime.Hour*60))
				pMonAI->Sta[13] = (gSysTime.Day*1440+gSysTime.Hour*60);
		}
	}
//电压不平衡
	wUUnbal = sys_GetUUnbal();
	if(wUUnbal != 0xEEEE)
	{
		if(pDayAI->MM[3].dwTime == 0)
		{//过日初始化数组
			memset(wUUnbalDay,0,sizeof(wUUnbalDay));
			memset(wUUnbalAverageDay,0,sizeof(wUUnbalAverageDay));
		}
		if(pMonAI->MM[1].dwTime == 0)
		{//过月初始化数组
			memset(wUUnbalMon,0,sizeof(wUUnbalMon));
			memset(wUUnbalAverageMon,0,sizeof(wUUnbalAverageMon));
		}
		if(wUUnbal > pDayAI->MM[3].dwVal||(pDayAI->MM[3].dwTime == 0))
		{//日最大值
			pDayAI->MM[3].dwVal = wUUnbal;
			pDayAI->MM[3].dwTime = indw(MREG_Y2KSECS);
		}
		if(wUUnbal < pDayAI->MM[5].dwVal||(pDayAI->MM[5].dwTime == 0))
		{//日最小值
			pDayAI->MM[5].dwVal = wUUnbal;
			pDayAI->MM[5].dwTime = indw(MREG_Y2KSECS);
		}
		if(wUUnbal > pMonAI->MM[1].dwVal||(pMonAI->MM[1].dwTime == 0))
		{//月最大值
			pMonAI->MM[1].dwVal = wUUnbal;
			pMonAI->MM[1].dwTime = indw(MREG_Y2KSECS);
		}
		if(wUUnbal < pMonAI->MM[3].dwVal||(pMonAI->MM[3].dwTime == 0))
		{//月最小值
			pMonAI->MM[3].dwVal = wUUnbal;
			pMonAI->MM[3].dwTime = indw(MREG_Y2KSECS);
		}
		//日、月95%值
		pDayAI->MM[7].dwVal = SortMaxToMin( wUUnbal, 16, &wUUnbalDay[0]);
		pMonAI->MM[5].dwVal = SortMaxToMin( (WORD)pDayAI->MM[7].dwVal, 3, &wUUnbalMon[0]);
		//日、月平均值
		pDayAI->Sta[16] = CalAverage( wUUnbal,3, &wUUnbalAverageDay[0]);
		pMonAI->Sta[16] = CalAverage( wUUnbal,3, &wUUnbalAverageMon[0]);
		if(pCfgEx->wPer_VUnbalOn)
		{
			wUILimit = pCfgEx->wPer_VUnbalOn;
			if(wUUnbal > wUILimit)
			{
				pDayAI->Sta[12] ++;	
				pMonAI->Sta[12] ++;	
			}
		}
		//总运行时间
		pDayAI->Sta[14] ++;	
		if(pDayAI->Sta[14] > 1440)
			pDayAI->Sta[14] = 1440;
		pMonAI->Sta[14] ++;
		if(gSysTime.Day>1)
		{
			if(pMonAI->Sta[14] > (DWORD)(gSysTime.Day*1440+gSysTime.Hour*60))
				pMonAI->Sta[14] = (DWORD)(gSysTime.Day*1440+gSysTime.Hour*60);
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GetUUnbal
//	函数功能 : 计算电压不平衡值
//	处理过程 : 电压负序/电压正序（通常电压不平衡为负序不平衡）
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015年7月14日
//	返 回 值 : 
//	参数说明 : 
///////////////////////////////////////////////////////////////
WORD sys_GetUUnbal(void)
{
TSysData *p=gpSysData;
WORD wPer_Max=0;
WORD wMPNo = GetJCMPNo();
WORD wNo=MP2PubDev(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);	
	
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return 0xEEEE;
	if(p->SeqData[4])
	{
		wPer_Max = (WORD)((10000*p->SeqData[5])/p->SeqData[4]);	
		wPer_Max = min(wPer_Max,10000);
	}
	else
		wPer_Max	= 0xEEEE;
//	Trace("正序%d-负序%d-零序%d= %d",p->SeqData[4],p->SeqData[5],p->SeqData[3],wPer_Max);
	return wPer_Max;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_GetIUnbal
//	函数功能 : 计算电流不平衡值
//	处理过程 : |x-平均值|/平均值
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015年7月14日
//	返 回 值 : 
//	参数说明 : 
///////////////////////////////////////////////////////////////
WORD sys_GetIUnbal(void)
{
TMPSData *p=gMPSData;
TMPData2 *pData2;
TMPData1 *pData1;
TMPAIDaySta *pDayAI;
TMPAIMonSta *pMonAI;
WORD wTmp;
WORD wIav,wPer_Max,I[3];
BYTE byI,byConnectMode;
WORD wNo=MP2PubDev(GetJCMPNo());
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(GetJCMPNo());	
	
#if(MTP_JC == MJC_33)
	byConnectMode = 0x33;
#else
	byConnectMode = 0x34;
#endif
	if((byConnectMode != pCfgEx->byConnectMode)&&(pCfgEx->byConnectMode))
		byConnectMode = pCfgEx->byConnectMode;
	if((wNo >= MAX_MULTIMETER_NUM)||(NULLP == pCfgEx))
		return 0xEEEE;
	pData2=&p->mpData2[wNo];
	pDayAI=&p->mpData1[wNo].AIDaySta;
	pMonAI=&p->mpData1[wNo].AIMonSta;
	for(byI=0;byI<3;byI++)
	{
		if(pData2->AI.YC[byI+3] < 0)
			I[byI]	= (WORD)(0-pData2->AI.YC[byI+3]);
		else
			I[byI]	= (WORD)pData2->AI.YC[byI+3];
	}

	if(byConnectMode == 0x33)
	{
		if((pData2->AI.dwFlagValid&0x28) != 0x28)
			return 0xEEEE;
		wIav	= (WORD)((I[0]+I[2])/2);
		if(I[0] > wIav)
			wPer_Max	= (WORD)(I[0] - wIav);
		else
			wPer_Max	= (WORD)(I[2] - wIav);
	}
	else // if(pMP->byConnectMode == 0x34)
	{
		if((pData2->AI.dwFlagValid&0x38) != 0x38)
			return 0xEEEE;
		wPer_Max	= 0;
		wIav	= (I[0]+I[1]+I[2])/3;
		for(byI=0;byI<3;byI++)
		{
			if(I[byI] > wIav)
				wTmp	= I[byI] - wIav;
			else
				wTmp	= wIav - I[byI];
			if(wTmp > wPer_Max)
				wPer_Max= wTmp;
		}
	}
	if(wIav > (pCfgEx->dwI_Rated_CON/5))
	{//平均电流大于额定电流的20%开始判断
		wPer_Max = (wPer_Max*10000)/wIav;
		wPer_Max = min(wPer_Max,10000);
	}
	else
		wPer_Max	= 0xEEEE;
	return wPer_Max;	
}

BOOL mpCSGReadUnbal(BYTE byDMType,BYTE byType,DWORD dwNo,BYTE *pData)
{
TSysData *p=gpSysData;
TSysDData *pDayAI;
TSysMData *pMonAI;
	
	if(byDMType == 0)
	{
		pDayAI=&p->DData;
		if((byType == MTP_MM)&&(dwNo>=2&&dwNo<=19))
		{
			((TMM*)pData)->dwValue	= pDayAI->MM[dwNo].dwVal;
			Sec2Time(pDayAI->MM[dwNo].dwTime,&((TMM*)pData)->Time);
			return TRUE;
		}
		else if((byType == MTP_STA)&&(dwNo>=12&&dwNo<=19))
		{
			memcpy(pData,&pDayAI->Sta[dwNo],4);
			return TRUE;
		}
	}
	else if(byDMType == 1)
	{
		pMonAI=&p->MData;

		if((byType == MTP_MM)&&(dwNo<=17))
		{
			((TMM*)pData)->dwValue	= pMonAI->MM[dwNo].dwVal;
			Sec2Time(pMonAI->MM[dwNo].dwTime,&((TMM*)pData)->Time);
			return TRUE;
		}
		else if((byType == MTP_STA)&&(dwNo>=12&&dwNo<=19))
		{
			memcpy(pData,&pMonAI->Sta[dwNo],4);
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGPFSta
//	函数功能 : 统计当日功率因数各区段累计时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015年7月14日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void sys_CSGPFSta(void)
{//功率因数区段统计
TSysData *p=gpSysData;
TSysDData *pDayAI;
TSysMData *pMonAI;
WORD wMPNo = GetJCMPNo();
long nYC;
BYTE byI,byK;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);
	
	if(NULLP == pCfg)
		return;
	pDayAI = &p->DData;
	pMonAI = &p->MData;
	for(byK=0;byK<=3;byK++)
	{
		if(mpReadAI(wMPNo,14+byK,&nYC))
		{
			for(byI=0;byI<=9;byI++)
			{
				if(((nYC/10) <= pCfg->wPer_Factor[byI])||(byI == 9))
				{//若大于前9段全部，则计入第10区段内（小于1）
					break;
				}
			}
			pDayAI->PowerFactor[byK][byI] ++;	
			if(pDayAI->PowerFactor[byK][byI] > 1440)
				pDayAI->PowerFactor[byK][byI]= 1440;
			pMonAI->PowerFactor[byK][byI] ++;
			if(gSysTime.Day>1)
			{
				if(pMonAI->PowerFactor[byK][byI] > (DWORD)(gSysTime.Day*1440+gSysTime.Hour*60))
					pMonAI->PowerFactor[byK][byI] = (DWORD)(gSysTime.Day*1440+gSysTime.Hour*60);
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGReadPF
//	函数功能 : 读当日、月10个功率因数区段累计数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015年7月21日
//	返 回 值 : 
//	参数说明 : byType  0为当日的数据 1为当月的数据 
//			   byNo   0~3总ABC
//			   pData  具体时间
//			   index  区段n
///////////////////////////////////////////////////////////////
BOOL mpCSGReadPF(BYTE byType,BYTE byNo,DWORD *pData,int index)
{
TSysData *p=gpSysData;
TSysDData *pDayAI;
TSysMData *pMonAI;

	
	pDayAI = &p->DData;
	pMonAI = &p->MData;
	
	CHECKPTR(pData,FALSE);
	if((index >= 10)|| (byNo>4))
	{
		return FALSE;
	}
	if(0 == byType)
	{
		*pData = pDayAI->PowerFactor[byNo][index];
	}
	else
	{
		*pData = pMonAI->PowerFactor[byNo][index];
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_WriteSeq
//	函数功能 : 统计当日、月电流电压正序、负序、零序极值及发生事件
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015年7月21日
//	返 回 值 : 
//	参数说明 :  DWORD dwNo
//				long nAI
///////////////////////////////////////////////////////////////
void sys_WriteSeq(DWORD dwNo,long nAI)
{
TSysData *p=gpSysData;
TSysDData *pDayAI;
TSysMData *pMonAI;

	pDayAI = &p->DData;
	pMonAI = &p->MData;
	p->SeqData[dwNo] = nAI;
	if((DWORD)abs(nAI) > pDayAI->MM[dwNo+8].dwVal||pDayAI->MM[dwNo+8].dwTime == 0)
	{//日最大值
		pDayAI->MM[dwNo+8].dwVal  = (DWORD)nAI;
		pDayAI->MM[dwNo+8].dwTime = indw(MREG_Y2KSECS);
	}
	if((DWORD)abs(nAI) < pDayAI->MM[dwNo+14].dwVal||pDayAI->MM[dwNo+14].dwTime == 0)
	{//日最最小值
		pDayAI->MM[dwNo+14].dwVal  = (DWORD)nAI;
		pDayAI->MM[dwNo+14].dwTime = indw(MREG_Y2KSECS);
	}
	if((DWORD)abs(nAI) > pMonAI->MM[dwNo+6].dwVal||pMonAI->MM[dwNo+6].dwTime == 0)
	{//月最大值
		pMonAI->MM[dwNo+6].dwVal  = (DWORD)nAI;
		pMonAI->MM[dwNo+6].dwTime = indw(MREG_Y2KSECS);
	}	
	if((DWORD)abs(nAI) > pMonAI->MM[dwNo+12].dwVal||pMonAI->MM[dwNo+12].dwTime == 0)
	{//日最大值
		pMonAI->MM[dwNo+12].dwVal  = (DWORD)nAI;
		pMonAI->MM[dwNo+12].dwTime = indw(MREG_Y2KSECS);
	}

}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CTSta
//	函数功能 : 读当前CT状态数据
//	处理过程 : 当前数据存储之前与上一次状态对比，写告警事件的发生与恢复
//	备    注 : 两种状态切换时，先对上次告警恢复，在产生下个告警。
//	作    者 : 张东
//	时    间 : 2015年7月21日
//	返 回 值 : void 
//	参数说明 : 
///////////////////////////////////////////////////////////////
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)

DWORD dwCTChkFlag = 0;
DWORD dwCTMinCnt[2*3] = {0};
#define MAX_MINS_CNT			5
#define KL_INDEX(n)				(n)
#define DL_INDEX(n)				((n)+3)
#define KL_FLAG(n)				(1<<(n))
#define DL_FLAG(n)				(1<<((n)+3)) 
#define ISBINBIT(n)				(!(n&(n-1)))
#define KL_TAG					0x0a
#define DL_TAG					0x07
static void KLDLProcesser(DWORD dwFlag,BYTE byIndex,BYTE byTage,BYTE byPhase,BYTE status)
{
BYTE byRc;
DWORD dwTime = indw(MREG_Y2KSECS);
DWORD dwMaxTime = 0;

	if(ISBINBIT(dwFlag))
		byRc = (BYTE)dwCTChkFlag&dwFlag;					//标志位是否被置位 ???????????????????????????????????????????? 是否够？？？？？？？？
	else if(ISBINBIT(~dwFlag))
		byRc = (BYTE)(!(dwCTChkFlag&(~dwFlag)));			//标志位是否被解除
	else
		return;
	if(byTage == 0x0a)
	{//开路判断延时	
		dwMaxTime = MAX_MINS_CNT;
	}
	else
	{
		//短路判断延时
		dwMaxTime = 1;
	}
	if(!byRc)
	{
		dwCTMinCnt[byIndex]++;
		if(dwCTMinCnt[byIndex] >= dwMaxTime )
		{
			mpCSGWriteAlmARD2(0,byTage+byPhase,dwTime,status);
			if(ISBINBIT(dwFlag))
				dwCTChkFlag |= dwFlag;		//置位
			else
				dwCTChkFlag &= dwFlag;		//解除
			dwCTMinCnt[byIndex] = 0;
		}
	}
}
extern BYTE CTStatus[3];
extern DWORD CTStatusLcd[3];
void sys_CTSta(void)
{
TSysData *p=gpSysData;
BYTE byI,byABCSta;
	
	for(byI=0;byI<3;byI++)
	{
		byABCSta = CTStatus[byI];
		//0	正常、1 开路、2 短路 3、带载正常 4、部分短路 55其他
		switch(byABCSta)
		{
		case 0x00:
		case 0x03:
			//本次正常
			KLDLProcesser(~KL_FLAG(byI),KL_INDEX(byI),KL_TAG,byI,0x00);	
			KLDLProcesser(~DL_FLAG(byI),DL_INDEX(byI),DL_TAG,byI,0x00);	
			break;
		case 0x01:
			if(!IsAlm(4,byI))
				KLDLProcesser(KL_FLAG(byI),KL_INDEX(byI),KL_TAG,byI,0x01);	
			break;
		case 0x02:
		case 0x04:
			KLDLProcesser(DL_FLAG(byI),DL_INDEX(byI),DL_TAG,byI,0x01);			
			break;
		case 0x55:
		default:
			break;
		}
	}
}
#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_ReadRSta
//	函数功能 : 读当前日月统计数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月7日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwNo,-见sys_AddSta
//				BYTE byType,0-当日，1-当月
//				DWORD *pData
///////////////////////////////////////////////////////////////
BOOL sys_ReadRSta(DWORD dwNo,BYTE byType,DWORD *pData)	
{
TSysData *p=gpSysData;

	if(byType == 0)
		*pData	= p->DData.Sta[dwNo];
	else
		*pData	= p->MData.Sta[dwNo];
	return TRUE;	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_WriteAI
//	函数功能 : 系统遥测数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月7日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,0-GPRS信号强度，1-充电电池电压，2-时钟电池电压，3-温度，4~13-路由表
//				DWORD dwVal
///////////////////////////////////////////////////////////////
void sys_WriteAI(DWORD dwNo,DWORD dwVal)
{
TSysData *p=gpSysData;

	if(dwNo == 0)
	{//信号强度
		if(dwVal > p->DData.MM[1].dwVal)
		{
			p->DData.MM[1].dwVal	= dwVal;
			p->DData.MM[1].dwTime	= indw(MREG_Y2KSECS);
		}
		if((p->DData.MM[0].dwTime == 0)||(dwVal < p->DData.MM[0].dwVal))
		{
			p->DData.MM[0].dwVal	= dwVal;
			p->DData.MM[0].dwTime	= indw(MREG_Y2KSECS);
		}
		Var.byModuleSignal	= (BYTE)dwVal;
	}
	else if(dwNo == 2) 
	{//时钟电池是否欠压
		if(gdwRunCount > 30000)
		{
			if(dwVal < 300)
			{
				if((p->byAlmStatus & BIT1) == 0)
				{
#if(MD_CSG2015)
					if(CSGAlmIsCheck(50))
					{
						mpCSGWriteAlmARD1(0,50,1);//终端时钟电池欠压发生
					}
#endif
				}				
				p->byAlmStatus |= BIT1;
				Var.bySysStatus	|= BIT0;

			}
			else
			{
				if((p->byAlmStatus & BIT1) == BIT1)
				{
					if(dwVal >= 330)//时钟电池3.6V很稳定，一般不超过正负0.05V
					{//电表超过3.4V才恢复，考虑到误差，此处3.3V
#if(MD_CSG2015)
						if(CSGAlmIsCheck(50))
						{
							mpCSGWriteAlmARD1(0,50,0);
						}
#endif				
						p->byAlmStatus &= ~BIT1;
						Var.bySysStatus	&= ~BIT0;
					}
				}
			}
		}
		else
			Var.bySysStatus	&= ~BIT0;
	}		
	p->AI[dwNo]		= dwVal;
	p->dwAIValid	|= (1<<dwNo);
}

BOOL sys_ReadAI(DWORD dwNo,DWORD *pdwVal)
{
TSysData *p=gpSysData;

	*pdwVal	= p->AI[dwNo];
	return ((p->dwAIValid & (1<<dwNo)) != 0);
}

/**************************************************************
 *	函 数 名 : sysSaveNvRam
 *	函数功能 : 保留NvRAM
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月15日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void sysSaveNvRam(void)
{
TSysData *p=gpSysData;
char szName[]=DATA_PATH"/NVRAM/SYSDATA.NVM";
TFileWrite FW;

	p->dwImagicB = IMAGIC_START;
	p->dwImagicE = IMAGIC_END;
	FW.iszName	= szName;
	FW.idwOffset= 0;
	FW.idwBufLen= sizeof(TSysData);
	FW.ipvBuf	= p;
	FileWrite(&FW);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sysFreshDaemon
//	函数功能 : 定时刷新任务
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月10日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void sysFreshDaemon(void)
{
TSysData *p=gpSysData;
TSysCfg *pSys = &gSysCfg;
DWORD dwTime=indw(MREG_Y2KSECS)/15;
WORD wTmp;

	if(pSys->byPwdFlag)
	{
		if((DWORD)(indw(MREG_Y2KSECS)-pSys->dwPwdErrTime)>60*60*24)
			pSys->byPwdFlag = 0;
	}
	if((dwTime == p->dwLastFreshTime)
		||(!IsACSupply()))
		return;
	if((dwTime%4) == 0)
	{//供电时间
		sys_AddSta(0,1);
		sys_UIUnbal();
		sys_CSGPFSta();
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
		sys_CTSta();
#endif
	}
	//刷新AD数据
	if(adResultRead(AD_BAT_VOLT,&wTmp))
		sys_WriteAI(1,wTmp);
	if(adResultRead(AD_CLOCK_VOLT,&wTmp))
		sys_WriteAI(2,wTmp);
	if(adResultRead(AD_LCD_VOLT,&wTmp))
		sys_WriteAI(3,wTmp);
	p->dwLastFreshTime = dwTime;		
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ResetSysData
//	函数功能 : 初始化终端数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月27日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ResetSysData(void)
{
TSysData *p=gpSysData;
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
		byYear--;
		byMon	= 12;
		dwTime2	= MDW(byYear,byMon,0,0);
	}
	memset(p,0,sizeof(TSysData));
	//用于判断数据区初始化之后的首次停电时间
	//p->DData.Sta[6]	= 1440-(gSysTime.Hour*60+gSysTime.Min);	
	memcpy(&Time,&gSysTime,sizeof(TTime));
	Time.Mon++;
	Time.Day	= 1;
	Time.Hour	= 0;
	Time.Min	= 0;
	if(Time.Mon > 12)
	{
		Time.Mon = 1;
		Time.wYear++;		
	}
	//p->MData.Sta[6]	= Time2Min(&Time)-Time2Min(&gSysTime);
	p->dwLastDSTM	= (dwTime/1440)*1440;
	p->dwLastMSTM	= dwTime2;
}



