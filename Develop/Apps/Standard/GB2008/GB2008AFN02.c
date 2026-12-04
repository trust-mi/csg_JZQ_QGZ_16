#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN02.h"
#include "GB2008.h"


//主要针对主动上报报文，主站做出的应答
void DealAfn02( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	TGB2008	*p = (TGB2008*)GethApp();
	//上行报文组装使用的变量
	GB28_DATA_SHELL_BASE shBaseUp; 
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	TPort *pPort = (TPort*)GethPort();
	TGB28TxCtrl *pTxCtrl;
	Fn_TYPE ft;	

	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	pTxCtrl = p->UpInfo.pTxCtrl;
	CHECKPTR0( pTxCtrl );
	SetLinkState2(pPort,S_LINK);
	ft = GetFnType(&pAfnBaseDwn->pFrame->dataUnitID);
	switch( ft )
	{
	case FT_F1://登陆// 
		SetLinkState2(pPort,S_LOG);
		p->dwLastOnTime = indw( MREG_Y2KSECS );
		break;
	case FT_F2: //退出登录
		ClrLinkState2(pPort,S_LOG);
		break;
	case FT_F3: //心跳
		p->dwLastOnTime = indw( MREG_Y2KSECS );
		SetLinkState2(pPort,S_LOG);	
		break;
	default: //F4~F248 备用
		Trace( "未知Fn处理，AFN20 F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
		break;
	}
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) ) 
	{
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		AddEC( pAfnBaseDwn, &shBaseUp );
		AddTp( pAfnBaseDwn, &shBaseUp );
		AddTail( pAfnBaseDwn, &shBaseUp );
	}
}
#endif//#if(MD_GB2008==YES)

