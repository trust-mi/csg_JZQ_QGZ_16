#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小

void ViewNetPara(HPARA hUser)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint		= OnPaint;

	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 2 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys=&gSysCfg;
int nIndx = 0;

	SetTxtStyle( 0, PS_WIN_LEFT|1 );
    if(nPage == 0)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   以太网参数");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端IP:" );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwNetLIP),HLBYTE(pSys->dwNetLIP),
			LHBYTE(pSys->dwNetLIP),LLBYTE(pSys->dwNetLIP) );

		DF_sprintf(g_wsTxt[nIndx++].szBuf,"子网掩码:" );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwNetLMask),HLBYTE(pSys->dwNetLMask),
			LHBYTE(pSys->dwNetLMask),LLBYTE(pSys->dwNetLMask) );

		DF_sprintf(g_wsTxt[nIndx++].szBuf,"网关地址:" );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwIP_Gate),HLBYTE(pSys->dwIP_Gate),
			LHBYTE(pSys->dwIP_Gate),LLBYTE(pSys->dwIP_Gate) );
	}
	else if(nPage == 1)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"   以太网参数");
        nIndx++;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"本地端口:%05d",pSys->wLocalPort);
		if(pSys->byTCPUDPMode == 0x55)
    		DF_sprintf(g_wsTxt[nIndx++].szBuf,"连接模式:%s","UDP");
		else
    		DF_sprintf(g_wsTxt[nIndx++].szBuf,"连接模式:%s","TCP");
		
        if(pSys->byNetMode == 2)
		    DF_sprintf(g_wsTxt[nIndx++].szBuf,"工作模式:%s","混合模式");
        else if(pSys->byNetMode == 0)
		    DF_sprintf(g_wsTxt[nIndx++].szBuf,"工作模式:%s","客户机模式");
        else if(pSys->byNetMode == 1)
		    DF_sprintf(g_wsTxt[nIndx++].szBuf,"工作模式:%s","服务器模式");
	}
}
#endif
