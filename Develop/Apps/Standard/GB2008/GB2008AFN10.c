///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN10.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.7.12  zhj  透明转发支持河南郑州总线抄表模式
//	2014.7.21  zhj  移值专变F10支持电能表事件主动上报
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN10.h"
#include "GB2008.h"
#include "GB2008Funs.h"
#include "cgy.h"

extern BOOL TransparentSend(BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen);
static DWORD GetAfn10FnSize( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax );

//afn10下行报文移动当前指针
void MoveNextAfn10dwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft )
{
	CHECKPTR0( pShBaseDwn );
	switch( ft )
	{
	case FT_F1:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN10_F1_DWN) - sizeof(BYTE)
					+ ((GB28_DATA_AFN10_F1_DWN*)Data(pShBaseDwn))->byTransLen*sizeof(BYTE) );
		break;
	case FT_F9:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN10_F9_DWN) - sizeof(BYTE) +
					+ (((GB28_DATA_AFN10_F9_DWN*)Data(pShBaseDwn))->byRoutNum)*sizeof(GB28_DATA_AFN10_F9_DWN_ARRAY2) );
		break;
	case FT_F10:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN10_F10_DWN) - sizeof(BYTE) +
					+ (((GB28_DATA_AFN10_F10_DWN*)Data(pShBaseDwn))->byRoutNum)*sizeof(GB28_DATA_AFN10_F10_DWN_ARRAY2) );
		break;
	default:
		pShBaseDwn->_pCursor = pShBaseDwn->_pDataEnd; //下行结束,
		Trace( "未定义结构 MoveNextAfn10dwn F%d", ft );
		break;
	}
}
GB28_DATA_AFN10_F9_DWN_ARRAY2* GetAfn10F9NextArray( GB28_DATA_AFN10_F9_DWN_ARRAY2* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN10_F9_DWN_ARRAY2*)((DWORD)pPrv) + 6*sizeof(BYTE);
}
GB28_DATA_AFN10_F10_DWN_ARRAY2* GetAfn10F10NextArray( GB28_DATA_AFN10_F10_DWN_ARRAY2* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN10_F10_DWN_ARRAY2*)((DWORD)pPrv) + 6*sizeof(BYTE);
}
// GB28_DATA_AFN10_F12_DWN_ARRAY1* GetAfn10F12NextArray1( GB28_DATA_AFN10_F12_DWN_ARRAY1* pPrv )
// {
// 	CHECKPTR( pPrv, NULLP );
// 	return (GB28_DATA_AFN10_F12_DWN_ARRAY1*)((DWORD)pPrv) + pPrv->wTaskLen*sizeof(BYTE);
// }
//afn10上行报文移动当前指针
void MoveNextAfn10up( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pCursor = (void*)( (DWORD)pShBaseUp->_pCursor
					+ GetAfn10FnSize( pShBaseUp, ft, 0 ) );	
}
DWORD GetAfn10FnSize( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax )
{
	CHECKPTR( pShBaseUp, 0 );
	switch( ft )
	{
	case FT_F1:
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN10_F1_UP) - sizeof(BYTE)	+ 255;
		}
		return sizeof(GB28_DATA_AFN10_F1_UP) - sizeof(BYTE)	+ ((GB28_DATA_AFN10_F1_UP*)Data(pShBaseUp))->byTransLen;
	case FT_F9:
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN10_F9_UP) - sizeof(BYTE)	+ 255;
		}
		return sizeof(GB28_DATA_AFN10_F9_UP) - sizeof(BYTE)	+ ((GB28_DATA_AFN10_F9_UP*)Data(pShBaseUp))->byTransLen-sizeof(((GB28_DATA_AFN10_F9_UP*)Data(pShBaseUp))->dwDataFn);
	case FT_F10:
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN10_F10_UP) - sizeof(BYTE)	+ 255;
		}
		return sizeof(GB28_DATA_AFN10_F10_UP);
