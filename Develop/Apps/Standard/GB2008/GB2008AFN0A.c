///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN0A.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.29 wbw 增加停上电参数查询(与重庆冲突做修改)
//	2014.5.06 zhj 对安徽用户增加查询F10无档案时回复否认的功能
//	2014.5.24 zhj 对湖北用户增加查询F801：终端抄读电压、电流时段参数的功能项
//	2014.7.21 zhj 移值专变电能表事件分级上报
//	2014.8.14 zhj F104不再受FUNC_METEREVENT宏定义控制，改为由FUNC_CURDENSITY宏单独控制
//	2014.8.15 zhj 修改F33处理，兼容河南端口定义
//	2014.11.3 zhj 修改抄表时间查询，31号端口以系统参数为准
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0A.h"
#include "GB2008.h"
#include "GB2008Funs.h"
//extern QinghaiTMetCfg gQinghaiTMetCfg[1240];
extern BOOL GetWILPara(BYTE *pChannel,BYTE *pCACPwr);
DWORD gdwLastAskF150Tm=0; //上一次查询F150的时间
extern WORD readTmRecordErrAfter(WORD wNo);
extern DWORD GetSetTimeSwitch(void);

void MoveNextAfn0AUp( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
BYTE *pBuf;

	if(ft == FT_F104)
	{
		pBuf	= (BYTE*)pShBaseUp->_pCursor;
		pShBaseUp->_pCursor = (void*)((DWORD)(pShBaseUp->_pCursor)+1+pBuf[0]*2);
	}
	else if(ft == FT_F106)
	{
		pBuf	= (BYTE*)pShBaseUp->_pCursor;
		pShBaseUp->_pCursor = (void*)((DWORD)(pShBaseUp->_pCursor)+1+pBuf[0]*5);
	}
	else
		MoveNextAfn04( pShBaseUp, ft );
}

void MoveNextAfn0Adwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft )
{
	DATA_TYPE_AFN0A_UNION un0Adwn;
	switch( ft ) 
	{
	default://.
		break;
	case FT_F10:		
		un0Adwn.pAfn0AF10dwn = (GB28_DATA_AFN0A_F10_DWN*)Data(pShBaseDwn);
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0A_F10_DWN)-sizeof(BYTE)
					+ sizeof(GB28_DATA_SEQ_2)*un0Adwn.pAfn0AF10dwn->wQuryNum);
		break;
	case FT_F11:
	case FT_F13:
	case FT_F14:
	case FT_F15:
		un0Adwn.pAfn0AF11dwn = (GB28_DATA_AFN0A_F11_DWN*)Data(pShBaseDwn);
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0A_F11_DWN)-sizeof(BYTE)
					+ sizeof(GB28_DATA_SEQ_1)*un0Adwn.pAfn0AF11dwn->byQuryNum);
		break;
	case FT_F33:
		un0Adwn.pAfn0AF11dwn = (GB28_DATA_AFN0A_F11_DWN*)Data(pShBaseDwn);
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
			+ sizeof(GB28_DATA_AFN0A_F11_DWN)-sizeof(BYTE)
			+ sizeof(GB28_DATA_SEQ_1)*un0Adwn.pAfn0AF11dwn->byQuryNum);
		break;
	case FT_F34:
		un0Adwn.pAfn0AF11dwn = (GB28_DATA_AFN0A_F11_DWN*)Data(pShBaseDwn);
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
			+ sizeof(GB28_DATA_AFN0A_F11_DWN)-sizeof(BYTE)
			+ sizeof(GB28_DATA_SEQ_1)*un0Adwn.pAfn0AF11dwn->byQuryNum);
		break;
	case FT_F38:
	case FT_F39:
		un0Adwn.pAfn0AF38dwn = (GB28_DATA_AFN0A_F38_DWN*)Data(pShBaseDwn);
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0A_F38_DWN)-sizeof(BYTE)
					+ sizeof(BYTE)*un0Adwn.pAfn0AF38dwn->byQuryNum);
		break;
#if(MAR_JIANG_SU == MUSER)
    case FT_F111:
        un0Adwn.pAfn0AF111dwn = (GB28_DATA_AFN0A_F111_DWN*)Data(pShBaseDwn);
        pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor+sizeof(GB28_DATA_AFN0A_F111_DWN));
#endif
#if(MUSER==MAR_ZHE_JIANG)
	case FT_F296:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0A_F296_DWN) );
		break;
#endif
	}
}
//处理AFN0A请求
void DealAfn0A( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	Fn_TYPE FnArray[8];
	//WORD pnArray[MAX_MP_NUM];
	DWORD FnCnt, pnCnt;
	DWORD FnI, pnI;

	//与底层交互变量
	TGB2008	*p = (TGB2008*)GethApp();
	FLAG_UNION uFlag; //标志参数
	FLAG_ARRAY_UNION uValue; //数据参数数组
	WORD wInd, wCnt; //
	CFG_UNION CfgUnion;
	TMP *pMP;
#if(GB2008_DEFINE_EX == BEI_JING_EX)
    TMP *pMP_B;
#endif

	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 

	DATA_TYPE_AFN0A_UNION dtuDwn; //0A下行报文

	DATA_TYPE_AFN0A_UNION_ARRAY dtuDwnArry; //下行数组
	DATA_TYPE_AFN04_UNION dtuUp; //用AFN04组织0A的上报报文
	DATA_TYPE_AFN04_UNION_ARRY dtuUpArry; //用来存放ARRAY指针
	GB28_DATA_SHELL_BASE shBaseUp; 
	WORD wMetSeq; //表序号
//	BYTE byCurFrm; //当前帧序号
//	BYTE byMaxCurFrm; //计算出最大帧
	DATA_TYPE_DT_UNION unDTUp;
	GB28_DATA_TYPE_19 *pW;
	memset(&uValue,0,sizeof(FLAG_ARRAY_UNION));
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0A ) )
	{
		return;
	}
	//组上行帧
	if ( WR_OK != SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0A, pAfnBaseDwn ) )
	{//1、0A如果无需回答则不必处理，直接返回； 2、出现错误
		return;
	}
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
				if ( Data(&shBaseDwn) == NULLP || Data(&shBaseUp) == NULLP )
				{//严重错误,无法继续
					Trace("AFN0A严重错误无法继续.Dwn[%x], Up[%x]", Data(&shBaseDwn), Data(&shBaseUp) );
					return;
				}
