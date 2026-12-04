///////////////////////////////////////////////////////////////
//	文 件 名 : ViewHarmonic.c 
//	文件功能 : 谐波查看界面
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
#if(MJC_TYPE==MJC_TYPE_RN8302)
#include "../../LCDcfg.h"
static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE CTStatus[3];  //..A B C 相
extern DWORD CTStatusLcd[3];
///////////////////////////////////////////////////////////////
void ViewCTStatus(HPARA hPara)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	SetWinStruct( p,g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
int nIndx = 0;
BYTE byI;

	SetPageMax(1);
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"CT检测结果:");
	for(byI=0;byI<3;byI++)
	{
		if(CTStatus[byI]==0)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:空载正常",byI+1);
		}
		else if(CTStatus[byI]==1)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:开路",byI+1);
		}
		else if(CTStatus[byI]==2)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:完全短路",byI+1);
		}
		else if(CTStatus[byI]==3)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:带载正常",byI+1);
		}
		else if(CTStatus[byI]==4)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:部分短路",byI+1);
		}
		else if(CTStatus[byI]==0xaa)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:CT未接入...",byI+1);
		}	
		else
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"%d:CT检测中...",byI+1);
		}
	}
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"A:%d",CTStatusLcd[0]);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"B:%d",CTStatusLcd[1]);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"C:%d",CTStatusLcd[2]);
}
#endif
#endif