// 	case FT_F12:
// 		if ( byMax ) 
// 		{
// 			return sizeof(GB28_DATA_AFN10_F10_UP) - sizeof(BYTE)	+ 255;
// 		}
// 		return sizeof(GB28_DATA_AFN10_F10_UP);
	case FT_F13:
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN10_F13_UP) - sizeof(BYTE)	+ 600;
		}
		return sizeof(GB28_DATA_AFN10_F13_UP) - sizeof(BYTE) + ((GB28_DATA_AFN10_F13_UP*)Data(pShBaseUp))->wMerteSuccessNum*8;
	default:
		//上行保持pShBase->_pCursor不变
		Trace( "未定义结构 GetAfn10FnSize F%d", ft );
		break;
	}
	return 0;
}
WORD Transparent485Send(BYTE byDataFlag,GB28_DATA_TYPE_12 *aimAddress,BYTE byPassLen,BYTE *passWord,BYTE *Buf)
{
	WORD wLengh=0;
//.	BYTE tmpBuf[50]={0};
	Buf[wLengh++] = 0x68;
	memcpy(&Buf[wLengh],aimAddress,sizeof(GB28_DATA_TYPE_12));
	wLengh=wLengh+6;
	Buf[wLengh++] = 0x68;	
	Buf[wLengh++] = 0x1c;Buf[wLengh++] = 0x10;
	Buf[wLengh++] = 0x35;Buf[wLengh++] = 0x33;Buf[wLengh++] = 0x33;Buf[wLengh++] = 0x33; //密码
	Buf[wLengh++] = 0x22;Buf[wLengh++] = 0xd2;Buf[wLengh++] = 0x22;Buf[wLengh++] = 0x40; //操作者
	if(byDataFlag==0xAA)
		Buf[wLengh++] = 0x4D;
	else if(byDataFlag==0x55)
		Buf[wLengh++] = 0x4E;
	Buf[wLengh++] = 0x33;//保留
	Buf[wLengh++] = 0x33;Buf[wLengh++] = 0x33;Buf[wLengh++] = 0x33;Buf[wLengh++] = 0x34;
	Buf[wLengh++] = 0x34;Buf[wLengh++] = 0x48;//时效
	Buf[wLengh++] = CheckSum(Buf,wLengh);
	Buf[wLengh++] = 0x16;
	return wLengh;
}
#if(!__arm)
#pragma pack(1)
#endif
typedef struct
{
	DWORD	dwFE;				//唤醒字符			
	BYTE	 byS68;				//起始68字符
	GB28_DATA_TYPE_12	Addr;	//地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;				//数据类型
}PACK T645_07FmTxEx;
typedef struct
{
	DWORD	dwFE;				//唤醒字符			
	BYTE	 byS68;				//起始68字符
	GB28_DATA_TYPE_12	Addr;	//地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	WORD	wDI;				//数据类型
}PACK T645_97FmTxEx;

typedef struct
{
	BYTE	 byS68;				//起始68字符
	GB28_DATA_TYPE_12	Addr;	//地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;				//数据类型
}PACK T645_07FmRxEx;
typedef struct
{
	BYTE	 byS68;				//起始68字符
	GB28_DATA_TYPE_12	Addr;	//地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	WORD	wDI;				//数据类型
}PACK T645_97FmRxEx;
#if(!__arm)
#pragma pack()
#endif
WORD Transparent485ReadSend(BYTE byDataFlag,GB28_DATA_TYPE_12 *aimAddress,DWORD dwFn,BYTE *pTx)
{
	BYTE byHDI,byLDI,byHHDI,byHLDI,byLHDI,byLLDI;
	T645_07FmTxEx *pFm07=(T645_07FmTxEx *)pTx;
	T645_97FmTxEx *pFm97=(T645_97FmTxEx *)pTx;
	BYTE *pBuf;

	if(byDataFlag)
	{
		pBuf=(BYTE *)(pFm07+1);
		pFm07->dwFE	= 0xFEFEFEFE;
		pFm07->byS68	= 0x68;
		pFm07->byE68	= 0x68;
		pFm07->byCtrl	= 0x11;
		memcpy(&pFm97->Addr,aimAddress,sizeof(GB28_DATA_TYPE_12));
		pFm07->byDataLen= 0x04;
		byHHDI           = HHBYTE(dwFn) + 0x33;
		byHLDI           = HLBYTE(dwFn) + 0x33;
		byLHDI           = LHBYTE(dwFn) + 0x33;
		byLLDI           = LLBYTE(dwFn) + 0x33;
		pFm07->dwDI		 = DWX86(MDW(byHHDI,byHLDI,byLHDI,byLLDI));
		
		pBuf[0]			= CheckSum(&pFm07->byS68,14);	 
		pBuf[1]			= 0x16;
		return 20;
	}
	else
	{
		pBuf=(BYTE *)(pFm97+1);
		pFm97->dwFE		= 0xfefefefe;
		pFm97->byS68	= 0x68;
		memcpy(&pFm97->Addr,aimAddress,sizeof(GB28_DATA_TYPE_12));
		pFm97->byE68	= 0x68;
		pFm97->byCtrl	= 0x01;
		pFm97->byDataLen= 0x02;
		byHDI           = HIBYTE((WORD)dwFn) + 0x33;
		byLDI           = LOBYTE((WORD)dwFn) + 0x33;
		pFm97->wDI		= WX86(MW(byHDI,byLDI));

		pBuf[0]			= CheckSum(&pFm97->byS68,12);	 
		pBuf[1]			= 0x16;
		return 18;
	}
}

