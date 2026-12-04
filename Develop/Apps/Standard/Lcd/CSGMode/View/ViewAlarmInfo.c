#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : DispSigBat.if 
//	文件功能 : 告警事件
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月01日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
YBJ 2015年9月30日 修改终端液晶显示抄表失败表
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "../../LCDcfg.h"
#if(MD_CSG2015)
static void OnPaint(HPARA hPara,int nPage);
static void OnCreate(HPARA hPara);
static int getPageNum(BYTE byType);
static BYTE getArdNum(BYTE byType);
static BYTE getIndex(BYTE byType);
static int	nNo;
static char *szDD[] = {"正有功","反有功","无功 I","无功II"};
static char *szVol[] = {"Ua","Ub","Uc"};
static char *szCur[] = {"Ia","Ib","Ic"};
static char *szFV[] = {"总","A ","B ","C "};
static char *szStat[] = {"恢复","发生"};
extern DWORD csgAllAlmCnt(void);
extern BOOL csgReadAlm(WORD wMPNo,WORD wType,TTime *pTime,DWORD dwNo,TCsgAlm *pAlm);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];

static void DispArd2(TCsgAlm pTAlm,int nPage);
static void DispArd3(TCsgAlm pTAlm,int nPage);
static void DispArd4(TCsgAlm pTAlm,int nPage);
static void DispArd5(TCsgAlm pTAlm,int nPage);
static void DispArd6(TCsgAlm pTAlm,int nPage);
static void DispArd7(TCsgAlm pTAlm,int nPage);
static void DispArd8(TCsgAlm pTAlm,int nPage);
static void DispArd9(TCsgAlm pTAlm,int nPage);
static void DispArd10(TCsgAlm pTAlm,int nPage);
static void DispArd11(TCsgAlm pTAlm,int nPage);
static void DispArd12(TCsgAlm pTAlm,int nPage);
static void DispArd13(TCsgAlm pTAlm,int nPage);
static void DispArd14(TCsgAlm pTAlm,int nPage);
static void DispArd15(TCsgAlm pTAlm,int nPage);
static void DispArd16(TCsgAlm pTAlm,int nPage);
static void DispArd17(TCsgAlm pTAlm,int nPage);
static void DispArd18(TCsgAlm pTAlm,int nPage);
static void DispArd19(TCsgAlm pTAlm,int nPage);
static void DispArd20(TCsgAlm pTAlm,int nPage);
static void DispArd21(TCsgAlm pTAlm,int nPage);
static void DispArd22(TCsgAlm pTAlm,int nPage);

