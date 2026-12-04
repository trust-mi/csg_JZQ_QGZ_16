#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN12.h"
#include "GB2008.h"
#include "GB2008Funs.h"

//处理AFN12请求
void DealAfn12( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	TGB2008	*p = (TGB2008*)GethApp();
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	GB28_DATA_SHELL_BASE shBaseUp; 
	//组上行帧
	if ( CheckAutoTask() )
	{//重要事件、主动任务上报
		return;
	}
	
	//回否认报文
	SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
	AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
	MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );

/*
	GB28_DATA_SHELL_BASE shBaseDwn;
	
	TGB2008 *p = (TGB2008*)GethApp();
	TTx JLTx;
	TRx *pJLRx = NULLP;
	
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	GB28_DATA_SHELL_BASE shBaseUp; 
	
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_12 ) )
	{
		return;
	}
	if ( !MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL ) )
	{
		return;
	}
	
	switch( GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) )
	{
	case FT_F1:

		JLTx.dwRptr = 0;
		JLTx.dwWptr = GetFrameLength(pAfnBaseDwn)
						- sizeof(GB28_CTRL)//控制域
						- sizeof(GB28_ADDR)//地址域
						- sizeof(GB28_DATA_HEAD)//应用层功能码AFN 和帧序列域SEQ
						- sizeof(GB28_DATA_UNIT_ID);//第一个数据结构标识
		if ( GetTpValid( pAfnBaseDwn ) )
		{
			JLTx.dwWptr -= sizeof(GB28_DATA_Tp);
		}
		JLTx.dwSize =  JLTx.dwWptr;
		JLTx.pBuf = &pAfnBaseDwn->pFrame->_byDataStartAddr;

		if ( jlWrite( NULLP, &JLTx) )
		{
			pJLRx = pGetJLRx();
			if ( pJLRx == NULLP )
			{
				goto DENY;
			}
			else
			{
				p->AckInfo.pTxCtrl->byRIndex = 0;
				p->AckInfo.pTxCtrl->byWIndex = 0;
				p->AckInfo.pTxCtrl->GBTx[p->AckInfo.pTxCtrl->byWIndex%GB28_BUF_NUM].wLen = (WORD)pJLRx->dwWptr;
				memcpy( p->AckInfo.pTxCtrl->GBTx[p->AckInfo.pTxCtrl->byWIndex%GB28_BUF_NUM].Buf, 
					pJLRx->pBuf, p->AckInfo.pTxCtrl->GBTx[p->AckInfo.pTxCtrl->byWIndex%GB28_BUF_NUM].wLen );
				p->AckInfo.pTxCtrl->byWIndex++;
				return;
			}
		}
		else
		{//失败回否认帧
			goto DENY;
		}
		//
		MoveNext( &shBaseDwn, AT_AFN_12, FT_F1 );
		break;
	default: //F2~F248 备用
		Trace( "未知Fn处理，AFN12 F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
		break;
	}
	return;
DENY: //否认	
	//组上行帧
	if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_12, pAfnBaseDwn ) )
	{
		return;
	}
	AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
	MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
	Add( &shBaseUp, AT_AFN_12, FT_F1 );
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
*/
}

#endif //#if(MD_GB2008==YES)
