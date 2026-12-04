///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN05.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.7.12 zhj 删除端口下的电能表支持河南总线抄表模式 
//	2014.7.21 zhj 移植专变电能表事件分级上报 
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008.h"
#include "GB2008Funs.h"
#include "GB2008AFN05.h"
#include "grpPara.h"

extern DWORD g_dwMainSetTime; //主站对时命令
extern void ResetCollect(void);
extern BOOL StartPlcAutoSearch(BYTE byCause); //启动载波自动搜表
extern BOOL StartSearch(void); //启动表号搜索
extern BOOL StopSearch2(void); //停止表号搜索－江苏
static BOOL Afn05pnIsValid( Fn_TYPE ft, WORD pn );
extern BOOL ReBuildNet(void);
#if FUNC_METEREVENT
void ClearERC(BYTE byERC);
#endif
#if(MD_SK645)
extern BYTE g_skFlag;
#endif
static FN_LEN s_Fn_Size[]=
{
#if(MFK_EK || MFK_PK)
	{FT_F1, sizeof(GB28_DATA_AFN05_F1)},
	{FT_F2, 0},
	{FT_F9, sizeof(GB28_DATA_AFN05_F9)},
	{FT_F10, 0},
	{FT_F11, 0},
	{FT_F12, sizeof(GB28_DATA_AFN05_F12)},
	{FT_F15, 0},
	{FT_F16, 0},
	{FT_F17, 0},
	{FT_F18, 0},
	{FT_F19, 0},
	{FT_F20, 0},
	{FT_F23, 0},
	{FT_F24, 0},
	{FT_F25, sizeof(GB28_DATA_AFN05_F25)},
	{FT_F26, 0},
#endif//#if(MFK_EK || MFK_PK)
	{FT_F27, 0},
	{FT_F28, 0},
	{FT_F29, 0},

#if(GB2008_DEFINE_EX==CHONG_QING_EX)
	{FT_F30, 0},
	{FT_F40, 0},
#else
	{FT_F30, sizeof(GB28_DATA_AFN05_F30)},
#endif

	{FT_F31, sizeof(GB28_DATA_AFN05_F31)},
	{FT_F32, INVALID_LEN},
	{FT_F33, 0},
	{FT_F34, 0},
	{FT_F35, 0},
	{FT_F36, 0},
	{FT_F37, 0},
	{FT_F38, 0},
	{FT_F39, 0},

#if(MAX_CAP_NUM)
	{FT_F41, sizeof(GB28_DATA_AFN05_F41)},
	{FT_F42, sizeof(GB28_DATA_AFN05_F42)},
#endif//#if(MAX_CAP_NUM)

	{FT_F49, sizeof(GB28_DATA_AFN05_F49)},
	{FT_F50, sizeof(GB28_DATA_AFN05_F50)},
	{FT_F51, sizeof(GB28_DATA_AFN05_F51)},
	{FT_F52, sizeof(GB28_DATA_AFN05_F52)},
	{FT_F53, sizeof(GB28_DATA_AFN05_F53)},
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
	{FT_F54, 0},	
#endif
#if(GB2008_DEFINE_EX==BEI_JING_EX)
	{FT_F57, sizeof(GB28_DATA_AFN05_F57)},	
	{FT_F58, 0},	
	{FT_F59, sizeof(GB28_DATA_AFN05_F59)},	
	{FT_F60, 0},	
#endif
#if(GB2008_DEFINE_EX==JIANG_SU_EX)
	{FT_F63, sizeof(GB28_DATA_AFN05_F63)},	
#endif
	{FT_F149, sizeof(GB28_DATA_AFN05_F149)},	
	{FT_F150, 0},	
};
extern DWORD g_dwGB2008Flag;
//移动当前指针
void MoveNextAfn05( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	DWORD dwInd;
	CHECKPTR0( pShBase );
	if ( ft==FT_F32)
	{
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN05_F32) -sizeof(BYTE)
					+ sizeof(BYTE)*((GB28_DATA_AFN05_F32*)Data(pShBase))->byLcn );
		return;
	}