static TAlmType AlmType[]=
{
	{0x01,	7,	"计量装置门开闭"},	//ard2
	{0x02,	7,	"电流反极性"},		//ard2
	{0x03,	7,	"电压逆相序"},		//ard2
	{0x04,	7,	"电流不平衡"},		//ard2
	{0x05,	7,	"电压不平衡"},		//ard2
	{0x06,	7,	"零序电流偏大"},	//ard2
	{0x07,	7,	"A相CT二次侧短路"},	//ard2
	{0x08,	7,	"B相CT二次侧短路"},	//ard2
	{0x09,	7,	"C相CT二次侧短路"},	//ard2
	{0x0A,	7,	"A相CT二次侧开路"},	//ard2
	{0x0B,	7,	"B相CT二次侧开路"},	//ard2
	{0x0C,	7,	"C相CT二次侧开路"},	//ard2
	{0x0D,	7,	"A相潮流反向"},		//ard2
	{0x0E,	7,	"B相潮流反向"},		//ard2
	{0x0F,	7,	"C相潮流反向"},		//ard2
	{0x10,	7,	"A相电流过流"},		//ard2
	{0x11,	7,	"B相电流过流"},		//ard2
	{0x12,	7,	"C相电流过流"},		//ard2
	{0x13,	7,	"A相电流失流"},		//ard2
	{0x14,	7,	"B相电流失流"},		//ard2
	{0x15,	7,	"C相电流失流"},		//ard2
	{0x16,	7,	"A相电压失压"},		//ard2
	{0x17,	7,	"B相电压失压"},		//ard2
	{0x18,	7,	"C相电压失压"},		//ard2
	{0x19,	7,	"全失压"},			//ard2
	{0x1A,	7,	"A相电压过压"},		//ard2
	{0x1B,	7,	"B相电压过压"},		//ard2
	{0x1C,	7,	"C相电压过压"},		//ard2
	{0x1D,	7,	"A相电压断相"},		//ard2
	{0x1E,	7,	"B相电压断相"},		//ard2
	{0x1F,	7,	"C相电压断相"},		//ard2
	{0x20,	4,	"A相电压畸变"},		//ard14
	{0x21,	4,	"B相电压畸变"},		//ard14
	{0x22,	4,	"C相电压畸变"},		//ard14
	{0x23,	4,	"A相电流畸变"},		//ard14
	{0x24,	4,	"B相电流畸变"},		//ard14
	{0x25,	4,	"C相电流畸变"},		//ard14
	{0x26,	7,	"无功过补偿"},		//ard2
	{0x27,	7,	"无功欠补偿"},		//ard2
	{0x28,	7,	"功率超定值"},		//ard2
	{0x29,	7,	"负荷过载"},		//ard2
	{0x2A,	7,	"超合同容量用电"},	//ard2
	{0x2B,	2,	"剩余电费不足"},	//ard4
	{0x2C,	13,	"示度下降"},		//ard3
	{0x2D,	13,	"电能表飞走"},		//ard3
	{0x2E,	7,	"电能表停走"},		//ard2
	{0x2F,	1,	"电能表通讯失败"},	//ard1
	{0x30,	13,	"差动告警"},		//ard3
	{0x31,	4,	"最大需量手动复零"},//ard7
	{0x32,	1,	"时钟电池电压过低"},//ard1
	{0x33,	7,	"终端掉电"},		//ard2
	{0x34,	7,	"终端上电"},		//ard2
	{0x35,	7,	"电能表编程时间更改"},//ard2
	{0x36,	1,	"电能表时段或费率更改"},//ard1
	{0x37,	3,	"电能表脉冲常数更改"},	//ard6
	{0x38,	3,	"计量互感器倍率更改"},//ard5
	{0x39,	2,	"遥信变位"},		//ard9
	{0x3A,	2,	"月通信流量越限"},	//ard10			？？
	{0x3B,	2,	"继电器变位"},		//ard12
	{0x3C,	2,	"电能表拉合闸失败"},//ard12
	{0x3D,	3,	"抄表失败"},		//ard21
	{0x3E,	2,	"电能表时钟异常"},	//ard13
	{0x3F,	1,	"电能表校时失败"},	//ard1
	{0x40,	2,	"表ABC相失压总次数"},//ard15
	{0x41,	2,	"表ABC相失流总次数"},//ard16
	{0x42,	2,	"表三相潮流反向总次数"},//ard17
	{0x43,	2,	"电能表编程总次数"},//ard18
	{0x44,	4,	"A相电压偏差越限"},	//ard14
	{0x45,	4,	"B相电压偏差越限"},	//ard14  
	{0x46,	4,	"c相电压偏差越限"},	//ard14 
	{0x47,	4,	"频率偏差越限"},	//ard14
	{0x48,	4,	"A相闪变越限"},		//ard14
	{0x49,	4,	"B相闪变越限"},		//ard14
	{0x4A,	4,	"C相闪变越限"},		//ard14
	{0x4B,	4,	"电压不平衡越限"},	//ard14
	{0x4C,	7,	"发现未知电表"},	//ard22
	{0x4D,	4,	"表端钮盒开启告警"},//ard11
	{0x4E,	4,	"表盖开启告警"},	//ard11
};
void ViewAlarmInfo(HPARA hPara)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	
	CHECKPTR0(pWin);
    nNo = (int)(DWORD)hPara;
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnCreate = OnCreate;
	SetWinStruct( p,g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
TTime time,tGet;
TSysCfg *pSys=&gSysCfg;
TCsgAlm pTAlm; 
TAlmType *p=NULLP;
WORD wMPNo= 0xFFFF,wType = 0xFFFF;
DWORD dwAlmSum = csgAllAlmCnt();
WORD wIndex;
	
	SetLineInfo(FONT16,4);
	SetTxtStyle( 0, PS_WIN_LEFT );
	if (csgReadAlm(wMPNo,wType,&time,(DWORD)(dwAlmSum-nNo),&pTAlm))
	{
		wIndex = getIndex(pTAlm.byAlmNo);
		if (wIndex < ArraySize(AlmType))
			SetPageMax(AlmType[wIndex].byPageNum);
		else
			Trace("wIndex:%u pTAlm.byAlmNo:%u",wIndex,pTAlm.byAlmNo);
	}
	if (dwAlmSum<(DWORD)nNo)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "      告警信息");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  无第%03d条告警事件",nNo);
		return;
	}

	if (csgReadAlm(wMPNo,wType,&time,(DWORD)(dwAlmSum-nNo),&pTAlm))
	{
		if (0 == nPage)
		{
			Sec2Time(pTAlm.dwTime,&tGet);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "告警编号: %03d",(dwAlmSum-nNo+1));
			DF_sprintf( g_wsTxt[nInd++].szBuf, "告警编码: E20000%02X",pTAlm.byAlmNo );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "测量点号: %03d",pTAlm.wMPNo);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "%s",AlmType[getIndex(pTAlm.byAlmNo)].szAlmName);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "告警状态:%s",szStat[pTAlm.byStatus]);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",
				tGet.wYear,tGet.Mon,tGet.Day,tGet.Hour,tGet.Min,tGet.Sec);
		}
