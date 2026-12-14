#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : mphis.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 2004年2月4日
//	项目名称 : DF6200
//	操作系统 : 
//	备    注 :
/*	历史记录 :  
zd  2015-10-08 修改临时存储变量的使用
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#define MAX_FILE_NAME 100		/*路径+文件名最大长度*/
//曲线数据存贮间隔
#define VIPMP_DATA_SAVE_STEP	15
//需要存贮的曲线数据列表
#if(HAVE_CI_FV == YES)//不带费率
const BYTE CITab[]={
	0,	1,	2,	3,	4,	5,	6,	7,	8,	9,	
	10,	11,	12,	13,	14,	15,	16,	17,	18,	19,
	20,	21,	22,	23,	24,	25,	26,	27,	28,	29,
	30,	31,	32,	33,	34,	35,	36,	37,	38,	39};
#else 
const BYTE CITab[]={
	0,					5,
	10,					15,	
	20,					25,	
	30,					35	};
#endif
const BYTE YC1Tab[]={0,1,2,3,4,5,14,15,16,17,18,19,20,21,22,23,24,29};
const BYTE YC2Tab[]={6,7,8,9,10,11,12,13,25,26,27,28,30,31,32,33};
extern BYTE GetMinFrzInterval(void);

static void _mpPubAutoFrz(DWORD dwTimeNew)
{//自动抄表日冻结(电量和需量)//未测
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
TMPHAutoDayData *pHAutoDayData=(TMPHAutoDayData*)pHisBuf->Buf; 
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwBlockLen,dwOffset;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
BYTE byJ;

	SM_P(MPV_HIS);
	DF_sprintf(iszName,DATA_PATH"/DAYS/PULIMPEX.DCI");
	//由当前时间点的实时数据冻结
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
		memcpy(&pHAutoDayData->MPHAutoDayData2[byJ].DCIXL,&pData1[byJ].RCIXL,sizeof(TMPCIXL2));
	memcpy(pHAutoDayData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
	dwBlockLen	= sizeof(TMPHAutoDayData);
	dwOffset	= ((dwTimeNew/1440)%DAYS_SAVE)*dwBlockLen;
	pHAutoDayData->dwSaveTime= dwTimeNew;
	FW.iszName	= iszName;
	FW.ipvBuf	= pHAutoDayData;
	FW.idwBufLen= dwBlockLen;
	FW.idwOffset= dwOffset;
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	FileWrite(&FW);
	SM_V(MPV_HIS);
}

static void _mpPubCurFrz(DWORD dwTime,BYTE byInterval)
{//公变曲线冻结
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
TMPData2 *pData2=p->mpData2;
TMPHData *pHData=(TMPHData*)pHisBuf->Buf; 
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwBlockLen,dwOffset;
BYTE byI,byJ;
#if(MOS_MSVC)
TTime Time;
#endif

	DF_sprintf(iszName,DATA_PATH"/CURV/PULICMP.AI");
	SM_P(MPV_HIS);
	pHisBuf->DataType = 0xFF;
	//更新数据到历史文件中
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{//电量		
		for(byI=0;byI<CI_NUM;byI++)
			pHData->MPHData2[byJ].CI[byI]	= pData1[byJ].RCIXL.CI[CITab[byI]];
		//遥测量
		for(byI=0;byI<YC1_NUM;byI++)
			pHData->MPHData2[byJ].YC1[byI]  = pData2[byJ].AI.YC[YC1Tab[byI]];
		for(byI=0;byI<YC2_NUM;byI++)
			pHData->MPHData2[byJ].YC[byI]   = pData2[byJ].AI.YC[YC2Tab[byI]];
		pHData->MPHData2[byJ].dwAIFreshTM	= pData2[byJ].AI.dwFreshTM;
		pHData->MPHData2[byJ].dwFlagAIValid = pData2[byJ].AI.dwFlagValid;
		pHData->MPHData2[byJ].dwCIFreshTM	= pData1[byJ].RCIXL.dwCIFreshTM[0];
		memcpy(pHData->MPHData2[byJ].FlagCIValid,pData1[byJ].RCIXL.FlagCIValid,sizeof(pHData->MPHData2[byJ].FlagCIValid));
	}
	memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(pHData->MPList));
	dwBlockLen	= sizeof(TMPHData);
	pHData->dwSaveTime = (DWORD)(dwTime-byInterval);
#if(MOS_MSVC)
	Min2Time(pHData->dwSaveTime,&Time);
	Trace("SaveTime:%u-%u-%u %u-%u",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
#endif
	dwOffset= GetHisOffset(pHData->dwSaveTime,dwBlockLen,byInterval);
	FW.iszName			= iszName;
	FW.ipvBuf			= pHData;
	FW.idwBufLen		= dwBlockLen;
	FW.idwOffset		= dwOffset;
	FileWrite(&FW);
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	SM_V(MPV_HIS);	
}

void _mpPubSaveDayFrz(DWORD dwTimeNew)
{//存贮公变日冻结电量
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
char iszName[MAX_FILE_NAME];
DWORD dwBlockLen,dwOffset;
TMPHDayData *pHData=(TMPHDayData*)pHisBuf->Buf;
BOOL bSaveLast=TRUE;
TSysCfg *pSysCfg=&gSysCfg;
TFileWrite FW;
TFileRead FR;
BYTE byJ; 
WORD wMPNo,wNo;
BYTE byW=0;

	DF_sprintf(iszName,DATA_PATH"/DAYS/PULICMP.DAI");
	//1、存贮上日冻结电量、需量
	//读出昨日数据(统计数据和冻结数据分2次存贮)
	SM_P(MPV_HIS);	
	dwBlockLen	= sizeof(TMPHDayData);	
	dwOffset	= ((p->dwPubMPLastDSTM/1440)%DAYS_SAVE)*dwBlockLen;
	FR.iszName	= iszName;
	FR.ipvBuf	= pHData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	if(FileRead(&FR) == 0)
	{	
		if(pHData->dwSaveTime == p->dwPubMPLastDSTM)
			bSaveLast	= FALSE;
	}
	if(bSaveLast)
	{//不存在上日,则统计数据应该为无效数据，需要清除
		for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
		{
			memset(&pHData->MPHDayData2[byJ].AIDaySta,0,sizeof(TMPAIDaySta));
		}
		memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
	}
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{//上日电量数据		
		wMPNo	= pHData->MPList[byJ];
		if(mp_IsValid(wMPNo))
		{
			wNo		= MP2PubDev(wMPNo);
			if(wNo < MAX_MULTIMETER_NUM)
			{
				if(pData1[wNo].DCIXL[0].FlagCIValid[0] || pData1[wNo].DCIXL[0].FlagCIValid[1])
				{
					byW		= 1;
					memcpy(pHData->MPHDayData2[byJ].DCIXL.CI,pData1[wNo].DCIXL[0].CI,sizeof(pHData->MPHDayData2[byJ].DCIXL.CI));			
					memcpy(pHData->MPHDayData2[byJ].DCIXL.FlagCIValid,pData1[wNo].DCIXL[0].FlagCIValid,sizeof(pHData->MPHDayData2[byJ].DCIXL.FlagCIValid));			
					memcpy(pHData->MPHDayData2[byJ].DCIXL.FlagCIValidEx,pData1[wNo].DCIXL[0].FlagCIValidEx,sizeof(pHData->MPHDayData2[byJ].DCIXL.FlagCIValidEx));			
					memcpy(pHData->MPHDayData2[byJ].DCIXL.dwCIFreshTM,pData1[wNo].DCIXL[0].dwCIFreshTM,sizeof(pHData->MPHDayData2[byJ].DCIXL.dwCIFreshTM));
				}	
				if(pData1[wNo].DCIXL[0].dwFlagXLValid)
				{
					byW		= 1;
					memcpy(pHData->MPHDayData2[byJ].DCIXL.XL,pData1[wNo].DCIXL[0].XL,sizeof(pHData->MPHDayData2[byJ].DCIXL.XL));			
					pHData->MPHDayData2[byJ].DCIXL.dwFlagXLValid= pData1[wNo].DCIXL[0].dwFlagXLValid;
					memcpy(pHData->MPHDayData2[byJ].DCIXL.dwXLFreshTM,pData1[wNo].DCIXL[0].dwXLFreshTM,sizeof(pHData->MPHDayData2[byJ].DCIXL.dwXLFreshTM));
				}
			}
		}		
	}
	if(byW && p->dwPubMPLastDSTM)
	{//有数据需要更新
		pHData->dwSaveTime= p->dwPubMPLastDSTM;
		FW.iszName		= iszName;
		FW.ipvBuf		= pHData;
		FW.idwBufLen	= dwBlockLen;
		FW.idwOffset	= dwOffset;
		FileWrite(&FW);
	}
	//2、存贮上月统计数据
	//读出昨日数据(统计数据和冻结数据分2次存贮)
	memset(pHData->MPHDayData2,0,sizeof(pHData->MPHDayData2));
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{
		wMPNo	= PubDev2MP(byJ);
		if(mp_IsValid(wMPNo))
		{
			memcpy(&pHData->MPHDayData2[byJ].AIDaySta,&pData1[byJ].AIDaySta,sizeof(TMPAIDaySta));	
			memcpy(&pHData->MPHDayData2[byJ].DCIXL,&pData1[byJ].RCIXL,sizeof(TMPCIXL2));	
		}
	}
	memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
	dwBlockLen	= sizeof(TMPHDayData);	
	dwOffset	= ((dwTimeNew/1440)%DAYS_SAVE)*dwBlockLen;
	pHData->dwSaveTime	= dwTimeNew;	
	FW.iszName			= iszName;
	FW.ipvBuf			= pHData;
	FW.idwBufLen		= dwBlockLen;
	FW.idwOffset		= dwOffset;
	FileWrite(&FW);
	//清除数据有效标识
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{
		memset(&pData1[byJ].AIDaySta,0,sizeof(TMPAIDaySta));
		memset(&pData1[byJ].DCIXL,0,sizeof(TMPCIXL2));
		memset(&pData1[byJ].RCIXL,0,sizeof(TMPCIXL2));
	}
	p->dwPubMPLastDSTM	= dwTimeNew;
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	SM_V(MPV_HIS);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpSaveDayDataEx
//	函数功能 : 公变历史数据补存
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月14日
//	返 回 值 : void
//	参数说明 : DWORD dwTimeNew,
//				BYTE byPortNo
///////////////////////////////////////////////////////////////
void mpSaveDayDataEx(DWORD dwTimeNew,BYTE byPortNo)
{
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
DWORD dwTime=(dwTimeNew/1440)*1440;
TSysCfg *pSysCfg=&gSysCfg;
TMPHDayData *pHData=(TMPHDayData*)pHisBuf->Buf; 
DWORD dwBlockLen,dwOffset;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TFileRead FR;
BOOL bSaveLast=TRUE;//是否需存贮上日数据
BYTE byJ;
WORD wMPNo,wNo,wW=0;
TMP *pMP;

	DF_sprintf(iszName,DATA_PATH"/DAYS/PULICMP.DAI");
	SM_P(MPV_HIS);
	dwBlockLen = sizeof(TMPHDayData);	
	dwOffset = ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
	FR.iszName	= iszName;
	FR.ipvBuf	= pHData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	if(FileRead(&FR) == 0)
	{	
		if(pHData->dwSaveTime == dwTime)
			bSaveLast	= FALSE;
	}
	if(bSaveLast)//不存在上日
	{
		for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
		{
			memset(&pHData->MPHDayData2[byJ].AIDaySta,0,sizeof(TMPAIDaySta));
		}
		memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
	}		
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{
		//07规约直接
		wMPNo	= pHData->MPList[byJ];
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(pMP->Cfg.Met.byPortNo != byPortNo)
			continue;
		wNo		= MP2PubDev(wMPNo);
		if(wNo < MAX_MULTIMETER_NUM)
		{//07规约有上日冻结数据
			if(p->abySaveAcess[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07)))
			{
				wW++;
				memcpy(pHData->MPHDayData2[byJ].DCIXL.CI,pData1[wNo].DCIXL[1].CI,sizeof(pHData->MPHDayData2[byJ].DCIXL.CI));			
				memcpy(pHData->MPHDayData2[byJ].DCIXL.dwCIFreshTM,pData1[wNo].DCIXL[1].dwCIFreshTM,sizeof(pHData->MPHDayData2[byJ].DCIXL.dwCIFreshTM));
				memcpy(pHData->MPHDayData2[byJ].DCIXL.FlagCIValid,pData1[wNo].DCIXL[1].FlagCIValid,sizeof(pData1[byJ].DCIXL[1].FlagCIValid));				
			}
		}
	}
	if(wW)
	{		
		pHData->dwSaveTime= dwTime;
		FW.iszName		= iszName;
		FW.ipvBuf		= pHData;
		FW.idwBufLen	= dwBlockLen;
		FW.idwOffset	= dwOffset;
		FileWrite(&FW);		
	}
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{//已存贮结束，数据清0		
		memset(pData1[byJ].DCIXL[1].FlagCIValid,0,sizeof(pData1[byJ].DCIXL[1].FlagCIValid));
	}
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	SM_V(MPV_HIS);
}

static void _mpPubSaveMFrz(DWORD dwTimeNew)
{
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
char iszName[MAX_FILE_NAME];
TMPHMonData *pHData=(TMPHMonData*)pHisBuf->Buf; 
DWORD dwOffset,dwBlockLen=sizeof(TMPHMonData);
TSysCfg *pSysCfg=&gSysCfg;
BYTE byYear=HHBYTE(p->dwPubMPLastMSTM),byMon=HLBYTE(p->dwPubMPLastMSTM),byJ,byW=0;
TFileWrite FW;
TFileRead FR;
BOOL bExistLast=TRUE;
WORD wMPNo,wNo;

	dwOffset	= (byMon-1)*dwBlockLen;//上月数据偏移
	DF_sprintf(iszName,DATA_PATH"/MONS/PULICMP.MAI");
	SM_P(MPV_HIS);
	FR.iszName	= iszName;
	FR.ipvBuf	= pHData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	if(FileRead(&FR) == 0)
	{
		if(pHData->dwSaveTime != p->dwPubMPLastMSTM)//张东修改，这个地方不能等于，否则正常过月会出现统计数据每次都会被下面清空
			bExistLast	= FALSE;
	}
	if(!bExistLast)
	{
		for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
			memset(&pHData->MPHMonData2[byJ].AIMonSta,0,sizeof(TMPAIMonSta));
		memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
	}
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{
		wMPNo	= pHData->MPList[byJ];
		if(mp_IsValid(wMPNo))
		{
			wNo	= MP2PubDev(wMPNo);
			if(wNo < MAX_MULTIMETER_NUM)
			{
				if(pData1[wNo].MonCIXL.FlagCIValid[0] || pData1[wNo].MonCIXL.FlagCIValid[1])
				{
					byW		= 1;
					memcpy(pHData->MPHMonData2[byJ].MCIXL.CI,pData1[wNo].MonCIXL.CI,sizeof(pHData->MPHMonData2[byJ].MCIXL.CI));			
					memcpy(pHData->MPHMonData2[byJ].MCIXL.FlagCIValid,pData1[wNo].MonCIXL.FlagCIValid,sizeof(pHData->MPHMonData2[byJ].MCIXL.FlagCIValid));			
					memcpy(pHData->MPHMonData2[byJ].MCIXL.FlagCIValidEx,pData1[wNo].MonCIXL.FlagCIValidEx,sizeof(pHData->MPHMonData2[byJ].MCIXL.FlagCIValidEx));			
					memcpy(pHData->MPHMonData2[byJ].MCIXL.dwCIFreshTM,pData1[wNo].MonCIXL.dwCIFreshTM,sizeof(pHData->MPHMonData2[byJ].MCIXL.dwCIFreshTM));
				}
				else
				{
					byW		= 1;
					memcpy(pHData->MPHMonData2[byJ].MCIXL.CI,pData1[wNo].MonCIXL.CI,sizeof(pHData->MPHMonData2[byJ].MCIXL.CI));			
					memcpy(pHData->MPHMonData2[byJ].MCIXL.FlagCIValid,pData1[wNo].MonCIXL.FlagCIValidEx,sizeof(pHData->MPHMonData2[byJ].MCIXL.FlagCIValid));			
					memcpy(pHData->MPHMonData2[byJ].MCIXL.FlagCIValidEx,pData1[wNo].MonCIXL.FlagCIValidEx,sizeof(pHData->MPHMonData2[byJ].MCIXL.FlagCIValidEx));			
					memcpy(pHData->MPHMonData2[byJ].MCIXL.dwCIFreshTM,pData1[wNo].MonCIXL.dwCIFreshTM,sizeof(pHData->MPHMonData2[byJ].MCIXL.dwCIFreshTM));
				}
				if(pData1[wNo].MonCIXL.dwFlagXLValid)
				{
					byW		= 1;
					memcpy(pHData->MPHMonData2[byJ].MCIXL.XL,pData1[byJ].MonCIXL.XL,sizeof(pHData->MPHMonData2[byJ].MCIXL.XL));			
					pHData->MPHMonData2[byJ].MCIXL.dwFlagXLValid= pData1[byJ].MonCIXL.dwFlagXLValid;
					memcpy(pHData->MPHMonData2[byJ].MCIXL.dwXLFreshTM,pData1[byJ].MonCIXL.dwXLFreshTM,sizeof(pHData->MPHMonData2[byJ].MCIXL.dwXLFreshTM));
				}
			}
		}
	}
	if(byW && p->dwPubMPLastMSTM)
	{
		pHData->dwSaveTime	= p->dwPubMPLastMSTM;
		memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
		FW.iszName	= iszName;
		FW.ipvBuf	= pHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset;
		FileWrite(&FW);
		pHisBuf->DataType	= 0xFF;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= 0xFF;
	}
	//2、存贮统计数据
	dwOffset	= (HLBYTE(dwTimeNew)-1)*dwBlockLen;//上月数据偏移	
	//存贮月电量数据	
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{
		memcpy(&pHData->MPHMonData2[byJ].AIMonSta,&pData1[byJ].AIMonSta,sizeof(TMPAIMonSta));
		memcpy(&pHData->MPHMonData2[byJ].MCIXL,&pData1[byJ].RCIXL,sizeof(TMPCIXL2));
	}
	pHData->dwSaveTime	= dwTimeNew;
	memcpy(pHData->MPList,pSysCfg->awPubDev,sizeof(WORD)*MAX_MULTIMETER_NUM);
	FW.iszName	= iszName;
	FW.ipvBuf	= pHData;
	FW.idwBufLen= dwBlockLen;
	FW.idwOffset= dwOffset;
	FileWrite(&FW);
	p->dwPubMPLastMSTM	= dwTimeNew;
	//更新上月数据
	for(byJ=0;byJ<MAX_MULTIMETER_NUM;byJ++)
	{		
		memset(pData1[byJ].AIMonSta.MM,0,sizeof(pData1[byJ].AIMonSta.MM) );
		memset(&pData1[byJ].AIMonSta.Other[16],0,sizeof(DWORD)*59 );
		memset(pData1[byJ].AIMonSta.MM_BP,0,sizeof(pData1[byJ].AIMonSta.MM_BP));
		memset(&pData1[byJ].MonCIXL,0,sizeof(TMPCIXL2) );
		memset(pData1[byJ].AIMonSta.XBMM,0,sizeof(pData1[byJ].AIMonSta.XBMM));
	}		
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	SM_V(MPV_HIS);

}

static void _mpSavePubData(DWORD dwTimeNew)
{
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
BYTE byInterval=GetMinFrzInterval(); 
DWORD dwTime=(dwTimeNew/byInterval)*byInterval,dwTmp;
TTime Time;

	if(IsAutoFrzTime(dwTimeNew))
	{//自动抄表日冻结时间
		_mpPubAutoFrz(dwTimeNew);
	}
	//曲线冻结
	if (p->dwPubMPLastSTM == 0)		
		p->dwPubMPLastSTM = dwTime;
	
	if(p->dwPubMPLastSTM > dwTime)	
		p->dwPubMPLastSTM = dwTime;
	
	dwTmp = (DWORD)(dwTime-p->dwPubMPLastSTM);
	if(dwTmp >= byInterval)
	{
		_mpPubCurFrz(dwTime,byInterval);
		p->dwPubMPLastSTM	= dwTime;		
	}
	//日冻结	
	dwTime	= ((dwTimeNew/1440)*1440);
	if(p->dwPubMPLastDSTM > dwTime)
		p->dwPubMPLastDSTM = dwTime-1440;
	dwTmp = dwTime-p->dwPubMPLastDSTM;
	if(dwTmp >= 1440)
	{//时间事件发生标识		
#if(MD_CSG2015)
		memset(p->abyTimeErr,0,sizeof(p->abyTimeErr));	//时间错，每日上送告警标识
		memset(p->abyDDAlm,0,sizeof(p->abyDDAlm));		//剩余电费不足,每日上送告警标识
	#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)	
		memset(p->abyBatErr,0,sizeof(p->abyBatErr));	//时钟电池错误		
		memset(p->abyFlyErr,0,sizeof(p->abyFlyErr));
	#endif
		p->dwLastTimeErrUp	= dwTime;					//上次上送异常报警时间（没恢复前每日必须上报一次的告警）
#endif
		//保存日冻结数据
		_mpPubSaveDayFrz(dwTime);				
		//月冻结
		Min2Time(dwTimeNew,&Time);
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
		dwTime	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
		if(dwTime != p->dwPubMPLastMSTM)
		{
			_mpPubSaveMFrz(dwTime);			
		}
	}	
}

#if(MAX_ZBMULTIMETER_NUM)
//5月1日时，可以冻结4月1日~4月30日抄到的3月份的月冻结数据（电表的上一结算日电量），
//可以冻结4月份由终端冻结的统计和不具备上月冻结数据的月冻结数据
static void _mpSaveVipMonData2(DWORD dwTimeNew)
{
TMPSData *p=gMPSData;
TMPVipMetData1 *pVipData1=p->mpVipMetData1;
DWORD dwRc,dwTime,dwOffset,dwBlockLen=sizeof(TMPVIPHDMData);
TMPVIPHDMData *pVipHData=(TMPVIPHDMData*)pHisBuf->Buf; 
TSysCfg *pSysCfg=&gSysCfg;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
BYTE byJ,byW;
TTime Time;
TFileRead FR;
WORD wMPNo,wNo,wI;

	Min2Time(dwTimeNew,&Time);  //10-01
	Time.Mon--;					//9月
	if(Time.Mon == 0)
	{
		Time.Mon	= 12;
		Time.wYear--;
	}
	//由终端冻结的数据时标
	dwTime	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
	if(p->dwVipMPLastMSTM > dwTime)
		p->dwVipMPLastMSTM = dwTime;	
	if(dwTime == p->dwVipMPLastMSTM)
		return;
	SM_P(MPV_HIS);
	//1、补存上上月电量、需量等电表冻结数据
	dwOffset	= (HLBYTE(p->dwVipMPLastMSTM)-1)*dwBlockLen;	
	DF_sprintf(iszName,DATA_PATH"/MONS/VIPMP.MAI");
	//读出上月数据
	FR.iszName	= iszName;
	FR.ipvBuf	= pVipHData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	dwRc	= FileRead(&FR);
	if(dwRc || (pVipHData->dwSaveTime != p->dwVipMPLastMSTM))
	{
		memset(pVipHData,0,sizeof(TMPVIPHDMData));
		memcpy(pVipHData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
	}
	byW			= 0;
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
 	{
		wMPNo	= pVipHData->MPList[wI];
		if(mp_IsValid(wMPNo))
		{
			wNo		= MP2VipDev(wMPNo);
			if(wNo >= MAX_ZBMULTIMETER_NUM)
				continue;
			if(pVipData1[wNo].MonVipMPCIXL.dwValidFlag[0] || pVipData1[wNo].MonVipMPCIXL.dwValidFlag[1])
			{//由表冻结且数据有效
				byW	= 1;
				memcpy(pVipHData->MPHVipData2[wI].CI,pVipData1[wNo].MonVipMPCIXL.CI,sizeof(pVipHData->MPHVipData2[wI].CI)); 		
				memcpy(pVipHData->MPHVipData2[wI].adwFlagCIValid,pVipData1[wNo].MonVipMPCIXL.dwValidFlag,sizeof(pVipHData->MPHVipData2[wI].adwFlagCIValid)); 		
				pVipHData->MPHVipData2[wI].dwFreshTM	= pVipData1[wNo].MonVipMPCIXL.dwCIFreshTime[0];
			}
			if(pVipData1[wNo].MonVipMPCIXL.dwXLValidFlag)
			{//由表冻结且数据有效
				byW	= 1;
				memcpy(pVipHData->MPHVipData2[wI].XL,pVipData1[wI].MonVipMPCIXL.XL,sizeof(pVipHData->MPHVipData2[wI].XL)); 						
				pVipHData->MPHVipData2[wI].dwXLValidFlag	= pVipData1[wI].MonVipMPCIXL.dwXLValidFlag&0x3F;
			}
		}		
 	}
	if(byW && p->dwVipMPLastMSTM)
	{//更新数据文件
		pVipHData->dwSaveTime= p->dwVipMPLastMSTM;
		FW.iszName	= iszName;
		FW.ipvBuf	= pVipHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset;
		FileWrite(&FW);
	}
	//2、存贮上月终端冻结数据	
	dwOffset	= (HLBYTE(dwTime)-1)*dwBlockLen;
	memset(pVipHData,0,sizeof(TMPVIPHDMData));
	for(byJ=0;byJ<MAX_ZBMULTIMETER_NUM;byJ++)
 	{
		memcpy(pVipHData->MPHVipData2[byJ].CI,pVipData1[byJ].RVipMPCIXL.CI,sizeof(pVipHData->MPHVipData2[byJ].CI)); 		
		memcpy(pVipHData->MPHVipData2[byJ].adwFlagCIValid,pVipData1[byJ].RVipMPCIXL.dwValidFlag,sizeof(pVipHData->MPHVipData2[byJ].adwFlagCIValid)); 		
		pVipHData->MPHVipData2[byJ].dwFreshTM	= pVipData1[byJ].RVipMPCIXL.dwCIFreshTime[0];
		memcpy(pVipHData->MPHVipData2[byJ].XL,pVipData1[byJ].RVipMPCIXL.XL,sizeof(pVipHData->MPHVipData2[byJ].XL)); 						
		pVipHData->MPHVipData2[byJ].dwXLValidFlag	= pVipData1[byJ].RVipMPCIXL.dwXLValidFlag&0x3F;
 	}
	pVipHData->dwSaveTime= dwTime;
	memcpy(pVipHData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
	FW.iszName	= iszName;
	FW.ipvBuf	= pVipHData;
	FW.idwBufLen= dwBlockLen;
	FW.idwOffset= dwOffset;
	FileWrite(&FW);
 	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	p->dwVipMPLastMSTM	= dwTime;
	//更新上月数据
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		memset(&pVipData1[wI].MonVipMPCIXL,0,sizeof(TVipMPCIXL2));
	}
	SM_V(MPV_HIS);
}

static void _mpSaveVipDayData2(DWORD dwTimeNew)
{
TMPSData *p=gMPSData;
TMPVipMetData1 *pVipData1=p->mpVipMetData1;
DWORD dwTime=(dwTimeNew/1440)*1440; 
TSysCfg *pSysCfg=&gSysCfg;
TMPVIPHDMData *pHVipDayData=(TMPVIPHDMData*)pHisBuf->Buf; 
DWORD dwBlockLen,dwOffset,dwTmp;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TFileRead FR;
BYTE byW=0;
BOOL bSaveLast=TRUE;
WORD wI,wMPNo,wNo;

	if(p->dwVipMPLastDSTM > dwTime)
		p->dwVipMPLastDSTM	= dwTime-1440;
	dwTmp = dwTime-p->dwVipMPLastDSTM;
	if(dwTmp < 1440)
		return;
	//1、存储上日冻结数据
	SM_P(MPV_HIS);
	DF_sprintf(iszName,DATA_PATH"/DAYS/VIPMP.DAI");
	dwBlockLen = sizeof(TMPVIPHDMData);
	dwOffset = ((p->dwVipMPLastDSTM/1440)%DAYS_SAVE)*dwBlockLen;
	FR.iszName	= iszName;
	FR.ipvBuf	= pHVipDayData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	if(FileRead(&FR) == 0)
	{	
		if(pHVipDayData->dwSaveTime == p->dwVipMPLastDSTM)
			bSaveLast	= FALSE;
	}
	if(bSaveLast)
	{//不存在上日,则统计数据应该为无效数据，需要清除
		memset(pHVipDayData,0,sizeof(TMPVIPHDMData));
		memcpy(pHVipDayData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);		
	}
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		wMPNo	= pHVipDayData->MPList[wI];
		if(mp_IsValid(wMPNo))
		{
			wNo		= MP2VipDev(wMPNo);
			if(wNo < MAX_ZBMULTIMETER_NUM)
			{
				if(pVipData1[wNo].DVipMPCIXL[0].dwValidFlag[0] 
					|| pVipData1[wNo].DVipMPCIXL[0].dwValidFlag[1])
				{
					byW		= 1;
					memcpy(pHVipDayData->MPHVipData2[wI].CI,pVipData1[wNo].DVipMPCIXL[0].CI,sizeof(pHVipDayData->MPHVipData2[wI].CI));
					memcpy(pHVipDayData->MPHVipData2[wI].adwFlagCIValid,pVipData1[wNo].DVipMPCIXL[0].dwValidFlag,sizeof(pHVipDayData->MPHVipData2[wI].adwFlagCIValid));
					pHVipDayData->MPHVipData2[wI].dwFreshTM	= pVipData1[wNo].DVipMPCIXL[0].dwCIFreshTime[0];
				}
				if(pVipData1[wNo].DVipMPCIXL[0].dwXLValidFlag)
				{
					byW		= 1;
					memcpy(pHVipDayData->MPHVipData2[wI].XL,pVipData1[wNo].DVipMPCIXL[0].XL,sizeof(pHVipDayData->MPHVipData2[wI].XL));
					memcpy(&pHVipDayData->MPHVipData2[wI].dwXLValidFlag,&pVipData1[wNo].DVipMPCIXL[0].dwXLValidFlag,sizeof(DWORD));
				}
			}
		}		
	}
	if(byW && p->dwVipMPLastDSTM)
	{//有数据需要更新
		pHVipDayData->dwSaveTime= p->dwVipMPLastDSTM;
		FW.iszName		= iszName;
		FW.ipvBuf		= pHVipDayData;
		FW.idwBufLen	= dwBlockLen;
		FW.idwOffset	= dwOffset;
		FileWrite(&FW);
	}
	//2、存储本日冻结数据
	dwBlockLen = sizeof(TMPVIPHDMData);	
	dwOffset = ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		memcpy(pHVipDayData->MPHVipData2[wI].CI,pVipData1[wI].RVipMPCIXL.CI,sizeof(pVipData1[wI].RVipMPCIXL.CI));
		memcpy(pHVipDayData->MPHVipData2[wI].adwFlagCIValid,pVipData1[wI].RVipMPCIXL.dwValidFlag,sizeof(pVipData1[wI].RVipMPCIXL.dwValidFlag));
		memcpy(pHVipDayData->MPHVipData2[wI].XL,pVipData1[wI].RVipMPCIXL.XL,sizeof(pVipData1[wI].RVipMPCIXL.XL));
		pHVipDayData->MPHVipData2[wI].dwXLValidFlag = pVipData1[wI].RVipMPCIXL.dwXLValidFlag;
	}
	memcpy(pHVipDayData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
	pHVipDayData->dwSaveTime= dwTime;
	FW.iszName		= iszName;
	FW.ipvBuf		= pHVipDayData;
	FW.idwBufLen	= dwBlockLen;
	FW.idwOffset	= dwOffset;
	FileWrite(&FW);	
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	p->dwVipMPLastDSTM	= dwTime;
 	SM_V(MPV_HIS);
	_mpSaveVipMonData2(dwTimeNew);
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		memset(&pVipData1[wI].DVipMPCIXL,0,sizeof(TVipMPCIXL2));
		memset(&pVipData1[wI].RVipMPCIXL,0,sizeof(TVipMPCIXL2));
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpSaveVipDayDataEx
//	函数功能 : 补存重点用户指定端口下的冻结数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月14日
//	返 回 值 : void
//	参数说明 : DWORD dwTimeNew,
//				BYTE byPortNo
///////////////////////////////////////////////////////////////
void mpSaveVipDayDataEx(DWORD dwTimeNew,BYTE byPortNo)
{
TMPSData *p=gMPSData;
TMPVipMetData1 *pVipData1=p->mpVipMetData1;
DWORD dwTime=(dwTimeNew/1440)*1440; 
TSysCfg *pSysCfg=&gSysCfg;
TMPVIPHDMData *pHVipDayData=(TMPVIPHDMData*)pHisBuf->Buf; 
DWORD dwBlockLen,dwOffset;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TFileRead FR;
BOOL bSaveLast=TRUE;//是否需存贮前二日数据
WORD wI;
WORD wMPNo,wW=0;
TMP *pMP;

	//存储日冻结数据
	SM_P(MPV_HIS);
	DF_sprintf(iszName,DATA_PATH"/DAYS/VIPMP.DAI");
	dwBlockLen = sizeof(TMPVIPHDMData);
	dwOffset = ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
	//读出昨日数据
	FR.iszName	= iszName;
	FR.ipvBuf	= pHVipDayData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	if(FileRead(&FR) == 0)
	{	
		if(pHVipDayData->dwSaveTime == dwTime)
			bSaveLast = FALSE;
	}
	if(bSaveLast)//不存在上日
	{
		for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
		{
			memset(&pHVipDayData->MPHVipData2[wI],0,sizeof(TMPVIPHDMData2));
		}
	}
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		wMPNo	= pSysCfg->awVipDev[wI];
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);		
		if(pMP->Cfg.Met.byPortNo != byPortNo)
			continue;
		wMPNo	-= MP_STARTNO;
		if(wMPNo < MAX_MP_NUM)
		{
			if(p->abySaveAcess[wMPNo/8] & (1<<(wMPNo&0x07)))
			{					
				if(pVipData1[wI].DVipMPCIXL[1].dwValidFlag[0] || pVipData1[wI].DVipMPCIXL[1].dwValidFlag[1])
				{
					wW++;
					memcpy(pHVipDayData->MPHVipData2[wI].CI,pVipData1[wI].DVipMPCIXL[1].CI,sizeof(pHVipDayData->MPHVipData2[wI].CI));
					memcpy(pHVipDayData->MPHVipData2[wI].adwFlagCIValid,pVipData1[wI].DVipMPCIXL[1].dwValidFlag,sizeof(pHVipDayData->MPHVipData2[wI].adwFlagCIValid));
					pHVipDayData->MPHVipData2[wI].dwFreshTM	= pVipData1[wI].DVipMPCIXL[1].dwCIFreshTime[0];
				}
				if(pVipData1[wI].DVipMPCIXL[1].dwXLValidFlag)
				{
					wW++;
					memcpy(pHVipDayData->MPHVipData2[wI].XL,pVipData1[wI].DVipMPCIXL[1].XL,sizeof(pHVipDayData->MPHVipData2[wI].XL));
					pHVipDayData->MPHVipData2[wI].dwXLValidFlag	= pVipData1[wI].DVipMPCIXL[1].dwXLValidFlag;					
				}
			}
 		}
	}
	if(wW)
	{
		memcpy(pHVipDayData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
		pHVipDayData->dwSaveTime= dwTime;
		FW.iszName		= iszName;
		FW.ipvBuf		= pHVipDayData;
		FW.idwBufLen	= dwBlockLen;
		FW.idwOffset	= dwOffset;
		FileWrite(&FW);		
	}
	for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		memset(&pVipData1[wI].DVipMPCIXL[1],0,sizeof(TVipMPCIXL2));
	}
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;	
	SM_V(MPV_HIS);
}

