#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2013Func.c
//	文件功能 :南网规约常用函数定义
//	作    者 :YBJ
//	创建时间 :2015.3.2
//	项目名称 :
//	操作系统 :Linux
//	备    注 :
//			  Func(Function)函数。
/*	历史记录 :
zd  2015年9月30日 初始函数内定义的变量，防止随机数的运用
zd  2015年9月30日 修改招测冻结数据时，默认密度的时间选择问题
*/
#endif///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#include <math.h>
#if(MD_CSG2015 == YES)
extern void PortTxClear(void );

FRAME_RESULT SmockRead(TCSG_FULL_FRAME_AFN_BASE *pAfnBase, BYTE *pBuf )
{
	CHECKPTR( pAfnBase, FR_ERR );
	pAfnBase->pFrame = (TCSG_EXCEPT_TAIL*)pBuf; 
	pAfnBase->pTail  = (TCSG_Tail*) (pBuf +sizeof(TCSG_Head)+pAfnBase->pFrame->Head.wFmLen_1); 
	if( pAfnBase->pFrame->Head.byStart_1 != CSG_START_FLAG )
	{
		return FR_NOT_START_FLAG;
	}
	if( pAfnBase->pFrame->Head.byStart_2 != CSG_START_FLAG )
	{
		return FR_NOT_START_FLAG;
	}
	if( pAfnBase->pFrame->Head.wFmLen_1 != pAfnBase->pFrame->Head.wFmLen_2 )
	{
		return FR_LEN_NOT_EQUAL;
	}
	if( pAfnBase->pTail->byFrameEnd != CSG_END_FLAG )
	{
		return FR_NOT_END_FLAG;
	}
	return FR_OK;
}

BOOL _SmockWrite( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseUp, TCSG_DATA_SHELL_BASE *pShBaseUp, FM_ORDER fo )
{
TX_RESULT tr;
BYTE byTmp;

	CHECKPTR( pAfnBaseUp, FALSE );
	CHECKPTR( pShBaseUp, FALSE );
	CHECKPTR( pAfnBaseUp->pTxCtrl, FALSE );
	pAfnBaseUp->pFrame = (TCSG_EXCEPT_TAIL*)pAfnBaseUp->pTxCtrl->GBTx[pAfnBaseUp->pTxCtrl->byWIndex%CSG_BUF_NUM].Buf;
	while ((BYTE)(pAfnBaseUp->pTxCtrl->byWIndex-pAfnBaseUp->pTxCtrl->byRIndex+1) >= CSG_BUF_NUM )
	{//需要等待，让出一个缓冲区即可
		PortTxClear();
		tr = csgCheckTxAckFM();//先清应答帧
		if ( (tr == TR_SEND_NEW) || (tr == TR_CAN_SEND))
		{
			tr = csgCheckTxUpFM();//清主动上报帧
			if ( (tr == TR_SEND_NEW) || (tr == TR_CAN_SEND))
			{
				break;
			}
		}
	}
	memset( pAfnBaseUp->pFrame, CSG_NO_DATA, CSG_BUF_SIZE*2 );
	switch( fo )
	{
	case FO_FIR://首帧清零
		memset( pAfnBaseUp->pFrame, 0, sizeof(TCSG_EXCEPT_TAIL)-1 );
		pAfnBaseUp->pFrame->dataHead.bySeq = FIR;
		break;
	case FO_MID://中间帧
		//复制首帧的帧头信息+第一个数据单元前2个字节的值，为了复制EC1,EC2
		memcpy( pAfnBaseUp->pTxCtrl->GBTx[pAfnBaseUp->pTxCtrl->byWIndex%CSG_BUF_NUM].Buf, 
			pAfnBaseUp->pTxCtrl->GBTx[(BYTE)(pAfnBaseUp->pTxCtrl->byWIndex-1)%CSG_BUF_NUM].Buf,
			sizeof(TCSG_EXCEPT_TAIL)-sizeof(BYTE));
		pAfnBaseUp->pFrame->dataHead.bySeq &= ~(FIR|FIN);
		pAfnBaseUp->pFrame->dataHead.bySeq &= ~CON;
		byTmp = pAfnBaseUp->pFrame->dataHead.bySeq&0x0F;
        pAfnBaseUp->pFrame->dataHead.bySeq &= 0xF0;
		pAfnBaseUp->pFrame->dataHead.bySeq |= (byTmp+1)&0x0F;//2011.11.5 sj
		break;
	}
	pAfnBaseUp->pTail		= NULL; 
	pAfnBaseUp->pFrame->Head.byStart_1	= CSG_START_FLAG;
	pAfnBaseUp->pFrame->Head.wFmLen_1	= 0;
	pAfnBaseUp->pFrame->Head.wFmLen_2	= 0;
	pAfnBaseUp->pFrame->Head.byStart_2	= CSG_START_FLAG;
	
	pShBaseUp->_pFullFrame	= pAfnBaseUp;
	pShBaseUp->_pDataFirst	= &pAfnBaseUp->pFrame->dataUnitID;
	pShBaseUp->_pCursor		= pShBaseUp->_pDataFirst;
	pShBaseUp->_pDataEnd	= NULL; //在Add( ATE_TAIL )中赋值
	return TRUE;
}

