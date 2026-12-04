///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN0C.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.24 wbw 山东广播地址要求应答
//	2014.5.06 zhj 修改AddTail函数满足安徽用户不发CON标志也必须应答的要求
//	2014.5.10 zhj 修改SetDataUnitID函数用于安徽补采数据上报（此函数修改以前未被引用）
//	2014.5.24 zhj 修改AddUnitID和GetDataUnitID中对湖北F801的特殊处理，避免新增加的0A-F801的Pn也被处理成FFFF
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008.h"
#include "GB2008Funs.h"
#include "ESAMFuns.h"
void PortTxClear(void);
extern void MoveNextAfn0AUp( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft );

FRAME_RESULT SmockRead( GB28_FULL_FRAME_AFN_BASE *pAfnBase, BYTE *Buf )
{
	CHECKPTR( pAfnBase, FR_ERR );

	pAfnBase->pFrame = (GB28_EXCEPT_TAIL*)Buf; 
	pAfnBase->pTail  = (GB28_TAIL*) (Buf + ((pAfnBase->pFrame->Head.wFmLen_1)>>2) + sizeof(GB28_HEAD) ); 
	if( pAfnBase->pFrame->Head.byStart_1 != GB28_START_FLAG )
	{
		return FR_NOT_START_FLAG;
	}
	if( pAfnBase->pFrame->Head.byStart_2 != GB28_START_FLAG )
	{
		return FR_NOT_START_FLAG;
	}
	if( pAfnBase->pFrame->Head.wFmLen_1 != pAfnBase->pFrame->Head.wFmLen_2 )
	{
		return FR_LEN_NOT_EQUAL;
	}
	if( pAfnBase->pTail->byEnd != GB28_END_FLAG )
	{
		return FR_NOT_END_FLAG;
	}
	return FR_OK;
}

