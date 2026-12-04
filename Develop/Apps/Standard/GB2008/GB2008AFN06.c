#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN06.h"
#include "GB2008.h"
#include "GB2008Funs.h"
#include "ESAMFuns.h"
#include "../../Develop/Apps/Standard/Router/ZbDef.h"
extern BOOL IsByCLL(DWORD dwAddr,WORD wAddrEx);
extern BOOL IsNeedCllAddr(void);
extern void CheckCllAddr(DWORD dwAddr,WORD wAddrEx,DWORD* pdwOAddr,WORD* pwOAddrEx);
extern BYTE TxAfn13_F1(DWORD dwDAddr,WORD wDAddEx, BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen);
extern BYTE TxAfn02_F1(DWORD dwDAddr,WORD wDAddEx,BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen);
extern void DealCllRx(BYTE* pRx,BYTE byLen);
extern BYTE stopZBPort(void);
extern void ResumeZBPort(BYTE byZBStatus);
//.#include "../../Develop/Apps/Standard/Router/RouterDrv.h"
#if(!__arm)
#pragma pack(1)
#endif

typedef struct _T645Fm {
	BYTE	byS68;		//起始68字符
	DWORD dwAddr;		//地址
	WORD wAddEx;		//扩展地址
	BYTE byE68;			//结束68字符
	BYTE byCtrl;		//控制字
	BYTE byDLen;		//数据域长度
}PACK T645Fm;

#if(!__arm)
#pragma pack()
#endif

DWORD AFN06_INITTTIME=0;
static DWORD GetAfn06FnSize( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft, BYTE byMax );
extern BOOL TSend_Data( BYTE *buf, DWORD dwSize );
extern DWORD TRecv_Data( BYTE *rBuf, DWORD dwSize,DWORD dwRxTimeOut ,BYTE byType);
static WORD wTimerIndex = 0; //当前任务号索引
static WORD GetMPNoByMeterNo(DWORD dwAddr,WORD wAddrEx);

static FN_LEN s_FnLen[]=
{
	{FT_F1, sizeof(GB28_DATA_AFN06_F1)}, 
	{FT_F2, sizeof(GB28_DATA_AFN06_F2)}, 
	{FT_F5, sizeof(GB28_DATA_AFN06_F5_UP)}, 
	//FT_F7, sizeof(GB28_DATA_AFN06_F7_UP)}, 
	//{FT_F9, sizeof(GB28_DATA_AFN06_F9_UP)}, 
	//{FT_F10, sizeof(GB28_DATA_AFN06_F10_UP)},
	
	{FT_F11, sizeof(GB28_DATA_AFN06_F11_UP)},
	{FT_F12, INVALID_LEN}, 
	{FT_F13, sizeof(GB28_DATA_AFN06_F13_UP)}, 
	{FT_F14, INVALID_LEN}, 
	{FT_F15, sizeof(GB28_DATA_AFN06_F15_UP)}, 
	{FT_F16, INVALID_LEN}, 
	{FT_F17, sizeof(GB28_DATA_AFN06_F17_UP)}, 
	{FT_F18, sizeof(GB28_DATA_AFN06_F18_UP)}, 
	{FT_F19, INVALID_LEN}, 
	{FT_F20, INVALID_LEN}, 
	{FT_F21, INVALID_LEN},
	{FT_F133, sizeof(GB28_DATA_AFN06_F133)}, 
	{FT_F134, sizeof(GB28_DATA_AFN06_F133)}, 
	
};
DWORD GetAfn06FnSize( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft, BYTE byMax )
{
DWORD dwInd;

	CHECKPTR( pShBase, 0 );

	for ( dwInd=0; dwInd<ArraySize(s_FnLen); ++dwInd )
	{
		if( ft==s_FnLen[dwInd].Fn )
		{

			if (s_FnLen[dwInd].wLen != INVALID_LEN )
				return s_FnLen[dwInd].wLen;
			break;
		}
	}
	if ( dwInd == ArraySize(s_FnLen))
	{//
		if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
		{//下行
			pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
		}
		//上行保持pShBase->_pCursor不变
		return 0;
	}
	//需特殊处理的
	if( ft==FT_F12 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN06_F12_UP)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN06_FN_ARRAY)*16;
		}
		return sizeof(GB28_DATA_AFN06_F12_UP)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN06_FN_ARRAY)*(((GB28_DATA_AFN06_F12_UP*)Data(pShBase))->wLen);
	}

	if( ft==FT_F14 )
	{
// 		if ( byMax ) 
// 		{
// 			return sizeof(GB28_DATA_AFN06_F14_UP)-sizeof(BYTE)
// 					+ sizeof(GB28_DATA_AFN06_FN_ARRAY)*16;
// 		}
// 		return sizeof(GB28_DATA_AFN06_F14_UP)-sizeof(BYTE)
// 					+ sizeof(GB28_DATA_AFN06_FN_ARRAY)*(((GB28_DATA_AFN06_F13_UP*)Data(pShBase))->wLen);
	}
	return 0;
}

