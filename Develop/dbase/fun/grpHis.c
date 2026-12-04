  ///////////////////////////////////////////////////////////////
//	文 件 名 :grpHis.c
//	文件功能 :总加组历史数据
//	作    者 : jjy
//	创建时间 : 2009年3月23日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

#define DATA_SAVE_STEP			15
static void grpInitHData2(void);
static BOOL grpInitData2(void);
static void grpSaveData2(DWORD dwTimeNew);
static void grpSaveDData2(DWORD dwTime);
static void grpSaveMData2(DWORD dwTime);
BOOL grpReadLeftDD(BYTE byGRPNo,long *pnLeftDD);

///////////////////////////////////////////////////////////////
//	函 数 名 : grpInitData
//	函数功能 : 1、创建总加组NVRAM\冻结数据文件2、从文件中恢复NVRAM的数据3、补存掉电前NVRAM的数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月25日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void grpInitData(void)
{
TGRPSData *p;
long nLeftDD;
BYTE byI;

	grpInitHData2();
	grpInitData2();
	p	= gpGRPSData;
#if(MD_GB2008)	
	//用于差动计算
	for(byI=0;byI<MAX_DIFF_NUM2;byI++)
		p->LastDiffTime[byI]	= gdwRunCount;
#endif
	//从铁电RAM中恢复剩余电量数据
	for(byI=1;byI<=MAX_GRP_NUM;byI++)
	{
		if(grpReadLeftDD(byI,&nLeftDD))
			p->LeftDD[byI-1]	= nLeftDD;
	}
}

BOOL grpInitData2(void)
{
TGRPSData *p;
DWORD dwFileLen;
TFileRead FR;
TFileInfo FI;
char szName[]=DATA_PATH"/NVRAM/GRPINFO.NVM";

	p	= NvAlloc(sizeof(TGRPSData),MMID_GRPDATA);
	gpGRPSData		= p;
	if((p->dwImagicB == IMAGIC_START) && (p->dwImagicE == IMAGIC_END))
		return TRUE;
	dwFileLen	= (DWORD)(&p->dwRamFileEnd)-(DWORD)(&p->dwImagicB);
	if(!FileGetInfo(szName,&FI))
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(p,0,sizeof(TGRPSData));
		return FALSE;
	}
	FR.iszName	= szName;
	FR.idwOffset= 0;
	FR.idwBufLen= min(dwFileLen,FI.FileLen);
	FR.ipvBuf	= p;
	FileRead(&FR);
	return FALSE;
}

void grpInitHData2(void)
{
DWORD dwBlockLen=sizeof(TGRPHData2)*MAX_GRP_NUM+4;
DWORD dwBlockNum=(CURV_POINT_NUM*15)/DATA_SAVE_STEP;
DWORD dwFileLen=dwBlockLen*dwBlockNum;
char iszName[80]=DATA_PATH"/CURV/GRP.AI";
TFileInfo FI;

	FileGetInfo(iszName,&FI);
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	dwBlockLen	= (sizeof(TGRPDayData))*MAX_GRP_NUM+4;
	dwFileLen	= dwBlockLen*DAYS_SAVE;
	strcpy(iszName,DATA_PATH"/DAYS/GRP.DAI");
	FileGetInfo(iszName,&FI);
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
	dwBlockLen	= (sizeof(TGRPMonData))*MAX_GRP_NUM+4;
	dwFileLen	= dwBlockLen*12;
	strcpy(iszName,DATA_PATH"/MONS/GRP.MAI");
	FileGetInfo(iszName,&FI);
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
}

void grpSaveData(DWORD dwTimeNew)
{
TGRPSData *p=gpGRPSData;
TTime Time;


	if(p->dwLastSTM == 0)
		p->dwLastSTM	= (dwTimeNew/DATA_SAVE_STEP)*DATA_SAVE_STEP;
	if(p->dwLastDSTM == 0)
	{
		p->dwLastDSTM	= (dwTimeNew/1440)*1440;
	}
	if(p->dwLastMSTM == 0)
	{
		Min2Time(dwTimeNew,&Time);
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
		p->dwLastMSTM	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);	
	}
	grpSaveData2(dwTimeNew);
	p->dwLastRunMins	= dwTimeNew;
	if((dwTimeNew%1440) == 1)
		grpNvRam2File();
}

