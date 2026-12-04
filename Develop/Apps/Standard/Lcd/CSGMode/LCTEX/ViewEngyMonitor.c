#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : MenuEngyMonitor.c 
//	文件功能 : 
//	作    者 : 孙宏伟
//	创建时间 : 2015年2月6日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
YBJ 2015年9月30日 谐波检测数据顺序修改
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#include "../../LCDcfg.h"
static void OnPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
static int nType;
static WORD wMPNo;
extern BYTE byLineShow;
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
static char *IsUI[] = {"电压", "电流"};
static void ViewHarmonic(int nPage);//查看谐波数据
static void ViewVolMoni(int nPage);	//查看电压监测
static void ViewVolLmt(int nPage);	//查看电压不平衡
static void ViewCurLmt(int nPage);	//查看电流不平衡
static void ViewMonFac(int nPage);	//查看功率因数区段统计

static void ViewHarmomicMonth(int nPage);
static void ViewHarmomicDAY(int nPage);
static void ViewHarmomicI(int nPage);
static void ViewHarmomicU(int nPage);

void ViewEnergyMonitor(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;
	
	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	nType = (int)(HPARA)hUser;
	p->fOnPaint  = OnPaint;
	p->fOnDestroy = OnDestroy;
	
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}


void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnPaint(HPARA hPara,int nPage)
{
int nIndx = 0;

	wMPNo = GetJCMPNo();
	if(wMPNo == 0xFFFF)
	{
		SetPageMax(1);
		SetTxtStyle( 0, 1|PS_WIN_LEFT );
		DF_sprintf( g_wsTxt[nIndx++].szBuf, "" );
		DF_sprintf( g_wsTxt[nIndx++].szBuf, "" );
        DF_sprintf( g_wsTxt[nIndx++].szBuf, "  无交采计量点" );
		DF_sprintf( g_wsTxt[nIndx++].szBuf, "" );
        DF_sprintf( g_wsTxt[nIndx++].szBuf, "请添加交采计量点!" );
	}
	else
	{
		switch(nType)
		{
		default:
		case ENGY_MON_HARMO:	ViewHarmonic( nPage);	break;
		case ENGY_MON_VOLT:		ViewVolMoni( nPage);	break;
		case ENGY_MON_VOL_LMT:	ViewVolLmt( nPage);		break;
		case ENGY_MON_CUR_LMT:	ViewCurLmt( nPage);		break;
		case ENGY_MON_FAC:		ViewMonFac( nPage);		break;
		}
	}

}

void ViewHarmonic(int nPage)
{
	SetPageMax(53);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	if ((nPage>=0)&&(nPage<9))
	{
		ViewHarmomicU(nPage);
	}
	else if ((nPage>=9)&&(nPage<18))
	{
		ViewHarmomicI(nPage);
	}
	else if (nPage==18)
	{
		ViewHarmomicDAY(nPage);
	}
	else if (nPage==19)
	{
		ViewHarmomicMonth(nPage);
	}
	else if ((nPage>=20)&&(nPage<50))
	{
		ViewHarmomicDAY(nPage);
	}
	else
	{
		ViewHarmomicMonth(nPage);
	}
}