//写指定AFN的帧, 根据下行帧确定上行帧的各个参数
WRITE_UP_RESULT SmockWriteAFNup( TCSGTxCtrl *pTxCtrl, TCSG_FULL_FRAME_AFN_BASE *pAfnBaseUp, TCSG_DATA_SHELL_BASE *pShBaseUp, 
					 AFN_TYPE at, TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
DWORD dwAreaCode=0,dwFKAddr=0;

	pAfnBaseUp->pTxCtrl = pTxCtrl;
	if (!_SmockWrite( pAfnBaseUp, pShBaseUp, FO_FIR ) )
	{
		return WR_ERR;
	}
	pAfnBaseUp->pFrame->Ctrl.byCtrl = CTRL_DIR;
	if ( pAfnBaseDwn == NULL ) 
	{//主动上报时
		//控制域
		pAfnBaseUp->pFrame->Ctrl.byCtrl |= PRM;
		if ((AT_AFN_12 == at)
			||(AT_AFN_13 == at))
		{
			pAfnBaseUp->pFrame->Ctrl.byCtrl	|= CC_PRM1_CLASS2;	//功能码
		}
		else if(AT_AFN_02 == at)
			pAfnBaseUp->pFrame->Ctrl.byCtrl	|= CC_PRM1_LINK;	
		//地址域
		sys_SysParaRead( BIT5, &dwAreaCode );
		pAfnBaseUp->pFrame->Addr.byMAddr = 0;
		dwAreaCode = DWBin2Bcd(dwAreaCode);
		memcpy(pAfnBaseUp->pFrame->Addr.AreaCode,&dwAreaCode,3);
	}
	else
	{
		//控制域
		switch( pAfnBaseDwn->pFrame->Ctrl.byCtrl&CTRLCODE )
		{//功能码
		case CC_PRM1_RESET://复位命令, 应答认可
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_AFFIRM;
			break;
		case CC_PRM1_LINK://链路状态, 返回链路状态
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_LINK;
			break; 
		case CC_PRM1_CLASS1://1类数据
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_USR_DATA;
			break;
		case CC_PRM1_CLASS2://2类数据
			//缺省按照有数据，如果没有数据，在AddEC中修改
			pAfnBaseUp->pFrame->Ctrl.byCtrl |= CC_PRM0_USR_DATA;
			break; 
		}
		//地址域
		memcpy(&pAfnBaseUp->pFrame->Addr,&pAfnBaseDwn->pFrame->Addr,sizeof(TCSG_AddrField));
		sys_SysParaRead( BIT5, &dwAreaCode );
		dwAreaCode = DWBin2Bcd(dwAreaCode);
		memcpy(pAfnBaseUp->pFrame->Addr.AreaCode,&dwAreaCode,3);
	}
	sys_SysParaRead( BIT6, &dwFKAddr );
	memcpy(pAfnBaseUp->pFrame->Addr.Addr,&dwFKAddr,3);
	//AFN
	pAfnBaseUp->pFrame->dataHead.byAFN = at;
	//SEQ
	if ( pAfnBaseDwn == NULL )
	{//主动上报
		pAfnBaseUp->pFrame->dataHead.bySeq |= (pTxCtrl->byPFC&PSEQ);
		++pTxCtrl->byPFC;
	}
	else
	{
		pAfnBaseUp->pFrame->dataHead.bySeq |= (pAfnBaseDwn->pFrame->dataHead.bySeq&RSEQ);		
	}	
	return WR_OK;
}

//为了读,套上
BOOL SmockReadAFNdwn( TCSG_FULL_FRAME_AFN_BASE *pAfnBase, TCSG_DATA_SHELL_BASE *pShBase, AFN_TYPE at )
{
	CHECKPTR( pAfnBase, FALSE );
	CHECKPTR( pShBase, FALSE );
	pShBase->_pFullFrame = pAfnBase;
	pShBase->_pDataFirst = &pAfnBase->pFrame->dataUnitID;
	pShBase->_pCursor = pShBase->_pDataFirst;
	switch( at )
	{
	case AT_AFN_00:
	case AT_AFN_0A:			//查询参数
	case AT_AFN_0C:			//请求1 类数据（实时数据）
	case AT_AFN_0D:			//请求2 类数据（历史数据）
	case AT_AFN_0E:			//请求3 类数据（事件数据）
	case AT_AFN_0F:			//文件传输
	case AT_AFN_10:			//数据转发
	case AT_AFN_12:			//读任务数据
	case AT_AFN_13:			//读告警数据
	case AT_AFN_14:			//级联命令
	case AT_AFN_15:			//用户自定义数据
		if ( GetTpValid( pAfnBase ) )
		{
			pShBase->_pDataEnd = (void*)( (DWORD)pAfnBase->pTail - sizeof(TCSG_DATA_Tp) );
		}
		else
		{
			pShBase->_pDataEnd = pAfnBase->pTail;
		}
		break;
	case AT_AFN_04:			//设置参数
	case AT_AFN_06:			//身份认证及密钥协商	
		if ( GetTpValid( pAfnBase ) )
		{
			pShBase->_pDataEnd = (void*)( (DWORD)pAfnBase->pTail - sizeof(TCSG_DATA_PW) - sizeof(TCSG_DATA_Tp) );
		}
		else
		{
			pShBase->_pDataEnd = (void*)( (DWORD)pAfnBase->pTail - sizeof(TCSG_DATA_PW) );
		}
		break;
	case AT_AFN_02:			//链路接口检测
	default:
		pShBase->_pDataEnd = pAfnBase->pTail;
		break;
	}	
	return TRUE;
}

//获取帧长
DWORD GetFrameLength( TCSG_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, 0 );
	if ( pAfnBase->pFrame->Head.wFmLen_1 != pAfnBase->pFrame->Head.wFmLen_2 )
	{
		return 0;
	}
	return (WX86(pAfnBase->pFrame->Head.wFmLen_1));
}

//获取整帧总的字节数
DWORD GetFrameSize( TCSG_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, 0 );
	return GetFrameLength( pAfnBase ) + sizeof(TCSG_Head) + sizeof(TCSG_Tail);
}

//获取当前数据结构
void* Data( TCSG_DATA_SHELL_BASE *pShBase )
{
	CHECKPTR( pShBase, NULL );
	return pShBase->_pCursor;
}

//检查缓冲是否够用
BOOL CSGBufIsEnough( TCSG_DATA_SHELL_BASE *pShBaseUp, DWORD dwFnSize )
{
	CHECKPTR( pShBaseUp, FALSE );
	return ( ((DWORD)pShBaseUp->_pCursor - (DWORD)pShBaseUp->_pFullFrame->pFrame) 
			+ dwFnSize + sizeof(TCSG_DATA_UNIT_ID) + CSG_BUF_LACK_LMT
			< (CSG_BUF_SIZE)
			);
}

void StartNewFrame(TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp)
{
	AddTp( pAfnBaseDwn, pShBaseUp );
	if (pAfnBaseDwn == NULL)
	{
		if ((pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN == AT_AFN_12)
			||(pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN == AT_AFN_13))
		{
			pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq |= CON;
		}
	}
	Add( pShBaseUp, ATE_TAIL);
	//使用下一个缓冲区
	_SmockWrite( pShBaseUp->_pFullFrame, pShBaseUp, FO_MID );
	MoveFirst( pShBaseUp );
}

//缓冲区满的处理
void BufFullProc( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp, DWORD dwDISize)
{
	CHECKPTR0( pShBaseUp );
	if ( !CSGBufIsEnough( pShBaseUp, dwDISize ) ) 
	{//缓冲区不足
		StartNewFrame(pAfnBaseDwn,pShBaseUp);
	}
}
//添加数据标识，暂时不能成组加
void AddUnitID( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp, DWORD dwDI, WORD pn, DWORD dwFnSize )
{
TCSG_DATA_UNIT_ID ID;
		
	BufFullProc(pAfnBaseDwn,pShBaseUp,dwFnSize);
	ID = GetDataUnitID( dwDI, pn );	
	*(TCSG_DATA_UNIT_ID*)Data( pShBaseUp ) = ID;
}

//获取AFN类型
AFN_TYPE GetAFNType( TCSG_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, AT_AFN_NONE);
	return (AFN_TYPE)pAfnBase->pFrame->dataHead.byAFN;
}

//设置单帧的数据单元
void SetDataUnitID(  TCSG_DATA_UNIT_ID *pDUI, DWORD dwDI, WORD pn )
{
	CHECKPTR0( pDUI );
	if ( pn<=2048 )
	{//pn有效时设置所有
		pDUI->byDA1 = (pn==0 ? 0 : 1<<((pn-1)%8));
		pDUI->byDA2 = (pn==0 ? 0 : ((pn-1)/8+1));		
	}
	pDUI->dwDI	= dwDI;
}

