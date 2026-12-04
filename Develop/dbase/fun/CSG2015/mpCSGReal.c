///////////////////////////////////////////////////////////////
//	文 件 名 :mpCSGReal.c
//	文件功能 :南网实时数据处理
//	作    者 : 
//	创建时间 : 2015年4月4日
//	项目名称 : VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
zd	2015-10-08 增加事件类型2的数据格式规整、
zd  2015-10-08 修改电压合格率数据格式（不是BCD码）
YBJ 2015-10-08 增加告警事件21格式规整
*/
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGWriteAIEx
//	函数功能 : 南网扩充写AI
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月5日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwNo,0~1,A相失压次数、时间,...,6~7A相失流次数、时间,...,
//					12~13A相潮流反向次数、时间...16~17C相潮流反向次数、时间
//				DWORD dwAI
///////////////////////////////////////////////////////////////
void mpCSGWriteAIEx(WORD wMPNo,DWORD dwNo,DWORD dwAI)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);
TCsgAlm Alm;
BYTE byI;
BYTE byALM[9] = {0x16,0x17,0x18,0x13,0x14,0x15,0x0D,0x0E,0x0F};

	if(wNo < MAX_MULTIMETER_NUM)
	{
		if(dwNo == 0)
			p->mpData1[wNo].abyCSGFlag[0]	= 0;
		else if(dwNo == 6)
			p->mpData1[wNo].abyCSGFlag[1]	= 0;
		else if(dwNo == 12)
			p->mpData1[wNo].abyCSGFlag[2]	= 0;
		if((dwNo % 2) == 0)
		{//判断次数发生变化
			if((p->mpData2[wNo].AI.AIEx[dwNo] != dwAI) 
				&& (p->mpData2[wNo].AI.AIExValidFlag[dwNo/8] & (1<<(dwNo&0x07)))
				&& (dwAI != 0))
			{
				if(dwNo/2 < 9)
					mpCSGWriteAlmARD2(wMPNo,byALM[dwNo/2],indw(MREG_Y2KSECS),1);
				p->mpData1[wNo].abyCSGFlag[dwNo/6]	|= (1<<(dwNo%6));
			}
		}
		p->mpData2[wNo].AI.AIEx[dwNo]	= dwAI;
#if(MT_MODULE!=MT_DF6203_JZQ)//集中器不产生总次数变化
		if((dwNo%6) == 5)
		{
			if(p->mpData1[wNo].abyCSGFlag[dwNo/6] 
				&& (p->mpData2[wNo].AI.AIExValidFlag[dwNo/8] & (1<<(dwNo&0x07))))
			{//次数发生变化
				memset(&Alm,0,sizeof(TCsgAlm));
				Alm.byStatus	= 1;
				Alm.dwTime		= indw(MREG_Y2KSECS);
				Alm.wMPNo		= wMPNo;
				Alm.byAlmNo		= (BYTE)(0x40+dwNo/6);
				Alm.byType		= (BYTE)(15+dwNo/6);
				if(dwNo/6 == 0)
				{					
					for(byI=0;byI<3;byI++)
					{
						Alm.Ard.Ard15.staTime[2-byI]= (WORD)p->mpData2[wNo].AI.AIEx[dwNo-2*byI];	
						Alm.Ard.Ard15.Num[2-byI]	= (WORD)p->mpData2[wNo].AI.AIEx[dwNo-2*byI-1];	
					}
				}
				else if(dwNo/6 == 1)
				{
					for(byI=0;byI<3;byI++)
					{
						Alm.Ard.Ard16.staTime[2-byI]= (WORD)p->mpData2[wNo].AI.AIEx[dwNo-2*byI];	
						Alm.Ard.Ard16.Num[2-byI]	= (WORD)p->mpData2[wNo].AI.AIEx[dwNo-2*byI-1];	
					}
				}
				else if(dwNo/6 == 2)
				{
					for(byI=0;byI<3;byI++)
					{
						Alm.Ard.Ard17.staTime[2-byI]= (WORD)p->mpData2[wNo].AI.AIEx[dwNo-2*byI];	
						Alm.Ard.Ard17.Num[2-byI]	= (WORD)p->mpData2[wNo].AI.AIEx[dwNo-2*byI-1];	
					}
				}
				csgWriteAlm(wMPNo,&Alm);				
			}
			p->mpData1[wNo].abyCSGFlag[dwNo/6]	= 0;
		}
#endif
		p->mpData2[wNo].AI.AIExValidFlag[dwNo/8]	|= (1<<(dwNo&0x07));
	}
}

BOOL mpCSGReadAIEx(WORD wMPNo,DWORD dwNo,DWORD *pdwAI)
{
TMPSData *p=gMPSData;
WORD wNo=MP2PubDev(wMPNo);

	if(wNo >= MAX_MULTIMETER_NUM)	
		return FALSE;
	*pdwAI	= p->mpData2[wNo].AI.AIEx[dwNo];
	return ((p->mpData2[wNo].AI.AIExValidFlag[dwNo/8]	& (1<<(dwNo&0x07))) != 0);
}