BOOL SearchOneFrameRead(BYTE byFmType,HPARA hBuf,DWORD dwLen,DWORD *pdwOffset)
{
T645_07FmRxEx *pFm07;//.=(T645_07FmTxEx *)pTx;
T645_97FmRxEx *pFm97;//.=(T645_97FmTxEx *)pTx;
BYTE *pBuf=(BYTE *)hBuf,*pBuf2=(BYTE *)hBuf;
DWORD dwFmLen,dwRc;
	
	if(byFmType)
	{//07
		if(dwLen < 16)
			return FALSE;
		dwRc = SearchHead2(hBuf,dwLen,0,0x68,7,0x68);
		if((int)(dwLen-dwRc) < 16)
			return FALSE;
		pFm07=(T645_07FmRxEx *)&pBuf[dwRc];
		dwFmLen = pFm07->byDataLen + 12;
		if(dwFmLen>(dwLen+dwRc))
			return FALSE;
		pBuf	= (BYTE*)(pFm07+1);
		if(pBuf[pFm07->byDataLen-4+1] != 0x16 )
			return FALSE;
		//判断传送方向
		if((pFm07->byCtrl&0x80)==0)
			return FALSE;
		//检验校验是否合格
		if(pBuf[pFm07->byDataLen-4] != CheckSum(&pBuf2[dwRc],pFm07->byDataLen + 10))
			return FALSE;
	}
	else
	{
		if(dwLen < 14)
			return FALSE;
		dwRc = SearchHead2(hBuf,dwLen,0,0x68,7,0x68);
		if((int)(dwLen-dwRc) < 14)
			return FALSE;
		pFm97=(T645_97FmRxEx *)&pBuf[dwRc];
		dwFmLen = pFm97->byDataLen + 12;
		if(dwFmLen>(dwLen+dwRc))
			return FALSE;
		pBuf	= (BYTE*)(pFm97+1);
		if(pBuf[pFm97->byDataLen-2+1] != 0x16 )
			return FALSE;
		//判断传送方向
		if((pFm97->byCtrl&0x80)==0)
			return FALSE;
		//检验校验是否合格
		if(pBuf[pFm97->byDataLen-2] != CheckSum(&pBuf2[dwRc],pFm97->byDataLen + 10))
			return FALSE;

	}
	*pdwOffset	= dwRc;
	return TRUE;
}

