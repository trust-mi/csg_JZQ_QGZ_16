 ///////////////////////////////////////////////////////////////
//	文 件 名 :gydbase.c
//	文件功能 :有关规约基类内数据库的一些操作
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :电能(0.001kwh)
//			  电压(0.01V),电流(0.001A),有功(0.1w),无功(0.1var),功率因素(0.01%)	
//	历史记录：  
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"

///////////////////////////////////////////////////////////////
//	函 数 名 : GetMP
//	函数功能 : 获取当前所处理的测量点
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetMP(void)
{
TGy *p=(TGy *)GethGy();

	if(INVALID(p))
		return 0xFFFF;
	if((NULLP==p->pDI)||(p->wMPNum == 0))
		return 0xFFFF;
	return p->pDI->wMPNo;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetBCFrzDays
//	函数功能 : 当前端口补采天数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月21日
//	返 回 值 : BYTE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BYTE GetBCFrzDays(void)
{
TPort *pPort=(TPort *)GethPort();

	if(NULLP != pPort)
		return mpGetBCFrzDays(pPort->byPhyNo);
	return 1;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WriteDD
//	函数功能 : 向当前设备中写入电度数据
//	处理过程 : 
//	备    注 : 单位(0.001kwh)
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,电度序号0~4正有、5~9反有、10~14正无、15~19反无
//20~39 1~4象限无功、40~42A~C相正有、43~45A~C反有、46~48A~C相正无、49~51A~C反无	、52铜损、53铁损,54剩余电度	55-64组合有功					
//				DWORD dwValue 电度值
///////////////////////////////////////////////////////////////
void WriteDD(DWORD dwNo,DWORD dwValue)
{
WORD wMPNo=GetMP();

	if((dwNo >= MAX_DD_NUM)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteCI(wMPNo,dwNo,dwValue);
}

void WriteDayDD(BYTE byLastDays,DWORD dwNo,DWORD dwValue)
{//写x日冻结电度
WORD wMPNo=GetMP();

	if((dwNo >= MAX_DD_NUM)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteDayCI(byLastDays,wMPNo,dwNo,dwValue);
	SetRxFrzFlag(wMPNo);
}

void WriteMonDD(DWORD dwNo,DWORD dwValue)
{//写上月电度
WORD wMPNo=GetMP();

	if((dwNo >= MAX_DD_NUM)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteMCI(wMPNo,dwNo,dwValue);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WriteYC
//	函数功能 : 向当前设备写入遥测值
//	处理过程 : 
//	备    注 : 单位:电压(0.01V),电流(0.001A),有功(0.1w),无功(0.1var),功率因素(0.01%),相位角(0.01)
//	备    注 : 0~2A~C电压、3~5A~C电流、6~9总及A~C有、10~13无功率、14~17总及A~C功率因素、
//				18零序电流、19~21A~C电压相位角、22~24A~C电流相位角、25~28视在功率、29-频率 30~33 15分钟平均功率
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,遥测序号
//				int nValue 遥测什值
///////////////////////////////////////////////////////////////
void  WriteYC(DWORD dwNo,long nValue)
{
WORD wMPNo=GetMP();

	if((dwNo> 29) 
		|| ((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteAI(wMPNo,dwNo,nValue);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WriteXL
//	函数功能 : 写需量数据
//	处理过程 : 
//	备    注 : 目前支持正反有无功
//	作    者 : jiangjy
//	时    间 : 2015年4月8日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,
//				TXL *pXL
///////////////////////////////////////////////////////////////
void  WriteXL(DWORD dwNo,TXL *pXL)
{
WORD wMPNo=GetMP();

	if((dwNo >= 20)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteXL(wMPNo,dwNo,pXL);
}

void WriteDayXL(DWORD dwNo,TXL *pXL)
{//上日需量冻结数据
WORD wMPNo=GetMP();

	if((dwNo >= 20)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteDayXL(wMPNo,dwNo,pXL);
}

void  WriteMonXL(DWORD dwNo,TXL *pXL)
{//更新上月需量数据
WORD wMPNo=GetMP();

	if((dwNo>=20)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteMonXL(wMPNo,dwNo,pXL);
}

/**************************************************************
 *	函 数 名 : WriteDX
 *	函数功能 : 保存断相数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月16日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo,0~3--断相次数,4~~7断相累计时间(分)
//				8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数)
//				DWORD dwVal
**************************************************************/
void WriteDX(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();
	
	if((dwNo > 15)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteDx(wMPNo,dwNo,dwVal);
}

/**************************************************************
 *	函 数 名 : WriteSYL
 *	函数功能 : 保存断相数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : 
 *	时    间 : 2007年11月16日
 *	返 回 值 : void
 *	参数说明 : 
	//0-2失压累计时间、3-6失压累计电量	
	//7-9失流累计时间、10-13失流累计电量
	//14-17失压总ABC次数18总累计时间19-22失流总ABC次数23失流总时间
**************************************************************/
#if(MT_MODULE == MT_DF6203_FK || MT_MODULE == MT_DF6204)
void WriteSYL(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();
	
	if((dwNo > 23)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	if(dwNo<=13)
		dwNo += 15;
	else
		dwNo += 61;
	mpWriteDxSySl(wMPNo,dwNo,dwVal);
}
#endif
/**************************************************************
 *	函 数 名 : WriteOther
 *	函数功能 : 写表一些其他数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月16日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo, 0--最近一次编程时间、1--最近一次编程次数
//				2--最近一次需量清零时间、3--最近一次需量清零次数
//				4--电表状态字，5--电网状态字，6--电表时间(相对于2000年的秒数)
//				7--电池工作时间,8--周休日状态字,9--剩余电量、10~16新645规约电表状态字
//				17--电表清零时间(相对于2000年的秒数)，18-电表清零次数
//				19-电表事件清零时间(相对于2000年的秒数)，20-电表事件清零次数
//				21-电表最近校时时间(相对于2000年的秒数)，22-电表校时次数,23-电表校时前时间(相对于2000年的秒数)
//				24-时段表编程总次数，25-最近一次时段表编程时间 26~28 ABC过压总次数 29~31 详见E1009D00中T1/T2/T3
//				DWORD dwVal
**************************************************************/
void WriteOther(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();

	if((dwNo > 31)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteOther(wMPNo,dwNo,dwVal);
}

/**************************************************************
 *	函 数 名 : WriteMeterCfg
 *	函数功能 : 写电表的配置参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月16日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo,0--自动抄表日,1~2--有无功脉冲常数,(3~10)--时段参数,
 //					11--有功起始电度,12--无功起始电度 13 自动抄表日2  14 自动抄表日3，15~16电能表互感器变更
 //				DWORD dwVal
**************************************************************/
void WriteMeterCfg(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();

	if((dwNo > 16)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteMetCfg(wMPNo,dwNo,dwVal);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WriteAIEx
//	函数功能 : 写扩充遥测数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月23日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,0~1,A相失压次数、时间,...,6~7A相失流次数、时间,...,
//					12~13A相潮流反向次数、时间...16~17C相潮流反向次数、时间
//				DWORD dwAI
///////////////////////////////////////////////////////////////
void WriteAIEx(DWORD dwNo,DWORD dwAI)
{
WORD wMPNo=GetMP();

	if((dwNo >= 18)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWriteAIEx(wMPNo,dwNo,dwAI);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : WritePre
//	函数功能 : 向当前设备中写入预付费
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,0 状态、1(上1次)合闸发生时刻 2跳闸发生时刻 3上1次总购电数、4(当前)剩余金额、
// 5上1次累计购电金额、6(当前)透支金额 7 空闲
// 8开盖次数、9最近一次开盖时间
// 10时段编程次数、11最近一次时段编程时间  23 当前组合有功总 尖 峰 平 谷
///////////////////////////////////////////////////////////////
void WritePre(DWORD dwNo,DWORD dwValue)
{
WORD wMPNo=GetMP();

	if((dwNo >= MAX_PREPAID_NUM) || ((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	mpWritePrepaid(wMPNo,dwNo,dwValue);
}

BOOL ReadPre(DWORD dwNo,DWORD *pValue)
{
WORD wMPNo=GetMP();

	if((dwNo >= MAX_PREPAID_NUM)||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return FALSE;
	return mpReadPrepaid(wMPNo,dwNo,pValue);
}

/******************************************************************
//	函 数 名 : WriteOpen
//	函数功能 : 
//	处理过程 : 
//	备    注 : 含扩展参数（开盖时电能）
//	作    者 : myk
//	时    间 : 2013年2月24日
//	返 回 值 : void
//0-尾盖打开次数,最近一次尾盖打开时间(相对于2000/1/1的秒数),尾盖打开结束时间
//1-开表盖次数,最近一次开表盖时间(相对于2000/1/1的秒数),开表盖结束时间
//2-磁场干扰次数,最近一次干扰时间(相对于2000/1/1的秒数),最近一次结束干扰时间
//	参数说明 : 
******************************************************************/
void  WriteOpen(DWORD dwNo,BYTE byNo,DWORD *pdwData,DWORD *pPara)
{
WORD wMPNo=GetMP();

	if((dwNo > 2)||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;

	mpWriteOpen(wMPNo,dwNo,byNo,pdwData,pPara);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : WritePre
//	函数功能 : 向当前设备中写入停上电
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : 0 停电次数 1 停电时间 2 上电时间
///////////////////////////////////////////////////////////////
void WriteStopPower(DWORD *pdwValue)
{
WORD wMPNo=GetMP();

	if(((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;

//.	mpWrieTDSysData(wMPNo,pdwValue);
}

DWORD ReadMPStopPower(WORD wMPNo,DWORD dwNo,DWORD *pdwVal)
{
	if((dwNo > 3)||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return FALSE;

//.	return	mpReadTDSysData(wMPNo,dwNo,pdwVal);
	return FALSE;
}

void WriteZBEvent(DWORD dwNo,DWORD *pdwData,DWORD *pPara)
{
#if(MD_GB2008)
WORD wMPNo=GetMP();

	if((dwNo > 3)||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;

	mpWriteZBEvent(wMPNo,dwNo,pdwData,pPara);
#endif
}

/**************************************************************
 *	函 数 名 : WriteSy
 *	函数功能 : 保存失压数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月16日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo,
//				0--最近一次失压起始时间(相对于2000年秒数),1--最近一次失压结束时间(相对于2000年秒数)
//				DWORD dwVal
**************************************************************/
void WriteSy(DWORD dwNo,DWORD *pdwVal)
{
#if(MUSER == MAR_BEI_JING)
WORD wMPNo=GetMP();
	
	if(dwNo > 1)
		return;
	mpWriteSy(byMPNo,dwNo,pdwVal);
#endif
}



#if(MUSER == MAR_BEI_JING)
void WriteDX_BJ(DWORD dwNo,DWORD dwVal,long *pValue )
{
WORD wMPNo=GetMP();
	
	if(dwNo > 15)
		return;
	mpWriteDx_BJ(byMPNo,dwNo,dwVal,pValue);
}
#endif

void WriteHGQBB(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();

	if (((dwNo !=0) && (dwNo != 1)) || (wMPNo >= MAX_MP_NUM))
		return;
//.	mpWriteData_SD(wMPNo,dwNo,dwVal);	
}

void WriteMetPowOFFCount_SD(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();

	if ((dwNo != 2) || (wMPNo >= MAX_MP_NUM))
		return;
//.	mpWriteData_SD(wMPNo,dwNo,dwVal);
}

void WriteSY_SD(DWORD dwNo,DWORD dwVal)
{
WORD wMPNo=GetMP();
	if ((dwNo != 3) || (wMPNo >= MAX_MP_NUM))
		return;
//.	mpWriteData_SD(wMPNo,dwNo,dwVal);
}


DWORD ReadMPDx(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData)
{
BYTE byI,byNum=0;
DWORD dwNo=dwStartNo,dwRc=dwFlag;
TMP *pMP=pGetMP(wMPNo);

	if(!mp_IsValid(wMPNo))
		return 0;
	if((pMP->byType != MP_METER)&&(pMP->byType != MP_SAMPLE))
		return 0;
	for(byI=0;byI<32;byI++,dwNo++)
	{
		if((dwFlag & (1<<byI)) == 0)
			continue;
		if(dwNo >= 16)
			dwRc	&= ~(1<<byI);
		if(!mpReadDx(wMPNo,dwNo,&pData[byNum]))
			dwRc	&= ~(1<<byI);
		else
			byNum++;
	}
	return dwRc;
}




/**************************************************************
 *	函 数 名 : ReadMPDHXL
 *	函数功能 : 日冻结需量
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月20日
 *	返 回 值 : DWORD
 *	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwStartNo,
//				DWORD dwFlag,
//				TXL *pXL
**************************************************************/
DWORD ReadMPDHXL(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TXL *pXL)
{
DWORD dwRc=dwFlag;
DWORD dwNo=dwStartNo;
BYTE byI,byNum=0;
TMP *pMP=pGetMP(wMPNo);

	if((pMP->byValid == 0)||(wMPNo >= MAX_MP_NUM))
		return 0;
	for(byI=0;byI<32;byI++,dwNo++)
	{
		if(dwFlag & (1<<byI))
		{
			if(!mpReadDData(wMPNo,MTP_XL,pTime,dwNo,(DWORD *)&pXL[byNum]))
				dwRc	&= ~(1<<byI);
			else
				byNum++;
		}
	}
	return dwRc;	
}

/**************************************************************
 *	函 数 名 : ReadMPMHXL
 *	函数功能 : 月冻结需量(采集器)
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月20日
 *	返 回 值 : DWORD
 *	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwStartNo,
//				DWORD dwFlag,
//				TXL *pXL
**************************************************************/
DWORD ReadMPMHXL(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TXL *pXL)
{
DWORD dwRc=dwFlag;
DWORD dwNo=dwStartNo;
BYTE byI,byNum=0;
TMP *pMP=pGetMP(wMPNo);

	if((pMP->byValid == 0)||(wMPNo >= MAX_MP_NUM))
		return 0;
	for(byI=0;byI<32;byI++,dwNo++)
	{
		if(dwFlag & (1<<byI))
		{
			if(!mpReadMData(wMPNo,MTP_XL,pTime,dwNo,(DWORD*)&pXL[byNum]))
				dwRc	&= ~(1<<byI);
			else
				byNum++;
		}
	}
	return dwRc;	
}

void WriteDL(WORD wNo,DWORD dwData)
{
WORD wMPNo=GetMP();

	if(wNo>4||wMPNo>MAX_MP_NUM)
		return;
//.	mpWriteDLInfo(wMPNo,wNo,dwData);
}

DWORD ReadMetPrepaid(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData)
{
	return 0;
}

/////////////////////////////////////////////////////////////////////////////////////
//2015.01.21 zsm 增加读取内核编译的年月日 以区分内核版本，年-硬件年 月-硬件月  日-硬件日  09F01  专变日没有用
const char *list_mon[] = {"Jua ","Feb ","Mar ","Apr ","May ","Jun ","Jul ","Aug ","Sep ","Oct ","Nov ","Dec "};
int getMonth(char *str_mon)
{   
	int month = 0;
	int i = 0;
    for(i=0; i<12; i++)
    {
        if(strstr(str_mon, list_mon[i]) > 0)
        {
            month = i+1;
            return month;
        }
    }
    return month;  
}  
BYTE KernelVerRead(BYTE byFlag)
{
#if(MOS_LINUX)
	TFileRead FR;
	char iszNameK[50]="/proc/version";
	char BufK[100],BufK2[100];
	char verCmd[100];
	int mon = 0;
	int day = 0;
	int Year = 0;
	
	memset(BufK2,0,100);
	FR.iszName		= iszNameK;
	FR.idwOffset	= 50;
	FR.idwBufLen	= 90;
	FR.ipvBuf		= BufK2;
	if(FileRead(&FR) == 0)
	{
		memset(verCmd,0,100);
		mon = getMonth(BufK2);
		memset(verCmd,0,100);
		if(mon<1||mon>12)
			mon=12;
		GetMiddleStr(BufK2,list_mon[mon-1]," ",verCmd);
		day = a2i(verCmd,2);
		memset(verCmd,0,100);
		GetMiddleStr(BufK2,"CST 20","\n",verCmd);
		Year = a2i(verCmd,2);
		if(byFlag==0)
			return (BYTE)day;   //..返回日
		else if(byFlag==1)
			return (BYTE)mon;	//..返回月
		else 
			return (BYTE)Year;	//..返回年
	}	
#endif
	return 0;
}
extern void mpSetRxDFrzFlag(BYTE byPortNo,WORD wMPNo);
void SetRxFrzFlag(WORD wMPNo)
{
TPort *pPort=(TPort *)GethPort();

	mpSetRxDFrzFlag(pPort->byPhyNo,wMPNo);
}

void mpWriteMetDiffInfo(WORD wMPNo,DWORD dwNo,DWORD dwSec,BYTE byFlag)
{
	TVar *pVar = &Var;
	if((dwNo > 2)
		||((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM))
		return;
	if(dwNo == 0)
	{
		pVar->byRecTimeFlag = byFlag;
		memset(pVar->dwDiffTemp,0,sizeof(pVar->dwDiffTemp));
	}
	if(byFlag == pVar->byRecTimeFlag)
	{
		pVar->dwDiffTemp[dwNo] = dwSec;
		if(dwNo == 2)
		{
			mpWriteOther(wMPNo,29,pVar->dwDiffTemp[0]);
			mpWriteOther(wMPNo,30,pVar->dwDiffTemp[1]);
			mpWriteOther(wMPNo,31,pVar->dwDiffTemp[2]);
			memset(pVar->dwDiffTemp,0,sizeof(pVar->dwDiffTemp));
			pVar->byRecTimeFlag = 0;
		}
	}
}