void mpCSGWriteAlmARD1(WORD wMPNo,BYTE byAlmNo,BYTE byStatus)
{
TCsgAlm Alm={0};

	Alm.byStatus	= byStatus;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 1;	
	Alm.byAlmNo		= byAlmNo;
	csgWriteAlm(wMPNo,&Alm);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGWriteAlmARD2
//	函数功能 : 更新告警类型2 
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月5日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				BYTE byAlmNo
///////////////////////////////////////////////////////////////
static TCSGERD3Info sgERD3Info = {0};
void mpCSGWriteAlmARD2(WORD wMPNo,BYTE byAlmNo,DWORD dwTime,BYTE byStatus)
{
TCsgAlm Alm={0};
BYTE byI;

	Alm.byStatus	= byStatus;
	Alm.dwTime		= dwTime;
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 2;	
	Alm.byAlmNo		= byAlmNo;
	for(byI=0;byI<4;byI++)
	{
		if(!mpReadCI(wMPNo,5*byI,&Alm.Ard.Ard2.DD[byI]))
			Alm.Ard.Ard2.DD[byI]	= 0xFFFFFFFF;
	}
	for(byI=0;byI<18;byI++)
	{
		if(!mpReadAI(wMPNo,byI,&Alm.Ard.Ard2.YC[byI]))
			Alm.Ard.Ard2.YC[byI]	= 0xFFFFFFFF;
	}
	csgWriteAlm(wMPNo,&Alm);
	if(byAlmNo == 52)
	{//生成事件
		DWORD dwCurTime = indw(MREG_Y2KSECS);
		TCsgEvent tmpEvent;
		
		memset(&tmpEvent,0xff,sizeof(TCsgEvent));
		tmpEvent.dwTime = dwCurTime;
		tmpEvent.byType = 0x0A;		
		tmpEvent.wMPNo	= 0;
		tmpEvent.ERD.ERD4.dwStopTime	= gpSysData->dwStopTime;
		tmpEvent.ERD.ERD4.dwUpTime		= dwTime ;
		csgWriteEvent(wMPNo,&tmpEvent);
	}
	if (byAlmNo == 0x01)
	{
	DWORD dwData[6] = {0};
	DWORD dwCurTime = indw(MREG_Y2KSECS);

		if (1 == byStatus)
		{//发生未恢复
			sgERD3Info.dwTStart = dwCurTime;
			for (byI = 0; byI < 4; byI++)
			{
				mpReadCI(wMPNo,5*byI,&sgERD3Info.dwDDInc[byI]);
			}
			dwData[0] = dwCurTime;
			memset(&dwData[1],0xff,5*sizeof(DWORD));
			mpCSGWriteERD3(0x15,wMPNo,dwData);
		}
		else if (0 == byStatus)
		{ //写入记录过的时间
			dwData[0] = sgERD3Info.dwTStart;
			dwData[1] = dwCurTime;
			for (byI = 0; byI < 4; byI++)
			{
				mpReadCI(wMPNo,5*byI,&dwData[byI+2]);
				dwData[byI+2] = dwData[byI+2] - sgERD3Info.dwDDInc[byI];
			}
			mpCSGWriteERD3(0x15,wMPNo,dwData);
		}
	}
}

void mpCSGWriteAlmARD2EX(WORD wMPNo,BYTE byAlmNo,DWORD *pdwData,BYTE byStatus)
{
TCsgAlm Alm={0};
BYTE byI;

	Alm.byStatus	= byStatus;
	Alm.dwTime		= pdwData[0];
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 2;	
	Alm.byAlmNo		= byAlmNo;
	for(byI=1;byI<=4;byI++)
	{
		Alm.Ard.Ard2.DD[byI-1]	= pdwData[byI];
	}
	for(byI=0;byI<18;byI++)
	{
		Alm.Ard.Ard2.YC[byI]	= pdwData[byI+5];
	}
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD14(WORD wMPNo,BYTE byAlmNo,DWORD dwTime,BYTE byStatus)
{
TCsgAlm Alm={0};
BYTE byI;
long nTHD;	
	
	memset(&Alm,0xFF,sizeof(TCsgAlm));
	Alm.byStatus	= byStatus;
	Alm.dwTime		= dwTime;
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 14;	
	Alm.byAlmNo		= byAlmNo;
	for(byI = 0; byI < 3; byI++)
	{
		if(mpReadXB(0,byI,&nTHD))
			Alm.Ard.Ard14.VXB[byI] = nTHD;
		else
			Alm.Ard.Ard14.VXB[byI] = 0xFFFFFFFF;
		if(mpReadXB(0,byI+3,&nTHD))
			Alm.Ard.Ard14.IXB[byI] = nTHD;
		else
			Alm.Ard.Ard14.IXB[byI] = 0xFFFFFFFF;
		
	}
	csgWriteAlm(wMPNo,&Alm);

}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGWriteCtrlEvent
//	函数功能 : 控制事件记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 游博杰
//	时    间 : 2015年7月14日
//	返 回 值 : void
//	参数说明 : BYTE byType(控制事件类型),WORD wMPNo(对应测量点号)
///////////////////////////////////////////////////////////////
void mpCSGWriteCtrlEvent(WORD wMPNo,BYTE byType)
{
TCsgEvent tmpEvent;
BYTE byI;
	
	tmpEvent.byType = 0x0E;
	tmpEvent.dwTime = Time2Sec(&gSysTime);
	tmpEvent.wMPNo = wMPNo;
	tmpEvent.ERD.ERD6.byCtrlType = (BYTE)(byType+1);
	tmpEvent.ERD.ERD6.dwTime = Time2Sec(&gSysTime);
	for (byI = 0; byI < 2; byI++)
	{
		if(!mpReadCI(wMPNo,byI*5,&tmpEvent.ERD.ERD6.DD[byI]))
		{
			tmpEvent.ERD.ERD6.DD[byI] = 0xFFFFFFFF;
		}
	}
	csgWriteEvent(wMPNo,&tmpEvent);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGWriteERD3
//	函数功能 : 写ER3事件
//	处理过程 : 
//	备    注 : 
//	作    者 : YBJ
//	时    间 : 2015年7月14日
//	返 回 值 : void
//	参数说明 : byType:事件的类号（具体参考规约）wMPNo:测量点号
//			   pData 下标0 - 5 为开始时间到组合无功电能增量(参考规约)
///////////////////////////////////////////////////////////////
void mpCSGWriteERD3(BYTE byType,WORD wMPNo,DWORD *pData)
{
TCsgEvent tmpEvent;
BYTE byI;

	CHECKPTR0(pData);
	if (pData[1] == 0)
	{
		for (byI = 1; byI < 6 ; byI++)
		{
			pData[byI] = 0xFFFFFFFF;	
		}
	}
	tmpEvent.byType = byType;
	tmpEvent.dwTime = indw(MREG_Y2KSECS);
	tmpEvent.wMPNo = wMPNo;
	tmpEvent.ERD.ERD3.dwETime = pData[1];
	tmpEvent.ERD.ERD3.dwSTime = pData[0];

	for (byI = 0; byI < 4; byI++)
	{
		tmpEvent.ERD.ERD3.DD[byI] = pData[2+byI];
	}
	
	csgWriteEvent(wMPNo,&tmpEvent);	
}

void mpCSGWriteERD2(BYTE byType,WORD wMPNo,DWORD dwData)
{
TCsgEvent tmpEvent;
BYTE byI;

	tmpEvent.byType = byType;
	tmpEvent.dwTime = indw(MREG_Y2KSECS);
	tmpEvent.wMPNo = wMPNo;
	tmpEvent.ERD.ERD2.dwTime  = dwData;	
	csgWriteEvent(wMPNo,&tmpEvent);	
}

void mpCSGWriteERD1(void *pInfo)
{
TCsgEvent Event;
TLastProgInfo *p = (TLastProgInfo *)pInfo;
WORD comType;
	
		Event.byType = 0x01;
		Event.dwTime = indw(MREG_Y2KSECS);
		Event.wMPNo = p->wMPNo ;
		Event.ERD.ERD1.dwTime = p->dwTime;
		Event.ERD.ERD1.byDINum = p->byDICount;
		Event.ERD.ERD1.byBufLen = p->byCurSize;
		sys_CSGComParaRead(BIT0,&comType);
		Event.ERD.ERD1.byComType = (BYTE)comType;
		//拷贝N个编程标志
		memcpy(Event.ERD.ERD1.dwDI,p->DISets,p->byDICount*sizeof(DWORD));
		memcpy(Event.ERD.ERD1.Buf,p->buf,p->byCurSize);

		csgWriteEvent(Event.wMPNo,&Event);
}

void mpCSGWriteERD9CaliTime(WORD wMPNo,DWORD dwTime)
{
TCsgEvent tmpEvent;
BYTE byI;
	
	tmpEvent.byType = 0x10;
	tmpEvent.dwTime = indw(MREG_Y2KSECS);
	tmpEvent.wMPNo = wMPNo;
	tmpEvent.ERD.ERD9.dwTime = dwTime;
	
	for (byI = 0; byI < 2; byI++)
	{
		if(!mpReadCI(wMPNo,byI*5,&tmpEvent.ERD.ERD9.DD[byI]))
		{
			tmpEvent.ERD.ERD3.DD[byI] = 0xFFFFFFFF;
		}
	}
	csgWriteEvent(wMPNo,&tmpEvent);	
}

void mpCSGWriteAlmARD3(WORD wMPNo,BYTE byAlmNo,DWORD dwDDNo,DWORD dwNewDD)
{
TCsgAlm Alm={0};
BYTE byI;

	Alm.byStatus	= 1;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 3;	
	Alm.byAlmNo		= byAlmNo;
	for(byI=0;byI<4;byI++)
	{
		if(!mpReadCI(wMPNo,5*byI,&Alm.Ard.Ard3.DDbef[byI]))
			Alm.Ard.Ard3.DDbef[byI]	= 0xFFFFFFFF;
		Alm.Ard.Ard3.DDaft[byI]		= Alm.Ard.Ard3.DDbef[byI];
	}
	Alm.Ard.Ard3.DDaft[dwDDNo/5]	= dwNewDD;
	for(byI=0;byI<14;byI++)
	{
		if(!mpReadAI(wMPNo,byI,&Alm.Ard.Ard3.YCbef[byI]))
			Alm.Ard.Ard3.YCbef[byI]	= 0xFFFFFFFF;
		Alm.Ard.Ard3.YCaft[byI]	= Alm.Ard.Ard3.YCbef[byI];
	}
	
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD3Ex(WORD wMPNo,BYTE byAlmNo,BYTE byStatus)
{
TCsgAlm Alm={0};
BYTE byI;

	Alm.byStatus	= byStatus;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 3;	
	Alm.byAlmNo		= byAlmNo;
	for(byI=0;byI<4;byI++)
	{
		if(!mpReadCI(wMPNo,5*byI,&Alm.Ard.Ard3.DDbef[byI]))
			Alm.Ard.Ard3.DDbef[byI]	= 0xFFFFFFFF;
		Alm.Ard.Ard3.DDaft[byI]		= Alm.Ard.Ard3.DDbef[byI];
	}	
	for(byI=0;byI<14;byI++)
	{
		if(!mpReadAI(wMPNo,byI,&Alm.Ard.Ard3.YCbef[byI]))
			Alm.Ard.Ard3.YCbef[byI]	= 0xFFFFFFFF;
		Alm.Ard.Ard3.YCaft[byI]	= Alm.Ard.Ard3.YCbef[byI];
	}	
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD5(WORD wMPNo,BYTE byAlmNo,WORD *pwData)
{
TCsgAlm Alm={0};
BYTE byI;

	Alm.byStatus	= 1;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 5;	
	Alm.byAlmNo		= 0x38;
	for(byI=0;byI<4;byI++)
		mpReadCI(wMPNo,byI*5,&Alm.Ard.Ard5.DD[byI]);
	Alm.Ard.Ard5.PTbef	= pwData[0];
	Alm.Ard.Ard5.CTbef	= pwData[1];
	Alm.Ard.Ard5.PTaft	= pwData[2];
	Alm.Ard.Ard5.CTaft	= pwData[3];
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD6(WORD wMPNo,BYTE byAlmNo,DWORD *pdwData)
{
TCsgAlm Alm={0};
BYTE byI;

	Alm.byStatus	= 1;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 6;	
	Alm.byAlmNo		= 0x37;
	for(byI=0;byI<4;byI++)
		mpReadCI(wMPNo,byI*5,&Alm.Ard.Ard6.DD[byI]);
	Alm.Ard.Ard6.AConstbef	= pdwData[0];
	Alm.Ard.Ard6.RConstbef	= pdwData[1];
	Alm.Ard.Ard6.AConstaft	= pdwData[2];
	Alm.Ard.Ard6.RConstaft	= pdwData[3];
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD7(WORD wMPNo,BYTE byAlmNo)
{
TCsgAlm Alm = {0};
TCsgEvent Event = {0};
TXL XL;
BYTE byI;

	Alm.byStatus	= 1;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 7;	
	Alm.byAlmNo		= 0x31;
	for(byI=0;byI<4;byI++)
	{
		mpReadCI(wMPNo,byI*5,&Alm.Ard.Ard7.DD[byI]);
		mpReadXL(wMPNo,byI*5,&XL);
		Alm.Ard.Ard7.XL[byI].dwTime	= Time2Sec(&XL.Time);
		Alm.Ard.Ard7.XL[byI].dwValue= XL.dwValue;
	}	
	csgWriteAlm(wMPNo,&Alm);
	Event.byType = 0x03;
	Event.dwTime = Alm.dwTime;
	Event.wMPNo = wMPNo;
	Event.ERD.ERD2.dwTime = Event.dwTime;	
	csgWriteEvent(wMPNo,&Event);
}

void mpCSGWriteAlmARD10(WORD wMPNo,BYTE byAlmNo,DWORD dwData)
{
TCsgAlm Alm={0};
	
	Alm.byStatus	= 1;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 10;	
	Alm.byAlmNo		= byAlmNo;
	Alm.Ard.Ard10.dwMonFlow	= dwData;
	csgWriteAlm(wMPNo,&Alm);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : 11类告警
//	函数功能 : 电能表时间超差判断
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年5月5日
//	返 回 值 : void
//	参数说明 : WORD wMPNo 测量点号
//	BYTE byAlmNo	告警代号
//	BYTE byStatus	告警状态 发生or恢复
//	BYTE byFlag		电能表事件数据内容有效标志 0 无效 1有效
//	WORD wNum		电能表事件次数
//	DWORD *pData	电能表事件数据内容
///////////////////////////////////////////////////////////////
void mpCSGWriteAlmARD11(WORD wMPNo,BYTE byAlmNo,BYTE byStatus,BYTE byFlag,DWORD dwNum,DWORD *pData)
{
TCsgAlm Alm={0};
BYTE byI,No[]={0,5,20,25,30,35};

	Alm.byStatus	= byStatus;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 11;	
	Alm.byAlmNo		= byAlmNo;
	Alm.Ard.Ard11.dwNum	= dwNum;
	if(byFlag == 0)
	{
		for(byI=0;byI<6;byI++)
		{
			mpReadCI(wMPNo,No[byI],&Alm.Ard.Ard11.DDbef[byI]);
			Alm.Ard.Ard11.DDaft[byI]	= Alm.Ard.Ard11.DDbef[byI];
		}		
	}
	else
	{
		for(byI=0;byI<6;byI++)
		{
			Alm.Ard.Ard11.DDaft[byI] = pData[6+byI];
			Alm.Ard.Ard11.DDbef[byI] = pData[byI];
		}
	}
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD12(WORD wMPNo,BYTE byAlmNo)
{
TCsgAlm Alm={0};
DWORD dwTmp;
	
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 12;	
	Alm.byAlmNo		= byAlmNo;
	if(mpReadOther(wMPNo,12,&dwTmp))
		Alm.Ard.Ard12.wStatus	= (WORD)dwTmp;
	else
		Alm.Ard.Ard12.wStatus	= 0xFFFF;
	if(dwTmp & BIT4)
		Alm.byStatus	= 1;
	else
		Alm.byStatus	= 0;
	csgWriteAlm(wMPNo,&Alm);
}

void mpCSGWriteAlmARD21(WORD wMPNo,BYTE byAlmNo,const BYTE MPFlag[],BYTE bySize,BYTE byStatus)
{
TCsgAlm Alm={0};
	
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= wMPNo;
	Alm.byType		= 21;	
	Alm.byAlmNo		= byAlmNo;
	Alm.byStatus	= byStatus;

	Alm.Ard.Ard21.wStartNo = 0;
	memcpy(Alm.Ard.Ard21.MPFlag,MPFlag,bySize);
	csgWriteAlm(wMPNo,&Alm);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGTimeErrDaemon
//	函数功能 : 电能表时间超差判断
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月5日
//	返 回 值 : void
//	参数说明 : WORD wMPNo,
//				DWORD dwData
///////////////////////////////////////////////////////////////
void mpCSGTimeErrDaemon(WORD wMPNo,DWORD dwData)
{
TMPSData *p=gMPSData;
TSysCfg *pSysCfg=&gSysCfg;
DWORD dwTime=indw(MREG_Y2KSECS);
long nTime=(dwTime-dwData);	
WORD wMaxErr=pSysCfg->byTimeErr_Min;//pSysCfg->wMin_MetTimeErr;
TCsgAlm Alm={0};

	if(wMaxErr == 0)
		wMaxErr	= 10;//默认10分钟
	if(CSGAlmIsCheck(0x3E))
	{
		if((WORD)abs(nTime) >= wMaxErr*60)	
		{//误差超差
			if((p->abyTimeErr[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07))) == 0)
			{
				Alm.dwTime		= indw(MREG_Y2KSECS);
				Alm.wMPNo		= wMPNo;
				Alm.byType		= 13;	
				Alm.byAlmNo		= 62;		
				Alm.byStatus	= 1;
				Alm.Ard.Ard13.dwMetTime	= dwData;
				Alm.Ard.Ard13.dwSysTime	= dwTime;
				p->abyTimeErr[(wMPNo-MP_STARTNO)/8] |= (1<<((wMPNo-MP_STARTNO)&0x07));
				csgWriteAlm(wMPNo,&Alm);
			}
		}
		else if(p->abyTimeErr[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07)))
		{
			Alm.dwTime		= indw(MREG_Y2KSECS);
			Alm.wMPNo		= wMPNo;
			Alm.byType		= 13;	
			Alm.byAlmNo		= 62;		
			Alm.byStatus	= 0;
			Alm.Ard.Ard13.dwMetTime	= dwData;
			Alm.Ard.Ard13.dwSysTime	= dwTime;
			
			csgWriteAlm(wMPNo,&Alm);
			
			p->abyTimeErr[(wMPNo-MP_STARTNO)/8] &= ~(1<<((wMPNo-MP_STARTNO)&0x07));
		}
	}
}

void mpCSGBatErrDaemon(WORD wMPNo,DWORD dwData)
{//电池电压低
TMPSData *p=gMPSData;
TCsgAlm Alm={0};

	if(!CSGAlmIsCheck(50))
	{
		p->abyBatErr[(wMPNo-MP_STARTNO)/8] &= ~(1<<((wMPNo-MP_STARTNO)&0x07));
		return;
	}
	if(dwData & BIT2)	
	{//误差超差
		if((p->abyBatErr[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07))) == 0)
		{
			Alm.dwTime		= indw(MREG_Y2KSECS);
			Alm.wMPNo		= wMPNo;
			Alm.byType		= 1;	
			Alm.byAlmNo		= 0x32;		
			Alm.byStatus	= 1;
			Alm.Ard.Ard1.byReserve = 0;			
			p->abyBatErr[(wMPNo-MP_STARTNO)/8] |= (1<<((wMPNo-MP_STARTNO)&0x07));
			csgWriteAlm(wMPNo,&Alm);
		}
	}
	else if(p->abyBatErr[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07)))
	{//恢复
		Alm.dwTime		= indw(MREG_Y2KSECS);
		Alm.wMPNo		= wMPNo;
		Alm.byType		= 1;	
		Alm.byAlmNo		= 0x32;		
		Alm.byStatus	= 0;		
		p->abyBatErr[(wMPNo-MP_STARTNO)/8] &= ~(1<<((wMPNo-MP_STARTNO)&0x07));
		csgWriteAlm(wMPNo,&Alm);
	}
}

void mpCSGPayAlmDaemon(WORD wMPNo,DWORD dwCI)
{//电费不足告警
TMPSData *p=gMPSData;
TSysCfg *pSysCfg=&gSysCfg;
TCsgAlm Alm={0};
DWORD dwMinLeft=pSysCfg->dwAlmDD;
BYTE byI;

	if(dwMinLeft == 0)
		dwMinLeft	= 20000;
	if(dwCI < dwMinLeft)
	{
		if((p->abyDDAlm[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07))) == 0)
		{
			Alm.dwTime		= indw(MREG_Y2KSECS);
			Alm.wMPNo		= wMPNo;
			Alm.byType		= 4;	
			Alm.byAlmNo		= 43;		
			Alm.byStatus	= 1;
			for(byI=0;byI<4;byI++)
			{
				if(!mpReadCI(wMPNo,byI*5,&Alm.Ard.Ard4.DD[byI]))
					Alm.Ard.Ard4.DD[byI]	= 0xFFFFFFFF;
			}
			Alm.Ard.Ard4.dwLeftDD	= dwCI;			
			p->abyDDAlm[(wMPNo-MP_STARTNO)/8] |= (1<<((wMPNo-MP_STARTNO)&0x07));
			csgWriteAlm(wMPNo,&Alm);
		}
	}
	else if((dwCI > dwMinLeft) && (p->abyDDAlm[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07))))
	{
		Alm.dwTime		= indw(MREG_Y2KSECS);
		Alm.wMPNo		= wMPNo;
		Alm.byType		= 4;	
		Alm.byAlmNo		= 43;		
		Alm.byStatus	= 0;
		for(byI=0;byI<4;byI++)
		{
			if(!mpReadCI(wMPNo,byI*5,&Alm.Ard.Ard4.DD[byI]))
				Alm.Ard.Ard4.DD[byI]	= 0xFFFFFFFF;
		}
		Alm.Ard.Ard4.dwLeftDD	= dwCI;			
		p->abyDDAlm[(wMPNo-MP_STARTNO)/8] &= ~(1<<((wMPNo-MP_STARTNO)&0x07));
#if(MT_DF6203_FK == MT_MODULE)
//剩余金额负控恢复，配变不恢复
		csgWriteAlm(wMPNo,&Alm);
#endif
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mpCSGReadHg
//	函数功能 : 读当日电压合格率数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月29日
//	返 回 值 : BOOL
//	参数说明 : WORD,
//				DWORD dwNo,0-总，1~3-对应A~C相
//				BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL mpCSGReadHg(WORD wMPNo,DWORD dwNo,BYTE *pBuf)
{
TMPSData *p=gMPSData;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);
WORD wNo=MP2PubDev(wMPNo);
TMPData1 *pMPData1;
DWORD dwTmp,dwTmp2,dwTmp3;
BYTE byI;
TTime Time;

	if(NULLP == pCfg)
		return FALSE;
	pMPData1= &p->mpData1[wNo];
	if(dwNo == 0)
	{
		//电压监测时间	
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.Other[41]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{		
			dwTmp2	= ((pMPData1->AIDaySta.Other[42]*10000)/pMPData1->AIDaySta.Other[41]);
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
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.Other[43]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.Other[44]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		if(pMPData1->AIDaySta.MM[0].dwVal >= pMPData1->AIDaySta.MM[1].dwVal)
		{
			if(pMPData1->AIDaySta.MM[0].dwVal >= pMPData1->AIDaySta.MM[2].dwVal)
				byI	= 0;
			else
				byI	= 2;
		}
		else if(pMPData1->AIDaySta.MM[1].dwVal >= pMPData1->AIDaySta.MM[2].dwVal)
			byI	= 1;
		else
			byI	= 2;
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.MM[byI].dwVal/10);
		Sec2Time(pMPData1->AIDaySta.MM[byI].dwTime,&Time);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(Time.Min);
		pBuf[18]= Bin2Bcd(Time.Hour);
		pBuf[19]= Bin2Bcd(Time.Day);
		pBuf[20]= Bin2Bcd(Time.Mon);
		//最小电压
		if(pMPData1->AIDaySta.MM[3].dwVal >= pMPData1->AIDaySta.MM[4].dwVal)
		{
			if(pMPData1->AIDaySta.MM[3].dwVal >= pMPData1->AIDaySta.MM[5].dwVal)
				byI	= 3;
			else
				byI	= 5;
		}
		else if(pMPData1->AIDaySta.MM[4].dwVal >= pMPData1->AIDaySta.MM[5].dwVal)
			byI	= 4;
		else
			byI	= 5;
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.MM[byI].dwVal/10);
		Sec2Time(pMPData1->AIDaySta.MM[byI].dwTime,&Time);
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(Time.Min);
		pBuf[24]= Bin2Bcd(Time.Hour);
		pBuf[25]= Bin2Bcd(Time.Day);
		pBuf[26]= Bin2Bcd(Time.Mon);
	}
	else if(dwNo <= 3)
	{	//电压监测时间
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.Other[52+dwNo]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{
			dwTmp3	= (((pMPData1->AIDaySta.Other[46+dwNo]+pMPData1->AIDaySta.Other[49+dwNo])*10000)/pMPData1->AIDaySta.Other[52+dwNo]);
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
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.Other[46+dwNo]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.Other[49+dwNo]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.MM[dwNo-1].dwVal/10);
		Sec2Time(pMPData1->AIDaySta.MM[dwNo-1].dwTime,&Time);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(Time.Min);
		pBuf[18]= Bin2Bcd(Time.Hour);
		pBuf[19]= Bin2Bcd(Time.Day);
		pBuf[20]= Bin2Bcd(Time.Mon);
		//最小电压
		dwTmp	= DWBin2Bcd(pMPData1->AIDaySta.MM[dwNo+2].dwVal/10);
		Sec2Time(pMPData1->AIDaySta.MM[dwNo+2].dwTime,&Time);		
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(Time.Min);
		pBuf[24]= Bin2Bcd(Time.Hour);
		pBuf[25]= Bin2Bcd(Time.Day);
		pBuf[26]= Bin2Bcd(Time.Mon);
	}
	return TRUE;
}

BOOL mpCSGReadLCDHg(WORD wMPNo,DWORD dwNo,DWORD *pCI)
{
TMPSData *p=gMPSData;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);
WORD wNo=MP2PubDev(wMPNo);
TMPData1 *pMPData1;
DWORD dwTmp;

	if(NULLP == pCfg)
		return FALSE;
	pMPData1= &p->mpData1[wNo];
	if(dwNo == 0)
	{
		//电压监测时间	
		dwTmp	= pMPData1->AIDaySta.Other[41];
		//电压合格率
		if(dwTmp)
		{
			pCI[1]  = pMPData1->AIDaySta.Other[42];
			pCI[3]	= pMPData1->AIDaySta.Other[43];
			pCI[5]	= pMPData1->AIDaySta.Other[44];			
			pCI[0]	= ((pCI[1]*10000)/dwTmp);
			pCI[2]	= ((pCI[3]*10000)/dwTmp);
			pCI[4]	= ((pCI[5]*10000)/dwTmp);
		}
		else
		{
			pCI[0]	= 10000;
			pCI[1]  = 0;
			pCI[2]	= 0;
			pCI[3]	= 0;
			pCI[4]	= 0;
			pCI[5]	= 0;
		}	
	}
	else if(dwNo <= 3)
	{	//电压监测时间	
		dwTmp	= pMPData1->AIDaySta.Other[52+dwNo];
		//电压合格率
		if(dwTmp)
		{
			pCI[3]	= (pMPData1->AIDaySta.Other[46+dwNo]);
			pCI[5]	= (pMPData1->AIDaySta.Other[49+dwNo]);
			pCI[1]  = dwTmp - (pCI[3]+pCI[5]);
			pCI[0]	= ((pCI[1]*10000)/dwTmp);			
			pCI[2]	= ((pCI[3]*10000)/dwTmp);
			pCI[4]	= ((pCI[5]*10000)/dwTmp);
		}
		else
		{
			pCI[0]	= 10000;
			pCI[1]  = 0;
			pCI[2]	= 0;
			pCI[3]	= 0;
			pCI[4]	= 0;
			pCI[5]	= 0;
		}	
	}
	return TRUE;
}

BOOL mpCSGReadHg_M(WORD wMPNo,DWORD dwNo,BYTE *pBuf)
{//本月电压合格率
TMPSData *p=gMPSData;
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);
WORD wNo=MP2PubDev(wMPNo);
TMPData1 *pMPData1;
DWORD dwTmp,dwTmp2,dwTmp3;
BYTE byI;
TTime Time;

	if(NULLP == pCfg)
		return FALSE;
	pMPData1= &p->mpData1[wNo];
	if(dwNo == 0)
	{
		//电压监测时间	
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.Other[41]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{
			dwTmp2	= ((pMPData1->AIMonSta.Other[42]*10000)/pMPData1->AIMonSta.Other[41]);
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
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.Other[43]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.Other[44]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		if(pMPData1->AIMonSta.MM[0].dwVal >= pMPData1->AIMonSta.MM[1].dwVal)
		{
			if(pMPData1->AIMonSta.MM[0].dwVal >= pMPData1->AIMonSta.MM[2].dwVal)
				byI	= 0;
			else
				byI	= 2;
		}
		else if(pMPData1->AIMonSta.MM[1].dwVal >= pMPData1->AIMonSta.MM[2].dwVal)
			byI	= 1;
		else
			byI	= 2;
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.MM[byI].dwVal/10);
		Sec2Time(pMPData1->AIMonSta.MM[byI].dwTime,&Time);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(Time.Min);
		pBuf[18]= Bin2Bcd(Time.Hour);
		pBuf[19]= Bin2Bcd(Time.Day);
		pBuf[20]= Bin2Bcd(Time.Mon);
		//最小电压
		if(pMPData1->AIMonSta.MM[3].dwVal >= pMPData1->AIMonSta.MM[4].dwVal)
		{
			if(pMPData1->AIMonSta.MM[3].dwVal >= pMPData1->AIMonSta.MM[5].dwVal)
				byI	= 3;
			else
				byI	= 5;
		}
		else if(pMPData1->AIMonSta.MM[4].dwVal >= pMPData1->AIMonSta.MM[5].dwVal)
			byI	= 4;
		else
			byI	= 5;
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.MM[byI].dwVal/10);
		Sec2Time(pMPData1->AIMonSta.MM[byI].dwTime,&Time);
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(Time.Min);
		pBuf[24]= Bin2Bcd(Time.Hour);
		pBuf[25]= Bin2Bcd(Time.Day);
		pBuf[26]= Bin2Bcd(Time.Mon);
	}
	else if(dwNo <= 3)
	{	//电压监测时间
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.Other[52+dwNo]);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		//电压合格率
		if(dwTmp)
		{
			dwTmp3	= (((pMPData1->AIMonSta.Other[46+dwNo]+pMPData1->AIMonSta.Other[49+dwNo])*10000)/pMPData1->AIMonSta.Other[52+dwNo]);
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
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.Other[46+dwNo]);
		pBuf[9]	= LLBYTE(dwTmp);
		pBuf[10]= LHBYTE(dwTmp);
		pBuf[11]= HLBYTE(dwTmp);
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.Other[49+dwNo]);
		pBuf[12]= LLBYTE(dwTmp);
		pBuf[13]= LHBYTE(dwTmp);
		pBuf[14]= HLBYTE(dwTmp);
		//最大电压
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.MM[dwNo-1].dwVal/10);
		Sec2Time(pMPData1->AIMonSta.MM[dwNo-1].dwTime,&Time);
		pBuf[15]= LLBYTE(dwTmp);
		pBuf[16]= LHBYTE(dwTmp);		
		pBuf[17]= Bin2Bcd(Time.Min);
		pBuf[18]= Bin2Bcd(Time.Hour);
		pBuf[19]= Bin2Bcd(Time.Day);
		pBuf[20]= Bin2Bcd(Time.Mon);
		//最小电压
		dwTmp	= DWBin2Bcd(pMPData1->AIMonSta.MM[dwNo+2].dwVal/10);
		Sec2Time(pMPData1->AIMonSta.MM[dwNo+2].dwTime,&Time);		
		pBuf[21]= LLBYTE(dwTmp);
		pBuf[22]= LHBYTE(dwTmp);		
		pBuf[23]= Bin2Bcd(Time.Min);
		pBuf[24]= Bin2Bcd(Time.Hour);
		pBuf[25]= Bin2Bcd(Time.Day);
		pBuf[26]= Bin2Bcd(Time.Mon);
	}
	return TRUE;
}
#endif