//处理AFN10请求
void DealAfn10( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN10_UNION_DWN dtuDwn;
	DATA_TYPE_AFN10_UNION_ARRAY dtuDownArry; //用来存放ARRAY指针
	TGB2008 *p = (TGB2008*)GethApp();
	TCommCfg CommCfg;
	TTx JLTx;
	TRx *pJLRx = NULLP;
	BYTE *pRec;
#if(FUNC_METEREVENT)
	BYTE *pBuff,*pBufUp;
	BYTE Addr[6],byI;
#endif
	BYTE buf[256],byPortNo;
	BYTE byIndex,byRc,byRecLen;
	DWORD dwAddr,dwOffset;
	WORD wAddrEx,wLen,wIndex;
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN10_UNION_UP dtuUp;
	GB28_DATA_SHELL_BASE shBaseUp; 
	DATA_TYPE_AFN00_UNION dtu00Up;
	BYTE byErrType, byErrData[16];
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_10 ) )
	{
		return;
	}
	if ( !MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL ) )
	{
		return;
	}
	//组上行帧
	if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_10, pAfnBaseDwn ) )
	{
		return;
	}
	
	if ( GB28CheckPassWord( pAfnBaseDwn, PW(pAfnBaseDwn)->szPW,&byErrType, byErrData ) )
	{
		switch( GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) )
		{
		case FT_F1:
			dtuDwn.pAfn10F1dwn = (GB28_DATA_AFN10_F1_DWN*)Data( &shBaseDwn );
			switch ( dtuDwn.pAfn10F1dwn->byCtrlCode &0xE0 )
			{
			case 0x00: CommCfg.dwComBaud	= 300;	break;
			case 0x20: CommCfg.dwComBaud	= 600;	break;
			case 0x60: CommCfg.dwComBaud	= 2400; break;
			case 0x80: CommCfg.dwComBaud	= 4800; break;
			case 0xa0: CommCfg.dwComBaud	= 7200; break;
			case 0xc0: CommCfg.dwComBaud	= 9600;break;
			case 0xe0: CommCfg.dwComBaud	= 19200;break;
			default:   CommCfg.dwComBaud	= 1200; break;
			}
			CommCfg.byPhyNo = dtuDwn.pAfn10F1dwn->byPort;		//实际物理端口
			CommCfg.byPhyNo--;
//			if(pCfg->byPortNo>MAX_485_NUM)
//				return FALSE;
			CommCfg.byCharSize = (dtuDwn.pAfn10F1dwn->byCtrlCode&0x03)+5;		//字符个数
			CommCfg.dwFlags = (dtuDwn.pAfn10F1dwn->byCtrlCode&BIT4) ? 0x80 : 0x40;//停止位，校验位等信息
			if ( dtuDwn.pAfn10F1dwn->byCtrlCode&BIT3 )
			{//有校验
				CommCfg.dwFlags |= ((dtuDwn.pAfn10F1dwn->byCtrlCode&BIT2)?0x10:0x20);
			}
			if (dtuDwn.pAfn10F1dwn->byWaitReportTime&BIT7)
			{//秒单位
				CommCfg.dwMaxRxTimeOut = (dtuDwn.pAfn10F1dwn->byWaitReportTime&0x7F)*1000;	//最大接收超时时间(ms)
			}
			else
			{//毫秒单位
				CommCfg.dwMaxRxTimeOut = dtuDwn.pAfn10F1dwn->byWaitReportTime*10;	//最大接收超时时间(ms)
			}
			CommCfg.dwMaxCharTimeOut = dtuDwn.pAfn10F1dwn->byWaitByteTime*10;	//最大字节超时(ms)

			JLTx.dwRptr = 0;
			JLTx.dwWptr = dtuDwn.pAfn10F1dwn->byTransLen;
			JLTx.dwSize =  dtuDwn.pAfn10F1dwn->byTransLen;
			JLTx.pBuf = &dtuDwn.pAfn10F1dwn->_byDataStartAddr;
			

			//组上行报文
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, GetAfn10FnSize(&shBaseUp, FT_F1, 1) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_10, FT_F1 );
			
			dtuUp.pAfn10F1up = (GB28_DATA_AFN10_F1_UP*)Data( &shBaseUp );
			dtuUp.pAfn10F1up->byPort = dtuDwn.pAfn10F1dwn->byPort;
			dtuUp.pAfn10F1up->byTransLen = 0;
			//载波端口
#if(MUSER == MAR_HE_NAN)	//zhj 2014.7.12
			if((CommCfg.byPhyNo == 30) && ((gSysCfgEx.dwBitConsole&BIT0)==0))
#else
			if(CommCfg.byPhyNo == 30)