BOOL _SmockWrite( GB28_FULL_FRAME_AFN_BASE *pAfnBaseUp, GB28_DATA_SHELL_BASE *pShBaseUp, FM_ORDER fo )
{
	TX_RESULT tr;
	BYTE byTmp;
	CHECKPTR( pAfnBaseUp, FALSE );
	CHECKPTR( pShBaseUp, FALSE );
	CHECKPTR( pAfnBaseUp->pTxCtrl, FALSE );
	pAfnBaseUp->pFrame = (GB28_EXCEPT_TAIL*)pAfnBaseUp->pTxCtrl->GBTx[pAfnBaseUp->pTxCtrl->byWIndex%GB28_BUF_NUM].Buf;
	while ((BYTE)(pAfnBaseUp->pTxCtrl->byWIndex-pAfnBaseUp->pTxCtrl->byRIndex+1) > GB28_BUF_NUM )
	{//需要等待，让出一个缓冲区即可
		PortTxClear();
		tr = CheckTxAckFM();//先清应答帧
		if ( tr == TR_SEND_NEW || tr == TR_CAN_SEND)
		{
			tr = CheckTxUpFM();//清主动上报帧
			if ( tr == TR_SEND_NEW || tr == TR_CAN_SEND)
			{
				break;
			}
		}
	}
	memset( pAfnBaseUp->pFrame, GB28_NO_DATA, GB28_BUF_SIZE*2 );
	switch( fo )
	{
	case FO_FIR://首帧清零
		memset( pAfnBaseUp->pFrame, 0, sizeof(GB28_EXCEPT_TAIL)-1 );
		pAfnBaseUp->pFrame->dataHead.bySEQ = FIR;
		break;
	case FO_MID://中间帧
		//复制首帧的帧头信息+第一个数据单元前2个字节的值，为了复制EC1,EC2
		memcpy( pAfnBaseUp->pTxCtrl->GBTx[pAfnBaseUp->pTxCtrl->byWIndex%GB28_BUF_NUM].Buf, 
			pAfnBaseUp->pTxCtrl->GBTx[(pAfnBaseUp->pTxCtrl->byWIndex-1)%GB28_BUF_NUM].Buf,
			sizeof(GB28_EXCEPT_TAIL)+1 );
		pAfnBaseUp->pFrame->dataHead.bySEQ &= ~(FIR|FIN);
		byTmp = pAfnBaseUp->pFrame->dataHead.bySEQ&0x0F;
        pAfnBaseUp->pFrame->dataHead.bySEQ &= 0xF0;
		pAfnBaseUp->pFrame->dataHead.bySEQ |= (byTmp+1)&0x0F;//2011.11.5 sj
/*
		//中间帧，直至前面的发送完毕后再组帧
		if ( pAfnBaseUp->pFrame->Ctrl.byCtrl&PRM ) 
		{//主动上报
			do 
			{
				PortTxClear();
				tr = CheckTxUpFM();
				if ( tr == TR_SEND_NEW || tr == TR_CAN_SEND)
				{
					break;
				}
			} while(1);
		}
		else
		{//应答帧
			do 
			{
				PortTxClear();
				tr = CheckTxAckFM();
				if ( tr == TR_SEND_NEW || tr == TR_CAN_SEND)
				{
					break;
				}
			} while(1);
		}
*/
		break;
		//末帧，在AddTail中置位SEQ FIN
	}
	pAfnBaseUp->pTail  = NULLP; 
	pAfnBaseUp->pFrame->Head.byStart_1 = GB28_START_FLAG;
	pAfnBaseUp->pFrame->Head.wFmLen_1 = 0;
	pAfnBaseUp->pFrame->Head.wFmLen_2 = 0;
	pAfnBaseUp->pFrame->Head.byStart_2 = GB28_START_FLAG;
	
	pShBaseUp->_pFullFrame = pAfnBaseUp;
	pShBaseUp->_pDataFirst = &pAfnBaseUp->pFrame->dataUnitID;
	pShBaseUp->_pCursor = pShBaseUp->_pDataFirst;
	pShBaseUp->_pDataEnd = NULLP; //在Add( ATE_TAIL )中赋值
	return TRUE;
}
//写指定AFN的帧, 根据下行帧确定上行帧的各个参数
WRITE_UP_RESULT SmockWriteAFNup( TGB28TxCtrl *pTxCtrl, GB28_FULL_FRAME_AFN_BASE *pAfnBaseUp, GB28_DATA_SHELL_BASE *pShBaseUp, 
					 AFN_TYPE at, GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	DWORD dwAreaCode, dwFKAddr;
//	if ( pAfnBaseDwn != NULLP 
//		&& ( pAfnBaseDwn->pFrame->Ctrl.byCtrl&CTRLCODE == CC_PRM1_NO_ANSWER //不用回答
//			|| pAfnBaseDwn->pFrame->Addr.wSAddr == 0xFFFF	//广播地址
//			) 
//		) 
//	{//不需要答复
//		return WR_NOT_NEED_ANSWER;
//	}
	pAfnBaseUp->pTxCtrl = pTxCtrl;
	if (!_SmockWrite( pAfnBaseUp, pShBaseUp, FO_FIR ) )
	{
		return WR_ERR;
	}
	pAfnBaseUp->pFrame->Ctrl.byCtrl = CTRL_DIR;
	if ( pAfnBaseDwn == NULLP ) 
	{//主动上报
		pAfnBaseUp->pFrame->Ctrl.byCtrl |= PRM;
	}
	else
	{
		switch( pAfnBaseDwn->pFrame->Ctrl.byCtrl&CTRLCODE )
		{//功能码
		case CC_PRM1_RESET://复位命令, 应答认可
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_AFFIRM;
			break;
		case CC_PRM1_LINK://链路状态, 返回链路状态
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_LINK;
			break; 
		case CC_PRM1_CLASS1://1类数据
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_AFFIRM;
			break;
		case CC_PRM1_CLASS2://2类数据
			//缺省按照有数据，如果没有数据，在AddEC中修改
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_USR_DATA;
			break; 
		}
	}

	//地址域
	if ( pAfnBaseDwn == NULLP ) 
	{//主动上报
		sys_SysParaRead( BIT5, &dwAreaCode );
		pAfnBaseUp->pFrame->Addr.byMAddr = 0;
		pAfnBaseUp->pFrame->Addr.wAreaCode = WX86( (WORD)dwAreaCode );
	}
	else
	{
		pAfnBaseUp->pFrame->Addr = pAfnBaseDwn->pFrame->Addr;
	}
	sys_SysParaRead( BIT6, &dwFKAddr );
	pAfnBaseUp->pFrame->Addr.wSAddr = WX86( (WORD)dwFKAddr );
	pAfnBaseUp->pFrame->Addr.byMAddr &= ~BIT0; //单地址
	//AFN
	pAfnBaseUp->pFrame->dataHead.byAFN = at;

	//SEQ
	if ( pAfnBaseDwn == NULLP )
	{//主动上报
		pAfnBaseUp->pFrame->dataHead.bySEQ |= (pTxCtrl->byPFC&PSEQ);
		++pTxCtrl->byPFC;
	}
	else
	{
		pAfnBaseUp->pFrame->dataHead.bySEQ |= (pAfnBaseDwn->pFrame->dataHead.bySEQ&RSEQ);
	}
	
	return WR_OK;
}
//为了读,套上
BOOL SmockReadAFNdwn( GB28_FULL_FRAME_AFN_BASE *pAfnBase, GB28_DATA_SHELL_BASE *pShBase, AFN_TYPE at )
{
	CHECKPTR( pAfnBase, FALSE );
	CHECKPTR( pShBase, FALSE );
	pShBase->_pFullFrame = pAfnBase;
	pShBase->_pDataFirst = &pAfnBase->pFrame->dataUnitID;
	pShBase->_pCursor = pShBase->_pDataFirst;
	switch( at )
	{
	case AT_AFN_00:
	case AT_AFN_09:			//请求终端配置
	case AT_AFN_0A:			//查询参数
	case AT_AFN_0C:			//请求1 类数据（实时数据）
	case AT_AFN_0D:			//请求2 类数据（历史数据）
	case AT_AFN_0E:			//请求3 类数据（事件数据）

		if ( GetTpValid( pAfnBase ) )
		{
			pShBase->_pDataEnd = (void*)( (DWORD)pAfnBase->pTail - sizeof(GB28_DATA_Tp) );
		}
		else
		{
			pShBase->_pDataEnd = pAfnBase->pTail;
		}
		break;
	case AT_AFN_01:			//复位	
	case AT_AFN_04:			//设置参数
	case AT_AFN_05:			//控制设置	
	case AT_AFN_06:			//身份认证及密钥协商
	case AT_AFN_0F:			//文件传输
	case AT_AFN_10:			//数据转发
		if ( GetTpValid( pAfnBase ) )
		{
			pShBase->_pDataEnd = (void*)( (DWORD)pAfnBase->pTail - sizeof(GB28_DATA_PW) - sizeof(GB28_DATA_Tp) );
		}
		else
		{
			pShBase->_pDataEnd = (void*)( (DWORD)pAfnBase->pTail - sizeof(GB28_DATA_PW) );
		}
		break;
	case AT_AFN_02:			//链路接口检测
	case AT_AFN_03:			//中继站命令

	case AT_AFN_08:			//请求被级联终端主动上报

	case AT_AFN_0B:			//备用
	default:
		pShBase->_pDataEnd = pAfnBase->pTail;
	}
	return TRUE;
}
//为了写下行帧,套上
BOOL SmockWriteAFNdwn( TGB28TxCtrl *pTxCtrl, GB28_FULL_FRAME_AFN_BASE *pAfnBase, 
					  GB28_DATA_SHELL_BASE *pShBase, AFN_TYPE at )
{
	CHECKPTR( pTxCtrl, FALSE );
	CHECKPTR( pAfnBase, FALSE );
	CHECKPTR( pShBase, FALSE );
	pAfnBase->pTxCtrl = pTxCtrl;
	pAfnBase->pTxCtrl->byRIndex = pAfnBase->pTxCtrl->byWIndex = 0;
	return _SmockWrite( pAfnBase, pShBase, FO_FIR );
}