void grpSaveData2(DWORD dwTimeNew)
{
DWORD dwTime=(dwTimeNew/DATA_SAVE_STEP)*DATA_SAVE_STEP;
DWORD dwBlockLen=sizeof(TGRPHData2)*MAX_GRP_NUM+4;
TGRPHData *pHData=(TGRPHData*)pHisBuf->Buf; 
TGRPHData2 *pHData2=(TGRPHData2*)pHData->aVal;
TGRPSData *p=gpGRPSData;
DWORD dwOffset= GetHisOffset(dwTime,dwBlockLen,DATA_SAVE_STEP);
DWORD dwTmp;
TFileWrite FW;
char iszName[80]=DATA_PATH"/CURV/GRP.AI";
BYTE byI;

	if(p->dwLastSTM > dwTime)
		p->dwLastSTM = dwTime-DATA_SAVE_STEP;
	dwTmp	= dwTime-p->dwLastSTM;
	if(dwTmp < DATA_SAVE_STEP)
		return;
	SM_P(MPV_HIS);
	for(byI=1;byI<=MAX_GRP_NUM;byI++,pHData2++)
	{
		memcpy(pHData2->CI,p->StaData[byI-1].MonData.CI,sizeof(DWORD)*10);
		memcpy(pHData2->Power,p->RData[byI-1].Power,sizeof(long)*2);
	}
	pHData->dwTime= dwTime;
	FW.iszName	= iszName;
	FW.ipvBuf	= pHData;
	FW.idwBufLen= dwBlockLen;
	FW.idwOffset= dwOffset;
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	FileWrite(&FW);
	SM_V(MPV_HIS);
	p->dwLastSTM= dwTime;
	grpSaveDData2(dwTime);
}

void grpSaveDData2(DWORD dwTime)
{
DWORD dwBlockLen=sizeof(TGRPDayData)*MAX_GRP_NUM+4;
TGRPHData *pHData=(TGRPHData*)pHisBuf->Buf; 
TGRPDayData *pHData2=(TGRPDayData *)pHData->aVal;
TGRPSData *p=gpGRPSData;
DWORD dwTmp,dwTime3,dwOffset;
char iszName[]=DATA_PATH"/DAYS/GRP.DAI";
TFileWrite FW;
BYTE byI;

	dwTime	= (dwTime/1440)*1440;
	if(p->dwLastDSTM > dwTime)
		p->dwLastDSTM = dwTime-1440;
	dwTmp	= dwTime-p->dwLastDSTM;
 	if(dwTmp < 1440)
		return;
	if((dwTmp > 1440)&&p->dwLastDSTM)
	{//停电超过1天保存最后一次停电当天的数据
		SM_P(MPV_HIS);
		dwTime3	= p->dwLastDSTM+1440;
		pHData->dwTime= dwTime3;
		pHData2	= (TGRPDayData*)pHData->aVal;
		for(byI=1;byI<=MAX_GRP_NUM;byI++,pHData2++)
			memcpy(pHData2,&p->StaData[byI-1].DayData,sizeof(TGRPDayData));	
		dwOffset	= ((dwTime3/1440)%DAYS_SAVE)*dwBlockLen;
		FW.iszName	= iszName;
		FW.ipvBuf	= pHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset;
		pHisBuf->DataType	= 0xFF;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= 0xFF;
		FileWrite(&FW);
		SM_V(MPV_HIS);
		for(byI=1;byI<=MAX_GRP_NUM;byI++)
			memset(&p->StaData[byI-1].DayData,0,sizeof(TGRPDayData));	
	}
	if(p->dwLastDSTM != dwTime)
	{//存贮日数据
		SM_P(MPV_HIS);
		pHData->dwTime= dwTime;
		pHData2	= (TGRPDayData*)pHData->aVal;
		for(byI=1;byI<=MAX_GRP_NUM;byI++,pHData2++)
			memcpy(pHData2,&p->StaData[byI-1].DayData,sizeof(TGRPDayData));	
		dwOffset	= ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
		FW.iszName	= iszName;
		FW.ipvBuf	= pHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset;
		pHisBuf->DataType	= 0xFF;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= 0xFF;
		FileWrite(&FW);
		SM_V(MPV_HIS);
		p->dwLastDSTM = dwTime;
		for(byI=1;byI<=MAX_GRP_NUM;byI++)
			memset(&p->StaData[byI-1].DayData,0,sizeof(TGRPDayData));
	}
	grpSaveMData2(dwTime);
}

