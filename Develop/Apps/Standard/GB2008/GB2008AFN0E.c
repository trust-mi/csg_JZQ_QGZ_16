///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN0E.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.29 wbw 增加抄读分类事件FT_F3
//	2014.5.06 zhj 对安徽用户增加ERC51/ERC52的定义
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0E.h"
#include "GB2008.h"

extern BOOL ReadSpecialEveCnt(BYTE byERCNo,BYTE *byCnt);

//获取 “参照总加组测量点数量”的地址，pErc22 中的byDBMPCnt必须先赋值
GB28_DATA_AFN0E_ERC22_UP_ARRAY2* GetERC22Array2( GB28_DATA_AFN0E_ERC22_UP *pErc22 )
{
	CHECKPTR( pErc22, NULLP );
	return (GB28_DATA_AFN0E_ERC22_UP_ARRAY2*)(&pErc22->_byDBArrayStartAddr + (DWORD)sizeof(GB28_DATA_AFN0E_ERC22_UP_ARRAY1)*pErc22->byDBMPCnt);
}

//增加ERC
BOOL AddERC( GB28_DATA_SHELL_BASE *pShBaseUp, EVENT_TYPE et )
{
	DATA_TYPE_ERC_UNION dteUnionUp;
	CHECKPTR( pShBaseUp, FALSE );
	switch( ERC_VALUE(et) )
	{
	case ERC0://
		dteUnionUp.pERC0Up = (GB28_DATA_AFN0E_ERC0_UP*)Data( pShBaseUp );
		dteUnionUp.pERC0Up->base.byERC = 0;
		dteUnionUp.pERC0Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC0_UP) - 2;
		break;
	case ERC1:
		dteUnionUp.pERC1Up = (GB28_DATA_AFN0E_ERC1_UP*)Data( pShBaseUp );
		dteUnionUp.pERC1Up->base.byERC = 1;
		dteUnionUp.pERC1Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC1_UP) - 2;
		break;
	case ERC2:
		dteUnionUp.pERC2Up = (GB28_DATA_AFN0E_ERC2_UP*)Data( pShBaseUp );
		dteUnionUp.pERC2Up->base.byERC = 2;
		dteUnionUp.pERC2Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC2_UP) - 2;
		break;
	case ERC3:
		dteUnionUp.pERC3Up = (GB28_DATA_AFN0E_ERC3_UP*)Data( pShBaseUp );
		dteUnionUp.pERC3Up->base.byERC = 3;