//				if ( !Afn04pnIsValid( FnArray[FnI], p->pnArray[pnI] ) )
//				{
//					continue;
//				}
				AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], GetAfn04FnSize(&shBaseUp, FnArray[FnI], 1, p->pnArray[pnI] ) );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_04, FnArray[FnI] );
				switch( FnArray[FnI] ) 
				{
				case FT_F1:
					//组上行报文
					dtuUp.pAfn04F1 = (GB28_DATA_AFN04_F1*)Data( &shBaseUp );
					uFlag.wFlag = 0x1F;
					if ( sys_GDWSysParaRead( uFlag.wFlag, uValue.wArry ) )
					{
						dtuUp.pAfn04F1->byRTS = uValue.wArry[0]/20;
						dtuUp.pAfn04F1->byUpRTS = uValue.wArry[1]/60;
						dtuUp.pAfn04F1->wTOandReCnt = WX86(uValue.wArry[2])&0x0FFF;
						dtuUp.pAfn04F1->wTOandReCnt |= (WX86(uValue.wArry[3]))<<12;
						dtuUp.pAfn04F1->byCONFlag = (BYTE)uValue.wArry[4];
						sys_SysParaRead(BIT0,&uValue.wArry[5]);
						dtuUp.pAfn04F1->byPeriod = (BYTE)uValue.wArry[5];
					}
					break;
				case FT_F2: 
					//组上行报文
					dtuUp.pAfn04F2 = (GB28_DATA_AFN04_F2*)Data( &shBaseUp );
					uFlag.dwFlag = 0x3FFFF;
					if ( !sys_GDWFwdParaRead( uFlag.dwFlag, uValue.wArry ) ) 
					{
						dtuUp.pAfn04F2->byTransCnt = 0;
						break;
					}
					dtuUp.pAfn04F2->byTransCnt = (BYTE)uValue.wArry[0]<<7;
					wCnt = uValue.wArry[1]&0x7F;
					dtuUp.pAfn04F2->byTransCnt |= wCnt;
					dtuUpArry.pAfn04F2Arry = (GB28_DATA_AFN04_F2_ARRAY*)&dtuUp.pAfn04F2->_byArrayStartAddr;
					for ( wInd = 0; wInd < wCnt; ++wInd )
					{
						dtuUpArry.pAfn04F2Arry[wInd].wTransSAddr = uValue.wArry[wInd+2];
					}
					break;
				case FT_F3: 
					//组上行报文
					dtuUp.pAfn04F3 = (GB28_DATA_AFN04_F3*)Data( &shBaseUp );
					uFlag.wFlag = 0xF;
					if ( sys_IPPortRead( uFlag.wFlag, uValue.dwArry ) )
					{
						dtuUp.pAfn04F3->dwMainIP = DW68K(uValue.dwArry[0]);
						dtuUp.pAfn04F3->wMainPort = WX86((WORD)uValue.dwArry[1]);
						dtuUp.pAfn04F3->dwBakIP = DW68K(uValue.dwArry[2]);
						dtuUp.pAfn04F3->wBakPort = WX86((WORD)uValue.dwArry[3]);
					}
					if( sys_APNParaRead( BIT0, uValue.szArry ) )
					{
						memcpy( dtuUp.pAfn04F3->szAPN, uValue.szArry, 16 );
						wInd = min(15,strlen(dtuUp.pAfn04F3->szAPN));
						memset( &dtuUp.pAfn04F3->szAPN[wInd], 0, 16-wInd );
					}
					break;
				case FT_F4: 
					//组上行报文
					dtuUp.pAfn04F4 = (GB28_DATA_AFN04_F4*)Data( &shBaseUp );
					if ( sys_GDWPhoneRead( BIT1, uValue.szArry ) )
					{
						GB28PhoneByte2Char( dtuUp.pAfn04F4->byZ, uValue.szArry, TD21 );
					}
					if ( sys_GDWPhoneRead( BIT0, uValue.szArry ) )
					{
						GB28PhoneByte2Char( dtuUp.pAfn04F4->bySM, uValue.szArry, TD21 );
					}
					break;
				case FT_F5:
					//组上行报文
					dtuUp.pAfn04F5 = (GB28_DATA_AFN04_F5*)Data( &shBaseUp );					
					if(sys_SysParaRead(BIT8 | BIT9,uValue.wArry))
					{
						dtuUp.pAfn04F5->byPwdArithNo = (BYTE)uValue.wArry[0];
						dtuUp.pAfn04F5->wPwd = WX86((WORD)uValue.wArry[1]);
					}					
					break;
				case FT_F6:
					//组上行报文
					dtuUp.pAfn04F6 = (GB28_DATA_AFN04_F6*)Data( &shBaseUp );
					if ( sys_GDWGAddrRead( uValue.wArry ) ) 
					{
						for ( wInd = 0; wInd < 8; ++wInd )
						{
							dtuUp.pAfn04F6->wGroupAddr[wInd] = WX86(uValue.wArry[wInd]);
						}
					}
					break;
				case FT_F7:
					//组上行报文
					//终端IP地址和端口
					//代理用户名密码
					dtuUp.pAfn04F7 = (GB28_DATA_AFN04_F7*)Data( &shBaseUp );
					dtuUpArry.pAfn04F7Arry = (GB28_DATA_AFN04_F7_ARRAY*)&dtuUp.pAfn04F7->_byArrayStartAddr;					
					if ( sys_GDWProxyInfoRead(uValue.szArry,&uValue.szArry[32] ) )
					{
						dtuUp.pAfn04F7->byPrxyUsrLen = min(20, strlen(uValue.szArry) );
						memcpy( (char*)dtuUpArry.pAfn04F7Arry->DataSet, uValue.szArry,dtuUp.pAfn04F7->byPrxyUsrLen );
						dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen] = min(20, strlen(&uValue.szArry[32]) );
						
						memcpy( (char*)&dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen+1],
							&uValue.szArry[32], dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen] );
					}
					else
					{
						dtuUp.pAfn04F7->byPrxyUsrLen = 0;
						dtuUpArry.pAfn04F7Arry->DataSet[0] = 0;
					}
					uFlag.wFlag = BIT5|BIT6;
					if ( sys_GDWSysParaRead( uFlag.wFlag, uValue.wArry ) )
					{
						dtuUp.pAfn04F7->byPrxyType = (BYTE)uValue.wArry[0];
						dtuUp.pAfn04F7->byPrxyConMode = (BYTE)uValue.wArry[1];
					}
					uFlag.wFlag = BIT4|BIT6|BIT7|BIT10|BIT11|BIT12;
					if ( sys_IPPortRead( uFlag.wFlag, uValue.dwArry ) )
					{
						dtuUp.pAfn04F7->dwNGIP = DW68K(uValue.dwArry[0]);
						dtuUp.pAfn04F7->dwPrxyIP = DW68K(uValue.dwArry[1]);
						dtuUp.pAfn04F7->wPrxyPort = WX86((WORD)uValue.dwArry[2]);
						dtuUp.pAfn04F7->dwSelfIP = DW68K(uValue.dwArry[3]);						
						dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen
							+dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen]+1] = LLBYTE(uValue.dwArry[4]);
						dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen
							+dtuUpArry.pAfn04F7Arry->DataSet[dtuUp.pAfn04F7->byPrxyUsrLen]+2] = LHBYTE(uValue.dwArry[4]);
						dtuUp.pAfn04F7->dwSelfMask = DW68K(uValue.dwArry[5]);
					}
					break;
				case FT_F8:
					//组上行报文
					dtuUp.pAfn04F8 = (GB28_DATA_AFN04_F8*)Data( &shBaseUp );
					uFlag.byFlag = 0x0F;//BIT0-3
					if(sys_SysParaRead((WORD)(BIT1 | BIT3),uValue.wArry))
					{
						dtuUp.pAfn04F8->wRedialInv = (WORD)WX86(uValue.wArry[0]);
						dtuUp.pAfn04F8->byWorkMode = (BYTE)uValue.wArry[1];	
					}
					if ( sys_GDWComParaWrite( 7, uValue.dwArry ) )
					{
						dtuUp.pAfn04F8->byRedialCnt = (BYTE)uValue.dwArry[0];
						dtuUp.pAfn04F8->byAutoOffTime = (BYTE)uValue.dwArry[1];
						dtuUp.pAfn04F8->byPerdFlag[0] = LLBYTE(uValue.dwArry[2]);
						dtuUp.pAfn04F8->byPerdFlag[1] = LHBYTE(uValue.dwArry[3]);
						dtuUp.pAfn04F8->byPerdFlag[2] = HLBYTE(uValue.dwArry[4]);	
					}	
					break;
				case FT_F9:
					//组上行报文
					dtuUp.pAfn04F9 = (GB28_DATA_AFN04_F9*)Data( &shBaseUp );
					if ( sys_GDWGetAlmMask( BIT0, uValue.szArry ) )
					{
						memcpy( dtuUp.pAfn04F9->byEventValidFlag, uValue.szArry, 8 );
					}
					if ( sys_GDWGetAlmMask( BIT1, uValue.szArry ) )
					{
						memcpy( dtuUp.pAfn04F9->byEventGradeFlag, uValue.szArry, 8 );
					}
					break;
				case FT_F10:
					dtuDwn.pAfn0AF10dwn = (GB28_DATA_AFN0A_F10_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq2 = (GB28_DATA_SEQ_2*)&dtuDwn.pAfn0AF10dwn->_byArryStartAddr;
					//组上行报文
					dtuUp.pAfn04F10 = (GB28_DATA_AFN04_F10*)Data( &shBaseUp );
					dtuUp.pAfn04F10->wMeterCnt = 0;
					wCnt = uValue.wArry[0];
					if (dtuDwn.pAfn0AF10dwn->wQuryNum>=MAX_MP_NUM)
					{
						wCnt=dtuDwn.pAfn0AF10dwn->wQuryNum;
					}
					dtuUpArry.pAfn04F10Arry = (GB28_DATA_AFN04_F10_ARRAY*)&dtuUp.pAfn04F10->_byArrayStartAddr;
					
			
					if (dtuDwn.pAfn0AF10dwn->wQuryNum==0)
					{//查询数量为0，全部返回
						wCnt = MAX_MP_NUM;
					}
					else
					{
						wCnt = min(MAX_MP_NUM,dtuDwn.pAfn0AF10dwn->wQuryNum);
					}
					for ( wInd=0; wInd<wCnt; ++wInd )
					{

						if (dtuDwn.pAfn0AF10dwn->wQuryNum==0)
						{//查询数量为0，全部返回
							wMetSeq = wInd+1;
						}
						else
						{
							wMetSeq = dtuDwnArry.pSeq2[wInd].wSeq;
						}
// 						if (wMetSeq>=MAX_MP_NUM)
// 						{
// 							memcpy( &dtuUpArry.pAfn04F10Arry[dtuUp.pAfn04F10->wMeterCnt],&gQinghaiTMetCfg[wMetSeq-MAX_MP_NUM],sizeof(gQinghaiTMetCfg[wMetSeq-MAX_MP_NUM]));
// 						}
// 						else
						{
							if(!mp_MeterSeq2MPNo(wMetSeq,&uValue.wArry[0]))
								continue;
							{
								TMP *pMP=pGetMP(uValue.wArry[0]);
								memcpy(&CfgUnion.Met,&pMP->Cfg.Met,sizeof(TMetCfg));
								dtuUpArry.pAfn04F10Arry[dtuUp.pAfn04F10->wMeterCnt].wMPNo = uValue.wArry[0];
								if( !GB28A04F10ToMetCfg( &dtuUpArry.pAfn04F10Arry[dtuUp.pAfn04F10->wMeterCnt], 
														&CfgUnion.Met, TD21 ) )
								{
									continue;
								}
							}
						}
						++dtuUp.pAfn04F10->wMeterCnt;
						if( dtuUp.pAfn04F10->wMeterCnt > MAX_TX_NUM_F10 )
						{
							MoveNext( &shBaseUp, AT_AFN_04, FnArray[FnI] );
							AddEC( pAfnBaseDwn, &shBaseUp );
							AddTp( pAfnBaseDwn, &shBaseUp );
							Add(  &shBaseUp , ATE_TAIL, FT_NUL );
							//使用下一个缓冲区重新组帧
							_SmockWrite(  &afnBaseUp, &shBaseUp,  FO_MID);
							MoveFirst(  &shBaseUp  );
							AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], GetAfn04FnSize(&shBaseUp, FnArray[FnI], 1, p->pnArray[pnI] ) );
							MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
							Add( &shBaseUp, AT_AFN_04, FnArray[FnI] );
							dtuUp.pAfn04F10 = (GB28_DATA_AFN04_F10*)Data( &shBaseUp );
							dtuUp.pAfn04F10->wMeterCnt=0;	
							dtuUpArry.pAfn04F10Arry = (GB28_DATA_AFN04_F10_ARRAY*)&dtuUp.pAfn04F10->_byArrayStartAddr;
						}
					}
/*///////////////////////安徽用户判断///////////////////////*/
#if(MUSER == MAR_AN_HUI)
					if( dtuUp.pAfn04F10->wMeterCnt==0 )
					{
						if ( WR_OK==SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn) )
						{
							AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
							MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
							Add( &shBaseUp, AT_AFN_00, FT_F2 );
							AddEC( pAfnBaseDwn, &shBaseUp );
							AddTp( pAfnBaseDwn, &shBaseUp );
							AddTail( pAfnBaseDwn, &shBaseUp );
							return;
						}						
					}
