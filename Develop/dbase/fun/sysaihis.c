  ///////////////////////////////////////////////////////////////
//	文 件 名 :sysaihis.c
//	文件功能 :系统数据接口
//	作    者 : jjy
//	创建时间 : 2007年11月15日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//               
 //              
///////////////////////////////////////////////////////////////
#include "Flats.h"

void _sysSaveMAI2(DWORD dwTimeNow)
{
TSysData *p=gpSysData;
TSysMData *pHMData=(TSysMData*)pHisBuf->Buf; 
DWORD dwTime;
char iszName[]=DATA_PATH"/MONS/SYSTEM.MAI";
TFileWrite FW;
TTime Time;

	Min2Time(dwTimeNow,&Time);
	Time.Mon--;
	if(Time.Mon == 0)
	{
		Time.Mon	= 12;
		Time.wYear--;
	}
	dwTime	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
	if(dwTime == p->dwLastMSTM)
		return;
	SM_P(MPV_HIS);
	memcpy(pHMData,&p->MData,sizeof(TSysMData));
	pHMData->dwTime	= dwTime;
	FW.iszName	= iszName;
	FW.ipvBuf	= pHMData;
	FW.idwBufLen= sizeof(TSysMData);
	FW.idwOffset= (Time.Mon-1)*sizeof(TSysMData);
	FileWrite(&FW);
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	p->dwLastMSTM = dwTime; 
	SM_V(MPV_HIS);
	//清除一些统计数据
	memset(&p->MData,0,sizeof(TSysMData));	
	p->byAlmStatus &= ~BIT0;
}

static void _sysSaveDAI2(DWORD dwTimeNow)
{
TSysData *p=gpSysData;
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwBlockLen=sizeof(TSysDData);
DWORD dwOffset;
TSysDData *pHDData=(TSysDData*)pHisBuf->Buf; 
DWORD dwTime,dwTime2,dwTmp;
char iszName[]=DATA_PATH"/DAYS/SYSTEM.DAI";
TFileWrite FW;
WORD wIdx=0,wJ=0;

	dwTime	= (dwTimeNow/1440)*1440;
	if(p->dwLastDSTM > dwTime)			//时间向前修正了,将当前值保存一下
		p->dwLastDSTM = dwTime - 1440; 
	dwTmp = (dwTime - p->dwLastDSTM);
	if(dwTmp < 1440)
		return;
	p->byAlmStatus &= ~BIT1;			//电池欠压一天上报一次
	if((dwTmp > 1440) && (dwTmp/1440 < DAYS_SAVE))
	{//跳过时间超过1天
		dwTime2	= p->dwLastDSTM+1440;
		dwOffset = ((dwTime2/1440)%DAYS_SAVE)*dwBlockLen;
		SM_P(MPV_HIS);
		memcpy(pHDData,&p->DData,sizeof(TSysDData));
		pHDData->dwTime	= dwTime2;
		FW.iszName	= iszName;
		FW.ipvBuf	= pHDData;
		FW.idwBufLen= dwBlockLen;
		FW.idwOffset= dwOffset;
		FileWrite(&FW);
		SM_V(MPV_HIS);
	}
	dwOffset = ((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
	SM_P(MPV_HIS);
	memcpy(pHDData,&p->DData,sizeof(TSysDData));
	pHDData->dwTime	= dwTime;
	FW.iszName	= iszName;
	FW.ipvBuf	= pHDData;
	FW.idwBufLen= dwBlockLen;
	FW.idwOffset= dwOffset;
	FileWrite(&FW);
	pHisBuf->DataType	= 0xFF;
	pHisBuf->byDevNo	= 0xFF;
	pHisBuf->byDevType	= 0xFF;
	SM_V(MPV_HIS);
	p->dwLastDSTM	= dwTime;
	//清除日统计数据
	memset(&p->DData,0,sizeof(TSysDData));
	_sysSaveMAI2(dwTime);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_SaveAI
//	函数功能 : 数据存贮接口
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月7日
//	返 回 值 : void
//	参数说明 : DWORD dwTimeNow
///////////////////////////////////////////////////////////////
void sys_SaveAI(DWORD dwTimeNow)
{
TSysData *p=gpSysData;
TTime Time;
	//存贮时间有效性检查
	if(p->dwLastDSTM == 0)
	{
		p->dwLastDSTM	= (dwTimeNow/1440)*1440;
	}
	if(p->dwLastMSTM == 0)
	{
		Min2Time(dwTimeNow,&Time);
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.Mon	= 12;
			Time.wYear--;
		}
		p->dwLastMSTM	= MDW((BYTE)(Time.wYear%100),Time.Mon,0,0);
	}
	//存贮日冻结数据
	_sysSaveDAI2(dwTimeNow);
}

/**************************************************************
 *	函 数 名 : sys_ReadHisDStaMM
 *	函数功能 : 日冻结数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月11日
 *	返 回 值 : BOOL
 *	参数说明 : TTime *pTime,
//				DWORD dwNo,
//0供电时间，1复位次数，2月电控跳闸次数
//3购电控跳闸次数，4--功控跳闸次数，5遥控跳闸次数
//6停电时间、7停电次数,8日流量统计,9登录次数，10掉线次数
//				DWORD *pData
**************************************************************/

BOOL sys_ReadHisDStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData)	
{
DWORD dwTime=(Time2Min(pTime)/1440)*1440+1440;
DWORD dwBlockLen=sizeof(TSysDData);
DWORD dwOffset=((dwTime/1440)%DAYS_SAVE)*dwBlockLen;
TSysData *p=gpSysData;
TSysDData *pHDData=(TSysDData*)pHisBuf->Buf; 
TFileRead FR;
char iszName[]=DATA_PATH"/DAYS/SYSTEM.DAI";
BOOL bExist=FALSE;
DWORD dwRc;

	if(p->dwLastDSTM < dwTime)
		return FALSE;
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_DAISTA)
		&&(pHisBuf->byDevType == MT_SYS))
	{
		if(pHDData->dwTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHDData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= dwOffset;
		dwRc		= FileRead(&FR);
		if(dwRc || (pHDData->dwTime != dwTime))
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevNo	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}	
		pHisBuf->DataType	= MTP_DAISTA;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= MT_SYS;
	}
	switch(byType)
	{
	case MTP_STA:
		memcpy(pData,&pHDData->Sta[dwNo],4); 
		break;
	case MTP_MM:
		memcpy(pData,&pHDData->MM[dwNo],sizeof(TMM2));
		break;
	case MTP_PF:
		memcpy(pData,&pHDData->PowerFactor[dwNo][0],10*sizeof(DWORD));
		break;		
	default:
		break;
	}
	SM_V(MPV_HIS);
	return TRUE;	
}