BOOL GetTpValid( TCSG_FULL_FRAME_AFN_BASE *pAfnBase )
{//Tp是否有效
	CHECKPTR( pAfnBase, FALSE );
	return (pAfnBase->pFrame->dataHead.bySeq&TpV);
}

//PW标识
TCSG_DATA_PW* PW( TCSG_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, NULL );
	if ( pAfnBase->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
	{//上行无密码域
		return NULL;
	}
	if ( GetTpValid( pAfnBase ) )
	{
		return (TCSG_DATA_PW*)( (DWORD)pAfnBase->pTail - sizeof(TCSG_DATA_PW) - sizeof(TCSG_DATA_Tp) );
	}
	return (TCSG_DATA_PW*)( (DWORD)pAfnBase->pTail - sizeof(TCSG_DATA_PW) );
}

//Tp标识
TCSG_DATA_Tp* Tp( TCSG_FULL_FRAME_AFN_BASE *pAfnBase )
{
	CHECKPTR( pAfnBase, NULL );
	if ( GetTpValid( pAfnBase ) && pAfnBase->pTail != NULL )
	{
		return (TCSG_DATA_Tp*)( (DWORD)pAfnBase->pTail - sizeof(TCSG_DATA_Tp) );
	}
	return NULL;
}

void ModifyAFN(TCSG_DATA_SHELL_BASE *pShBase,AFN_TYPE at)
{
TCSG_APPHead* pHeader;

	CHECKPTR0(pShBase);
	MovePrev(pShBase,ATE_APPHEADER,UNLIGAL_DI);
	pHeader = (TCSG_APPHead*)(Data(pShBase)) ;
	pHeader->byAFN = at;
	MoveNext(pShBase,ATE_APPHEADER,UNLIGAL_DI);
}

TCSG_DATA_UNIT_ID GetDataUnitID( DWORD dwDI, WORD pn )
{
TCSG_DATA_UNIT_ID dataUnitID={0xff,0xff,0};		//..20150326添加表示所有测量点的DA1DA2

	if ( pn<=2048 )
	{
		dataUnitID.byDA1 = pn==0 ? 0 : 1<<((pn-1)%8);
		dataUnitID.byDA2 = pn==0 ? 0 : ((pn-1)/8+1);
	}
	dataUnitID.dwDI		= dwDI;
	return dataUnitID;
}

//获取当前pn的数组，返回数组pnArray实际包含pn的个数
DWORD GetCurpns( TCSG_DATA_SHELL_BASE *pShBase, WORD pnArray[MAX_MP_NUM] )
{
DWORD byI;
DWORD dwTmp, byIndex=0;
TMP *pMP;
TCSG_DATA_UNIT_ID *pDataUnitID = (TCSG_DATA_UNIT_ID*)Data( pShBase );

	CHECKPTR( pShBase, 0 );
	if ( pDataUnitID == NULL)
	{
		return 0;
	}	
	if ( (pDataUnitID->byDA2==0) && (pDataUnitID->byDA1==0) )
	{
		pnArray[byIndex++]	= 0;
		return 1;
	}
	if((pDataUnitID->byDA1 == 0xFF) && (pDataUnitID->byDA2==0xFF))
	{
		for(dwTmp=MP_STARTNO;dwTmp<MAX_MP_NUM;dwTmp++)
		{
            pMP = pGetMP((WORD)(dwTmp));
			if((pMP == NULL) || (pMP->byValid == 0))
				continue;
            pnArray[byIndex++] = (WORD)dwTmp;
		}
		return byIndex;
	}
	for( byI=0; byI<8; ++byI )
	{
		if( pDataUnitID->byDA1&(1<<byI) ) 
		{
			dwTmp = ((pDataUnitID->byDA2-1)*8 + byI+1);
			if( dwTmp <= 0xFFFF ) //wbw 不忽略>255的测量点
			{//忽略超过255的测量点号
		    	//在此需要增加对测量点有效性的判断。
				pnArray[byIndex++] = (WORD)dwTmp;
			}
		}
	}
	return byIndex; //数组的实际个数
}

//增加数据单元
void Add( TCSG_DATA_SHELL_BASE *pShBase, AFN_TYPE at)
{
WORD wDataLen;
DWORD	i;
BYTE *pBuf;

	CHECKPTR0( pShBase );
	switch( at )
	{
	case ATE_PW:
		memset( pShBase->_pCursor, 0, sizeof(TCSG_DATA_PW) );
		pShBase->_pDataEnd = pShBase->_pCursor;
		break;
	case ATE_Tp:
		memset( pShBase->_pCursor, 0, sizeof(TCSG_DATA_Tp) );
		pShBase->_pDataEnd = pShBase->_pCursor;
		break;
	case ATE_TAIL://增加帧尾、尾标志，并计算长度、校验和
		pBuf = &pShBase->_pFullFrame->pFrame->Ctrl.byCtrl;
		memset( pShBase->_pCursor, 0, sizeof(TCSG_Tail) );
		pShBase->_pFullFrame->pTail = (TCSG_Tail*)pShBase->_pCursor;
		wDataLen = (WORD)( (DWORD)pShBase->_pFullFrame->pTail-(DWORD)&pShBase->_pFullFrame->pFrame->Ctrl );
		pShBase->_pFullFrame->pFrame->Head.wFmLen_1 = wDataLen;
		pShBase->_pFullFrame->pFrame->Head.wFmLen_2 = pShBase->_pFullFrame->pFrame->Head.wFmLen_1;
		//求累加和
		pShBase->_pFullFrame->pTail->byCs = 0;
		for( i=0; i<wDataLen; ++i )
		{
			pShBase->_pFullFrame->pTail->byCs += pBuf[i];
		}
		pShBase->_pFullFrame->pTail->byFrameEnd = CSG_END_FLAG;
		wDataLen = (WORD)GetFrameSize(pShBase->_pFullFrame);
		if ( wDataLen >= CSG_BUF_SIZE*2 ) 
		{
			Trace("AFN[%d]DI[%x]",pShBase->_pFullFrame->pFrame->dataHead.byAFN,pShBase->_pFullFrame->pFrame->dataUnitID.dwDI);
			Trace( "严重问题：帧长大于 CSG_BUF_SIZE[%d]\n", wDataLen );
			break;
		}
		//缓冲区可读
		pShBase->_pFullFrame->pTxCtrl->GBTx[pShBase->_pFullFrame->pTxCtrl->byWIndex%CSG_BUF_NUM].wLen	= wDataLen;
		++pShBase->_pFullFrame->pTxCtrl->byWIndex;
		break;
	case ATE_UNIT_ID:
	case AT_AFN_00:
	case AT_AFN_02:			//链路接口检测
	case AT_AFN_04:			//设置参数
	case AT_AFN_06:			//身份认证及密钥协商	07H~09H 备用
	case AT_AFN_0A:			//查询参数
	case AT_AFN_0C:			//请求1 类数据（实时数据）
	case AT_AFN_0D:			//请求2 类数据（历史数据）
	case AT_AFN_0E:			//请求3 类数据（事件数据）
	case AT_AFN_0F:			//文件传输
	case AT_AFN_10:			//数据转发
	default:
		break;
	}
}