#endif
			{
				if(!TransparentSend(&dtuDwn.pAfn10F1dwn->_byDataStartAddr,(BYTE)dtuDwn.pAfn10F1dwn->byTransLen,&pRec,(BYTE *)&dtuUp.pAfn10F1up->byTransLen))
				{
					dtuUp.pAfn10F1up->byTransLen = 0;
				}
				else
				{
					memcpy(&dtuUp.pAfn10F1up->_byDataStartAddr,pRec,dtuUp.pAfn10F1up->byTransLen);
				}
				MoveNext( &shBaseUp, AT_AFN_10, FT_F1 );
			}
			//485端口
			else
			{
#if(MUSER == MAR_HE_NAN)	//zhj 2014.7.12
				if(CommCfg.byPhyNo == 30)
				{
					if(gSysCfgEx.dwBitConsole&BIT0)
					{
						CommCfg.byPhyNo = 2;
						CommCfg.dwComBaud = 2400;
					}
				}
				else
				{
					CommCfg.byPhyNo ++;
				}
#endif
				if ( jlWrite( &CommCfg, &JLTx) )
				{
					pJLRx = pGetJLRx();
					if ( pJLRx == NULLP )
					{
						MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					}
					else
					{
						dtuUp.pAfn10F1up->byTransLen = (BYTE)(pJLRx->dwWptr);
						memcpy( &dtuUp.pAfn10F1up->_byDataStartAddr, pJLRx->pBuf, dtuUp.pAfn10F1up->byTransLen );
						MoveNext( &shBaseUp, AT_AFN_10, FT_F1 );
					}
				}
				else
				{//失败回否认帧
					MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				}
			}
			//
			MoveNext( &shBaseDwn, AT_AFN_10, FT_F1 );
			break;
		case FT_F9:
			dtuDwn.pAfn10F9dwn = (GB28_DATA_AFN10_F9_DWN*)Data( &shBaseDwn );			
			dtuDownArry.pAfn10F9 = (GB28_DATA_AFN10_F9_DWN_ARRAY2*)&dtuDwn.pAfn10F9dwn->_byArrayStartAddr;
			byPortNo	= dtuDwn.pAfn10F9dwn->byPortNo;
			if(dtuDwn.pAfn10F9dwn->byRoutNum == 0xFF)
				dtuDwn.pAfn10F9dwn->byRoutNum = 0;
			for (byIndex=0;byIndex<dtuDwn.pAfn10F9dwn->byRoutNum;byIndex++)
			{
               dtuDownArry.pAfn10F9 = GetAfn10F9NextArray( dtuDownArry.pAfn10F9 );
			}
		
			//组上行报文
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F9, 0, GetAfn10FnSize(&shBaseUp, FT_F9, 1) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_10, FT_F9 );
			dtuUp.pAfn10F9up =  (GB28_DATA_AFN10_F9_UP*)Data( &shBaseUp );
			dtuUp.pAfn10F9up->byPort = dtuDwn.pAfn10F9dwn->byPortNo;
			memcpy(&dtuUp.pAfn10F9up->aimAddress,&dtuDwn.pAfn10F9dwn->aimAddress,sizeof(GB28_DATA_TYPE_12));
				//载波端口
			if(byPortNo == 31)
			{
				if(!GB28_DT12ToDWW(&dtuDwn.pAfn10F9dwn->aimAddress,&dwAddr,&wAddrEx,TD12))
					return;
				byRc = DirectReadRouter((BYTE)(dtuDwn.pAfn10F9dwn->by_TYPE&0x03),dwAddr,wAddrEx,dtuDwn.pAfn10F9dwn->dwDataFn,&pRec,&byRecLen);
				dtuUp.pAfn10F9up->byResult = byRc;
				if(byRc == 5)
				{
					if(dtuDwn.pAfn10F9dwn->by_TYPE&0x03)
					{
						dtuUp.pAfn10F9up->byTransLen = 4 + (byRecLen-14-2);
						memcpy(&dtuUp.pAfn10F9up->_byDataStartAddr,&pRec[10+4],pRec[9]-4);
						Sub33(&dtuUp.pAfn10F9up->_byDataStartAddr,(WORD)(pRec[9]-4));
					}
					else
					{
						dtuUp.pAfn10F9up->byTransLen = 4 + (byRecLen-12-2);
						memcpy(&dtuUp.pAfn10F9up->_byDataStartAddr,&pRec[10+2],pRec[9]-2);
						Sub33(&dtuUp.pAfn10F9up->_byDataStartAddr,(WORD)(pRec[9]-2));
					}
				}
				else
				{
					dtuUp.pAfn10F9up->byTransLen = 4;
				}
				dtuUp.pAfn10F9up->dwDataFn = dtuDwn.pAfn10F9dwn->dwDataFn;
				MoveNext( &shBaseUp, AT_AFN_10, FT_F9 );
			}
			else
			{
				//.
				if(dtuDwn.pAfn10F9dwn->by_TYPE&0x03)
					CommCfg.dwComBaud	= 2400;
				else
					CommCfg.dwComBaud	= 1200;
				CommCfg.byPhyNo = byPortNo;		//实际物理端口
				CommCfg.byPhyNo--;
				CommCfg.byCharSize = 8;		//字符个数
				CommCfg.dwFlags = 0x60;		//停止位，校验位等信息
				CommCfg.dwMaxRxTimeOut =10*1000;	//最大接收超时时间(ms)
				CommCfg.dwMaxCharTimeOut = 100*20;	//最大字节超时(ms)
				
				JLTx.dwRptr = 0;
				wLen=Transparent485ReadSend(dtuDwn.pAfn10F9dwn->by_TYPE,&dtuDwn.pAfn10F9dwn->aimAddress,dtuDwn.pAfn10F9dwn->dwDataFn,&buf[0]);
				JLTx.dwWptr = wLen ;
 				JLTx.dwSize = wLen ;
 				JLTx.pBuf = buf;
				if ( jlWrite( &CommCfg, &JLTx) )
				{
					pJLRx = pGetJLRx();
					if(SearchOneFrameRead((BYTE)(dtuDwn.pAfn10F9dwn->by_TYPE&0x03),pJLRx->pBuf,pJLRx->dwWptr,&dwOffset))
					{
						if(dtuDwn.pAfn10F9dwn->by_TYPE&0x03)
						{//07规约 
							dtuUp.pAfn10F9up->byTransLen = pJLRx->pBuf[dwOffset+9];
							memcpy(&dtuUp.pAfn10F9up->_byDataStartAddr,&pJLRx->pBuf[dwOffset+10+4],pJLRx->pBuf[dwOffset+9]-4);
							Sub33(&dtuUp.pAfn10F9up->_byDataStartAddr,(WORD)(pJLRx->pBuf[dwOffset+9]-4));
						}
						else
						{//97规约 
							dtuUp.pAfn10F9up->byTransLen = pJLRx->pBuf[dwOffset+9]+2;
							memcpy(&dtuUp.pAfn10F9up->_byDataStartAddr,&pJLRx->pBuf[dwOffset+10+2],pJLRx->pBuf[dwOffset+9]-2);
							Sub33(&dtuUp.pAfn10F9up->_byDataStartAddr,(WORD)(pJLRx->pBuf[dwOffset+9]-2));
						}	
						dtuUp.pAfn10F9up->byResult = 5;
					}
					else
					{
						if(pJLRx->dwWptr)
							dtuUp.pAfn10F9up->byResult = 4;
						else
							dtuUp.pAfn10F9up->byResult = 1;
						dtuUp.pAfn10F9up->byTransLen = 4;
					}				
				}
				else
				{
					dtuUp.pAfn10F9up->byResult = 1;
					dtuUp.pAfn10F9up->byTransLen = 4;
				}
				dtuUp.pAfn10F9up->dwDataFn = dtuDwn.pAfn10F9dwn->dwDataFn;
				//.
				MoveNext( &shBaseUp, AT_AFN_10, FT_F9 );
			}			
			break;