/**************************************************************
 *	函 数 名 : sys_ReadMStaMM
 *	函数功能 : 读月数据
 *	处理过程 : 
 *	备    注 : 处理取日冻结时间是上一天还是当前
 *	作    者 : 张东
 *	时    间 : 2016年1月25日 
 *	返 回 值 : BOOL
 *	参数说明 : TTime *pTime,
//				DWORD dwNo,
//				DWORD *pData
**************************************************************/
BOOL sys_ReadDStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData)	
{
DWORD dwTime,dwInterval = 0;
TTime Time;

#if(HIS_ST_SAVETIME == YES)	
	dwInterval = 1440;
#endif
	dwTime = Time2Min(pTime)-dwInterval;
	Min2Time(dwTime,&Time);
	return sys_ReadHisDStaMM(byType,&Time,dwNo,pData);
}


/**************************************************************
 *	函 数 名 : sys_ReadHisMStaMM
 *	函数功能 : 读月数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月11日
 *	返 回 值 : BOOL
 *	参数说明 : TTime *pTime,
//				DWORD dwNo,
//0供电时间，1复位次数，2月电控跳闸次数
//3购电控跳闸次数，4--功控跳闸次数，5遥控跳闸次数
//6停电时间、7停电次数,8日流量统计,9登录次数，10掉线次数
//				DWORD *pData
**************************************************************/
BOOL sys_ReadHisMStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData)	
{
DWORD dwTime;
DWORD dwBlockLen=sizeof(TSysMData);
TSysData *p=gpSysData;
TSysMData *pHMData=(TSysMData*)pHisBuf->Buf; 
TFileRead FR;
char iszName[]=DATA_PATH"/MONS/SYSTEM.MAI";
BOOL bExist=FALSE;
DWORD dwRc;
/*BYTE byMon,byYear;

	if(pTime->Mon == 1)
	{
		byMon = 12;
		byYear= (pTime->wYear-1)%100;
	}
	else
	{
		byMon  = (byMon-1);
		byYear = pTime->wYear%100;
	}
	dwTime		= MDW(byYear,byMon,0,0);*/
	dwTime		= MDW((BYTE)(pTime->wYear%100),pTime->Mon,0,0);
	if(p->dwLastMSTM < dwTime)
		return FALSE;
	SM_P(MPV_HIS);
	if((pHisBuf->DataType == MTP_MAISTA)
		&&(pHisBuf->byDevType == MT_SYS))
	{
		if(pHMData->dwTime == dwTime)
			bExist	= TRUE;
	}
	if(!bExist)
	{
		FR.iszName	= iszName;
		FR.ipvBuf	= pHMData;
		FR.idwBufLen= dwBlockLen;
		FR.idwOffset= (pTime->Mon-1)*dwBlockLen;
//		FR.idwOffset= (byMon-1)*dwBlockLen;
		dwRc		= FileRead(&FR);
		if(dwRc || (pHMData->dwTime != dwTime))
		{
			pHisBuf->DataType	= 0xFF;
			pHisBuf->byDevNo	= 0xFF;
			pHisBuf->byDevType	= 0xFF;
			SM_V(MPV_HIS);
			return FALSE;
		}	
		pHisBuf->DataType	= MTP_MAISTA;
		pHisBuf->byDevNo	= 0xFF;
		pHisBuf->byDevType	= MT_SYS;
	}
	switch(byType)
	{
	case MTP_STA:
		memcpy(pData,&pHMData->Sta[dwNo],4); 
		break;
	case MTP_MM:
		memcpy(pData,&pHMData->MM[dwNo],sizeof(TMM2));
		break;
	case MTP_PF:
		memcpy(pData,&pHMData->PowerFactor[dwNo],10*sizeof(DWORD)); 
		break;		
	default:
		break;
	}
	SM_V(MPV_HIS);
	return TRUE;	
}

/**************************************************************
 *	函 数 名 : sys_ReadMStaMM
 *	函数功能 : 读月数据
 *	处理过程 : 
 *	备    注 : 处理取日冻结时间是上一天还是当前
 *	作    者 : 张东
 *	时    间 : 2016年1月25日 
 *	返 回 值 : BOOL
 *	参数说明 : TTime *pTime,
//				DWORD dwNo,
//				DWORD *pData
**************************************************************/
BOOL sys_ReadMStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData)	
{
TTime Time;
	
	memcpy(&Time,pTime,sizeof(TTime));
#if(HIS_ST_SAVETIME == YES)
	if(Time.Mon == 1)
	{
		Time.Mon = 12;
		Time.wYear -- ;
	}
	else
		Time.Mon -- ;
#endif
	return sys_ReadHisMStaMM(byType,&Time,dwNo,pData); //..zsm 20160507 
}