void grpSaveMData2(DWORD dwTime)
{//存贮月数据
DWORD dwBlockLen=sizeof(TGRPMonData)*MAX_GRP_NUM+4;
TGRPHData *pHData=(TGRPHData*)pHisBuf->Buf; 
TGRPMonData *pHData2=(TGRPMonData *)pHData->aVal;
TGRPSData *p=gpGRPSData;
DWORD dwTime2,dwTime3;
TFileWrite FW;
char iszName[]=DATA_PATH"/MONS/GRP.MAI";
BYTE byI,byYear,byMon;
TTime Time;

	Min2Time(dwTime,&Time);
	Time.Mon--;
	if(Time.Mon == 0)
	{
		Time.Mon	= 12;
		Time.wYear--;
	}
	dwTime2	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
	if(p->dwLastMSTM == dwTime2)
		return;
	if(p->dwLastMSTM)
	{
		byYear	= HHBYTE(p->dwLastMSTM);
		byMon	= HLBYTE(p->dwLastMSTM);
		byMon++;
		if(byMon >= 13)
		{
			byMon	= 1;
			byYear++;	
		}
		dwTime3	= MDW(byYear,byMon,0,0);
		SM_P(MPV_HIS);
		pHData->dwTime= dwTime3;
		for(byI=1;byI<=MAX_GRP_NUM;byI++,pHData2++)
			memcpy(pHData2,&p->StaData[byI-1].MonData,sizeof(TGRPMonData));	
		pHData->dwTime= dwTime3;
		FW.iszName	= iszName;
		FW.ipvBuf	= pHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= (byMon-1)*dwBlockLen;
		pHisBuf->DataType	= 0xFF;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= 0xFF;
		FileWrite(&FW);
		SM_V(MPV_HIS);
		p->dwLastMSTM = dwTime3;
		for(byI=1;byI<=MAX_GRP_NUM;byI++)
			memset(&p->StaData[byI-1].MonData,0,sizeof(TGRPMonData));
	}
	if(p->dwLastMSTM != dwTime2)
	{
		SM_P(MPV_HIS);
		pHData->dwTime= dwTime2;
		pHData2		= (TGRPMonData *)pHData->aVal;
		for(byI=1;byI<=MAX_GRP_NUM;byI++,pHData2++)
			memcpy(pHData2,&p->StaData[byI-1].MonData,sizeof(TGRPMonData));	
		pHData->dwTime= dwTime2;
		FW.iszName	= iszName;
		FW.ipvBuf	= pHData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= (Time.Mon-1)*dwBlockLen;
		pHisBuf->DataType	= 0xFF;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= 0xFF;
		FileWrite(&FW);
		SM_V(MPV_HIS);
		p->dwLastMSTM = dwTime2;
		for(byI=1;byI<=MAX_GRP_NUM;byI++)
			memset(&p->StaData[byI-1].MonData,0,sizeof(TGRPMonData));
	}
}

/**************************************************************
 *	函 数 名 : grpReadStepCI
 *	函数功能 : 总加组用电曲线数据(增量)
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月23日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				TTime *pTime,
//				DWORD dwNo,
//				WORD wStep,
//				long *pCI
**************************************************************/
BOOL grpReadStepCI(BYTE byGRPNo,TTime *pTime,DWORD dwNo,WORD wStep,long *pCI)
{
DWORD dwTime,dwTime2;
long oldCI,oldCI2;
TTime Time;

	if(!grpReadHData(byGRPNo,MTP_CI,pTime,dwNo,pCI))
		return FALSE;
	dwTime2	= Time2Min(pTime);
	dwTime	= dwTime2-wStep;
	Min2Time(dwTime,&Time);
	if((Time.Day == 1)&&(Time.Hour == 0)&&(Time.Min == 0))
	{
		return TRUE;
	}
	if(!grpReadHData(byGRPNo,MTP_CI,&Time,dwNo,&oldCI))
		return FALSE;
	if((Time.Mon != pTime->Mon)
		&&((pTime->Day != 1)||(pTime->Hour != 0)||(pTime->Min != 0)))
	{//跨月时需计算头尾
		Time.Day	= 1;
		Time.Hour	= 0;
		Time.Min	= 0;
		Time.Mon++;
		if(Time.Mon > 12)
		{
			Time.Mon	= 1;
			Time.wYear++;
		}
		if(!grpReadHData(byGRPNo,MTP_CI,&Time,dwNo,&oldCI2))
			return FALSE;
		if(oldCI2 > oldCI)
			*pCI	+= (oldCI2 - oldCI);
		return TRUE;
	}
	if(*pCI > oldCI)
		*pCI -= oldCI;
	else
		*pCI = 0;
	return TRUE;
}