void ViewVolMoni(int nPage)
{
int nIndx = 0;
char *szU[] = {"总","A相","B相","C相"};
DWORD dwDate[6] = {0};

	SetPageMax(4);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	mpCSGReadLCDHg(wMPNo,(DWORD)nPage,dwDate);
	DF_sprintf(g_wsTxt[nIndx++].szBuf," 当日%s电压合格率",szU[nPage]);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"电压合格率: %d.%02d%%",dwDate[0]/100,dwDate[0]%100);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"累计时间:   %05d分",dwDate[1]);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"超上限电压: %d.%02d%%",dwDate[2]/100,dwDate[2]%100);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"累计时间:   %05d分",dwDate[3]);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"超下限电压: %d.%02d%%",dwDate[4]/100,dwDate[4]%100);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"累计时间:   %05d分",dwDate[5]);
}
void ViewVolLmt(int nPage)
{
int nIndx = 0;
TTime time;
TMM Unbal_MM;
DWORD dwData;

	SetPageMax(4);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	GetTime(&time);
	if (nPage == 0)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当日电压不平衡统计");
		mpCSGReadUnbal(0,MTP_MM,3,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
		mpCSGReadUnbal(0,MTP_MM,5,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
	}
	else if (nPage ==1)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当日电压不平衡统计");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  ");
		mpCSGReadUnbal(0,MTP_STA,16,(BYTE *)&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"平均值:    %d.%02d%%",dwData/100,dwData%100);
		mpCSGReadUnbal(0,MTP_MM,7,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"95%%概率值: %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		mpCSGReadUnbal(0,MTP_STA,12,((BYTE *)&dwData));
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"越限累计时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"        %d 分",dwData);
	}
	else if (nPage == 2)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当月电压不平衡统计");
		mpCSGReadUnbal(1,MTP_MM,1,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
		mpCSGReadUnbal(1,MTP_MM,3,(BYTE*)&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
	}
	else if (nPage ==3)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当月电压不平衡统计");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  ");
		mpCSGReadUnbal(1,MTP_STA,16,(BYTE*)&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"平均值:    %d.%02d%%",dwData/100,dwData%100);
		mpCSGReadUnbal(1,MTP_MM,5,(BYTE*)&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"95%%概率值: %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		mpCSGReadUnbal(1,MTP_STA,12,(BYTE*)&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"越限累计时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"        %d 分",dwData);
	}
}
void ViewCurLmt(int nPage)
{
int nIndx = 0;
TTime time;
TMM Unbal_MM;
DWORD dwData;
	
	SetPageMax(4);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	GetTime(&time);
	if (nPage == 0)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当日电流不平衡统计");
		mpCSGReadUnbal(0,MTP_MM,2,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
		mpCSGReadUnbal(0,MTP_MM,4,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
	}
	else if (nPage ==1)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当日电流不平衡统计");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  ");
		mpCSGReadUnbal(0,MTP_STA,15,(BYTE* )&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"平均值:    %d.%02d%%",dwData/100,dwData%100);
		mpCSGReadUnbal(0,MTP_MM,6,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"95%%概率值: %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		mpCSGReadUnbal(0,MTP_STA,12,(BYTE* )&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"越限累计时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"        %d 分",dwData);
	}
	else if (nPage == 2)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当月电流不平衡统计");
		mpCSGReadUnbal(1,MTP_MM,0,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最大值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
		mpCSGReadUnbal(1,MTP_MM,2,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值:    %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"最小值发生时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Unbal_MM.Time.wYear,Unbal_MM.Time.Mon,Unbal_MM.Time.Day
											,Unbal_MM.Time.Hour,Unbal_MM.Time.Min);
	}
	else if (nPage ==3)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当月电流不平衡统计");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  ");
		mpCSGReadUnbal(1,MTP_STA,15,(BYTE* )&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"平均值:    %d.%02d%%",dwData/100,dwData%100);
		mpCSGReadUnbal(1,MTP_MM,4,(BYTE* )&Unbal_MM);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"95%%概率值: %d.%02d%%",Unbal_MM.dwValue/100,Unbal_MM.dwValue%100);
		mpCSGReadUnbal(1,MTP_STA,12,(BYTE* )&dwData);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"越限累计时间:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"        %d 分",dwData);
	}
}
void ViewMonFac(int nPage)
{
int nIndx = 0;
BYTE byI;
DWORD dwTime[10] ={0},dwTotal = 0;
	
	SetPageMax(4);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	if (nPage == 0)
	{
		for(byI=0;byI<=9;byI++)
		{
			if(mpCSGReadPF(0,0,&dwTime[byI],byI))
				dwTotal = dwTotal+dwTime[byI];
		}
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"功率因数日区段统计");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"检测时间  :%5d分",dwTotal);
		for(byI=0;byI<5;byI++)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"区段%02d时间:%5d分",byI+1,dwTime[byI]);
		}
	}
	else if (nPage == 1)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"功率因数日区段统计");
		for(byI=5;byI<10;byI++)
		{
			mpCSGReadPF(0,0,&dwTime[byI],byI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"区段%02d时间:%5d分",byI+1,dwTime[byI]);
		}
	}
	else if (nPage == 2)
	{
		for(byI=0;byI<=9;byI++)
		{
			if(mpCSGReadPF(1,0,&dwTime[byI],byI))
				dwTotal = dwTotal+dwTime[byI];
		}
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"功率因数月区段统计");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"检测时间  :%5d分",dwTotal);
		for(byI=0;byI<5;byI++)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"区段%02d时间:%5d分",byI+1,dwTime[byI]);
		}
	}
	else if (nPage == 3)
	{

		DF_sprintf(g_wsTxt[nIndx++].szBuf,"功率因数月区段统计");
		for(byI=5;byI<10;byI++)
		{
			mpCSGReadPF(1,0,&dwTime[byI],byI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"区段%02d时间:%5d分",byI+1,dwTime[byI]);
		}
	}
}

