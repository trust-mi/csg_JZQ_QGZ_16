#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN03.h"
#include "GB2008.h"

//afn03下行报文移动当前指针
void MoveNextAfn03dwn( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	switch( ft )
	{
	case FT_F1:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN03_F1) );
		break;
	case FT_F2:
	case FT_F3:
	case FT_F4:
		break;
	default:
		pShBase->_pCursor = pShBase->_pDataEnd; //下行结束
		Trace( "未定义结构Afn03dwn F%d", ft );
		break;
	}
}
//afn03上行报文移动当前指针
void MoveNextAfn03up( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
		+ GetAfn03FnSize( pShBase, ft, 0 ) );
}
DWORD GetAfn03FnSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax )
{
	CHECKPTR( pShBaseUp, 0 );
	switch( ft )
	{
	case FT_F1:	return sizeof(GB28_DATA_AFN03_F1);
	case FT_F2:	return sizeof(GB28_DATA_AFN03_F2_UP);
	case FT_F3:	return sizeof(GB28_DATA_AFN03_F3_UP);
	case FT_F4:	return sizeof(GB28_DATA_AFN03_F4_UP);
	default:
		//上行 pShBaseUp->_pCursor 保持不变
		Trace( "未定义结构 GetAfn03FnSize F%d", ft );
		return 0;
	}
	return 0;
}

//处理AFN03请求
void DealAfn03( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	DATA_TYPE_AFN03_UNION_DWN dtUnionDwn;
	GB28_DATA_SHELL_BASE shBaseDwn;
	Fn_TYPE FnArray[8];
	WORD pnArray[64];
	DWORD FnCnt, pnCnt;
	BYTE FnI, pnI;

	TGB2008	*p = (TGB2008*)GethApp();
	WRITE_UP_RESULT enRet;

	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN03_UNION_UP dtUnionUp;
	GB28_DATA_SHELL_BASE shBaseUp; 
	
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_03 ) )
	{
		return;
	}
	//组上行帧
	enRet = SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_03, pAfnBaseDwn );
	if ( enRet == WR_ERR ) 
	{
		return;
	}
	do
	{//循环多个数据单元标识
		pnCnt = GetCurpns( &shBaseDwn, pnArray );
		FnCnt = GetCurFnTypes( &shBaseDwn, FnArray );
		if ( pnCnt != 1 || pnArray[0] != 0 || FnCnt == 0 ) 
		{//只有p0
			break;
		}
		if ( !MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL ) )
		{
			break;
		}
		for ( pnI=0; pnI<pnCnt; ++pnI )
		{//多个pn
			for ( FnI=0; FnI<FnCnt; ++FnI )
			{//逐个解释Fn
				if ( Data(&shBaseDwn) == NULLP || Data(&shBaseUp) == NULLP )
				{//严重错误,无法继续
					Trace("AFN03严重错误无法继续.Dwn[%x], Up[%x]", Data(&shBaseDwn), Data(&shBaseUp) );
					return;
				}
				//组上行报文
				if ( enRet == WR_OK ) 
				{
					AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], pnArray[pnI], GetAfn03FnSize(&shBaseUp, FnArray[FnI], 1) );
					MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Add( &shBaseUp, AT_AFN_03, FnArray[FnI] );
				}
				switch( FnArray[FnI] ) 
				{
				case FT_F1://中继站工作状态控制
					//主站下发参数
					dtUnionDwn.pAfn03F1 = (GB28_DATA_AFN03_F1*)Data( &shBaseDwn );
//					dtUnionDwn.pAfn03F1->byWorkStatCtrl;

					if ( enRet == WR_OK ) 
					{
						dtUnionUp.pAfn03F1 = (GB28_DATA_AFN03_F1*)Data( &shBaseUp );
						dtUnionUp.pAfn03F1->byWorkStatCtrl = GB28_NO_DATA;
					}
					break;
				case FT_F2: //中继站工作状态查询
					if ( enRet == WR_OK ) 
					{//组上行报文
						dtUnionUp.pAfn03F2up = (GB28_DATA_AFN03_F2_UP*)Data( &shBaseUp );
						dtUnionUp.pAfn03F2up->byWorkStatQry = GB28_NO_DATA;
					}
					break;
				case FT_F3: //中继站工作状态切换记录查询
					if ( enRet == WR_OK ) 
					{//组上行报文
						dtUnionUp.pAfn03F3up = (GB28_DATA_AFN03_F3_UP*)Data( &shBaseUp );
						memset( dtUnionUp.pAfn03F3up->Array, GB28_NO_DATA, sizeof(GB28_DATA_AFN03_F3_UP)*AFN03_F3_ARRAY_SIZE );
					}
					break;
				case FT_F4: //中继站运行状况统计数据查询
					if ( enRet == WR_OK ) 
					{//组上行报文
						dtUnionUp.pAfn03F4up = (GB28_DATA_AFN03_F4_UP*)Data( &shBaseUp );
						memset( dtUnionUp.pAfn03F4up, GB28_NO_DATA, sizeof(GB28_DATA_AFN03_F4_UP) );
					}
					break;
				default:
					if ( enRet == WR_OK ) 
					{//上行
						MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					}
					Trace( "未知Fn处理, DealAfn03 F%d", FnArray[FnI] );
					goto ENDWHILE;
				}//switch
				if ( enRet == WR_OK ) 
				{//上行
					MoveNext( &shBaseUp, AT_AFN_03, FnArray[FnI] );
				}
				if ( !MoveNext( &shBaseDwn, AT_AFN_03, FnArray[FnI] ) ) 
				{
					goto ENDWHILE;
				}
			}//for ( FnI=0; FnI<FnCnt; ++FnI )
		}//for ( pnI=0; pnI<pnCnt; ++pnI )
	} while ( HaveData( &shBaseDwn ) );

ENDWHILE:	
	if ( enRet == WR_OK ) 
	{//上行
		AddTail( pAfnBaseDwn, &shBaseUp );
	}
}
#endif //#if(MD_GB2008==YES)