#if FUNC_METEREVENT
		case FT_F10:
			dtuDwn.pAfn10F10dwn = (GB28_DATA_AFN10_F10_DWN*)Data( &shBaseDwn );	
			pBuff				= (BYTE*)&dtuDwn.pAfn10F10dwn->_byArrayStartAddr;
			byPortNo		    = dtuDwn.pAfn10F10dwn->byPortNo;
			dtuDownArry.pAfn10F10 = (GB28_DATA_AFN10_F10_DWN_ARRAY2*)&dtuDwn.pAfn10F10dwn->_byArrayStartAddr;
			if(dtuDwn.pAfn10F10dwn->byRoutNum == 0xFF)
				dtuDwn.pAfn10F10dwn->byRoutNum = 0;
			for (byIndex=0;byIndex<dtuDwn.pAfn10F10dwn->byRoutNum;byIndex++)
			{
               dtuDownArry.pAfn10F10 = GetAfn10F10NextArray( dtuDownArry.pAfn10F10 );
			}			
			pBuff	+= dtuDwn.pAfn10F10dwn->byRoutNum*6;
			memcpy(Addr,pBuff,6);
			pBuff	+= 6;

			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F10, 0, GetAfn10FnSize(&shBaseUp, FT_F10, 1) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_10, FT_F10 );
			dtuUp.pAfn10F10up =  (GB28_DATA_AFN10_F10_UP*)Data( &shBaseUp );
			dtuUp.pAfn10F10up->byPort = dtuDwn.pAfn10F10dwn->byPortNo;
			memcpy(&dtuUp.pAfn10F10up->aimAddress,&Addr,6);			
			{
				BYTE byDINum=pBuff[1],byGyType=pBuff[0],byDIOK=0;
				WORD wTxLen=0;
				DWORD dwDI;
				if(byGyType&0x03)
					CommCfg.dwComBaud	= 2400;
				else
					CommCfg.dwComBaud	= 1200;
				CommCfg.byPhyNo = byPortNo;		//实际物理端口
#if(MUSER != MAR_HE_NAN)  //zhj 2015.3.16 河南端口定义特殊
				CommCfg.byPhyNo--;
#endif
				CommCfg.byCharSize = 8;		//字符个数
				CommCfg.dwFlags = 0x60;		//停止位，校验位等信息
				CommCfg.dwMaxRxTimeOut =10*1000;	//最大接收超时时间(ms)
				CommCfg.dwMaxCharTimeOut = 100*20;	//最大字节超时(ms)
				pBufUp	= (BYTE*)&dtuUp.pAfn10F10up->_byDataStartAddr;
				pBuff+= 2;
				for(byI=0;(byI<byDINum)&&(byI<10);byI++)
				{
					dwDI	= MDW(pBuff[3],pBuff[2],pBuff[1],pBuff[0]);
					pBuff	+= 4;
					
					JLTx.dwRptr = 0;
					wLen=Transparent485ReadSend(byGyType,(GB28_DATA_TYPE_12*)Addr,dwDI,&buf[0]);
					JLTx.dwWptr = wLen ;
					JLTx.dwSize = wLen ;
					JLTx.pBuf = buf;
					if ( jlWrite( &CommCfg, &JLTx) )
					{
						pJLRx = pGetJLRx();
						if(SearchOneFrameRead(byGyType,pJLRx->pBuf,pJLRx->dwWptr,&dwOffset))
						{
							wTxLen		+= 4;
							if(byGyType&0x03)
							{//07规约 
								BYTE byLen=pJLRx->pBuf[dwOffset+9];
								if(byLen > 4)
								{
									pBufUp[0]	= byLen;
									pBufUp++;							
									pBufUp[0]	= LLBYTE(dwDI);
									pBufUp[1]	= LHBYTE(dwDI);
									pBufUp[2]	= HLBYTE(dwDI);
									pBufUp[3]	= HHBYTE(dwDI);
									pBufUp		+= 4;
									
									memcpy(pBufUp,&pJLRx->pBuf[dwOffset+10+4],byLen-4);
									Sub33(pBufUp,(BYTE)(byLen-4));
									pBufUp		+= (BYTE)(byLen-4);
									wTxLen		+= (BYTE)(byLen-3);
									byDIOK++;
								}							
							}
							else
							{//97规约 
								BYTE byLen=pJLRx->pBuf[dwOffset+9]+2;
								if(byLen > 4)
								{
									pBufUp[0]	= byLen;
									pBufUp++;							
									pBufUp[0]	= LLBYTE(dwDI);
									pBufUp[1]	= LHBYTE(dwDI);
									pBufUp[2]	= HLBYTE(dwDI);
									pBufUp[3]	= HHBYTE(dwDI);
									pBufUp		+= 4;
									memcpy(pBufUp,&pJLRx->pBuf[dwOffset+10+2],byLen-4);
									Sub33(pBufUp,(BYTE)(byLen-4));
									pBufUp		+= (BYTE)(byLen-4);
									wTxLen		+= (BYTE)(byLen-3);
									byDIOK++;
								}							
							}								
						}
						else
						{
							if(byDIOK == 0)
							{
								dtuUp.pAfn10F10up->byDataFlagNum = 1;
								wTxLen		+= 5;
								pBufUp[0]	= 4;
								pBufUp++;							
								pBufUp[0]	= LLBYTE(dwDI);
								pBufUp[1]	= LHBYTE(dwDI);
								pBufUp[2]	= HLBYTE(dwDI);
								pBufUp[3]	= HHBYTE(dwDI);
								dtuUp.pAfn10F10up->byResult		= 2;								
							}
							break;
						}
					}
					else
					{						
						if(byDIOK == 0)
						{
							pJLRx = pGetJLRx();
							dtuUp.pAfn10F10up->byDataFlagNum = 1;
							wTxLen		+= 5;
							pBufUp[0]	= 4;
							pBufUp++;							
							pBufUp[0]	= LLBYTE(dwDI);
							pBufUp[1]	= LHBYTE(dwDI);
							pBufUp[2]	= HLBYTE(dwDI);
							pBufUp[3]	= HHBYTE(dwDI);
							if(pJLRx->dwWptr)
								dtuUp.pAfn10F10up->byResult = 4;
							else
								dtuUp.pAfn10F10up->byResult = 1;
						}
						break;
					}				
				}
				if((byI >= byDINum)||(byI >= 10) || byI)
				{
					dtuUp.pAfn10F10up->byResult = 5;
					dtuUp.pAfn10F10up->byDataFlagNum = byDIOK;
				}	
				shBaseUp._pCursor	= (void*)((DWORD)shBaseUp._pCursor + wTxLen + 9);
			}			
			MoveNext( &shBaseDwn, AT_AFN_10, FT_F10 );
			break;