//获取帧长
DWORD GetFrameLength( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, 0 );
	if ( pAfnBase->pFrame->Head.wFmLen_1 != pAfnBase->pFrame->Head.wFmLen_2 )
	{
		return 0;
	}
	return (WX86(pAfnBase->pFrame->Head.wFmLen_1) >> 2);
}
//获取整帧总的字节数
DWORD GetFrameSize( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, 0 );
	return GetFrameLength( pAfnBase ) + sizeof(GB28_HEAD) + sizeof(GB28_TAIL);
}
//获取用于MAC计算的字节数
DWORD GetMacCalcLength( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
	GB28_DATA_PW *pw;
	CHECKPTR( pAfnBase, 0 );
	pw = PW( pAfnBase );
	CHECKPTR( pw, 0 );
	return ((DWORD)pw - (DWORD)&pAfnBase->pFrame->dataHead.byAFN);
}
//获取当前数据结构
void* Data( GB28_DATA_SHELL_BASE *pShBase )
{
	CHECKPTR( pShBase, NULLP );
	return pShBase->_pCursor;
}
//检查缓冲是否够用
BOOL GB28BufIsEnough( GB28_DATA_SHELL_BASE *pShBaseUp, DWORD dwFnSize )
{
	CHECKPTR( pShBaseUp, FALSE );
	return ( ((DWORD)pShBaseUp->_pCursor - (DWORD)pShBaseUp->_pFullFrame->pFrame) 
			+ dwFnSize + sizeof(GB28_DATA_UNIT_ID) + GB28_BUF_LACK_LMT
			< (GB28_BUF_SIZE)
			);
}
void AddUnitID2( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, GB28_DATA_SHELL_BASE *pShBaseUp, GB28_DATA_UNIT_ID *pUID, DWORD dwFnSize )
{
	CHECKPTR0( pShBaseUp );
	CHECKPTR0( pUID );
	if ( !GB28BufIsEnough( pShBaseUp, dwFnSize ) ) 
	{//缓冲区不足
		AddEC( pAfnBaseDwn, pShBaseUp );
		AddTp( pAfnBaseDwn, pShBaseUp );
		Add( pShBaseUp, ATE_TAIL, FT_NUL );
		//使用下一个缓冲区
		_SmockWrite( pShBaseUp->_pFullFrame, pShBaseUp, FO_MID );
		MoveFirst( pShBaseUp );
	}
	memcpy( Data( pShBaseUp ), pUID, sizeof(GB28_DATA_UNIT_ID) );
}
//添加数据标识，暂时不能成组加
void AddUnitID( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, WORD pn, DWORD dwFnSize )
{
GB28_DATA_UNIT_ID ID;

	CHECKPTR0( pShBaseUp );
	if ( !GB28BufIsEnough( pShBaseUp, dwFnSize ) ) 
	{//缓冲区不足
		AddEC( pAfnBaseDwn, pShBaseUp );
		AddTp( pAfnBaseDwn, pShBaseUp );
		Add( pShBaseUp, ATE_TAIL, FT_NUL );
		//使用下一个缓冲区
		_SmockWrite( pShBaseUp->_pFullFrame, pShBaseUp, FO_MID );
		MoveFirst( pShBaseUp );
	}
	ID = GetDataUnitID( ft, pn );	//zhj 2014.5.24
#if(MUSER == MAR_HU_BEI)
	if((ft == FT_F801) && ((pAfnBaseDwn->pFrame->dataHead.byAFN==AT_AFN_0C)||(pAfnBaseDwn->pFrame->dataHead.byAFN==AT_AFN_0D)))
	{
        ID.byDA1 = 0xFF;
        ID.byDA2 = 0xFF;
	}
#endif
	*(GB28_DATA_UNIT_ID*)Data( pShBaseUp ) = ID;
}
//获取AFN类型
AFN_TYPE GetAFNType( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, 0 );
	return (AFN_TYPE)pAfnBase->pFrame->dataHead.byAFN;
}
//根据数据单元标识获取Fn类型
Fn_TYPE GetFnType( GB28_DATA_UNIT_ID *pDataUnitID )
{
	BYTE byBITIndex=0;
	DWORD dwTmp;
	CHECKPTR( pDataUnitID, FT_NUL );
	for( ; byBITIndex<8; ++byBITIndex )
	{
		if( pDataUnitID->byDT1&(1<<byBITIndex) ) 
		{
			dwTmp = ( pDataUnitID->byDT2*8 + byBITIndex+1);
			return (Fn_TYPE)( dwTmp>=FT_MAX ? FT_NUL : dwTmp );
		}
	}
	return FT_NUL;
}
//设置单帧的数据单元
void SetDataUnitID(  GB28_DATA_UNIT_ID *pDUI, Fn_TYPE ft, WORD pn )
{
	CHECKPTR0( pDUI );
	if ( pn<=2048 )
	{
		pDUI->byDA1 = (pn==0 ? 0 : 1<<((pn-1)%8));
		pDUI->byDA2 = (pn==0 ? 0 : ((pn-1)/8+1));
	}
	if ( ft != FT_NUL && ft < FT_MAX )
	{
		pDUI->byDT1 = 1 << (((WORD)ft-1)%8);
		pDUI->byDT2 = (((WORD)ft-1)/8);
	}
}

