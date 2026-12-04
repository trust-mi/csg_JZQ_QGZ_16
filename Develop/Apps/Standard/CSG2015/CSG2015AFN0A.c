#if(0)
///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0A.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
/*	历史记录 :
zd 2015年9月29日 增加终端组合统计标识的设置、修改终端硬件号，方便不同规格终端后期升级
YBJ 2015年9月29日 修改终端对时接口、修改终端月流量单位、修改差动规则参数数据类型
*//////////////////////////////////////////////////////////////
#endif
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
extern const TDI2Size afn04DI2Size[];
extern TVar Var;
const TDI2Size *afn0ADI2Size = &afn04DI2Size[0];
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
extern BOOL sys_CSGCjCfgRead(BYTE byPortNo,TCSGCJCfg *pCfg);
extern BYTE sys_CSGGetValidGTaskCnt(void);
extern BYTE sys_CSGGetValidFwdTaskCnt(void);
void MoveNextAfn0A( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	MoveNextAfn04(pShBase,dwDI);
}

DWORD GetAfn0ADISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	return GetAfn04DISize(pShBase,dwDI);
}
void DealAfn0A(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
BYTE byI,byDISetsCnt,bynJL;
WORD wMPCnt,wPn,wDIInc;		
TCSG_DATA_UNIT_ID tmpDUId;									//存储的临时的测量点信息和数据标识
TCSG_POINT		  afnPoint;								//各类型指针
FLAG_ARRAY_UNION  uArray;									//对于规约类型转换成数据库类型来存储
FLAG_UNION		  uFlag;									//标志集合，用于存储到数据库时判别存储的类型
DWORD			  dwCurDI;								//用于判断的初始DI
TDI2Size		  *pFirstDI2Size;									//加上数据集子项后的DI
BYTE			  byN;									//ERROR代码
TTime			  upTmpTime;
TCSGCJCfg		  tmpCjCfg;										
TCSGCalCfg		  tmpCalCfg;
TCSGDiffCfg		  tmpDiffCfg;
TPortSetCfg       tmpPortCfg;
DWORD			  dwTmpSecs;
DWORD			  dwBCDtmp;
BYTE *pByte;
	
	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0A ))
	{
		return;	
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0A, pAfnBaseDwn ) )
	{		
		do 
		{		
			tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);						
			//获取实际的DI和当前数据标识集合中的DI个数用于循环解析,获取测量点个数		
			if( GetRealDIandCnt(afn0ADI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt,&wDIInc )
				&&(0!=(wMPCnt = (WORD) GetCurpns(&shBaseDwn,p->pnArray))))							
			{
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					goto ENDWHILE;
				}
				for(wPn = 0 ; wPn < wMPCnt; wPn++)
				{
					AddUnitID( pAfnBaseDwn, &shBaseUp,tmpDUId.dwDI, p->pnArray[wPn],  GetAfn0ADISize(&shBaseUp,tmpDUId.dwDI));
					MoveNext( &shBaseUp, ATE_UNIT_ID, 0 );									//上行帧滚动
					for(byI = 0; byI < byDISetsCnt; byI++)
					{
						dwCurDI = pFirstDI2Size[byI].dwDI;									//获取实际的DI值
						switch(dwCurDI)
						{
						case 0xE0000100: 
						case 0xE0000101:				
						case 0xE0000102: 
							if(0xE0000100 == dwCurDI)
								uFlag.dwFlag = 0x00000301;
							else if(0xE0000101 == dwCurDI)
								uFlag.dwFlag = 0x00000C02;
							else if(0xE0000102 == dwCurDI)
								uFlag.dwFlag = 0x00030004;
							sys_CSGComParaRead((WORD)(uFlag.dwFlag&0xFF),uArray.wArry);
							afnPoint.pDIE0000100 = (TCSG_E0000100*)Data(&shBaseUp);
							afnPoint.pDIE0000100->byComType = (BYTE)uArray.wArry[0];
							//从数据库读取
							uFlag.wFlag = (WORD)(uFlag.dwFlag>>8);
							sys_IPPortRead(uFlag.wFlag,uArray.dwArry);
							switch (afnPoint.pDIE0000100->byComType)
							{//根据类型填装
							case COT_GPRS_CMDA:
							case COT_ETHERNET:
								afnPoint.pDIE0000100->MasterAddr.theIPPort.dwMasterIP = uArray.dwArry[0];
								afnPoint.pDIE0000100->MasterAddr.theIPPort.wPort = (WORD)uArray.dwArry[1];
								break;
							case COT_PSTN:
								break;
							}
							break;
						case 0xE0000103: 
							DATA_PTR_TRANS(E0000103,shBaseUp);
							uFlag.wFlag = (WORD)(BIT6|BIT7);
							if(sys_IPPortRead(uFlag.wFlag,uArray.dwArry))
							{
								afnPoint.pDIE0000103->dwMasterIP = uArray.dwArry[0] ;
								afnPoint.pDIE0000103->wPort = (WORD)uArray.dwArry[1] ;
							}
							break;
						case 0xE0000104:
						case 0xE0000105:
						case 0xE0000106:
							uFlag.wFlag = (1<<(dwCurDI - 0xE0000104));
							sys_APNParaRead(uFlag.wFlag,(char*)Data(&shBaseUp));
							break;
						case 0xE0000107:
						case 0xE0000108:
						case 0xE0000109:
						case 0xE000010A:
						case 0xE0000122:
						case 0xE0000127:
							if(dwCurDI == 0xE0000107)
								uFlag.dwFlag = BIT0;
							else if(dwCurDI == 0xE0000108)
								uFlag.dwFlag = BIT1;
							else if(dwCurDI == 0xE0000109)
								uFlag.dwFlag = BIT2;
							else if(dwCurDI == 0xE000010A)
								uFlag.dwFlag = BIT3;
							else if(dwCurDI == 0xE0000122)
								uFlag.dwFlag = BIT4;
							else if (dwCurDI == 0xE0000127)
								uFlag.dwFlag = BIT7;
							sys_SysParaRead(uFlag.wFlag,&dwBCDtmp);
							dwBCDtmp = DWBin2Bcd(dwBCDtmp);
							*(BYTE*)Data(&shBaseUp)	= (BYTE)dwBCDtmp;
							break;
						case 0xE000010B: //压缩/非压缩
							sys_CSGGetSysPara(BIT0,&dwBCDtmp);
							dwBCDtmp = DWBin2Bcd(dwBCDtmp);
							*(BYTE*)Data(&shBaseUp)	= (BYTE)dwBCDtmp;						
							break;
						case 0xE0000120:
						case 0xE0000121:
							//终端地址3字节
							if(dwCurDI == 0xE0000120)
							{// 区域吗为BCD格式
								uFlag.dwFlag = BIT5;
								sys_SysParaRead(uFlag.wFlag,&dwBCDtmp);
								dwBCDtmp = DWBin2Bcd(dwBCDtmp);
								memcpy(Data(&shBaseUp),&dwBCDtmp,3);
							}
							else
							{//终端地址为BIN格式
								uFlag.dwFlag = BIT6;							
								sys_SysParaRead(uFlag.wFlag,&dwBCDtmp);
								memcpy(Data(&shBaseUp),&dwBCDtmp,3);
							}
							break;							
						case 0xE0000123:
							uFlag.wFlag = BIT11;
							sys_IPPortRead(uFlag.wFlag,&dwBCDtmp);
							uArray.wArry[0]	= (WORD)dwBCDtmp;
							memcpy(Data(&shBaseUp),&uArray.wArry[0],2);						
							break;
						case 0xE0000124:
						case 0xE0000125:
						case 0xE0000126:
							if(dwCurDI == 0xE0000124)
								uFlag.wFlag = BIT10;
							else if(dwCurDI == 0xE0000125)
								uFlag.wFlag = BIT12;
							else if (dwCurDI == 0xE0000126)
								uFlag.wFlag = BIT4;
							sys_IPPortRead(uFlag.wFlag,&dwBCDtmp);
							memcpy(Data(&shBaseUp),&dwBCDtmp,4);							
							break;
						case 0xE0000130: //时间参数	
							DATA_PTR_TRANS(E0000130,shBaseUp);
							if(GetTime(&upTmpTime))
							{
								CSG_DTToTimeSmHDMY(afnPoint.pDIE0000130,&upTmpTime,TD21);	
							}
							break;
						case 0xE0000131:
							//实时校时
							DATA_PTR_TRANS(E0000131,shBaseUp);
							sys_CSGJSCfgRead(uArray.wArry);
							memcpy(Data(&shBaseUp),uArray.wArry,2*sizeof(WORD));
							break;
						case 0xE0000134:
							{
								BYTE byTmp[4] = {0};
								TTime tTmp[2] = {0};
								DATA_PTR_TRANS(E0000131,shBaseUp);
								sys_CSGFDJSParaRead(&byTmp[0],&byTmp[1],&byTmp[2],&byTmp[3],&tTmp[0],&tTmp[1]);
								afnPoint.pDIE0000134->byValid = byTmp[0];
								afnPoint.pDIE0000134->byJSNum = Bin2Bcd(byTmp[1]);
								afnPoint.pDIE0000134->byBroadInterval = Bin2Bcd(byTmp[2]);
								afnPoint.pDIE0000134->byJSInterval = Bin2Bcd(byTmp[3]);
								CSG_DTToTimeSmHDMY(&afnPoint.pDIE0000134->JSBeginTime,&tTmp[0],TD21);
								CSG_DTToTimeSmHDMY(&afnPoint.pDIE0000134->JSEndTime,&tTmp[1],TD21);
							}
							break;
						case 0xE0000150:
						case 0xE0000151:
						case 0xE0000152:
							uFlag.wFlag = (1<<(dwCurDI - 0xE0000150));
							sys_CSGGetAlmMask(uFlag.wFlag,(BYTE*)Data(&shBaseUp));
							break;
						case 0xE0000160:
						case 0xE0000161:
						case 0xE0000162:
							uFlag.wFlag = (1<<(dwCurDI - 0xE0000160));
							sys_CSGGetAccount(uFlag.wFlag,uArray.wArry);
							memcpy(Data(&shBaseUp),uArray.wArry,2);
							break;
						case 0xE0000163://结算日参数
							uFlag.wFlag = BIT3;
							sys_CSGGetAccount(uFlag.wFlag,uArray.wArry);
							*(BYTE*)Data(&shBaseUp)		= (BYTE)uArray.wArry[0];
							break;
						case 0xE0000180:
						case 0xE0000181:
						case 0xE0000182:
						case 0xE0000183:
						case 0xE0000184:
						case 0xE0000185:
						case 0xE0000186:
						case 0xE0000187:
						case 0xE0000188:
						case 0xE0000189:
							uFlag.wFlag = (1<<(dwCurDI - 0xE0000180));
							sys_CSGGetThreshold(uFlag.wFlag,&dwBCDtmp);
							*(BYTE*)Data(&shBaseUp) = (BYTE)DWBin2Bcd(dwBCDtmp);
							break;
						case 0xE000018A:
							uFlag.wFlag = BIT10;
							sys_CSGGetThreshold(uFlag.wFlag,&dwBCDtmp);
							uArray.wArry[0]	= (WORD)DWBin2Bcd(dwBCDtmp);
							memcpy(Data(&shBaseUp),&uArray.wArry[0],2);							
							break;
						case 0xE000018B://阈值参数
							uFlag.wFlag = BIT11;
							sys_CSGGetThreshold(uFlag.wFlag,&dwBCDtmp);
							dwBCDtmp	= (WORD)DWBin2Bcd(dwBCDtmp);
							memcpy(Data(&shBaseUp),&dwBCDtmp,3);
							break;
						case 0xE000018C:
							uFlag.wFlag = BIT0; 
							sys_SysParaReadEx(uFlag.wFlag,&dwBCDtmp);	
							dwBCDtmp	= DWBin2Bcd(dwBCDtmp/1024);
							memcpy(Data(&shBaseUp),&dwBCDtmp,3); 			
							break;
						case 0xE0000300:
							//有效的普通任务总数
							*(BYTE*)Data(&shBaseUp) = Bin2Bcd(sys_CSGGetValidGTaskCnt()); 
							break;
						case 0xE0000400:
							//有效的中继任务总数
							*(BYTE*)Data(&shBaseUp) = Bin2Bcd(sys_CSGGetValidFwdTaskCnt()); 	
							break;
						case 0xE0000500:
							*(BYTE*)Data(&shBaseUp) = sys_GetAnalogNum();
							break;
						case 0xE0000600:
							*(BYTE*)Data(&shBaseUp)= sys_GetPulseNum();
							break;
						case 0xE0000700:
							*(BYTE*)Data(&shBaseUp) = Bin2Bcd(sys_CSGGetCalcNum());
							break;
						case 0xE0000800:
							*(BYTE*)Data(&shBaseUp) = sys_CSGGetDiffNum();
							break;
						case 0xE00005FE:
							dwBCDtmp	= sys_GetAnalogValid();
							memset(Data(&shBaseUp),0,32);
							memcpy(Data(&shBaseUp),&dwBCDtmp,4);							
							break;
						case 0xE00006FE:
							dwBCDtmp = sys_GetPulseValid();
							memset(Data(&shBaseUp),0,32);
							memcpy(Data(&shBaseUp),&dwBCDtmp,4);							
							break;
						case 0xE00007FE:
							dwBCDtmp = sys_CSGGetCalValid();
							memset(Data(&shBaseUp),0,32);
							memcpy(Data(&shBaseUp),&dwBCDtmp,4);							
							break;
						case 0xE00008FE:
							dwBCDtmp = sys_CSGGetDiffValid();
							memset(Data(&shBaseUp),0,32);
							memcpy(Data(&shBaseUp),&dwBCDtmp,4);							
							break;
						case 0xE0000900:
							sys_CSGGetSysPara(BIT1,&uArray.dwArry[0]);
							memcpy(Data(&shBaseUp),&uArray.dwArry[0],3);	
							break;
						case 0xE0000B00:
							uArray.wArry[0]	= VER_CSG2015;		//规约版本号
							memcpy(Data(&shBaseUp),&uArray.wArry[0],2);							
							break;
						case 0xE0000B01:
							DATA_PTR_TRANS(E0000B01,shBaseUp);
						#if(MT_MODULE == MT_DF6203_FK)		//负控
							afnPoint.pDIE0000B01->byTT = 0x02;
						#elif(MT_MODULE == MT_DF6203_JZQ)	//集中器
							afnPoint.pDIE0000B01->byTT = 0x04;
						#elif(MT_MODULE == MT_DF6204)		//配变
							afnPoint.pDIE0000B01->byTT = 0x03;
						#endif
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							afnPoint.pDIE0000B01->wCCCC = 0x6115;
#else
							afnPoint.pDIE0000B01->wCCCC = 0xDF00;
#endif
							afnPoint.pDIE0000B01->byYYMMDD[0] = Var.AppInfo[1];
							afnPoint.pDIE0000B01->byYYMMDD[1] = Var.AppInfo[2];
							afnPoint.pDIE0000B01->byYYMMDD[2] = Var.AppInfo[3];
							break;
						case 0xE0000B02:
						#if(MT_MODULE == MT_DF6203_FK)
						#if(MTP_JC == MJC_34_220)
							uArray.wArry[0]		= 0x3422;
						#elif(MTP_JC == MJC_34_57)
							uArray.wArry[0]		= 0x3457;
						#elif(MTP_JC == MJC_33)
							uArray.wArry[0]		= 0x3300;
						#else
							uArray.wArry[0]		= 0x3000;
						#endif
						#elif(MT_MODULE == MT_DF6203_JZQ)
							uArray.wArry[0]		= 0x100;
						#endif
							memcpy(Data(&shBaseUp),&uArray.wArry[0],2);							
							break;
						case 0xE0000B04:
							DATA_PTR_TRANS(E0000B04,shBaseUp);
							strcpy(afnPoint.pDIE0000B04->szFactory,"DWSD");
							afnPoint.pDIE0000B04->byYYMMDD[0] = Var.AppInfo[3];
							afnPoint.pDIE0000B04->byYYMMDD[1] = Var.AppInfo[2];
							afnPoint.pDIE0000B04->byYYMMDD[2] = Var.AppInfo[1];
							break;
						case 0xE0000A20:
							DATA_PTR_TRANS(E0000A20,shBaseUp);
							uFlag.dwFlag	=	BIT0|BIT1|BIT2|BIT3|BIT6|BIT7|BIT8|BIT9;
							if (sys_CSGJLCfgRead(uFlag.dwFlag,uArray.dwArry))
							{
								for (bynJL = 0;bynJL<4;bynJL++)
								{
									afnPoint.pDIE0000A20->jlAddr[bynJL].Addr[0] = LLBYTE(uArray.dwArry[bynJL]);
									afnPoint.pDIE0000A20->jlAddr[bynJL].Addr[1] = LHBYTE(uArray.dwArry[bynJL]);
									afnPoint.pDIE0000A20->jlAddr[bynJL].Addr[2] = HLBYTE(uArray.dwArry[bynJL]);
									afnPoint.pDIE0000A20->jlAddr[bynJL].AreaCode[0] = LLBYTE(uArray.dwArry[bynJL+4]);
									afnPoint.pDIE0000A20->jlAddr[bynJL].AreaCode[1] = LHBYTE(uArray.dwArry[bynJL+4]);
									afnPoint.pDIE0000A20->jlAddr[bynJL].AreaCode[2] = HLBYTE(uArray.dwArry[bynJL+4]);
								}
							}
							break;
						case 0xE0000A21:
							DATA_PTR_TRANS(E0000A21,shBaseUp);
							uFlag.dwFlag	=	BIT4|BIT10;
							if (sys_CSGJLCfgRead(uFlag.dwFlag,uArray.dwArry))
							{
								afnPoint.pDIE0000A21->Addr[0]	=	LLBYTE(uArray.dwArry[0]);
								afnPoint.pDIE0000A21->Addr[1]	=	LHBYTE(uArray.dwArry[0]);
								afnPoint.pDIE0000A21->Addr[2]	=	HLBYTE(uArray.dwArry[0]);
								afnPoint.pDIE0000A21->AreaCode[0]	=	LLBYTE(uArray.dwArry[1]);
								afnPoint.pDIE0000A21->AreaCode[1]	=	LHBYTE(uArray.dwArry[1]);
								afnPoint.pDIE0000A21->AreaCode[2]	=	HLBYTE(uArray.dwArry[1]);
							}
							break;
						case 0xE0000A22:
							DATA_PTR_TRANS(E0000A21,shBaseUp);
							uFlag.dwFlag	=	BIT5|BIT11;
							if (sys_CSGJLCfgRead(uFlag.dwFlag,uArray.dwArry))
							{			
								afnPoint.pDIE0000A22->Addr[0]	=	LLBYTE(uArray.dwArry[0]);
								afnPoint.pDIE0000A22->Addr[1]	=	LHBYTE(uArray.dwArry[0]);
								afnPoint.pDIE0000A22->Addr[2]	=	HLBYTE(uArray.dwArry[0]);
								afnPoint.pDIE0000A22->AreaCode[0]	=	LLBYTE(uArray.dwArry[1]);
								afnPoint.pDIE0000A22->AreaCode[1]	=	LHBYTE(uArray.dwArry[1]);
								afnPoint.pDIE0000A22->AreaCode[2]	=	HLBYTE(uArray.dwArry[1]);
							}
							break;
						case 0xE0000A23:
						case 0xE0000A24:
							uFlag.dwFlag = (1<<(dwCurDI-0xE0000A17));
							sys_CSGJLCfgRead(uFlag.dwFlag,&dwBCDtmp);
							*(BYTE*)Data(&shBaseUp) = (BYTE)DWBin2Bcd(dwBCDtmp);
							break;
						case 0xE0000A25:
						case 0xE0000A26: //需要根据数据库的变更修改						
							uFlag.dwFlag = (1<<(dwCurDI-0xE0000A17));
							sys_CSGJLCfgRead(uFlag.dwFlag,&dwBCDtmp);
							uArray.wArry[0]	= (WORD)DWBin2Bcd(dwBCDtmp);
							memcpy(Data(&shBaseUp),&uArray.wArry[0],2);
							break;
						case 0xE0000C1F:
						case 0xE0000C2F:
						case 0xE0000C3F:
						case 0xE0000C4F:
							break;
						case 0xE0001210://心跳帧时标开关
							sys_CSGGetSysPara(BIT2,&dwBCDtmp);
							*(BYTE*)Data(&shBaseUp) = Bin2Bcd((BYTE)dwBCDtmp);
							break;
						case 0xE080020F:
							DATA_PTR_TRANS(E080020F,shBaseUp);
							sys_CommDelayPara_Read(&dwBCDtmp);
							dwBCDtmp = DWBin2Bcd(dwBCDtmp);
							afnPoint.pDIE080020F->dwDelayTime = (DWORD)dwBCDtmp;
							break;
						case 0xE0800000:
						case 0xE0800001://测量点参数						
							uFlag.dwFlag = (1<<(dwCurDI - 0xE080000));
							mp_CSGGetMPPara(p->pnArray[wPn],uFlag.dwFlag,&dwBCDtmp);
							*(BYTE*)Data(&shBaseUp)	= Bin2Bcd((BYTE)dwBCDtmp);
							break;
						case 0xE0800002:
							uFlag.dwFlag =BIT2;
							uFlag.dwFlag |=BIT3;
							mp_CSGGetMPPara(p->pnArray[wPn],uFlag.dwFlag,uArray.dwArry);
							memcpy(Data(&shBaseUp),&uArray.dwArry[0],4);
							{
								BYTE *pBufTmp=(BYTE*)Data(&shBaseUp);
								WORD wTmp=(WORD)uArray.dwArry[1];
								memcpy(&pBufTmp[4],&wTmp,2);
							}							
							break;
						case 0xE0800003:
						case 0xE0800004:
						case 0xE0800005:
						case 0xE0800006:
						case 0xE0800007:
						case 0xE0800008:
							uFlag.dwFlag = (BIT4<<(dwCurDI - 0xE080003));
							mp_CSGGetMPPara(p->pnArray[wPn],uFlag.dwFlag,&dwBCDtmp);
							*(BYTE*)Data(&shBaseUp) = Bin2Bcd((BYTE)dwBCDtmp);
							break;
						case 0xE0800009:
							uFlag.dwFlag =BIT10;
							uFlag.dwFlag |=BIT11;
							mp_CSGGetMPPara(p->pnArray[wPn],uFlag.dwFlag,uArray.dwArry);
							{
								BYTE *pBufTmp=(BYTE*)Data(&shBaseUp);
								WORD wTMP=(WORD)uArray.dwArry[1];
								memcpy(pBufTmp,&uArray.dwArry[0],4);
								memcpy(&pBufTmp[4],&wTMP,2);
							}							
							break;
						case 0xE080000A:
						case 0xE080000B:
							uFlag.dwFlag = (BIT12<<(dwCurDI - 0xE08000A));
							mp_CSGGetMPPara(p->pnArray[wPn],uFlag.dwFlag,uArray.dwArry);
							if(dwCurDI == 0xE080000B)											//可能理解得相反，不过问题不大
							{
								DataReverse(uArray.byArry,4);
								memcpy(Data(&shBaseUp),&uArray.dwArry[0],4);								
							}
							else
								*(BYTE*)Data(&shBaseUp) = (BYTE)uArray.dwArry[0];
							break;
						case 0xE080000C:
						case 0xE080000D:														
							if(0xE080000C == dwCurDI)
								uFlag.wFlag	= (WORD)BIT5;
							else
								uFlag.wFlag	= (WORD)BIT4;							
							if(mp_BaseCfgRead(p->pnArray[wPn],uFlag.wFlag,&uArray.dwArry[0]))
							{
								uArray.wArry[0]	= WBin2Bcd((WORD)uArray.dwArry[0]);
								memcpy(Data(&shBaseUp),&uArray.wArry[0],2);								
							}
							break;
						case 0xE0800010:						
							mp_BaseCfgRead(p->pnArray[wPn],BIT2,&dwBCDtmp);
							*(BYTE*)Data(&shBaseUp) = Bin2Bcd((BYTE)dwBCDtmp);
							break;
						case 0xE0800011:
							mp_BaseCfgRead(p->pnArray[wPn],BIT0,&dwBCDtmp);
							dwBCDtmp		/= 10;
							uArray.wArry[0]	= WBin2Bcd((WORD)dwBCDtmp);
							memcpy(Data(&shBaseUp),&uArray.wArry[0],2);
							break;
						case 0xE0800012:													
							mp_BaseCfgRead(p->pnArray[wPn],BIT1,&dwBCDtmp);
							dwBCDtmp		= DWBin2Bcd(dwBCDtmp);
							memcpy(Data(&shBaseUp),&dwBCDtmp,3);
							break;
						case 0xE0800013:
						case 0xE0800014:							
							mp_BaseCfgRead(p->pnArray[wPn],(WORD)(1<<(dwCurDI-0xE0800013+6)),&dwBCDtmp);
							dwBCDtmp	/= 100;
							dwBCDtmp	= DWBin2Bcd(dwBCDtmp);
							*(WORD*)Data(&shBaseUp)	= (WORD)dwBCDtmp;
							break;
						case 0xE0800021: //电能表通信密码
						case 0xE0800022: //电能表通信用户名
							mp_MeterStrCfgRead((WORD)p->pnArray[wPn],(DWORD)(dwCurDI-0xE0800021),(BYTE*)Data(&shBaseUp));
							break;
						case 0xE0800030:
							*(BYTE*)Data(&shBaseUp) = mp_PhaseRead(p->pnArray[wPn]);
							break;
						case 0xE00002FE:
							dwBCDtmp = sys_CSGGetDMDataMode();
							memcpy(Data(&shBaseUp),&dwBCDtmp,4);
							break;
#if(MD_LPK101 == YES)
						case 0xE0800300:
						case 0xE0900303:
							{
							WORD wTmp;
							
								sys_CSGGetLPKPara(1<<(dwCurDI - 0xE0800300+1),(BYTE*)&wTmp);
								wTmp = WBin2Bcd(wTmp);
								memcpy(Data(&shBaseUp),&wTmp,2);
							}
							break;
						case 0xE0800301:
						case 0xE0800302:
							{
							BYTE byTmp;
								
								sys_CSGGetLPKPara(1<<(dwCurDI - 0xE0800300+1),(BYTE*)&byTmp);
								byTmp = Bin2Bcd(byTmp);
								memcpy(Data(&shBaseUp),&byTmp,1);
							}
							break;
#endif
/********************************自己扩展分界线********************************/
/********************************自己扩展分界线********************************/
						default:
							break;
						}//switch
						if((dwCurDI>=0xE0000200)&&
							(dwCurDI <= 0xE0000220))
						{//有效抄表通道定义
							afnPoint.pDIE0000200 = (TCSG_E0000200*)Data(&shBaseUp);
							if (sys_CSGCjCfgRead((BYTE)(dwCurDI&0xff),&tmpCjCfg))
							{
								dwTmpSecs = tmpCjCfg.dwCBStartTime  ;								//秒数
								afnPoint.pDIE0000200->meterReadPeriod = tmpCjCfg.byCjInterval; 		//周期
								afnPoint.pDIE0000200->meterReadPeriodUnit =	tmpCjCfg.byCjUnit; 		//单位
								Sec2Time(dwTmpSecs,&upTmpTime);
								CSG_DTToTimeYDMHm(&afnPoint.pDIE0000200->meterReadBaseTime,&upTmpTime,TD21);
							}
						}
						if(( dwCurDI>=0xE0000230 )
							&&( dwCurDI<=0xE0000250))
						{//抄表参数配置表
						}
						if (( dwCurDI >= 0xE0000301 )
							&&( dwCurDI<= 0xE00003FE ))
						{//	普通任务号						
							BYTE byDI_Cnt,byPn_Cnt,by_I;
							DWORD dwDIArry[64];
							WORD wPnArry[32],wData;
							afnPoint.pCommTaskPara = (TCSG_CommTaskPara *)Data(&shBaseUp);
							if(TaskInfoGet(dwCurDI,afnPoint.pCommTaskPara,COMMTASK))
							{
								GetTaskDIPNByTaskID(dwCurDI,dwDIArry,&byDI_Cnt,wPnArry,&byPn_Cnt);
								pByte = &afnPoint.pCommTaskPara->byContent;
								pByte[0] = byPn_Cnt;
								for (by_I = 0;by_I < byPn_Cnt; by_I++)
								{
									wData = Pn2DA(wPnArry[by_I]);
									pByte[(by_I+1)*2-1] = LOBYTE(wData);
									pByte[(by_I+1)*2]   = HIBYTE(wData);
								}
								pByte[(by_I+1)*2-1] = byDI_Cnt;
								memcpy(&pByte[(by_I+1)*2],dwDIArry,byDI_Cnt*sizeof(DWORD));
								SetAttachSize(byDI_Cnt*4+byPn_Cnt*2+1);
							}
							else
							{
								goto ERROR_PROC;
							}
						}
						if(( dwCurDI >= 0xE0000401 )
							&&( dwCurDI <=0xE00004FE ))
						{//中继任务号
							BYTE buf[128];
							afnPoint.pRelayTaskPara = (TCSG_RelayTaskPara *)Data(&shBaseUp);
							if (TaskInfoGet(dwCurDI,afnPoint.pRelayTaskPara,RELAYTASK))
							{
								if(GetRelayMessage(dwCurDI,buf))
									memcpy(&afnPoint.pRelayTaskPara->byContent,buf,afnPoint.pRelayTaskPara->byRMessageLen);
								SetAttachSize(afnPoint.pRelayTaskPara->byRMessageLen-1);
							}
						}
						//运算量参数
						if (( dwCurDI >= 0xE0000501 )
							&& (dwCurDI <= 0xE00005FD))
						{
							DATA_PTR_TRANS(E0000501,shBaseUp);
							sys_AnalogCfgRead((BYTE)(dwCurDI&0xff),&afnPoint.pDIE0000501->wMPNo,&afnPoint.pDIE0000501->byYP);
							
						}
						if (( dwCurDI >=0xE0000601)
							&& ( dwCurDI <= 0xE00006FD))
						{
							DATA_PTR_TRANS(E0000601,shBaseUp);
							sys_PulsCfgRead((BYTE)(dwCurDI&0xff),&afnPoint.pDIE0000601->wMPNo,&afnPoint.pDIE0000601->byYY,
								(WORD*)afnPoint.pDIE0000601->arrPluseConst);
						}
						if (( dwCurDI >=0xE0000701 )
							&& ( dwCurDI <= 0xE00007FD ))
						{
							DATA_PTR_TRANS(E0000701,shBaseUp);
							sys_CSGCalcGet((BYTE)(dwCurDI&0xff),&tmpCalCfg);
							afnPoint.pDIE0000701->wMPNo = tmpCalCfg.wMPNo;
							afnPoint.pDIE0000701->dwDI = 	tmpCalCfg.dwDI  ;
							for (byN = 0; byN < 8; byN++)
							{
								afnPoint.pDIE0000701->Op[byN].CCn   = tmpCalCfg.AddFlag[byN];	
								afnPoint.pDIE0000701->Op[byN].wMPNo	= tmpCalCfg.awMPS[byN];
							}
							
						}
						if (( dwCurDI >=0xE0000801)
							&&(dwCurDI <= 0xE00008FD))
						{
							DATA_PTR_TRANS(E0000801,shBaseUp);
							sys_CSGDiffGet((BYTE)(dwCurDI&0xff),&tmpDiffCfg);
							afnPoint.pDIE0000801->dwDI = tmpDiffCfg.dwDI ;
							tmpDiffCfg.dwAbsErr = DWBin2Bcd(tmpDiffCfg.dwAbsErr);
							memcpy(afnPoint.pDIE0000801->arrDifAlmAbs, &tmpDiffCfg.dwAbsErr,3); 
							afnPoint.pDIE0000801->wMPNo[0] = 	WBin2Bcd(tmpDiffCfg.wMP_Comp);
							afnPoint.pDIE0000801->wMPNo[1] =	WBin2Bcd(tmpDiffCfg.wMP_ByComp);
							afnPoint.pDIE0000801->wDiffRateAlmThreshold = WBin2Bcd(tmpDiffCfg.wVal_Happen) ;
							afnPoint.pDIE0000801->wDiffRateAlmRecThreshold = WBin2Bcd(tmpDiffCfg.wVal_Recv) ;							
						}
						if((dwCurDI>=0xE0000A00)
							&&(dwCurDI<=0xE0000A1E))
						{//端口参数
							DATA_PTR_TRANS(E0000A01,shBaseUp);
							if (sys_GetDwnPortCfg((BYTE)((dwCurDI&0xff)+2),&tmpPortCfg))
							{
								afnPoint.pDIE0000A01->byBB = (BYTE)(tmpPortCfg.dwPortRate/300);
								afnPoint.pDIE0000A01->byFF = tmpPortCfg.byFunc;
								afnPoint.pDIE0000A01->byDD = (tmpPortCfg.byPortContrl&0x03)+5;
								afnPoint.pDIE0000A01->byPP = (((tmpPortCfg.byPortContrl>>2)&0x03 ==0)?0:(((tmpPortCfg.byPortContrl>>2)&0x03)-1));
								//afnPoint.pDIE0000A01->byBB = (((tmpPortCfg.byPortContrl>>5)&0x03)+1);
								afnPoint.pDIE0000A01->bySS = (tmpPortCfg.byPortContrl>>4)&0xC;
								//afnPoint.pDIE0000A01->byPP = (((tmpPortCfg.byPortContrl>>3)&1)?afnPoint.pDIE0000A01->byPP:0);
							}
						}						
						if((dwCurDI >= 0xE0000C00)
							&&(dwCurDI <= 0xE0000C0E))
						{//开关节点类型
							sys_CSGGetYXType(LLBYTE(dwCurDI),Data(&shBaseUp));							
						}
						if((dwCurDI >= 0xE0000C10) 
							&&(dwCurDI <= 0xE0000C1E))
						{//输入开关状态
							sysCSGGetYX((BYTE)(dwCurDI&0x0F),Data(&shBaseUp));
						}		
				#if(MAX_YK_NUM)	
						if((dwCurDI >= 0xE0000C30)
							&&(dwCurDI <= 0xE0000C3E))
						{//开关轮次对应表
							sys_CSGGetYKSw((BYTE)((dwCurDI&0x0F)+1),Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE0000C40)
						{
							TCSG_E0000C40	*pCSG_E0000C40;
							pCSG_E0000C40	= (TCSG_E0000C40 *)Data(&shBaseUp);
							sys_CSGGetYKTime(0,&pCSG_E0000C40->whhmm);
						}
						else if(dwCurDI == 0xE0000C61)
						{//月电量控制是否有效
							sys_CSGGetStatus(2,Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE0000C62)
						{//购电控是否有效
							sys_CSGGetStatus(3,Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE0000C63)
						{//功控轮次
							sys_CSGGetCtrlSw(0,Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE0000C64)
						{//月电控轮次
							sys_CSGGetCtrlSw(1,Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE0000C65)
						{//购电控轮次
							sys_CSGGetCtrlSw(2,Data(&shBaseUp));
						}
						else if((dwCurDI == 0xE0000C66)||(dwCurDI == 0xE0000C67))
						{//超过设定值跳闸/合闸时间
							BYTE *pTBuf=(BYTE*)Data(&shBaseUp);
							DWORD dwVTmp;
							if(sys_CSGFKParaRead((BYTE)(dwCurDI-0xE0000C66),&dwVTmp))
							{
								pTBuf[0]	= LLBYTE(dwVTmp);
								pTBuf[1]	= LHBYTE(dwVTmp);
								pTBuf[2]	= HLBYTE(dwVTmp);
							}
						}
						else if(dwCurDI == 0xE0000C68)
						{//拉闸命令告警时间
							BYTE *pTBuf=(BYTE*)Data(&shBaseUp);
							WORD wTmpTime; 
							if(sys_CSGGetYKTime(1,&wTmpTime))
							{
								pTBuf[0]	= LOBYTE(wTmpTime);
								pTBuf[1]	= HIBYTE(wTmpTime);
							}						
						}
						else if(dwCurDI == 0xE0000C69)
						{//功率控制累加标识
							sys_CSGGetGrpCfg(0,(BYTE*)Data(&shBaseUp));						
						}
						else if(dwCurDI == 0xE0000C6A)
						{//电量控制累加标识
							sys_CSGGetGrpCfg(1,(BYTE*)Data(&shBaseUp));						
						}
						else if(dwCurDI == 0xE0000C6C)
						{//月电量控定值浮动系数
							DWORD dwValTmp;
							sys_CSGFKParaRead(3,&dwValTmp);
							*(BYTE*)Data(&shBaseUp)	= (BYTE)dwValTmp;
						}
						else if(dwCurDI == 0xE0000C70)
						{//临时限电有效标识
							DWORD dwValTmp;
							BYTE *pBufT=(BYTE*)Data(&shBaseUp);							
							if(sys_CSGFKParaRead(5,&dwValTmp))
							{
								pBufT[0]	= LLBYTE(dwValTmp);	
								pBufT[1]	= LHBYTE(dwValTmp);	
								pBufT[2]	= HLBYTE(dwValTmp);	
								pBufT[3]	= HHBYTE(dwValTmp);	
							}								
						}
						else if(dwCurDI == 0xE0000C71)
						{//临时限电有效标识
							DWORD dwValTmp;
							BYTE *pBufT=(BYTE*)Data(&shBaseUp);							
							if(sys_CSGFKParaRead(6,&dwValTmp))
							{
								pBufT[0]	= LLBYTE(dwValTmp);	
							}								
						}
						/* if((dwCurDI == 0xE0000D00)||(dwCurDI == 0xE0000D10)|(dwCurDI == 0xE0000D20)||(dwCurDI == 0xE0000D30))
						{//功率控制序列x时段数								
							sys_CSGPKTmParaRead(0,(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseUp));							
						}
						else if(((dwCurDI >= 0xE0000D01)&&(dwCurDI <= 0xE0000D08))
							||((dwCurDI >= 0xE0000D11)&&(dwCurDI <= 0xE0000D18))
							||((dwCurDI >= 0xE0000D21)&&(dwCurDI <= 0xE0000D28))
							||((dwCurDI >= 0xE0000D31)&&(dwCurDI <= 0xE0000D38)))
						{//功控时段
							sys_CSGPKTmParaRead(1,(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseUp));							
						}
						else if((dwCurDI == 0xE0000D09)||(dwCurDI == 0xE0000D19)||(dwCurDI == 0xE0000D29)||(dwCurDI == 0xE0000D39))
						{//功率控制序列x执行时间
							sys_CSGPKTmParaRead(2,(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseUp));							
						}*/
						else if((dwCurDI == 0xE0000E00)||(dwCurDI == 0xE0000E01))
						{//月电量控定额,轮次电量
							DWORD dwValTmp;
							BYTE *pBufT=(BYTE*)Data(&shBaseUp);							
							if(sys_CSGFKParaRead((BYTE)(dwCurDI-0xE0000E00+7),&dwValTmp))
							{
								pBufT[0]	= LLBYTE(dwValTmp);
								pBufT[1]	= LHBYTE(dwValTmp);
								pBufT[2]	= HLBYTE(dwValTmp);
								pBufT[3]	= HHBYTE(dwValTmp);
							}	
						}
						else if((dwCurDI == 0xE0000E02)||(dwCurDI == 0xE0000E03)||(dwCurDI == 0xE0000E04))
						{//本次购电量,剩余电量
							sys_CSGEKTmParaRead((BYTE)(dwCurDI-0xE0000E02),(BYTE*)Data(&shBaseUp));								
						}
						else if(dwCurDI == 0xE0000E10)
						{//厂休控是否投入
							sys_CSGGetStatus(4,(BYTE*)Data(&shBaseUp));						
						}
						else if(dwCurDI == 0xE0000E11)
						{//厂休控参数
							sys_CSGFRParaRead((BYTE*)Data(&shBaseUp));							
						}
				#endif
#if((MAX_YK_NUM)||(MT_MODULE == MT_DF6204))
						else if(dwCurDI == 0xE0000C50)
						{//保电状态
					#if(MAX_YK_NUM)
							sys_CSGGetStatus(0,Data(&shBaseUp));
					#else
							sys_CSGPParaRead(3,Data(&shBaseUp));
					#endif						
						}
						else if(dwCurDI == 0xE0000C60)
						{//功率控制是否有效
					#if(MAX_YK_NUM)
							sys_CSGGetStatus(1,Data(&shBaseUp));
					#else
							sys_CSGPParaRead(2,Data(&shBaseUp));
					#endif

						}
						else if(dwCurDI == 0xE0000C6B)
						{//功率定值浮动系数	
							DWORD dwValTmp;
						#if(MAX_YK_NUM)
							sys_CSGFKParaRead(2,&dwValTmp);
						#else
							sys_CSGPParaRead(1,&dwValTmp);
						#endif
							*(BYTE*)Data(&shBaseUp)	= (BYTE)dwValTmp;
						}						
						else if(dwCurDI == 0xE0000C6D)
						{//最低负荷
							DWORD dwValTmp;
							BYTE *pBufT=(BYTE*)Data(&shBaseUp);	
						#if(MAX_YK_NUM)
							if(sys_CSGFKParaRead(4,&dwValTmp))
						#else
							if(sys_CSGPParaRead(0,&dwValTmp))
						#endif						
							{
								pBufT[0]	= LLBYTE(dwValTmp);	
								pBufT[1]	= LHBYTE(dwValTmp);	
								pBufT[2]	= HLBYTE(dwValTmp);	
								pBufT[3]	= HHBYTE(dwValTmp);	
							}								
						}
						else if((dwCurDI>= 0xE0000D00)
							&&( dwCurDI <=0xE0000D39))
						{
							sys_CSGPKTmParaRead((BYTE)(dwCurDI&0x0F),(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseUp));
						}
#endif
#if(FUNC_AUTOMATER)
						else if((dwCurDI >= 0xE0003000)
							&&(dwCurDI <= 0xE0003001))
						{
							sys_CSGSearchParaRead((BYTE)(dwCurDI-0xE0003000),(BYTE*)Data(&shBaseUp));
						}
#endif
						else if((dwCurDI >= 0xE0800100)
							&&(dwCurDI <= 0xE080010B))
						{							
							mp_CSGGetMPAlmPara(p->pnArray[wPn],(WORD)(dwCurDI-0xE0800100),Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE080010C)
						{//失压或断相的报警阀值
							BYTE byJJ;
							BYTE *pBufT=(BYTE*)Data(&shBaseUp);
							for(byJJ=0;byJJ<4;byJJ += 1)
							{
								mp_CSGGetMPAlmPara(p->pnArray[wPn],(WORD)(12+byJJ),&pBufT[byJJ*2]);	
							}
						}
						else if((dwCurDI >= 0xE0800200)
							&&(dwCurDI <= 0xE0800203))
						{							
							mp_CSGGetMPAlmPara(p->pnArray[wPn],(WORD)(16+dwCurDI-0xE0800200),Data(&shBaseUp));
						}
						else if(dwCurDI == 0xE0800205)
						{//功率因素分段限值
							BYTE byJJ;
							BYTE *pBufT=(BYTE*)Data(&shBaseUp);
							for(byJJ=0;byJJ<9;byJJ++)
							{
								mp_CSGGetMPAlmPara(p->pnArray[wPn],(WORD)(20+byJJ),&pBufT[byJJ*2]);	
							}
						}
						else if((dwCurDI >= 0xE0800206)
							&&(dwCurDI <= 0xE080020E))
						{							
							mp_CSGGetMPAlmPara(p->pnArray[wPn],(WORD)(29+dwCurDI-0xE0800206),Data(&shBaseUp));
						}
						MoveNext( &shBaseUp, AT_AFN_0A, dwCurDI );//上行帧滚动
					}//for(byI);
				}//for(wPn);
			}//if(GetRealDIandCnt)
			else
			{//如果数据标识不存在
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					goto ERROR_PROC;
				}
				continue;
			}
		} while (HaveData(&shBaseDwn));	
		//加尾即可
ENDWHILE:		
		AddTail( pAfnBaseDwn, &shBaseUp );
		return;
ERROR_PROC:
		AllDeny(&shBaseUp);
	}//if(SmockWriteAFNup)
}
#endif

