#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN08.h"
#include "GB2008.h"
#include "GB2008Funs.h"

//处理AFN08请求
void DealAfn08( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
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
}

#endif //#if(MD_GB2008==YES)