void _mpSaveVipData2(DWORD dwTimeNew)
{
TMPSData *p=gMPSData;
TMPVipMetData1 *pVipData=p->mpVipMetData1;
DWORD dwTime=(dwTimeNew/VIPMP_DATA_SAVE_STEP)*VIPMP_DATA_SAVE_STEP;
TMPVIPHDMData *pHAutoDayData=(TMPVIPHDMData*)pHisBuf->Buf; 
TMPVIPHYCData *pHYCDayData=(TMPVIPHYCData*)pHisBuf->Buf; 
DWORD dwBlockLen,dwOffset,dwTmp;
TSysCfg *pSysCfg=&gSysCfg;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
BYTE byI,byJ;
WORD wI;

	if(IsAutoFrzTime(dwTimeNew))
	{//自动抄表日冻结
		SM_P(MPV_HIS);
		pHisBuf->DataType	= 0xFF;
		DF_sprintf(iszName,DATA_PATH"/DAYS/VIPMPEX.DCI");
		for(wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
		{
			memcpy( pHAutoDayData->MPHVipData2[wI].CI,pVipData[wI].RVipMPCIXL.CI,sizeof(pHAutoDayData->MPHVipData2[wI].CI) ); //表计冻结上一结算日
			memcpy( pHAutoDayData->MPHVipData2[wI].adwFlagCIValid,pVipData[wI].RVipMPCIXL.dwValidFlag,sizeof(pHAutoDayData->MPHVipData2[wI].adwFlagCIValid) ); //表计冻结上一结算日
			memcpy( pHAutoDayData->MPHVipData2[wI].XL,pVipData[wI].RVipMPCIXL.XL,sizeof(pHAutoDayData->MPHVipData2[wI].XL) ); //表计冻结上一结算日
			pHAutoDayData->MPHVipData2[wI].dwXLValidFlag	= pVipData[wI].RVipMPCIXL.dwXLValidFlag;
			pHAutoDayData->MPHVipData2[wI].dwFreshTM		= pVipData[wI].RVipMPCIXL.dwCIFreshTime[0];
		}		
		memcpy(pHAutoDayData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
		dwBlockLen	= sizeof(TMPVIPHData);
		dwOffset	= ((dwTimeNew/1440)%DAYS_SAVE)*dwBlockLen;
		pHAutoDayData->dwSaveTime= dwTimeNew;
		FW.iszName	= iszName;
		FW.ipvBuf	= pHAutoDayData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset; 		
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= 0xFF;
		FileWrite(&FW);
		SM_V(MPV_HIS);
	}
	if(p->dwVipMPLastSTM > dwTime)
		p->dwVipMPLastSTM = dwTime-VIPMP_DATA_SAVE_STEP;
	dwTmp = dwTime-p->dwVipMPLastSTM;
	if(dwTmp < VIPMP_DATA_SAVE_STEP)
		return;
	DF_sprintf(iszName,DATA_PATH"/CURV/VIPMP.AI");
	SM_P(MPV_HIS);
	pHisBuf->DataType	= 0xFF;
	for(byJ=0;byJ<MAX_ZBMULTIMETER_NUM;byJ++)
	{
		pHYCDayData->MPHVipData2[byJ].dwFlagCIValid	= 0;
		for(byI=0;byI<CI_NUM;byI++)
		{
			pHYCDayData->MPHVipData2[byJ].CI[byI] = pVipData[byJ].RVipMPCIXL.CI[CITab[byI]];
			if(((pVipData[byJ].RVipMPCIXL.dwValidFlag[CITab[byI]/32]) & (1<<(CITab[byI]%32))) != 0)
				pHYCDayData->MPHVipData2[byJ].dwFlagCIValid |= (1<<byI);  //不严密
		}
		for(byI=0;byI<23/*YC1_NUM*/;byI++)
			pHYCDayData->MPHVipData2[byJ].YC[byI] = (long)pVipData[byJ].VipAI.YC[byI]; //存23个 取对应表		
		pHYCDayData->MPHVipData2[byJ].dwFreshTM	  = pVipData[byJ].VipAI.dwFreshTM;
		//3个小时数据没有刷新，则认为数据异常
		if((DWORD)(indw(MREG_Y2KSECS)-pHYCDayData->MPHVipData2[byJ].dwFreshTM) >= 10800)
			pHYCDayData->MPHVipData2[byJ].dwFlagValid	= 0;
		else
			pHYCDayData->MPHVipData2[byJ].dwFlagValid = pVipData[byJ].VipAI.dwFlagValid;
	}
	memcpy(pHYCDayData->MPList,pSysCfg->awVipDev,sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
	dwBlockLen	= sizeof(TMPVIPHYCData);
	dwOffset	= GetHisOffset(dwTime,dwBlockLen,VIPMP_DATA_SAVE_STEP);
	pHYCDayData->dwSaveTime	= dwTime;	
	FW.iszName			= iszName;
	FW.ipvBuf			= pHYCDayData;
	FW.idwBufLen		= dwBlockLen;
	FW.idwOffset		= dwOffset;
	FileWrite(&FW);
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	p->dwVipMPLastSTM	= dwTime;
 	SM_V(MPV_HIS);    
	_mpSaveVipDayData2(dwTimeNew);
}
#endif

//5月1日时，可以冻结4月1日~4月30日抄到的3月份的月冻结数据（电表的上一结算日电量），
//可以冻结4月份由终端冻结的统计和不具备上月冻结数据的月冻结数据
static void _mpSaveSingMonData2(DWORD dwTimeNew)
{
TMPSData *p=gMPSData;
TMPSingData1 *pSingData1=p->mpSingData1;
TSingMPHData *pSingHData=(TSingMPHData*)pHisBuf->Buf; 
DWORD dwRc,dwOffset,dwTime,wJ,dwBlockLen=sizeof(TSingMPHData);
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TFileRead FR;
BOOL bSaveLast=TRUE;
TTime Time;
WORD wNo,wMPNo;
BYTE byW; 
	
	Min2Time(dwTimeNew,&Time);  //10-01
	Time.Mon--;					//9月
	if(Time.Mon == 0)
	{
		Time.Mon	= 12;
		Time.wYear--;
	}
	//由终端冻结的数据时标
	dwTime	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
	if(p->dwSingMPLastMSTM > dwTime)
		p->dwSingMPLastMSTM = dwTime;	
	if(dwTime == p->dwSingMPLastMSTM)
		return;
	SM_P(MPV_HIS);
	//1、补存上上月电量、需量等电表冻结数据
	dwOffset	= (HLBYTE(p->dwSingMPLastMSTM)-1)*dwBlockLen;
	DF_sprintf(iszName,DATA_PATH"/MONS/SIGMPMP.MAI");	
	//读出上月数据
	FR.iszName	= iszName;
	FR.ipvBuf	= pSingHData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	dwRc	= FileRead(&FR);
	if(dwRc || (pSingHData->dwSaveTime != p->dwSingMPLastMSTM))
	{
		memset(pSingHData,0,sizeof(TSingMPHData));
	}
	byW			= 0;
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
 	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(pSingData1[wNo].MSingMPCI.dwValidFlag)
		{
			byW	= 1;			
			memcpy(&pSingHData->MPSingHData2[wNo],&pSingData1[wNo].MSingMPCI,sizeof(TSingMPCI2)); 								
		}		
 	}
	if(byW && p->dwSingMPLastMSTM)
	{//更新数据文件
		FW.iszName	= iszName;
		FW.ipvBuf	= pSingHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset;
		FileWrite(&FW);
	}
	//2、存贮上月终端冻结数据	
	dwOffset	= (HLBYTE(dwTime)-1)*dwBlockLen;
	memset(pSingHData,0,sizeof(TSingMPHData));	
	for(wJ=0;wJ<MAX_MP_NUM;wJ++)
 	{
		wMPNo	= (WORD)(wJ+MP_STARTNO);
		if(mp_IsValid(wMPNo))
		{
			memcpy(&pSingHData->MPSingHData2[wJ],&pSingData1[wJ].MSingMPCI,sizeof(TSingMPCI2));	
			pSingHData->abyValidFlag[wJ]	= (BYTE)(pSingData1[wJ].wValidFlag>>1);
			memcpy(&pSingHData->aMetStatus[wJ][0],&pSingData1[wJ].awMetStatus[1],sizeof(WORD)*7);	
		} 		
 	}
	pSingHData->dwSaveTime= dwTime;
	FW.iszName	= iszName;
	FW.ipvBuf	= pSingHData;
	FW.idwBufLen= dwBlockLen;
	FW.idwOffset= dwOffset;
	FileWrite(&FW);
 	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	p->dwSingMPLastMSTM	= dwTime;
	//更新上月数据
	for(wJ=0;wJ<MAX_MP_NUM;wJ++)
	{
		memset(&pSingData1[wJ].MSingMPCI,0,sizeof(TSingMPCI2));		
	}
	SM_V(MPV_HIS);
}

static void _mpSaveSingData2(DWORD dwTimeNew)
{//N日零时将(N-1)日抄到的(N-2)日冻结数据存盘
TSysCfg *pSysCfg=&gSysCfg;
TMPSData *p=gMPSData;
TMPSingData1 *pSingData1=p->mpSingData1;
TSingMPHData *pHSingDayData=(TSingMPHData*)pHisBuf->Buf; 
DWORD dwTime=(dwTimeNew/1440)*1440; 
DWORD dwBlockLen,dwOffset,dwTmp,dwRc;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TFileRead FR;
BOOL bSaveLast=TRUE;//是否需存贮上日数据
WORD wInd,wMPNo;
BYTE byW=0;

	//是否到存盘时间
	if(dwTime < p->dwSingMPLastDSTM)
		p->dwSingMPLastDSTM	= dwTime;
	dwTmp = dwTime-p->dwSingMPLastDSTM;
	if(dwTmp < 1440)
		return;
	//1、存储上日冻结数据
	SM_P(MPV_HIS);
	DF_sprintf(iszName,DATA_PATH"/DAYS/SIGMP.DAI");
	dwBlockLen	= sizeof(TSingMPHData);
	dwOffset	= ((p->dwSingMPLastDSTM/1440)%DAYS_SAVE)*dwBlockLen;
	FR.iszName		= iszName;
	FR.ipvBuf		= pHSingDayData;
	FR.idwBufLen	= dwBlockLen;
	FR.idwOffset	= dwOffset;
	dwRc			= FileRead(&FR);		
	if(dwRc || (pHSingDayData->dwSaveTime != p->dwSingMPLastDSTM))
	{
		memset(pHSingDayData,0,sizeof(TSingMPHData));
	}
	for(wInd=0;wInd<MAX_MP_NUM;wInd++)
	{
		wMPNo	= (WORD)(wInd+MP_STARTNO);
		if(mp_IsValid(wMPNo))
		{
			if(pSingData1[wInd].DSingMPCI[0].dwValidFlag)
			{
				byW	= 1;
				memcpy(pHSingDayData->MPSingHData2[wInd].CI,pSingData1[wInd].DSingMPCI[0].CI,sizeof(pHSingDayData->MPSingHData2[wInd].CI));
				pHSingDayData->MPSingHData2[wInd].dwValidFlag	= pSingData1[wInd].DSingMPCI[0].dwValidFlag;
				memcpy(pHSingDayData->MPSingHData2[wInd].dwFreshTime,pSingData1[wInd].DSingMPCI[0].dwFreshTime,sizeof(pHSingDayData->MPSingHData2[wInd].dwFreshTime));
			}
			if(pSingData1[wInd].DSingMPCI[0].dwPrepaidValidFlag)
			{
				byW	= 1;
				memcpy(pHSingDayData->MPSingHData2[wInd].dwPrepaid,pSingData1[wInd].DSingMPCI[0].dwPrepaid,sizeof(pHSingDayData->MPSingHData2[wInd].dwPrepaid));
				pHSingDayData->MPSingHData2[wInd].dwPrepaidValidFlag	= pSingData1[wInd].DSingMPCI[0].dwPrepaidValidFlag;
				memcpy(pHSingDayData->MPSingHData2[wInd].dwPrepaidFreshTime,pSingData1[wInd].DSingMPCI[0].dwPrepaidFreshTime,sizeof(pHSingDayData->MPSingHData2[wInd].dwPrepaidFreshTime));
			}
		}
	}
	if(p->dwSingMPLastDSTM && byW)
	{
		pHSingDayData->dwSaveTime= p->dwSingMPLastDSTM;
		FW.iszName		= iszName;
		FW.ipvBuf		= pHSingDayData;
		FW.idwBufLen	= dwBlockLen;
		FW.idwOffset	= dwOffset;
		FileWrite(&FW);		
	}
	memset(pHSingDayData,0,sizeof(TSingMPHData));
	dwOffset	= ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
	for(wInd=0;wInd<MAX_MP_NUM;wInd++)
	{
		wMPNo	= (WORD)(wInd+MP_STARTNO);
		if(mp_IsValid(wMPNo))
		{
			memcpy(&pHSingDayData->MPSingHData2[wInd],&pSingData1[wInd].RSingMPCI,sizeof(TSingMPCI2));
			pHSingDayData->abyValidFlag[wInd]	= (BYTE)(pSingData1[wInd].wValidFlag>>1);
			memcpy(&pHSingDayData->aMetStatus[wInd][0],&pSingData1[wInd].awMetStatus[1],sizeof(WORD)*7);
		}
	}
	pHSingDayData->dwSaveTime= dwTime;
	FW.iszName		= iszName;
	FW.ipvBuf		= pHSingDayData;
	FW.idwBufLen	= dwBlockLen;
	FW.idwOffset	= dwOffset;
	FileWrite(&FW);		
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	//更新时间
	p->dwSingMPLastDSTM	= dwTime;	
	SM_V(MPV_HIS);
	//保存单相表月冻结数据
	_mpSaveSingMonData2(dwTimeNew);
	//清除数据有效标志和抄表时间
	if((gSysTime.Hour == 0)&&(gSysTime.Min < 2))
	{
		for(wInd=0;wInd<MAX_MP_NUM;wInd++)
		{
#if(FALSE)
			memset(&pSingData1[wInd].RSingMPCI,0,sizeof(TSingMPCI2));
			memset(&pSingData1[wInd].DSingMPCI,0,sizeof(TSingMPCI2));			
			memset(&pSingData1[wInd].MSingMPCI,0,sizeof(TSingMPCI2));
#else
			pSingData1[wInd].RSingMPCI.dwValidFlag = 0;
			pSingData1[wInd].DSingMPCI[0].dwValidFlag = 0;
			pSingData1[wInd].MSingMPCI.dwValidFlag = 0;
#endif
			pSingData1[wInd].wValidFlag	= 0;			
		}		
	}		
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpSaveSingDataEx
//	函数功能 : 补存指定端口下单相表日冻结数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月14日
//	返 回 值 : void
//	参数说明 : DWORD dwTimeNew,
//				BYTE byPortNo
///////////////////////////////////////////////////////////////
void mpSaveSingDataEx(DWORD dwTimeNew,BYTE byPortNo)
{//补抄历史数据存贮
TMPSData *p=gMPSData;
TMPSingData1 *pSingData1=p->mpSingData1;
TSingMPHData *pHSingDayData=(TSingMPHData*)pHisBuf->Buf; 
DWORD dwTime=(dwTimeNew/1440)*1440; 
DWORD dwBlockLen,dwOffset;
char iszName[MAX_FILE_NAME];
TFileWrite FW;
TFileRead FR;
BOOL bSaveLast=TRUE;//是否需存贮上日数据
WORD wInd,wW=0,wMPNo;
TMP *pMP;
	//存储日冻结数据
	SM_P(MPV_HIS);
	DF_sprintf(iszName,DATA_PATH"/DAYS/SIGMP.DAI");
	dwBlockLen = sizeof(TSingMPHData);
	dwOffset = ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
	FR.iszName	= iszName;
	FR.ipvBuf	= pHSingDayData;
	FR.idwBufLen= dwBlockLen;
	FR.idwOffset= dwOffset;
	if(FileRead(&FR) == 0)
	{	
		if(pHSingDayData->dwSaveTime == dwTime)
			bSaveLast = FALSE;
	}
	if(bSaveLast)
		memset(&pHSingDayData->MPSingHData2,0,sizeof(TSingMPCI2)*MAX_MP_NUM);
	for(wInd=0;wInd<MAX_MP_NUM;wInd++)
	{
		wMPNo	= (WORD)(wInd+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP	=	pGetMP((WORD)(wMPNo));		
		if(pMP->Cfg.Met.byPortNo != byPortNo)
			continue;
		if(p->abySaveAcess[wInd/8] & (1<<(wInd&0x07)))
		{			
			wW++;
			memcpy(pHSingDayData->MPSingHData2[wInd].CI,pSingData1[wInd].DSingMPCI[1].CI,sizeof(pHSingDayData->MPSingHData2[wInd].CI));
			memcpy(pHSingDayData->MPSingHData2[wInd].dwFreshTime,pSingData1[wInd].DSingMPCI[1].dwFreshTime,sizeof(pHSingDayData->MPSingHData2[wInd].dwFreshTime));
			pHSingDayData->MPSingHData2[wInd].dwValidFlag	= pSingData1[wInd].DSingMPCI[1].dwValidFlag;
		}		
	}
	if(wW)
	{
		pHSingDayData->dwSaveTime= dwTime;
		FW.iszName		= iszName;
		FW.ipvBuf		= pHSingDayData;
		FW.idwBufLen	= dwBlockLen;
		FW.idwOffset	= dwOffset;
		FileWrite(&FW);
	}
	for(wInd=0;wInd<MAX_MP_NUM;wInd++)
	{
		memset(&pSingData1[wInd].DSingMPCI[1],0,sizeof(TSingMPCI2));
	}
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;	
	SM_V(MPV_HIS);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpSaveData
//	函数功能 : 历史数据存储
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年1月4日
//	返 回 值 : void
//	参数说明 : DWORD dwTimeNew --当前分钟数
///////////////////////////////////////////////////////////////
void mpSaveData(DWORD dwTimeNew)
{
	//保存公变用户数据
	_mpSavePubData(dwTimeNew);
	//保存重点用户表数据
#if(MAX_ZBMULTIMETER_NUM)	
	_mpSaveVipData2(dwTimeNew);
#endif
	//保存单相用户数据
	_mpSaveSingData2(dwTimeNew);	
	//保存负荷记录数据0610xxxx
	mpSaveLoadData(dwTimeNew);
}

static BOOL _mpReadPubHData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
TMPSData *p=gMPSData;
TMPData1 *pData1=p->mpData1;
TMPData2 *pData2=p->mpData2;
TMPHData *pHData=(TMPHData*)pHisBuf->Buf; 
WORD wNo=MP2PubDev(wMPNo);
BYTE byI,byInterval=GetMinFrzInterval();
DWORD dwTime,dwTime2,dwBlockLen,dwOffset,dwRc,dwRc2;
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
long nAI;
TFileRead FR;
WORD wJ;
#if(MOS_MSVC)
TTime Time;
#endif
	
	dwTime	= (Time2Min(pTime)/byInterval)*byInterval;
	if(p->dwPubMPLastSTM < dwTime)
		return FALSE;
	else if (p->dwPubMPLastSTM == dwTime)
	{
#if(MOS_MSVC)
		Min2Time(dwTime,&Time);
		Trace("ReadPub(RAM):%u-%u-%u %u-%u",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
#endif
		if(byType == MTP_CI)
		{
			*pdwData = pData1[wNo].RCIXL.CI[dwNo];
			dwRc2 = pData1[wNo].RCIXL.FlagCIValid[dwNo/32];
			return ((dwRc2 & (1<<(dwNo%32))) != 0);
		}
		else if (byType == MTP_AI)
		{
			*pdwData = pData2[wNo].AI.YC[dwNo];
			dwRc2 = pData2[wNo].AI.dwFlagValid;
			return ((dwRc2 & (1<<dwNo)) != 0);
		}
	}
	else
	{
#if(MOS_MSVC)
		Min2Time(dwTime,&Time);
		Trace("ReadPub(FILE):%u-%u-%u %u-%u",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
#endif
		dwTime2	= Time2Min(pTime);
		if(dwTime2 % byInterval)
		{//指定的时间点有无数据
			return FALSE;
		}
		DF_sprintf(iszName,DATA_PATH"/CURV/PULICMP.AI");
		SM_P(MPV_HIS);
		dwBlockLen	= sizeof(TMPHData);
		dwOffset	= GetHisOffset(dwTime,dwBlockLen,byInterval);
		if((pHisBuf->DataType == MTP_AI) && (pHisBuf->byDevType == MT_MP) && (pHisBuf->byDevNo==MT_MP_GB))
		{
			if(pHData->dwSaveTime == dwTime)
				bExist	= TRUE;
		}
		if(!bExist)
		{
			FR.iszName	= iszName;
			FR.ipvBuf	= pHData;
			FR.idwBufLen= dwBlockLen;
			FR.idwOffset= dwOffset;
			dwRc		= FileRead(&FR);
			if(dwRc || (pHData->dwSaveTime != dwTime))
			{
				pHisBuf->DataType	= 0xFF;
				pHisBuf->byDevType	= 0xFF;
				pHisBuf->byDevNo    = 0xFF;
				SM_V(MPV_HIS);
				return FALSE;
			}	
			pHisBuf->DataType	= MTP_AI;
			pHisBuf->byDevType	= MT_MP;
			pHisBuf->byDevNo    = MT_MP_GB;
		}
		for(wJ=0;wJ<MAX_MULTIMETER_NUM;wJ++)
		{
			if(pHData->MPList[wJ] == wMPNo)
				break;
		}
		if(wJ>=MAX_MULTIMETER_NUM)
		{
			SM_V(MPV_HIS);
			return FALSE;
		}			
		if(byType == MTP_CI)
		{//电量
			for(byI=0;byI<CI_NUM;byI++)
			{
				if(CITab[byI] == dwNo)
				{
					*pdwData	= pHData->MPHData2[wJ].CI[byI];
					dwRc2		= pHData->MPHData2[wJ].FlagCIValid[dwNo/32];
					SM_V(MPV_HIS);
					return ((dwRc2 & (1<<(dwNo%32))) != 0);
				}
			}
		}
		else if(byType == MTP_AI)
		{//遥测
			for(byI=0;byI<YC1_NUM;byI++)
			{
				if(YC1Tab[byI] == dwNo)
				{
					nAI	= (long)(pHData->MPHData2[wJ].YC1[byI]);
					*pdwData	= nAI;
					dwRc2		= pHData->MPHData2[wJ].dwFlagAIValid;
					SM_V(MPV_HIS);
					return ((dwRc2 & (1<<dwNo)) != 0);
				}
			}
			for(byI=0;byI<YC2_NUM;byI++)
			{
				if(YC2Tab[byI] == dwNo)
				{
					nAI	= (long)pHData->MPHData2[wJ].YC[byI];
					*pdwData	= nAI;
					dwRc2		= pHData->MPHData2[wJ].dwFlagAIValid;
					SM_V(MPV_HIS);
					return ((dwRc2 & (1<<dwNo)) != 0);
				}
			}
		}
		SM_V(MPV_HIS);
	}
	return FALSE;
}

#if(MAX_ZBMULTIMETER_NUM)
static BOOL _mpReadVipHData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
TMPSData *p=gMPSData;
TMPVIPHYCData *pVipHYCData=(TMPVIPHYCData*)pHisBuf->Buf; 
WORD wNo=MP2VipDev(wMPNo);
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
DWORD dwTime,dwTime2,dwBlockLen,dwOffset,dwRc,dwRc2;
BYTE byI;
WORD wJ;
long nAI;
TFileRead FR;

	dwTime2	= Time2Min(pTime);
	dwTime	= ((dwTime2+VIPMP_DATA_SAVE_STEP-1)/VIPMP_DATA_SAVE_STEP)*VIPMP_DATA_SAVE_STEP;
	//指向下一个整存贮点的数据
	if(p->dwVipMPLastSTM < dwTime)
		return FALSE;
	DF_sprintf(iszName,DATA_PATH"/CURV/VIPMP.AI");
	dwBlockLen	= sizeof(TMPVIPHYCData);
	dwOffset	= GetHisOffset(dwTime,dwBlockLen,VIPMP_DATA_SAVE_STEP);
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_AI)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo==MT_MP_VIP))
	{
		if(pVipHYCData->dwSaveTime == dwTime2)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pVipHYCData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if(dwRc || (pVipHYCData->dwSaveTime != dwTime2))
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}	
		pHisBuf->DataType	= MTP_AI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_VIP;
	}
	for(wJ=0;wJ<MAX_ZBMULTIMETER_NUM;wJ++)
	{
		if(pVipHYCData->MPList[wJ] == wMPNo)
			break;
	}
	if(wJ>=MAX_ZBMULTIMETER_NUM)
	{
		SM_V(MPV_HIS);
		return FALSE;
	}			
	if(byType == MTP_CI)
	{//电量
		for(byI=0;byI<CI_NUM;byI++)  //?CI_NUM
		{
			if(CITab[byI] == dwNo)
			{
				*pdwData	= pVipHYCData->MPHVipData2[wJ].CI[byI];
				dwRc2		= pVipHYCData->MPHVipData2[wJ].dwFlagCIValid;
				SM_V(MPV_HIS);
				return ((dwRc2 & (1<<byI)) != 0);
			}
		}
	}
	else if(byType == MTP_AI)
	{//遥测
		if(dwNo>=18) 
		{
			SM_V(MPV_HIS);
			return FALSE;
		}
		nAI	= pVipHYCData->MPHVipData2[wJ].YC[dwNo];
		*pdwData	= (DWORD)nAI;
		dwRc2		= pVipHYCData->MPHVipData2[wJ].dwFlagValid;
		SM_V(MPV_HIS);
		return ((dwRc2 & (1<<dwNo)) != 0);
	}
	SM_V(MPV_HIS);
	return FALSE;
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadHData
//	函数功能 : 读测量点历史电度曲线数据
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年5月27日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				BYTE byType,
//				TTime *pTime,
//				DWORD dwNo,
//				DWORD *pdwData
///////////////////////////////////////////////////////////////
BOOL mpReadHData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
WORD wNo;
	//公变考核测量点
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		return _mpReadPubHData(wMPNo,byType,pTime,dwNo,pdwData);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		if(_mpReadVipHData(wMPNo,byType,pTime,dwNo,pdwData))
			return TRUE;
	}
#endif
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadHStepCI
//	函数功能 : 读测量点增量电度曲线数据
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年1月5日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,TTime *pTime,WORD wStep,
//				DWORD dwNo,DWORD *pCI
///////////////////////////////////////////////////////////////
BOOL mpReadHStepCI(WORD wMPNo,TTime *pTime,WORD wStep,DWORD dwNo,DWORD *pCI)
{
DWORD dwMins=Time2Min(pTime);
DWORD dwCI,dwOldCI;
long nDD;
TTime Time;

	if(!mpReadHData(wMPNo,MTP_CI,pTime,dwNo,&dwCI))
		return FALSE;
	Min2Time(dwMins-wStep,&Time);
	if(!mpReadHData(wMPNo,MTP_CI,&Time,dwNo,&dwOldCI))
		return FALSE;
	nDD	= (long)(dwCI-dwOldCI);
	if(nDD < 0)
	{
		*pCI = 0;	
		return FALSE;
	}
	*pCI = (DWORD)nDD;
	return TRUE;
}

static BOOL _mpPubReadDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{//读公变日冻结数据
TMPSData *p=gMPSData;
TMPHDayData *pHDayData=(TMPHDayData*)pHisBuf->Buf; 
DWORD dwRc,dwBlockLen,dwRc2,dwTime;
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
TFileRead FR;
WORD wNo,wJ;
TXL *pXL;

	dwTime		= (Time2Min(pTime)/1440)*1440+1440;
	dwBlockLen	= sizeof(TMPHDayData);
	wNo			= MP2PubDev(wMPNo);
	if(p->dwPubMPLastDSTM == dwTime)
	{
		if(byType == MTP_CI)
		{	
			if(p->mpData1[wNo].DCIXL[0].FlagCIValid[dwNo/32] & (1<<(dwNo%32)) ) 
			{
				*pData	= p->mpData1[wNo].DCIXL[0].CI[dwNo];
				return TRUE;
			}	
		}			
		else if(byType == MTP_XL)
		{			
			if(p->mpData1[wNo].DCIXL[0].dwFlagXLValid&(1<<dwNo))
			{
				pXL	= (TXL*)pData;
				pXL->dwValue	= p->mpData1[wNo].DCIXL[0].XL[dwNo].dwValue;
				Sec2Time(p->mpData1[wNo].DCIXL[0].XL[dwNo].dwTime,&pXL->Time);
				return TRUE;
			}
		}
		else if(byType == MTP_CJTIME)
		{//日采集数据的抄表时间
			//0~3 电量采集时间(正有、反有、正无、反无)
			//4~7 需量量采集时间(正有、反有、正无、反无)
			if(dwNo < 4)
			{
				if(p->mpData1[wNo].DCIXL[0].FlagCIValid[0] & BIT0) 
				{
					*pData	= p->mpData1[wNo].DCIXL[0].dwCIFreshTM[0];
					return TRUE;
				}
			}
			else if(dwNo < 8)
			{
				if(p->mpData1[wNo].DCIXL[0].dwFlagXLValid & BIT0) 
				{
					*pData	= p->mpData1[wNo].DCIXL[0].dwXLFreshTM[0];
					return TRUE;
				}
			}
		}
		return FALSE;
	}
	DF_sprintf(iszName,DATA_PATH"/DAYS/PULICMP.DAI");
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_CI)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo==MT_MP_GB))
	{
		if(pHDayData->dwSaveTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHDayData;
		FR.idwBufLen= sizeof(TMPHDayData);
		FR.idwOffset= ((dwTime/1440)%DAYS_SAVE)*(sizeof(TMPHDayData));
		dwRc		= FileRead(&FR);
		if((pHDayData->dwSaveTime != dwTime)|| dwRc )	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		bExist		= TRUE;
		pHisBuf->DataType	= MTP_CI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_GB;
	}
	for(wJ=0;wJ<MAX_MULTIMETER_NUM;wJ++)
	{
		if(pHDayData->MPList[wJ] == wMPNo)
			break;
	}
	if(wJ >= MAX_MULTIMETER_NUM)
	{
		SM_V(MPV_HIS);
		return FALSE;
	}
	if(byType == MTP_CI)
	{	
		*pData	= pHDayData->MPHDayData2[wJ].DCIXL.CI[dwNo];
		dwRc2	= pHDayData->MPHDayData2[wJ].DCIXL.FlagCIValid[dwNo/32];
		SM_V(MPV_HIS);
		return ( (dwRc2 & (1<<(dwNo%32)) ) != 0 );
	}
	else if(byType == MTP_XL)
	{
		pXL	= (TXL*)pData;
		pXL->dwValue	= pHDayData->MPHDayData2[wJ].DCIXL.XL[dwNo].dwValue;
		Sec2Time(pHDayData->MPHDayData2[wJ].DCIXL.XL[dwNo].dwTime,&pXL->Time);
		dwRc2	= pHDayData->MPHDayData2[wJ].DCIXL.dwFlagXLValid;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_MM)
	{//极值
		((TMM*)pData)->dwValue	= pHDayData->MPHDayData2[wJ].AIDaySta.MM[dwNo].dwVal;
		Sec2Time(pHDayData->MPHDayData2[wJ].AIDaySta.MM[dwNo].dwTime,&((TMM*)pData)->Time);	
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if (byType == MTP_MM_BP)
	{//
		((TMM*)pData)->dwValue	= pHDayData->MPHDayData2[wJ].AIDaySta.MM_BP[dwNo-35].dwVal;
		Sec2Time(pHDayData->MPHDayData2[wJ].AIDaySta.MM_BP[dwNo-35].dwTime,&((TMM*)pData)->Time);
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if(byType == MTP_XBMM)
	{//谐波极值
		((TMM2*)pData)->dwVal	= pHDayData->MPHDayData2[wJ].AIDaySta.XBMM[dwNo].dwVal;
		((TMM2*)pData)->dwTime	= pHDayData->MPHDayData2[wJ].AIDaySta.XBMM[dwNo].dwTime;
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if(byType == MTP_XBSTA)
	{//谐波统计数据
		*pData	= pHDayData->MPHDayData2[wJ].AIDaySta.XBOther[dwNo];
		SM_V(MPV_HIS);
		return TRUE;
	}	
	else if(byType == MTP_STA)
	{//MTP_STA
		*pData	= pHDayData->MPHDayData2[wJ].AIDaySta.Other[dwNo];
		if(((dwNo>=4)&&(dwNo<=6))
			||((dwNo >=16)&&(dwNo<=18))
			||((dwNo>=23)&&(dwNo<25))
		  )
			*pData /= 12;					//统计秒得到分钟
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if(byType == MTP_CJTIME)
	{//日采集数据的抄表时间
		//0~3 电量采集时间(正有、反有、正无、反无)
		//4~7 需量量采集时间(正有、反有、正无、反无)
		if(dwNo < 4)
		{
			if(pHDayData->MPHDayData2[wJ].DCIXL.FlagCIValid[0] & BIT0) 
			{
				*pData	= pHDayData->MPHDayData2[wJ].DCIXL.dwCIFreshTM[0];
				SM_V(MPV_HIS);
				return TRUE;
			}
		}
		else if(dwNo < 8)
		{
			if(pHDayData->MPHDayData2[wJ].DCIXL.dwFlagXLValid) 
			{
				*pData	= pHDayData->MPHDayData2[wJ].DCIXL.dwXLFreshTM[0];
				SM_V(MPV_HIS);
				return TRUE;
			}
		}
	}
	SM_V(MPV_HIS);
	return FALSE;		
}

#if(MAX_ZBMULTIMETER_NUM)
static BOOL _mpVipReadDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{//读重点用户日冻结数据
TMPSData *p=gMPSData;
DWORD dwTime,dwRc,dwRc2;
TMPVIPHDMData *pVipHData=(TMPVIPHDMData*)pHisBuf->Buf; 
TXL *pXL;
WORD wJ,wNo=MP2VipDev(wMPNo);
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
TFileRead FR;

	dwTime		= (Time2Min(pTime)/1440)*1440+1440;
	if(p->dwVipMPLastDSTM == dwTime)
	{
		if(byType == MTP_CI)
		{
			*pData	= p->mpVipMetData1[wNo].DVipMPCIXL[0].CI[dwNo];
			dwRc2	= p->mpVipMetData1[wNo].DVipMPCIXL[0].dwValidFlag[dwNo/32];
			if((dwRc2&(1<<(dwNo&0x1F))) != 0)
				return TRUE;
		}
		else if(byType == MTP_XL)
		{			
			if( dwNo >= MAX_VIPXL_NUM ) 
			{
				return FALSE;
			}
			pXL	= (TXL*)pData;
			pXL->dwValue	= p->mpVipMetData1[wNo].DVipMPCIXL[0].XL[dwNo].dwValue;
			Sec2Time(p->mpVipMetData1[wNo].DVipMPCIXL[0].XL[dwNo].dwTime,&pXL->Time);
			dwRc2	= p->mpVipMetData1[wNo].DVipMPCIXL[0].dwXLValidFlag;				
			if((dwRc2&(1<<dwNo)) != 0)
				return TRUE;
		}
		else if(byType == MTP_CJTIME)
		{//日采集数据的抄表时间
			//0~3 电量采集时间(正有、反有、正无、反无)
			//4~7 需量量采集时间(正有、反有、正无、反无)
			if(dwNo < 4)
			{
				if(p->mpVipMetData1[wNo].DVipMPCIXL[0].dwValidFlag[0] & BIT0) 
				{
					*pData	= p->mpVipMetData1[wNo].DVipMPCIXL[0].dwCIFreshTime[0];
					return TRUE;
				}
			}
			else if(dwNo < 8)
			{
				if(p->mpVipMetData1[wNo].DVipMPCIXL[0].dwXLValidFlag & BIT0) 
				{
					*pData	= p->mpVipMetData1[wNo].DVipMPCIXL[0].dwXLFreshTime[0];
					return TRUE;
				}
			}
		}
		return FALSE;
	}
	DF_sprintf(iszName,DATA_PATH"/DAYS/VIPMP.DAI");
	SM_P(MPV_HIS);
	if( (pHisBuf->DataType == MTP_CI)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo==MT_MP_VIP) )
	{
		if(pVipHData->dwSaveTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pVipHData;
		FR.idwBufLen= sizeof(TMPVIPHDMData);
		FR.idwOffset= ((dwTime/1440)%DAYS_SAVE)*(sizeof(TMPVIPHDMData));
		dwRc		= FileRead(&FR);
		if( (pVipHData->dwSaveTime != dwTime)|| dwRc )	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_CI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_VIP;
	}
	for(wJ=0;wJ<MAX_ZBMULTIMETER_NUM;wJ++)
	{
		if(pVipHData->MPList[wJ] == wMPNo)
			break;
	}
	if( wJ >= MAX_ZBMULTIMETER_NUM )
	{
		SM_V(MPV_HIS);
		return FALSE;
	}
	if( byType == MTP_CI )
	{
		if( dwNo>=MAX_VIPDD_NUM ) 
		{
			SM_V(MPV_HIS);
			return FALSE;
		}
		*pData	= pVipHData->MPHVipData2[wJ].CI[dwNo];
		dwRc2	= pVipHData->MPHVipData2[wJ].adwFlagCIValid[dwNo/32];
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<(dwNo%32))) != 0);
	}
	else if(byType == MTP_XL)
	{			
		if( dwNo >= MAX_VIPXL_NUM ) 
		{
			SM_V(MPV_HIS);
			return FALSE;
		}
		pXL	= (TXL*)pData;
		pXL->dwValue	= pVipHData->MPHVipData2[wJ].XL[dwNo].dwValue;
		Sec2Time(pVipHData->MPHVipData2[wJ].XL[dwNo].dwTime,&pXL->Time);
		dwRc2	= pVipHData->MPHVipData2[wJ].dwXLValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}	
	else if(byType == MTP_CJTIME)
	{//日采集数据的抄表时间
		//0~3 电量采集时间(正有、反有、正无、反无)
		//4~7 需量量采集时间(正有、反有、正无、反无)
		if(dwNo < 8)
		{
			if(pVipHData->MPHVipData2[wJ].adwFlagCIValid[0] & BIT0) 
			{
				*pData	= pVipHData->MPHVipData2[wJ].dwFreshTM;
				SM_V(MPV_HIS);  
				return TRUE;
			}
		}		
	}
	SM_V(MPV_HIS);  
	return FALSE;
}
#endif

#if(MAX_SINGLEPHASEMETER_NUM)
static BOOL _mpSigReadDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{//读单相用户日冻结数据
TMPSData *p=gMPSData;
TSingMPHData *pSingData=(TSingMPHData*)pHisBuf->Buf; 
TSingMPCI2 *pSingHData=&pSingData->MPSingHData2[wMPNo-MP_STARTNO];
DWORD dwTime,dwRc,dwRc2;
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
TFileRead FR;
	//普通居民用户
	if(byType == MTP_XL)
	    return FALSE;
	if(dwNo >= MAX_SIGDD_NUM)
		return FALSE;
	dwTime		= (Time2Min(pTime)/1440)*1440+1440;
	if(p->dwSingMPLastDSTM == dwTime)
	{
		if(byType == MTP_CI)
		{
			*pData	= p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0].CI[dwNo];
			dwRc2	= p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0].dwValidFlag;
			return ((dwRc2&(1<<dwNo)) != 0);
		}
		else if(byType == MTP_CJTIME)
		{
			if(p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0].dwValidFlag & BIT0)
			{
				if(dwNo < 8)
					*pData	= p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0].dwFreshTime[0];
				else if(dwNo >= 20)
					*pData	= p->mpSingData1[wMPNo-MP_STARTNO].DSingMPCI[0].dwPrepaidFreshTime[0];
				return TRUE;
			}
		}
		return FALSE;
	}
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_CI)&&(pHisBuf->byDevType == MT_MP)&&(pHisBuf->byDevNo==MT_MP_PT))
	{
		if(pSingData->dwSaveTime == dwTime)
		   bExist	= TRUE;
	}
	if(!bExist)
	{
		DF_sprintf(iszName,DATA_PATH"/DAYS/SIGMP.DAI");
		FR.iszName	= iszName;
		FR.ipvBuf	= pSingData;
		FR.idwBufLen= sizeof(TSingMPHData);
		FR.idwOffset= ((dwTime/1440)%DAYS_SAVE)*(sizeof(TSingMPHData));
		dwRc		= FileRead(&FR);
		if( (pSingData->dwSaveTime != dwTime) || dwRc )	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_CI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_PT;
	}
	if(byType == MTP_CI)
	{
		*pData	= pSingHData->CI[dwNo];
		dwRc2	= pSingHData->dwValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_METSTATUS)
	{
		*pData	= pSingData->aMetStatus[wMPNo-MP_STARTNO][dwNo];	
		dwRc2	= pSingData->abyValidFlag[wMPNo-MP_STARTNO];
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_CJTIME)
	{//日采集数据的抄表时间
		if(pSingHData->dwValidFlag & BIT0)
		{
			if(dwNo < 8)
				*pData	= pSingHData->dwFreshTime[0];
			else if(dwNo >= 20)
				*pData	= pSingHData->dwPrepaidFreshTime[0];
			SM_V(MPV_HIS);
			return TRUE;
		}
	}
	SM_V(MPV_HIS);
	return FALSE;
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadDData
//	函数功能 : 测量点日冻结数据
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年5月27日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,BYTE byType,TTime *pTime,
//				DWORD dwNo,DWORD *pData
///////////////////////////////////////////////////////////////
BOOL mpReadDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
WORD wNo;
TTime Time;
DWORD dwTime=Time2Min(pTime);