#if(FALSE)
		switch(pTAlm.byType)
		{
		case 2: DispArd2(pTAlm,nPage);	break;
		case 3: DispArd3(pTAlm,nPage);	break;
		case 4: DispArd4(pTAlm,nPage);	break;
		case 5: DispArd5(pTAlm,nPage);	break;
		case 6: DispArd6(pTAlm,nPage);	break;
		case 7: DispArd7(pTAlm,nPage);	break;
		case 8: DispArd8(pTAlm,nPage);	break;
		case 9: DispArd9(pTAlm,nPage);	break;
		case 10: DispArd10(pTAlm,nPage);	break;
		case 11: DispArd11(pTAlm,nPage);	break;
		case 12: DispArd12(pTAlm,nPage);	break;
		case 13: DispArd13(pTAlm,nPage);	break;
		case 14: DispArd14(pTAlm,nPage);	break;
		case 15: DispArd15(pTAlm,nPage);	break;
		case 16: DispArd16(pTAlm,nPage);	break;
		case 17: DispArd17(pTAlm,nPage);	break;
		case 18: DispArd18(pTAlm,nPage);	break;
		case 19: DispArd19(pTAlm,nPage);	break;
		case 20: DispArd20(pTAlm,nPage);	break;
		case 21: DispArd21(pTAlm,nPage);	break;
		case 22: DispArd22(pTAlm,nPage);	break;			
		}
#endif
	}
	else
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "告警信息");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "读取第%03d条告警事件",nNo);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "读取失败");
	}
}

void OnCreate(HPARA hPara)
{
	DWORD dwAlmSum = csgAllAlmCnt();
	WORD wMPNo= 0xFFFF,wType = 0xFFFF;
	TTime time;
	TCsgAlm pTAlm; 
	
	if (dwAlmSum < (DWORD)nNo)
	{
		SetPageMax( 1 );
	}
	else
	{	
		csgReadAlm(wMPNo,wType,&time,(DWORD)(dwAlmSum-nNo+1),&pTAlm);
		SetPageMax(pTAlm.byType);
	}
}


void DispArd2(TCsgAlm pTAlm,int nPage)
{
int nInd = 0,w;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电度(kWh)");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard2.DD[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard2.DD[w]/1000,(pTAlm.Ard.Ard2.DD[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
	else if (nPage == 2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电压(V)");
		for (w=0;w<3;w++)
		{
			if((DWORD)pTAlm.Ard.Ard2.YC[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %3d.%d",szVol[w],pTAlm.Ard.Ard2.YC[w]/100,(pTAlm.Ard.Ard2.YC[w]%100)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxx.x",szVol[w]);
		}
	}
	else if (nPage == 3)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电流(A)");
		for (w=0;w<3;w++)
		{
			if((DWORD)pTAlm.Ard.Ard2.YC[w+3] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard2.YC[w+3]<0)
				{
					pTAlm.Ard.Ard2.YC[w+3] = 0-pTAlm.Ard.Ard2.YC[w+3];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%3d.%03d",szCur[w],pTAlm.Ard.Ard2.YC[w+3]/1000,pTAlm.Ard.Ard2.YC[w+3]%1000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %3d.%03d",szCur[w],pTAlm.Ard.Ard2.YC[w+3]/1000,pTAlm.Ard.Ard2.YC[w+3]%1000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxx.xxx",szCur[w]);
		}
	}
	else if (nPage == 4)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时有功功率 KW");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard2.YC[w+6] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard2.YC[w+6]<0)
				{
					pTAlm.Ard.Ard2.YC[w+6] = 0-pTAlm.Ard.Ard2.YC[w+6];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%2d.%04d",szFV[w],pTAlm.Ard.Ard2.YC[w+6]/10000,pTAlm.Ard.Ard2.YC[w+6]%10000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%04d",szFV[w],pTAlm.Ard.Ard2.YC[w+6]/10000,pTAlm.Ard.Ard2.YC[w+6]%10000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xxxx",szFV[w]);
		}
	}
	else if (nPage == 5)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时无功功率 KVar");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard2.YC[w+10] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard2.YC[w+10]<0)
				{
					pTAlm.Ard.Ard2.YC[w+10] =0-pTAlm.Ard.Ard2.YC[w+10];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%2d.%04d",szFV[w],pTAlm.Ard.Ard2.YC[w+10]/10000,pTAlm.Ard.Ard2.YC[w+10]%10000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%04d",szFV[w],pTAlm.Ard.Ard2.YC[w+10]/10000,pTAlm.Ard.Ard2.YC[w+10]%10000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xxxx",szFV[w]);	
		}
	}
	else if (nPage == 6)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时功率因数");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard2.YC[w+14] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard2.YC[w+14]<0)
				{
					pTAlm.Ard.Ard2.YC[w+14]= 0-pTAlm.Ard.Ard2.YC[w+14];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%d.%03d",szFV[w],pTAlm.Ard.Ard2.YC[w+14]/10000,(pTAlm.Ard.Ard2.YC[w+14]%10000)/10);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %d.%03d",szFV[w],pTAlm.Ard.Ard2.YC[w+14]/10000,(pTAlm.Ard.Ard2.YC[w+14]%10000)/10);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: x.xxxx",szFV[w]);
		}
	}
	
}