//		dteUnionUp.pERC3Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC3_UP) - 2; 需要单独计算赋值
		break;
	case ERC4:
		dteUnionUp.pERC4Up = (GB28_DATA_AFN0E_ERC4_UP*)Data( pShBaseUp );
		dteUnionUp.pERC4Up->base.byERC = 4;
		dteUnionUp.pERC4Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC4_UP) - 2;
		break;
	case ERC5:
		dteUnionUp.pERC5Up = (GB28_DATA_AFN0E_ERC5_UP*)Data( pShBaseUp );
		dteUnionUp.pERC5Up->base.byERC = 5;
		dteUnionUp.pERC5Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC5_UP) - 2;
		break;
	case ERC6:
		dteUnionUp.pERC6Up = (GB28_DATA_AFN0E_ERC6_UP*)Data( pShBaseUp );
		dteUnionUp.pERC6Up->base.byERC = 6;
		dteUnionUp.pERC6Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC6_UP) - 2;
		break;
	case ERC7:
		dteUnionUp.pERC7Up = (GB28_DATA_AFN0E_ERC7_UP*)Data( pShBaseUp );
		dteUnionUp.pERC7Up->base.byERC = 7;
		dteUnionUp.pERC7Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC7_UP) - 2;
		break;
	case ERC8:
		dteUnionUp.pERC8Up = (GB28_DATA_AFN0E_ERC8_UP*)Data( pShBaseUp );
		dteUnionUp.pERC8Up->base.byERC = 8;
		dteUnionUp.pERC8Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC8_UP) - 2;
		break;
	case ERC9:
		dteUnionUp.pERC9Up = (GB28_DATA_AFN0E_ERC9_UP*)Data( pShBaseUp );
		dteUnionUp.pERC9Up->base.byERC = 9;
		dteUnionUp.pERC9Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC9_UP) - 2;
		break;
	case ERC10:
		dteUnionUp.pERC10Up = (GB28_DATA_AFN0E_ERC10_UP*)Data( pShBaseUp );
		dteUnionUp.pERC10Up->base.byERC = 10;
		dteUnionUp.pERC10Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC10_UP) - 2;
		break;
	case ERC11:
		dteUnionUp.pERC11Up = (GB28_DATA_AFN0E_ERC11_UP*)Data( pShBaseUp );
		dteUnionUp.pERC11Up->base.byERC = 11;
		dteUnionUp.pERC11Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC11_UP) - 2;
		break;
	case ERC12:
		dteUnionUp.pERC12Up = (GB28_DATA_AFN0E_ERC12_UP*)Data( pShBaseUp );
		dteUnionUp.pERC12Up->base.byERC = 12;
		dteUnionUp.pERC12Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC12_UP) - 2;
		break;
	case ERC13:
		dteUnionUp.pERC13Up = (GB28_DATA_AFN0E_ERC13_UP*)Data( pShBaseUp );
		dteUnionUp.pERC13Up->base.byERC = 13;
		dteUnionUp.pERC13Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC13_UP) - 2;
		break;
	case ERC14:
		dteUnionUp.pERC14Up = (GB28_DATA_AFN0E_ERC14_UP*)Data( pShBaseUp );
		dteUnionUp.pERC14Up->base.byERC = 14;
		dteUnionUp.pERC14Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC14_UP) - 2;
		break;
	case ERC15: //GB28_DATA_TYPE_05 和 GB28_DATA_TYPE_06 大小是一样的
		dteUnionUp.pERC15DYUp = (GB28_DATA_AFN0E_ERC15_DY_UP*)Data( pShBaseUp );
		dteUnionUp.pERC15DYUp->base.byERC = 15;
		dteUnionUp.pERC15DYUp->base.byLe = sizeof(GB28_DATA_AFN0E_ERC15_DY_UP) - 2;
		break;
	case ERC16:
		dteUnionUp.pERC16Up = (GB28_DATA_AFN0E_ERC16_UP*)Data( pShBaseUp );
		dteUnionUp.pERC16Up->base.byERC = 16;
		dteUnionUp.pERC16Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC16_UP) - 2;
		break;
	case ERC17:
		dteUnionUp.pERC17Up = (GB28_DATA_AFN0E_ERC17_UP*)Data( pShBaseUp );
		dteUnionUp.pERC17Up->base.byERC = 17;
		dteUnionUp.pERC17Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC17_UP) - 2;
		break;
#if(MAX_CAP_NUM)
	case ERC18:
		dteUnionUp.pERC18Up = (GB28_DATA_AFN0E_ERC18_UP*)Data( pShBaseUp );
		dteUnionUp.pERC18Up->base.byERC = 18;
		dteUnionUp.pERC18Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC18_UP) - 2;
		break;
#endif//#if(MAX_CAP_NUM)
	case ERC19:
		dteUnionUp.pERC19Up = (GB28_DATA_AFN0E_ERC19_UP*)Data( pShBaseUp );
		dteUnionUp.pERC19Up->base.byERC = 19;
		dteUnionUp.pERC19Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC19_UP) - 2;
		break;
	case ERC20:
		dteUnionUp.pERC20Up = (GB28_DATA_AFN0E_ERC20_UP*)Data( pShBaseUp );
		dteUnionUp.pERC20Up->base.byERC = 20;
		dteUnionUp.pERC20Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC20_UP) - 2;
		break;
	case ERC21:
		dteUnionUp.pERC21Up = (GB28_DATA_AFN0E_ERC21_UP*)Data( pShBaseUp );
		dteUnionUp.pERC21Up->base.byERC = 21;
		dteUnionUp.pERC21Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC21_UP) - 2;
		break;
	case ERC22:
		dteUnionUp.pERC22Up = (GB28_DATA_AFN0E_ERC22_UP*)Data( pShBaseUp );
		dteUnionUp.pERC22Up->base.byERC = 22;
