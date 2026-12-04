///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN09.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
// zhj  2014.5.29 修改09-F1版本号改为B.X.XX格式
// zhj  2014.6.05 修改DrawString函数防护不够和09-F9中取数组地址错误的BUG
// zhj  2014.6.13 加入河南自定义格式的09－F1
// zhj  2014.7.18 河南自定义09-F1中芯片厂家改为读取载波芯片代码
// zsm  2015.01.21增加读取内核编译的年月日 以区分内核版本，年-硬件年 月-硬件月  日-硬件日  09F01  专变日没有用
//////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN09.h"
#include "GB2008.h"
#include "GB2008Funs.h"
extern BOOL GetModuleInfo(char *cBuffer);
extern BOOL GetModuleCCID(char *cBuffer);
BOOL GetStringToInt(BYTE *byTime,char *pStr);
BOOL DrawString(char *pString,char *pValue,char *pResult);

static DWORD GetAfn09FnSize( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft, BYTE byMax );
//移动当前指针
void MoveNextAfn09Up( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor
					+ GetAfn09FnSize( pShBase, ft, 0 ) );
}
void MoveNextAfn09Dwn( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor);
}
DWORD GetAfn09FnSize( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft, BYTE byMax )
{
	CHECKPTR( pShBase, 0 );
	if ( ft==FT_F1 )
	{
		return sizeof(GB28_DATA_AFN09_F1);
	}
	else if ( ft==FT_F2)
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN09_F2)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN09_F2_ARRAY)*31;
		}
		return sizeof(GB28_DATA_AFN09_F2)-sizeof(BYTE)
				+ sizeof(GB28_DATA_AFN09_F2_ARRAY)*(((GB28_DATA_AFN09_F2*)Data(pShBase))->byComNum);
	}
	else if ( ft==FT_F3)
	{
		return sizeof(GB28_DATA_AFN09_F3);
	}
	else if ( ft>=FT_F4&&ft<=FT_F5 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN09_F4)-sizeof(BYTE)
					+ sizeof(GB28_DATA_INFO_CELL)*31;
		}
		return sizeof(GB28_DATA_AFN09_F4)-sizeof(BYTE)
				+ sizeof(GB28_DATA_INFO_CELL)*(((GB28_DATA_AFN09_F4*)Data(pShBase))->byInfoNum);
	}
	else if ( ft>=FT_F6&&ft<=FT_F7 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN09_F6)-sizeof(BYTE)
					+ sizeof(GB28_DATA_INFO_CELL)*31;
		}
		return sizeof(GB28_DATA_AFN09_F6)-sizeof(BYTE)
				+ sizeof(GB28_DATA_INFO_CELL)*(((GB28_DATA_AFN09_F6*)Data(pShBase))->byInfoNum);
	}
	else if ( ft==FT_F8 )
	{
		return sizeof(GB28_DATA_AFN09_F8);
	}
	else if( ft == FT_F9)
	{
		return sizeof(GB28_DATA_AFN09_F9);
	}
	else if( ft == FT_F10)
	{
		return sizeof(GB28_DATA_AFN09_F10);
	}
#if(MUSER == MAR_SHAN_DONG)
	else if ( ft==FT_F11 )
	{
		return sizeof(GB28_DATA_AFN09_F11) - sizeof(BYTE)
			+ sizeof(GB28_DATA_INFO_POINT)*(((GB28_DATA_AFN09_F11*)Data(pShBase))->wMPTabLen/2);
	}