void DispArd3(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前电度(kWh)");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard3.DDbef[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard3.DDbef[w]/1000,(pTAlm.Ard.Ard3.DDbef[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
	else if (nPage == 2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前电压(V)");
		for (w=0;w<3;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCbef[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %3d.%d",szVol[w],pTAlm.Ard.Ard3.YCbef[w]/100,(pTAlm.Ard.Ard3.YCbef[w]%100)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxx.x",szVol[w]);
		}
	}
	else if (nPage == 3)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前电流(A)");
		for (w=0;w<3;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCbef[w+3] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCbef[w+3]<0)
				{
					pTAlm.Ard.Ard3.YCbef[w+3] = 0-pTAlm.Ard.Ard3.YCbef[w+3];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%3d.%03d",szCur[w],pTAlm.Ard.Ard3.YCbef[w+3]/1000,pTAlm.Ard.Ard3.YCbef[w+3]%1000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %3d.%03d",szCur[w],pTAlm.Ard.Ard3.YCbef[w+3]/1000,pTAlm.Ard.Ard3.YCbef[w+3]%1000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxx.xxx",szCur[w]);
		}
	}
	else if (nPage == 4)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前有功功率 KW");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCbef[w+6] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCbef[w+6]<0)
				{
					pTAlm.Ard.Ard3.YCbef[w+6] = 0-pTAlm.Ard.Ard3.YCbef[w+6];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%2d.%04d",szFV[w],pTAlm.Ard.Ard3.YCbef[w+6]/10000,pTAlm.Ard.Ard3.YCbef[w+6]%10000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%04d",szFV[w],pTAlm.Ard.Ard3.YCbef[w+6]/10000,pTAlm.Ard.Ard3.YCbef[w+6]%10000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xxxx",szFV[w]);
		}
	}
	else if (nPage == 5)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前无功功率 KVar");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCbef[w+10] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCbef[w+10]<0)
				{
					pTAlm.Ard.Ard3.YCbef[w+10] = 0-pTAlm.Ard.Ard3.YCbef[w+10];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%2d.%04d",szFV[w],pTAlm.Ard.Ard3.YCbef[w+10]/10000,pTAlm.Ard.Ard3.YCbef[w+10]%10000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%04d",szFV[w],pTAlm.Ard.Ard3.YCbef[w+10]/10000,pTAlm.Ard.Ard3.YCbef[w+10]%10000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xxxx",szFV[w]);
		}
	}
	else if (nPage == 6)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前功率因数");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCbef[w+14] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCbef[w+14]<0)
				{
					pTAlm.Ard.Ard3.YCbef[w+14] = 0-pTAlm.Ard.Ard3.YCbef[w+14];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%d.%03d",szFV[w],pTAlm.Ard.Ard3.YCbef[w+14]/10000,(pTAlm.Ard.Ard3.YCbef[w+14]%10000)/10);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %d.%03d",szFV[w],pTAlm.Ard.Ard3.YCbef[w+14]/10000,(pTAlm.Ard.Ard3.YCbef[w+14]%10000)/10);
				}
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: x.xxx",szFV[w]);
			}
		}
	}
	else if (nPage == 7)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后电度(kWh)");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.DDaft[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard3.DDaft[w]/1000,(pTAlm.Ard.Ard3.DDaft[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
	else if (nPage == 8)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后电压(V)");
		for (w=0;w<3;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCaft[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %3d.%d",szVol[w],pTAlm.Ard.Ard3.YCaft[w]/100,(pTAlm.Ard.Ard3.YCaft[w]%100)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxx.x",szVol[w]);
		}
	}
	else if (nPage == 9)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后电流(A)");
		for (w=0;w<3;w++)
		{
			if((DWORD)pTAlm.Ard.Ard3.YCaft[w+3] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCaft[w+3]<0)
				{
					pTAlm.Ard.Ard3.YCaft[w+3] = 0-pTAlm.Ard.Ard3.YCaft[w+3];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%3d.%03d",szCur[w],pTAlm.Ard.Ard3.YCaft[w+3]/1000,pTAlm.Ard.Ard3.YCaft[w+3]%1000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %3d.%03d",szCur[w],pTAlm.Ard.Ard3.YCaft[w+3]/1000,pTAlm.Ard.Ard3.YCaft[w+3]%1000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxx.xxx",szCur[w]);
		}
	}
	else if (nPage == 10)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后有功功率 KW");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard3.YCaft[w+6] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCaft[w+6]<0)
				{
					pTAlm.Ard.Ard3.YCaft[w+6] = 0-pTAlm.Ard.Ard3.YCaft[w+6];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%2d.%04d",szFV[w],pTAlm.Ard.Ard3.YCaft[w+6]/10000,pTAlm.Ard.Ard3.YCaft[w+6]%10000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%04d",szFV[w],pTAlm.Ard.Ard3.YCaft[w+6]/10000,pTAlm.Ard.Ard3.YCaft[w+6]%10000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xxxx",szFV[w]);
		}
	}
	else if (nPage == 11)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后无功功率 KVar");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard3.YCaft[w+10] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCaft[w+10]<0)
				{
					pTAlm.Ard.Ard3.YCaft[w+10] = 0-pTAlm.Ard.Ard3.YCaft[w+10];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%xd.%04d",szFV[w],pTAlm.Ard.Ard3.YCaft[w+10]/10000,pTAlm.Ard.Ard3.YCaft[w+10]%10000);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %xd.%04d",szFV[w],pTAlm.Ard.Ard3.YCaft[w+10]/10000,pTAlm.Ard.Ard3.YCaft[w+10]%10000);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: x.xxxx",szFV[w]);
		}
	}
	else if (nPage == 12)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后功率因数");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard3.YCaft[w+14] != 0xFFFFFFFF)
			{
				if (pTAlm.Ard.Ard3.YCaft[w+14]<0)
				{
					pTAlm.Ard.Ard3.YCaft[w+14] = 0-pTAlm.Ard.Ard3.YCaft[w+14];
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s:-%d.%03d",szFV[w],pTAlm.Ard.Ard3.YCaft[w+14]/10000,(pTAlm.Ard.Ard3.YCaft[w+14]%10000)/10);
				}
				else
				{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %d.%03d",szFV[w],pTAlm.Ard.Ard3.YCaft[w+14]/10000,(pTAlm.Ard.Ard3.YCaft[w+14]%10000)/10);
				}
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: x.xxx",szFV[w]);
		}
	}
}