//		dteUnionUp.pERC22Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC22_UP) - 2 - sizeof(BYTE)
//							+ sizeof(GB28_DATA_AFN0E_ERC22_UP_ARRAY1)*dteUnionUp.pERC22Up->byDBMPCnt
//							+ sizeof(GB28_DATA_AFN0E_ERC22_UP_ARRAY2)*(*GetERC22CZMPCntPtr(dteUnionUp.pERC22Up) ) + sizeof(BYTE);
		break;
	case ERC23:
		dteUnionUp.pERC23Up = (GB28_DATA_AFN0E_ERC23_UP*)Data( pShBaseUp );
		dteUnionUp.pERC23Up->base.byERC = 23;
		dteUnionUp.pERC23Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC23_UP) - 2;
		break;
	case ERC24:
		dteUnionUp.pERC24Up = (GB28_DATA_AFN0E_ERC24_UP*)Data( pShBaseUp );
		dteUnionUp.pERC24Up->base.byERC = 24;
		dteUnionUp.pERC24Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC24_UP) - 2;
		break;
	case ERC25:
		dteUnionUp.pERC25Up = (GB28_DATA_AFN0E_ERC25_UP*)Data( pShBaseUp );
		dteUnionUp.pERC25Up->base.byERC = 25;
		dteUnionUp.pERC25Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC25_UP) - 2;
		break;
	case ERC26:
		dteUnionUp.pERC26Up = (GB28_DATA_AFN0E_ERC26_UP*)Data( pShBaseUp );
		dteUnionUp.pERC26Up->base.byERC = 26;
		dteUnionUp.pERC26Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC26_UP) - 2;
		break;
	case ERC27:
		dteUnionUp.pERC27Up = (GB28_DATA_AFN0E_ERC27_UP*)Data( pShBaseUp );
		dteUnionUp.pERC27Up->base.byERC = 27;
		dteUnionUp.pERC27Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC27_UP) - 2;
		break;
	case ERC28:
		dteUnionUp.pERC28Up = (GB28_DATA_AFN0E_ERC28_UP*)Data( pShBaseUp );
		dteUnionUp.pERC28Up->base.byERC = 28;
		dteUnionUp.pERC28Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC28_UP) - 2;
		break;
	case ERC29:
		dteUnionUp.pERC29Up = (GB28_DATA_AFN0E_ERC29_UP*)Data( pShBaseUp );
		dteUnionUp.pERC29Up->base.byERC = 29;
		dteUnionUp.pERC29Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC29_UP) - 2;
		break;
	case ERC30:
		dteUnionUp.pERC30Up = (GB28_DATA_AFN0E_ERC30_UP*)Data( pShBaseUp );
		dteUnionUp.pERC30Up->base.byERC = 30;
		dteUnionUp.pERC30Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC30_UP) - 2;
		break;
	case ERC31:
		dteUnionUp.pERC31Up = (GB28_DATA_AFN0E_ERC31_UP*)Data( pShBaseUp );
		dteUnionUp.pERC31Up->base.byERC = 31;
		dteUnionUp.pERC31Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC31_UP) - 2;
		break;
	case ERC34:
		dteUnionUp.pERC34Up = (GB28_DATA_AFN0E_ERC34_UP*)Data( pShBaseUp );
		dteUnionUp.pERC34Up->base.byERC = 34;
		dteUnionUp.pERC34Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC34_UP) - 2;
		break;
	case ERC35:
		dteUnionUp.pERC35Up = (GB28_DATA_AFN0E_ERC35_UP*)Data( pShBaseUp );
		dteUnionUp.pERC35Up->base.byERC = 35;
//		dteUnionUp.pERC35Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC35_UP) - 2;
		break;
	case ERC32:
		dteUnionUp.pERC32Up = (GB28_DATA_AFN0E_ERC32_UP*)Data( pShBaseUp );
		dteUnionUp.pERC32Up->base.byERC = 32;
		dteUnionUp.pERC32Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC32_UP) - 2;
		break;
	case ERC33:
		dteUnionUp.pERC33Up = (GB28_DATA_AFN0E_ERC33_UP*)Data( pShBaseUp );
		dteUnionUp.pERC33Up->base.byERC = 33;
		dteUnionUp.pERC33Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC33_UP) - 2;
		break;