#endif
	else
	{
		if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&&CTRL_DIR) ) 
		{//下行
			pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
		}
		//上行保持pShBase->_pCursor不变
		Trace( "未定义结构 GetAfn09FnSize F%d", ft );
	}
	return 0;
}
//处理AFN09请求
void DealAfn09( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	Fn_TYPE FnArray[8];
	WORD byI;//, pnArray[64];
	DWORD FnCnt, pnCnt;
	BYTE FnI, pnI;
#if(MUSER==MAR_CHONG_QING)
	TSysCfg *pSys=&gSysCfg;
	char buffer[9]={0};
#endif
#if(MUSER==MAR_SHAN_XI)
	TRouterInfo *pRInfo=(TRouterInfo*)GetRouterInfo();
#endif
	char VerBuf[50] = {0};
	char VerArr[6][9] = {0};
	char szCCID[21] = {0};
	char szTime[7] = {0};
	BYTE byData[3] = {0};
#if(MUSER == MAR_SHAN_DONG)
	WORD wMPCnt=0,wListLen=0,wListArry[MAX_MP_NUM/8];
#endif
	
	//与底层交互变量
	TGB2008	*p = (TGB2008*)GethApp();
	TRouterInfo *pRouterInfo = (TRouterInfo*)GetRouterInfo();
	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN09_UNION dtuUp;
	DATA_TYPE_AFN09_UNION_ARRAY dtuUpArry; //用来存放ARRAY指针
	GB28_DATA_SHELL_BASE shBaseUp; 
	DWORD dwTime;
	TTime time={0};
//	char szIP[20];
	BYTE byInd=0;
//	BYTE byLink,byCard, byInd=0;
// 	char szName[50];
// 	char sIMSI[18];
	CHECKPTR0(pRouterInfo);
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_09 ) )
	{
		return;
	}
	//组上行帧
	if ( WR_OK != SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_09, pAfnBaseDwn ) )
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
					Trace("AFN09严重错误无法继续.Dwn[%x], Up[%x]", Data(&shBaseDwn), Data(&shBaseUp) );
					return;
				}
				AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], GetAfn09FnSize(&shBaseUp, FnArray[FnI], 1 ) );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_09, FnArray[FnI] );
				switch( FnArray[FnI] ) 
				{
				case FT_F1://终端版本信息 p0
					dtuUp.pAfn09F1 = (GB28_DATA_AFN09_F1*)Data( &shBaseUp );
#if(MOEM == OEM_WISDOM)	
				//1.厂商代号
				#if(MUSER == MAR_HE_NAN) // zhj 2014.6.13
					memcpy( dtuUp.pAfn09F1->szDemo, "YTWS", sizeof(dtuUp.pAfn09F1->szDemo) );
				#else
					memcpy( dtuUp.pAfn09F1->szDemo, "DWSD", sizeof(dtuUp.pAfn09F1->szDemo) );
				#endif
				//2.设备编号
				#if(MT_MODULE == MT_DF6203_FK)
					#if(MUSER==MAR_CHONG_QING)
						sprintf(buffer, "%x",pSys->dwMins_BD); 
						memcpy( dtuUp.pAfn09F1->szDevNo, buffer, sizeof(dtuUp.pAfn09F1->szDevNo) );
					#elif(MUSER == MAR_HE_NAN) //河南定义：集中器14年国网第1批-I型 zhj 2014.6.13
						memcpy( dtuUp.pAfn09F1->szDevNo, "DJ14G1-I", sizeof(dtuUp.pAfn09F1->szDevNo) );
					#else
						memcpy( dtuUp.pAfn09F1->szDevNo, "DF6203", sizeof(dtuUp.pAfn09F1->szDevNo) );
					#endif
				#elif(MT_MODULE == MT_DF6204)
					memcpy( dtuUp.pAfn09F1->szDevNo, "DF6204", sizeof(dtuUp.pAfn09F1->szDevNo) );				
				#endif
#else //四川合通科技	
					memcpy( dtuUp.pAfn09F1->szDemo, "HTKJ", sizeof(dtuUp.pAfn09F1->szDemo) );
					memcpy( dtuUp.pAfn09F1->szDevNo, "HT6203", sizeof(dtuUp.pAfn09F1->szDevNo) );
#endif
					
#if(MUSER==MAR_CHONG_QING)
					memcpy( dtuUp.pAfn09F1->szSSoftVer, "CQ01",sizeof(dtuUp.pAfn09F1->szSSoftVer));
#else
					//3.终端软件版本号 zhj  2014.5.29
					if(MVER_SOFTWARE > 0xC000) //原1101000版本格式
					{
						DF_sprintf( dtuUp.pAfn09F1->szSSoftVer, "%d%d%02d", 
						MVER_SOFTWARE/100000, (MVER_SOFTWARE%100000)/1000, (MVER_SOFTWARE%1000) );
					}
					else //新B.x.xx版本格式
					{
						DF_sprintf( dtuUp.pAfn09F1->szSSoftVer, "%X%X%02X", 
						HIBYTE(MVER_SOFTWARE)>>4, HIBYTE(MVER_SOFTWARE)&0x0F, LOBYTE(MVER_SOFTWARE) );
					}
#endif
					//4.终端软件发布日期
					dwTime = 0;
					dtuUp.pAfn09F1->dtSoftRelTime.byYear = Var.AppInfo[1];
					dtuUp.pAfn09F1->dtSoftRelTime.byMon = Var.AppInfo[2];
					dtuUp.pAfn09F1->dtSoftRelTime.byDay = Var.AppInfo[3];
					//5.终端配置容量信息码、硬件版本、通信协议版本号
#if(MUSER==MAR_CHONG_QING)
					memcpy( dtuUp.pAfn09F1->szSCap,"DJGZ33-6203",sizeof(dtuUp.pAfn09F1->szSCap));
					memcpy( dtuUp.pAfn09F1->szHDVer, "CQ01", sizeof(dtuUp.pAfn09F1->szHDVer) );
					memcpy( dtuUp.pAfn09F1->szRuleVer, "CQ04", sizeof(dtuUp.pAfn09F1->szRuleVer) );
#elif(MUSER==MAR_SHAN_DONG)
					DF_sprintf( dtuUp.pAfn09F1->szSCap, "%02x%02x%02x", Var.AppInfo[4], Var.AppInfo[5],Var.AppInfo[6] );
					memcpy( dtuUp.pAfn09F1->szHDVer, "1.0", sizeof(dtuUp.pAfn09F1->szHDVer) );
					memcpy( dtuUp.pAfn09F1->szRuleVer, "1376", sizeof(dtuUp.pAfn09F1->szRuleVer) );
#elif(MUSER==MAR_HE_NAN)
					memcpy( dtuUp.pAfn09F1->szSCap, "16M/128M", sizeof(dtuUp.pAfn09F1->szSCap) );
					memcpy( dtuUp.pAfn09F1->szHDVer, "1.0", sizeof(dtuUp.pAfn09F1->szHDVer) );
					memcpy( dtuUp.pAfn09F1->szRuleVer, "1376", sizeof(dtuUp.pAfn09F1->szRuleVer) );
#else
					DF_sprintf( dtuUp.pAfn09F1->szSCap, "%02x%02x%02x", Var.AppInfo[4], Var.AppInfo[5],Var.AppInfo[6] );
					memcpy( dtuUp.pAfn09F1->szHDVer, "1.0", sizeof(dtuUp.pAfn09F1->szHDVer) );
					memcpy( dtuUp.pAfn09F1->szRuleVer, "1300", sizeof(dtuUp.pAfn09F1->szRuleVer) );
#endif
					//6.终端硬件发布日期
					dtuUp.pAfn09F1->dtHDRelTime.byDay = Bin2Bcd(KernelVerRead(0));
					dtuUp.pAfn09F1->dtHDRelTime.byMon = Bin2Bcd(KernelVerRead(1));
					dtuUp.pAfn09F1->dtHDRelTime.byYear = Bin2Bcd(KernelVerRead(2));
#if(MUSER==MAR_SHAN_XI)
					//设备编号（山西扩展）
					memcpy( dtuUp.pAfn09F1->szProductor, "0122", sizeof(dtuUp.pAfn09F1->szProductor) );
					if((pRInfo->szFactory[0]==0) && (pRInfo->szFactory[1]==0))
					{
						dtuUp.pAfn09F1->szChip[0] = 0xAA;
						dtuUp.pAfn09F1->szChip[1] = 0xAA;
					}
					else	//zhj 2014.7.18
					{
						dtuUp.pAfn09F1->szChip[0] = pRInfo->szFactory[0];
						dtuUp.pAfn09F1->szChip[1] = pRInfo->szFactory[1];
					}
#endif
					break;
				case FT_F2: //输入输出及通信端口配置 p0
					//组上行报文
					dtuUp.pAfn09F2 = (GB28_DATA_AFN09_F2*)Data( &shBaseUp );
					dtuUp.pAfn09F2->byPulseNum = 0;//MAX_PULSE_INPUT;
					dtuUp.pAfn09F2->bySwitchInNum = MAX_YX_INPUT;
					dtuUp.pAfn09F2->bySimNum = 1;//64;
					dtuUp.pAfn09F2->bySwitchOutNum = 0;//0xEE;
					dtuUp.pAfn09F2->wMPNumMax = MAX_MP_NUM;
					dtuUp.pAfn09F2->wUpRevBufSize = MAX_RXDFM_SIZE;
					dtuUp.pAfn09F2->wUpSndBufSize = MAX_TXDFM_SIZE;
					memset( dtuUp.pAfn09F2->byMACAddr, 0, sizeof(dtuUp.pAfn09F2->byMACAddr) );

					dtuUp.pAfn09F2->byComNum = MNUM_SERIAL-2; //减维护、上行口
					dtuUpArry.pAfn09F2Arry = (GB28_DATA_AFN09_F2_ARRAY*)&dtuUp.pAfn09F2->_byArrayStartAddr;
					for ( byI=0; byI<dtuUp.pAfn09F2->byComNum; ++byI )
					{
						dtuUpArry.pAfn09F2Arry[byI].wMaxDevNum = MAX_MP_NUM;

						dtuUpArry.pAfn09F2Arry[byI].dwMaxBaud = 19200;

						dtuUpArry.pAfn09F2Arry[byI].wRevBufSize = MAX_RX645FM_SIZE;
						dtuUpArry.pAfn09F2Arry[byI].wSndBufSize = MAX_TX645FM_SIZE;
						dtuUpArry.pAfn09F2Arry[byI].wPortNo = byI+1;
					}
					break;
				case FT_F3: //其他配置 p0
					//组上行报文
					dtuUp.pAfn09F3 = (GB28_DATA_AFN09_F3*)Data( &shBaseUp );
					dtuUp.pAfn09F3->wMPNumMax = MAX_MP_NUM;
					dtuUp.pAfn09F3->byGrpNumMax = MAX_GRP_NUM;	
					dtuUp.pAfn09F3->byTaskNumMax = MAX_FKTASK_NUM;	
					dtuUp.pAfn09F3->byDiffGrpNumMax = 0;

					dtuUp.pAfn09F3->byFvNumMax = FL_NUM;

					dtuUp.pAfn09F3->byMPFrzDenMax = 1;
					dtuUp.pAfn09F3->byGrpWFrzMax = 1;
					dtuUp.pAfn09F3->byGrpvarFrzMax = 1;
					dtuUp.pAfn09F3->byGrpWhFrzMax = 1;
					dtuUp.pAfn09F3->byGrpvarhFrzMax = 1;
					dtuUp.pAfn09F3->byDaySaveMax = DAYS_SAVE;
					dtuUp.pAfn09F3->byMonSaveMax = MONS_SAVE;
					dtuUp.pAfn09F3->byTKProjMax = 0;
					dtuUp.pAfn09F3->byXBNumMax = XB_NUM;
					dtuUp.pAfn09F3->byWGBCMax = 0;
					dtuUp.pAfn09F3->byMostUsrMax = 10;

					dtuUp.pAfn09F3->wUserHFlag = 0xFE;	//支持的用户大类号标志		BS16	2
					memset(dtuUp.pAfn09F3->byUsrLNum, 0, sizeof(dtuUp.pAfn09F3->byUsrLNum) );//支持0~15号用户大类下的用户小类号个数	0~16	BIN	1
					dtuUp.pAfn09F3->byUsrLNum[0] = 1;	//1号大类支持1个小类
					dtuUp.pAfn09F3->byUsrLNum[1] = 1;	//1号大类支持1个小类

					break;
				case FT_F4: //参数配置 p0
					//组上行报文
					dtuUp.pAfn09F4 = (GB28_DATA_AFN09_F4*)Data( &shBaseUp );
					dtuUp.pAfn09F4->byInfoNum = 11;
					dtuUpArry.pInfoCell = (GB28_DATA_INFO_CELL*)&dtuUp.pAfn09F4->_byArryStartAddr;
					dtuUpArry.pInfoCell[0].byInfoFlag = 0xFF;
					dtuUpArry.pInfoCell[1].byInfoFlag = 0xFE;
					dtuUpArry.pInfoCell[2].byInfoFlag = 0xFF;
					dtuUpArry.pInfoCell[3].byInfoFlag = 0x0D;
					dtuUpArry.pInfoCell[4].byInfoFlag = 0x0;
					dtuUpArry.pInfoCell[5].byInfoFlag = 0xFF;
					dtuUpArry.pInfoCell[6].byInfoFlag = 0x01;
					dtuUpArry.pInfoCell[7].byInfoFlag = 0x7F;
					dtuUpArry.pInfoCell[8].byInfoFlag = 0x0F;
					dtuUpArry.pInfoCell[9].byInfoFlag = 0x0F;
					dtuUpArry.pInfoCell[10].byInfoFlag = 0x07;					
					break;
				case FT_F5: //控制配置 p0
					//组上行报文
					dtuUp.pAfn09F5 = (GB28_DATA_AFN09_F5*)Data( &shBaseUp );
					dtuUp.pAfn09F5->byInfoNum = 7;
					dtuUpArry.pInfoCell = (GB28_DATA_INFO_CELL*)&dtuUp.pAfn09F5->_byArryStartAddr;
#if(MFK_EK || MFK_PK)
					dtuUpArry.pInfoCell[0].byInfoFlag = 0x03;
					dtuUpArry.pInfoCell[1].byInfoFlag = 0xCF;
					dtuUpArry.pInfoCell[2].byInfoFlag = 0xCF;
					dtuUpArry.pInfoCell[3].byInfoFlag = 0xDF;
					dtuUpArry.pInfoCell[4].byInfoFlag = 0x3F;
#	if(MAX_CAP_NUM)
					dtuUpArry.pInfoCell[5].byInfoFlag = 0x03;
#	else
					dtuUpArry.pInfoCell[5].byInfoFlag = 0x00;
#	endif
					dtuUpArry.pInfoCell[6].byInfoFlag = 0x1F;
#else
					dtuUpArry.pInfoCell[0].byInfoFlag = 0x00;
					dtuUpArry.pInfoCell[1].byInfoFlag = 0x00;
					dtuUpArry.pInfoCell[2].byInfoFlag = 0x00;
					dtuUpArry.pInfoCell[3].byInfoFlag = 0x00;
					dtuUpArry.pInfoCell[4].byInfoFlag = 0x00;
#	if(MAX_CAP_NUM)
					dtuUpArry.pInfoCell[5].byInfoFlag = 0x00;
#	else
					dtuUpArry.pInfoCell[5].byInfoFlag = 0x00;
#	endif
					dtuUpArry.pInfoCell[6].byInfoFlag = 0x00;
#endif
					break;
				case FT_F6: //1类数据配置 p0
					//组上行报文
					dtuUp.pAfn09F6 = (GB28_DATA_AFN09_F6*)Data( &shBaseUp );
					dtuUp.pAfn09F6->wUserHFlag = BIT1;
					dtuUp.pAfn09F6->byInfoNum = 19;
					dtuUpArry.pInfoCell = (GB28_DATA_INFO_CELL*)&dtuUp.pAfn09F6->_byArryStartAddr;
					memset( dtuUpArry.pInfoCell, 0xFF, dtuUp.pAfn09F6->byInfoNum );
					//除掉不支持的
					dtuUpArry.pInfoCell[0].byInfoFlag = 0xFE;
					dtuUpArry.pInfoCell[1].byInfoFlag = 0x03;
					dtuUpArry.pInfoCell[6].byInfoFlag = 0x01;
					dtuUpArry.pInfoCell[7].byInfoFlag = 0x03;
					dtuUpArry.pInfoCell[8].byInfoFlag = 0x07;
					dtuUpArry.pInfoCell[9].byInfoFlag = 0x01;
					dtuUpArry.pInfoCell[10].byInfoFlag = 0x0F;
					dtuUpArry.pInfoCell[12].byInfoFlag = 0x7F;
					dtuUpArry.pInfoCell[14].byInfoFlag = 0x0F;
					dtuUpArry.pInfoCell[15].byInfoFlag = 0x01;					
					break;
				case FT_F7: //2类数据配置 p0
					//组上行报文
					dtuUp.pAfn09F7 = (GB28_DATA_AFN09_F7*)Data( &shBaseUp );

					dtuUp.pAfn09F7->wUserHFlag = BIT1;
					dtuUp.pAfn09F7->byInfoNum = 25;
					dtuUpArry.pInfoCell = (GB28_DATA_INFO_CELL*)&dtuUp.pAfn09F7->_byArryStartAddr;
					memset( dtuUpArry.pInfoCell, 0xFF, dtuUp.pAfn09F7->byInfoNum );
					//除掉不支持的
					dtuUpArry.pInfoCell[1].byInfoFlag = 0x0F;
					dtuUpArry.pInfoCell[4].byInfoFlag = 0x7F;
					dtuUpArry.pInfoCell[5].byInfoFlag = 0x3F;
					dtuUpArry.pInfoCell[6].byInfoFlag = 0x3F;
					dtuUpArry.pInfoCell[7].byInfoFlag = 0x3F;
					dtuUpArry.pInfoCell[8].byInfoFlag = 0x03;
					dtuUpArry.pInfoCell[7].byInfoFlag = 0x7F;
					dtuUpArry.pInfoCell[9].byInfoFlag = 0x0F;
					dtuUpArry.pInfoCell[11].byInfoFlag = 0x7F;
					dtuUpArry.pInfoCell[13].byInfoFlag = 0x3F;					
					dtuUpArry.pInfoCell[14].byInfoFlag = 0x3F;					
					dtuUpArry.pInfoCell[15].byInfoFlag = 0x0F;					
					dtuUpArry.pInfoCell[16].byInfoFlag = 0x03;					
					dtuUpArry.pInfoCell[17].byInfoFlag = 0x02;					
					dtuUpArry.pInfoCell[18].byInfoFlag = 0x0F;					
					dtuUpArry.pInfoCell[24].byInfoFlag = 0x0F;					
					break;
				case FT_F8: //事件记录配置 p0
					//组上行报文
					dtuUp.pAfn09F8 = (GB28_DATA_AFN09_F8*)Data( &shBaseUp );
					memset( dtuUp.pAfn09F8->byEventFlag, 0xFF, 4 ); //ERC1-32
					dtuUp.pAfn09F8->byEventFlag[4] = 0x07;//ERC33~35
					memset( &dtuUp.pAfn09F8->byEventFlag[5], 0, 3 );
					break;
				case FT_F9://///////////////////////////后续完善
					dtuUp.pAfn09F9 = (GB28_DATA_AFN09_F9*)Data( &shBaseUp );
					if ( !GetModuleInfo( VerBuf ) )
						break;
					if( DrawString( VerBuf, "\r\n", &VerArr[0][0]) )
					{
						memcpy( dtuUp.pAfn09F9->szCtdDev, &VerArr[0][0], sizeof(dtuUp.pAfn09F9->szCtdDev));  //厂商
						memcpy( dtuUp.pAfn09F9->szModType, &VerArr[1][0], sizeof(dtuUp.pAfn09F9->szModType));//模块型号
						memcpy( dtuUp.pAfn09F9->szSoftVer, &VerArr[2][0], sizeof(dtuUp.pAfn09F9->szSoftVer));//软件版本
						//软件发布时间
						memcpy( szTime, &VerArr[3][0], 6);
						if (!GetStringToInt(byData,szTime))
							break;
						dtuUp.pAfn09F9->dtSoftRelTime.byDay = Bin2Bcd( byData[0] );
						dtuUp.pAfn09F9->dtSoftRelTime.byMon = Bin2Bcd( byData[1] );
						dtuUp.pAfn09F9->dtSoftRelTime.byYear = Bin2Bcd( byData[2] );
						//硬件版本
						memcpy( dtuUp.pAfn09F9->szHWVer, &VerArr[4][0], sizeof(dtuUp.pAfn09F9->szHWVer));
						//硬件发布时间
						memset(szTime,0,sizeof(szTime));
						memset(byData,0,sizeof(byData));
						memcpy( szTime, &VerArr[5][0], 6);
						if (!GetStringToInt(byData,szTime))
							break;
						dtuUp.pAfn09F9->dtHWRelTime.byDay = Bin2Bcd( byData[0] );
						dtuUp.pAfn09F9->dtHWRelTime.byMon = Bin2Bcd( byData[1] );
						dtuUp.pAfn09F9->dtHWRelTime.byYear = Bin2Bcd( byData[2] );
					}
					if ( GetModuleCCID( szCCID ) )
					{
						memcpy( dtuUp.pAfn09F9->szSIMId, szCCID, sizeof(dtuUp.pAfn09F9->szSIMId));
					}
					break;
				case FT_F10:
					dtuUp.pAfn09F10 = (GB28_DATA_AFN09_F10*)Data( &shBaseUp);
                    dtuUp.pAfn09F10->Address.by1 = pRouterInfo->szMainNet[5];
                    dtuUp.pAfn09F10->Address.by2 = pRouterInfo->szMainNet[4];
                    dtuUp.pAfn09F10->Address.by3 = pRouterInfo->szMainNet[3];
                    dtuUp.pAfn09F10->Address.by4 = pRouterInfo->szMainNet[2];                    
                    dtuUp.pAfn09F10->Address.by5 = pRouterInfo->szMainNet[1];
                    dtuUp.pAfn09F10->Address.by6 = pRouterInfo->szMainNet[0];					
					memcpy (dtuUp.pAfn09F10->RouDemo,pRouterInfo->szFactory,sizeof(dtuUp.pAfn09F10->RouDemo));
					memcpy (dtuUp.pAfn09F10->RouChip,pRouterInfo->szChip,sizeof(dtuUp.pAfn09F10->RouChip));
					dtuUp.pAfn09F10->VerTime.byYear=Bin2Bcd ((BYTE)((pRouterInfo->szPrgTime[2]-48)*10+(pRouterInfo->szPrgTime[3]-48)));
					dtuUp.pAfn09F10->VerTime.byMon=Bin2Bcd ((BYTE)((pRouterInfo->szPrgTime[5]-48)*10+(pRouterInfo->szPrgTime[6]-48)));
					dtuUp.pAfn09F10->VerTime.byDay=Bin2Bcd ((BYTE)((pRouterInfo->szPrgTime[8]-48)*10+(pRouterInfo->szPrgTime[9]-48)));
					dtuUp.pAfn09F10->Ver2=Bin2Bcd ((BYTE)((pRouterInfo->szVer[0]-48)*10+(pRouterInfo->szVer[1]-48)));
					dtuUp.pAfn09F10->Ver1=Bin2Bcd ((BYTE)((pRouterInfo->szVer[2]-48)*10+(pRouterInfo->szVer[3]-48)));
					break;
#if(MUSER == MAR_SHAN_DONG)
				case FT_F11:
					dtuUp.pAfn09F11 = (GB28_DATA_AFN09_F11*)Data(&shBaseUp);
					dtuUp.pAfn09F11->wMPCnt = 0;
					dtuUp.pAfn09F11->wMPTabLen = 0;
					dtuUpArry.pInfoPoint = (GB28_DATA_INFO_POINT*)&dtuUp.pAfn09F11->byArryAddress;
					if( ReadValidMP( &wMPCnt, &wListLen, wListArry ) )
					{
						dtuUp.pAfn09F11->wMPCnt = wMPCnt;
						dtuUp.pAfn09F11->wMPTabLen = wListLen*2;
						for( byI=0; byI<wListLen; byI++ )
							dtuUpArry.pInfoPoint[byI].wInfoDA = wListArry[byI];
					}
					break;
#endif
				default:
					MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Trace( "未知Fn处理, DealAfn09 F%d", FnArray[FnI] );
					goto ENDWHILE;
				}//switch
				MoveNext( &shBaseUp, AT_AFN_09, FnArray[FnI] );
				if ( !MoveNext( &shBaseDwn, AT_AFN_09, FnArray[FnI] ) )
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