void ViewHarmomicU(int nPage)
{
int nIndx = 0,nCount;
long AI;
const char *UDesc[] = {"Ua", "Ub", "Uc"};
const char *NumDesc[] = {" 总 :"," 二 :"," 三 :"," 四 :"," 五 :"," 六 :"," 七 :"," 八 :"," 九 :"," 十 :",
						 "十一:","十二:","十三:","十四:","十五:","十六:","十七:","十八:","十九:"};

	if((nPage%3) == 0)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  谐波含有率 %s(%%)",UDesc[(nPage/3)]);   
		for (nCount = 0;nCount<6;nCount++)
		{
			mpReadXB(wMPNo,nCount*12+(nPage/3),&AI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %s %d.%02d",NumDesc[nCount],AI/100,AI%100);
		}
	}
	else if ((nPage%3) == 1)
	{
		for (nCount = 6;nCount<13;nCount++)
		{
			mpReadXB(wMPNo,nCount*12+(nPage/3),&AI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %s %d.%02d",NumDesc[nCount],AI/100,AI%100);
		}
	}
	else if((nPage%3) == 2)
	{
		for (nCount = 13;nCount<19;nCount++)
		{
			mpReadXB(wMPNo,nCount*12+(nPage/3),&AI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %s %d.%02d",NumDesc[nCount],AI/100,AI%100);
		}
	}
}

void ViewHarmomicI(int nPage)
{
int nIndx = 0,nCount;
long AI;
const char *IDesc[] = {"Ia", "Ib", "Ic"};
const char *NumDesc[] = {" 总 :"," 二 :"," 三 :"," 四 :"," 五 :"," 六 :"," 七 :"," 八 :"," 九 :"," 十 :",
		"十一:","十二:","十三:","十四:","十五:","十六:","十七:","十八:","十九:"};
	
	if((nPage%3) == 0)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  谐波含有率 %s(%%)",IDesc[(nPage/3)-3]);   
		for (nCount = 0;nCount<6;nCount++)
		{
			mpReadXB(wMPNo,nCount*12+(nPage/3),&AI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %s %d.%02d",NumDesc[nCount],AI/100,AI%100);
		}
	}
	else if ((nPage%3) == 1)
	{
		for (nCount = 6;nCount<13;nCount++)
		{
			mpReadXB(wMPNo,nCount*12+(nPage/3),&AI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %s %d.%02d",NumDesc[nCount],AI/100,AI%100);
		}
	}
	else if((nPage%3) == 2)
	{
		for (nCount = 13;nCount<19;nCount++)
		{
			mpReadXB(wMPNo,nCount*12+(nPage/3),&AI);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %s %d.%02d",NumDesc[nCount],AI/100,AI%100);
		}
	}
}
/************************************************************************/
/* 查看当日谐波统计                                                     */
/************************************************************************/
#define DAYHARINDEX										18
void ViewHarmomicDAY(int nPage)
{
int nIndx = 0,w;
long DayXB;
TTime Time;
DWORD dwTime;
TMM2 DayXBData;

	if (DAYHARINDEX == nPage)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  当日谐波统计(%%)");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 上%02d日谐波统计(%%)",nPage-(DAYHARINDEX+1));
	}
	for (w=0;w<6;w++)
	{	
		if(DAYHARINDEX == nPage)
		{
			if(mpReadDMXB(wMPNo,0,(DWORD)w,&DayXB))
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:%d.%02d",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]),(DayXB/100),(DayXB%100));//ascii 65 == A
			else
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:_.__",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]));
		}
		else
		{
			GetTime(&Time);
			dwTime = Time2Min(&Time)/1440*1440 ;
			Min2Time((DWORD)(dwTime- (nPage-(DAYHARINDEX+1))*1440),&Time);
			if(mpReadDData(wMPNo,MTP_XBMM,&Time,(DWORD)w,&DayXBData))
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:%d.%02d",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]),(DayXBData.dwVal/100),(DayXBData.dwVal%100));
			else
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:_.__",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]));
		}
	}
}
#define MONHARINDEX						19
void ViewHarmomicMonth(int nPage)
{
int nIndx = 0,w,y;
long DayXB;
TTime Time;
DWORD dwTime;
TMM2 DayXBData;

	if (nPage == 19)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  当月谐波统计(%%)");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 上%02d月谐波统计",nPage-49);
	}
	for (w=0;w<6;w++)
	{	
		if(nPage == 18)
		{
			if(mpReadDMXB(wMPNo,1,(DWORD)w,&DayXB))
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:%d.%02d",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]),(DayXB/100),(DayXB%100));//ascii 65 == A
			else
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:_.__",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]));
		}
		else
		{
			GetTime(&Time);
			for(y=0;y<(nPage-49);y++)
			{
				if(Time.Mon == 1)
				{
					Time.Mon = 12;
					Time.wYear--;
				}
				else
					Time.Mon --;
			}
			if(mpReadMData(wMPNo,MTP_XBMM,&Time,(DWORD)w,&DayXBData))
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:%d.%02d",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]),(DayXBData.dwVal/100),(DayXBData.dwVal%100));
			else
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"%c相%s谐波:_.__",(w<3?(65+w):(62+w)),(w<3?IsUI[1]:IsUI[0]));
		}
	}
}
#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)