#if(MUSER == MAR_JIANG_SU)
	case ERC36:
		dteUnionUp.pERC36Up = (GB28_DATA_AFN0E_ERC36_UP*)Data( pShBaseUp );
		dteUnionUp.pERC36Up->base.byERC = 36;
		dteUnionUp.pERC36Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC36_UP) - 2;
		break;
#endif
	case ERC37:
		dteUnionUp.pERC37Up = (GB28_DATA_AFN0E_ERC37_UP*)Data( pShBaseUp );
		dteUnionUp.pERC37Up->base.byERC = 37;
		dteUnionUp.pERC37Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC37_UP) - 2;
		break;
	case ERC38:
		dteUnionUp.pERC38Up = (GB28_DATA_AFN0E_ERC38_UP*)Data( pShBaseUp );
		dteUnionUp.pERC38Up->base.byERC = 38;
		dteUnionUp.pERC38Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC38_UP) - 2;
		break;
	case ERC39:
		dteUnionUp.pERC39Up = (GB28_DATA_AFN0E_ERC39_UP*)Data( pShBaseUp );
		dteUnionUp.pERC39Up->base.byERC = 39;
		dteUnionUp.pERC39Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC39_UP) - 2;
		break;
	case ERC40:
		dteUnionUp.pERC40Up = (GB28_DATA_AFN0E_ERC40_UP*)Data( pShBaseUp );
		dteUnionUp.pERC40Up->base.byERC = 40;
		dteUnionUp.pERC40Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC40_UP) - 2;
		break;
	case ERC41:
		dteUnionUp.pERC41Up = (GB28_DATA_AFN0E_ERC41_UP*)Data( pShBaseUp );
		dteUnionUp.pERC41Up->byERCNo = 41;
		dteUnionUp.pERC41Up->byERCLen = sizeof(GB28_DATA_AFN0E_ERC41_UP) - 2;
		break;
	case ERC45://zdzh
		dteUnionUp.pERC45Up = (GB28_DATA_AFN0E_ERC45_UP*)Data( pShBaseUp );
		dteUnionUp.pERC45Up->base.byERC = 45;
		dteUnionUp.pERC45Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC45_UP) - 2;
		break;
#if(MUSER == MAR_AN_HUI)
	case ERC52:
		dteUnionUp.pERC52Up = (GB28_DATA_AFN0E_ERC52_UP*)Data( pShBaseUp );
		dteUnionUp.pERC52Up->base.byERC = 52;
		dteUnionUp.pERC52Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC52_UP) - 2;
		break;
	case ERC51:
		dteUnionUp.pERC51Up = (GB28_DATA_AFN0E_ERC51_UP*)Data( pShBaseUp );
		dteUnionUp.pERC51Up->base.byERC = 51;
		dteUnionUp.pERC51Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC51_UP) - 2;
		break;
#endif
#if(MUSER==MAR_ZHE_JIANG)
	case ERC51:
		dteUnionUp.pERC51Up = (GB28_DATA_AFN0E_ERC51_UP*)Data( pShBaseUp );
		dteUnionUp.pERC51Up->base.byERC = 51;
		dteUnionUp.pERC51Up->base.byLe = sizeof(GB28_DATA_AFN0E_ERC51_UP) - 2;
		break;
