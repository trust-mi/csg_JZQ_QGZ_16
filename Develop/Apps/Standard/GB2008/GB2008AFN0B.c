#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0B.h"
#include "GB2008.h"
#include "GB2008Funs.h"

void MoveNextAfn0B( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	if( ft==FT_F2 )
	{
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + sizeof(GB28_DATA_AFN0B_F2_DWN) );
	}
}

//处理AFN0B请求
void DealAfn0B( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	Fn_TYPE FnArray[8];
	WORD pnArray[64];
	DWORD FnCnt, pnCnt;
	Fn_TYPE FnArray0B[8];
	DWORD FnCnt0B, FnInd0B;
	DWORD FnI, pnI, byJ;
	TTime tmStart;
	BYTE byType;
	TTkGBCfg tkCfg;
	GB28_DATA_UNIT_ID *pDUI;
	GB28_FULL_FRAME_AFN_BASE afnBaseDwn;
	GB28_DATA_SHELL_BASE shBaseDwn, sh0BBaseDwn;
	DATA_TYPE_DT_UNION dtu;
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	GB28_DATA_SHELL_BASE shBaseUp; 

	TGB2008 *p = (TGB2008*)GethApp();
	GB28_DATA_AFN0B_F2_DWN *p0BF2dwn;
	BYTE *pData = NULLP;
	BYTE TaskCnt = 0;	//读任务成功数量
	
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &sh0BBaseDwn, AT_AFN_0B ) )
	{
		return;
	}
	do
	{//循环多个数据单元标识
		pnCnt = GetCurpns( &sh0BBaseDwn, pnArray );
		FnCnt = GetCurFnTypes( &sh0BBaseDwn, FnArray );
		if ( pnCnt == 0 || FnCnt == 0 ) 
		{
			break;
		}
		if ( !MoveNext( &sh0BBaseDwn, ATE_UNIT_ID, FT_NUL ) )
		{
			break;
		}
		for ( pnI=0; pnI<pnCnt; ++pnI )
		{//多个pn
			for ( FnI=0; FnI<FnCnt; ++FnI )
			{//逐个解释Fn
				if ( Data(&sh0BBaseDwn) == NULLP )
				{//严重错误,无法继续
					Trace("AFN0C严重错误无法继续.Dwn[%x], Up[%x]", Data(&sh0BBaseDwn) );
					return;
				}
				switch( FnArray[FnI] ) 
				{
				case FT_F1:
					byType = FKTK_CLASS1;
					if ( !task_ReadCfg( (BYTE)pnArray[pnI], &byType, &tkCfg ) )
					{
						continue;
					}
					++TaskCnt;
					//执行任务
					if ( Task1LastRead((BYTE)pnArray[pnI], &pData, &byJ) )
					{
						AddFrameSend( p->AckInfo.pTxCtrl, pData, (WORD)byJ );
					}
					else
					{//没有最近一次上报数据，取当前数据
						if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0C ) ) 
						{
							return;
						}
						for ( byJ=0; byJ<tkCfg.byDataNum; ++byJ )
						{
							AddDwn( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
							pDUI = (GB28_DATA_UNIT_ID*)Data(&shBaseDwn);
							if ( pDUI == NULLP )
							{
								return;
							}
							pDUI->byDA1 = LOBYTE(tkCfg.Cfg2[byJ].wDA);
							pDUI->byDA2 = HIBYTE(tkCfg.Cfg2[byJ].wDA);
							pDUI->byDT1 = LOBYTE(tkCfg.Cfg2[byJ].wDT);
							pDUI->byDT2 = HIBYTE(tkCfg.Cfg2[byJ].wDT);
							MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
						}
						AddTp( &afnBaseDwn, &shBaseDwn );
						AddTail( NULLP, &shBaseDwn );
						DealAfn0C( &afnBaseDwn, 0 );
					}
					MoveNext( &sh0BBaseDwn, AT_AFN_0B, FT_F1 );
					break;
				case FT_F2:
					byType = FKTK_CLASS2;
					if ( !task_ReadCfg( (BYTE)pnArray[pnI], &byType, &tkCfg ) )
					{
						continue;
					}
					++TaskCnt;
					p0BF2dwn = (GB28_DATA_AFN0B_F2_DWN*)Data(&sh0BBaseDwn);
					GB28_DT15ToTime( &p0BF2dwn->dtStartTm, &tmStart, TD12 );
					//执行任务
					if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0D ) ) 
					{
						return;
					}
					for ( byJ=0; byJ<tkCfg.byDataNum; ++byJ )
					{
						AddDwn( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
						pDUI = (GB28_DATA_UNIT_ID*)Data(&shBaseDwn);
						if ( pDUI == NULLP )
						{
							return;
						}
						pDUI->byDA1 = LOBYTE(tkCfg.Cfg2[byJ].wDA);
						pDUI->byDA2 = HIBYTE(tkCfg.Cfg2[byJ].wDA);
						pDUI->byDT1 = LOBYTE(tkCfg.Cfg2[byJ].wDT);
						pDUI->byDT2 = HIBYTE(tkCfg.Cfg2[byJ].wDT);
						FnCnt0B = GetCurFnTypes(&shBaseDwn,FnArray0B);
						MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
						for ( FnInd0B=0; FnInd0B<FnCnt0B; ++FnInd0B)
						{
							switch( GetAfn0DTD( &shBaseDwn, FnArray0B[FnInd0B] ) ) 
							{
							case TT_D://日冻结
								dtu.pDTd = (GB28_Td_d*)Data(&shBaseDwn);
								GB28_DT20ToTime( &dtu.pDTd->dtTime, &tmStart, TD21 );
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray0B[FnInd0B] );
								break;
							case TT_M://月冻结
								dtu.pDTm = (GB28_Td_m*)Data(&shBaseDwn);
								GB28_DT21ToTime( &dtu.pDTm->dtTime, &tmStart, TD21 );
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray0B[FnInd0B] );
								break;
							case TT_C://曲线冻结
								dtu.pDTc = (GB28_Td_c*)Data(&shBaseDwn);
								GB28_DT15ToTime( &dtu.pDTc->dtTime, &tmStart, TD21 );
								//dtu.pDTc->byDensity 数据密度和数据点数到0D中根据情况处理
								//dtu.pDTc->byPointNum
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray0B[FnInd0B] );
								break;
							default: //未知，取消此项数据单元标识
								if (FnInd0B==0)
								{
									MovePrev( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
								}
								break;
							}
						}
					}
					AddTp( &afnBaseDwn, &shBaseDwn );
					AddTail( NULLP, &shBaseDwn );
					DealAfn0D( &afnBaseDwn, 0, /*(BYTE)max(tkCfg.GB.byFre_Up,1)*/1, NULLP ); //zhj 2014.10.19

					MoveNext( &sh0BBaseDwn, AT_AFN_0B, FT_F2 );
					break;
				default: //F2~F248 备用
					Trace( "未知Fn处理，AFN0B F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
					break;
				}
			}//for ( FnI=0; FnI<FnCnt; ++FnI )
		}//for ( pnI=0; pnI<pnCnt; ++pnI )
	} while ( HaveData( &sh0BBaseDwn ) );

	if (TaskCnt==0)
	{//没有任务，返回否认
		//组上行帧
		if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) ) 
		{
			//全部否认
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			AddEC( pAfnBaseDwn, &shBaseUp );
			AddTp( pAfnBaseDwn, &shBaseUp );
			AddTail( pAfnBaseDwn, &shBaseUp );
		}
	}
}

#endif //#if(MD_GB2008==YES)
