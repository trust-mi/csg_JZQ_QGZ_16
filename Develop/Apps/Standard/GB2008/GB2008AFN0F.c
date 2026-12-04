///////////////////////////////////////////////////////////////
//	文 件 名 :GB2008AFN0F.c
//	文件功能 :文件传输
//	作    者 : 
//	创建时间 : 2010年10月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 2014.4.19 将五处升级文件名由df6203统一改为df6203b
// zhj  2014.6.05 修改文件传输处理，区分文件标识，支持对终端和本地通信模块的升级，其它否认
// wbw 140722 add 增加特殊参数专用命令
// wbw 2014.7.24 add 增加写交采被抄地址
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0F.h"
#include "GB2008.h"
#include "GB2008Funs.h"

char  FileName[13];
char  FileTempName[13];
DWORD FileLen;
extern BOOL GB28CheckPassWord( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE *szPwd, BYTE *rErrType, BYTE rErrData[16] );
extern BOOL GetFileFullName(char *szfileName,char *szFullName);
char  szTmpName[13]="~"FILE_UPDATE".gz";
static DWORD dwOffsetIndex=0;
extern void InversionBuf(DWORD BufLen, BYTE *pBuf);
extern BOOL RT_RecFile(BYTE *pFile, WORD wLen, WORD *pwOkSegNo);

//afn0F下行报文移动当前指针
void MoveNextAfn0Fdwn( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	switch( ft )
	{
	case FT_F1:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN0F_F1_DWN) - sizeof(BYTE)
					+ ((GB28_DATA_AFN0F_F1_DWN*)Data(pShBase))->wDataLen*sizeof(BYTE) );
		break;
	case FT_F10:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN0F_F10_DWN) );
		break;
	case FT_F11:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN0F_F11_DWN) );
		break;
	default:
		if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
		{//下行
			pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
		}
		//上行保持pShBase->_pCursor不变
		Trace( "未定义结构 MoveNextAfn0F F%d", ft );
		break;
	}
}
//afn0F上行报文移动当前指针
void MoveNextAfn0Fup( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	switch( ft )
	{
	case FT_F1:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN0F_F1_UP));
		break;
	case FT_F10:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN0F_F10_UP) );
		break;
	case FT_F11:
		pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ sizeof(GB28_DATA_AFN0F_F11_UP) );
		break;
	default:
		if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
		{//下行
			pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
		}
		//上行保持pShBase->_pCursor不变
		Trace( "未定义结构 MoveNextAfn0F F%d", ft );
		break;
	}
}

DWORD GetAfn0FFnSize( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
	CHECKPTR( pShBaseUp, 0 );
	switch( ft )
	{
	case FT_F1:
		return sizeof(GB28_DATA_AFN0F_F1_UP) + 255;
	case FT_F10:
		return sizeof(GB28_DATA_AFN0F_F10_UP);
	case FT_F11:
		return sizeof(GB28_DATA_AFN0F_F11_UP);
	default:
		//上行保持pShBase->_pCursor不变
		Trace( "未定义结构 GetAfn0FFnSize F%d", ft );
		break;
	}
	return 0;
}