#endif 
	default:
		Trace( "未定义结构 AddERC ERC%d", et );
		return FALSE;
	}
	return TRUE;
}
//ERC下移
void MoveNextERC( GB28_DATA_SHELL_BASE *pShBaseUp, EVENT_TYPE et )
{
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pCursor = (void*)( (DWORD)pShBaseUp->_pCursor
					+ GetERCSize( pShBaseUp, et, 0 ) );
}
DWORD GetERCSize(  GB28_DATA_SHELL_BASE *pShBaseUp, EVENT_TYPE et, BYTE byMax )
{
	DATA_TYPE_ERC_UNION dteUnionUp;
	CHECKPTR( pShBaseUp, 0 );
	switch( ERC_VALUE(et) )
	{
	case ERC0:	return sizeof(GB28_DATA_AFN0E_ERC0_UP);
	case ERC1:	return sizeof(GB28_DATA_AFN0E_ERC1_UP);
	case ERC2:	return sizeof(GB28_DATA_AFN0E_ERC2_UP);
	case ERC3:
		if ( byMax ) 
		{
			return sizeof(TGBEvent2);
		}
		dteUnionUp.pERC3Up = (GB28_DATA_AFN0E_ERC3_UP*)Data(pShBaseUp);
		return dteUnionUp.pERCBase->byLe + 2;
	case ERC4:	return sizeof(GB28_DATA_AFN0E_ERC4_UP);
	case ERC5:	return sizeof(GB28_DATA_AFN0E_ERC5_UP);
	case ERC6:	return sizeof(GB28_DATA_AFN0E_ERC6_UP);
	case ERC7:	return sizeof(GB28_DATA_AFN0E_ERC7_UP);
	case ERC8:	return sizeof(GB28_DATA_AFN0E_ERC8_UP);
	case ERC9:	return sizeof(GB28_DATA_AFN0E_ERC9_UP);
	case ERC10:	return sizeof(GB28_DATA_AFN0E_ERC10_UP);
	case ERC11:	return sizeof(GB28_DATA_AFN0E_ERC11_UP);
	case ERC12:	return sizeof(GB28_DATA_AFN0E_ERC12_UP);
	case ERC13:	return sizeof(GB28_DATA_AFN0E_ERC13_UP);
	case ERC14:	
		return sizeof(GB28_DATA_AFN0E_ERC14_UP);
	case ERC15:	return sizeof(GB28_DATA_AFN0E_ERC15_DY_UP);
	case ERC16:	return sizeof(GB28_DATA_AFN0E_ERC16_UP);
	case ERC17:	return sizeof(GB28_DATA_AFN0E_ERC17_UP);
#if(MAX_CAP_NUM)
	case ERC18:	return sizeof(GB28_DATA_AFN0E_ERC18_UP);
#endif//#if(MAX_CAP_NUM)
	case ERC19:	return sizeof(GB28_DATA_AFN0E_ERC19_UP);
	case ERC20:	return sizeof(GB28_DATA_AFN0E_ERC20_UP);
	case ERC21:	return sizeof(GB28_DATA_AFN0E_ERC21_UP);
	case ERC22:	
		if ( byMax ) 
		{
			return sizeof(TGBEvent2);
		}
		dteUnionUp.pERC22Up = (GB28_DATA_AFN0E_ERC22_UP*)Data(pShBaseUp);
		return dteUnionUp.pERCBase->byLe + 2;
	case ERC23:	return sizeof(GB28_DATA_AFN0E_ERC23_UP);
	case ERC24:	return sizeof(GB28_DATA_AFN0E_ERC24_UP);
	case ERC25:	return sizeof(GB28_DATA_AFN0E_ERC25_UP);
	case ERC26:	return sizeof(GB28_DATA_AFN0E_ERC26_UP);
	case ERC27:	return sizeof(GB28_DATA_AFN0E_ERC27_UP);
	case ERC28:	return sizeof(GB28_DATA_AFN0E_ERC28_UP);
	case ERC29:	return sizeof(GB28_DATA_AFN0E_ERC29_UP);
	case ERC30:	return sizeof(GB28_DATA_AFN0E_ERC30_UP);

	case ERC34: return sizeof(GB28_DATA_AFN0E_ERC34_UP);
		break;
	case ERC35:
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN0E_ERC35_UP)-sizeof(BYTE)+MAX_MP_NUM*sizeof(GB28_DATA_AFN0E_ERC35_UP_ARRAY);
		}
		dteUnionUp.pERC35Up = (GB28_DATA_AFN0E_ERC35_UP*)Data(pShBaseUp);
		return dteUnionUp.pERCBase->byLe + 2;

	case ERC31:	return sizeof(GB28_DATA_AFN0E_ERC31_UP);
	case ERC32:	return sizeof(GB28_DATA_AFN0E_ERC32_UP);
	case ERC33:	return sizeof(GB28_DATA_AFN0E_ERC33_UP);