//移动当前指针
void MoveNextAfn06( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ GetAfn06FnSize( pShBase, ft, 0 ) );
}
// DWORD GetAfn06FnSize( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft, BYTE byMax )
// {
// 
// 	DATA_TYPE_AFN06_UNION dtuDwn;
// 
// 	CHECKPTR( pShBase, 0 );
// 	if ( pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR ) 
// 	{//上行
// 		switch( ft )
// 		{
// 		case FT_F1:	return sizeof(GB28_DATA_AFN06_F1);
// 		case FT_F2:	return sizeof(GB28_DATA_AFN06_F2);
// 
// 		case FT_F5:		return sizeof(GB28_DATA_AFN06_F5_UP);
// 		case FT_F7:		return sizeof(GB28_DATA_AFN06_F7_UP);
// 		case FT_F9:		return sizeof(GB28_DATA_AFN06_F9_UP);
// 		case FT_F10:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 
// 		case FT_F11:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F12:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F13:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F14:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F15:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F16:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F17:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F18:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 		case FT_F19:	return sizeof(GB28_DATA_AFN06_F10_UP);
// 
// 
// 		case FT_F133:
// 		case FT_F134:	return sizeof(GB28_DATA_AFN06_F133);
// 		default:
// 			if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
// 			{//下行
// 				pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
// 			}
// 			//上行保持pShBase->_pCursor不变
// 			Trace( "未定义结构 GetAfn06FnSize F%d", ft );
// 			return 0;
// 		}
// 	}
// 	else
// 	{//下行
// 		switch( ft )
// 		{
// 		case FT_F1:	return sizeof(GB28_DATA_AFN06_F1);
// 		case FT_F2:	return sizeof(GB28_DATA_AFN06_F2);
// 
// 		case FT_F5:		return 0;
// 		case FT_F6:		return sizeof(GB28_DATA_AFN06_F6_DWN);
// 		case FT_F7:		return sizeof(GB28_DATA_AFN06_F7_DWN);
// 		case FT_F8:		
// 			dtuDwn.pAfn06F8dwn = (GB28_DATA_AFN06_F8_DWN*)Data( pShBase );
// 			return sizeof(GB28_DATA_AFN06_F8_DWN) - sizeof(BYTE) + dtuDwn.pAfn06F8dwn->wLen;
// 		case FT_F9:		return sizeof(GB28_DATA_AFN06_F9_DWN);
// 		case FT_F10:	return sizeof(GB28_DATA_AFN06_F10_DWN);
// 
// 		case FT_F133:
// 		case FT_F134:	return sizeof(GB28_DATA_AFN06_F133);
// 		default:
// 			if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
// 			{//下行
// 				pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
// 			}
// 			//上行保持pShBase->_pCursor不变
// 			Trace( "未定义结构 GetAfn06FnSize F%d", ft );
// 			return 0;
// 		}
// 	}
// 	return 0;
// }
//处理AFN06请求
void DealAfn06( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN06_UNION dtuDwn;

	TGB2008	*p = (TGB2008*)GethApp();
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN06_UNION dtuUp;
	DATA_TYPE_AFN06_UNION_ARRAY dtuArry; 
//#if( FUN_ESAM&&!MOS_MSVC )
	DATA_TYPE_AFN00_UNION dtu00Up;
//#endif 
	GB28_DATA_SHELL_BASE shBaseUp; 
	FLAG_ARRAY_UNION uValue={0};
	DWORD dwInd=0;
	WORD wReportLen = 0;
	BYTE *byArray=p->EsamArray;
	BYTE *byArray_Rx=p->EsamArrayEx;
	TTime tTime;
	TSysCfg *pSysCfg= &gSysCfg;
	TSysCfgEx *pSysCfgEx=&gSysCfgEx;
	WORD wI=0;
	CHECKPTR0( pAfnBaseDwn );
	SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_06 );
	MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
	switch( GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) )
	{
/*	case FT_F1://身份认证请求
		//主站下发参数
		dtuDwn.pAfn06F1 = (GB28_DATA_AFN06_F1*)Data( &shBaseDwn );

		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, GetAfn06FnSize(&shBaseUp, FT_F2, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F2 );
		dtuUp.pAfn06F2 = (GB28_DATA_AFN06_F2*)Data( &shBaseUp );

		if ( GB28CheckPassWord( pAfnBaseDwn, PW(pAfnBaseDwn)->szPW, NULLP, NULLP ) ) 
		{//密码正确
			sys_COMUserPswdWrite( BIT2, (char*)dtuDwn.pAfn06F1->byReqKey );
			memcpy( dtuUp.pAfn06F2->byRespKey, dtuDwn.pAfn06F1->byReqKey, sizeof(GB28_DATA_AFN06_F2) );
		}
		MoveNext( &shBaseUp, AT_AFN_06, FT_F2 );
		break;
*/
	case FT_F5://取终端随机数
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F5, 0, GetAfn06FnSize(&shBaseUp, FT_F5, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F5 );
		dtuUp.pAfn06F5up = (GB28_DATA_AFN06_F5_UP*)Data( &shBaseUp );
	//	ESAM_GetSerialNo(dtuUp.pAfn06F5up->byRegKey);
	//	ESAM_GetRandom( dtuUp.pAfn06F5up->bySRandNum );
		TESAM_GetRandom(dtuUp.pAfn06F5up->bySRandNum);
		//.InversionBuf( sizeof(dtuUp.pAfn06F5up->byRegKey), dtuUp.pAfn06F5up->byRegKey );
		//.InversionBuf( sizeof(dtuUp.pAfn06F5up->bySRandNum), dtuUp.pAfn06F5up->bySRandNum );
		MoveNext( &shBaseUp, AT_AFN_06, FT_F5 );
		break;
	/*
	case FT_F6: //公钥验证
		dtuDwn.pAfn06F6dwn = (GB28_DATA_AFN06_F6_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		//组上行报文
		InversionBuf( sizeof(dtuDwn.pAfn06F6dwn->byMRandNum), dtuDwn.pAfn06F6dwn->byMRandNum );
		InversionBuf( sizeof(dtuDwn.pAfn06F6dwn->byDataSign), dtuDwn.pAfn06F6dwn->byDataSign );
		dwInd = ESAM_PKeyVerify(dtuDwn.pAfn06F6dwn->byPKeyType,dtuDwn.pAfn06F6dwn->byMRandNum, 
								dtuDwn.pAfn06F6dwn->byDataSign);
		if ( dwInd == 0x9000 )
		{//验证正确
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else
		{//验证错误
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memcpy( dtu00Up.pAfn00F4->byErrData, &dwInd, 2 );
			memset( &dtu00Up.pAfn00F4->byErrData[2], 0xFF, sizeof(dtu00Up.pAfn00F4->byErrData)-2 );
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
	case FT_F7://密钥更新请求
		dtuDwn.pAfn06F7dwn = (GB28_DATA_AFN06_F7_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F7, 0, GetAfn06FnSize(&shBaseUp, FT_F7, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F7 );
		dtuUp.pAfn06F7up = (GB28_DATA_AFN06_F7_UP*)Data( &shBaseUp );
		dtuUp.pAfn06F7up->byType = dtuDwn.pAfn06F7dwn->byType;
		ESAM_GetSerialNo( dtuUp.pAfn06F7up->byRegKey );
		ESAM_GetRandom( dtuUp.pAfn06F7up->bySRandNum );
		InversionBuf( sizeof(dtuUp.pAfn06F7up->byRegKey), dtuUp.pAfn06F7up->byRegKey );
		InversionBuf( sizeof(dtuUp.pAfn06F7up->bySRandNum), dtuUp.pAfn06F7up->bySRandNum );
		MoveNext( &shBaseUp, AT_AFN_06, FT_F7 );
		break;
	case FT_F8: //密钥更新
		dtuDwn.pAfn06F8dwn = (GB28_DATA_AFN06_F8_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		if (dtuDwn.pAfn06F8dwn->byType==1)
		{//主控公钥更新
			InversionBuf( 144, &dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			InversionBuf( 128, 152+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			dwInd = ESAM_MPKeyUpdate(0,&dtuDwn.pAfn06F8dwn->_byTypeDataAddr, 152+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
		}
		else if (dtuDwn.pAfn06F8dwn->byType==2)
		{//主站公钥本地更新
			InversionBuf( 144, &dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			InversionBuf( 128, 152+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			dwInd = ESAM_MPKeyUpdate(1,&dtuDwn.pAfn06F8dwn->_byTypeDataAddr, 152+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
		}
		else if (dtuDwn.pAfn06F8dwn->byType==3)
		{//主站公钥远程更新
			InversionBuf( 128, &dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			InversionBuf( 144, 128+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			InversionBuf( 128, 280+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			dwInd = ESAM_MPKeyRemoteUpdate(&dtuDwn.pAfn06F8dwn->_byTypeDataAddr, 128+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr,
				280+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr);
		}
		else if (dtuDwn.pAfn06F8dwn->byType==8)
		{//终端对称密钥更新
			InversionBuf( 128, &dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			InversionBuf( (dtuDwn.pAfn06F8dwn->wLen-264), 128+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			InversionBuf( 128, dtuDwn.pAfn06F8dwn->wLen-128+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
			dwInd = ESAM_SymKeyUpdate( &dtuDwn.pAfn06F8dwn->_byTypeDataAddr, 128+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr,
				(dtuDwn.pAfn06F8dwn->wLen-264)/32, dtuDwn.pAfn06F8dwn->wLen-128+&dtuDwn.pAfn06F8dwn->_byTypeDataAddr );
		}
		else
			dwInd = 0;
		//组上行报文
		if (dwInd==0x9000)
		{//验证正确
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else
		{//验证错误
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
			dtu00Up.pAfn00F4->byErrData[0] = LLBYTE(dwInd);
			dtu00Up.pAfn00F4->byErrData[1] = LHBYTE(dwInd);
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
	case FT_F9://终端非对称密钥注册
		dtuDwn.pAfn06F9dwn = (GB28_DATA_AFN06_F9_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F9, 0, GetAfn06FnSize(&shBaseUp, FT_F9, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F9 );
		dtuUp.pAfn06F9up = (GB28_DATA_AFN06_F9_UP*)Data( &shBaseUp );
		dtuUp.pAfn06F9up->byType = dtuDwn.pAfn06F9dwn->byType;
		
		InversionBuf( 8, dtuDwn.pAfn06F9dwn->byMRandNum );
		InversionBuf( 128, dtuDwn.pAfn06F9dwn->byDataSign );
		dwInd = ESAM_DissymKeyRegister( dtuDwn.pAfn06F9dwn->byType-2, dtuDwn.pAfn06F9dwn->byMRandNum, 
			dtuDwn.pAfn06F9dwn->byDataSign, dtuUp.pAfn06F9up->bySPKey );
		if( 0x9000 == dwInd )
		{
			InversionBuf( 256, dtuUp.pAfn06F9up->bySPKey );
			MoveNext( &shBaseUp, AT_AFN_06, FT_F9 );
		}
		else
		{//错误，回AFN00F4
			SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
			dtu00Up.pAfn00F4->byErrData[0] = LLBYTE(dwInd);
			dtu00Up.pAfn00F4->byErrData[1] = LHBYTE(dwInd);
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}			
		break;
	case FT_F10://密钥更新请求
		dtuDwn.pAfn06F10dwn = (GB28_DATA_AFN06_F10_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F10, 0, GetAfn06FnSize(&shBaseUp, FT_F10, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F10 );
		dtuUp.pAfn06F10up = (GB28_DATA_AFN06_F10_UP*)Data( &shBaseUp );
		dtuUp.pAfn06F10up->byType = dtuDwn.pAfn06F10dwn->byType;
		InversionBuf( 8, dtuDwn.pAfn06F10dwn->byMRandNum );
		memcpy( &dtuUp.pAfn06F10up->bySPKey[144], dtuDwn.pAfn06F10dwn->byMRandNum, sizeof(dtuDwn.pAfn06F10dwn->byMRandNum) );
		if (dtuDwn.pAfn06F10dwn->byType==5||dtuDwn.pAfn06F10dwn->byType==6)
		{
			InversionBuf( 128, dtuDwn.pAfn06F10dwn->byCKey );
			InversionBuf( 128, dtuDwn.pAfn06F10dwn->byDataSign );
			dwInd = ESAM_DissymKeyUpdate( dtuDwn.pAfn06F10dwn->byType-4, dtuDwn.pAfn06F10dwn->byCKey,
				dtuDwn.pAfn06F10dwn->byMRandNum, dtuDwn.pAfn06F10dwn->byDataSign,
				dtuUp.pAfn06F10up->bySPKey, dtuUp.pAfn06F10up->byDataSign );
		}
		if( 0x9000 == dwInd )
		{
			InversionBuf( 144+8, dtuUp.pAfn06F10up->bySPKey );
			InversionBuf( 128, dtuUp.pAfn06F10up->byDataSign );
			MoveNext( &shBaseUp, AT_AFN_06, FT_F10 );
		}
		else
		{//错误，回AFN00F4
			SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
			dtu00Up.pAfn00F4->byErrData[0] = LLBYTE(dwInd);
			dtu00Up.pAfn00F4->byErrData[1] = LHBYTE(dwInd);
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;*/
	case FT_F11://获取卡片信息
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F11, 0, GetAfn06FnSize(&shBaseUp, FT_F11, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F11 );
		dtuUp.pAfn06F11up = (GB28_DATA_AFN06_F11_UP*)Data( &shBaseUp );

		TESAM_CardInfo(2,8,dtuUp.pAfn06F11up->byProId);
		InversionBuf(8,dtuUp.pAfn06F11up->byProId);//zs13.4.2

		TESAM_CardInfo(3,4,(BYTE *)&dtuUp.pAfn06F11up->dwCnt);
		InversionBuf(4,(BYTE *)&dtuUp.pAfn06F11up->dwCnt);

		TESAM_CardInfo(6,8,dtuUp.pAfn06F11up->byKeyStatus);
		InversionBuf(8,dtuUp.pAfn06F11up->byKeyStatus);//zs13.4.2

		TESAM_CardInfo(5,1,&dtuUp.pAfn06F11up->byCardStatus);    

		TESAM_CardNo(dtuUp.pAfn06F11up->byCardStatus,16,dtuUp.pAfn06F11up->byProInfo);
		InversionBuf(16,dtuUp.pAfn06F11up->byProInfo);//zs13.4.2
		MoveNext( &shBaseUp, AT_AFN_06, FT_F11 );
		break;
	case FT_F12://会话建立/恢复流程
		GetTime(&tTime);
		AFN06_INITTTIME = gdwRunCount;//zs13.3.28
		dtuDwn.pAfn06F12dwn = (GB28_DATA_AFN06_F12_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F12, 0, GetAfn06FnSize(&shBaseUp, FT_F12, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F12 );
		dtuUp.pAfn06F12up = (GB28_DATA_AFN06_F12_UP*)Data( &shBaseUp );
		wReportLen = dtuDwn.pAfn06F12dwn->wLen;
		memcpy(&byArray[0],&dtuDwn.pAfn06F12dwn->_byArryStartAddr,wReportLen);		
		//zs 13.4.2 s
		InversionBuf(wReportLen-86,&byArray[2]);
		InversionBuf(16,&byArray[2+wReportLen-86]);
		InversionBuf(4,&byArray[2+wReportLen-86+16]);
		InversionBuf(64,&byArray[2+wReportLen-86+16+4]);
		//zs 13.4.2 e
		byArray[wReportLen++] = Bin2Bcd((BYTE)(tTime.wYear/100));
		byArray[wReportLen++] = Bin2Bcd((BYTE)(tTime.wYear%100));
		byArray[wReportLen++] = Bin2Bcd(tTime.Mon);
		byArray[wReportLen++] = Bin2Bcd(tTime.Day);
		byArray[wReportLen++] = Bin2Bcd(tTime.Hour);
		byArray[wReportLen++] = Bin2Bcd(tTime.Min);
		byArray[wReportLen++] = Bin2Bcd(tTime.Sec);
//		dtuUp.pAfn06F12up->wLen = (WORD)TESAM_SesionSetUpOrRecovery(wReportLen, byArray, &dtuUp.pAfn06F12up->_byArryStartAddr );
		//zs start	
		dtuUp.pAfn06F12up->wLen = (WORD)TESAM_SesionSetUpOrRecovery(wReportLen, &byArray[0], &byArray_Rx[0] );
		if (dtuUp.pAfn06F12up->wLen>=38)
		{
			if(byArray_Rx[1]==0)
			{
				InversionBuf(16,&byArray_Rx[2]);//CRL序列号		
				InversionBuf(16,&byArray_Rx[16+2]);//主站证书序列号
				InversionBuf(dtuUp.pAfn06F12up->wLen-114,&byArray_Rx[2+16+16]);//终端证书
				InversionBuf(16,&byArray_Rx[dtuUp.pAfn06F12up->wLen-114+2+16+16]);//Eks2(R2)
				InversionBuf(64,&byArray_Rx[dtuUp.pAfn06F12up->wLen-114+2+16+16+16]);//签名数据S2
			}
			else
			{
				InversionBuf(16,&byArray_Rx[2]); //CRL序列号
				InversionBuf(16,&byArray_Rx[2+16]); //主站证书序列号
				InversionBuf(4, &byArray_Rx[2+16+16]); //CRL序列号
			}
		}
		else
		{
			Trace("ESAM通信异常Len:%d",dtuUp.pAfn06F12up->wLen);
			dtuUp.pAfn06F12up->wLen =0;
		}	
	    memcpy(&dtuUp.pAfn06F12up->_byArryStartAddr,&byArray_Rx[0],dtuUp.pAfn06F12up->wLen);
		//zs end
		MoveNext( &shBaseUp, AT_AFN_06, FT_F12 );
		break;
	case FT_F13://会话协商
		dtuDwn.pAfn06F13dwn = (GB28_DATA_AFN06_F13_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F13, 0, GetAfn06FnSize(&shBaseUp, FT_F13, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F13 );
		dtuUp.pAfn06F13up = (GB28_DATA_AFN06_F13_UP*)Data( &shBaseUp );
		wReportLen = dtuDwn.pAfn06F13dwn->wLen;
		memcpy(&byArray[0],&dtuDwn.pAfn06F13dwn->_byArryStartAddr,dtuDwn.pAfn06F13dwn->wLen);
		InversionBuf(113,&byArray[0]);
		InversionBuf(wReportLen-181,&byArray[113]);
		InversionBuf(4,&byArray[113+wReportLen-181]);
		InversionBuf(64,&byArray[113+wReportLen-181+4]);
		if (TESAM_SesionAuth(wReportLen, byArray, dtuUp.pAfn06F13up->byR3 ) == 20)//zs13.4.12
		{
			//zs13.4.2
			InversionBuf(16,(BYTE*)dtuUp.pAfn06F13up->byR3);
			InversionBuf(4,(BYTE*)dtuUp.pAfn06F13up->byMac3);
			//zs13.4.2
		}
		MoveNext( &shBaseUp, AT_AFN_06, FT_F13 );
		break;
	case FT_F14://密钥更新
		dtuDwn.pAfn06F14dwn = (GB28_DATA_AFN06_F14_DWN*)Data( &shBaseDwn );
		byArray[0] = dtuDwn.pAfn06F14dwn->byNum;
		memcpy(&byArray[1],&dtuDwn.pAfn06F14dwn->_byArryStartAddr,dtuDwn.pAfn06F14dwn->byNum*32);
		for (wI=0;wI<dtuDwn.pAfn06F14dwn->byNum;wI++)
		{
			InversionBuf(32,&byArray[wI*32+1]);
		}
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		//组上行报文
//.     pSysCfg->byEsamVer = dtuDwn.pAfn06F14dwn->byKeyVer;
//.		dtuArry.pAfn06F14Arry = (GB28_DATA_AFN06_F14_ARRAY2*)&dtuDwn.pAfn06F14dwn->_byArryStartAddr;
//.		memcpy(&byArray[0],&dtuDwn.pAfn06F14dwn->byNum,(dtuDwn.pAfn06F14dwn->byNum*sizeof(GB28_DATA_AFN06_F14_ARRAY2)+1));
		//组上行报文
		if((dtuDwn.pAfn06F14dwn->byNum > 60 || dtuDwn.pAfn06F14dwn->byNum < 1)
			|| !TESAM_PrivateKeyUpdate((WORD)(dtuDwn.pAfn06F14dwn->byNum*32/*sizeof(GB28_DATA_AFN06_F14_ARRAY2)*/+1), &byArray[0]))
		{
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		else
		{//验证正确
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		break;
	case FT_F15://请求终端证书公钥
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F15, 0, GetAfn06FnSize(&shBaseUp, FT_F15, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F15 );
		dtuUp.pAfn06F15up = (GB28_DATA_AFN06_F15_UP*)Data( &shBaseUp );
		TESAM_CardInfo(5,1,(BYTE *)&dwInd);
		if (TESAM_CardNo((BYTE)dwInd,16,&dtuUp.pAfn06F15up->byNo[0])== 16 && 
			TESAM_PrivateKeyGen( &dtuUp.pAfn06F15up->byArray[0]))//初始化该传哪个证书？zs 13.4.12
		{
			InversionBuf(16,&dtuUp.pAfn06F15up->byNo[0]);		
			InversionBuf(64,&dtuUp.pAfn06F15up->byArray[0]);
		}
		MoveNext( &shBaseUp, AT_AFN_06, FT_F15 );
		break;
	case FT_F16://CA证书更新
		dtuDwn.pAfn06F16dwn = (GB28_DATA_AFN06_F16_DWN*)Data( &shBaseDwn );
		//组上行帧
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		//组上行报文
		dtuArry.pAfn06FnArry = (GB28_DATA_AFN06_FN_ARRAY*)&dtuDwn.pAfn06F16dwn->_byArryStartAddr;
		memcpy(&byArray[0],dtuArry.pAfn06FnArry,dtuDwn.pAfn06F16dwn->wLen);
		InversionBuf(dtuDwn.pAfn06F16dwn->wLen,&byArray[0]); //zs 13.4.2
		//组上行报文
		if (TESAM_CardUpdate(  1, 1,dtuDwn.pAfn06F16dwn->wLen, &byArray[0])) //证书类型？？？
		{//验证正确
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else
		{//验证错误
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
	case FT_F17://内部认证
		dtuDwn.pAfn06F17dwn = (GB28_DATA_AFN06_F17_DWN*)Data( &shBaseDwn );
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
		//组上行报文
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F17, 0, GetAfn06FnSize(&shBaseUp, FT_F17, 1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_06, FT_F17 );
		dtuUp.pAfn06F17up = (GB28_DATA_AFN06_F17_UP*)Data( &shBaseUp );
		//zs 13.4.2
		memcpy(&byArray[0],dtuDwn.pAfn06F17dwn->byArray,sizeof(dtuDwn.pAfn06F17dwn->byArray));
		InversionBuf(sizeof(dtuDwn.pAfn06F17dwn->byArray),&byArray[0]);
		if (TESAM_IntelAuth(sizeof(dtuDwn.pAfn06F17dwn->byArray),&byArray[0]))
		{
			InversionBuf(16,&byArray[0]);
			memcpy(&dtuUp.pAfn06F17up->byArray[0],&byArray[0],16);			
			TESAM_GetRandom(&byArray_Rx[0]);
			InversionBuf(16,&byArray_Rx[0]);
			memcpy(&dtuUp.pAfn06F17up->byArray2[0],&byArray_Rx[0],16);
		}
		//zs 13.4.2
//		if(TESAM_IntelAuth(sizeof(dtuDwn.pAfn06F17dwn->byArray), dtuDwn.pAfn06F17dwn->byArray))
//		{
//			memcpy(dtuUp.pAfn06F17up->byArray,dtuDwn.pAfn06F17dwn->byArray,16);
//			TESAM_GetRandom(dtuUp.pAfn06F17up->byArray2);
//		}
		MoveNext( &shBaseUp, AT_AFN_06, FT_F17);
		break;
	case FT_F18://外部认证
		dtuDwn.pAfn06F18dwn = (GB28_DATA_AFN06_F18_DWN*)Data( &shBaseDwn );
		memcpy(&byArray[0],dtuDwn.pAfn06F18dwn->byArray,16);//zs13.4.2
		InversionBuf(16,&byArray[0]);//zs 13.4.2
//		if( TESAM_OutAuth(sizeof(dtuDwn.pAfn06F18dwn->byArray), dtuDwn.pAfn06F18dwn->byArray) )//zs13.4.2
		if (TESAM_OutAuth(sizeof(dtuDwn.pAfn06F18dwn->byArray),&byArray[0]))
		{
			SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_06, pAfnBaseDwn );
			//组上行报文
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F18, 0, GetAfn06FnSize(&shBaseUp, FT_F18, 1) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_06, FT_F18 );
			dtuUp.pAfn06F18up = (GB28_DATA_AFN06_F18_UP*)Data( &shBaseUp );
//			TESAM_GetRandom(dtuUp.pAfn06F18up->byArray);
			//zs 13.4.2
			TESAM_GetRandom(&byArray_Rx[0]);
			InversionBuf(16,&byArray_Rx[0]);
			memcpy(&dtuUp.pAfn06F18up->byArray,&byArray_Rx[0],16);
			//zs 13.4.2
			MoveNext( &shBaseUp, AT_AFN_06, FT_F18);
		}
		else
		{
		    SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
//			dtu00Up.pAfn00F4->byErrData[0] = LLBYTE(dwInd);
//			dtu00Up.pAfn00F4->byErrData[1] = LHBYTE(dwInd);
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
	case FT_F19://证书切换
		dtuDwn.pAfn06F19dwn = (GB28_DATA_AFN06_F19_DWN*)Data( &shBaseDwn );
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		memcpy(&byArray[0],dtuDwn.pAfn06F19dwn->byArray,20);//zs 13.4.2
		InversionBuf(16,&byArray[0]);//zs 13.4.2
		InversionBuf(4,&byArray[16]);//zs 13.4.2
//		if (TESAM_KeyStatusChange(dtuDwn.pAfn06F19dwn->byStatus, 20, dtuDwn.pAfn06F19dwn->byArray ))
		if (TESAM_KeyStatusChange(dtuDwn.pAfn06F19dwn->byStatus, 20, &byArray[0] ))//zs 13.4.2
		{//验证正确

			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else
		{//验证错误
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
	case FT_F20://重置离线计数器
		dtuDwn.pAfn06F20dwn = (GB28_DATA_AFN06_F20_DWN*)Data( &shBaseDwn );
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		InversionBuf(20,&dtuDwn.pAfn06F20dwn->byArray[0]);//zs 13.4.2
//.		InversionBuf(4,&dtuDwn.pAfn06F20dwn->byArray[16]);//zs 13.4.8
		//组上行报文
		if (TESAM_NumReset(20, dtuDwn.pAfn06F20dwn->byArray))
		{//验证正确
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else
		{//验证错误
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
//			dtu00Up.pAfn00F4->byErrData[0] = LLBYTE(dwInd);
//			dtu00Up.pAfn00F4->byErrData[1] = LHBYTE(dwInd);
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
	case FT_F21://转加密初始化
		dtuDwn.pAfn06F21dwn = (GB28_DATA_AFN06_F21_DWN*)Data( &shBaseDwn );
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		//组上行报文
//		memcpy(pSysCfg->Fv,dtuDwn.pAfn06F21dwn->byArray,32);
//		pSysCfg->Fv[32]='\0';
		InversionBuf(32,dtuDwn.pAfn06F21dwn->byArray);//zs 13.4.2
		if (TESAM_TranMeterInit(32,dtuDwn.pAfn06F21dwn->byArray))
		{//验证正确
			wTimerIndex = 0;
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			pSysCfgEx->byFinished = 0;//没有要执行的对时任务
			pSysCfgEx->wCheckTimeTaskNum = 0;
			pSysCfgEx->wAuthTaskNum=0;
			pSysCfgEx->byAAStatus = 0;
			for(wI=0;wI<MAX_METERTASK_NUM;wI++)
			{
				memset(&pSysCfgEx->meterTask[wI],0,sizeof(MeterTask));
			}
			FreshPara(FLAG_SYS_EX);
			
		}
		else
		{//验证错误
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = 0x1;
			memset( dtu00Up.pAfn00F4->byErrData,  0xFF, sizeof(dtu00Up.pAfn00F4->byErrData) );
//			dtu00Up.pAfn00F4->byErrData[0] = LLBYTE(dwInd);
//			dtu00Up.pAfn00F4->byErrData[1] = LHBYTE(dwInd);
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
		break;
//.#endif//#if(CUR_RULE==DLT698_BPG&&FUN_ESAM)
	default:
		Trace( "未知Fn处理, DealAfn06 F%d", GetAFNType(pAfnBaseDwn) );
		SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
		AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		break;
	}//switch

	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
}

///////////////////////////////////////////////////////////////
//	函 数 名 : byte16To8
//	函数功能 : 分成前后8字节进行异或，得到8字节密文
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void byte16To8(BYTE *byArray,BYTE *pbyRevalArray)
{
	int i = 0;
	for ( i=0; i<8; i++)
	{
		*pbyRevalArray = (*byArray)^(*(byArray+8));
		pbyRevalArray ++;
		byArray ++;
	}
}

static BOOL meterAuth(WORD wInd,BYTE *pRadNum,BYTE *pRevData)
{
TSysCfgEx *pSysCfgEx=&gSysCfgEx;
//TSysCfg *pSysCfg=&gSysCfg;
BYTE bySendData[100],byP2;
BYTE byDataRev[16]={0};
BYTE byRandRev[16]={0};	

	if(TESAM_GetRandom(byRandRev))
	{
		if(pSysCfgEx->byAAStatus==1)
            byP2 = 2;
		else
			byP2 = 1;
		if( byP2 == 2 )
		{
			memcpy(bySendData,pSysCfgEx->byAllMeterAuth,32);
			memcpy(&bySendData[32],pSysCfgEx->byTaskContent[0],pSysCfgEx->wTaskLen[0]);
			memcpy(&bySendData[32+pSysCfgEx->wTaskLen[0]],pSysCfgEx->meterTask[wInd].byMeterNo,6);
			InversionBuf(6,&bySendData[32+pSysCfgEx->wTaskLen[0]]);//zs13.3.26
			
			memcpy(&bySendData[38+pSysCfgEx->wTaskLen[0]],pSysCfgEx->meterTask[wInd].byMeterNo,8);
			InversionBuf(8,&bySendData[38+pSysCfgEx->wTaskLen[0]]);//zs13.3.26
			byte16To8(byRandRev,pRadNum);
			memcpy(&bySendData[46+pSysCfgEx->wTaskLen[0]],pRadNum,8);
		}
		else
		{
			memcpy(bySendData,pSysCfgEx->meterTask[wInd].byAuth,32); 
			memcpy(&bySendData[32],pSysCfgEx->meterTask[wInd].byMeterNo,8);	
			InversionBuf(8,&bySendData[32]);//zs13.3.26
			byte16To8(byRandRev,pRadNum);
			memcpy(&bySendData[40],pRadNum,8);
		}
		if (TESAM_TranInterMeter(byP2,(WORD)((byP2==1)?48:56),bySendData,byDataRev))
		{
			byte16To8(&byDataRev[0],pRevData);
			return TRUE;
		}
	}
	return FALSE;
}

static BOOL meterEncrypt(WORD wNo,BYTE *pbyInitData,BYTE *pbyRevalArray)
{
	TSysCfgEx *pSysCfg = &gSysCfgEx;
	BYTE byp0 = (BYTE)(LOBYTE(pSysCfg->wP0P1));
	BYTE byp1 = (BYTE)(HIBYTE(pSysCfg->wP0P1));	
	
	if (TESAM_TranMeterDriect(byp0,byp1,(BYTE)(pSysCfg->wTaskType),pSysCfg->wTaskLen[1],
		pSysCfg->byTaskContent[1],pSysCfg->meterTask[wNo].byMeterKey,pSysCfg->meterTask[wNo].byMeterNo,
		pbyInitData,pbyRevalArray))
	{
		return TRUE;
	}	
	return FALSE;
}

static WORD Transparent485(DWORD dwAddr,WORD wAddrEx,BYTE byFn,BYTE byDataLen,DWORD dwDI,BYTE* pPsw,BYTE byPswLen,DWORD dwOpCode,BYTE* pbyContent,BYTE *Buf)
{
int byLen = 0;
BYTE /*byBuf[255],*/byTmp;
BYTE *pTmp;
DWORD dwCode = DWBin2Bcd(dwOpCode);

	Buf[byLen++] = 0x68;
	Buf[byLen++] = LLBYTE(dwAddr);
	Buf[byLen++] = LHBYTE(dwAddr);
	Buf[byLen++] = HLBYTE(dwAddr);
	Buf[byLen++] = HHBYTE(dwAddr);
	Buf[byLen++] = LOBYTE(wAddrEx);
	Buf[byLen++] = HIBYTE(wAddrEx);
	Buf[byLen++] = 0x68;
	Buf[byLen++] = byFn; //功能码
	if (byFn==0x14)
		Buf[byLen++] = byDataLen+12;   //长度
	else
		Buf[byLen++] = byDataLen+8;   //长度

	Buf[byLen++] = LLBYTE(dwDI) + 0x33;		//dwDI
	Buf[byLen++] = LHBYTE(dwDI) + 0x33;		//dwDI
	Buf[byLen++] = HLBYTE(dwDI) + 0x33;		//dwDI
	Buf[byLen++] = HHBYTE(dwDI) + 0x33;		//dwDI

	if(byFn==0x14)
	{
		Buf[byLen++] = pPsw[3] + 0x33;	//PSW (密级)
		Buf[byLen++] = pPsw[2] + 0x33;	//PSW
		Buf[byLen++] = pPsw[1] + 0x33;	//PSW
		Buf[byLen++] = pPsw[0] + 0x33;	//PSW
	}

	Buf[byLen++] = LLBYTE(dwCode) + 0x33;	//操作者代码
	Buf[byLen++] = LHBYTE(dwCode) + 0x33;	//操作者代码
	Buf[byLen++] = HLBYTE(dwCode) + 0x33;	//操作者代码
	Buf[byLen++] = HHBYTE(dwCode) + 0x33;	//操作者代码
	pTmp = pbyContent;
	for (byTmp=0;byTmp<byDataLen;byTmp++)
	{
		Buf[byLen++] = *pTmp + 0x33;
		pTmp++;
	}
	Buf[byLen++] = CheckSum(&Buf[0],byLen);
	Buf[byLen++] = 0x16;
	return byLen;
}

static BOOL DirectControl485(BYTE byPortNo,DWORD dwAddr,WORD wAddrEx,BYTE byFn,BYTE byDataLen,DWORD dwDI,BYTE* pPsw,BYTE byPswLen,DWORD dwOpCode,BYTE* pbyContent,BYTE* pRec,BYTE* pbyRxLen)
{
TCommCfg CommCfg;
TTx JLTx;
BYTE buf[255];
TRx *pJLRx = NULLP;
WORD wLen;

	CommCfg.dwComBaud	= 2400;
	CommCfg.byPhyNo		= byPortNo;		//实际物理端口
	CommCfg.byCharSize	= 8;			//字符个数
	CommCfg.dwFlags		= 0x60;			//停止位，校验位等信息
	CommCfg.dwMaxRxTimeOut	=8*1000;	//最大接收超时时间(ms)
	CommCfg.dwMaxCharTimeOut= 1500;	//最大字节超时(ms)

	JLTx.dwRptr = 0;
	wLen=Transparent485(dwAddr,wAddrEx,byFn,byDataLen,dwDI,pPsw,byPswLen,dwOpCode,pbyContent, buf);
	JLTx.dwWptr = wLen ;
 	JLTx.dwSize = wLen ;
 	JLTx.pBuf = buf;
	if ( jlWrite( &CommCfg, &JLTx) )
	{
		pJLRx = pGetJLRx();
		if ( pJLRx != NULLP )		
		{
			memcpy( pRec, pJLRx->pBuf, (BYTE)(pJLRx->dwWptr) );
			* pbyRxLen = (BYTE)(pJLRx->dwWptr);
			return TRUE;
		}
	}
	return FALSE;
}

static BOOL DirectControlZB(DWORD dwAddr,WORD wAddrEx,BYTE byFn,BYTE byLen_Data,DWORD dwDI,BYTE* pPsw,BYTE byPswLen,DWORD dwOpCode,BYTE* pbyContent,BYTE* pRec,BYTE* pbyRxLen)
{
BYTE byBuf[50];
BYTE byRc,byRc2, byLen;
DWORD dwCode,dwTmpAddr;
BYTE* pRx;
WORD wTmpAddrEx;
BYTE* pTmp;
TMP *pMeter = NULL;
BYTE byTmp = 0,byZBStatus;
TRouterInfo *pRout = (TRouterInfo*)GetRouterInfo();
DWORD dwRLen = 0;
BOOL bByCll=FALSE;

	CHECKPTR(pRout,FALSE);
	if(byPswLen != 4)
	{
		Trace("直控表密码不合法!");
		return 0;
	}
	dwCode = DWBin2Bcd(dwOpCode);
	SM_P(MPV_ZBPORT);
	byZBStatus	= stopZBPort();
	byLen = 0;
	byBuf[byLen++] = 2;				//07版
 	if(pRout->byChipType != MCHIP_SS && pRout->byChipType != MCHIP_RC)
	{
		byBuf[byLen++] = 0;			//附属节点数量(使用AFN02转发时无此字节)
	}
	bByCll = IsByCLL(dwAddr,wAddrEx) && IsNeedCllAddr();
	CheckCllAddr(dwAddr,wAddrEx,&dwTmpAddr,&wTmpAddrEx);

	if (byFn==0x14)
		byBuf[byLen++] = byLen_Data+12+11;   //长度
	else
		byBuf[byLen++] = byLen_Data+8+11;   //长度			//645原始报文长度
	byBuf[byLen++] = 0x68;
	byBuf[byLen++] = LLBYTE(dwAddr);
	byBuf[byLen++] = LHBYTE(dwAddr);
	byBuf[byLen++] = HLBYTE(dwAddr);
	byBuf[byLen++] = HHBYTE(dwAddr);
	byBuf[byLen++] = LOBYTE(wAddrEx);
	byBuf[byLen++] = HIBYTE(wAddrEx);
	byBuf[byLen++] = 0x68;
	byBuf[byLen++] = byFn; //功能码

	byBuf[byLen++] = LLBYTE(dwDI) + 0x33;		//dwDI
	byBuf[byLen++] = LHBYTE(dwDI) + 0x33;		//dwDI
	byBuf[byLen++] = HLBYTE(dwDI) + 0x33;		//dwDI
	byBuf[byLen++] = HHBYTE(dwDI) + 0x33;		//dwDI
	
	if(byFn==0x14)
	{
		byBuf[byLen++] = pPsw[3] + 0x33;	//PSW (密级)
		byBuf[byLen++] = pPsw[2] + 0x33;	//PSW
		byBuf[byLen++] = pPsw[1] + 0x33;	//PSW
		byBuf[byLen++] = pPsw[0] + 0x33;	//PSW
	}
	byBuf[byLen++] = LLBYTE(dwCode) + 0x33;	//操作者代码
	byBuf[byLen++] = LHBYTE(dwCode) + 0x33;	//操作者代码
	byBuf[byLen++] = HLBYTE(dwCode) + 0x33;	//操作者代码
	byBuf[byLen++] = HHBYTE(dwCode) + 0x33;	//操作者代码
	if (pbyContent != NULL)
	{
		pTmp = pbyContent;
		for (byTmp=0;byTmp<byLen_Data;byTmp++)
		{
			byBuf[byLen++] = *pTmp + 0x33;
			pTmp++;
			
		}
	}
	byBuf[byLen++] = CheckSum(&byBuf[3],byLen);
	byBuf[byLen++] = 0x16;

	//瑞斯康用AFN02转发 其它用AFN13转发
	switch(pRout->byChipType)
	{
	case MCHIP_TC:
	case MCHIP_LM:		
	case MCHIP_MI:
	case MCHIP_ES:
	case MCHIP_XC:
		byRc2 = TxAfn13_F1(dwTmpAddr,wTmpAddrEx,byBuf,byLen,&pRx,&dwRLen);
		break;
	default:
		byRc2 = TxAfn02_F1(dwTmpAddr,wTmpAddrEx,byBuf,byLen,&pRx,&dwRLen);
		break;
	}

	if(byRc2==MAT_ERR)
		byRc = 2;
	if(byRc2==MAT_NOASW)
		byRc = 1;
	if(byRc2==MAT_OK)
	{
			dwRLen = min(dwRLen,256);
			memcpy(pRec,pRx,dwRLen);
			if((pRout->byChipType==MCHIP_ES) && bByCll)
			{
				DealCllRx(pRec,(BYTE)dwRLen);
				dwRLen -= 6;
			}
			//*pRec = buf;
			*pbyRxLen = (BYTE)dwRLen;
			ResumeZBPort(byZBStatus);
			SM_V(MPV_ZBPORT);
			return TRUE;
	}
	ResumeZBPort(byZBStatus);
	SM_V(MPV_ZBPORT);
	return FALSE;
}

void GB2008_tEncrypt(void)
{//2秒调用一次
#if 0  //.......	
DWORD dwAddr=0;
WORD wAddrEx=0;
TSysCfgEx *pSysCfgEx=&gSysCfgEx;
BYTE buf[256];
BYTE* pRec;
BYTE byRxLen=0;
BYTE* pbyRxLen;
BYTE *pPsw;
DWORD dwOpCode = 0x00000000;
BYTE byLen=0;	
T645Fm *pHead = NULL;
BYTE bySendArray[32];
BYTE byArray1[16];
BYTE byArray2[16],byI=0;
BYTE byInitData[25],psw[4],byAddr[8];	
TMP *pMP = NULL;
WORD wMpNo=0,wS68Index=0;

	if(pSysCfgEx->byFinished == 0)//没有校时任务，则不进行认证校时
	{
		wTimerIndex = 0;
		return;
	}
	if(pSysCfgEx->wCheckTimeTaskNum == 0)//没有校时任务，则不进行认证校时
	{
		wTimerIndex = 0;
		return;
	}
	memset(psw,0,3);
	psw[3] = 0x98;
	pPsw = psw;
	if(wTimerIndex >= pSysCfgEx->wCheckTimeTaskNum/*MAX_METERTASK_NUM*/)//lg chg
	{	
		pSysCfgEx->byFinished = 0;
		FreshPara(FLAG_SYS);
		wTimerIndex = 0;
		return;
	}
	memset(byArray1,0,16);
	memset(byArray2,0,16);
	pbyRxLen= &byRxLen;
	if(pSysCfgEx->meterTask[wTimerIndex].byStatus == 1)
	{			
		if((gSysCfg.wFlag_Ctrl & BIT6) == 0)
		{
			pSysCfgEx->meterTask[wTimerIndex].byStatus = 0;
			wTimerIndex++;
			return;
		}
		//先处理表号问题
		memcpy(byAddr,&pSysCfgEx->meterTask[wTimerIndex].byMeterNo,8);				
		dwAddr = MDW(byAddr[3],byAddr[2],byAddr[1],byAddr[0]);
		wAddrEx = MW(byAddr[5],byAddr[4]);				
		wMpNo = GetMPNoByMeterNo(dwAddr,wAddrEx);				
		if (wMpNo == 0xFFFF)
		{
			pSysCfgEx->meterTask[wTimerIndex].byStatus = 0;
			wTimerIndex++;
			return;
		}
		
		pMP = &gMP[wMpNo];
		if( pMP->Cfg.Met.wDrvID != 28 )
		{
			pSysCfgEx->meterTask[wTimerIndex].byStatus = 0;
			wTimerIndex++;
			return;
		}

		if(meterAuth(wTimerIndex,byArray1,byArray2))
		{				
			pRec = buf;			
			memcpy(&bySendArray[0],byArray2,8); //密文1
			InversionBuf(8,&bySendArray[0]);
			memcpy(&bySendArray[8],byArray1,8); //随机数1
			InversionBuf(8,&bySendArray[8]);				
			memcpy(&bySendArray[16],pSysCfgEx->meterTask[wTimerIndex].byMeterNo,8); //分散因子
			//与电表安全认证
			if(HLBYTE(pMP->dwPortID)==PORT_ZB)
				DirectControlZB(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,0x03,24,0x070000FF, pPsw, 4, dwOpCode,&bySendArray[0],pRec, pbyRxLen);
			else
				DirectControl485(pMP->Cfg.Met.byPortNo,pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,0x03,24,0x070000FF, pPsw, 4, dwOpCode,&bySendArray[0],pRec, pbyRxLen);
			
			wS68Index=(WORD)SearchHead1(pRec,(WORD)(*pbyRxLen),0,0x68);
			pRec=((BYTE *)pRec)+wS68Index;
			pHead = (T645Fm *)&pRec[0];
			if( pHead->byCtrl == 0x83 && pHead->byS68 == 0x68 )
			{				
				pSysCfgEx->meterTask[wTimerIndex].byStatus = 2; //认证成功标志
				memcpy(byInitData,(BYTE *)(&pHead->byDLen+1),25);					
				InversionBuf(4,&byInitData[4]);
				byInitData[4] -= 0x33;
				byInitData[5] -= 0x33;
				byInitData[6] -= 0x33;
				byInitData[7] -= 0x33;

				if(meterEncrypt(wTimerIndex,&byInitData[4],&bySendArray[0]))//转加密
				{
					InversionBuf(16,&bySendArray[4]);
					InversionBuf(4,&bySendArray[20]);
					
					//电表对时				
					DirectControl485(pMP->Cfg.Met.byPortNo,pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,0x14,20,0x0400010C, pPsw, 4, dwOpCode,&bySendArray[4],pRec, pbyRxLen);
					
					wS68Index=(WORD)SearchHead1(pRec,(WORD)(*pbyRxLen),0,0x68);
					pRec=((BYTE *)pRec)+wS68Index;						
					pHead = (T645Fm *)&pRec[0];

					if( pHead->byCtrl == 0x94 && pHead->byS68 == 0x68 )
					{	
						pSysCfgEx->meterTask[wTimerIndex].byStatus = 3;//已经执行认证和校时成功
						wTimerIndex++;
						FreshPara(FLAG_SYS);
						return;
					}			
				}
				else
				{
					wTimerIndex++;
					return;
				}
			}		
		}		
	}
	pSysCfgEx->meterTask[wTimerIndex].byStatus = 0;
	wTimerIndex++;
	return;
#endif
}

WORD Transparent485MeterNo(DWORD dwAddr,WORD wAddrEx,BYTE byFn,DWORD dwDI,BYTE *pBuf)
{
int byLen = 0;

	pBuf[byLen++] = 0x68;
	pBuf[byLen++] = LLBYTE(dwAddr);
	pBuf[byLen++] = LHBYTE(dwAddr);
	pBuf[byLen++] = HLBYTE(dwAddr);
	pBuf[byLen++] = HHBYTE(dwAddr);
	pBuf[byLen++] = LOBYTE(wAddrEx);
	pBuf[byLen++] = HIBYTE(wAddrEx);
	pBuf[byLen++] = 0x68;
	pBuf[byLen++] = byFn; //功能码
	pBuf[byLen++] = 0x04;   //长度
	pBuf[byLen++] = LLBYTE(dwDI) + 0x33;		//dwDI
	pBuf[byLen++] = LHBYTE(dwDI) + 0x33;		//dwDI
	pBuf[byLen++] = HLBYTE(dwDI) + 0x33;		//dwDI
	pBuf[byLen++] = HHBYTE(dwDI) + 0x33;		//dwDI
	pBuf[byLen++] = CheckSum(&pBuf[0],byLen);
	pBuf[byLen++] = 0x16;
	return byLen;
}

WORD GetMPNoByMeterNo(DWORD dwAddr,WORD wAddrEx)
{//根据表号获得测量点号
#if 0 //............
TMP *pTMp=NULLP;
T645Fm *pT645Fm=NULLP;
WORD wNo=0xFFFF,byJ;
DWORD dwDI;
BYTE tmpBuf[6] = {0};
TCommCfg CommCfg;
TTx JLTx;			
BYTE buf[255];
TRx *pJLRx = NULLP;
WORD wLen,w68Index;	

	dwDI=MDW(0x04,0x00,0x04,0x02);
	for (byJ = 0;byJ < MAX_MP_NUM; byJ++)
	{
		pTMp = &gMP[byJ];
		if(pTMp==NULLP || pTMp->byValid==0 || pTMp->byType!=MP_METER)
			continue;
		CommCfg.dwComBaud	= 2400;
		CommCfg.byCharSize = 8;		//字符个数
		CommCfg.dwFlags = 0x60;		//停止位，校验位等信息
		CommCfg.dwMaxRxTimeOut =10*1000;	//最大接收超时时间(ms)
		CommCfg.dwMaxCharTimeOut = 100*50;  //最大字节超时(ms)
		JLTx.dwRptr = 0;
		wLen=Transparent485MeterNo(pTMp->Cfg.Met.dwAddr,pTMp->Cfg.Met.wAddrEx,0x11,dwDI,&buf[0]);
		JLTx.dwWptr = wLen ;
		JLTx.dwSize = wLen ;
		JLTx.pBuf = buf;		
		CommCfg.byPhyNo = pTMp->Cfg.Met.byPortNo;		//实际物理端口
		if ( jlWrite( &CommCfg, &JLTx) )
		{
			pJLRx = pGetJLRx();
			if ( pJLRx != NULLP )
			{
				w68Index=(WORD)SearchHead1(pJLRx->pBuf,pJLRx->dwWptr,0,0x68);
				pT645Fm = (T645Fm *)&pJLRx->pBuf[w68Index]; 
				if(pT645Fm->byCtrl==0x91 && pT645Fm->byDLen==0x0A)
				{
					InversionBuf(6,((BYTE*)((pT645Fm+1)))+4);  
					memcpy(tmpBuf,((BYTE*)((pT645Fm+1)))+4,6);
					if( (MW((BYTE)(tmpBuf[0]-0x33),(BYTE)(tmpBuf[1]-0x33))==wAddrEx) && (MDW((BYTE)(tmpBuf[2]-0x33),(BYTE)(tmpBuf[3]-0x33),(BYTE)(tmpBuf[4]-0x33),(BYTE)(tmpBuf[5]-0x33))==dwAddr) )
					{
						wNo = byJ;
						return wNo;
					}	
				}
			}
		}
	}
	return wNo;
#else
	return 0;
#endif
}
#endif //#if(MD_GB2008==YES)