//处理AFN0F请求
void DealAfn0F( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	TGB2008 *p = (TGB2008*)GethApp();
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN0F_UNION_DWN dtuDwn;
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN0F_UNION_UP dtuUp;
	GB28_DATA_SHELL_BASE shBaseUp;
	WORD wSegSum;	//总段数	
	DWORD dwSegNo=0;	//段序号
	WORD wOkSegNo;
	BYTE byRc;
	TSysCfgEx *pSysCfgEx=&gSysCfgEx;
	DWORD dwValue[10];
	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0F ) )
	{
		return;
	}
	if ( !MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL ) )
	{
		return;
	}
	//组上行帧
	if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0F, pAfnBaseDwn ) )
	{
		return;
	}

	if ( GB28CheckPassWord( pAfnBaseDwn, PW(pAfnBaseDwn)->szPW, NULLP, NULLP ) )
	{
		switch( GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) )
		{
		case FT_F1://确认
			dtuDwn.pAfn0FF1dwn = (GB28_DATA_AFN0F_F1_DWN*)Data( &shBaseDwn );

			wSegSum = dtuDwn.pAfn0FF1dwn->wSectCnt;
			dwSegNo = dtuDwn.pAfn0FF1dwn->dwIOffset;
			if(dwSegNo >= wSegSum && dwSegNo>0)
				return;
			//文件头
			if(dtuDwn.pAfn0FF1dwn->byFileID==0) //清除传输文件
			{
				char szFullTempName[80];
				if(strlen(szTmpName)>1)
				{
					GetFileFullName(szTmpName,szFullTempName);
					szFullTempName[79]='\0';
					FileDelete(szFullTempName); 
					memset(pSysCfgEx->byFileFlag,0xFF,128);
				}
				wOkSegNo =0;
			}
			else if(dtuDwn.pAfn0FF1dwn->byFileID == 1) //终端升级文件
			{
				if(dwSegNo == 0)
				{
					byRc = RecFileHead((BYTE*)&dtuDwn.pAfn0FF1dwn->wSectCnt,&wOkSegNo);
				}
				else if(dtuDwn.pAfn0FF1dwn->byFileArrib==1 || ((wSegSum==dwSegNo)&&dwSegNo>0)) //结束针
				{
					byRc =RecFileTail((BYTE*)&dtuDwn.pAfn0FF1dwn->wSectCnt,&wOkSegNo);
				}
				else // 中间
					byRc = RecFile((BYTE*)&dtuDwn.pAfn0FF1dwn->wSectCnt,&wOkSegNo);
				pSysCfgEx->byFileFlag[dwSegNo/8] ^= (1<<(dwSegNo%8));
			}			
			else if(dtuDwn.pAfn0FF1dwn->byFileID == 3) //本地通信模块升级文件
			{
				RT_RecFile((BYTE*)&dtuDwn.pAfn0FF1dwn->byFileID,(WORD)(dtuDwn.pAfn0FF1dwn->wDataLen+11),&wOkSegNo);
			}
			else //其它升级文件（远程通信模块、采集器、采集器通信模块）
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

			//组上行帧
			if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0F, pAfnBaseDwn ) )
			{
				return;
			}

			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, GetAfn0FFnSize(&shBaseUp, FT_F1) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_0F, FT_F1 );
			
			dtuUp.pAfn0FF1up = (GB28_DATA_AFN0F_F1_UP*)Data( &shBaseUp );
			//已正确接收段数
			if(wOkSegNo>wSegSum)
				wOkSegNo = 0;
			dtuUp.pAfn0FF1up->dwIOffset = wOkSegNo;
			//错误代码
			MoveNext( &shBaseUp, AT_AFN_0F, FT_F1 );
			MoveNext( &shBaseDwn, AT_AFN_0F, FT_F1 );
			break;
		case FT_F10: //wbw 140722 add 修改特殊参数专用命令
			if ( ( PW(pAfnBaseDwn)->szPW[3] == 0xdf
			&&PW(pAfnBaseDwn)->szPW[2] == 0x62
			&&PW(pAfnBaseDwn)->szPW[1] == 0x03
			&&PW(pAfnBaseDwn)->szPW[0] == 0x00)	)
				{
					dtuDwn.pAfn0FF10dwn = (GB28_DATA_AFN0F_F10_DWN*)Data( &shBaseDwn );
					//if(dtuDwn.pAfn0FF10dwn->byType == 1)
					{
						dwValue[0] = dtuDwn.pAfn0FF10dwn->byType1;
						dwValue[1] = dtuDwn.pAfn0FF10dwn->byRouter;
						sys_CfgWriteIni(0x1,dwValue);
						dwValue[0] = dtuDwn.pAfn0FF10dwn->dwType2;
						dwValue[1] = dtuDwn.pAfn0FF10dwn->byFlags;
						sys_CfgWriteIni(0x2,dwValue);
					}
					//组上行帧
					if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0F, pAfnBaseDwn ) )
					{
						return;
					}
					AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F10, 0, GetAfn0FFnSize(&shBaseUp, FT_F10) );
					MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Add( &shBaseUp, AT_AFN_0F, FT_F10 );
					dtuUp.pAfn0FF10up = (GB28_DATA_AFN0F_F10_UP*)Data( &shBaseUp );
					if(sys_CfgReadIni(0x3,dwValue))
					{
						dtuUp.pAfn0FF10up->byRouter = (BYTE)dwValue[0];
						dtuUp.pAfn0FF10up->dwType2 = dwValue[1];
					}
					MoveNext( &shBaseUp, AT_AFN_0F, FT_F10 );
					MoveNext( &shBaseDwn, AT_AFN_0F, FT_F10 );
				}			
			break;
		case FT_F11: //wbw 2014.7.24 add 增加写交采被抄地址
			if ( ( PW(pAfnBaseDwn)->szPW[3] == 0xdf
			&&PW(pAfnBaseDwn)->szPW[2] == 0x62
			&&PW(pAfnBaseDwn)->szPW[1] == 0x03
			&&PW(pAfnBaseDwn)->szPW[0] == 0x00)	)
			{
				TMeterPara *pPara=&MeterPara;
				WORD wOffset;
					dtuDwn.pAfn0FF11dwn = (GB28_DATA_AFN0F_F11_DWN*)Data( &shBaseDwn );			
					if(dtuDwn.pAfn0FF11dwn->byRWFlag) //设置命令
					{
						memcpy(&pPara->FSubPara11.DeviceNo[0],dtuDwn.pAfn0FF11dwn->byNumArray,6);
						InversionBuf(6,&pPara->FSubPara11.DeviceNo[0]);
						wOffset		= (WORD)((DWORD)pPara->FSubPara11.DeviceNo-(DWORD)&pPara->WeekStatus);
						WritePara2(wOffset,pPara->FSubPara11.DeviceNo,18);
					}
					//组上行帧
					if ( WR_ERR == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0F, pAfnBaseDwn ) )
					{
						return;
					}
					AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F11, 0, GetAfn0FFnSize(&shBaseUp, FT_F11) );
					MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Add( &shBaseUp, AT_AFN_0F, FT_F11 );
					dtuUp.pAfn0FF11Up = (GB28_DATA_AFN0F_F11_UP*)Data( &shBaseUp );
					dtuUp.pAfn0FF11Up->byRWFlag = 0;
					memcpy(dtuUp.pAfn0FF11Up->byNumArray,pPara->FSubPara11.DeviceNo,6);
					InversionBuf(6,dtuUp.pAfn0FF11Up->byNumArray);
					MoveNext( &shBaseUp, AT_AFN_0F, FT_F11 );
					MoveNext( &shBaseDwn, AT_AFN_0F, FT_F11 );
			}
			break;
		default: //F4~F248 备用
			Trace( "未知Fn处理，AFN0F F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
			break;
		}
	}
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
}