#if(MUSER  == MAR_JIANG_SU)
    case ERC36: return sizeof(GB28_DATA_AFN0E_ERC36_UP);
#endif
	case ERC37:	return sizeof(GB28_DATA_AFN0E_ERC37_UP);
	case ERC38:	return sizeof(GB28_DATA_AFN0E_ERC38_UP);
	case ERC39:	return sizeof(GB28_DATA_AFN0E_ERC39_UP);
	case ERC40:	return sizeof(GB28_DATA_AFN0E_ERC40_UP);
	case ERC41:	return sizeof(GB28_DATA_AFN0E_ERC41_UP);
	case ERC45: return sizeof(GB28_DATA_AFN0E_ERC45_UP);//zdzh wbw add 140716

#if(MUSER  == MAR_AN_HUI)
    case ERC52: return sizeof(GB28_DATA_AFN0E_ERC52_UP);
    case ERC51: return sizeof(GB28_DATA_AFN0E_ERC51_UP);
#endif
#if(MUSER==MAR_ZHE_JIANG)
	case ERC51: return sizeof(GB28_DATA_AFN0E_ERC51_UP);
#endif		
	default:
		Trace( "未定义结构 GetERCSize ERC%d", et );
		break;
	}
	return 1;
}
//afn0E下行报文移动当前指针
void MoveNextAfn0Edwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft )
{
	CHECKPTR0( pShBaseDwn );
	switch( ft )
	{
	case FT_F1:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0E_F1_DWN) );
		break;
	case FT_F2:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0E_F2_DWN) );
		break;
	case FT_F3://zdzh
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
			        + sizeof(GB28_DATA_AFN0E_F3_DWN) );
		break;
	default:
		pShBaseDwn->_pCursor = pShBaseDwn->_pDataEnd; //下行结束,
		Trace( "未定义结构 MoveNextAfn0Edwn ERC%d", ft );
		break;
	}
}
//afn0E上行报文移动当前指针,移动到事件记录首地址
void MoveNextAfn0Eup( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pCursor = (void*)( (DWORD)pShBaseUp->_pCursor
					+ GetAfn0EFnSize( pShBaseUp, ft ) );
}
DWORD GetAfn0EFnSize( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
	CHECKPTR( pShBaseUp, 0 );
	switch( ft )
	{
	case FT_F1:		return sizeof(GB28_DATA_AFN0E_F1_UP) - sizeof(BYTE);
	case FT_F2:		return sizeof(GB28_DATA_AFN0E_F2_UP) - sizeof(BYTE);
	case FT_F3:     return sizeof(GB28_DATA_AFN0E_F3_UP) - sizeof(BYTE);//zdzh
	default:
		//上行保持pShBase->_pCursor不变
		Trace( "未定义结构 GetAfn0EFnSize ERC%d", ft );
		break;
	}
	return 0;
}
//处理AFN0E请求
void DealAfn0E( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN0E_UNION_DWN dtUnionDwn;
	Fn_TYPE FnArray[8];
	WORD pnArray[64];
	DWORD FnCnt, pnCnt;
	BYTE FnI, pnI;
	BYTE byInd, byCnt;
	TGBEvent2 event;
	BYTE byStartPtr;	//开始读指针
	BYTE byERVCnt=0,byERCType=0;//zdzh
	TGB2008	*p = (TGB2008*)GethApp();
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN0E_UNION_UP dtUnionUp;
	DATA_TYPE_ERC_UNION ercUnionUp;
	GB28_DATA_SHELL_BASE shBaseUp; 
	
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0E ) )
	{
		return;
	}
	//组上行帧
	if ( WR_OK != SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0E, pAfnBaseDwn ) )
	{//1、0E如果无需回答则不必处理，直接返回； 2、出现错误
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
					Trace("AFN0E严重错误无法继续.Dwn[%x], Up[%x]", Data(&shBaseDwn), Data(&shBaseUp) );
					return;
				}
				//组上行帧
				AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], pnArray[pnI], GetAfn0EFnSize(&shBaseUp, FnArray[FnI]) );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_0E, FnArray[FnI] );
				switch( FnArray[FnI] ) 
				{
				case FT_F1:
				case FT_F2:
					//主站下发参数
					dtUnionDwn.pAfn0EF1dwn = (GB28_DATA_AFN0E_F1_DWN*)Data( &shBaseDwn );

					dtUnionUp.pAfn0EF1up = (GB28_DATA_AFN0E_F1_UP*)Data( &shBaseUp );
					dtUnionUp.pAfn0EF1up->byEC1 = GetEventEC( 1 );
					dtUnionUp.pAfn0EF1up->byEC2 = GetEventEC( 0 );
#if(MUSER == MAR_SI_CHUAN)//zs 14.6.23 四川修改
					if (FnArray[FnI] == FT_F1)
					{
						if ((dtUnionUp.pAfn0EF1up->byEC1==0) ||
							((dtUnionUp.pAfn0EF1up->byEC1!=0) && (dtUnionDwn.pAfn0EF1dwn->byPm >= dtUnionUp.pAfn0EF1up->byEC1)))
						{
							if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) )
							{
								AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
								MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
								goto ENDWHILE;
							}
						}					
					}
					if (FnArray[FnI] == FT_F2)
					{
						if ((dtUnionUp.pAfn0EF1up->byEC2==0) ||
							((dtUnionUp.pAfn0EF1up->byEC2!=0) && (dtUnionDwn.pAfn0EF1dwn->byPm >= dtUnionUp.pAfn0EF1up->byEC2)))
						{
							if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) )
							{
								AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
								MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
								goto ENDWHILE;
							}
						}					
					}
