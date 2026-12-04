#include "Flats.h"
#include "weihu.h"
#include "whcode.h"
static BOOL Init(void);
extern void WeiHu_TxMonitor(void);

void TK_WeiHu(void)
{
	StdTaskEntry(Init,sizeof(TWeiHu));
}

BOOL Init(void)
{	
TGyCfg *pGyCfg=GetGyCfg();
	
	pGyCfg->wGyMode			= MGYM_SYS_SLAVE;
	pGyCfg->wRxdBufSize		= MAX_RXDFM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TXDFM_SIZE;
	pGyCfg->wRxMiniChars	= 1;
	pGyCfg->wCommIdleTime	= 200;
	if(GY_Init() !=TRUE)
		return FALSE;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)WeiHu_SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)WeiHu_RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)WeiHu_TxMonitor);
	return TRUE;
}