BOOL grpReadHData(BYTE byGRPNo,BYTE byType,TTime *pTime,DWORD dwNo,long *pData)
{
DWORD dwTime=(Time2Min(pTime)/DATA_SAVE_STEP)*DATA_SAVE_STEP;
DWORD dwBlockLen=sizeof(TGRPHData2)*MAX_GRP_NUM+4;
DWORD dwOffset=GetHisOffset(dwTime,dwBlockLen,DATA_SAVE_STEP);
TGRPSData *p=gpGRPSData;
TGRPHData *pHData=(TGRPHData*)pHisBuf->Buf; 
TGRPHData2 *pHData2=(TGRPHData2 *)pHData->aVal;
char iszName[]=DATA_PATH"/CURV/GRP.AI";
TFileRead FR;
BOOL bExist=FALSE;
DWORD dwRc;

	if(p->dwLastSTM < dwTime)
		return FALSE;
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_AI)&&(pHisBuf->byDevType == MT_GRP))
	{
		if(pHData->dwTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if(dwRc||(pHData->dwTime != dwTime))
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevNo	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_AI;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= MT_GRP;
	}
	if(MTP_AI == byType)
		*pData	= pHData2[byGRPNo-1].Power[dwNo];
	else
		*pData	= pHData2[byGRPNo-1].CI[dwNo];
	SM_V(MPV_HIS);
	return TRUE;
}

BOOL grpReadDData(BYTE byGRPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
DWORD dwTime=(Time2Min(pTime)/1440)*1440+1440;
DWORD dwBlockLen=(sizeof(TGRPDayData))*MAX_GRP_NUM+4;
DWORD dwOffset=((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
TGRPSData *p=gpGRPSData;
TGRPHData *pHData=(TGRPHData*)pHisBuf->Buf; 
TGRPDayData *pHData2=(TGRPDayData *)pHData->aVal;
char iszName[]=DATA_PATH"/DAYS/GRP.DAI";
TFileRead FR;
BOOL bExist=FALSE;
DWORD dwRc;

	if(p->dwLastSTM < dwTime)
		return FALSE;
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_DCI)&&(pHisBuf->byDevType == MT_GRP))
	{
		if(pHData->dwTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if(dwRc||(pHData->dwTime != dwTime))
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevNo	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_DCI;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= MT_GRP;
	}
	if(byType == MTP_MM)//极值
		memcpy(pdwData,&pHData2[byGRPNo-1].MM[dwNo],sizeof(TMM2));
	else if(byType == MTP_STA)
	{//MTP_STA统计量
		*pdwData	= pHData2[byGRPNo-1].Mins_Sta[dwNo];
		if(dwNo >= 3)
			*pdwData= pHData2[byGRPNo-1].DDOver[dwNo-3];
	}
	else
	{//电量
		*pdwData	= pHData2[byGRPNo-1].CI[dwNo];
	}
	SM_V(MPV_HIS);
	return TRUE;
}

BOOL grpReadMData(BYTE byGRPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData)
{
DWORD dwTime;
DWORD dwBlockLen=(sizeof(TGRPMonData))*MAX_GRP_NUM+4;
TGRPSData *p=gpGRPSData;
TGRPHData *pHData=(TGRPHData*)pHisBuf->Buf; 
TGRPMonData *pHData2=(TGRPMonData *)pHData->aVal;
TFileRead FR;
char iszName[]=DATA_PATH"/MONS/GRP.MAI";
BOOL bExist=FALSE;
TTime Time;
DWORD dwRc;

	memcpy(&Time,pTime,sizeof(TTime));
	Time.Day	= 1;
	Time.Hour	= 0;
	Time.Min	= 0;
	Time.Mon++;
	if(Time.Mon > 12)
	{
		Time.Mon = 1;
		Time.wYear++;	
	}
	dwTime	= Time2Min(&Time);
	if(p->dwLastSTM < dwTime)
		return FALSE;
	dwTime	= MDW((BYTE)(pTime->wYear%100),pTime->Mon,0,0);
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_MCI)&&(pHisBuf->byDevType == MT_GRP))
	{
		if(pHData->dwTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= (pTime->Mon-1)*dwBlockLen;
		dwRc		= FileRead(&FR);
		if(dwRc||(pHData->dwTime != dwTime))
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevNo	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}
		pHisBuf->DataType	= MTP_MCI;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= MT_GRP;
	}
	if(byType == MTP_MM)//0--极值
		memcpy(pdwData,&pHData2[byGRPNo-1].MM[dwNo],sizeof(TMM2));
	else if(byType == MTP_STA)
	{//MTP_STA--统计量
		*pdwData	= pHData2[byGRPNo-1].Mins_Sta[dwNo];
		if(dwNo >= 3)
			*pdwData= pHData2[byGRPNo-1].DDOver[dwNo-3];
	}
	else
	{//电量
		*pdwData	= pHData2[byGRPNo-1].CI[dwNo];
	}
	SM_V(MPV_HIS);
	return TRUE;
}