#endif
					byStartPtr = dtUnionDwn.pAfn0EF1dwn->byPm;
					dtUnionUp.pAfn0EF1up->byPm = byStartPtr;
					dtUnionUp.pAfn0EF1up->byPn = byStartPtr; //先赋值开始指针
					MoveNextAfn0Eup( &shBaseUp, FnArray[FnI] ); //移动到事件首地址
//					if ( dtUnionDwn.pAfn0EF1dwn->byPn == dtUnionDwn.pAfn0EF1dwn->byPm 
//						&& dtUnionDwn.pAfn0EF1dwn->byPm == 0 ) 
//					{//取未读的事件
//						if ( !ReadEvent( (BYTE)(FT_F2-FnArray[FnI]), &event, &dtUnionUp.pAfn0EF1up->byPm ) )
//						{//没有最新事件
//							if ( FnArray[FnI] == FT_F1 ) 
//							{
//								dtUnionUp.pAfn0EF1up->byPm = dtUnionUp.pAfn0EF1up->byEC1;
//							}
//							else
//							{
//								dtUnionUp.pAfn0EF1up->byPm = dtUnionUp.pAfn0EF1up->byEC2;
//							}
//						}
//						byStartPtr = dtUnionUp.pAfn0EF1up->byPm;
//						if ( FnArray[FnI] == FT_F1 ) 
//						{
//							byCnt = dtUnionUp.pAfn0EF1up->byEC1 - byStartPtr + 1;
//						}
//						else
//						{
//							byCnt = dtUnionUp.pAfn0EF1up->byEC2 - byStartPtr + 1;
//						}
//					}
//					else
					{//按照下发指定的指针读
						if ( dtUnionDwn.pAfn0EF1dwn->byPn >= dtUnionDwn.pAfn0EF1dwn->byPm ) 
						{
							byCnt = dtUnionDwn.pAfn0EF1dwn->byPn - dtUnionDwn.pAfn0EF1dwn->byPm;
						}
						else
						{
							byCnt = 256 + dtUnionDwn.pAfn0EF1dwn->byPn - dtUnionDwn.pAfn0EF1dwn->byPm;
						}
					}
					for( byInd=0; byInd<byCnt; ++byInd )
					{//不使用byInd=byStartPtr;byInd<byCnt+byStartPtr; 防止超255
						if ( !ReadHisEvent( (BYTE)(FT_F2-FnArray[FnI]), (BYTE)(byInd+byStartPtr), &event ) )
						{
							break;
						}
						if ( !GB28BufIsEnough( &shBaseUp, GetERCSize( &shBaseUp, event.byERC, 1 ) ) ) 
						{//缓冲区不足
							//修改本帧的Pn
							dtUnionUp.pAfn0EF1up->byPn = byInd + byStartPtr;
							AddEC( pAfnBaseDwn, &shBaseUp );
							AddTp( pAfnBaseDwn,  &shBaseUp );
							Add(  &shBaseUp , ATE_TAIL, FT_NUL );
							//使用下一个缓冲区重新组帧
							_SmockWrite(  &afnBaseUp, &shBaseUp, FO_MID );
							MoveFirst(  &shBaseUp  );
							AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], pnArray[pnI], GetAfn0EFnSize(&shBaseUp, FnArray[FnI]) );
							MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
							Add( &shBaseUp, AT_AFN_0E, FnArray[FnI] );
							dtUnionUp.pAfn0EF1up = (GB28_DATA_AFN0E_F1_UP*)Data( &shBaseUp );
							dtUnionUp.pAfn0EF1up->byPm = byInd + byStartPtr;
							MoveNextAfn0Eup( &shBaseUp, FnArray[FnI] ); //移动到事件首地址
						}
						//增加事件
						if ( !AddERC( &shBaseUp, event.byERC ) )
						{
							break;
						}
						ercUnionUp.pERCBase = (GB28_DATA_AFN0E_ERC_BASE_UP*)Data( &shBaseUp );
						memcpy( ercUnionUp.pERCBase, &event, event.byLen+2 );
						MoveNextERC( &shBaseUp, event.byERC );
					}//for
					dtUnionUp.pAfn0EF1up->byPn = byInd + byStartPtr;
					break;