void DispArd4(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电度(kWh)");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard4.DD[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard4.DD[w]/1000,(pTAlm.Ard.Ard4.DD[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "剩余金额: %d(元)",pTAlm.Ard.Ard4.dwLeftDD);
	}
	
}

void DispArd5(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电度(kWh)");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard5.DD[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard5.DD[w]/1000,(pTAlm.Ard.Ard5.DD[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
	else if (nPage == 2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前PT:%05d",pTAlm.Ard.Ard5.PTbef);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前CT:%05d",pTAlm.Ard.Ard5.CTbef);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后PT:%05d",pTAlm.Ard.Ard5.PTaft);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后CT:%05d",pTAlm.Ard.Ard5.CTaft);
	}
}

void DispArd6(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电度(kWh)");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard6.DD[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard6.DD[w]/1000,(pTAlm.Ard.Ard6.DD[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
	else if (nPage == 2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前电表常数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "有功:%06d p/(kWh)",pTAlm.Ard.Ard6.AConstbef);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "无功:%06d p/(kVarh)",pTAlm.Ard.Ard6.RConstbef);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后电表常数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "有功:%06d p/(kWh)",pTAlm.Ard.Ard6.AConstaft);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "无功:%06d p/(kVarh)",pTAlm.Ard.Ard6.RConstaft);
	}	
}