#if(TRUE)
	if(gSysCfg.byDFrzOffset == 0)
		dwTime	-= 1440;
#endif
	Min2Time(dwTime,&Time);
	//公变考核测量点	
	wNo		= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		return _mpPubReadDData(wMPNo,byType,&Time,dwNo,pData);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		return _mpVipReadDData(wMPNo,byType,&Time,dwNo,pData);
	}
#endif
#if(MAX_SINGLEPHASEMETER_NUM)
	if(_mpSigReadDData(wMPNo,byType,&Time,dwNo,pData))
		return TRUE;
#endif
	return FALSE;
}

BOOL mpReadStepDCI(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pCI)
{
DWORD dwTime=(Time2Min(pTime)/1440)*1440;
DWORD dwCI,dwOldCI;
long nDD;
TTime Time;

	if(!mpReadDData(wMPNo,MTP_CI,pTime,dwNo,&dwCI))
		return FALSE;
	Min2Time(dwTime-1440,&Time);
	if(!mpReadDData(wMPNo,MTP_CI,&Time,dwNo,&dwOldCI))
		return FALSE;
	nDD	= (long)(dwCI-dwOldCI);
	if(nDD < 0)
	{
		*pCI = 0;	
		return FALSE;
	}
	*pCI = (DWORD)nDD;

	return TRUE;	
}