#endif
		case FT_F12:
			dtuDwn.pAfn10F12dwn = (GB28_DATA_AFN10_F12_DWN*)Data( &shBaseDwn );
			SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn );
			sys_CfgTaskEx(dtuDwn.pAfn10F12dwn->wReportType,dtuDwn.pAfn10F12dwn->byTaskType,dtuDwn.pAfn10F12dwn->wTaskLen,&dtuDwn.pAfn10F12dwn->_byDataStartAddr);

			dtuDownArry.pAfn10F12ARRAY1=  (GB28_DATA_AFN10_F12_DWN_ARRAY1*)(&dtuDwn.pAfn10F12dwn->_byDataStartAddr+(dtuDwn.pAfn10F12dwn->wTaskLen*sizeof(BYTE)));

			if( sys_CfgTaskMeterEx(dtuDwn.pAfn10F12dwn->byTaskType,dtuDownArry.pAfn10F12ARRAY1->wMerteNum, (BYTE*)&dtuDownArry.pAfn10F12ARRAY1->_byArrayStartAddr) )
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			}
			else
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			}
			break;
		case FT_F13:
			dtuDwn.pAfn10F13dwn = (GB28_DATA_AFN10_F13_DWN*)Data( &shBaseDwn );
			//组上行报文
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F13, 0, GetAfn10FnSize(&shBaseUp, FT_F13, 1) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_10, FT_F13 );
			dtuUp.pAfn10F13up =  (GB28_DATA_AFN10_F13_UP*)Data( &shBaseUp );
			dtuUp.pAfn10F13up->byTaskType = dtuDwn.pAfn10F13dwn->byTaskType;
			wLen = getTaskExCfgNum(dtuUp.pAfn10F13up->byTaskType);
			dtuUp.pAfn10F13up->wMerteNum = wLen;	
			dtuUp.pAfn10F13up->wMerteSuccessNum = 0;
			dtuDownArry.pAfn10F13ARRAY = (GB28_DATA_AFN10_F13_UP_ARRAY*)&dtuUp.pAfn10F13up->_byArrayStartAddr;
			for ( wIndex=0; wIndex<wLen; ++wIndex )
			{
				if(TaskExCfgSuccess(wIndex,dtuUp.pAfn10F13up->byTaskType,&dtuDownArry.pAfn10F13ARRAY->arrMeterNo[0]))
				{
					++dtuDownArry.pAfn10F13ARRAY;
					dtuUp.pAfn10F13up->wMerteSuccessNum++;
				}
				else
				{
					continue;
				}
				if( (dtuUp.pAfn10F13up->wMerteSuccessNum%50 == 49) && ((wIndex+1)<wLen) )
				{
					MoveNext( &shBaseUp, AT_AFN_10, FT_F13 );
					AddEC( pAfnBaseDwn, &shBaseUp );
					AddTp( pAfnBaseDwn, &shBaseUp );
					Add(  &shBaseUp , ATE_TAIL, FT_NUL );
					//使用下一个缓冲区重新组帧
					_SmockWrite(  &afnBaseUp, &shBaseUp,  FO_MID);
					MoveFirst(  &shBaseUp  );
					AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F13, 0, GetAfn10FnSize(&shBaseUp, FT_F13, 1) );
					MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Add( &shBaseUp, AT_AFN_10, FT_F13 );
					dtuUp.pAfn10F13up = (GB28_DATA_AFN10_F13_UP*)Data( &shBaseUp );
					dtuUp.pAfn10F13up->wMerteNum=wLen;	
					dtuDownArry.pAfn10F13ARRAY = (GB28_DATA_AFN10_F13_UP_ARRAY*)&dtuUp.pAfn10F13up->_byArrayStartAddr;
				}
			}
			MoveNext( &shBaseUp, AT_AFN_10, FT_F13 );
			break;
		default: //F2~F248 备用
			Trace( "未知Fn处理，AFN10 F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
			//组上行报文
			if( WR_OK != SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) )
				return;
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			break;
		}
	}
	else
	{
        SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) ;
		if( byErrType==1 || byErrType==2 || byErrType==3 )
		{
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F4 );
			dtu00Up.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
			dtu00Up.pAfn00F4->byErrType = byErrType;
			memcpy( dtu00Up.pAfn00F4->byErrData,  byErrData, sizeof(byErrData) );
			MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
		}
	}
	
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
}

#endif //#if(MD_GB2008==YES)