void DispArd7(TCsgAlm pTAlm,int nPage)
{
int nInd = 0,w;
TTime tXl;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电度(kWh)");
		for (w=0;w<4;w++)
		{
			if(pTAlm.Ard.Ard7.DD[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard7.DD[w]/1000,(pTAlm.Ard.Ard7.DD[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
	else if (nPage == 2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "总最大需量及发生时间");
		if (pTAlm.Ard.Ard7.XL[0].dwValue != 0xFFFFFF)
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功: %2d.%04d kW",pTAlm.Ard.Ard7.XL[0].dwValue/10000,pTAlm.Ard.Ard7.XL[0].dwValue%10000);
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			Sec2Time(pTAlm.Ard.Ard7.XL[0].dwTime,&tXl);
			DF_sprintf(g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",tXl.wYear,tXl.Mon,tXl.Day,tXl.Hour,tXl.Min,tXl.Sec);
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功: %**.****");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"YYYY-MM-DD HH:mm:SS");
		}
		
		if (pTAlm.Ard.Ard7.XL[1].dwValue != 0xFFFFFF)
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",tXl.wYear,tXl.Mon,tXl.Day,tXl.Hour,tXl.Min,tXl.Sec);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功: %2d.%04d kW",pTAlm.Ard.Ard7.XL[1].dwValue/10000,pTAlm.Ard.Ard7.XL[1].dwValue%10000);
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			Sec2Time(pTAlm.Ard.Ard7.XL[1].dwTime,&tXl);
			DF_sprintf(g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",tXl.wYear,tXl.Mon,tXl.Day,tXl.Hour,tXl.Min,tXl.Sec);
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功: %**.****");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"YYYY-MM-DD HH:mm:SS");
		}
	}
	else if (nPage ==3)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "组合需量及发生时间");
		if (pTAlm.Ard.Ard7.XL[2].dwValue != 0xFFFFFF)
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "无功 I: %2d.%04d kW",pTAlm.Ard.Ard7.XL[2].dwValue/10000,pTAlm.Ard.Ard7.XL[2].dwValue%10000);
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			Sec2Time(pTAlm.Ard.Ard7.XL[2].dwTime,&tXl);
			DF_sprintf(g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",tXl.wYear,tXl.Mon,tXl.Day,tXl.Hour,tXl.Min,tXl.Sec);
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "无功 I: %**.****");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"YYYY-MM-DD HH:mm:SS");
		}
		if (pTAlm.Ard.Ard7.XL[3].dwValue != 0xFFFFFF)
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "无功II: %2d.%04d kW",pTAlm.Ard.Ard7.XL[3].dwValue/10000,pTAlm.Ard.Ard7.XL[3].dwValue%10000);
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			Sec2Time(pTAlm.Ard.Ard7.XL[3].dwTime,&tXl);
			DF_sprintf(g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",tXl.wYear,tXl.Mon,tXl.Day,tXl.Hour,tXl.Min,tXl.Sec);
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "无功II: %**.****");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"发生时间:");
			DF_sprintf(g_wsTxt[nInd++].szBuf,"YYYY-MM-DD HH:mm:SS");
		}
	}
}

void DispArd8(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	char *szPrix[] = {"发生前","状态字","数据块"};
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前状态字数据块");
		for (w=0;w<7;w++)
		{
			if (w<3)
			{
				if(pTAlm.Ard.Ard8.oldStatus[w] != 0xFFFFFF)
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s |%d: %04X",szPrix[w],w+1,pTAlm.Ard.Ard8.oldStatus[w]);
				else
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s |%d: HHHH",szPrix[w],w+1);
			}
			else
			{
				if(pTAlm.Ard.Ard8.oldStatus[w] != 0xFFFFFF)
					DF_sprintf( g_wsTxt[nInd++].szBuf, "       |%d: %04X",w+1,pTAlm.Ard.Ard8.oldStatus[w]);
				else
					DF_sprintf( g_wsTxt[nInd++].szBuf, "       |%d: HHHH",w+1);
			}
		}
	}	
	else if (nPage ==2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后状态字数据块");
		for (w=0;w<7;w++)
		{
			if (w<3)
			{
				if(pTAlm.Ard.Ard8.newStatus[w] != 0xFFFFFF)
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s |%d: %04X",szPrix[w],w+1,pTAlm.Ard.Ard8.newStatus[w]);
				else
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s |%d: HHHH",szPrix[w],w+1);
			}
			else
			{
				if(pTAlm.Ard.Ard8.newStatus[w] != 0xFFFFFF)
					DF_sprintf( g_wsTxt[nInd++].szBuf, "       |%d: %04X",w+1,pTAlm.Ard.Ard8.newStatus[w]);
				else
					DF_sprintf( g_wsTxt[nInd++].szBuf, "       |%d: HHHH",w+1);
			}
		}
	}
}

void DispArd9(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生前输入开关数据块");
		for (w=0;w<15;w++)
		{
			if((pTAlm.Ard.Ard9.dwOldYX>>w)&BIT0)
				strcat(g_wsTxt[nInd].szBuf,"1");
			else
				strcat(g_wsTxt[nInd].szBuf,"0");
		}
		nInd++;
		DF_sprintf( g_wsTxt[nInd++].szBuf, "");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生后输入开关数据块");
		for (w=0;w<15;w++)
		{
			if((pTAlm.Ard.Ard9.dwNewStatus>>w)&BIT0)
				strcat(g_wsTxt[nInd].szBuf,"1");
			else
				strcat(g_wsTxt[nInd].szBuf,"0");
		}
	}
}

void DispArd10(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "月通信流量");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  ");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  ");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%08d kB",pTAlm.Ard.Ard10.dwMonFlow);
	}
}

