///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN00.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
void DealAfn00( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG2015	*p = (TCSG2015*)GethApp();
TPort *pPort = (TPort*)GethPort();
TCSGTxCtrl	*pTxCtrl = p->UpInfo.pTxCtrl;
BYTE		byECode;
	
	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_00 );				
	MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 );	
	byECode = *(BYTE*)Data(&shBaseDwn);
	if(0x00 == byECode)
	{//回复确认
		switch(p->dwLastLinkDI)
		{
		case 0xE0001002: //退出登录(AFN02F2)确认
			p->byLinkStep			= 9;
			pPort->dwLastLoginTime	= indw(MREG_Y2KSECS);	
			csgMsg2Link( p, MSGR_LINK_CLOSE );
			p->dwLastLinkDI	= 0;
			return;
		case 0xE0001000: //登陆
		case 0xE0001001: //心跳
			p->dwLastLinkDI	= 0;
			SetLinkState2(pPort,S_LOG);			
			return;
		}		
		if ((pTxCtrl->byRIndex != pTxCtrl->byWIndex)
			&&((AT_AFN_12 == p->UpInfo.byAfn)
				||(AT_AFN_13 == p->UpInfo.byAfn)))
		{
			++pTxCtrl->byRIndex;
			p->UpInfo.byRetryNum = 0;
		}
	}	
}

void AllDeny(TCSG_DATA_SHELL_BASE *pShBaseUp)
{
	MoveFirst(pShBaseUp);
	ModifyAFN(pShBaseUp,AT_AFN_00);
	pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl	&= 0xF0;
	pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl	|= CC_PRM0_NO_DATA;
	AddUnitID(NULLP,pShBaseUp,0xE0000000,0,1);
	MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );
	*(BYTE*)Data(pShBaseUp) = 0x01;
	MoveNext( pShBaseUp,ATE_EDC,0);
	AddTail( NULLP, pShBaseUp );
}
#endif//#if(MD_CSG2015==YES)