void grpNvRam2File(void)
{//掉电数据处理
TGRPSData *p=gpGRPSData;
DWORD dwFileLen;
TFileWrite FW;
char szName[]=DATA_PATH"/NVRAM/GRPINFO.NVM";

	dwFileLen	= (DWORD)(&p->dwRamFileEnd)-(DWORD)(&p->dwImagicB);
	p->dwImagicB = IMAGIC_START;
	p->dwImagicE = IMAGIC_END;
	FW.iszName	 = szName;
	FW.idwOffset = 0;
	FW.idwBufLen = dwFileLen;
	FW.ipvBuf	 = p;
	FileWrite(&FW);
}

void grpWriteLeftDD(BYTE byGRPNo,long nLeftDD)
{
DWORD dwDD,dwCheckSum;
WORD wAddr=(byGRPNo-1)*EEPROM_LEFTDD_SIZE+EEPROM_GRPSTM;
BYTE Buf[EEPROM_LEFTDD_SIZE];
BYTE byI,byJ;

	dwDD	= (DWORD)(nLeftDD);
	Buf[3]	= HHBYTE(dwDD);
	Buf[2]	= HLBYTE(dwDD);
	Buf[1]	= LHBYTE(dwDD);
	Buf[0]	= LLBYTE(dwDD);
	dwCheckSum	= 0x6203;
	for(byI=0;byI<4;byI++)
		dwCheckSum	+= Buf[byI];
	Buf[5]	= LHBYTE(dwCheckSum);
	Buf[4]	= LLBYTE(dwCheckSum);

	for(byJ=0;byJ<2;byJ++)
	{//读主和备份校验数据
		wAddr=(byGRPNo-1)*EEPROM_LEFTDD_SIZE+EEPROM_GRPSTM+EEPROM_BAK_OFFSET*byJ;
		eepromWrite(wAddr,Buf,EEPROM_LEFTDD_SIZE);
	}
}

BOOL grpReadLeftDD(BYTE byGRPNo,long *pnLeftDD)
{
DWORD dwDD,dwCheckSum;
WORD wAddr;
BYTE Buf[EEPROM_LEFTDD_SIZE];
BYTE byI,byJ;

	for(byJ=0;byJ<2;byJ++)
	{//读主和备份校验数据
		wAddr=(byGRPNo-1)*EEPROM_LEFTDD_SIZE+EEPROM_GRPSTM+EEPROM_BAK_OFFSET*byJ;
		if(eepromRead(wAddr,EEPROM_LEFTDD_SIZE,Buf))
		{
			dwDD	= MDW(Buf[3],Buf[2],Buf[1],Buf[0]);
			dwCheckSum	= 0x6203;
			for(byI=0;byI<4;byI++)
				dwCheckSum	+= Buf[byI];
			if(dwCheckSum == MDW(0,0,Buf[5],Buf[4]))
			{
				*pnLeftDD	= (long)dwDD;
				return TRUE;
			}
		}
	}
	return FALSE;
}