void DispArd11(TCsgAlm pTAlm,int nPage)
{
	int nInd = 0,w;
	char *szPref[]={"正有","反有","一无","二无","三无","四无"};
	
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "表端钮盒或盖开启次数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  ");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  ");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%06d 次",pTAlm.Ard.Ard11.dwNum);
	}	
	else if (nPage == 2)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  发生前数据");
		for(w=0;w<6;w++)
		{
			if((DWORD)pTAlm.Ard.Ard11.DDbef[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szPref[w],pTAlm.Ard.Ard11.DDbef[w]/1000,(pTAlm.Ard.Ard11.DDbef[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szPref[w]);
		}
	}
	else if (nPage == 3)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  发生后数据");
		for(w=0;w<6;w++)
		{
			if((DWORD)pTAlm.Ard.Ard11.DDbef[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szPref[w],pTAlm.Ard.Ard11.DDaft[w]/1000,(pTAlm.Ard.Ard11.DDaft[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szPref[w]);
		}
	}
}

void DispArd12(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
char szTmp[17],szFinal[17];

	if (nPage == 1)
	{
		memset(szTmp,0,sizeof(szTmp));
		memset(szFinal,0,sizeof(szFinal));
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电表状态字");
		DF_sprintf(szTmp,"%02X",pTAlm.Ard.Ard12.wStatus);
		strcat(szFinal,szTmp);
		DF_sprintf( g_wsTxt[nInd++].szBuf,szFinal);
	}
}

void DispArd13(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
TTime tGet;

	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时数据");
		Sec2Time(pTAlm.Ard.Ard13.dwMetTime,&tGet);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "电表日期时间");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",
			tGet.wYear,tGet.Mon,tGet.Day,tGet.Hour,tGet.Min,tGet.Sec);
		Sec2Time(pTAlm.Ard.Ard13.dwSysTime,&tGet);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "终端日期时间");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%04d-%02d-%02d %02d:%02d:%02d",
			tGet.wYear,tGet.Mon,tGet.Day,tGet.Hour,tGet.Min,tGet.Sec);
	}	
}

void DispArd14(TCsgAlm pTAlm,int nPage)
{
int nInd = 0,w;
char *szPref[] = {"长时","短时"};
	if (nPage == 1)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf," 发生时总谐波含有量");

		for(w=0;w<3;w++)
		{
			if((WORD)pTAlm.Ard.Ard14.VXB[w] != 0xFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%02d %%",szVol[w],pTAlm.Ard.Ard14.VXB[w]/100,pTAlm.Ard.Ard14.VXB[w]%100);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xx",szVol[w]);
		}
		for(w=0;w<3;w++)
		{
			if((WORD)pTAlm.Ard.Ard14.IXB[w] != 0xFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%02d %%",szCur[w],pTAlm.Ard.Ard14.IXB[w]/100,pTAlm.Ard.Ard14.IXB[w]%100);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xx",szVol[w]);
		}
	}
	else if (nPage ==2)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf," 发生时偏差最大值");
		
		for(w=0;w<3;w++)
		{
			if((WORD)pTAlm.Ard.Ard14.Vbias[w] != 0xFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %2d.%02d %%",szVol[w],pTAlm.Ard.Ard14.Vbias[w]/100,pTAlm.Ard.Ard14.Vbias[w]%100);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xx.xx",szVol[w]);
		}
		if((WORD)pTAlm.Ard.Ard14.Vbias[w] != 0xFFFF)
			DF_sprintf( g_wsTxt[nInd++].szBuf, "频率: %2d.%02d %%",szVol[w],pTAlm.Ard.Ard14.Freqbias/100,pTAlm.Ard.Ard14.Freqbias%100);
		else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "频率: xx.xx");
	}
	else if (nPage ==3)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf," 电压不平衡度最大值:");
		for (w=0;w<3;w++)
		{
			if((WORD)pTAlm.Ard.Ard14.Vbias[w] != 0xFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%2d.%02d %%",szVol[w],pTAlm.Ard.Ard14.wUnbal_Vmax/100,pTAlm.Ard.Ard14.wUnbal_Vmax%100);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, " xx.xx");
		}
		for (w=0;w<2;w++)
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf," %s闪变最大值:%d",szPref[w],pTAlm.Ard.Ard14.Flicker[w]);
			if((WORD)pTAlm.Ard.Ard14.Flicker[w] != 0xFFFF)
				DF_sprintf(g_wsTxt[nInd++].szBuf," %s闪变最大值:%d",szPref[w],pTAlm.Ard.Ard14.Flicker[w]);
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf," %s闪变最大值:**",szPref[w]);
		}
		DF_sprintf(g_wsTxt[nInd++].szBuf," 电压总畸变最大值");
		if((WORD)pTAlm.Ard.Ard14.wVdistortion != 0xFFFF)
			DF_sprintf( g_wsTxt[nInd++].szBuf, "%2d.%02d %%",szVol[w],pTAlm.Ard.Ard14.wVdistortion/100,pTAlm.Ard.Ard14.wVdistortion%100);
		else
				DF_sprintf( g_wsTxt[nInd++].szBuf, " xx.xx");
	}

}

void DispArd15(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时数据");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "A、B、C相失压总次数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 次",pTAlm.Ard.Ard15.Num[0]+pTAlm.Ard.Ard15.Num[1]+pTAlm.Ard.Ard15.Num[2]);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "总累计时间");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 分",pTAlm.Ard.Ard15.staTime[0]+pTAlm.Ard.Ard15.staTime[1]+pTAlm.Ard.Ard15.staTime[2]);
	}
}