#endif
/*///////////////////////////////////////////////*/
					break;
				case FT_F11:
					//组上行报文
					dtuUp.pAfn04F11 = (GB28_DATA_AFN04_F11*)Data( &shBaseUp );
					dtuUp.pAfn04F11->byPulseCnt = 0;				
					wCnt			= (BYTE)uValue.wArry[0];
					dtuUpArry.pAfn04F11Arry = (GB28_DATA_AFN04_F11_ARRAY*)&dtuUp.pAfn04F11->_byArrayStartAddr;
					dtuDwn.pAfn0AF11dwn = (GB28_DATA_AFN0A_F11_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq1= (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF11dwn->_byArryStartAddr;
					if (dtuDwn.pAfn0AF11dwn->byQuryNum == 0)
					{//查询数量为0，全部返回
						wCnt	= MAX_PULSE_INPUT;
					}
					else
					{
						wCnt	= min(MAX_PULSE_INPUT,dtuDwn.pAfn0AF11dwn->byQuryNum);
					}
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						if (dtuDwn.pAfn0AF11dwn->byQuryNum==0)
						{//查询数量为0，全部返回
							wMetSeq = (BYTE)(wInd+1);
						}
						else
						{
							wMetSeq = (BYTE)dtuDwnArry.pSeq1[wInd].bySeq;
						}
						if ( !sys_PulsCfgRead( (BYTE)wMetSeq, &uValue.wArry[0], &uValue.byArry[1], &uValue.wArry[8] ) )
						{
							continue;
						}
						dtuUpArry.pAfn04F11Arry[dtuUp.pAfn04F11->byPulseCnt].byMPNo = uValue.byArry[0];
						dtuUpArry.pAfn04F11Arry[dtuUp.pAfn04F11->byPulseCnt].byProp = uValue.byArry[1];
						dtuUpArry.pAfn04F11Arry[dtuUp.pAfn04F11->byPulseCnt].wMeterConst = uValue.wArry[8];
						dtuUpArry.pAfn04F11Arry[dtuUp.pAfn04F11->byPulseCnt].byPortNo = (BYTE)wMetSeq;
						++dtuUp.pAfn04F11->byPulseCnt;
					}
					break;
				case FT_F12:
					//组上行报文
					dtuUp.pAfn04F12 = (GB28_DATA_AFN04_F12*)Data( &shBaseUp );
					sys_GDWSysParaRead(BIT7,uValue.wArry[0]);
					sys_SysParaRead(BIT10,&uValue.wArry[1]);
					dtuUp.pAfn04F12->byStateConFlag = (BYTE)uValue.wArry[0];
					dtuUp.pAfn04F12->byStatePropFlag = 0xFF^(BYTE)uValue.wArry[1];
					break;
				case FT_F13:
					//组上行报文
					dtuUp.pAfn04F13 = (GB28_DATA_AFN04_F13*)Data( &shBaseUp );
					dtuUp.pAfn04F13->bySimCnt = 0;
					wCnt = (BYTE)uValue.wArry[0];
					dtuUpArry.pAfn04F13Arry = (GB28_DATA_AFN04_F13_ARRAY*)&dtuUp.pAfn04F13->_byArrayStartAddr;
					dtuDwn.pAfn0AF13dwn = (GB28_DATA_AFN0A_F13_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq1 = (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF13dwn->_byArryStartAddr;
					if (dtuDwn.pAfn0AF13dwn->byQuryNum==0)
					{//查询数量为0，全部返回
						wCnt = MAX_ANALOG_NUM;
					}
					else
					{
						wCnt = min(MAX_ANALOG_NUM,dtuDwn.pAfn0AF13dwn->byQuryNum);
					}
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						if (dtuDwn.pAfn0AF13dwn->byQuryNum==0)
						{//查询数量为0，全部返回
							wMetSeq = (BYTE)(wInd+1);
						}
						else
						{
							wMetSeq = (BYTE)dtuDwnArry.pSeq1[wInd].bySeq;
						}
						if ( !sys_AnalogCfgRead( (BYTE)wMetSeq,
												&uValue.wArry[0],
												&uValue.byArry[1] 
												) )
						{
							continue;
						}
						dtuUpArry.pAfn04F13Arry[dtuUp.pAfn04F13->bySimCnt].byMPNo = uValue.byArry[0];
						dtuUpArry.pAfn04F13Arry[dtuUp.pAfn04F13->bySimCnt].bySimProp = uValue.byArry[1];
						dtuUpArry.pAfn04F13Arry[dtuUp.pAfn04F13->bySimCnt].bySimPortNo = (BYTE)wMetSeq;
						++dtuUp.pAfn04F13->bySimCnt;
					}
					break;
				case FT_F14:
					//组上行报文
					dtuUp.pAfn04F14 = (GB28_DATA_AFN04_F14*)Data( &shBaseUp );
					dtuUp.pAfn04F14->byGroupCnt = 0;
					wCnt = grp_NumRead();
					dtuUpArry.pAfn04F14Arry = (GB28_DATA_AFN04_F14_ARRAY*)&dtuUp.pAfn04F14->_byArrayStartAddr;
					dtuDwn.pAfn0AF14dwn = (GB28_DATA_AFN0A_F14_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq1 = (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF14dwn->_byArryStartAddr;
					if (dtuDwn.pAfn0AF14dwn->byQuryNum==0)
					{//查询数量为0，全部返回
						wCnt = MAX_GRP_NUM;
					}
					else
					{
						wCnt = min(MAX_GRP_NUM,dtuDwn.pAfn0AF14dwn->byQuryNum);
					}
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						if (dtuDwn.pAfn0AF14dwn->byQuryNum==0)
						{//查询数量为0，全部返回
							wMetSeq = (BYTE)(wInd+1);
						}
						else
						{
							wMetSeq = (BYTE)dtuDwnArry.pSeq1[wInd].bySeq;
						}
						if ( !grp_Get( (BYTE)wMetSeq, &CfgUnion.Grp ) )
						{
							continue;
						}
						if ( !GB28A04F14ToGrpCfg( dtuUpArry.pAfn04F14Arry, &CfgUnion.Grp, TD21 ) )
						{
							continue;
						}
						dtuUpArry.pAfn04F14Arry = GetAfn04F14NextArray( dtuUpArry.pAfn04F14Arry );
						++dtuUp.pAfn04F14->byGroupCnt;
					}
					break;
				case FT_F15:
					//组上行报文
					dtuUp.pAfn04F15 = (GB28_DATA_AFN04_F15*)Data( &shBaseUp );					
					wCnt = (BYTE)uValue.wArry[0];
					dtuUp.pAfn04F15->byGroupCnt = 0;
					dtuUpArry.pAfn04F15Arry = (GB28_DATA_AFN04_F15_ARRAY*)&dtuUp.pAfn04F15->_byArrayStartAddr;

					dtuDwn.pAfn0AF15dwn = (GB28_DATA_AFN0A_F15_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq1 = (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF15dwn->_byArryStartAddr;
					if (dtuDwn.pAfn0AF15dwn->byQuryNum==0)
					{//查询数量为0，全部返回
						wCnt = MAX_DIFF_NUM;
					}
					else
					{
						wCnt = min(MAX_DIFF_NUM,dtuDwn.pAfn0AF15dwn->byQuryNum);
					}
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						if (dtuDwn.pAfn0AF15dwn->byQuryNum==0)
						{//查询数量为0，全部返回
							wMetSeq = (BYTE)(wInd+1);
						}
						else
						{
							wMetSeq = (BYTE)dtuDwnArry.pSeq1[wInd].bySeq;
						}					
						if ( !sys_GDWDifCfgRead( (BYTE)wMetSeq, &CfgUnion.Diff ) )
						{
							continue;
						}
						if ( !GB28A04F15ToDifCfg( &dtuUpArry.pAfn04F15Arry[dtuUp.pAfn04F15->byGroupCnt], &CfgUnion.Diff, TD21 ) )
						{
							continue;
						}
						++dtuUp.pAfn04F15->byGroupCnt;
					}
					break;
				case FT_F16:
					//组上行报文
					dtuUp.pAfn04F16 = (GB28_DATA_AFN04_F16*)Data( &shBaseUp );
					if ( sys_APNParaRead( BIT1, uValue.szArry ) )
					{
						memcpy( dtuUp.pAfn04F16->szUserName, uValue.szArry, USR_NAME_BYTE_CNT );
						wInd = min(USR_NAME_BYTE_CNT,strlen(dtuUp.pAfn04F16->szUserName));
						memset( &dtuUp.pAfn04F16->szUserName[wInd], 0, USR_NAME_BYTE_CNT-wInd );
					}
					if ( sys_APNParaRead( BIT2, uValue.szArry ) )
					{
						memcpy( dtuUp.pAfn04F16->szPwd, uValue.szArry, USR_PWD_BYTE_CNT );
						wInd = min(USR_PWD_BYTE_CNT,strlen(dtuUp.pAfn04F16->szPwd));
						memset( &dtuUp.pAfn04F16->szPwd[wInd], 0, USR_PWD_BYTE_CNT-wInd );
					}
					break;
				case FT_F17:
					//组上行报文
					/*dtuUp.pAfn04F17 = (GB28_DATA_AFN04_F17*)Data( &shBaseUp );
					if ( sys_FKParaRead( BIT0, uValue.dwArry ) )
					{
						GB28_DT02ToLong( &dtuUp.pAfn04F17->dtBADValue, (long*)&uValue.dwArry[0], TD21, M_1 );
					}*/
					break;
				case FT_F18:
					//组上行报文
					/*dtuUp.pAfn04F18 = (GB28_DATA_AFN04_F18*)Data( &shBaseUp );
					if ( sys_PKTmParaRead( 1, &CfgUnion.PkTM ) )
					{
						GB28A04F18ToPkTM( dtuUp.pAfn04F18, &CfgUnion.PkTM, TD21 );
					}*/
					break;
				case FT_F19:
					//组上行报文
				/*	dtuUp.pAfn04F19 = (GB28_DATA_AFN04_F19*)Data( &shBaseUp );
					if ( sys_FKParaRead( BIT1, uValue.dwArry ) )
					{
						GB28_DT04ToDW( &dtuUp.pAfn04F19->dtModulus, &uValue.dwArry[0], TD21, M_100 );
					}*/
					break;
				case FT_F20:
					//组上行报文
				/*	dtuUp.pAfn04F20 = (GB28_DATA_AFN04_F20*)Data( &shBaseUp );
					if ( sys_FKParaRead( BIT2, uValue.dwArry ) )
					{
						GB28_DT04ToDW( &dtuUp.pAfn04F20->dtModulus, &uValue.dwArry[0], TD21, M_100 );
						break;
					}*/
					break;
				case FT_F21:
					//组上行报文
					dtuUp.pAfn04F21 = (GB28_DATA_AFN04_F21*)Data( &shBaseUp );
					if ( sys_EKTmParaRead( &CfgUnion.EkTM ) )
					{
						GB28A04F21ToEkTM( dtuUp.pAfn04F21, &CfgUnion.EkTM, TD21 );
					}
					break;
				case FT_F22:
					//组上行报文
					dtuUp.pAfn04F22 = (GB28_DATA_AFN04_F22*)Data( &shBaseUp );
					if ( sys_EKTmParaRead( &CfgUnion.EkTM ) )
					{
						dtuUp.pAfn04F22->byFvNum = CfgUnion.EkTM.byFvNum;
						unDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn04F22->_byStartAddr;
						for ( wInd = 0; wInd < dtuUp.pAfn04F22->byFvNum; ++wInd )
						{
							if( DU_ERR == GB28_DT03ToLong( unDTUp.pDT03,&CfgUnion.EkTM.Fv[wInd], DU_KWH_LI, TD21, M_1 ) )
							{
								break;
							}
							++unDTUp.pDT03;
						}
					}
					break;
				case FT_F23:
					//组上行报文
					/*dtuUp.pAfn04F23 = (GB28_DATA_AFN04_F23*)Data( &shBaseUp );
					if ( sys_FKParaRead( BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn04F23->byCFWarnFlag[0] = LLBYTE(uValue.dwArry[0]);						
						dtuUp.pAfn04F23->byCFWarnFlag[1] = LHBYTE(uValue.dwArry[0]);						
						dtuUp.pAfn04F23->byCFWarnFlag[2] = HLBYTE(uValue.dwArry[0]);
					}*/
					break;
				case FT_F25:
					//组上行报文
					dtuUp.pAfn04F25 = (GB28_DATA_AFN04_F25*)Data( &shBaseUp );
					uFlag.wFlag = BIT0|BIT1|BIT2|BIT3|BIT4|BIT5;
					if ( !mp_GDWBaseCfgRead( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
					{
						break;
					}
					dtuUp.pAfn04F25->wDYBL = WX86((WORD)uValue.dwArry[0]);
					dtuUp.pAfn04F25->wDLBL = WX86((WORD)uValue.dwArry[1]);
					GB28_DT07ToDW( &dtuUp.pAfn04F25->dtRatedV, &uValue.dwArry[2], TD21, M_10 );//0.01V
					switch( uValue.dwArry[5] &0x03) //wbw 110407
					{
					case 0x01:	dtuUp.pAfn04F25->byLineMode = (BYTE)uValue.dwArry[4] ;			break;
					case 0x02:	dtuUp.pAfn04F25->byLineMode = (BYTE)uValue.dwArry[4] ;			break;
					case 0x03:	dtuUp.pAfn04F25->byLineMode = (BYTE)uValue.dwArry[4] ;			break;
					default:	dtuUp.pAfn04F25->byLineMode = 0;								break;
					}			
					//额定电流、额定负荷
					if ( !GB28_DT22ToDW( &dtuUp.pAfn04F25->dtRatedA, &uValue.dwArry[3], TD21, M_100 ) )//0.001A
					{
						break;
					}
					if ( !GB28_DT23ToDW( &dtuUp.pAfn04F25->dtRatedCharge, &uValue.dwArry[4], TD21, M_1 ) )//0.1w
					{
						break;
					}
					break;
				case FT_F26:
					//组上行报文
					dtuUp.pAfn04F26 = (GB28_DATA_AFN04_F26*)Data( &shBaseUp );
					uFlag.dwFlag = 0x7FFFFF; //BIT0~BIT12;					
					if ( !mp_GDWGetThreshHold( p->pnArray[pnI], uFlag.dwFlag, uValue.lArry ) ) 
					{
						break;
					}
					GB28_DT07ToDW( &dtuUp.pAfn04F26->dtVHGUpLmt, &uValue.dwArry[0], TD21, M_10 );//0.01V
					GB28_DT07ToDW( &dtuUp.pAfn04F26->dtVHGLowLmt, &uValue.dwArry[1], TD21, M_10 );//0.01V
					GB28_DT07ToDW( &dtuUp.pAfn04F26->dtVDXLmt, &uValue.dwArry[2], TD21, M_10 );//0.01V
					GB28_DT07ToDW( &dtuUp.pAfn04F26->dtVHGUp2Lmt, &uValue.dwArry[3], TD21, M_10 );//0.01V
					dtuUp.pAfn04F26->byVHGUp2TmLmt = uValue.lArry[4];
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtVHGUp2ResPer, &uValue.lArry[5], TD21, M_10 );//0.01%
					GB28_DT07ToDW( &dtuUp.pAfn04F26->dtVHGLow2Lmt, &uValue.dwArry[6], TD21, M_10 );//0.01V
					dtuUp.pAfn04F26->byVHGLow2TmLmt = uValue.lArry[7];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtVHGLow2ResPer, &uValue.lArry[8], TD21, M_10 );//0.01%
					GB28_DT25ToLong( &dtuUp.pAfn04F26->dtAUp2Lmt, (long*)&uValue.dwArry[9], TD21, M_1 );//0.001A
					dtuUp.pAfn04F26->byAUp2TmLmt = uValue.lArry[10];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtAUp2ResPer, &uValue.lArry[11], TD21, M_10 );//0.01%
					GB28_DT25ToLong( &dtuUp.pAfn04F26->dtAUpLmt, (long*)&uValue.dwArry[12], TD21, M_1 );//0.001A
					dtuUp.pAfn04F26->byAUpTmLmt = uValue.lArry[13];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtAUpResPer, &uValue.lArry[14], TD21, M_10 );//0.01%
					GB28_DT25ToLong( &dtuUp.pAfn04F26->dtA0UpLmt, (long*)&uValue.dwArry[15], TD21, M_1 );//0.001A
					dtuUp.pAfn04F26->byA0UpTmLmt = uValue.lArry[16];
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtA0UpResPer, &uValue.lArry[17], TD21, M_10 );//0.01%
					GB28_DT23ToDW( &dtuUp.pAfn04F26->dtSZWUp2Lmt, &uValue.dwArry[18], TD21, M_1 );//0.1w
					dtuUp.pAfn04F26->bySZWUp2TmLmt = uValue.lArry[19];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtSZWUp2ResPer, &uValue.lArry[20], TD21, M_10 );//0.01%
					GB28_DT23ToDW( &dtuUp.pAfn04F26->dtSZWUpLmt, &uValue.dwArry[21], TD21, M_1 );//0.1w
					dtuUp.pAfn04F26->bySZWUpTmLmt = uValue.lArry[22];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtSZWUpResPer, &uValue.lArry[23], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtVImbalanceLmt, (long*)&uValue.dwArry[24], TD21, M_10 );//0.01%
					dtuUp.pAfn04F26->byVImbalanceTmLmt = uValue.lArry[25];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtVImbalanceResPer, &uValue.lArry[26], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtAImbalanceLmt, (long*)&uValue.dwArry[27], TD21, M_10 );//0.01%
					dtuUp.pAfn04F26->byAImbalanceTmLmt = uValue.lArry[28];					
					GB28_DT05ToLong( &dtuUp.pAfn04F26->dtAImbalanceResPer, &uValue.lArry[29], TD21, M_10 );//0.01%
					dtuUp.pAfn04F26->bySYTimeLmt = (BYTE)uValue.lArry[30];
					break;
				case FT_F27:
					//组上行报文
					dtuUp.pAfn04F27 = (GB28_DATA_AFN04_F27*)Data( &shBaseUp );
						//测量点铜损、铁损参数
					if (!mp_GDWExCfgRead(p->pnArray[pnI], 0xFFF, uValue.dwArry) )
					{
						break; 
					}
					for( wInd=0; wInd<12;++wInd)
					{
						GB28_DT26ToDW( &dtuUp.pAfn04F27->dtTT[wInd], &uValue.dwArry[wInd], TD21, M_1 );
					}
					break;
				case FT_F28:
					//组上行报文
					dtuUp.pAfn04F28 = (GB28_DATA_AFN04_F28*)Data( &shBaseUp );
					uFlag.dwFlag = BIT12|BIT13;
					if ( mp_GDWExCfgRead( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) ) 
					{
						GB28_DT05ToLong( &dtuUp.pAfn04F28->dtFactorLmt1, (long*)&uValue.dwArry[0], TD21, M_10 );//0.01%
						GB28_DT05ToLong( &dtuUp.pAfn04F28->dtFactorLmt2, (long*)&uValue.dwArry[1], TD21, M_10 );//0.01%
					}					
					break;
				case FT_F29:
					//组上行报文
					dtuUp.pAfn04F29 = (GB28_DATA_AFN04_F29*)Data( &shBaseUp );
					if ( mp_BaseCfgRead( p->pnArray[pnI], BIT13, uValue.dwArry ) ) 
					{
						memcpy( dtuUp.pAfn04F29->szLoclMeterNo, (char*)uValue.dwArry, 12 );
					}
					break;

				case FT_F30:
					//组上行报文
					dtuUp.pAfn04F30 = (GB28_DATA_AFN04_F30*)Data( &shBaseUp );
					if ( mp_BaseCfgRead( p->pnArray[pnI], BIT14, uValue.dwArry ) ) 
					{
						dtuUp.pAfn04F30->runOrStop = (BYTE)uValue.dwArry[0];
					}
					break;
				case FT_F31:
					//组上行报文
					dtuUp.pAfn04F31 = (GB28_DATA_AFN04_F31*)Data( &shBaseUp );
					dtuUp.pAfn04F31->byNum=0;
					dtuUpArry.pAfn04F31Arry=(GB28_DATA_AFN04_F31_ARRAY*)&dtuUp.pAfn04F31->_byArrayStartAddr;
					for( wInd=0; wInd<3;++wInd)
					{
                        mp_ZBNodeAddrF31( p->pnArray[pnI],dtuUpArry.pAfn04F31Arry,(BYTE)wInd,TD21 );
						if (dtuUpArry.pAfn04F31Arry->zbPortNo.by1==0 && dtuUpArry.pAfn04F31Arry->zbPortNo.by2==0
							&& dtuUpArry.pAfn04F31Arry->zbPortNo.by3==0 && dtuUpArry.pAfn04F31Arry->zbPortNo.by4==0
							&& dtuUpArry.pAfn04F31Arry->zbPortNo.by5==0 && dtuUpArry.pAfn04F31Arry->zbPortNo.by6==0)
						{
							break;
						}
						dtuUp.pAfn04F31->byNum++;
						dtuUpArry.pAfn04F31Arry = GetAfn04F31NextArray( dtuUpArry.pAfn04F31Arry );
					}
					break;
				case FT_F33:
					//组上行报文
				#if 0  //.......	
					dtuUp.pAfn04F33 = (GB28_DATA_AFN04_F33*)Data( &shBaseUp );
					//终端抄表运行参数设置
					dtuUpArry.pAfn04F33Arry = (GB28_DATA_AFN04_F33_ARRAY*)&dtuUp.pAfn04F33->_byArrayStartAddr;
					dtuDwn.pAfn0AF33dwn = (GB28_DATA_AFN0A_F33_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq1 = (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF33dwn->_byArryStartAddr;
					
					dtuUp.pAfn04F33->byNum = dtuDwn.pAfn0AF33dwn->byQuryNum;
					wMetSeq	= 0;
					for(wCnt=0;wCnt<dtuUp.pAfn04F33->byNum;wCnt++)
					{
						wMetSeq++;
						dtuUpArry.pAfn04F33Arry->byPortNo = dtuDwnArry.pSeq1[wCnt].bySeq;		
						GB28A04F33ToCBCfg( dtuUpArry.pAfn04F33Arry, TD21 ); 
						if(dtuUpArry.pAfn04F33Arry->byPortNo == 31)
						{//31号端口抄表时段以gSysCfg中参数为准 //zhj 2014.11.3
							dtuUpArry.pAfn04F33Arry->byCBPerdNum = gSysCfg.byCBPerdNum;
							pW = (GB28_DATA_TYPE_19 *)&dtuUpArry.pAfn04F33Arry->_byArryStartAddr2;
							for(wInd=0;wInd<gSysCfg.byCBPerdNum;wInd++)
							{
								GB28_DT19ToHM(&pW[2*wInd],&gSysCfg.wCBStartTm[wInd],TD21); //zhj 2014.10.29
								GB28_DT19ToHM(&pW[2*wInd+1],&gSysCfg.wCBEndTm[wInd],TD21); //zhj 2014.10.29
							}
						}
						dtuUpArry.pAfn04F33Arry = GetAfn04F33NextArray( dtuUpArry.pAfn04F33Arry );
					}
					if(wMetSeq == 0)
					{
						wMetSeq++;
						dtuUpArry.pAfn04F33Arry->byPortNo = 2;		
						GB28A04F33ToCBCfg( dtuUpArry.pAfn04F33Arry, TD21 ); 
						dtuUpArry.pAfn04F33Arry = GetAfn04F33NextArray( dtuUpArry.pAfn04F33Arry );
					}
					dtuUp.pAfn04F33->byNum	= (BYTE)wMetSeq;
			#endif
					break;
					//组上行报文
// 					dtuUp.pAfn04F33 = (GB28_DATA_AFN04_F33*)Data( &shBaseUp );
// 					//终端抄表运行参数设置
// 					dtuUp.pAfn04F33->byNum = 0;
// 					dtuUpArry.pAfn04F33Arry = (GB28_DATA_AFN04_F33_ARRAY*)&dtuUp.pAfn04F33->_byArrayStartAddr;
// 					dtuDwn.pAfn0AF33dwn = (GB28_DATA_AFN0A_F33_DWN*)Data( &shBaseDwn );
// 					dtuDwnArry.pSeq1 = (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF33dwn->_byArryStartAddr;
// 					if(dtuDwn.pAfn0AF33dwn->byQuryNum==0) 
// 					{
// 						dtuDwn.pAfn0AF33dwn->byQuryNum =1;
// 						dtuDwnArry.pSeq1[wCnt].bySeq   =31;
// 					}
// 					for ( wCnt=0; wCnt<min(dtuDwn.pAfn0AF33dwn->byQuryNum,MAX_DWONPORT_NUM); ++wCnt )
// 					{
// 						if(dtuDwnArry.pSeq1[wCnt].bySeq==31 || dtuDwnArry.pSeq1[wCnt].bySeq==2)
// 						else //485
// 						{
//                            if ( sys_DownPortRunRead( dtuDwnArry.pSeq1[wCnt].bySeq, &CfgUnion.PortRunCfg ) )
// 						   {
// 							   	dtuUpArry.pAfn04F33Arry->byPortNo = dtuDwnArry.pSeq1[wCnt].bySeq;
// 							//抄表日期、时间
// 								dtuUpArry.pAfn04F33Arry->dwCBDate = DWX86(CfgUnion.PortRunCfg.dwCBDate);
// 								dtuUpArry.pAfn04F33Arry->dtCBTime.byHour = Bin2Bcd( LHBYTE(CfgUnion.PortRunCfg.dtCBTime) );
// 								dtuUpArry.pAfn04F33Arry->dtCBTime.byMin = Bin2Bcd( LLBYTE(CfgUnion.PortRunCfg.dtCBTime) );
// 							//抄表间隔
// 								dtuUpArry.pAfn04F33Arry->byCBIntvl = (BYTE)CfgUnion.PortRunCfg.byCBIntvl;
// 							//台区集中抄表运行控制字
// 							//对电表广播校时定时时间 HL-day LH-hour LL-min
// 							//允许抄表时段数m（0≤m≤24）
// 								dtuUpArry.pAfn04F33Arry->wRunCtrlFlag = (BYTE)CfgUnion.PortRunCfg.wRunCtrlFlag;
// 								dtuUpArry.pAfn04F33Arry->dtAdjustTm.byDay = (BYTE)Bin2Bcd( HLBYTE(CfgUnion.PortRunCfg.dtAdjustTm) );
// 								dtuUpArry.pAfn04F33Arry->dtAdjustTm.byHour= (BYTE)Bin2Bcd( LHBYTE(CfgUnion.PortRunCfg.dtAdjustTm) );
// 								dtuUpArry.pAfn04F33Arry->dtAdjustTm.byMin = (BYTE)Bin2Bcd( LLBYTE(CfgUnion.PortRunCfg.dtAdjustTm) );
// 								dtuUpArry.pAfn04F33Arry->byCBPerdNum = (BYTE)CfgUnion.PortRunCfg.byCBPerdNum;
// 								unDTUp.pDT19 = (GB28_DATA_TYPE_19*)&dtuUpArry.pAfn04F33Arry->_byArryStartAddr2;
// 								for( wInd=0; wInd<dtuUpArry.pAfn04F33Arry->byCBPerdNum; ++wInd )
// 								{
// 									unDTUp.pDT19->byHour = Bin2Bcd( LHBYTE(CfgUnion.PortRunCfg.wCBStartTm[wInd]) );
// 									unDTUp.pDT19->byMin  = Bin2Bcd( LLBYTE(CfgUnion.PortRunCfg.wCBStartTm[wInd]) );
// 									unDTUp.pDT19 += 2;
// 								}
// 								unDTUp.pDT19 = (GB28_DATA_TYPE_19*)&dtuUpArry.pAfn04F33Arry->_byArryStartAddr2;
// 								++unDTUp.pDT19;
// 								for( wInd=0; wInd<dtuUpArry.pAfn04F33Arry->byCBPerdNum; ++wInd )
// 								{
// 									unDTUp.pDT19->byHour = Bin2Bcd( LHBYTE(CfgUnion.PortRunCfg.wCBEndTm[wInd]) );
// 									unDTUp.pDT19->byMin = Bin2Bcd( LLBYTE(CfgUnion.PortRunCfg.wCBEndTm[wInd]) );
// 									unDTUp.pDT19 += 2;
// 								}
// 							
// 						   }
// 						}
// 						dtuUp.pAfn04F33->byNum++;
// 						dtuUpArry.pAfn04F33Arry = GetAfn04F33NextArray( dtuUpArry.pAfn04F33Arry );
//					}					
// 				break;
				case FT_F34:
					dtuUp.pAfn04F34 = (GB28_DATA_AFN04_F34*)Data( &shBaseUp );
					dtuUp.pAfn04F34->byNum=0;
					dtuUpArry.pAfn04F34Arry = (GB28_DATA_AFN04_F34_ARRAY*)&dtuUp.pAfn04F34->_byArrayStartAddr;
					dtuDwn.pAfn0AF34dwn = (GB28_DATA_AFN0A_F34_DWN*)Data( &shBaseDwn );
					dtuDwnArry.pSeq1 = (GB28_DATA_SEQ_1*)&dtuDwn.pAfn0AF34dwn->_byArryStartAddr;
					for ( wInd=0; (wInd<dtuDwn.pAfn0AF34dwn->byQuryNum)&&(wInd<MAX_DWONPORT_NUM); ++wInd )
					{
						if ( sys_GetDwnPortCfg( dtuDwnArry.pSeq1[wInd].bySeq, &CfgUnion.PortSetCfg ) )
						{
							dtuUpArry.pAfn04F34Arry[dtuUp.pAfn04F34->byNum].byPortNo=dtuDwnArry.pSeq1[wInd].bySeq;
							dtuUpArry.pAfn04F34Arry[dtuUp.pAfn04F34->byNum].byPortContrl=CfgUnion.PortSetCfg.byPortContrl;
							dtuUpArry.pAfn04F34Arry[dtuUp.pAfn04F34->byNum].dwPortRate=CfgUnion.PortSetCfg.dwPortRate;
						}
						++dtuUp.pAfn04F34->byNum;
					}
					break;

				case FT_F35:
					dtuUp.pAfn04F35 = (GB28_DATA_AFN04_F35*)Data( &shBaseUp );  				
					if(!sys_VIPUsrRead( uValue.wArry )){
                       	break;
					}
                    dtuUp.pAfn04F35->byVipNum=(BYTE)uValue.wArry[0];
					dtuUpArry.pAfn04F35Arry = (GB28_DATA_AFN04_F35_ARRAY*)&dtuUp.pAfn04F35->_byArrayStartAddr;
					for ( wInd=0; wInd<(dtuUp.pAfn04F35->byVipNum); ++wInd )
					{
						dtuUpArry.pAfn04F35Arry->wVipMpNo = (WORD)uValue.wArry[wInd+1];
						++dtuUpArry.pAfn04F35Arry;
					}
					break;

				case FT_F36:
					dtuUp.pAfn04F36 = (GB28_DATA_AFN04_F36*)Data( &shBaseUp );
					if ( !sys_SysParaReadEx( BIT0 ,uValue.dwArry ) )
					{
						break;
					}
					dtuUp.pAfn04F36->dwFlowLmt = uValue.dwArry[0];
					break;
				case FT_F37://终端级联通信参数
					dtuUp.pAfn04F37 = (GB28_DATA_AFN04_F37*)Data(&shBaseUp);
					sys_GDWJLCfgRead( BIT7, uValue.dwArry );
					dtuUp.pAfn04F37->byJLNum = (BYTE)min( uValue.dwArry[0], JL_MAX_NUM);
					sys_GDWJLCfgRead( 0x7F, uValue.dwArry );
					dtuUp.pAfn04F37->byPortNo = (BYTE)uValue.dwArry[0];	
					dtuUp.pAfn04F37->byCtrlFlag = (BYTE)uValue.dwArry[1];	
					dtuUp.pAfn04F37->byReportTmLmt = (BYTE)uValue.dwArry[2];
					dtuUp.pAfn04F37->byByteTmLmt = (BYTE)uValue.dwArry[3];
					dtuUp.pAfn04F37->byReCnt = (BYTE)uValue.dwArry[4];	
					dtuUp.pAfn04F37->byCyc = (BYTE)uValue.dwArry[5];
					if (uValue.dwArry[6]==0x5A)
					{//从级联
						dtuUp.pAfn04F37->byJLNum |= BIT7;
					}
					dtuUpArry.pAfn04F37Arry = (GB28_DATA_AFN04_F37_ARRAY*)&dtuUp.pAfn04F37->_byArryStartAddr;
					for ( wInd=0; wInd<(DWORD)(dtuUp.pAfn04F37->byJLNum&0x0F); ++wInd )
					{
						sys_GDWJLCfgRead( 1<<(wInd+12), uValue.dwArry );
						dtuUpArry.pAfn04F37Arry->wSAddr = (WORD)uValue.dwArry[0];
						sys_GDWJLCfgRead( 1<<(wInd+8), uValue.dwArry );
						dtuUpArry.pAfn04F37Arry->wAreaCode = (WORD)uValue.dwArry[0];
						++dtuUpArry.pAfn04F37Arry;
					}
					break;
				case FT_F38:
				case FT_F39:
					dtuUp.pAfn04F38 = (GB28_DATA_AFN04_F38*)Data(&shBaseUp);
					dtuDwn.pAfn0AF38dwn = (GB28_DATA_AFN0A_F38_DWN*)Data( &shBaseDwn );
					GB28A04F3839Trans( dtuUp.pAfn04F38, dtuDwn.pAfn0AF38dwn, (BYTE)FnArray[FnI], TD21 );
					break;
#if(GB2008_DEFINE_EX == BEI_JING_EX)
				case FT_F32:
					dtuUp.pAfn04F32 = (GB28_DATA_AFN04_F32*)Data(&shBaseUp);
					pMP = pGetMP (p->pnArray[FnI]);
					GB28_DT12ToDWW (&dtuUp.pAfn04F32->SubNodAddr,&pMP->Cfg.Met.dwAddr,&pMP->Cfg.Met.wAddrEx,TD21);
					dtuUp.pAfn04F32->RelayDeep = pMP->Cfg.Met.tMeterWork.byRelayDeep;
					dtuUpArry.pAfn04F32ARRY = (GB28_DATA_AFN04_F32_ARRAY*)&dtuUp.pAfn04F32->_byAddr;					
					for (wInd=0;wInd<dtuUp.pAfn04F32->RelayDeep;wInd++)
					{
						pMP_B = pGetMP ((WORD)(pMP->Cfg.Met.tMeterWork.byRelayAddr[0][wInd]-1));						
						GB28_DT12ToDWW (&dtuUpArry.pAfn04F32ARRY->byRelayAddr,&pMP_B->Cfg.Met.dwAddr,&pMP_B->Cfg.Met.wAddrEx,TD21);
						++dtuUpArry.pAfn04F32ARRY;
					}
					break;
				case FT_F90:
					dtuUp.pAfn04F90 = (GB28_DATA_AFN04_F90*)Data(&shBaseUp);
					uValue.dwArry[0] = GetMPNum(MDW(MPT_SERIAL,1,1,0));
					GB28_DT08ToDW(&dtuUp.pAfn04F90->byMeterNum_Seril_2,uValue.dwArry,TD21,1);
					uValue.dwArry[0] = GetMPNum(MDW(MPT_SERIAL,2,1,0));
					GB28_DT08ToDW(&dtuUp.pAfn04F90->byMeterNum_Seril_3,uValue.dwArry,TD21,1);
					uValue.dwArry[0] = GetMPNum(MDW(MPT_SERIAL,PORT_ZB,1,0));
					GB28_DT08ToDW(&dtuUp.pAfn04F90->byMeterNum_Seril_31,uValue.dwArry,TD21,1);
					uValue.dwArry[0] = 0;
					GB28_DT11ToDW(&dtuUp.pAfn04F90->byBack1,uValue.dwArry,TD21,1);
				    GB28_DT08ToDW(&dtuUp.pAfn04F90->byBack2,uValue.dwArry,TD21,1);
					break;
#endif
#if(MFK_EK || MFK_PK)
				case FT_F41:
					//组上行报文
					dtuUp.pAfn04F41 = (GB28_DATA_AFN04_F41*)Data( &shBaseUp );
					if ( !GB28A04F41Trans( dtuUp.pAfn04F41, p->pnArray[pnI], &uFlag.dwFlag, uValue.lArry, TD21 ) )
					{
						dtuUp.pAfn04F41->byFlag = 0;
						break;
					}
					break;
				case FT_F42:
					//组上行报文
					dtuUp.pAfn04F42 = (GB28_DATA_AFN04_F42*)Data( &shBaseUp );
					uFlag.wFlag = 0x0F;//BIT0~BIT3
					if ( grp_PKFRParaRead( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
					{
						GB28_DT02ToLong( &dtuUp.pAfn04F42->dtValue, (long*)&uValue.dwArry[0], TD21, M_1 );//1W
						GB28_DT19ToDW( &dtuUp.pAfn04F42->dtStartTime, &uValue.dwArry[1], TD21 );
						dtuUp.pAfn04F42->byConTime = (BYTE)(uValue.dwArry[2]/30); //分
						dtuUp.pAfn04F42->byWeekDayFlag = (BYTE)uValue.dwArry[3];
					}
					break;
				case FT_F43:
					//组上行报文
					dtuUp.pAfn04F43 = (GB28_DATA_AFN04_F43*)Data( &shBaseUp );
					if ( grp_ParaRead( p->pnArray[pnI], BIT0, uValue.dwArry ) ) 
					{
						if ( uValue.dwArry[0] <= 60 ) 
							dtuUp.pAfn04F43->byHCTime = (BYTE)uValue.dwArry[0];
					}
					break;
				case FT_F44:
					//组上行报文
					dtuUp.pAfn04F44 = (GB28_DATA_AFN04_F44*)Data( &shBaseUp );
					uFlag.wFlag = BIT0|BIT1|BIT2;
					if ( grp_PKBTParaRead( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
					{
						GB28_DT20ToDW( &dtuUp.pAfn04F44->dtBTStartTime, &uValue.dwArry[0], TD21 );
						GB28_DT20ToDW( &dtuUp.pAfn04F44->dtBTEndTime, &uValue.dwArry[1], TD21 );
						GB28_DT02ToLong( &dtuUp.pAfn04F44->dtBTValue, (long*)&uValue.dwArry[2], TD21, M_1 );//1w
					}
					break;
				case FT_F45:
					//组上行报文
					dtuUp.pAfn04F45 = (GB28_DATA_AFN04_F45*)Data( &shBaseUp );
					if ( grp_ParaRead( p->pnArray[pnI], BIT5, uValue.dwArry) )
					{
						dtuUp.pAfn04F45->byLCFlag = (BYTE)uValue.dwArry[0];
					}
					break;
				case FT_F46:
					//组上行报文
					dtuUp.pAfn04F46 = (GB28_DATA_AFN04_F46*)Data( &shBaseUp );
					if ( grp_ParaRead( p->pnArray[pnI], BIT7, uValue.dwArry) )
					{
						GB28_DT03ToLong( &dtuUp.pAfn04F46->dtValue,	(long*)&uValue.dwArry[0], DU_KWH_LI, TD21, M_1 );//0.001kwh//1kWh
					}
					break;
				case FT_F47:
					//组上行报文
					dtuUp.pAfn04F47 = (GB28_DATA_AFN04_F47*)Data( &shBaseUp );
					uFlag.wFlag = 0x1F; //BIT0~BIT4
					if ( !grp_BEKParaRead( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
					{
						break;
					}
					dtuUp.pAfn04F47->dwNoteNo = DWX86(uValue.dwArry[0]);
					dtuUp.pAfn04F47->byFreshFlag = (BYTE)uValue.dwArry[1];
					if ( DU_ERR == GB28_DT03ToLong( &dtuUp.pAfn04F47->dtBuyValue,
													(long*)&uValue.dwArry[2], DU_KWH_LI, TD21, M_1 ) )//0.001kwh//1kWh
					{
						memset( dtuUp.pAfn04F47, GB28_NO_DATA, sizeof(GB28_DATA_AFN04_F47) );
						break;
					}
					if ( DU_ERR == GB28_DT03ToLong( &dtuUp.pAfn04F47->dtWarnLmt,
													(long*)&uValue.dwArry[3], DU_KWH_LI, TD21, M_1 ) )//0.001kwh//1kWh
					{
						memset( dtuUp.pAfn04F47, GB28_NO_DATA, sizeof(GB28_DATA_AFN04_F47) );
						break;
					}
					if ( DU_ERR == GB28_DT03ToLong( &dtuUp.pAfn04F47->dtCutLmt,
													(long*)&uValue.dwArry[4], DU_KWH_LI, TD21, M_1 ) )//0.001kwh//1kWh
					{
						memset( dtuUp.pAfn04F47, GB28_NO_DATA, sizeof(GB28_DATA_AFN04_F47) );
						break;
					}
					break;
				case FT_F48:
					//组上行报文
					dtuUp.pAfn04F48 = (GB28_DATA_AFN04_F48*)Data( &shBaseUp );
					if ( grp_ParaRead( p->pnArray[pnI], BIT6, uValue.dwArry ) )
					{
						dtuUp.pAfn04F48->byDKLCFlag = (BYTE)uValue.dwArry[0];
					}
					break;
				case FT_F49:
					//组上行报文
			/*		dtuUp.pAfn04F49 = (GB28_DATA_AFN04_F49*)Data( &shBaseUp );
					uFlag.dwFlag = 1 << (p->pnArray[pnI]+5); //轮次和位标志之间转换,见sys_FKParaRead()说明
					if( sys_FKParaRead( uFlag.dwFlag, uValue.dwArry ) )
					{
						dtuUp.pAfn04F49->byGKWarnTime = (BYTE)uValue.dwArry[0];
					}*/
					break;
#endif//#if(MFK_EK || MFK_PK)
				case FT_F57:
					//组上行报文
					dtuUp.pAfn04F57 = (GB28_DATA_AFN04_F57*)Data( &shBaseUp );
					if( sys_CfgReadEx( BIT24, uValue.dwArry ) )
					{
						dtuUp.pAfn04F57->byVoiceWarn[0] = LLBYTE(uValue.dwArry[0]);
						dtuUp.pAfn04F57->byVoiceWarn[1] = LHBYTE(uValue.dwArry[0]);
						dtuUp.pAfn04F57->byVoiceWarn[2] = HLBYTE(uValue.dwArry[0]);
					}
					break;
				case FT_F58:
					//组上行报文
				/*	dtuUp.pAfn04F58 = (GB28_DATA_AFN04_F58*)Data( &shBaseUp );
					if( sys_FKParaRead( BIT5, uValue.dwArry ) )
					{
						dtuUp.pAfn04F58->byNoComTime = (BYTE)uValue.dwArry[0];
					}
					break;*/
				case FT_F59:
					//组上行报文
					dtuUp.pAfn04F59 = (GB28_DATA_AFN04_F59*)Data( &shBaseUp );
					uFlag.wFlag = BIT9|BIT10|BIT11|BIT12;
					if ( !sys_AlmCfgRead( uFlag.wFlag, uValue.wArry ) ) 
					{
						break;
					}
					GB28_DT22ToW( &dtuUp.pAfn04F59->dtCCLmt, &uValue.wArry[0], TD21, M_100 );//0.001
					GB28_DT22ToW( &dtuUp.pAfn04F59->dtFZLmt, &uValue.wArry[1], TD21, M_100 );//0.001
					dtuUp.pAfn04F59->byTZLmt = (BYTE)(uValue.wArry[2]/15);
					dtuUp.pAfn04F59->wXSLmt = uValue.wArry[3];
					break;
				case FT_F60:
					//组上行报文
					dtuUp.pAfn04F60 = (GB28_DATA_AFN04_F60*)Data( &shBaseUp );
					uFlag.dwFlag = 0x3FFFFF; //BITO~BIT21
					if ( !sys_HarmonyMaxRead( uFlag.dwFlag, uValue.dwArry ) ) 
					{
						break;
					}
					GB28_DT05ToLong( &dtuUp.pAfn04F60->dtDYUpLmtTotl, &uValue.lArry[0], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F60->dtDYUpLmtOdd, &uValue.lArry[1], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F60->dtDYUpLmtEven, &uValue.lArry[2], TD21, M_10 );//0.01%
					GB28_DT06ToLong( &dtuUp.pAfn04F60->dtDLUpLmtTotl, &uValue.lArry[3], TD21, M_10 );//0.001A
					for ( wInd=0; wInd<9; ++wInd )
					{
						GB28_DT06ToLong( &dtuUp.pAfn04F60->dtDLUpLmtEven[wInd], &uValue.lArry[wInd*2+4], TD21, M_10 );//0.001A
						GB28_DT06ToLong( &dtuUp.pAfn04F60->dtDLUpLmtOdd[wInd], &uValue.lArry[wInd*2+5], TD21, M_10 );//0.001A
					}
					uFlag.dwFlag = 0x3FFFF;
					if ( !sys_HarmonyMaxReadEx( uFlag.dwFlag, uValue.dwArry ) )
					{
						break;
					}
					for( wInd=0; wInd<9; ++wInd )
					{
						GB28_DT05ToLong( &dtuUp.pAfn04F60->dtDYUpLmtEvenArry[wInd], (long*)&uValue.dwArry[wInd*2], TD21, M_10 );//0.01%
						GB28_DT05ToLong( &dtuUp.pAfn04F60->dtDYUpLmtOddArry[wInd], (long*)&uValue.dwArry[wInd*2+1],TD21, M_10 );//0.01%
					}
					break;
				case FT_F61:
					//组上行报文
					dtuUp.pAfn04F61 = (GB28_DATA_AFN04_F61*)Data( &shBaseUp );
					if ( !sys_SysParaRead( BIT11, uValue.wArry ) )
					{
						break; 
					}
					dtuUp.pAfn04F61->bySimFlag = (BYTE)uValue.wArry[0];
					break;
//				case FT_F64:
//					break;
				case FT_F65:
					//组上行报文
					dtuUp.pAfn04F65 = (GB28_DATA_AFN04_F65*)Data( &shBaseUp );
					uValue.byArry[0] = FKTK_CLASS1;
					if ( !task_ReadCfg( (BYTE)p->pnArray[pnI], &uValue.byArry[0], &CfgUnion.FkTk ) )
					{
						dtuUp.pAfn04F65->byDUIDCnt = 0;
						break;
					}
					GB28A04F65ToFKTaskCfg( dtuUp.pAfn04F65, &CfgUnion.FkTk, TD21 );
					break;
				case FT_F66:
					//组上行报文
					dtuUp.pAfn04F66 = (GB28_DATA_AFN04_F66*)Data( &shBaseUp );
					uValue.byArry[0] = FKTK_CLASS2;
					if ( !task_ReadCfg( (BYTE)p->pnArray[pnI], &uValue.byArry[0], &CfgUnion.FkTk ) )
					{
						dtuUp.pAfn04F66->byDUIDCnt = 0;
						break;
					}
					GB28A04F65ToFKTaskCfg( dtuUp.pAfn04F66, &CfgUnion.FkTk, TD21 );
					break;
				case FT_F67:
					//组上行报文
					dtuUp.pAfn04F67 = (GB28_DATA_AFN04_F67*)Data( &shBaseUp );
					if ( !task_ReadStatus( (BYTE)p->pnArray[pnI], FKTK_CLASS1, &uValue.byArry[0] ) )
					{
						break;
					}
					if( uValue.byArry[0]==1 )
						dtuUp.pAfn04F67->byTaskFlag = 0x55;
					else if (uValue.byArry[0]==0)
						dtuUp.pAfn04F67->byTaskFlag = 0xAA;
					break;
				case FT_F68:
					//组上行报文
					dtuUp.pAfn04F68 = (GB28_DATA_AFN04_F68*)Data( &shBaseUp );
					if ( !task_ReadStatus( (BYTE)p->pnArray[pnI], FKTK_CLASS2, &uValue.byArry[0] ) )
					{
						break;
					}
					if( uValue.byArry[0]==1 )
						dtuUp.pAfn04F68->byTaskFlag = 0x55;
					else if (uValue.byArry[0]==0)
						dtuUp.pAfn04F68->byTaskFlag = 0xAA;
					break;
//				case FT_F69:
//					break;
//				case FT_F70:
//					break;
//				case FT_F71:
//					break;
//				case FT_F72:
//					break;
#if(MAX_CAP_NUM)
				case FT_F73:
					//组上行报文
					dtuUp.pAfn04F73 = (GB28_DATA_AFN04_F73*)Data( &shBaseUp );
					uFlag.dwFlag = 0x7FFFFFF;//BIT0-BIT26
// 					if ( !mp_CfgCapRead( p->pnArray[pnI], 0,uFlag.dwFlag, uValue.dwArry ) ) 
// 					{
// 						break;
// 					}
					for ( wInd=0; wInd<9; ++wInd )
					{
						dtuUp.pAfn04F73->arrayParam[wInd].byParamFlag = (BYTE)(uValue.dwArry[wInd*3]<<6);
						dtuUp.pAfn04F73->arrayParam[wInd].byParamFlag |= (BYTE)(uValue.dwArry[wInd*3+1]&0x07);
						GB28_DT02ToLong( &dtuUp.pAfn04F73->arrayParam[wInd].dtCap, 
											(long*)&uValue.dwArry[wInd*3+2], TD21, M_1 );//1w
					}
#					if (AFN04_F73_ARRY_SIZE>9)
					uFlag.dwFlag = 0x1FFFFF;//BIT0-BIT20
// 					if ( !mp_CfgCapRead( p->pnArray[pnI], 1,uFlag.dwFlag, uValue.dwArry ) ) 
// 					{
// 						break;
// 					}
					for(wInd=9;wInd<AFN04_F73_ARRY_SIZE;++wInd)
					{
						dtuUp.pAfn04F73->arrayParam[wInd].byParamFlag = (BYTE)(uValue.dwArry[(wInd-9)*3]<<6);
						dtuUp.pAfn04F73->arrayParam[wInd].byParamFlag |= (BYTE)(uValue.dwArry[(wInd-9)*3+1]&0x07);
						GB28_DT02ToLong( &dtuUp.pAfn04F73->arrayParam[wInd].dtCap, 
											(long*)&uValue.dwArry[(wInd-9)*3+2], TD21, M_1 );//1w
					}
#					endif
					break;
				case FT_F74:
					//组上行报文
					dtuUp.pAfn04F74 = (GB28_DATA_AFN04_F74*)Data( &shBaseUp );
					uFlag.dwFlag = BIT1|BIT2|BIT3|BIT4|BIT5;
					if ( !mp_CfgCapParaRead( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) )
					{
						break;
					}
					GB28_DT05ToLong( &dtuUp.pAfn04F74->dtFactor, (long*)&uValue.dwArry[0], TD21, M_10 ); //0.01%
					GB28_DT23ToDW( &dtuUp.pAfn04F74->dtEnterLmt, &uValue.dwArry[1], TD21, M_1 );
					GB28_DT23ToDW( &dtuUp.pAfn04F74->dtCutLmt, &uValue.dwArry[2], TD21, M_1 );
					dtuUp.pAfn04F74->byDelayTime = (BYTE)uValue.dwArry[3];
					dtuUp.pAfn04F74->byActIntvl = (BYTE)uValue.dwArry[4];
					break;
				case FT_F75:
					//组上行报文
					dtuUp.pAfn04F75 = (GB28_DATA_AFN04_F75*)Data( &shBaseUp );
					uFlag.dwFlag = 0x3FC0; //BIT6~BIT13;
					if ( !mp_CfgCapParaRead( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) )
					{
						break;
					}						
					GB28_DT07ToDW( &dtuUp.pAfn04F75->dtOverV, &uValue.dwArry[0], TD21, M_10 );//0.01v
					GB28_DT07ToDW( &dtuUp.pAfn04F75->dtOverVDif, &uValue.dwArry[1], TD21, M_10 );//0.01v
					GB28_DT07ToDW( &dtuUp.pAfn04F75->dtOweV, &uValue.dwArry[2], TD21, M_10 );//0.01v
					GB28_DT07ToDW( &dtuUp.pAfn04F75->dtOweVDif, &uValue.dwArry[3], TD21, M_10 );//0.01v
					GB28_DT05ToLong( &dtuUp.pAfn04F75->dtAUpLmt, (long*)&uValue.dwArry[4], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F75->dtALmtDif, (long*)&uValue.dwArry[5], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F75->dtVUpLmt, (long*)&uValue.dwArry[6], TD21, M_10 );//0.01%
					GB28_DT05ToLong( &dtuUp.pAfn04F75->dtVLmtDif, (long*)&uValue.dwArry[7], TD21, M_10 );//0.01%
					break;
				case FT_F76:
					//组上行报文
					dtuUp.pAfn04F76 = (GB28_DATA_AFN04_F76*)Data( &shBaseUp );
					if ( !mp_CfgCapParaRead( p->pnArray[pnI], BIT0, uValue.dwArry ) )
					{
						break; 
					}
					dtuUp.pAfn04F76->byCtrlMode = (BYTE)uValue.dwArry[0];
					break;
//				case FT_F77:
//					break;
//				case FT_F78:
//					break;
//				case FT_F79:
//					break;
//				case FT_F80:
//					break;
#endif//#if(MAX_CAP_NUM)
				case FT_F81:
					//组上行报文
					dtuUp.pAfn04F81 = (GB28_DATA_AFN04_F81*)Data( &shBaseUp );
				    uFlag.wFlag = BIT4|BIT5;
					if ( !sys_AnalogRead( (BYTE)p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) ) 
					{
						break;
					}
					GB28_DT02ToLong( &dtuUp.pAfn04F81->wZLStart, (long*)&uValue.dwArry[0], TD21, M_1 );
					GB28_DT02ToLong( &dtuUp.pAfn04F81->wZLEnd, (long*)&uValue.dwArry[1], TD21, M_1 );
					break;
				case FT_F82:
					//组上行报文
					dtuUp.pAfn04F82 = (GB28_DATA_AFN04_F82*)Data( &shBaseUp );
					uFlag.wFlag = BIT1|BIT2;
					if ( !sys_AnalogRead( (BYTE)p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) ) 
					{
						break;
					}
					GB28_DT02ToLong( &dtuUp.pAfn04F82->dtSimUpLmt, (long*)&uValue.dwArry[0], TD21, M_1 );
					GB28_DT02ToLong( &dtuUp.pAfn04F82->dtSimLowLmt, (long*)&uValue.dwArry[1], TD21, M_1 );
					break;
				case FT_F83:
					//组上行报文
					dtuUp.pAfn04F83 = (GB28_DATA_AFN04_F83*)Data( &shBaseUp );
					if ( !sys_AnalogRead( (BYTE)p->pnArray[pnI], BIT3, uValue.dwArry ) ) 
					{
						break;
					}
					dtuUp.pAfn04F83->bySimDensity = (BYTE)uValue.dwArry[0];
					break;
#if(MUSER == MAR_SHAN_DONG)
				case FT_F88:
					dtuUp.pAfn04F88 = (GB28_DATA_AFN04_F88*)Data(&shBaseUp);
					if ( mp_MeterStrCfgRead( p->pnArray[pnI], 2, uValue.dwArry ) ) 
					{
						memcpy( dtuUp.pAfn04F88->byMeterAssNo, (BYTE*)uValue.dwArry, 15 );
					}
					break;
#endif
				case FT_F89:
					dtuUp.pAfn04F89 = (GB28_DATA_AFN04_F89*)Data(&shBaseUp);
					if(!sys_SysParaRead(BIT5|BIT6,uValue.wArry))
					{
						break;
					}
					//召唤地址信息时广播地址也应答
					p->byRxAddrType = 0;
					dtuUp.pAfn04F89->wAreaCode = uValue.wArry[0];
					dtuUp.pAfn04F89->wFKAddr   = uValue.wArry[1];
					break;
				case FT_F90:
					dtuUp.pAfn04F90 = (GB28_DATA_AFN04_F90*)Data(&shBaseUp);
					GetWILPara(&dtuUp.pAfn04F90->byChanel,&dtuUp.pAfn04F90->byW);
					break;
				case FT_F91:
					dtuUp.pAfn04F91 = (GB28_DATA_AFN04_F91*)Data(&shBaseUp);
					sys_CfgReadF91((BYTE *)&dtuUp.pAfn04F91->dtLong,(BYTE *)&dtuUp.pAfn04F91->dtLat);
					break;
#if(FUNC_POWERDWNCHK)//停电事件zdzh
				case FT_F97:
					dtuUp.pAfn04F97 = (GB28_DATA_AFN04_F97*)Data(&shBaseUp);
					wCnt = 0;
					if( sys_CfgReadEEx(BIT7|BIT8|BIT9|BIT10,uValue.dwArry) )
					{
						dtuUp.pAfn04F97->byFlagCJ = (BYTE)uValue.dwArry[0];
						dtuUp.pAfn04F97->byCJGap  = (BYTE)uValue.dwArry[1];
						dtuUp.pAfn04F97->byCJTmLmt= (BYTE)uValue.dwArry[2];
						dtuUp.pAfn04F97->wNum  = (WORD)uValue.dwArry[3];
						wCnt = (WORD)uValue.dwArry[3];
						if(dtuUp.pAfn04F97->wNum > 6)
						{
							dtuUp.pAfn04F97->wNum	= 6;
							wCnt					= 6;
						}
					}
					if( wCnt && ((dtuUp.pAfn04F97->byFlagCJ&BIT1)==0) )
					{
						sys_CfgReadEEx(BIT11,uValue.dwArry);
						dtuUpArry.pAfn04F97Arry = (GB28_DATA_AFN04_F97_ARRAY*)&dtuUp.pAfn04F97->byArrayAddres;
						for( wInd=0; wInd<wCnt; wInd++ )
						{
							dtuUpArry.pAfn04F97Arry[wInd].wMPNo = (WORD)uValue.dwArry[wInd+1]; //2014.10.23 改为n+1 后招测还是n
						}
					}
					break;
				case FT_F98:
					dtuUp.pAfn04F98 = (GB28_DATA_AFN04_F98*)Data(&shBaseUp);
					if( sys_CfgReadEEx(0x7F,uValue.dwArry) )
					{
						dtuUp.pAfn04F98->wTDTMMinGap = (WORD)uValue.dwArry[0];
						dtuUp.pAfn04F98->wTDTMMaxGap = (WORD)uValue.dwArry[1];
						dtuUp.pAfn04F98->wTMBELmt = (WORD)uValue.dwArry[2];
						dtuUp.pAfn04F98->wTmSecLmt = (WORD)uValue.dwArry[3];
						GB28_DT07ToDW( &dtuUp.pAfn04F98->dtVOffLmt, &uValue.dwArry[4], TD21, M_10);
						GB28_DT07ToDW( &dtuUp.pAfn04F98->dtVOnLmt, &uValue.dwArry[5], TD21, M_10);
						dtuUp.pAfn04F98->byUPFlag = (BYTE)uValue.dwArry[6];
					}
					break;		
#endif
				case FT_F150:
					dtuUp.pAfn04F150 = (GB28_DATA_AFN04_F150*)Data(&shBaseUp);
					memset(dtuUp.pAfn04F150->byChangeFlag,0,sizeof(dtuUp.pAfn04F150->byChangeFlag));
					memset(dtuUp.pAfn04F150->byValidFlag,0,sizeof(dtuUp.pAfn04F150->byValidFlag));
					for(wInd=MP_STARTNO;wInd<2048;wInd++)
					{
                        pMP = pGetMP(wInd);
                        if(pMP == NULLP)
							continue;
						if(pMP->byValid)
						{
							dtuUp.pAfn04F150->byValidFlag[wInd/8] |= 1<<(wInd%8); 
						    dtuUp.pAfn04F150->byChangeFlag[wInd/8] |= 0;   
						}
					}
					memcpy(dtuUp.pAfn04F150->byChangeFlag,gpSysData->MPChange,128);
					memset(&dtuUp.pAfn04F150->byChangeFlag[128],0,128);
					memset(gpSysData->MPChange,0,128);
					gdwLastAskF150Tm = indw(MREG_Y2KSECS);
					break;
				//	F84~F248 备用
/*#if(GB2008_DEFINE_EX==BEI_JING_EX)
				case FT_F89://无线通信参数
					dtuUp.pAfn04F89 = (GB28_DATA_AFN04_F89*)Data(&shBaseUp);
					dtuUp.pAfn04F89->byChanel = pRouterInfo->byChanelNo;
					dtuUp.pAfn04F89->byPower = 0;
					dtuUp.pAfn04F89->byBaud = 5;
					dtuUp.pAfn04F89->wNetFlag = 0;
					dtuUp.pAfn04F89->byRouterMode = 2;
					dtuUp.pAfn04F89->wReserve = 0;
					break;
#endif*/
					//曲线冻结密度设置 zhj 2014.8.14
#if FUNC_CURDENSITY
					case FT_F104://曲线冻结密度					
					{
					BYTE *pAfn0AF104=Data( &shBaseUp );
						
						pAfn0AF104[0]	= mp_GetFrzFnNum(p->pnArray[pnI]);
						for(wInd=0;(wInd<pAfn0AF104[0])&&(wInd<50);wInd++)
						{
							mp_GetNoFrzFn(p->pnArray[pnI],(BYTE)(wInd+1),&pAfn0AF104[1+wInd*2],&pAfn0AF104[2+wInd*2]);
						}
					}
					break;
#endif
					//电能表事件采集配置参数2014.6.26
#if FUNC_METEREVENT
					case FT_F105://电能表数据分级归类参数
					dtuUp.pAfn04F105 = (GB28_DATA_AFN04_F105*)Data( &shBaseUp );
					mp_GetMeterType(p->pnArray[pnI],&dtuUp.pAfn04F105->byDataType);
					break;	
					case FT_F106://电能表数据分级参数
					{
						BYTE *pAfn0AF106=Data( &shBaseUp );
						DWORD dwDI;
						pAfn0AF106[0]	= sys_CfgReadTypeDINum((BYTE)(p->pnArray[pnI]));
						for(wInd=0;(wInd<pAfn0AF106[0])&&(wInd<28);wInd++)
						{
							sys_CfgReadNoDI((BYTE)(p->pnArray[pnI]),(BYTE)(wInd+1),&dwDI,&pAfn0AF106[1+wInd*5+4]);
							pAfn0AF106[1+wInd*5+3]	= HHBYTE(dwDI);
							pAfn0AF106[1+wInd*5+2]	= HLBYTE(dwDI);
							pAfn0AF106[1+wInd*5+1]	= LHBYTE(dwDI);
							pAfn0AF106[1+wInd*5]	= LLBYTE(dwDI);
						}
					}
					break;
					case FT_F107://电能表数据分级周期参数
					dtuUp.pAfn04F107 = (GB28_DATA_AFN04_F107*)Data( &shBaseUp );
					sys_ReadEventCJPara((BYTE)(p->pnArray[pnI]),&dtuUp.pAfn04F107->byPeriod,&dtuUp.pAfn04F107->byUnit);					
					break;	
#endif
		#if(SETTIME_FROM_METER)
				case FT_F238://电表对终端对时开关
					dtuUp.pAfn04F238 = (GB28_DATA_AFN04_F238*)Data(&shBaseUp);
					dtuUp.pAfn04F238->dwCtrl	= GetSetTimeSwitch();
					break;
		#endif
#if(MUSER==MAR_ZHE_JIANG)
				case FT_F296:
					dtuUp.pAfn04F296 = (GB28_DATA_AFN04_F296*)Data( &shBaseUp );
					dtuDwn.pAfn0AF296dwn = (GB28_DATA_AFN0A_F296_DWN*)Data( &shBaseDwn );
					memset(dtuUp.pAfn04F296->bySTSetTime,0,sizeof(dtuUp.pAfn04F296->bySTSetTime));
					if((readTmRecordErrAfter(0))>=(dtuDwn.pAfn0AF296dwn->wErrSetTimeBF))//..终端本身
						dtuUp.pAfn04F296->bySTSetTime[0] |= 1<<0;
					for(wInd=MP_STARTNO;wInd<MAX_MP_NUM;wInd++)
					{
						TMP *pMP;
                        pMP = pGetMP(wInd);
                        if(pMP == NULLP)
							continue;
						if(pMP->byValid)
						{
							if(readTmRecordErrAfter(wInd)>dtuDwn.pAfn0AF296dwn->wErrSetTimeBF)
								dtuUp.pAfn04F296->bySTSetTime[wInd/8] |= 1<<(wInd%8);
						}
					}
					break;
				case FT_F297:
					dtuUp.pAfn04F297 = (GB28_DATA_AFN04_F297*)Data( &shBaseUp );
					if(sys_CfgReadJQDSEx(BIT0,uValue.dwArry))
					{
						DWORD dwTmp;
						dtuUp.pAfn04F297->bySetTimeEN = uValue.dwArry[0];
						dtuUp.pAfn04F297->bySetTimeCyc = uValue.dwArry[1];
						dwTmp =	uValue.dwArry[2];
						GB28_DT19ToDW(&dtuUp.pAfn04F297->dtSetTimeS,&dwTmp,TD21);
						dwTmp = uValue.dwArry[3];
						GB28_DT19ToDW(&dtuUp.pAfn04F297->dtSetTimeE,&dwTmp,TD21);
						dtuUp.pAfn04F297->byMin_Time = uValue.dwArry[4];
						dtuUp.pAfn04F297->bySetTimeNum = uValue.dwArry[5];
						dtuUp.pAfn04F297->byRTCTimeLmt = uValue.dwArry[6];
						dtuUp.pAfn04F297->byMax_TimeSD = uValue.dwArry[7];
					}
						break;
				case FT_F298:
					dtuUp.pAfn04F298 = (GB28_DATA_AFN04_F298*)Data( &shBaseUp );
					if(sys_CfgReadJQDSEx(BIT1,uValue.dwArry))
					{
						DWORD dwTmp;
						dtuUp.pAfn04F298->bySetTimeEN = uValue.dwArry[0];
						dtuUp.pAfn04F298->bySetTimeCyc = uValue.dwArry[1];
						dwTmp =	uValue.dwArry[2];
						GB28_DT19ToDW(&dtuUp.pAfn04F298->dtSetTimeS,&dwTmp,TD21);
						dwTmp = uValue.dwArry[3];
						GB28_DT19ToDW(&dtuUp.pAfn04F298->dtSetTimeE,&dwTmp,TD21);
						dtuUp.pAfn04F298->bySetTimeNum = uValue.dwArry[4];
						dtuUp.pAfn04F298->byRTCTimeLmt = uValue.dwArry[5];
					}
					break;
				case FT_F299:
					dtuUp.pAfn04F299 = (GB28_DATA_AFN04_F299*)Data( &shBaseUp );					
					break;
#endif
#if(MUSER == MAR_HU_BEI) //zhj 2014.5.24
				case FT_F801:
					dtuUp.pAfn04F801 = (GB28_DATA_AFN04_F801*)Data( &shBaseUp );
					if (!sys_CfgReadHuBeiEx(BIT0,&dtuUp.pAfn04F801->dwCBDate))
					{
						break;
					}
					if (!sys_CfgReadHuBeiEx(BIT1,&uValue.dwArry[0]))
					{
						break;
					}
					dtuUp.pAfn04F801->byCBPerdNum = (BYTE)uValue.dwArry[0];
					memset(&uValue,0,24*sizeof(DWORD));
					if (!sys_CfgReadHuBeiEx(BIT2,uValue.dwArry))
					{
						break;
					}
					unDTUp.pDT19 = (GB28_DATA_TYPE_19*)&dtuUp.pAfn04F801->_byArrayStartAddr;
					for( wInd=0; wInd<dtuUp.pAfn04F801->byCBPerdNum; ++wInd )
					{
						unDTUp.pDT19->byHour = LHBYTE(uValue.dwArry[wInd]);
						unDTUp.pDT19->byMin  = LLBYTE(uValue.dwArry[wInd]);
						unDTUp.pDT19 += 2;
					}
					memset(&uValue,0,24*sizeof(DWORD));
					if (!sys_CfgReadHuBeiEx(BIT3,uValue.dwArry))
					{
						break;
					}
					unDTUp.pDT19 = (GB28_DATA_TYPE_19*)&dtuUp.pAfn04F801->_byArrayStartAddr;
					unDTUp.pDT19 += 1;
					for( wInd=0; wInd<dtuUp.pAfn04F801->byCBPerdNum; ++wInd )
					{
						unDTUp.pDT19->byHour = LHBYTE(uValue.dwArry[wInd]) ;
						unDTUp.pDT19->byMin  = LLBYTE(uValue.dwArry[wInd]) ;
						unDTUp.pDT19 += 2;
					}
					break;					
#endif
				default:
					MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Trace( "未知Fn处理, DealAfn0A F%d", FnArray[FnI] );
					goto ENDWHILE;
				}//switch
				MoveNext( &shBaseUp, AT_AFN_0A, FnArray[FnI] );
				if ( !MoveNext( &shBaseDwn, AT_AFN_0A, FnArray[FnI] ) )
				{
					goto ENDWHILE;
				}
			}//for ( FnI=0; FnI<FnCnt; ++FnI )
		}//for ( pnI=0; pnI<pnCnt; ++pnI )
	} while ( HaveData( &shBaseDwn ) );
	
ENDWHILE:
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
}

#endif //#if(MD_GB2008==YES)