//Tp是否有效
BOOL GetTpValid( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, FALSE );
	return (pAfnBase->pFrame->dataHead.bySEQ&TpV);
}
////Tp有效/无效
//void SetTpValid( GB28_FULL_FRAME_AFN_BASE *pAfnBase, BOOL bValid )
//{
//	CHECKPTR0( pAfnBase );
//	if ( bValid )
//	{
//		pAfnBase->pFrame->dataHead.bySEQ |= TpV;
//	}
//	else
//	{
//		pAfnBase->pFrame->dataHead.bySEQ &= ~TpV;
//	}
//}
//PW标识
GB28_DATA_PW* PW( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, NULLP );
	if ( pAfnBase->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
	{//上行无密码域
		return NULLP;
	}
	if ( GetTpValid( pAfnBase ) )
	{
		return (GB28_DATA_PW*)( (DWORD)pAfnBase->pTail - sizeof(GB28_DATA_PW) - sizeof(GB28_DATA_Tp) );
	}
	return (GB28_DATA_PW*)( (DWORD)pAfnBase->pTail - sizeof(GB28_DATA_PW) );
}
//Tp标识
GB28_DATA_Tp* Tp( GB28_FULL_FRAME_AFN_BASE *pAfnBase )
{
//	CHECKPTR( pAfnBase, NULLP );
	if ( GetTpValid( pAfnBase ) && pAfnBase->pTail != NULLP )
	{
		return (GB28_DATA_Tp*)( (DWORD)pAfnBase->pTail - sizeof(GB28_DATA_Tp) );
	}
	return NULLP;
}
//
GB28_DATA_UNIT_ID GetDataUnitID( Fn_TYPE ft, WORD pn )
{
	GB28_DATA_UNIT_ID dataUnitID={0};
	if ( pn<=2048 )
	{
		dataUnitID.byDA1 = pn==0 ? 0 : 1<<((pn-1)%8);
		dataUnitID.byDA2 = pn==0 ? 0 : ((pn-1)/8+1);
	}
//#if(MUSER == MAR_HU_BEI) //zhj 2014.5.24 不在此处处理
//	if(ft == FT_F801)
//	{
//        dataUnitID.byDA1 = 0xFF;
//        dataUnitID.byDA2 = 0xFF;
//	}
//#endif
	if ( ft != FT_NUL && ft < FT_MAX )
	{
		dataUnitID.byDT1 = 1 << (((WORD)ft-1)%8);
		dataUnitID.byDT2 = (((WORD)ft-1)/8);
	}
	return dataUnitID;
}
//获取当前pn的数组，返回数组pnArray实际包含pn的个数
DWORD GetCurpns( GB28_DATA_SHELL_BASE *pShBase, WORD pnArray[MAX_MP_NUM] )
{
	DWORD byI;
	DWORD dwTmp, byIndex=0;
	TMP *pMP;
	GB28_DATA_UNIT_ID *pDataUnitID = (GB28_DATA_UNIT_ID*)Data( pShBase );
	CHECKPTR( pShBase, 0 );
	if ( pDataUnitID == NULLP)
	{
		return 0;
	}	
	if ( pDataUnitID->byDA2==0 && pDataUnitID->byDA1==0 )
	{
		pnArray[byIndex++]	= 0;
		return 1;
	}
	if(pDataUnitID->byDA1 == 0xFF && pDataUnitID->byDA2==0)
	{
		for(dwTmp=MP_STARTNO;dwTmp<MAX_MP_NUM;dwTmp++)
		{
            pMP = pGetMP((WORD)(dwTmp));
			if(pMP == NULLP || pMP->byValid == 0)
				continue;
            pnArray[byIndex++] = (WORD)dwTmp;
		}
		return byIndex;
	}
#if(MUSER == MAR_HU_BEI)
	if ( pDataUnitID->byDA2==0xFF && pDataUnitID->byDA1==0xFF )
	{
		pnArray[byIndex++]	= 0xFFFF;//认为是全部测量点
		return 1;
	}
#endif
	for( byI=0; byI<8; ++byI )
	{
		if( pDataUnitID->byDA1&(1<<byI) ) 
		{
			dwTmp = ((pDataUnitID->byDA2-1)*8 + byI+1);
			if( dwTmp <= 0xFFFF ) //wbw 不忽略>255的测量点
			{//忽略超过255的测量点号
				pnArray[byIndex++] = (WORD)dwTmp;
			}
		}
	}
	return byIndex; //数组的实际个数
}
//获取当前Fn类型，返回数组FnArray实际包含pn的个数
DWORD GetCurFnTypes( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE *FnArray )
{
	DWORD dwTmp = 0;
	DWORD byIndex = 0, byBITIndex = 0;
	GB28_DATA_UNIT_ID *pDataUnitID = (GB28_DATA_UNIT_ID*)Data( pShBase );
	CHECKPTR( pShBase, 0 );
	if ( pDataUnitID == NULLP)
	{
		return 0;
	}		
	for( byBITIndex=0; byBITIndex<8; ++byBITIndex )
	{
		if( pDataUnitID->byDT1&(1<<byBITIndex) ) 
		{
			dwTmp = (pDataUnitID->byDT2*8 + byBITIndex+1);
			FnArray[byIndex++] = (Fn_TYPE)( dwTmp>=FT_MAX ? FT_NUL : dwTmp );
		}
	}
	return byIndex;
}
TD_TYPE AddDwn( GB28_DATA_SHELL_BASE *pShBase, AFN_TYPE at, Fn_TYPE ft  )
{
	CHECKPTR( pShBase, TT_UNKNW );
	switch( at )
	{
	default:
		break;
	case AT_AFN_0D:			//请求2 类数据（历史数据）
		return GetAfn0DTD( pShBase, ft );
	}
	//与上行相同
	Add( pShBase, at, ft );
	return TT_NONE;
}
//增加数据单元
void Add( GB28_DATA_SHELL_BASE *pShBase, AFN_TYPE at, Fn_TYPE ft  )
{
	WORD wDataLen;
	DWORD	i;
	BYTE *pBuf;
	CHECKPTR0( pShBase );
	switch( at )
	{
	case ATE_EC:	//增加AUX标记，所有数据都增加完毕
		memset( pShBase->_pCursor, 0, sizeof(GB28_DATA_EC) );
		pShBase->_pDataEnd = pShBase->_pCursor;
		break;
	case ATE_PW:
		memset( pShBase->_pCursor, 0, sizeof(GB28_DATA_PW) );
		pShBase->_pDataEnd = pShBase->_pCursor;
		break;
	case ATE_Tp:
		memset( pShBase->_pCursor, 0, sizeof(GB28_DATA_Tp) );
		pShBase->_pDataEnd = pShBase->_pCursor;
		break;
	case ATE_TAIL://增加帧尾、尾标志，并计算长度、校验和
		pBuf = &pShBase->_pFullFrame->pFrame->Ctrl.byCtrl;
		memset( pShBase->_pCursor, 0, sizeof(GB28_TAIL) );
		pShBase->_pFullFrame->pTail = (GB28_TAIL*)pShBase->_pCursor;
		wDataLen = (WORD)( (DWORD)pShBase->_pFullFrame->pTail-(DWORD)&pShBase->_pFullFrame->pFrame->Ctrl );
		pShBase->_pFullFrame->pFrame->Head.wFmLen_1 = wDataLen<<2 | CUR_RULE_FLAG;
		pShBase->_pFullFrame->pFrame->Head.wFmLen_2 = pShBase->_pFullFrame->pFrame->Head.wFmLen_1;
		//求累加和
		pShBase->_pFullFrame->pTail->byCS = 0;
		for( i=0; i<wDataLen; ++i )
		{
			pShBase->_pFullFrame->pTail->byCS += pBuf[i];
		}
		pShBase->_pFullFrame->pTail->byEnd = GB28_END_FLAG;
		wDataLen = (WORD)GetFrameSize(pShBase->_pFullFrame);
		if ( wDataLen >= GB28_BUF_SIZE*2 ) 
		{
			Trace( "严重问题：帧长大于 GB28_BUF_SIZE。[%d]\n", wDataLen );
			break;
		}
		//缓冲区可读
		pShBase->_pFullFrame->pTxCtrl->GBTx[pShBase->_pFullFrame->pTxCtrl->byWIndex%GB28_BUF_NUM].wLen
			= min( wDataLen, GB28_BUF_SIZE*2 );
		++pShBase->_pFullFrame->pTxCtrl->byWIndex;
		break;
	case ATE_UNIT_ID:
	case AT_AFN_00:
	case AT_AFN_01:			//复位	
	case AT_AFN_02:			//链路接口检测
	case AT_AFN_03:			//中继站命令
	case AT_AFN_04:			//设置参数
	case AT_AFN_05:			//控制设置	
	case AT_AFN_06:			//身份认证及密钥协商	07H~09H 备用
	case AT_AFN_08:			//请求被级联终端主动上报
	case AT_AFN_09:			//请求终端配置
	case AT_AFN_0A:			//查询参数
	case AT_AFN_0B:			//备用
	case AT_AFN_0C:			//请求1 类数据（实时数据）
	case AT_AFN_0D:			//请求2 类数据（历史数据）
	case AT_AFN_0E:			//请求3 类数据（事件数据）
	case AT_AFN_0F:			//文件传输
	case AT_AFN_10:			//数据转发
	default:
		break;
	}
}