static BOOL _mpReadPubMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);
DWORD dwBlockLen,dwOffset,dwTime,dwRc,dwRc2;
TMPHMonData *pHMonData=(TMPHMonData*)pHisBuf->Buf; 
BOOL bExist = FALSE;
char iszName[MAX_FILE_NAME];
TFileRead FR;
WORD wJ;
TXL *pXL;

	dwTime		= MDW((BYTE)(pTime->wYear%100),pTime->Mon,0,0);
	dwBlockLen	= sizeof(TMPHMonData);
	dwOffset	= (pTime->Mon-1)*dwBlockLen;
	if(dwTime > p->dwPubMPLastMSTM)
	{
		return FALSE;
	}
	if(dwTime == p->dwPubMPLastMSTM)
	{
		if(byType == MTP_CI)
		{
			if(p->mpData1[wNo].MonCIXL.FlagCIValid[dwNo/32] & (1<<(dwNo%32)))
			{
				*pData	= p->mpData1[wNo].MonCIXL.CI[dwNo];
				return TRUE;
			}	
		}
		else if(byType == MTP_XL)
		{			
			if((p->mpData1[wNo].MonCIXL.dwFlagXLValid&(1<<dwNo)) != 0)
			{
				pXL	= (TXL*)pData;
				pXL->dwValue	= p->mpData1[wNo].MonCIXL.XL[dwNo].dwValue;
				Sec2Time(p->mpData1[wNo].MonCIXL.XL[dwNo].dwTime,&pXL->Time);
				return TRUE;
			}	
		}
		else if(byType == MTP_CJTIME)
		{//月采集数据的抄表时间			
			if(p->mpData1[wNo].MonCIXL.FlagCIValid[0] & BIT0)
			{
				*pData	= p->mpData1[wNo].MonCIXL.dwCIFreshTM[0];		
				return TRUE;	
			}	
		}
	}
	DF_sprintf(iszName,DATA_PATH"/MONS/PULICMP.MAI");
	SM_P(MPV_HIS);
	if( (pHisBuf->DataType == MTP_MCI)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo==MT_MP_GB) )
	{
		if(pHMonData->dwSaveTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHMonData;
		FR.idwBufLen= sizeof(TMPHMonData);
		FR.idwOffset= (pTime->Mon-1)*dwBlockLen;
		dwRc		= FileRead(&FR);
		if((pHMonData->dwSaveTime != dwTime)|| dwRc)	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_MCI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_GB;
	}
	for(wJ=0;wJ<MAX_MULTIMETER_NUM;wJ++)
	{
		if(pHMonData->MPList[wJ] == wMPNo)
			break;
	}
	if(wJ >= MAX_MULTIMETER_NUM)
	{
		SM_V(MPV_HIS);
		return FALSE;
	}			
	if(byType == MTP_CI)
	{
		*pData	= pHMonData->MPHMonData2[wJ].MCIXL.CI[dwNo];
		dwRc2	= pHMonData->MPHMonData2[wJ].MCIXL.FlagCIValid[dwNo/32];
		SM_V(MPV_HIS);
		return ((dwRc2 & (1<<(dwNo%32))) != 0);
	}
	else if(byType == MTP_XL)
	{
		pXL	= (TXL*)pData;
		pXL->dwValue	= pHMonData->MPHMonData2[wJ].MCIXL.XL[dwNo].dwValue;
		Sec2Time(pHMonData->MPHMonData2[wJ].MCIXL.XL[dwNo].dwTime,&pXL->Time);
		dwRc2			= pHMonData->MPHMonData2[wJ].MCIXL.dwFlagXLValid;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_MM)
	{//极值
		((TMM*)pData)->dwValue	= pHMonData->MPHMonData2[wJ].AIMonSta.MM[dwNo].dwVal;
		Sec2Time(pHMonData->MPHMonData2[wJ].AIMonSta.MM[dwNo].dwTime,&((TMM*)pData)->Time);
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if (byType == MTP_MM_BP)
	{//
		((TMM*)pData)->dwValue	= pHMonData->MPHMonData2[wJ].AIMonSta.MM_BP[dwNo-35].dwVal;
		Sec2Time(pHMonData->MPHMonData2[wJ].AIMonSta.MM_BP[dwNo-35].dwTime,&((TMM*)pData)->Time);
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if (byType == MTP_STA)
	{//MTP_STA
		*pData	= pHMonData->MPHMonData2[wJ].AIMonSta.Other[dwNo];
		SM_V(MPV_HIS);
		return TRUE;
	}
	else if(byType == MTP_CJTIME)
	{//月采集数据的抄表时间
		*pData	= pHMonData->MPHMonData2[wJ].MCIXL.dwCIFreshTM[0];
		dwRc2	= pHMonData->MPHMonData2[wJ].MCIXL.FlagCIValid[0];
		SM_V(MPV_HIS);	
		return ((dwRc2 & BIT0) != 0);
	}
	else if(byType == MTP_XBMM)
	{//谐波极值
		((TMM2*)pData)->dwVal	= pHMonData->MPHMonData2[wJ].AIMonSta.XBMM[dwNo].dwVal;
		((TMM2*)pData)->dwTime	= pHMonData->MPHMonData2[wJ].AIMonSta.XBMM[dwNo].dwTime;
		SM_V(MPV_HIS);
		return TRUE;
	}
	SM_V(MPV_HIS);       
	return FALSE;
}

#if(MAX_ZBMULTIMETER_NUM)
static BOOL _mpReadVipMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
WORD wJ,wNo=MP2VipDev(wMPNo);
TMPSData *p=gMPSData;
TMPVIPHDMData *pVipHData=(TMPVIPHDMData*)pHisBuf->Buf; 
DWORD dwTime,dwBlockLen,dwOffset,dwRc,dwRc2;
BOOL bExist=FALSE;	
char iszName[MAX_FILE_NAME];
TFileRead FR;
TXL *pXL;

	dwTime		= MDW((BYTE)(pTime->wYear%100),pTime->Mon,0,0);
	if((dwTime == p->dwVipMPLastMSTM)&&(wNo<MAX_ZBMULTIMETER_NUM))
	{
		if(byType == MTP_CI)
		{
			if(p->mpVipMetData1[wNo].MonVipMPCIXL.dwValidFlag[dwNo/32] & (1<<(dwNo%32)))
			{
				*pData	= p->mpVipMetData1[wNo].MonVipMPCIXL.CI[dwNo];
				return TRUE;
			}	
		}
		else if(byType == MTP_XL)
		{
			if(dwNo >= MAX_VIPXL_NUM)
				return FALSE;			
			if(p->mpVipMetData1[wNo].MonVipMPCIXL.dwXLValidFlag & (1<<dwNo))
			{
				pXL	= (TXL*)pData;
				pXL->dwValue	= p->mpVipMetData1[wNo].MonVipMPCIXL.XL[dwNo].dwValue;
				Sec2Time(p->mpVipMetData1[wNo].MonVipMPCIXL.XL[dwNo].dwTime,&pXL->Time);
				return TRUE;
			}			
		}
		else if(byType == MTP_CJTIME)
		{//月采集数据的抄表时间			
			if(p->mpVipMetData1[wNo].MonVipMPCIXL.dwValidFlag[0] & BIT0)
			{
				*pData	= p->mpVipMetData1[wNo].MonVipMPCIXL.dwCIFreshTime[0];		
				return TRUE;
			}	
		}
	}
	dwBlockLen	= sizeof(TMPVIPHDMData);
    dwOffset	= (pTime->Mon-1)*dwBlockLen;
	DF_sprintf(iszName,DATA_PATH"/MONS/VIPMP.MAI");
	SM_P(MPV_HIS);
	if( (pHisBuf->DataType == MTP_MCI)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo == MT_MP_VIP) )
	{
		if(pVipHData->dwSaveTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pVipHData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if((pVipHData->dwSaveTime != dwTime)|| dwRc )	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_MCI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_VIP;
	}
	for(wJ=0;wJ<MAX_ZBMULTIMETER_NUM;wJ++)
	{
		if(pVipHData->MPList[wJ] == wMPNo)
			break;
	}
	if(wJ >= MAX_ZBMULTIMETER_NUM)
	{
		SM_V(MPV_HIS);
		return FALSE;
	}
	if(byType == MTP_CI)
	{			
		*pData	= pVipHData->MPHVipData2[wJ].CI[dwNo];
		dwRc2	= pVipHData->MPHVipData2[wJ].adwFlagCIValid[dwNo/32];
		SM_V(MPV_HIS);
		return ( (dwRc2  & (1<<(dwNo%32) ) ) != 0 );
	}
	else if(byType == MTP_XL)
	{			
		pXL	= (TXL*)pData;
		pXL->dwValue	= pVipHData->MPHVipData2[wJ].XL[dwNo].dwValue;
		Sec2Time(pVipHData->MPHVipData2[wJ].XL[dwNo].dwTime,&pXL->Time);
		dwRc2	= pVipHData->MPHVipData2[wJ].dwXLValidFlag;
		SM_V(MPV_HIS);
		return ( ( dwRc2 & (1<<dwNo) ) != 0 );
	}
	else if(byType == MTP_CJTIME)
	{//月采集数据的抄表时间
		*pData	= pVipHData->MPHVipData2[wJ].dwFreshTM;
		dwRc2	= pVipHData->MPHVipData2[wJ].adwFlagCIValid[0];
		SM_V(MPV_HIS);
		return ( (dwRc2  & (1<<(dwNo%32) ) ) != 0 );
	}
	SM_V(MPV_HIS);
	return FALSE;
}
#endif

static BOOL _mpReadSigMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
TMPSData *p=gMPSData;
char iszName[MAX_FILE_NAME];
DWORD dwBlockLen,dwOffset,dwTime,dwRc,dwRc2;
TSingMPHData *pSingData=(TSingMPHData*)pHisBuf->Buf; 
BOOL bExist=FALSE;
TFileRead FR;
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(byType == MTP_XL)
		return FALSE;		
	dwTime	= MDW((BYTE)(pTime->wYear%100),pTime->Mon,0,0);
	if(dwTime == p->dwSingMPLastMSTM)
	{
		if(byType == MTP_CI)
		{
			*pData	= p->mpSingData1[wNo].MSingMPCI.CI[dwNo];
			dwRc2	= p->mpSingData1[wNo].MSingMPCI.dwValidFlag;
			if((dwRc2 & (1<<(dwNo%32))) != 0)
				return TRUE;
		}
		else if(byType == MTP_CJTIME)
		{//月采集数据的抄表时间
			*pData	= p->mpSingData1[wNo].MSingMPCI.dwFreshTime[0];		
			dwRc2	= p->mpSingData1[wNo].MSingMPCI.dwValidFlag;
			if((dwRc2 & BIT0) != 0)
				return TRUE;
		}
	}
	DF_sprintf(iszName,DATA_PATH"/MONS/SIGMPMP.MAI");
	dwBlockLen	= sizeof(TSingMPHData);
    dwOffset	= (pTime->Mon-1)*dwBlockLen;
	SM_P(MPV_HIS);
	if( (pHisBuf->DataType == MTP_MCI)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo == MT_MP_PT) )
	{
		if(pSingData->dwSaveTime == dwTime)
		   bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pSingData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if( (pSingData->dwSaveTime != dwTime)|| dwRc )	
		{
			SM_V(MPV_HIS);
			return FALSE;			
		}
		pHisBuf->DataType	= MTP_MCI;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_PT;
	}
	if(byType == MTP_CI)
	{
		*pData	= pSingData->MPSingHData2[wNo].CI[dwNo];
		dwRc2	= pSingData->MPSingHData2[wNo].dwValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_CJTIME)
	{//月采集数据的抄表时间
		*pData	= pSingData->MPSingHData2[wNo].dwFreshTime[0];		
		dwRc2	= pSingData->MPSingHData2[wNo].dwValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2 & BIT0) != 0);
	}
	SM_V(MPV_HIS);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadMData
//	函数功能 : 读历史月冻结数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月17日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				BYTE byType,
//				TTime *pTime,
//				DWORD dwNo,
//				DWORD *pData
///////////////////////////////////////////////////////////////
BOOL mpReadMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
WORD wNo;
TTime Time;

	memcpy(&Time,pTime,sizeof(TTime));
#if(1)//.CSG_PROVINCE == _CGS_GUIZHOU_)
	if(gSysCfg.byMFrzOffset == 0)//临时用
	{
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
	}
#endif
	wNo	= MP2PubDev(wMPNo);
	if(wNo < MAX_MULTIMETER_NUM)
	{
		return _mpReadPubMData(wMPNo,byType,&Time,dwNo,pData);
	}
#if(MAX_ZBMULTIMETER_NUM)
	wNo	= MP2VipDev(wMPNo);
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		if(_mpReadVipMData(wMPNo,byType,&Time,dwNo,pData))
			return TRUE;
	}	
#endif
	return _mpReadSigMData(wMPNo,byType,&Time,dwNo,pData);
}

BOOL mpReadStepMCI(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pCI)
{
DWORD dwCI,dwOldCI;
TTime Time,Time2;
long nDD;

	memcpy(&Time,pTime,sizeof(TTime));
	memcpy(&Time2,&Time,sizeof(TTime));
#if(1)//.CSG_PROVINCE == _CGS_GUIZHOU_)
	Time2.Mon--;
	if(Time2.Mon == 0)
	{
		Time2.Mon = 12;
		Time2.wYear--;
	}
#endif
	if(!mpReadMData(wMPNo,MTP_CI,&Time,dwNo,&dwCI))
		return FALSE;
	if(!mpReadMData(wMPNo,MTP_CI,&Time2,dwNo,&dwOldCI))
		return FALSE;
	nDD	= (long)(dwCI-dwOldCI);
	if(nDD < 0)
	{
		*pCI = 0;	
		return FALSE;
	}
	*pCI = (DWORD)nDD;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadHMTimeDData
//	函数功能 : 读二类数据遥控跳合闸信息
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年5月31日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,BYTE byType,TTime *pTime,
//				DWORD dwNo,DWORD *pData
///////////////////////////////////////////////////////////////
BOOL mpReadPrepaidHisDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
DWORD dwTime=(Time2Min(pTime)/1440)*1440+1440;
DWORD dwRc,dwTime2,dwRc2;
TMPSData *p=gMPSData;
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
TFileRead FR;
TMPHData *pHData=(TMPHData*)pHisBuf->Buf; 
TSingMPHData *pSingData=(TSingMPHData*)pHisBuf->Buf; 
TSingMPCI2 *pSingHData=&pSingData->MPSingHData2[wMPNo-MP_STARTNO];
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(p->dwSingMPLastDSTM == dwTime) 
	{
		if(byType == MTP_DCIEX)
		{		
			if(p->mpSingData1[wNo].DSingMPCI[0].dwPrepaidValidFlag & (1<<dwNo))
			{
				*pData	= p->mpSingData1[wNo].DSingMPCI[0].dwPrepaid[dwNo];
				return TRUE;		
			}			
		}
		else if(byType == MTP_CJTIME)
		{
			if(p->mpSingData1[wNo].DSingMPCI[0].dwPrepaidValidFlag & (1<< 4))
			{
				*pData	= p->mpSingData1[wNo].DSingMPCI[0].dwPrepaidFreshTime[1];
				return TRUE;
			}				
		}
	}
	dwTime2	= Time2Min(pTime);
	SM_P(MPV_HIS);
	if( (pHisBuf->DataType == MTP_MM_PAY)
		&&(pHisBuf->byDevType == MT_MP)
		&&(pHisBuf->byDevNo==MT_MP_PT) )
	{
		if(pSingData->dwSaveTime == dwTime2)
		   bExist	= TRUE;
	}
	if(!bExist)
	{
		DF_sprintf(iszName,DATA_PATH"/DAYS/SIGMP.DAI");
		FR.iszName	= iszName;
		FR.ipvBuf	= pSingData;
		FR.idwBufLen= sizeof(TSingMPHData);
		FR.idwOffset= ((dwTime2/1440)%DAYS_SAVE)*(sizeof(TSingMPHData));
		dwRc		= FileRead(&FR);
		if( (pSingData->dwSaveTime != dwTime2) || dwRc )	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_MM_PAY;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_PT;
	}
	if(byType == MTP_DCIEX)
	{		
		*pData	= pSingHData->dwPrepaid[dwNo];
		dwRc2	= pSingHData->dwPrepaidValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_CJTIME)
	{
		*pData	= pSingHData->dwPrepaidFreshTime[1];
		dwRc2	= pSingHData->dwPrepaidValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<4)) != 0);
	}
	SM_V(MPV_HIS);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadHMTimeMData
//	函数功能 : 读二类数据预付费信息
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年5月31日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,BYTE byType,TTime *pTime,
//				DWORD dwNo,DWORD *pData
///////////////////////////////////////////////////////////////
BOOL mpReadPrepaidHisMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData)
{
DWORD dwTime=MDW((BYTE)(pTime->wYear%100),pTime->Mon,0,0);
DWORD dwBlockLen,dwOffset,dwRc,dwRc2;
TMPSData *p=gMPSData;
TSingMPHData *pSingData=(TSingMPHData*)pHisBuf->Buf; 
TSingMPCI2 *pSingHData=&pSingData->MPSingHData2[wMPNo-MP_STARTNO];
char iszName[MAX_FILE_NAME];
BOOL bExist=FALSE;
TFileRead FR;
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(p->dwSingMPLastMSTM == dwTime) 
	{
		if(byType == MTP_DCIEX)
		{		
			if(p->mpSingData1[wNo].MSingMPCI.dwPrepaidValidFlag & (1<<dwNo))
			{
				*pData	= p->mpSingData1[wNo].MSingMPCI.dwPrepaid[dwNo];
				return TRUE;		
			}			
		}
		else if(byType == MTP_CJTIME)
		{
			if(p->mpSingData1[wNo].MSingMPCI.dwPrepaidValidFlag & (1<< 4))
			{
				*pData	= p->mpSingData1[wNo].MSingMPCI.dwPrepaidFreshTime[1];
				return TRUE;
			}				
		}
	}
	DF_sprintf(iszName,DATA_PATH"/MONS/SIGMPMP.MAI");
	dwBlockLen=sizeof(TSingMPHData);
    dwOffset=(pTime->Mon-1)*dwBlockLen;
	SM_P(MPV_HIS);
	if( (pHisBuf->DataType == MTP_DCIEX)&&(pHisBuf->byDevType == MT_MP)&&(pHisBuf->byDevNo == MT_MP_PT) )
	{
		if(pSingData->dwSaveTime == dwTime)
		   bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pSingData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if( (pSingData->dwSaveTime != dwTime)|| dwRc )	
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			pHisBuf->byDevNo    = 0xFF;
			SM_V(MPV_HIS);
			return FALSE;			
		}
		pHisBuf->DataType	= MTP_DCIEX;
		pHisBuf->byDevType	= MT_MP;
		pHisBuf->byDevNo    = MT_MP_PT;
	}
	if(byType == MTP_DCIEX)
	{	
		*pData	= pSingHData->dwPrepaid[dwNo];
		dwRc2	= pSingHData->dwPrepaidValidFlag;
		SM_V(MPV_HIS);
		return ((dwRc2&(1<<dwNo)) != 0);
	}
	else if(byType == MTP_CJTIME)
	{
		if(pSingHData->dwPrepaidValidFlag & (1<< 4))
		{
			*pData	= pSingHData->dwFreshTime[0];
			SM_V(MPV_HIS);
			return TRUE;
		}				
	}
	SM_V(MPV_HIS);
	return FALSE;	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpReadLostPowerData
//	函数功能 : 读电能表掉电信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2021年05月26日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pData
///////////////////////////////////////////////////////////////
BOOL mpReadLostPowerData(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pData)
{
TSingMPHData *pSingData = NULL; 
TSingMPCI2 *pSingHData = NULL;
TMPSData *pMPSData = NULL;
TFileRead FR;
char iszName[MAX_FILE_NAME];
BOOL bExist;
BOOL bRc;
DWORD dwTime;
DWORD dwRc;
WORD wNo;

	pMPSData = gMPSData;
	CHECKPTR(pMPSData,FALSE);
	pSingData = (TSingMPHData*)pHisBuf->Buf;
	CHECKPTR(pSingData,FALSE);
	pSingHData = &pSingData->MPSingHData2[wMPNo-MP_STARTNO];
	CHECKPTR(pSingHData,FALSE);
	bRc = FALSE;
	bExist = FALSE;
	dwTime = Time2Min(pTime);
	dwTime /= 1440;
	dwTime *= 1440;
	
	wNo = (WORD)(wMPNo-MP_STARTNO);

	if(pMPSData->dwSingMPLastDSTM == dwTime) 
	{
		if(pMPSData->mpSingData1[wNo].DSingMPCI[0].dwPrepaidValidFlag & (1<<dwNo))
		{
			*pData	= pMPSData->mpSingData1[wNo].DSingMPCI[0].dwPrepaid[dwNo];
			bRc = TRUE;		
		}		
	}
	else
	{
		SM_P(MPV_HIS);
		if((pHisBuf->DataType==MTP_MM_PAY) && (pHisBuf->byDevType==MT_MP) && (pHisBuf->byDevNo==MT_MP_PT))
		{
			if(pSingData->dwSaveTime == dwTime)
				bExist = TRUE;
		}
		if(FALSE == bExist)
		{
			DF_sprintf(iszName,DATA_PATH"/DAYS/SIGMP.DAI");
			FR.iszName = iszName;
			FR.ipvBuf = pSingData;
			FR.idwBufLen = sizeof(TSingMPHData);
			FR.idwOffset = ((dwTime/1440)%DAYS_SAVE)*(sizeof(TSingMPHData));
			dwRc = FileRead(&FR);

			if (dwRc == 0)
			{
				if (pSingData->dwSaveTime == dwTime)
				{
					pHisBuf->DataType = MTP_MM_PAY;
					pHisBuf->byDevType = MT_MP;
					pHisBuf->byDevNo = MT_MP_PT;
					bRc = TRUE;
				}
			}

			if (bRc)
			{
				bRc = FALSE;
				pHisBuf->DataType	= MTP_MM_PAY;
				pHisBuf->byDevType	= MT_MP;
				pHisBuf->byDevNo    = MT_MP_PT;
				if (pSingHData->dwPrepaidValidFlag&(1<<dwNo))
				{
					*pData = pSingHData->dwPrepaid[dwNo];
					bRc = TRUE;
				}
			}
			else
			{
				pHisBuf->DataType	= 0xFF;
				pHisBuf->byDevType	= 0xFF;
				pHisBuf->byDevNo    = 0xFF;			
			}
		}
		SM_V(MPV_HIS);
	}	
	return bRc;
}
void mpSaveLoadData(DWORD dwTimeNew)
{
TMPSData *p = gMPSData;
TSysCfg *pSysCfg = &gSysCfg;
TMpLoadData *pMpLoadData = NULL;
THDMpLoadData *pHData = NULL;
TFileWrite FW;
DWORD dwHour;
DWORD dwBlockLen;
DWORD dwOffset;
WORD wI;
char iszName[MAX_FILE_NAME];

	pMpLoadData = pGetMpLoadData();
	CHECKPTR0(pMpLoadData);
	dwHour = dwTimeNew/60*60;
	if (dwHour < 60)
		return;

	SM_P(MPV_HIS);
#if(MUSER == MAR_GUI_ZHOU)
	if (p->dwMpLoadDataSTM != 0 && p->dwMpLoadDataSTM <= dwHour-60)
	{
		if (p->dwMpLoadDataSTM == dwHour-60)
		{
			SM_V(MPV_HIS);
			return;
		}
		pHData = (THDMpLoadData *)malloc(sizeof(THDMpLoadData));
		if (!pHData)
		{
			SM_V(MPV_HIS);
			return;
		}
		for (wI=0;wI<MAX_MP_NUM;wI++)
			memcpy(pHData->SingMpLoadDataUnit[wI],pMpLoadData->SingMpLoadData[wI].SingMpLoadDataUnit,sizeof(TSingMpLoadDataUnit)*4);
		for (wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
		{
			pHData->wMpList[wI] = pSysCfg->awVipDev[wI];
			memcpy(pHData->MultMpLoadDataUnit[wI],pMpLoadData->MultMpLoadData[wI].MultMpLoadDataUnit,sizeof(TMultMpLoadDataUnit)*4);
		}
		pHData->dwFrzTime = p->dwMpLoadDataSTM;
		DF_sprintf(iszName,DATA_PATH"/CURV/LOADDATAMP.AI");
		dwBlockLen = sizeof(THDMpLoadData);
		dwOffset = (DWORD)(((pHData->dwFrzTime/60)%(LOAD_SAVE_DAYS*24UL))*dwBlockLen);
		FW.iszName = iszName;
		FW.ipvBuf = pHData;
		FW.idwBufLen = dwBlockLen;
		FW.idwOffset = dwOffset;
		if (FileWrite(&FW) != 0)
		{
			free(pHData);
			SM_V(MPV_HIS);
			return;
		}
		free(pHData);
		pHisBuf->wMPNo = 0xFFFF;
		pHisBuf->dwFrzTime = 0;
	}
	for (wI=0;wI<MAX_MP_NUM;wI++)
		memset(pMpLoadData->SingMpLoadData[wI].SingMpLoadDataUnit,0,sizeof(TSingMpLoadDataUnit)*4);
	for (wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
		memset(pMpLoadData->MultMpLoadData[wI].MultMpLoadDataUnit,0,sizeof(TMultMpLoadDataUnit)*4);
	p->dwMpLoadDataSTM = dwHour-60;
#else
	if (p->dwMpLoadDataSTM == 0)
	{
		p->dwMpLoadDataSTM = dwHour;
		SM_V(MPV_HIS);
		return;
	}
	if (p->dwMpLoadDataSTM > dwHour)
	{
		p->dwMpLoadDataSTM = dwHour;
		SM_V(MPV_HIS);
		return;
	}
	if ((DWORD)(dwHour - p->dwMpLoadDataSTM) < 60)
	{
		SM_V(MPV_HIS);
		return;
	}
	pHData = (THDMpLoadData *)malloc(sizeof(THDMpLoadData));
	if (!pHData)
	{
		SM_V(MPV_HIS);
		return;
	}
	for (wI=0;wI<MAX_MP_NUM;wI++)
		memcpy(pHData->SingMpLoadDataUnit[wI],pMpLoadData->SingMpLoadData[wI].SingMpLoadDataUnit,sizeof(TSingMpLoadDataUnit)*4);
	for (wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
	{
		pHData->wMpList[wI] = pSysCfg->awVipDev[wI];
		memcpy(pHData->MultMpLoadDataUnit[wI],pMpLoadData->MultMpLoadData[wI].MultMpLoadDataUnit,sizeof(TMultMpLoadDataUnit)*4);
	}
	pHData->dwFrzTime = (DWORD)(dwHour-60);
	DF_sprintf(iszName,DATA_PATH"/CURV/LOADDATAMP.AI");
	dwBlockLen = sizeof(THDMpLoadData);
	dwOffset = (DWORD)(((pHData->dwFrzTime/60)%(LOAD_SAVE_DAYS*24UL))*dwBlockLen);
	FW.iszName = iszName;
	FW.ipvBuf = pHData;
	FW.idwBufLen = dwBlockLen;
	FW.idwOffset = dwOffset;
	if (FileWrite(&FW) != 0)
	{
		free(pHData);
		SM_V(MPV_HIS);
		return;
	}
	free(pHData);
	pHisBuf->wMPNo = 0xFFFF;
	pHisBuf->dwFrzTime = 0;
	p->dwMpLoadDataSTM = dwHour;
	for (wI=0;wI<MAX_MP_NUM;wI++)
		memset(pMpLoadData->SingMpLoadData[wI].SingMpLoadDataUnit,0,sizeof(TSingMpLoadDataUnit)*4);
	for (wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
		memset(pMpLoadData->MultMpLoadData[wI].MultMpLoadDataUnit,0,sizeof(TMultMpLoadDataUnit)*4);
#endif
	SM_V(MPV_HIS);
}

static BOOL mpReadLoadDataUnlocked(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
TSingMpLoadDataUnit *pSingMpLoadDataUnit = NULL;
TMultMpLoadDataUnit *pMultMpLoadDataUnit = NULL;
TMpLoadData *pMpLoadData = NULL;
TSingMpLoadData *pSingMpLoadData = NULL;
TMultMpLoadData *pMultMpLoadData = NULL;
char szFileName[MAX_FILE_NAME];
TFileRead FR;
WORD wNo;
WORD wI;
WORD wFrz;
DWORD dwTime,dwSaveTime,dwRc,dwCacheTime;
BOOL bFile;
BOOL bRc;
BOOL bVip;
BYTE byNo;

	dwTime = Time2Min(pTime);
	wFrz = (WORD)(dwTime%60);
	wFrz /= 15;
	dwTime /= 60;
	dwTime *= 60;
	dwCacheTime = gMPSData->dwMpLoadDataSTM;
	dwSaveTime = dwTime;
	if (dwSaveTime > dwCacheTime)
		return FALSE;
	else if (dwSaveTime == dwCacheTime)
	{
		pMpLoadData = pGetMpLoadData();
		CHECKPTR(pMpLoadData,FALSE);
		if (IsVipMP(wMPNo))
		{
			wNo = MP2VipDev(wMPNo);
			if (wNo >= MAX_ZBMULTIMETER_NUM)
				return FALSE;
			pMultMpLoadData = pMpLoadData->MultMpLoadData;
			pMultMpLoadDataUnit = &pMultMpLoadData[wNo].MultMpLoadDataUnit[wFrz];
			if (byType == 0x01)
			{
				if (dwNo < 20)
				{
					*pdwData = pMultMpLoadDataUnit->YC[dwNo];
					dwRc = pMultMpLoadDataUnit->dwYCFlag;
					return (dwRc&(1<<dwNo))?TRUE:FALSE;
				}
			}
			else if (byType == 0x02)
			{
				byNo = (BYTE)(dwNo/5);
				if (byNo < 8)
				{
					*pdwData = pMultMpLoadDataUnit->CI[byNo];
					dwRc = pMultMpLoadDataUnit->dwCIFlag;
					return (dwRc & (1<<byNo))?TRUE:FALSE;
				}
			}
		}
		else
		{
			if ((wMPNo < MP_STARTNO) || (wMPNo >= MP_STARTNO + MAX_MP_NUM))
				return FALSE;
			pSingMpLoadData = pMpLoadData->SingMpLoadData;
			pSingMpLoadDataUnit = &pSingMpLoadData[wMPNo-MP_STARTNO].SingMpLoadDataUnit[wFrz];
			if (byType == 0x01)
			{
				if (dwNo == 0)
					byNo = 0;
				else if (dwNo == 3)
					byNo = 1;
				else if (dwNo == 6)
					byNo = 2;
				else if (dwNo == 14)
					byNo = 3;
				else if (dwNo == 18)
					byNo = 4;
				else
					byNo = 0xFF;

				if (byNo < 5)
				{
					*pdwData = pSingMpLoadDataUnit->YC[byNo];
					dwRc = (DWORD)pSingMpLoadDataUnit->byYCFlag;
					return (dwRc&(1<<byNo))?TRUE:FALSE;
				}
			}
			else if (byType == 0x02)
			{
				byNo = (BYTE)(dwNo/5);
				if (byNo < 2)
				{
					*pdwData = pSingMpLoadDataUnit->CI[byNo];
					dwRc = (DWORD)pSingMpLoadDataUnit->byCIFlag;
					return (dwRc&(1<<byNo))?TRUE:FALSE;
				}
			}
		}
		return FALSE;
	}
	else
	{
		bFile = TRUE;
		if ((pHisBuf->wMPNo==wMPNo) && (pHisBuf->dwFrzTime==dwTime))
			bFile = FALSE;

		bRc = TRUE;
		if (bFile)
		{
			bRc = FALSE;
			FR.idwOffset = (DWORD)(((dwTime/60)%(LOAD_SAVE_DAYS*24UL))*sizeof(THDMpLoadData));
			FR.idwBufLen = sizeof(DWORD);
			DF_sprintf(szFileName,DATA_PATH"/CURV/LOADDATAMP.AI");
			FR.iszName = szFileName;
			FR.ipvBuf = &pHisBuf->dwFrzTime;
			if (FileRead(&FR) == 0)
			{
				if (pHisBuf->dwFrzTime == dwTime)
				{
					FR.idwOffset += sizeof(DWORD);
					if (IsVipMP(wMPNo))
					{
						FR.idwOffset += (DWORD)(MAX_MP_NUM*sizeof(TSingMpLoadDataUnit)*4);
						FR.idwBufLen = (DWORD)(sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
						FR.ipvBuf = pHisBuf->wMpList;
						if (FileRead(&FR) == 0)
						{
							bVip = FALSE;
							for (wI=0;wI<MAX_ZBMULTIMETER_NUM;wI++)
							{
								if (pHisBuf->wMpList[wI] == wMPNo)
								{
									bVip = TRUE;
									break;
								}
							}
							if (bVip)
							{
								FR.idwOffset += (DWORD)(sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
								wNo = wI;
								FR.idwOffset += (DWORD)(wNo*sizeof(TMultMpLoadDataUnit)*4);
								FR.idwBufLen = (DWORD)(sizeof(TMultMpLoadDataUnit)*4);
								FR.ipvBuf = pHisBuf->Buf;
								if (FileRead(&FR) == 0)
								{
									pHisBuf->wMPNo = wMPNo;
									bRc = TRUE;
								}
							}
						}
					}
					else
					{
						if ((wMPNo >= MP_STARTNO) && (wMPNo < MP_STARTNO + MAX_MP_NUM))
						{
							FR.idwOffset += (DWORD)((wMPNo-MP_STARTNO)*sizeof(TSingMpLoadDataUnit)*4);
							FR.idwBufLen = (DWORD)(sizeof(TSingMpLoadDataUnit)*4);
							FR.ipvBuf = pHisBuf->Buf;
							if (FileRead(&FR) == 0)
							{
								pHisBuf->wMPNo = wMPNo;
								bRc = TRUE;
							}
						}
					}
				}
			}
		}

		if (bRc)
		{
			if (IsVipMP(wMPNo))
			{
				pMultMpLoadDataUnit = (TMultMpLoadDataUnit *)pHisBuf->Buf;
				pMultMpLoadDataUnit += wFrz;
				if (byType == 0x01)
				{
					if (dwNo < 20)
					{
						*pdwData = pMultMpLoadDataUnit->YC[dwNo];
						dwRc = pMultMpLoadDataUnit->dwYCFlag;
						return (dwRc&(1<<dwNo))?TRUE:FALSE;
					}
				}
				else if (byType == 0x02)
				{
					byNo = (BYTE)(dwNo/5);
					if (byNo < 8)
					{
						*pdwData = pMultMpLoadDataUnit->CI[byNo];
						dwRc = pMultMpLoadDataUnit->dwCIFlag;
						return (dwRc&(1<<byNo))?TRUE:FALSE;
					}
				}
			}
			else
			{
				pSingMpLoadDataUnit = (TSingMpLoadDataUnit *)pHisBuf->Buf;
				pSingMpLoadDataUnit += wFrz;
				if (byType == 0x01)
				{
					if (dwNo == 0)
						byNo = 0;
					else if (dwNo == 3)
						byNo = 1;
					else if (dwNo == 6)
						byNo = 2;
					else if (dwNo == 14)
						byNo = 3;
					else if (dwNo == 18)
						byNo = 4;
					else
						byNo = 0xFF;

					if (byNo < 5)
					{
						*pdwData = pSingMpLoadDataUnit->YC[byNo];
						dwRc = (DWORD)pSingMpLoadDataUnit->byYCFlag;
						return (dwRc&(1<<byNo))?TRUE:FALSE;
					}
				}
				else if (byType == 0x02)
				{
					byNo = (BYTE)(dwNo/5);
					if (byNo < 2)
					{
						*pdwData = pSingMpLoadDataUnit->CI[byNo];
						dwRc = (DWORD)pSingMpLoadDataUnit->byCIFlag;
						return (dwRc&(1<<byNo))?TRUE:FALSE;
					}
				}
			}
		}
		return FALSE;
	}
}

BOOL mpReadLoadData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
BOOL bRc;

	SM_P(MPV_HIS);
	bRc = mpReadLoadDataUnlocked(wMPNo,byType,pTime,dwNo,pdwData);
	SM_V(MPV_HIS);
	return bRc;
}

BOOL mpReadCurvData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
TMP *pMP=pGetMP(wMPNo);

	CHECKPTR(pMP,FALSE);
	if(pMP->Cfg.Met.byPortNo == PORT_ZB)
		return mpReadLoadData(wMPNo,byType,pTime,dwNo,pdwData);
	return FALSE;
}