#if FUNC_POWERDWNCHK || FUNC_METEREVENT//zdzh
				case FT_F3://zdzh
					dtUnionDwn.pAfn0EF3dwn = (GB28_DATA_AFN0E_F3_DWN*)Data(&shBaseDwn);
					dtUnionUp.pAfn0EF3up = (GB28_DATA_AFN0E_F3_UP*)Data(&shBaseUp);
					dtUnionUp.pAfn0EF3up->byERCNum = 0;
					if( ReadSpecialEveCnt( dtUnionDwn.pAfn0EF3dwn->byERC, &byERVCnt ) )
					{
						if( dtUnionDwn.pAfn0EF3dwn->byCnt>byERVCnt||(dtUnionDwn.pAfn0EF3dwn->byCnt==0) )
							dtUnionUp.pAfn0EF3up->byERCNum = byERVCnt;
						else
							dtUnionUp.pAfn0EF3up->byERCNum = dtUnionDwn.pAfn0EF3dwn->byCnt;
					}
					else
					{
						MoveNextAfn0Eup( &shBaseUp, FnArray[FnI] ); //移动到事件首地址
						break;
					}
					MoveNextAfn0Eup( &shBaseUp, FnArray[FnI] ); //移动到事件首地址
					for( byInd=0; byInd<dtUnionUp.pAfn0EF3up->byERCNum; byInd++ )
					{
						if( !ReadGivenEvent(dtUnionDwn.pAfn0EF3dwn->byERC,dtUnionUp.pAfn0EF3up->byERCNum-byInd-1,&event) )
							break;
						if( !AddERC( &shBaseUp, event.byERC ) )
							break;
						ercUnionUp.pERCBase = (GB28_DATA_AFN0E_ERC_BASE_UP*)Data(&shBaseUp);
						memcpy(ercUnionUp.pERCBase,&event,event.byLen+2);
						MoveNextERC(&shBaseUp,event.byERC);
					}
					break;
#endif
				default:
					MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Trace( "未知Fn处理，AFN0E F%d", FnArray[FnI] );
					goto ENDWHILE;
				}//switch
				if ( !MoveNext( &shBaseDwn, AT_AFN_0E, FnArray[FnI] ) )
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