//移动到第一个数据结构
void MoveFirst( TCSG_DATA_SHELL_BASE *pShBase )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = pShBase->_pDataFirst;
}

//是否有数据
BOOL HaveData( TCSG_DATA_SHELL_BASE *pShBase )
{
	CHECKPTR( pShBase, FALSE );
	return (pShBase->_pCursor < pShBase->_pDataEnd);
}

//无数据
BOOL NoData( TCSG_DATA_SHELL_BASE *pShBase)
{
	CHECKPTR( pShBase, FALSE );
	if (( pShBase->_pFullFrame->pFrame->dataHead.byAFN == AT_AFN_12) && 
		LHBYTE(pShBase->_pFullFrame->pFrame->dataUnitID.dwDI)==0x03)
	{
		if(pShBase->_pCursor <=(void*)((DWORD)pShBase->_pDataFirst+sizeof(TCSG_DATA_UNIT_ID)+3))
		{
			return TRUE;
		}
		return FALSE;
	}
	else
	{
		return (((DWORD)pShBase->_pCursor) <= ((DWORD)&pShBase->_pFullFrame->pFrame->_byDataStartAddr));
	}	
}

void MovePrev( TCSG_DATA_SHELL_BASE *pShBase, AFN_TYPE at, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	switch( at )
	{
	case ATE_UNIT_ID:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					- sizeof(TCSG_DATA_UNIT_ID) );
		break;
	case ATE_APPHEADER:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
			- sizeof(TCSG_APPHead) );
		break;
	case AT_AFN_0D:
		MovePreAfn0D(pShBase,dwDI);
		break;
	case AT_AFN_0C:
		MovePreAfn0C(pShBase,dwDI);
		break;
	case ATE_RATECNT:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
			- 1 );
		break;
	case ATE_DTIME:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor-sizeof(TCSG_DateTimeYYMDHM));
		break;
	case ATE_DTYMDHM:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor-sizeof(TCSG_DateTimeYMDHm));
		break;
	default:
		break;
	}
}

//获取下一个数据结构
BOOL MoveNext( TCSG_DATA_SHELL_BASE *pShBase,  AFN_TYPE at, DWORD dwDI  )
{
	CHECKPTR( pShBase, FALSE );
	switch( at )
	{
	case ATE_UNIT_ID:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					+ sizeof(TCSG_DATA_UNIT_ID) );
		break;
	case ATE_PW:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor 
					+ sizeof(TCSG_DATA_PW) );
		break;
	case ATE_Tp:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(TCSG_DATA_Tp) );
		break;
	case ATE_APPHEADER:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
			+ sizeof(TCSG_APPHead) );
		break;
	case ATE_DA:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+2);
		break;
	case ATE_DI:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+4);
		break;
	case AT_AFN_00:
	case ATE_EDC:
	case ATE_RATECNT:
	case ATE_DDENSITY:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+1);
		break;
	case ATE_DTFIELD:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_DTField));
		break;
	case ATE_DTIME:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_DateTimeYYMDHM));
		break;
	case ATE_DTYMDHM:
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_DateTimeYMDHm));
		break;
	case AT_AFN_02:			//链路接口检测
		if((0xE0001000 == dwDI)
			&&(pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR))
		{
			pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor
					+sizeof(TCSG_AFN02_E0001000));
		}
		break;
	case AT_AFN_04:			//设置参数
		MoveNextAfn04( pShBase, dwDI );
		break;
