#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFNF0.h"
#include "GB2008.h"
#include "GB2008Funs.h"

BOOL HR_TransDebug(BYTE byFn,BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen,BYTE* byRFn);

//处理AFNF0请求
void DealAfnF0( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
TGB2008 *p = (TGB2008*)GethApp();
BYTE *pRec,ft,byRxLen,ft2;
GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
GB28_DATA_SHELL_BASE shBaseUp; 
	
	//组上行帧
	if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, /*AT_AFN_F0*/0xF0, pAfnBaseDwn ) )
	{
		return;
	}
	
	//组上行报文
	ft=GetFnType(&pAfnBaseDwn->pFrame->dataUnitID);
	if(HR_TransDebug(ft, &pAfnBaseDwn->pFrame->_byDataStartAddr, (BYTE)(pAfnBaseDwn->pFrame->Head.wFmLen_1/4-12), &pRec, &byRxLen, &ft2))
	{
		AddUnitID( pAfnBaseDwn, &shBaseUp, ft2, 0, pAfnBaseDwn->pFrame->Head.wFmLen_1-14 );
		memcpy(&afnBaseUp.pFrame->_byDataStartAddr,pRec,byRxLen);
		shBaseUp._pCursor = (void*)( (DWORD)shBaseUp._pCursor + byRxLen); 
	}
	else
	{
		AddUnitID( pAfnBaseDwn, &shBaseUp, ft, 0, pAfnBaseDwn->pFrame->Head.wFmLen_1-14 );
	}
	MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
	Add( &shBaseUp, /*AT_AFN_F0*/0xF0, ft2 );

	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
}

#endif
