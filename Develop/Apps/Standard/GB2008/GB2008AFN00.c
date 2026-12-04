#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN00.h"
#include "GB2008.h"


DWORD GetAfn00F3Size( WORD wDUICnt )
{
	return wDUICnt*sizeof(GB28_DATA_AFN00_F3_ARRAY) + sizeof(GB28_DATA_AFN00_F3) - sizeof(BYTE);
}
DWORD GetAfn00F4Size( void )
{
	return sizeof(GB28_DATA_AFN00_F4);
}
void MoveNextAfn00( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	switch( ft )
	{
	case FT_F4:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn00F4Size() );
		break;
	default:
		//上行 pShBaseUp->_pCursor 保持不变
		Trace( "未定义结构Afn00up F%d", ft );
		break;
	}
}

//主要针对主动上报报文，主站做出的应答
void DealAfn00( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	DATA_TYPE_AFN00_UNION dtUnionDwn;
	GB28_DATA_SHELL_BASE shBaseDwn;

	TGB2008	*p = (TGB2008*)GethApp();
	TPort *pPort = (TPort*)GethPort();
	TGB28TxCtrl *pTxCtrl;
	
	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	pTxCtrl = p->UpInfo.pTxCtrl;
	CHECKPTR0( pTxCtrl );
//	gbyLog = TRUE;
	SetLinkState2(pPort,S_LOG);
	SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_00 );
	MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
	switch( GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) )
	{
	case FT_F1://确认
		if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
		{
			++pTxCtrl->byRIndex;
		}
		p->byLinkAct = 1; //激活链接过
		if ( AT_AFN_02==p->UpInfo.byAfn && FT_F2==p->UpInfo.ftSend ) 
		{//退出登录(AFN02F2)确认
			//.ClrLinkState2(pPort,S_LOG);
			Msg2Link( p, MSGR_LINK_CLOSE );
		}
		break;
	case FT_F2: //否认
		if ( p->UpInfo.byAfn == AT_AFN_02 )
		{
			switch ( p->UpInfo.ftSend )
			{
			case FT_F1://登录否认
			case FT_F3://心跳否认
				ClrLinkState2(pPort,S_LOG);
				break;
			default:
			case FT_F2://退出登录否认
				break;
			}
		}
		break;
	case FT_F3: //部分确认否认
		dtUnionDwn.pAfn00F3 = (GB28_DATA_AFN00_F3*)Data( &shBaseDwn );
		if (dtUnionDwn.pAfn00F3->byAFN != p->UpInfo.byAfn ) 
		{//不是上报的AFN
			break;
		}
		dtUnionDwn.pAfn00F3Arry = (GB28_DATA_AFN00_F3_ARRAY*)&dtUnionDwn.pAfn00F3->_byArrayStartAddr;
		do 
		{
			if ( p->UpInfo.byAfn == AT_AFN_02 )
			{
				switch( GetFnType(&dtUnionDwn.pAfn00F3Arry->dataUnitID) ) 
				{
				default:
					break;
				case FT_F1://登录
					if ( dtUnionDwn.pAfn00F3Arry->byErr != EDC_OK ) 
					{//否认
						ClrLinkState2(pPort,S_LOG);
					}
					else
					{
						p->byLinkAct = 1; //激活链接过
					}
					break;
				case FT_F2://退出登录
					if ( dtUnionDwn.pAfn00F3Arry->byErr == EDC_OK ) 
					{//确认
					//.	ClrLinkState2(pPort,S_LOG);
						Msg2Link( p, MSGR_LINK_CLOSE );
					}
					break;
				case FT_F3://心跳
					if ( dtUnionDwn.pAfn00F3Arry->byErr != EDC_OK ) 
					{//否认
						ClrLinkState2(pPort,S_LOG);
					}
					break;
				}
			}
			if ( dtUnionDwn.pAfn00F3Arry->byErr == EDC_OK )
			{//只要有一个确认，该帧通过，不再重发
				if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
				{
					++pTxCtrl->byRIndex;
					break;
				}
			}
			++dtUnionDwn.pAfn00F3Arry;
		}while ( (void*)dtUnionDwn.pAfn00F3Arry < shBaseDwn._pDataEnd );
		break;
#if(CUR_RULE == DLT698_BPG)
	case FT_F4: //硬件安全认证失败,下行不使用
		break;
#endif//#if(CUR_RULE == DLT698_BPG)
	default: //F4~F248 备用
		Trace( "未知Fn处理，AFN00 F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
		break;
	}
}
#endif//#if(MD_GB2008==YES)