//	case AT_AFN_06:			//身份认证及密钥协商	07H~09H 备用
//		MoveNextAfn06( pShBase, dwDI );
//		break;
//		break;
	case AT_AFN_0A:	//查询参数
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0A(pShBase, dwDI);
		}
		else
		{
			break;
		}
		break;
	case AT_AFN_0C:								//实时数据
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0C( pShBase, dwDI );
		}
		else
		{
		//	MoveNextAfn0Cdwn( pShBase, dwDI );
			break;
		}
		
		break;

	case AT_AFN_0D:								//历史数据
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0D( pShBase, dwDI );
		}
		else
		{
		//	MoveNextAfn0Ddwn( pShBase, dwDI );
			break;
		}
		break;
	case AT_AFN_0E:			//请求3 类数据（事件数据）
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0EUp( pShBase, dwDI );
		}
	/*	else
		{
			MoveNextAfn0Edwn( pShBase, dwDI );
		}
		break;*/
	case AT_AFN_0F:			//文件传输
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn0Fup( pShBase, dwDI );
		}
		else
		{
			MoveNextAfn0Fdwn( pShBase, dwDI );
		}
		break;
	case AT_AFN_13:
		{
			MoveNextAfn13(pShBase,dwDI);
		}
		break;
	case AT_AFN_10:			//数据转发 11H~FFH 备用
		if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
		{//上行
			MoveNextAfn10up( pShBase, dwDI );
		}
		else
		{
			MoveNextAfn10dwn( pShBase, dwDI );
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

void AddTp( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp )
{
TCSG_DATA_Tp *pTp;
WORD wDelay=20; //允许发送传输延时时间
TTime time;

	pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq &= ~TpV;
	if ( pAfnBaseDwn == NULL )
	{//主动上报,根据AFN04F1中判断是否增加Tp
		if ( (pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq&CON) ) 
		{//有延迟时间,且需要对方确认标志为1
			if ( GetTime( &time ) )
			{
				pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq |= TpV;
				Add( pShBaseUp, ATE_Tp);
				pTp = (TCSG_DATA_Tp*)Data( pShBaseUp );
				pTp->byAllowDelayTime = (BYTE)(wDelay/60);
				pTp->byDay	= Bin2Bcd(time.Day);
				pTp->byHour	= Bin2Bcd(time.Hour);
				pTp->byMin	= Bin2Bcd(time.Min);
				pTp->bySec	= Bin2Bcd(time.Sec);
			//	pTp->byPFC = pShBaseUp->_pFullFrame->pTxCtrl->byPFC-1;//在SmockWriteAFNup已经加1了
				MoveNext( pShBaseUp, ATE_Tp, 0 );
			}
		}
	}
	else if ( GetTpValid(pAfnBaseDwn) ) 
	{//下行
		pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq |= TpV;
		Add( pShBaseUp, ATE_Tp);
		pTp = (TCSG_DATA_Tp*)Data( pShBaseUp );
		*pTp = *Tp( pAfnBaseDwn );
		MoveNext( pShBaseUp, ATE_Tp, 0 );
	}
}

void AddTail( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp )
{
DWORD dwSAddr;

	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq |= FIN;
	if(pAfnBaseDwn != NULL)
	{
		dwSAddr	= MDW(0,pAfnBaseDwn->pFrame->Addr.Addr[2],pAfnBaseDwn->pFrame->Addr.Addr[1],pAfnBaseDwn->pFrame->Addr.Addr[0]);
		if(	//情形1：CON为不确认且上行为AFN00确认帧时直接返回
			(((pAfnBaseDwn->pFrame->dataHead.bySeq&CON)==0)
			&&(AT_AFN_00==GetAFNType(pShBaseUp->_pFullFrame)))//CON为不确认且上行为AFN00确认帧
			//情形2：广播地址不用响应直接返回
			||(dwSAddr==0xFFFFFF))//广播地址		  
		{//不需要答复
			return;
		}
#if(ACD_0_KELU == YES)//..默认为科陆主站 ACD返回0
			pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl &= (BYTE)(~ACD);
#else
		if (AlmACDGet() > 0)
			pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl |= ACD;
		else
			pShBaseUp->_pFullFrame->pFrame->Ctrl.byCtrl &= (BYTE)(~ACD);
#endif
	}
	else
	{
		if ((pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN == AT_AFN_12)
			||(pShBaseUp->_pFullFrame->pFrame->dataHead.byAFN == AT_AFN_13))
		{//任务或者告警
			pShBaseUp->_pFullFrame->pFrame->dataHead.bySeq |= CON;
		}
		
	}
	Add( pShBaseUp, ATE_TAIL);
}

BOOL CSGCheckPassWord(TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE *szPwd, BYTE *rErrType, BYTE *rErrData )
{
	return TRUE;
}

//数据翻转
BOOL DataReverse(BYTE * pSrcData,DWORD dwSize)
{
DWORD dwI;
BYTE byTmp;
	
	CHECKPTR(pSrcData,FALSE);
	for(dwI = 0; dwI < (dwSize>>1); dwI++)
	{	
		byTmp = pSrcData[dwI];
		pSrcData[dwI] = pSrcData[dwSize - 1 - dwI];
		pSrcData[dwSize - 1 - dwI] = byTmp;
	}
	return TRUE;
}

//DA转换成PN
WORD DA2Pn(BYTE byDa1,BYTE byDa2)
{
BYTE wI,wCnt = 0;
	if((byDa2 == 0) &&
		(byDa1 == 0))
	{
		return 0;
	}
	if((byDa1 == 0xff)&&
		(byDa2 == 0xff))
	{
		return 0xffff;
	}
	for(wI = 0; wI < 8; wI++)
	{
		if(((1<<wI)&byDa1) == (1<<wI))
		{
			wCnt = wI;
			break;
		}
	}
	return ((WORD)((byDa2-1)*8+wCnt+1));
}

//PN转化成DA
WORD Pn2DA(WORD pn)
{
	WORD	wDA;
	BYTE	*pDA = (BYTE*)&wDA;
	
	pDA[0] = pn==0 ? 0 : 1<<((pn-1)%8);
	pDA[1] = pn==0 ? 0 : ((pn-1)/8+1);	
	return wDA;
}

//此数组用于设置数据结构相同但是项特别多的遗漏项
static const TDIAppendix theAppendix[] = {
	{0xE0000301,0x01,sizeof(TCSG_CommTaskPara),0xfe,UNLIGAL_DI},
	{0xE0000401,0x01,sizeof(TCSG_RelayTaskPara),0xfe,UNLIGAL_DI},
	{0xE0000501,0x01,sizeof(TCSG_E0000501),0xfd,0xE00005FF},
	{0xE0000601,0x01,sizeof(TCSG_E0000601),0xfd,0xE00006FF},
	{0xE0000701,0x01,sizeof(TCSG_E0000701),0xfd,0xE00007FF},
	{0xE0000801,0x01,sizeof(TCSG_E0000801),0xfd,0xE00008FF},
	{0xE0000A00,0x01,sizeof(TCSG_E0000A01),0x0e,UNLIGAL_DI},
	{0xE0000C00,0x01,sizeof(TCSG_E0000C00),0x0e,0xE0000C0F},
	{0xE0000C10,0x01,sizeof(TCSG_E0000C00),0x0e,0xE0000C1F},
	{0xE0000C20,0x01,sizeof(TCSG_E0000C00),0x0e,0xE0000C2F},
	{0xE0000C30,0x01,sizeof(TCSG_E0000C00),0x0e,0xE0000C3F},
	{UNLIGAL_DI,0,0,0	}
};

static TDI2Size appendixDIArr[256];
static BOOL IsAppendix( DWORD dwDI,const TDI2Size ** pFirstDI2Size,BYTE * pCnt)
{
BYTE byI,byJ;
	
	for(byI = 0; theAppendix[byI].dwStartDI != UNLIGAL_DI; byI++)
	{
		if (dwDI == theAppendix[byI].dwDISets)
		{//如果是数据集
			for(byJ = 0; byJ < theAppendix[byI].wCnt; byJ++)
			{//形成数组
				appendixDIArr[byJ].dwDI = theAppendix[byI].dwStartDI+theAppendix[byI].wInc*byJ;
				appendixDIArr[byJ].dwSize = theAppendix[byI].wSize;
			}
			*pFirstDI2Size = appendixDIArr;
			*pCnt = (BYTE)theAppendix[byI].wCnt;
			return TRUE;
		}
	}
	for(byI = 0; theAppendix[byI].dwStartDI != UNLIGAL_DI; byI++)
	{
		for(byJ = 0; byJ < theAppendix[byI].wCnt;byJ++)
		{
			if (dwDI == theAppendix[byI].dwStartDI+theAppendix[byI].wInc*byJ)
			{//找到对应数据
				appendixDIArr[0].dwDI = dwDI;
				appendixDIArr[1].dwSize = theAppendix[byI].wSize;
				*pFirstDI2Size = appendixDIArr;
				*pCnt = 1;
				return TRUE;
			}
		}
	}
	return FALSE;
}

//获取当前首标识
static const TDI2Size *  GetTheStartDIPtr(const TDI2Size *ptr)
{
const TDI2Size * pTD2Size;

	pTD2Size = ptr - GET_DISETS_CNT(ptr->dwSize) - GET_DISETS_JUMP(ptr->dwSize);
	return pTD2Size;
};

///////////////////////////////////////////////////////////////
//	函 数 名 : GetRealDIandCnt
//	函数功能 : 此函数用于根据当前的DI来判断是否是数据集
//	处理过程 : 如果是数据集则返回数据集开始的DI和数据个数。
//	备    注 : 通过查DIAnalisTable表。
//	作    者 : 游博杰
//	时    间 : 2015年3月25日
//	返 回 值 : BOOL
//	参数说明 : const TDI2Size byArrfn2Size[](每个对应AFN文件中定义的对应数据标识)
//				DWORD dwDI(传入的DI) TDI2Size ** pFirstDI2Size
//				BYTE * pCnt(DI个数)
///////////////////////////////////////////////////////////////
BOOL GetRealDIandCnt( const TDI2Size byArrfn2Size[],DWORD dwDI,TDI2Size ** pFirstDI2Size,BYTE * pCnt,WORD *pInc)
{
WORD wI;
const TDI2Size * pTD2Size;

	CHECKPTR(pCnt,FALSE);
	CHECKPTR(byArrfn2Size,FALSE);
	CHECKPTR(pInc,FALSE);
	for (wI = 0 ; byArrfn2Size[wI].dwDI!=UNLIGAL_DI; wI++)
	{
		if ( byArrfn2Size[wI].dwDI == dwDI)
		{
			if(IS_SETS(byArrfn2Size[wI].dwSize))
			{
				pTD2Size = GetTheStartDIPtr(&byArrfn2Size[wI]);
				if(pTD2Size < byArrfn2Size)
				{
					Trace("初始化数组排序错误！");
					return FALSE;
				}
				*pFirstDI2Size = (TDI2Size *)pTD2Size;
				*pCnt = (BYTE)GET_DISETS_CNT(byArrfn2Size[wI].dwSize);
				*pInc = (WORD)GET_DISETS_INC(byArrfn2Size[wI].dwSize);
				return TRUE;
			}
			*pFirstDI2Size = (TDI2Size *)&byArrfn2Size[wI];
			*pCnt = 1;
			*pInc = 1;
			return TRUE;
		}
	}
	if(!IsAppendix(dwDI,pFirstDI2Size,pCnt))
	{
		*pFirstDI2Size = NULLP;
		*pCnt = 0;
		*pInc = 0;
		return FALSE;
	}
	return TRUE;
}

//获取当前数据DI的大小,如果是变长参数，获得除去出去变长的部分
DWORD GetDISize(const TDI2Size DISizeArray[],DWORD dwDI)
{
WORD wI;
BYTE byJ;
DWORD dwSize = 0;
const TDI2Size *pTD2Size;
	
	CHECKPTR(DISizeArray,0);
	for(wI = 0; (UNLIGAL_DI != DISizeArray[wI].dwDI)&&(wI<1000);wI++)
	{
		if (dwDI == DISizeArray[wI].dwDI)
		{
			if(IS_SETS(DISizeArray[wI].dwSize))
			{//如果为数据集则返回整体的大小
				pTD2Size = GetTheStartDIPtr(&DISizeArray[wI]);
				if(pTD2Size < DISizeArray)													//只适用于小端机器
				{
					Trace("初始化数组排序错误！");
					return FALSE;
				}
				for(byJ = 0; byJ < GET_DISETS_CNT(DISizeArray[wI].dwSize); byJ++)
				{
					dwSize += pTD2Size[byJ].dwSize;
				}
				return dwSize;
			}
			if(IS_VAR(DISizeArray[wI].dwSize))
			{
				return GET_VAR_MIN_SIZE(DISizeArray[wI].dwSize);
			}
			return DISizeArray[wI].dwSize;
		}
	}
	return dwSize;
}

//是否有费率数
BOOL HaveRate(DWORD dwDI)
{
	if((((dwDI&0x0000FF00) == 0x0000FF00)
		&&(((dwDI &0xFF000000) == 0x01000000)			//附录c2  c4 
		||((dwDI &0xFF000000 )== 0x00000000)))
		||((dwDI &0xFFFF00FF) == 0x050600FF))			//附录c3
	{
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CSG_DTToTime***
//	函数功能 : 时间转换类函数
//	处理过程 : 其中*可为Y(年)M(月)D(日)W(星期)H(时)m(分钟)S(秒)ms(毫秒)
//	备    注 : 
//	作    者 : 游博杰
//	时    间 : 2015年3月25日
//	返 回 值 : BOOL
//	参数说明 : TCSG_DateTimeYYMDHM *pType, TTime *pTm, TRANS_DIR td
///////////////////////////////////////////////////////////////
//时间转换1
BOOL CSG_DTToTimeYYMDHm( TCSG_DateTimeYYMDHM *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		pTm->wYear = WBcd2Bin(SwapWord(pType->wYear));
		return TRUE;
	case TD21:
		pType->byMin = Bin2Bcd(pTm->Min);
		pType->byHour = Bin2Bcd(pTm->Hour);
		pType->byDay = Bin2Bcd(pTm->Day);
		pType->byMon = Bin2Bcd(pTm->Mon);
		pType->wYear = SwapWord(WBin2Bcd(pTm->wYear));
		return TRUE;
	}
	return FALSE;
}

//时间转换2
BOOL CSG_DTToTimeYMDHmS( TCSG_DateTimeYMDHmS *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec	= 0;
		pTm->Sec	= Bcd2Bin(pType->bySec);
		pTm->Min	= Bcd2Bin(pType->byMin);
		pTm->Hour	= Bcd2Bin(pType->byHour);
		pTm->Day	= Bcd2Bin(pType->byDay);
		pTm->Mon	= Bcd2Bin(pType->byMon);
		pTm->wYear	= Bcd2Bin(pType->byYear)+2000;
		return TRUE;
	case TD21:
		pType->bySec= Bin2Bcd(pTm->Sec);
		pType->byMin= Bin2Bcd(pTm->Min);
		pType->byHour= Bin2Bcd(pTm->Hour);
		pType->byDay= Bin2Bcd(pTm->Day);
		pType->byMon= Bin2Bcd(pTm->Mon);
		pType->byYear= (BYTE)(WBin2Bcd(pTm->wYear)-0x2000);
		return TRUE;
	}
	return FALSE;
}

//时间转换2
BOOL CSG_DTToTimeSmHDMY( TCSG_DateTimeSmHDMY *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = Bcd2Bin(pType->bySec);
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		pTm->wYear = Bcd2Bin(pType->byYear)+2000;
		return TRUE;
	case TD21:
		pType->bySec = Bin2Bcd(pTm->Sec);
		pType->byMin = Bin2Bcd(pTm->Min);
		pType->byHour = Bin2Bcd(pTm->Hour);
		pType->byDay = Bin2Bcd(pTm->Day);
		pType->byMon = Bin2Bcd(pTm->Mon);
		pType->byYear = (BYTE)(WBin2Bcd(pTm->wYear)-0x2000);
		return TRUE;
	}
	return FALSE;
}
//时间转换3
BOOL CSG_DTToTimeYDMW( TCSG_DateTimeYMDW *pType, TTime *pTm, TRANS_DIR td )
{
BYTE byWeek;

	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = 0;
		pTm->Hour = 0;
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		pTm->wYear = Bcd2Bin(pType->byYear)+2000;
		return TRUE;
	case TD21:
		pType->byDay = Bin2Bcd(pTm->Day);
		pType->byMon = Bin2Bcd(pTm->Mon);
		pType->byYear = (BYTE)(WBin2Bcd(pTm->wYear)-0x2000);
		byWeek = GetWeek(pTm);
		pType->byWeek = (byWeek < 7)?byWeek:0;	
		return TRUE;
	}
	return FALSE;
}
//时间转换4
BOOL CSG_DTToTimeHmS( TCSG_CurTimeHmS *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = Bcd2Bin(pType->bySec);
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		return TRUE;
	case TD21:
		pType->bySec = Bin2Bcd(pTm->Sec);
		pType->byMin = Bin2Bcd(pTm->Min);
		pType->byHour = Bin2Bcd(pTm->Hour);
		return TRUE;
	}
	return FALSE;
}
//时间转换5
BOOL CSG_DTToTimeYDMHm( TCSG_DateTimeYMDHm *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		pTm->wYear = Bcd2Bin(pType->byYear)+2000;
		return TRUE;
	case TD21:
		pType->byMin = Bin2Bcd(pTm->Min);
		pType->byHour = Bin2Bcd(pTm->Hour);
		pType->byDay = Bin2Bcd(pTm->Day);
		pType->byMon = Bin2Bcd(pTm->Mon);
		pType->byYear = (BYTE)(WBin2Bcd(pTm->wYear)-0x2000);
		return TRUE;
	}
	return FALSE;
}
//时间转换6
BOOL CSG_DTToTimeMDHm( TCSG_DateTimeMDHm *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		return TRUE;
	case TD21:
		pType->byMin = Bin2Bcd(pTm->Min);
		pType->byHour = Bin2Bcd(pTm->Hour);
		pType->byDay = Bin2Bcd(pTm->Day);
		pType->byMon = Bin2Bcd(pTm->Mon);
		return TRUE;
	}
	return FALSE;
}
//设置和取出变长参数大小
void SetAttachSize(DWORD dwSize)
{
TCSG2015 *p=(TCSG2015*)GethApp();

	CHECKPTR0(p);

	p->dwAttachLen = dwSize;
}
DWORD GetAttachSize(void)
{
TCSG2015 *p=(TCSG2015*)GethApp();
DWORD dwAttachLen ;
	
	CHECKPTR(p,0);
	dwAttachLen = p->dwAttachLen;
	p->dwAttachLen = 0;				//每次取完后都将其清0
	return	 dwAttachLen;

}
//搜索对应数据项是否存在
DWORD SearchDI(const TDI2Size DISizeArray[],DWORD dwDI)
{
WORD  wI;
	
	for (wI = 0 ; DISizeArray[wI].dwDI!=UNLIGAL_DI; wI++)
	{
		if ( DISizeArray[wI].dwDI == dwDI)
		{
			return dwDI;
		}
	}
	return UNLIGAL_DI;
}