//判断是否第一个数据结构，用于判断是否是组第一个数据标示
BOOL IsFirstFn(GB28_DATA_SHELL_BASE *pShBase)
{
	return (pShBase->_pCursor==pShBase->_pDataFirst)
		|| (DWORD)pShBase->_pCursor==((DWORD)pShBase->_pDataFirst+sizeof(GB28_DATA_UNIT_ID));
}

//移动到第一个数据结构
void MoveFirst( GB28_DATA_SHELL_BASE *pShBase )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = pShBase->_pDataFirst;
}
//是否有数据
BOOL HaveData( GB28_DATA_SHELL_BASE *pShBase )
{
	CHECKPTR( pShBase, FALSE );
	return (pShBase->_pCursor < pShBase->_pDataEnd);
}
//为了避免混乱，目前只支持 ATE_UNIT_ID 前移,用于特殊用途，其他参数无效
void MovePrev( GB28_DATA_SHELL_BASE *pShBase, AFN_TYPE at, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	switch( at )
	{
	case ATE_UNIT_ID:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					- sizeof(GB28_DATA_UNIT_ID) );
		break;
	default:
		break;
	}
}

//获取下一个数据结构
BOOL MoveNext( GB28_DATA_SHELL_BASE *pShBase,  AFN_TYPE at, Fn_TYPE ft  )
{
	CHECKPTR( pShBase, FALSE );
	switch( at )
	{
	case ATE_UNIT_ID:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					+ sizeof(GB28_DATA_UNIT_ID) );
		break;
	case ATE_EC:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					+ sizeof(GB28_DATA_EC) );
		break;
	case ATE_PW:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					+ sizeof(GB28_DATA_PW) );
		break;
	case ATE_Tp:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_Tp) );
		break;
	case AT_AFN_00:
#if(CUR_RULE == DLT698_BPG)
		MoveNextAfn00( pShBase, ft );
		break;
#endif
	case AT_AFN_01:			//复位	
	case AT_AFN_02:			//链路接口检测
		break;
	case AT_AFN_03:			//中继站命令
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn03up( pShBase, ft );
		}
		else
		{
			MoveNextAfn03dwn( pShBase, ft );
		}
		break;
	case AT_AFN_04:			//设置参数
		MoveNextAfn04( pShBase, ft );
		break;
	case AT_AFN_05:			//控制设置
		MoveNextAfn05( pShBase, ft );
		break;
	case AT_AFN_06:			//身份认证及密钥协商	07H~09H 备用
		MoveNextAfn06( pShBase, ft );
		break;
	case AT_AFN_08:	//请求被级联终端主动上报
		break;
	case AT_AFN_09:	//请求终端配置
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn09Up( pShBase, ft );
		}
		else
		{
			MoveNextAfn09Dwn( pShBase, ft );
		}
		//.MoveNextAfn09( pShBase, ft );
		break;
	case AT_AFN_0A:	//查询参数
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
		//.		MoveNextAfn04( pShBase, ft );
			MoveNextAfn0AUp( pShBase,ft);
		}
		else
		{
			MoveNextAfn0Adwn( pShBase, ft );
		}
		break;
	case AT_AFN_0B:			//备用
		MoveNextAfn0B( pShBase, ft );
		break;
	case AT_AFN_0C:			//请求1 类数据（实时数据）
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0Cup( pShBase, ft );
		}
		else
		{
			MoveNextAfn0Cdwn( pShBase, ft );
		}
		
		break;
	case AT_AFN_0D:			//请求2 类数据（历史数据）
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0Dup( pShBase, ft );
		}
		else
		{
			MoveNextAfn0Ddwn( pShBase, ft );
		}
		break;
	case AT_AFN_0E:			//请求3 类数据（事件数据）
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0Eup( pShBase, ft );
		}
		else
		{
			MoveNextAfn0Edwn( pShBase, ft );
		}
		break;
	case AT_AFN_0F:			//文件传输
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0Fup( pShBase, ft );
		}
		else
		{
			MoveNextAfn0Fdwn( pShBase, ft );
		}
		break;
	case AT_AFN_10:			//数据转发 11H~FFH 备用
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn10up( pShBase, ft );
		}
		else
		{
			MoveNextAfn10dwn( pShBase, ft );
		}
		break;
	default://正常不应该进入此处，直接到尾
		Trace( "未知类型处理 AFN_TYPE %d", at );
		if ( (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR) == 0 )
		{//下行
			pShBase->_pCursor = pShBase->_pDataEnd;
		}
		break;
	}
	if ( (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR) == 0 )
	{//下行
		return ( pShBase->_pCursor <= pShBase->_pDataEnd );
	}
	//上行不判断是否到尾,在AddUnitID()中判断空间是否足够
	return TRUE;
}
//////////////////////////////////////////////////////////////////////////
BYTE GetBit1Cnt( BYTE bySrc )
{
	BYTE byPerCnt = 0;
	BYTE byMask[8] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80 };
	DWORD byIndex = 0;
	for ( ;byIndex<8; ++byIndex )
	{
		if ( bySrc&byMask[byIndex] ) 
		{
			++byPerCnt;
		}
	}
	return byPerCnt;
}
//////////////////////////////////////////////////////////////////////////
//获取冻结密度
BYTE GetFreezeDen( GB28_Td_h *pTdh )
{
	CHECKPTR( pTdh, 0 );
	return pTdh->byDen;
}
///////////////////////////////////////////////////////////////
BYTE GetFreezePointCnt( BYTE byFreezeDen )
{
	switch( byFreezeDen )
	{
	case 1: //15分
		return 4;
	case 2: //30分
		return 2;
	case 3: //60分
		return 1;
	case 254: //5分
		return 12;
	case 255: //1分
		return 60;
	}
	return 0;
}
///////////////////////////////////////////////////////////////
BYTE GetFreezePointStep( BYTE byFreezeDen )
{
	switch( byFreezeDen )
	{
	case 1: //15分
		return 15;
	case 2: //30分
		return 30;
	case 3: //60分
		return 60;
	case 254: //5分
		return 5;
	case 255: //1分
		return 1;
	}
	return 0xFF;
}
///////////////////////////////////////////////////////////////
BYTE GetFreezePointNum( GB28_DATA_TYPE_15 *pType, BYTE byFreezeDen, BYTE byR, TTime *pETm )
{
	TTime tmStart;
	DWORD dwMinsEnd, dwMinsStart;
	long lCnt;
	CHECKPTR( pType, 0 );
	CHECKPTR( pETm, 0 );

	if ( !GB28_DT15ToTime( pType, &tmStart, TD12 ) )
	{
		return 0;
	}
	dwMinsEnd = Time2Min( pETm );
	dwMinsStart = Time2Min( &tmStart );
	if ( dwMinsStart > dwMinsEnd ) 
	{
		return 0;
	}
	lCnt = ((dwMinsEnd-dwMinsStart)/GetFreezePointStep(byFreezeDen));
	if ( (dwMinsEnd-dwMinsStart)%GetFreezePointStep(byFreezeDen) ) 
	{//有余数，加上最后一个有效点
		++lCnt;
	}
	return (BYTE)(lCnt/max(1,byR));
}
///////////////////////////////////////////////////////////////
//获取模拟量倍率
BYTE GetSimMulit( BYTE bySimNo )
{
	WORD wCnt;
	BYTE byInd, byProp;
	WORD wNo;

	for ( byInd=1; byInd<=(BYTE)wCnt; ++byInd )
	{
		if ( !sys_AnalogCfgRead( byInd, &wNo, &byProp ) )
		{
			continue;
		}
		if ( bySimNo == wNo ) 
		{//找到此模拟量属性
			if ( byProp < 3 ) 
			{//电压
				return 10;
			}
			else if ( byProp < 6 ) 
			{//电流
				return 1;
			}
			return 1;
		}
	}
	return 1;

}
///////////////////////////////////////////////////////////////
#define INVALID_DATA_METHOD //回否认
void AddEC( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, GB28_DATA_SHELL_BASE *pShBaseUp )
{
	DWORD dwValue[2]={0};
	GB28_DATA_EC *pEC;
//GB28_DATA_PW *pPW;
	CHECKPTR0( pShBaseUp );
	if ( pShBaseUp->_pCursor == pShBaseUp->_pDataFirst ) 
	{//召测的数据单元标识一个都没有处理
#ifdef INVALID_DATA_METHOD //回否认
		pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN = AT_AFN_00;
		AddUnitID( pAfnBaseDwn, pShBaseUp, FT_F2, 0, 0 );
//		AddUnitID2( pAfnBaseDwn, pShBaseUp, &pAfnBaseDwn->pFrame->dataUnitID, 0 );
		pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl &= ~CTRLCODE;
		pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl |= CC_PRM0_NO_DATA;
		MoveNext( pShBaseUp, ATE_UNIT_ID, FT_NUL );
#else//将Fn设为无效Fn，可直接使有的主站认为数据无效
		AddUnitID( pAfnBaseDwn, pShBaseUp, FT_NUL, 0, 0 );
		MoveNext( pShBaseUp, ATE_UNIT_ID, FT_NUL );
#endif
	}
	if ( pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN != AT_AFN_02 
		&& pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN != AT_AFN_03 ) 
	{//02 03 无EC
		if( GetEventNum( 1 ) && !sys_StatusIsOn(4) )
		{//发生重要事件且不允许主动上报
			pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl |= ACD;
			Add( pShBaseUp, ATE_EC, FT_NUL );
			pEC = (GB28_DATA_EC*)Data( pShBaseUp );
			pEC->byEC1 = GetEventEC( 1 );
			pEC->byEC2 = GetEventEC( 0 );
			MoveNext( pShBaseUp, ATE_EC, FT_NUL );
		}
	}
}
///////////////////////////////////////////////////////////////
void AddTp( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, GB28_DATA_SHELL_BASE *pShBaseUp )
{
	GB28_DATA_Tp *pTp;
	WORD wDelay; //允许发送传输延时时间
	TTime time;
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pFullFrame->pFrame->dataHead.bySEQ &= ~TpV;
	if ( pAfnBaseDwn == NULLP )
	{//主动上报,根据AFN04F1中判断是否增加Tp
		if ( sys_GDWSysParaRead( BIT1, &wDelay ) && wDelay != 0 
			&& (pShBaseUp->_pFullFrame->pFrame->dataHead.bySEQ&CON) ) 
		{//有延迟时间,且需要对方确认标志为1
			if ( GetTime( &time ) )
			{
				pShBaseUp->_pFullFrame->pFrame->dataHead.bySEQ |= TpV;
				Add( pShBaseUp, ATE_Tp, FT_NUL );
				pTp = (GB28_DATA_Tp*)Data( pShBaseUp );
				pTp->byAllowDelayTime = (BYTE)(wDelay/60);
				GB28_DT16ToTime( &pTp->dtSendTime, &time, TD21 );
				pTp->byPFC = pShBaseUp->_pFullFrame->pTxCtrl->byPFC-1;//在SmockWriteAFNup已经加1了
				MoveNext( pShBaseUp, ATE_Tp, FT_NUL );
			}
		}
	}
	else if ( GetTpValid(pAfnBaseDwn) ) 
	{//下行
		pShBaseUp->_pFullFrame->pFrame->dataHead.bySEQ |= TpV;
		Add( pShBaseUp, ATE_Tp, FT_NUL );
		pTp = (GB28_DATA_Tp*)Data( pShBaseUp );
		*pTp = *Tp( pAfnBaseDwn );
		MoveNext( pShBaseUp, ATE_Tp, FT_NUL );
	}
}
///////////////////////////////////////////////////////////////
void AddTail( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, GB28_DATA_SHELL_BASE *pShBaseUp )
{
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pFullFrame->pFrame->dataHead.bySEQ |= FIN;
/*
	if ( pAfnBaseDwn != NULLP 
		&& (
		//(pAfnBaseDwn->pFrame->Ctrl.byCtrl&CTRLCODE) == CC_PRM1_NO_ANSWER ||
		//不用回答
		 ( ((pAfnBaseDwn->pFrame->dataHead.bySEQ&CON)==0)&&AT_AFN_00==GetAFNType(pShBaseUp->_pFullFrame))||
		//CON为不确认且上行为AFN00确认帧
#if(MUSER==MAR_JIANG_SU)
		 FALSE//广播地址
		 //||((pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl & CC_PRM0_NO_DATA)==CC_PRM0_NO_DATA)
#elif((MUSER==MAR_SHAN_DONG))
		(pAfnBaseDwn->pFrame->Addr.wSAddr==0xFFFF&&(pAfnBaseDwn->pFrame->Addr.byMAddr&BIT0)&&pAfnBaseDwn->pFrame->Addr.wAreaCode!=0x9999)//广播地址
#else
		(pAfnBaseDwn->pFrame->Addr.wSAddr==0xFFFF&&(pAfnBaseDwn->pFrame->Addr.byMAddr&BIT0))//广播地址
#endif
			) 
		) 
	{//不需要答复
		return;
	}
*/
	if(pAfnBaseDwn != NULLP)
	{
		if(	//情形1：CON为不确认且上行为AFN00确认帧时直接返回
#if((MUSER==MAR_AN_HUI) || (MUSER==MAR_SI_CHUAN)) //zhj 2014.6.30
			FALSE
#else
			(((pAfnBaseDwn->pFrame->dataHead.bySEQ&CON)==0)&&AT_AFN_00==GetAFNType(pShBaseUp->_pFullFrame))//CON为不确认且上行为AFN00确认帧
#endif
			||
			//情形2：广播地址不用响应直接返回
#if(MUSER==MAR_JIANG_SU)
			FALSE//广播地址
#elif((MUSER==MAR_SHAN_DONG))
			(pAfnBaseDwn->pFrame->Addr.wSAddr==0xFFFF&&(pAfnBaseDwn->pFrame->Addr.byMAddr&BIT0)&&pAfnBaseDwn->pFrame->Addr.wAreaCode!=0x9999)//广播地址
#else
			(pAfnBaseDwn->pFrame->Addr.wSAddr==0xFFFF&&(pAfnBaseDwn->pFrame->Addr.byMAddr&BIT0))//广播地址
#endif
		  )
		{//不需要答复
			return;
		}
	}
	Add( pShBaseUp, ATE_TAIL, FT_NUL );
}
//////////////////////////////////////////////////////////////////////////
//整帧拷贝发送
void AddFrameSend( TGB28TxCtrl *pTxCtrl, BYTE *byData, WORD wlen )
{
	CHECKPTR0(pTxCtrl);
	memcpy(pTxCtrl->GBTx[pTxCtrl->byWIndex%GB28_BUF_NUM].Buf, byData, wlen);
	pTxCtrl->GBTx[pTxCtrl->byWIndex%GB28_BUF_NUM].wLen = wlen;
	++pTxCtrl->byWIndex;
}
#endif //#if(MD_GB2008==YES)