/**************************************************
//	函 数 名 : GetStringToInt
//	函数功能 : 将数字字符串转换成相应的整数
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013年3月11日
//	返 回 值 : BOOL
//	参数说明 : BYTE *byTime 数组指针
            // char *pStr--数字字符串指针
**************************************************/
BOOL GetStringToInt(BYTE *byTime,char *pStr)
{
	BYTE byI,byIn=0,byInd=0;
	char szTmp[2];
	if ( strlen(pStr)==0 )
		return FALSE;
	for(byI=0;byI<strlen(pStr);byI+=2)
	{
		memcpy( szTmp,&pStr[byI],2);
		for( byIn=0; szTmp[byIn]>='0'&&szTmp[byIn]<='9'; byIn++)
		{
			byTime[byInd] = 10*byTime[byInd] + (szTmp[byIn] - '0');
		}
		byInd++;
	}
	return TRUE;
}

/**************************************************
//	函 数 名 : DrawString
//	函数功能 : 将字符串提取出来
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013年3月11日
//	返 回 值 : BOOL
//	参数说明 : char *pString  
//             char *pValue  要查找的字符串
//             char *pResult 结果数组指针
**************************************************/
BOOL DrawString(char *pString,char *pValue,char *pResult)
{
char *pStr = pString;
char *pTmp=0;
BYTE i,byNum=0;

	for (i=0;i<strlen(pStr);i++)
	{//统计 "\r\n"的个数
		if(pStr[i]=='\r')
			byNum++;
	}
	if ( !byNum )
		return FALSE;
	for (i=0;(i<byNum)&&(i<6);i++)
	{
		pTmp = strstr( pStr, pValue);
		if(NULLP == pTmp)
			break;
		memcpy( pResult, pStr,  min(pTmp-pStr,8));
		pResult += 9;
		pStr = pTmp+2;//指向下一个有效字符
	}
	return TRUE;
}

#endif //#if(MD_GB2008==YES)