void CSG_DDESwitch(BYTE * Density,BYTE *pPeriod,BYTE *byUnit,BYTE byRatio,TRANS_DIR td)
{
DWORD  ArrayMinis[] = {1,60,1440,44640};		//分、时、日、月
DWORD dwMins;

	if(td == TD12)
	{
		switch (*Density)
		{
		case DDE_TER_OWN:
			{
				*pPeriod= 0;
				*byUnit = 0;
			}
			break;
		case DDE_ONE_MIN:
			{
				*byUnit = 0;
				*pPeriod = 1;
			}
			break;
		case DDE_FIVE_MIN:
			{
				*byUnit = 0;
				*pPeriod = 5;
			}
			break;
		case DDE_QUARTER:
			{
				*byUnit = 0;
				*pPeriod = 15;
			}
			break;
		case DDE_THRTY_MIN:
			{
				*byUnit = 0;
				*pPeriod = 30;
			}
			break;
		case DDE_OHOUR:
			{
				*byUnit = 1;
				*pPeriod = 1;
			}
			break;
		case DDE_ODAY:
			{
				*byUnit = 2;
				*pPeriod = 1;
			}
			break;
		case DDE_OMON:
			{
				*byUnit = 3;
				*pPeriod = 1;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		if(*byUnit > 3)
		{
			return;
		}
		if(byRatio < 1)
		{
			byRatio = 1;
		}
		dwMins = ArrayMinis[*byUnit]*(*pPeriod)*byRatio;					//计算出分钟数
		if ((dwMins >= 1)
			&&(dwMins < 5))
		{
			*Density = DDE_ONE_MIN;
		}
		if((dwMins >= 5)
			&&(dwMins < 15))
		{
			*Density = DDE_FIVE_MIN;
		}
		if((dwMins >= 15)
			&&(dwMins < 30))
		{
			*Density = DDE_QUARTER;
		}
		if ((dwMins >=30) 
			&& (dwMins < 60))
		{
			*Density = DDE_THRTY_MIN;
		}
		if ((dwMins >= 60)
			&&(dwMins < 1440))
		{
			*Density = DDE_OHOUR;
		}
		if ((dwMins >=1440)
			&&(dwMins <44640))
		{
			*Density = DDE_ODAY;
		}
		if(dwMins >= 44640)
		{
			*Density = DDE_OMON;
		}
	}
}
T3Bytes Dword2T3Byte(DWORD dwSrc)
{
T3Bytes tmp3Byte;
DWORD dwTmp = dwSrc;

	tmp3Byte.by3Bytes[0] = ((BYTE *)(&dwTmp))[0];
	tmp3Byte.by3Bytes[1] = ((BYTE *)(&dwTmp))[1];
	tmp3Byte.by3Bytes[2] = ((BYTE *)(&dwTmp))[2];
	return tmp3Byte;
}
void DataofDB2CSGBCD(BYTE byType, void * pOut,const void * pIn)
{
DWORD dwTmp = 0;

	CHECKPTR0(pIn);
	CHECKPTR0(pOut);
	switch(byType)
	{
	case sizeof(BYTE):
		*(BYTE*)pOut = Bin2Bcd(*(BYTE*)pIn);
		break;
	case sizeof(WORD):
	case sizeof(T3Bytes):
	case sizeof(DWORD):
		{
			memcpy(&dwTmp,pIn,byType);
			dwTmp = DWBin2Bcd(dwTmp);
			memcpy(pOut,&dwTmp,byType);
		}
		break;
	default:
		break;
	}
}
/*****************************************/
//函数名称：Long2CSGSignBcd
//功    能：将long型数据判断正负，并将符号位复制到正确位置
/*****************************************/
DWORD Long2CSGSignBcd(long nData,BYTE bySize,BYTE byUnit)
{
DWORD dwTmp;
BOOL IsNegative = FALSE;
		
	if(bySize > 4)
		bySize = 4;
	if((bySize == 0)||(byUnit == 0))
		return 0xFFFFFFFF;
	if(nData == 0xFFFFFFFF)
		dwTmp = 0xFFFFFFFF;
	else
	{
		if (nData < 0)
		{
			dwTmp = (DWORD)(0-nData);
			IsNegative = TRUE;
		}
		else
			dwTmp = (DWORD)nData;
		dwTmp /= byUnit;
		dwTmp = (dwTmp&(0xFFFFFFFF>>((4-bySize)*8)));
		dwTmp = DWBin2Bcd(dwTmp);
		dwTmp = (dwTmp|((IsNegative)?(BIT0<<(bySize*8-1)):0));
	}
	return dwTmp;
}

void IncTime(TTime *pTime,TCSG_DTField *pDTFiled,BYTE byClass)
{
	DWORD dwMins,dwInc,dwRc;
	
	if((pDTFiled->byDataDensity == DDE_OMON)
		||((byClass==BIT1)&&(pDTFiled->byDataDensity == 0)))
	{//月
		pTime->Mon++;
		if(pTime->Mon > 12)
		{
			pTime->Mon	= 1;
			pTime->wYear++;
		}
		dwRc	= Time2Min(pTime);
	}
	else
	{
		dwMins=Time2Min(pTime);
		switch(pDTFiled->byDataDensity)
		{
		default:
			if(byClass == BIT0)
				dwInc = 1440;
			else
				dwInc = 15;
			break;
		case DDE_QUARTER:	dwInc	= 15;	break;
		case DDE_ONE_MIN:	dwInc	= 1;	break;
		case DDE_FIVE_MIN:	dwInc	= 5;	break;
		case DDE_THRTY_MIN:	dwInc	= 30;	break;
		case DDE_OHOUR:		dwInc	= 60;	break;
		case DDE_ODAY:		dwInc	= 1440;	break;
		}
		/*if(dwInc < 15)
			dwInc	= 15;*/
		dwMins	+= dwInc;
		Min2Time(dwMins,pTime);
	}	
}
//1.根据所需配置的上报时间点校准初始时间
//2.返回主动上报所需的上报间隔
DWORD CalcTTimesRetMins(TCSG_DTField *pDTFiled, FUNC_TYPE fType)
{
DWORD    dwSMins,dwEMins,dwInc = 1,dwRet = 0;
TTime	 tDwnS,tDwnE;

	CSG_DTToTimeYYMDHm(&pDTFiled->StartTime,&tDwnS,TD12);
	dwSMins = Time2Min(&tDwnS);
	CSG_DTToTimeYYMDHm(&pDTFiled->Deadline,&tDwnE,TD12);
	dwEMins = Time2Min(&tDwnE);

	switch(pDTFiled->byDataDensity)
	{
	case DDE_ONE_MIN:	
		{
			dwInc = 1;
			dwRet = (dwEMins - dwSMins);
		}
		break;
	case DDE_FIVE_MIN:
		{
			dwInc = 5;
			dwRet = (dwEMins - dwSMins)/15;
		}
		break;
	case DDE_TER_OWN:	
	case DDE_QUARTER:
		{
			dwInc = 15;
			dwRet = (dwEMins - dwSMins)/15;
		}
		break;
	case DDE_THRTY_MIN:
		{
			dwInc = 30;
			dwRet = (dwEMins - dwSMins)/30;
		}
		break;
	case DDE_OHOUR:
		{	
			dwInc = 60;
			dwRet = (dwEMins - dwSMins)/60;
			
		}
		break;
	case DDE_ODAY:
		{
			dwInc = 60*24;
			dwRet = ((dwEMins - dwSMins)/(60*24));
		}
		break;
	case DDE_OMON:
		{
		BYTE byTmp;

			dwRet = (tDwnE.wYear-tDwnS.wYear)*12;
			byTmp = tDwnE.Mon-tDwnS.Mon;
			if (byTmp < 0xf5 )
			{//说明大于0
				dwRet += byTmp;
			}
			else
			{
				dwRet -= (256 - byTmp);
			}
		}
		break;
	default:
		{
			dwRet = 0;	//存储密度未知。
		}
		break;
	}
	if(pDTFiled->byDataDensity != DDE_OMON)
	{//当为非月时
		if((dwEMins%dwInc)
			&&((dwEMins - dwRet*dwInc) > dwSMins))
		{//是否有剩余时间比如当时间密度为15分钟时，dwEMins = 31，dwSMins = 7;那么就跨越 15与30这两个冻结点
			dwRet++;
		}
	}
	else
	{
		if(((tDwnE.Day > 1)
			||(tDwnE.Hour!= 0)
			||(tDwnE.Sec!=0)
			)&&((tDwnS.Day > 1)
			||(tDwnS.Hour!= 0)
			||(tDwnS.Sec!=0)
			))
		{//查询末月非整月且查询起始月为整月
			dwRet++;
		}

	}
	if(fType == CALICTIME)
	{//当前函数功能为校准时间
		if(DDE_OMON == pDTFiled->byDataDensity)
		{//上报时间点可配置
			tDwnE.Mon -= AUTO_UP_DATA_POINT;
			if (tDwnE.Mon > 12)
			{
				tDwnE.Mon	= 12-(BYTE)(256-tDwnE.Mon);
				tDwnE.wYear--;
			}
			dwEMins = Time2Min(&tDwnE);
		}
		else
		{
			dwEMins = dwEMins - dwInc*AUTO_UP_DATA_POINT;
		}
		if (dwEMins > dwSMins)
		{//当上报最小时间点大于上次上报时间点时
			Min2Time(dwEMins,&tDwnS);											//转换当前结束时间为开始时间
			CSG_DTToTimeYYMDHm(&pDTFiled->StartTime,&tDwnS,TD21);
		}
	}
	return dwRet;
}

BOOL DealMetDiffTime(TCSG_E1009D00 *pE1009D00,DWORD *dwValue)
{
DWORD dwTmp;
DWORD dwDelay=0,dwDelay1=0;
TTime T1,T2,T3;

	if(dwValue[0]&&dwValue[1]&&dwValue[2])
	{
		Sec2Time(dwValue[0],&T1);
		CSG_DTToTimeSmHDMY(&pE1009D00->T1,&T1,TD21);
		Sec2Time(dwValue[1],&T2);
		CSG_DTToTimeSmHDMY(&pE1009D00->T2,&T2,TD21);
		Sec2Time(dwValue[2],&T3);
		CSG_DTToTimeSmHDMY(&pE1009D00->T3,&T3,TD21);
		DEFAULT_VALUE(dwDelay,30);
		dwDelay1 = (DWORD)(dwValue[1]-dwValue[0])/2;
		if(dwDelay1 <= dwDelay)
			pE1009D00->byTimeValid = 1;
		else
			pE1009D00->byTimeValid = 0;
		dwTmp = abs(dwValue[1]-dwValue[2]-dwDelay1);
		DataofDB2CSGBCD(sizeof(DWORD),&pE1009D00->dwDiffSec,&dwTmp);
		return TRUE;
	}
	else
		return FALSE;
}

#endif
