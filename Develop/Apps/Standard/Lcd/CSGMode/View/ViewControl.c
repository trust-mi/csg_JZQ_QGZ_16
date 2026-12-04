#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : ViewControl.c 
//	文件功能 : 控制参数查询
//	作    者 : 张东
//	创建时间 : 2016年1月29日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
*/ 
#endif///////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#if(MAX_YK_NUM)
#include "../../LCDcfg.h"
static void View_PK(int nPage);
static void View_BEK();
static void View_MEK(int nPage);
static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
static int nFuncType;

void ViewControl(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	nFuncType = (int)(HPARA)hUser;
	p->fOnPaint = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	SetWinStruct( p,g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
	switch (nFuncType)
	{
	case CONTROL_PK:	View_PK(nPage);		break;
	case CONTROL_BEK:	View_BEK();			break;
	case CONTROL_MEK:	View_MEK(nPage);	break;
	}
}

/*---------------------------------------------------------------------*/
/* 查看功控信息	        											   */
/*---------------------------------------------------------------------*/
void View_PK(int nPage)
{
static char *RealStat_PK[] = {"临时限电控"," ","厂休功控","时段功控"};
int nIndx = 0;
DWORD dwCtrl,dwData;
BYTE byCtrl,byPKType,byI;
long nFixVal,nPower;
DWORD dwRc;
BYTE Buf[10],byK=0;
char cWeak[6];
	
	dwCtrl = grp_GetCtrlSwStat(GRP_PK);
	if((LLBYTE(dwCtrl)&BIT0) == 0)
	{
		SetPageMax(1);
		SetTxtStyle( 0, 1|PS_WIN_LEFT );
		nIndx = 3;
		DF_sprintf(g_wsTxt[nIndx++].szBuf," 当前功率控制无效");
	}
	else
	{
		if((LLBYTE(dwCtrl)&0x0A) == 0)
			SetPageMax(9);//时段
		else
			SetPageMax(2);
		SetTxtStyle( 0, PS_WIN_LEFT );
		if(nPage == 0)
		{//当前控制
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   当前功控信息");

			grp_GetPKFixVal(GRP_PK,&gSysTime,&byPKType,&nFixVal,&dwRc);

			grpReadAI(GRP_PK,0,&nPower);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前功率:%d.%02dkW",nPower/1000,(nPower%1000)/10);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前类型:%s",RealStat_PK[byPKType-MT_PDPK]);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"控制轮次:1 2 3 4");
			byCtrl = LHBYTE(dwCtrl);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"有效轮次:%d %d %d %d",byCtrl&BIT0,(byCtrl>>1)&BIT0,(byCtrl>>2)&BIT0,(byCtrl>>3)&BIT0);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"告警定值:%d.%02dkW",nFixVal/1000,(nFixVal%1000)/10);
			if(byPKType == MT_TMPK)
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前时段:第%d时段",LHBYTE(dwRc)+1);
			else
				memset(g_wsTxt[nIndx++].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
		}
		else if(nPage >= 1)
		{
			if(LLBYTE(dwCtrl)&BIT3)
			{//临时限电控
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"  临时限电控信息");
				nIndx++;
				sys_CSGFKParaRead(5,&dwData);
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"临时限电指标:%3d%%",HLBYTE(dwData));
				nIndx++;
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"限电时间:%02x时%02x分",LHBYTE(dwData),LLBYTE(dwData));
			}
			else if(LLBYTE(dwCtrl)&BIT1)
			{//厂休控
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"    厂休控信息");
				sys_CSGFRParaRead(Buf);
				if(Buf[4])
					DF_sprintf(g_wsTxt[nIndx++].szBuf,"控制定值:-%x.%02xkW",MDW(Buf[3],Buf[2],Buf[1],Buf[0])/0x100,MDW(Buf[3],Buf[2],Buf[1],Buf[0])%0x100);
				else
					DF_sprintf(g_wsTxt[nIndx++].szBuf,"控制定值:%x.%02xkW",MDW(Buf[3],Buf[2],Buf[1],Buf[0])/0x100,MDW(Buf[3],Buf[2],Buf[1],Buf[0])%0x100);
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"起始时间:%02x时%02x分",Buf[6],Buf[5]);
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"延续时间:%x分",MW(Buf[8],Buf[7]));
				for(byI=1;byI<=7;byI++)
				{
					if(Buf[9]&(1<<byI))
					{
						byK ++;
						if(byK==1)
							DF_sprintf(g_wsTxt[nIndx++].szBuf,"限电时间:星期%x",byI);
						else
						{
							if((byK-2)/3==0)
							{
								if((byK-2)%3 == 0)
									memset(g_wsTxt[nIndx].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
								DF_sprintf(cWeak,"星期%x ",byI);
								strcat(g_wsTxt[nIndx].szBuf,cWeak);
							}
							else
							{
								if((byK-2)%3==0)
								{
									nIndx ++;
									memset(g_wsTxt[nIndx].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
								}
								DF_sprintf(cWeak,"星期%x ",byI);
								strcat(g_wsTxt[nIndx].szBuf,cWeak);
							}
						}
					}
				}
				if(byK == 0)
				{
					DF_sprintf(g_wsTxt[nIndx++].szBuf,"未设置厂休日!!!");
					memset(g_wsTxt[nIndx++].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
					memset(g_wsTxt[nIndx++].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
				}
				else if(byK == 1)
				{
					memset(g_wsTxt[nIndx++].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
					memset(g_wsTxt[nIndx++].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
				}
				else if((byK>1)&&(byK<=4))
				{
					nIndx ++;
					memset(g_wsTxt[nIndx++].szBuf,0,sizeof(g_wsTxt[nIndx].szBuf));
				}
			}
			else
			{//时段控
				static char *pPL[] = {"日","月","周","无"};
				static char *pT[] = {"解","投"};
				if((nPage-1)%2 == 0)
					DF_sprintf(g_wsTxt[nIndx++].szBuf,"    功率控制集合%d",(nPage-1)/2+1);
				for(byI=((nPage-1)%2)*5;byI<(5+((nPage-1)%2)*5);byI++)
				{
					sys_CSGPKTmParaRead((BYTE)(byI&0x0F),(BYTE)((((nPage-1)/2)&0x0F)+1),Buf);
					if(byI == 0)
						DF_sprintf(g_wsTxt[nIndx++].szBuf,"时段数:%x:",Buf[0]);
					else
					{
					//	if(((byI%5==1)&&(nPage-1)%2==0)||((byI%5==0)&&(nPage-1)%2==1))
						if((byI==1))
						{
							DF_sprintf(g_wsTxt[nIndx++].szBuf,"段 状态 起始 定值kW");
						}
						if(byI == 9)
						{
							DF_sprintf(g_wsTxt[nIndx++].szBuf,"开始:%02x月%02x日",Buf[1],Buf[0]);
							DF_sprintf(g_wsTxt[nIndx++].szBuf,"结束:%02x月%02x日",Buf[3],Buf[2]);
							DF_sprintf(g_wsTxt[nIndx++].szBuf,"频率:%06x 单位:%s",MDW(Buf[7],Buf[6],Buf[5],Buf[4]),pPL[Buf[8]?min(Buf[8]-4,3):3]);
						}
						else
							DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:%s %02x:%02x %x.%02x",byI,pT[Buf[2]],Buf[1],Buf[0],MDW(Buf[6],Buf[5],Buf[4],Buf[3])/0x100,MDW(Buf[6],Buf[5],Buf[4],Buf[3])%0x100);
					}
				}
			}
		}
	}
}

/*---------------------------------------------------------------------*/
/* 查看购电控信息  													   */
/*---------------------------------------------------------------------*/
void View_BEK()
{
int nIndx = 0;
long nDD;
TGrp *pGrp=pGetGrp(GRP_EK);

	SetTxtStyle(0, 0|PS_WIN_LEFT);
	SetLineInfo( FONT16, 3 );

	if(((pGrp->byFlag_EK&BIT0)==0)||(!grp_IsValid(GRP_EK)))
	{
		nIndx = 3;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   当前购电控无效");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   购电控信息");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"控制轮次:1 2 3 4");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"有效轮次:%d %d %d %d",pGrp->byFlag_BEKSw&BIT0,(pGrp->byFlag_BEKSw>>1)&BIT0,(pGrp->byFlag_BEKSw>>2)&BIT0,(pGrp->byFlag_BEKSw>>3)&BIT0);
		grpReadMCI(GRP_EK,10,&nDD);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"剩余电量:%d",nDD);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"购电单号:%xkWh",pGrp->dwBEKSheetNo);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"购电量值:%dkWh",pGrp->nDD_BEK);
	}
}
/*---------------------------------------------------------------------*/
/* 查看月电控信息													   */
/*---------------------------------------------------------------------*/
void View_MEK(int nPage)
{
int nIndx = 0;
long nDD;
TGrp *pGrp=pGetGrp(GRP_EK);

	SetTxtStyle(0, 0|PS_WIN_LEFT);
	SetLineInfo( FONT16, 3 );

	if(((pGrp->byFlag_EK&BIT0)==0)||(!grp_IsValid(GRP_EK)))
	{
		nIndx = 3;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   当前月电控无效");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   月电控信息");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"控制轮次:1 2 3 4");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"有效轮次:%d %d %d %d",pGrp->byFlag_MEKSw&BIT0,(pGrp->byFlag_MEKSw>>1)&BIT0,(pGrp->byFlag_MEKSw>>2)&BIT0,(pGrp->byFlag_MEKSw>>3)&BIT0);
		grpReadMCI(GRP_EK,0,&nDD);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"当月电量:%dkWh",nDD);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"月电控值:%dkWh",pGrp->nDD_MonFix);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"轮次电量:%d.%dkWh",pGrp->nDD_SWSkp/10,pGrp->nDD_SWSkp%10);
	}
}
#endif
#endif//#if(MD_CSG2015)