///////////////////////////////////////////////////////////////
//	函 数 名 : RecFileHead
//	函数功能 : 接收文件头
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2010年8月6日
//	返 回 值 : BYTE
//	参数说明 : BYTE *pBuf,WORD *pwOkSegNum
///////////////////////////////////////////////////////////////
BYTE RecFileHead(BYTE *pBuf,WORD *pwOkSegNum)
{
WORD wLen=0,wRPtr=0;
DWORD dwOffset;
TFileWrite FileW;
BOOL FileCreateFlag;
TFileInfo MyFile;
//TCFInfo CFI;
//TTime AppTime;
//char szFullName[80];
char szFullTempName[80];

	//wSegSum =  MW(pBuf[wRPtr+1],pBuf[wRPtr]);
	wRPtr  += 2;
	dwOffset = MDW(pBuf[wRPtr+3],pBuf[wRPtr+2],pBuf[wRPtr+1],pBuf[wRPtr]);
	wRPtr += 4;
	wLen  =  MW(pBuf[wRPtr+1],pBuf[wRPtr]);

	GetFileFullName(szTmpName,szFullTempName);

 	FileCreateFlag = TRUE;  //若无该文件，则需要创建
	if(FileGetInfo(szFullTempName,&MyFile))
	{//该文件存在
		if(MyFile.FileLen>wLen)
		{
			FileCreateFlag = FALSE;
			dwOffsetIndex = MyFile.FileLen;
			dwOffset = (dwOffsetIndex/wLen-1);
		}	
	}
	if(FileCreateFlag)
	{//创建一个文件
		wRPtr += 2;
		FileW.iszName = szFullTempName;
#if (UPDATE_DATA_REVERSE)
		InversionBuf(wLen,&pBuf[wRPtr]);
#endif
		FileW.ipvBuf = &pBuf[wRPtr];
		FileW.idwBufLen = wLen;
		FileW.idwOffset = 0;
		FileWrite(&FileW);
		dwOffsetIndex = wLen;
//		FileSetTime(FileTempName,&RecFile.Time);
		dwOffset = 0;
	}
	*pwOkSegNum = (WORD)(dwOffset);
	return FI_NOERR;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RecFileTail
//	函数功能 : 接收文件尾
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2010年8月6日
//	返 回 值 : BYTE
//	参数说明 : BYTE *pBuf,WORD *pwOkSegNum
///////////////////////////////////////////////////////////////
BYTE RecFileTail(BYTE *pBuf,WORD *pwOkSegNum)
{
WORD wLen,wRPtr=0;
char szFullName[80];
char szFullTempName[80];	
DWORD dwSegNo=0,DWriteErr=0;
TFileWrite	pW;	
TFileInfo MyFile;
TGB2008	*p = (TGB2008*)GethApp();
	//wSegSum = MW(pBuf[wRPtr+1],pBuf[wRPtr]);
	dwSegNo = MDW(pBuf[wRPtr+5],pBuf[wRPtr+4],pBuf[wRPtr+3],pBuf[wRPtr+2]);
	wRPtr += 6;
	wLen = MW(pBuf[wRPtr+1],pBuf[wRPtr]);
	GetFileFullName(szTmpName,szFullTempName);
	GetFileFullName(FILE_UPDATE".gz",szFullName);

	if(FileGetInfo(szFullTempName,&MyFile))
	{//该文件存在
		if(MyFile.FileLen!=dwOffsetIndex)
			dwOffsetIndex = MyFile.FileLen;
	}

	pW.iszName = szFullTempName;
	pW.idwOffset = dwOffsetIndex;
	pW.idwBufLen = wLen;
	wRPtr += 2;
#if (UPDATE_DATA_REVERSE)
	InversionBuf(wLen,&pBuf[wRPtr]);
#endif
	pW.ipvBuf = &pBuf[wRPtr];
	
	//写文件
	DWriteErr = FileWrite(&pW);
	if (DWriteErr==0)
	{
		FileDelete(szFullName);
		FileRename(szFullTempName,szFullName);
		if(strstr(szFullName,FILE_UPDATE".gz"))
		{
 		#if(!MOS_MSVC)	
			system("gzip -d /DF6203FS/UPDATE/"FILE_UPDATE".gz");	
			chmod("/DF6203FS/UPDATE/"FILE_UPDATE,S_IRWXU|S_IRWXG|S_IRWXO);
		#endif
		}
		*pwOkSegNum =(WORD)(dwSegNo);
		p->bResetSystem = 0x07;
	}
	else
	{
		*pwOkSegNum = 0;
	}
	return FI_NOERR;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RecFile
//	函数功能 : 接收文件体
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2010年8月6日
//	返 回 值 : BYTE
//	参数说明 : BYTE *pBuf,WORD *pwOkSegNum
///////////////////////////////////////////////////////////////
BYTE RecFile(BYTE *pBuf,WORD *pwOkSegNum)
{
TFileWrite	pW;
WORD wRPtr=0,wLen=0;
DWORD dwSegNo;
DWORD WriteErr;
char szFullTempName[80];

	//.wSegSum = MW(pBuf[wRPtr+1],pBuf[wRPtr]);
	dwSegNo = MDW(pBuf[wRPtr+5],pBuf[wRPtr+4],pBuf[wRPtr+3],pBuf[wRPtr+2]);
	wRPtr += 6;
	wLen = MW(pBuf[wRPtr+1],pBuf[wRPtr]);
	GetFileFullName(szTmpName,szFullTempName);
	pW.iszName = szFullTempName;
	pW.idwOffset = dwSegNo*wLen;
	pW.idwBufLen = wLen;
	wRPtr += 2;
#if (UPDATE_DATA_REVERSE)
	InversionBuf(wLen,&pBuf[wRPtr]);
#endif
	pW.ipvBuf = &pBuf[wRPtr];
	if(dwSegNo==0)
	{
		Trace("RecFile Error dwSegNo=0");
	}
	//写文件
	WriteErr = FileWrite(&pW);
	if(WriteErr==0)
	{
		dwOffsetIndex = (dwSegNo)*wLen;
		*pwOkSegNum = (WORD)(dwSegNo);
	}
	else
	{
		dwOffsetIndex = (dwSegNo-1)*wLen;
		*pwOkSegNum = (WORD)(dwSegNo-1);
	}
	return (WriteErr==0 ? FI_NOERR:FI_ERR);
}

#endif //#if(MD_GB2008==YES)