void DispArd16(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时数据");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "A、B、C相失流总次数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 次",pTAlm.Ard.Ard16.Num[0]+pTAlm.Ard.Ard16.Num[1]+pTAlm.Ard.Ard16.Num[2]);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "总累计时间");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 分",pTAlm.Ard.Ard16.staTime[0]+pTAlm.Ard.Ard16.staTime[1]+pTAlm.Ard.Ard16.staTime[2]);
	}
	
}

void DispArd17(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时数据");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "A、B、C相潮流反向");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "总次数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 次",pTAlm.Ard.Ard17.Num[0]+pTAlm.Ard.Ard17.Num[1]+pTAlm.Ard.Ard17.Num[2]);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "总累计时间");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 分",pTAlm.Ard.Ard17.staTime[0]+pTAlm.Ard.Ard17.staTime[1]+pTAlm.Ard.Ard17.staTime[2]);
	}	
}

void DispArd18(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时数据");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "  ");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "编程总次数");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "%d 次",pTAlm.Ard.Ard18.dwNum);
	}	
}

void DispArd19(TCsgAlm pTAlm,int nPage)
{
int nInd = 0,w;
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发生时电度(kWh)");
		for (w=0;w<4;w++)
		{
			if((DWORD)pTAlm.Ard.Ard19.DD[w] != 0xFFFFFFFF)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",szDD[w],pTAlm.Ard.Ard19.DD[w]/1000,(pTAlm.Ard.Ard19.DD[w]%1000)/10);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: xxxxxx.xx",szDD[w]);
		}
	}
}

void DispArd20(TCsgAlm pTAlm,int nPage)
{
int nInd = 0;
char *szPref[]={"未知","暂降","暂升","短时中断"};
	if ((pTAlm.Ard.Ard20.byFlickType<=0)||(pTAlm.Ard.Ard20.byFlickType>3))
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf,"类型: %s",szPref[0]);
	}
	else
		DF_sprintf(g_wsTxt[nInd++].szBuf,"类型: %s",szPref[pTAlm.Ard.Ard20.byFlickType]);
	if(pTAlm.Ard.Ard20.wSustainTime<0)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf,"持续时间: **** ms");
	}
	else
		DF_sprintf(g_wsTxt[nInd++].szBuf,"持续时间: %04d ms",szPref[pTAlm.Ard.Ard20.wSustainTime]);
	if(pTAlm.Ard.Ard20.dwVolt<0)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf,"电压极值: ***.* V");
	}
	else
		DF_sprintf(g_wsTxt[nInd++].szBuf,"电压极值: %d.%d V",pTAlm.Ard.Ard20.dwVolt/10,pTAlm.Ard.Ard20.dwVolt%10);		
}

void DispArd21(TCsgAlm pTAlm,int nPage)
{
int nInd = 0,w,i,k;
WORD wMPNo;

	DF_sprintf( g_wsTxt[nInd++].szBuf, "失败的测量点号:");
	for (i = 0; i < 100; i++)
	{
		for (w  = 0 ; w < 8 ; w++)
		{
			if(pTAlm.Ard.Ard21.MPFlag[i]&(1<<w))
			{	
				wMPNo = i*8+w;
				if(k > 40)
				{
					break;
				}
				DF_sprintf(g_wsTxt[nInd].szBuf+(k%5)*6,"%04d  ",wMPNo);
				if(k%5 == 0)
				{
					nInd++;
				}
				k++;
			}
		}
	}
}

void DispArd22(TCsgAlm pTAlm,int nPage)
{
int nInd = 0,w,i;
BYTE byAddr[6];
char *szPref[] = {"无效","A相","B相","C相","备用"};
	if (nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     发生时数据");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "发现电表数:  %d 块",pTAlm.Ard.Ard22.byNum);
	}	
	for (w=0;w<pTAlm.Ard.Ard22.byNum;w++)
	{
		memcpy(byAddr,pTAlm.Ard.Ard22.SMeter->Addr,6);
		for (i=0;i<4;i++)
		{
			if((((pTAlm.Ard.Ard22.SMeter->byPhase)>>i)+5)==0) 
				break;
			if((((pTAlm.Ard.Ard22.SMeter->byPhase)>>i)+5)&BIT0)
				break;
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "   第 %d 块电表信息",w+1);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "表地址: %X%X%X%X%X%X",byAddr[5],byAddr[4],byAddr[3],byAddr[2],byAddr[1],byAddr[0]);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "实际相位: %s",szPref[i]);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "信号品质: %d",pTAlm.Ard.Ard22.SMeter->byPhase&0x0F);
	}
}


BYTE getIndex(BYTE byType)
{
int i = 0;
	for (i;i<0x4E;i++)
	{
		if (byType == AlmType[i].byAlmNoIndex)
			break;
	}
	if (i>=0x4E)	
	{
		return 1;
	}
	return (BYTE)i;
}
#endif//#if(MD_CSG2015)