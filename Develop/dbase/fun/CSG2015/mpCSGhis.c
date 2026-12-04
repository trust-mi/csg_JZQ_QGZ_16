///////////////////////////////////////////////////////////////
//	文 件 名 :mpCSGhis.c
//	文件功能 :南网专用历史数据
//	作    者 : jiangjy
//	创建时间 : 2015年4月14日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)

BOOL IsAutoFrzTime(DWORD dwTimeMins)
{//是否是自动抄表日时间点
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGReadHisDHg
//	函数功能 : 读历史日冻结合格率数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月29日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwNo,0-总 A、B、C
//				BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL mpCSGReadHisDHg(WORD wMPNo,TTime *pTime,DWORD dwNo,BYTE *pBuf)
{//读历史日冻结合格率
DWORD adwOther[4]={0};
TMM MM[3]={0};
DWORD dwTmp,dwTmp2,dwTmp3;
BYTE byI;
TTime Time;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);

	if(NULLP == pCfg)
		return FALSE;
	if(dwNo == 0)
	{
		//电压监测时间	
		mpReadDData(wMPNo,MTP_STA,pTime,41,&adwOther[0]);
		dwTmp	= DWBin2Bcd(adwOther[0]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{
			mpReadDData(wMPNo,MTP_STA,pTime,42,&adwOther[1]);
			dwTmp2	= ((adwOther[1]*10000)/adwOther[0]);
			dwTmp3	= 10000-dwTmp2;
			dwTmp2	= DWBin2Bcd(dwTmp2);
		}
		else
		{
			dwTmp2	= 0x10000;
			dwTmp3	= 0;
		}	
		pBuf[3]	= LLBYTE(dwTmp2);
		pBuf[4]	= LHBYTE(dwTmp2);
		pBuf[5]	= HLBYTE(dwTmp2);
		//超限率
		dwTmp3	= DWBin2Bcd(dwTmp3);
		pBuf[6]	= LLBYTE(dwTmp3);
		pBuf[7]	= LHBYTE(dwTmp3);
		pBuf[8]	= HLBYTE(dwTmp3);
		//越上限、下限时间
		mpReadDData(wMPNo,MTP_STA,pTime,43,&adwOther[2]);
		dwTmp	= DWBin2Bcd(adwOther[2]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		mpReadDData(wMPNo,MTP_STA,pTime,44,&adwOther[3]);
		dwTmp	= DWBin2Bcd(adwOther[3]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		mpReadDData(wMPNo,MTP_MM,pTime,0,(DWORD*)&MM[0]);
		mpReadDData(wMPNo,MTP_MM,pTime,1,(DWORD*)&MM[1]);
		mpReadDData(wMPNo,MTP_MM,pTime,2,(DWORD*)&MM[2]);
		if(MM[0].dwValue >= MM[1].dwValue)
		{
			if(MM[0].dwValue >= MM[2].dwValue)
				byI	= 0;
			else
				byI	= 2;
		}
		else if(MM[1].dwValue >= MM[2].dwValue)
			byI	= 1;
		else
			byI	= 2;
		dwTmp	= DWBin2Bcd(MM[byI].dwValue/10);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(MM[byI].Time.Min);
		pBuf[18]= Bin2Bcd(MM[byI].Time.Hour);
		pBuf[19]= Bin2Bcd(MM[byI].Time.Day);
		pBuf[20]= Bin2Bcd(MM[byI].Time.Mon);
		//最小电压
		mpReadDData(wMPNo,MTP_MM,pTime,3,(DWORD*)&MM[0]);
		mpReadDData(wMPNo,MTP_MM,pTime,4,(DWORD*)&MM[1]);
		mpReadDData(wMPNo,MTP_MM,pTime,5,(DWORD*)&MM[2]);
		if(MM[0].dwValue >= MM[1].dwValue)
		{
			if(MM[0].dwValue >= MM[2].dwValue)
				byI	= 0;
			else
				byI	= 2;
		}
		else if(MM[1].dwValue >= MM[2].dwValue)
			byI	= 1;
		else
			byI	= 2;
		dwTmp	= DWBin2Bcd(MM[byI].dwValue/10);
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(MM[byI].Time.Min);
		pBuf[24]= Bin2Bcd(MM[byI].Time.Hour);
		pBuf[25]= Bin2Bcd(MM[byI].Time.Day);
		pBuf[26]= Bin2Bcd(MM[byI].Time.Mon);
	}
	else if(dwNo <= 3)
	{	//电压监测时间
		mpReadDData(wMPNo,MTP_STA,pTime,52+dwNo,&adwOther[0]);
		mpReadDData(wMPNo,MTP_STA,pTime,46+dwNo,&adwOther[1]);
		mpReadDData(wMPNo,MTP_STA,pTime,49+dwNo,&adwOther[2]);
		dwTmp	= DWBin2Bcd(adwOther[0]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{			
			dwTmp3	= (((adwOther[1]+adwOther[2])*10000)/adwOther[0]);
			if(dwTmp3 > 10000)
				dwTmp3 = 10000;
			dwTmp2	= 10000-dwTmp3;
			dwTmp2	= DWBin2Bcd(dwTmp2);
		}
		else
		{
			dwTmp2	= 0x10000;
			dwTmp3	= 0;
		}	
		pBuf[3]	= LLBYTE(dwTmp2);
		pBuf[4]	= LHBYTE(dwTmp2);
		pBuf[5]	= HLBYTE(dwTmp2);
		//超限率
		dwTmp3	= DWBin2Bcd(dwTmp3);
		pBuf[6]	= LLBYTE(dwTmp3);
		pBuf[7]	= LHBYTE(dwTmp3);
		pBuf[8]	= HLBYTE(dwTmp3);
		//越上限、下限时间
		dwTmp	= DWBin2Bcd(adwOther[1]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		dwTmp	= DWBin2Bcd(adwOther[2]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		mpReadDData(wMPNo,MTP_MM,pTime,dwNo-1,(DWORD*)&MM[0]);
		mpReadDData(wMPNo,MTP_MM,pTime,dwNo+2,(DWORD*)&MM[1]);
		dwTmp	= DWBin2Bcd(MM[0].dwValue/10);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(MM[0].Time.Min);
		pBuf[18]= Bin2Bcd(MM[0].Time.Hour);
		pBuf[19]= Bin2Bcd(MM[0].Time.Day);
		pBuf[20]= Bin2Bcd(MM[0].Time.Mon);
		//最小电压
		dwTmp	= DWBin2Bcd(MM[1].dwValue/10);
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(MM[1].Time.Min);
		pBuf[24]= Bin2Bcd(MM[1].Time.Hour);
		pBuf[25]= Bin2Bcd(MM[1].Time.Day);
		pBuf[26]= Bin2Bcd(MM[1].Time.Mon);
	}
	return TRUE;
}

BOOL mpCSGReadHisMHg(WORD wMPNo,TTime *pTime,DWORD dwNo,BYTE *pBuf)
{//读历史月冻结合格率
DWORD adwOther[4]={0};
TMM MM[3]={0};
DWORD dwTmp,dwTmp2,dwTmp3;
BYTE byI;
TTime Time;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);

	if(NULLP == pCfg)
		return FALSE;
	if(dwNo == 0)
	{
		//电压监测时间	
		mpReadMData(wMPNo,MTP_STA,pTime,41,&adwOther[0]);
		dwTmp	= DWBin2Bcd(adwOther[0]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{
			mpReadMData(wMPNo,MTP_STA,pTime,42,&adwOther[1]);
			dwTmp2	= ((adwOther[1]*10000)/adwOther[0]);
			dwTmp3	= 10000-dwTmp2;
			dwTmp2	= DWBin2Bcd(dwTmp2);
		}
		else
		{
			dwTmp2	= 0x10000;
			dwTmp3	= 0;
		}	
		pBuf[3]	= LLBYTE(dwTmp2);
		pBuf[4]	= LHBYTE(dwTmp2);
		pBuf[5]	= HLBYTE(dwTmp2);
		//超限率
		dwTmp3	= DWBin2Bcd(dwTmp3);
		pBuf[6]	= LLBYTE(dwTmp3);
		pBuf[7]	= LHBYTE(dwTmp3);
		pBuf[8]	= HLBYTE(dwTmp3);
		//越上限、下限时间
		mpReadMData(wMPNo,MTP_STA,pTime,43,&adwOther[2]);
		dwTmp	= DWBin2Bcd(adwOther[2]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		mpReadMData(wMPNo,MTP_STA,pTime,44,&adwOther[3]);
		dwTmp	= DWBin2Bcd(adwOther[3]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		mpReadMData(wMPNo,MTP_MM,pTime,0,(DWORD*)&MM[0]);
		mpReadMData(wMPNo,MTP_MM,pTime,1,(DWORD*)&MM[1]);
		mpReadMData(wMPNo,MTP_MM,pTime,2,(DWORD*)&MM[2]);
		if(MM[0].dwValue >= MM[1].dwValue)
		{
			if(MM[0].dwValue >= MM[2].dwValue)
				byI	= 0;
			else
				byI	= 2;
		}
		else if(MM[1].dwValue >= MM[2].dwValue)
			byI	= 1;
		else
			byI	= 2;
		dwTmp	= DWBin2Bcd(MM[byI].dwValue/10);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(MM[byI].Time.Min);
		pBuf[18]= Bin2Bcd(MM[byI].Time.Hour);
		pBuf[19]= Bin2Bcd(MM[byI].Time.Day);
		pBuf[20]= Bin2Bcd(MM[byI].Time.Mon);
		//最小电压
		mpReadMData(wMPNo,MTP_MM,pTime,3,(DWORD*)&MM[0]);
		mpReadMData(wMPNo,MTP_MM,pTime,4,(DWORD*)&MM[1]);
		mpReadMData(wMPNo,MTP_MM,pTime,5,(DWORD*)&MM[2]);
		if(MM[0].dwValue >= MM[1].dwValue)
		{
			if(MM[0].dwValue >= MM[2].dwValue)
				byI	= 0;
			else
				byI	= 2;
		}
		else if(MM[1].dwValue >= MM[2].dwValue)
			byI	= 1;
		else
			byI	= 2;
		dwTmp	= DWBin2Bcd(MM[byI].dwValue/10);
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(MM[byI].Time.Min);
		pBuf[24]= Bin2Bcd(MM[byI].Time.Hour);
		pBuf[25]= Bin2Bcd(MM[byI].Time.Day);
		pBuf[26]= Bin2Bcd(MM[byI].Time.Mon);
	}
	else if(dwNo <= 3)
	{	//电压监测时间
		mpReadMData(wMPNo,MTP_STA,pTime,52+dwNo,&adwOther[0]);
		mpReadMData(wMPNo,MTP_STA,pTime,46+dwNo,&adwOther[1]);
		mpReadMData(wMPNo,MTP_STA,pTime,49+dwNo,&adwOther[2]);
		dwTmp	= DWBin2Bcd(adwOther[0]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{			
			dwTmp3	= (((adwOther[1]+adwOther[2])*10000)/adwOther[0]);
			if(dwTmp3 > 10000)
				dwTmp3 = 10000;
			dwTmp2	= 10000-dwTmp3;
			dwTmp2	= DWBin2Bcd(dwTmp2);
		}
		else
		{
			dwTmp2	= 0x10000;
			dwTmp3	= 0;
		}	
		pBuf[3]	= LLBYTE(dwTmp2);
		pBuf[4]	= LHBYTE(dwTmp2);
		pBuf[5]	= HLBYTE(dwTmp2);
		//超限率
		dwTmp3	= DWBin2Bcd(dwTmp3);
		pBuf[6]	= LLBYTE(dwTmp3);
		pBuf[7]	= LHBYTE(dwTmp3);
		pBuf[8]	= HLBYTE(dwTmp3);
		//越上限、下限时间
		dwTmp	= DWBin2Bcd(adwOther[1]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		dwTmp	= DWBin2Bcd(adwOther[2]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		mpReadMData(wMPNo,MTP_MM,pTime,dwNo-1,(DWORD*)&MM[0]);
		mpReadMData(wMPNo,MTP_MM,pTime,dwNo+2,(DWORD*)&MM[1]);
		dwTmp	= DWBin2Bcd(MM[0].dwValue/10);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(MM[0].Time.Min);
		pBuf[18]= Bin2Bcd(MM[0].Time.Hour);
		pBuf[19]= Bin2Bcd(MM[0].Time.Day);
		pBuf[20]= Bin2Bcd(MM[0].Time.Mon);
		//最小电压
		dwTmp	= DWBin2Bcd(MM[1].dwValue/10);
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(MM[1].Time.Min);
		pBuf[24]= Bin2Bcd(MM[1].Time.Hour);
		pBuf[25]= Bin2Bcd(MM[1].Time.Day);
		pBuf[26]= Bin2Bcd(MM[1].Time.Mon);
	}
	return TRUE;
}
#endif
