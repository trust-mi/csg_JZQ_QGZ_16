#include "Flats.h"
extern BOOL mt_ReadData(WORD wMPNo, WORD wDataType, WORD wStart, WORD wNum, DWORD* pdwData);
static void OnDataKey(HPARA hPara,DWORD dwkey);
void OnRealPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
//extern BYTE byLineShow;
static WORD g_JCMPNo = 1;//1终端电量 2载波 3 485 4交采信息
///////////////////////////////////////////////////////////////
void TraceLcdAIInfo(HPARA hPara)
{
TWin *pWin;
TDCCfg *p;
TMP *pMP=pGetMP(g_JCMPNo);

	CHECKPTR0(pMP);
	g_JCMPNo = GetJCMPNo();
	if(g_JCMPNo==0xffff)
	{
		g_JCMPNo = 0;
	    return;
	}
	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnRealPaint;
	p->hObj = (HPARA)g_JCMPNo;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}
void OnRealPaint(HPARA hPara,int nPage)
{
int nInd = 0;
DWORD dwValue;
WORD wMPNo = g_JCMPNo, w;
TMP *pMP = pGetMP(wMPNo);
const char *UDesc[] = {"Ua:", "Ub:", "Uc:"};
const char *IDesc[] = {"Ia:", "Ib:", "Ic:"};
long AI;
BOOL bResult = TRUE;
	CHECKPTR0(pMP);
		SetLineInfo(FONT16,1);	

		for ( w=0; w<3; ++w )
		{
			if(mpReadAI(1,w ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				AI /= 10;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"%s    %03d.%d", UDesc[w], AI/10,AI%10);
				if(AI>2207 || AI<2194)
				{
					bResult = FALSE;
					break;
				}
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf,"%s    ---.-", UDesc[w] );
				bResult = FALSE;
			}
		}		

		for ( w=0; w<3; ++w )
		{
			if(mpReadAI(1,w+3 ,&AI) && bResult)
			{
				if (!IsACSupply())
					dwValue = 0;
				if(AI < 0)
					AI	= 0-AI;
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"%s    %03d.%03d",IDesc[w],AI/1000,AI%1000);
				if(AI>1505 || AI<1495)
				{
					bResult = FALSE;
					break;
				}
			}
			else
			{
				bResult = FALSE;
				DF_sprintf( g_wsTxt[nInd++].szBuf,"%s    ---.---",IDesc[w] );
			}
		}
		//////////////////////////////////////////////////////////////////////////
		if(bResult)
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf,"电压电流检查 合格" );			
		}
		else
		{
			w = 0;
			while ((w<40) )
			{
				if(BackLightIsOn())
				{
					CloseBackLight();
				}
				else
				{
					OpenBackLight();
				}
				MySleep(500);
				w++;
			}
			DF_sprintf(g_wsTxt[nInd++].szBuf,"电压电流检查 不合格" );
		}
		OpenBackLight(); //打开背光	
}