#if FUNC_METEREVENT
	else if(ft == FT_F57)
	{
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN05_F57) -sizeof(BYTE)
					+ sizeof(BYTE)*((GB28_DATA_AFN05_F57*)Data(pShBase))->byERCNum );
	}
#endif
	else
	{
		for ( dwInd=0; dwInd<ArraySize(s_Fn_Size);++dwInd )
		{
			if ( ft==s_Fn_Size[dwInd].Fn )
			{
				pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
							+ s_Fn_Size[dwInd].wLen );
				return;
			}
		}
	}
	//没有Fn定义
	if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
	{//下行
		pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
	}
	//上行保持pShBase->_pCursor不变
	Trace( "未定义结构 MoveNextAfn05 F%d", ft );
}
//处理AFN05请求
void DealAfn05( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN05_UNION dtUnionDwn;
	Fn_TYPE FnArray[8];
//	WORD /*pnArray[64],*/wInd;
	DWORD FnCnt=0, pnCnt=0, FnpnCnt=0, dwInd;
	BYTE FnI, pnI;
	TGB2008	*p = (TGB2008*)GethApp();
	//
	TTime time,time1;
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	GB28_DATA_SHELL_BASE shBaseUp; 
	DATA_TYPE_AFN00_UNION dtUnionUp;

	FLAG_ARRAY_UNION uValue;

#define MAX_FN_CNT 32
	struct DEAL_RESULT
	{
		GB28_DATA_UNIT_ID unitID; //数据标识
		ERR_DENY_CODE edc; //错误码
	}DealResult[MAX_FN_CNT];
	WORD wYesCnt=0, wNoCnt=0; //确认、否认的个数
	BYTE byErrType, byErrData[16];
//	TMP *pMP;
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_05 ) )
	{
		return;
	}
	memset( DealResult, 0, sizeof(DealResult) );
	
	if ( GB28CheckPassWord( pAfnBaseDwn, PW(pAfnBaseDwn)->szPW, &byErrType, byErrData ) ) 
	{//密码正确
		do
		{//循环多个数据单元标识
			pnCnt = GetCurpns( &shBaseDwn, p->pnArray );
			FnCnt = GetCurFnTypes( &shBaseDwn, FnArray );
			if ( pnCnt == 0 || FnCnt == 0 ) 
			{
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
					if ( Data(&shBaseDwn) == NULLP )
					{//严重错误,无法继续
						Trace("AFN05严重错误无法继续.Dwn[%x]", Data(&shBaseDwn) );
						return;
					}
					if ( !Afn05pnIsValid( FnArray[FnI], p->pnArray[pnI] ) )
					{
						continue;
					}
					DealResult[FnpnCnt].unitID = GetDataUnitID( FnArray[FnI], p->pnArray[pnI] );
					DealResult[FnpnCnt].edc = EDC_DATA_ERROR; //缺省
					switch( FnArray[FnI] ) 
					{
					case FT_F27://允许终端与主站通话 p0
						sys_SetStatus( 2, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F28://终端剔除投入 p0
						sys_SetStatus( 3, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F29://允许终端主动上报 p0
						sys_SetStatus( 4, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
					case FT_F30://终端运行投入
						sys_SetStatus( 5, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;	
#else
					case FT_F30://终端运行投入
						dtUnionDwn.pAfn05F30 = (GB28_DATA_AFN05_F30*)Data( &shBaseDwn );
						if(dtUnionDwn.pAfn05F30->bySetTimeEn)
							sys_SetStatus( 6, 0 );
						else
							sys_ClrStatus( 6, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;		
#endif
						//F30 备用
					case FT_F31://对时命令 p0
						dtUnionDwn.pAfn05F31 = (GB28_DATA_AFN05_F31*)Data( &shBaseDwn );
						GetTime(&time1);
						if ( GB28_DT01ToTime( &dtUnionDwn.pAfn05F31->dtTime, &time, TD12 ) )
						{
							if ( SetTime( &time ) ) 
							{
								for( dwInd=0; dwInd<MAX_FKTASK_NUM; ++dwInd )
								{
									p->dwTaskSendTime[0][dwInd] = 0;
									p->dwTaskSendTime[1][dwInd] = 0;
								}
								DealResult[FnpnCnt].edc = EDC_OK;
								uValue.dwArry[0] = 0;
								uValue.dwArry[1] = Time2Sec(&time1);
								uValue.dwArry[2] = Time2Sec(&time);
								WriteEvent(41,ON,uValue.dwArry,3);
							}
						}
						break;
					case FT_F32://中文信息 p0
						dtUnionDwn.pAfn05F32 = (GB28_DATA_AFN05_F32*)Data( &shBaseDwn );
						if ( dtUnionDwn.pAfn05F32->byLcn != 0 ) 
						{
							chinaInfoWrite( (BYTE)((dtUnionDwn.pAfn05F32->byType&0xF0)>>4),
										(BYTE)(dtUnionDwn.pAfn05F32->byType&0x0F),
										(char*)&dtUnionDwn.pAfn05F32->_byCnStartAddr, dtUnionDwn.pAfn05F32->byLcn );
						}
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
#if(MFK_EK || MFK_PK)
					case FT_F33://终端保电解除 p0
						sys_ClrStatus( 0, 0 );
						g_dwGB2008Flag |= BIT0;	//重新计算离线时间 湖南 维护口解除
						p->dwLogOffTime = p->dwLogOnTime = indw(MREG_Y2KSECS);//重新计算离线时间 湖南
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F34://催费告警解除 p0
						sys_ClrStatus( 1, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
#endif//#if(MFK_EK || MFK_PK)
					case FT_F35://禁止终端与主站通话 p0
						sys_ClrStatus( 2, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F36://终端剔除解除 p0
						sys_ClrStatus( 3, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F37://禁止终端主动上报 p0
						sys_ClrStatus( 4, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F38://激活连接 p0
						p->byFlowFlag &= ~BIT1;
						p->byFlowFlag |= BIT7;
						Trace( "激活连接" );
						Msg2Link( p, MSGR_SMS_ACT );
						return;
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F39://断开连接 p0
						Msg2Link( p, MSGR_LINK_CLOSE );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
					case FT_F40://终端退出运行
						sys_ClrStatus( 5, 0 );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;	
#endif
						//F38~F40 备用
#if(MAX_CAP_NUM)
					case FT_F41://电容器控制投入 测量点号
						dtUnionDwn.pAfn05F41 = (GB28_DATA_AFN05_F41*)Data( &shBaseDwn );
						//if ( mp_SetCapStatus( p->pnArray[pnI], dtUnionDwn.pAfn05F41->wGroupFlag ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F42://电容器控制切除 测量点号
						dtUnionDwn.pAfn05F42 = (GB28_DATA_AFN05_F42*)Data( &shBaseDwn );
						//if ( mp_ClrCapStatus( p->pnArray[pnI], dtUnionDwn.pAfn05F42->wGroupFlag ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
#endif
						//F43~ F248 备用
					case FT_F49://命令指定通信端口暂停抄表
						dtUnionDwn.pAfn05F49 = (GB28_DATA_AFN05_F49*)Data( &shBaseDwn );
						
						if( dtUnionDwn.pAfn05F49->byPortNo > 0 && dtUnionDwn.pAfn05F49->byPortNo < 4 ) //3路485
						{
						//	if( sys_485_Status(dtUnionDwn.pAfn05F49->byPortNo,1) )
								DealResult[FnpnCnt].edc = EDC_OK; 	
						}
						if( dtUnionDwn.pAfn05F49->byPortNo==31 ){//载波
							//if( Stop376Router() )
								DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F50://命令指定通信端口恢复抄表
						dtUnionDwn.pAfn05F50 = (GB28_DATA_AFN05_F50*)Data( &shBaseDwn );
						if( dtUnionDwn.pAfn05F49->byPortNo > 0 && dtUnionDwn.pAfn05F49->byPortNo < 4 ) //3路485
						{
						//	if( sys_485_Status(dtUnionDwn.pAfn05F49->byPortNo,0) )
								DealResult[FnpnCnt].edc = EDC_OK; 	
						}
						if( dtUnionDwn.pAfn05F49->byPortNo==31 )//载波
						{
							//if( Resume376Router() )
								DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F51://命令指定通信端口重新抄表
						dtUnionDwn.pAfn05F51 = (GB28_DATA_AFN05_F51*)Data( &shBaseDwn );
						if( dtUnionDwn.pAfn05F49->byPortNo > 0 && dtUnionDwn.pAfn05F49->byPortNo < 4 ) //3路485
						{
						//	if( sys_485_Status(dtUnionDwn.pAfn05F49->byPortNo,0) )
								DealResult[FnpnCnt].edc = EDC_OK; 	
						}
						if( dtUnionDwn.pAfn05F49->byPortNo==31 )//载波
						{
							ResetCollect();
								DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F52://初始化指定通信端口下的全部中继路由信息
						dtUnionDwn.pAfn05F52 = (GB28_DATA_AFN05_F52*)Data( &shBaseDwn );
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F53://删除指定通信端口下的全部电表
						dtUnionDwn.pAfn05F53 = (GB28_DATA_AFN05_F53*)Data( &shBaseDwn );
#if(MUSER == MAR_HE_NAN) //zhj 2014.7.12
						if(dtUnionDwn.pAfn05F53->byPortNo == 31)
						{
							if(gSysCfgEx.dwBitConsole&BIT0)  //总线抄表模式
								dtUnionDwn.pAfn05F53->byPortNo = 3; //485-2
						}
						else
						{
							if((dtUnionDwn.pAfn05F53->byPortNo > 0) && (dtUnionDwn.pAfn05F53->byPortNo < 3))
								dtUnionDwn.pAfn05F53->byPortNo ++;
						}
#endif
						if( mp_GDWDelMeter(dtUnionDwn.pAfn05F53->byPortNo) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
#if FUNC_METEREVENT
					case FT_F57://删除指定事件代码ERC下的全部事件
						dtUnionDwn.pAfn05F57 = (GB28_DATA_AFN05_F57*)Data( &shBaseDwn );
						if(dtUnionDwn.pAfn05F57->byERCNum == 0)
							ClearERC(0);
						else
						{
							BYTE byF57I,*pBufF57=&dtUnionDwn.pAfn05F57->_byERCStartAddr;
							for(byF57I=0;(byF57I<dtUnionDwn.pAfn05F57->byERCNum)&&(byF57I<64);byF57I++)
							{
								if(pBufF57[byF57I] && (pBufF57[byF57I] < 65))
									ClearERC(pBufF57[byF57I]);
							}
						}
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
#endif
					case FT_F149://启动、停止集中器自维护（搜表）
						dtUnionDwn.pAfn05F149 = (GB28_DATA_AFN05_F149*)Data( &shBaseDwn );
						uValue.dwArry[0] = dtUnionDwn.pAfn05F149->byOnOff;
						if(uValue.dwArry[0] > 2)
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						if(uValue.dwArry[0] > 0)
						{
							//StartSearch();
							StartPlcAutoSearch(1); //启动载波自动搜表
#if(MD_SK645)
							g_skFlag    = (BYTE)(BIT1|BIT2); //置1、2路485启动搜表标识
#endif
						}
						sys_CfgWriteEx(BIT28, uValue.dwArry);
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;	
					case FT_F150:
/*
						for(wInd=MP_STARTNO;wInd<MAX_MP_NUM;wInd++)
						{
							pMP = pGetMP(wInd);
                            if(pMP == NULLP / *||pMP->byChangeValid == 0* /)
								continue;
                            //pMP->byChangeValid = 0;
						}
*/
						memset(gpSysData->MPChange, 0, sizeof(gpSysData->MPChange));
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					default:
						Trace( "未知Fn处理, DealAfn05 F%d", FnArray[FnI] );
						++wNoCnt;
						goto ENDWHILE;
					}//switch
					if(++FnpnCnt>MAX_FN_CNT)
					{
						Trace( "一帧设置的Fnpn太多，超过%d", MAX_FN_CNT );
						goto ENDWHILE;
					}
					if ( !MoveNext( &shBaseDwn, AT_AFN_05, FnArray[FnI] ) )
					{
						goto ENDWHILE;
					}
				}//for ( FnI=0; FnI<FnCnt; ++FnI )
			}//for ( pnI=0; pnI<pnCnt; ++pnI )
		} while ( HaveData( &shBaseDwn ) );
ENDWHILE:
		//判断确认、否认个数
		for( FnCnt=0; FnCnt<FnpnCnt; ++FnCnt )
		{
			if ( DealResult[FnCnt].unitID.byDT1 == 0 
				&& DealResult[FnCnt].unitID.byDT2 == 0 ) 
			{//没有下发此Fn
				continue;
			}
			if ( DealResult[FnCnt].edc == EDC_OK ) 
			{//确认
				++wYesCnt;
			}
			else
			{//否认
				++wNoCnt;
			}
		}
	}
	else
	{//密码错误
		wNoCnt = 0xFF;
		wYesCnt = 0;
	}
	
	//组上行帧
	if (  WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) )
	{
		if ( wNoCnt==0 && wYesCnt!=0 )
		{//全部确认
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else if ( wYesCnt==0 ) 
		{//全部否认
			if( byErrType==1 || byErrType==2 || byErrType==3 )
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_00, FT_F4 );
				dtUnionUp.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
				dtUnionUp.pAfn00F4->byErrType = byErrType;
				memcpy( dtUnionUp.pAfn00F4->byErrData,  byErrData, sizeof(byErrData) );
				MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
			}
			else
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			}
		}
		else
		{//部分确认，部分否认F3
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F3, 0, GetAfn00F3Size((WORD)(wYesCnt+wNoCnt)) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F3 );
			dtUnionUp.pAfn00F3 = (GB28_DATA_AFN00_F3*)Data( &shBaseUp );
			dtUnionUp.pAfn00F3->byAFN = AT_AFN_04;
			dtUnionUp.pAfn00F3Arry = (GB28_DATA_AFN00_F3_ARRAY*)&dtUnionUp.pAfn00F3->_byArrayStartAddr;
			for( FnCnt=0; FnCnt<FnpnCnt; ++FnCnt )
			{
				if ( DealResult[FnCnt].unitID.byDT1 == 0 
					&& DealResult[FnCnt].unitID.byDT2 == 0 ) 
				{//没有下发此Fn
					continue;
				}		
				dtUnionUp.pAfn00F3Arry->dataUnitID = DealResult[FnCnt].unitID;
				dtUnionUp.pAfn00F3Arry->byErr = (BYTE)DealResult[FnCnt].edc;
				++dtUnionUp.pAfn00F3Arry;
			}
			//谨慎使用此种用法(给_pCursor直接赋值,只有Afn00F3特殊)
			shBaseUp._pCursor = dtUnionUp.pAfn00F3Arry;
		}

		//此时结构为：帧头|数据单元标识|数据单元|数据单元标识|数据单元|...
		AddEC( pAfnBaseDwn, &shBaseUp );
		AddTp( pAfnBaseDwn, &shBaseUp );
		AddTail( pAfnBaseDwn, &shBaseUp );
	}

}
BOOL Afn05pnIsValid( Fn_TYPE ft, WORD pn )
{
#if(MAX_CAP_NUM)
	if ( ft==FT_F41||ft==FT_F42)
	{//测量点号
		return mp_IsValid( pn );
	}
#endif//#if(MAX_CAP_NUM)
	return pn == 0; //p0
}
#endif //#if(MD_GB2008==YES)
