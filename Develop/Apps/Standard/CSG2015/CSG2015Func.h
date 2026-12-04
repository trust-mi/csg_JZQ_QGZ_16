///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015Func.h
//	文件功能 :南网规约常用函数声明
//	作    者 :YBJ
//	创建时间 :2015.3.2
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P(Protocol)规约;
//			  Func(Function)函数。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015Func_H
#define _CSG2015Func_H

FRAME_RESULT SmockRead(TCSG_FULL_FRAME_AFN_BASE *pAfnBase, BYTE *pBuf );
///////////////////////////////////////////////////////////////
//	函 数 名 : _SmockWrite
//	函数功能 : 为了结构化写入,套上报文数组，(未知长度)
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2007年11月22日
//	返 回 值 : 
//	参数说明 :	pAfnBase - 帧指针，不可为空, 其中 pTxCtrl为报文缓冲区控制类指针，必须先赋值，不可为空
//				pShBaseUp - 上行帧壳指针，不可为空
//				fo - 帧次序, FO_FIR:首帧，FO_MID:中间帧
///////////////////////////////////////////////////////////////
typedef enum FM_ORDER{ FO_FIR, FO_MID } FM_ORDER; //帧次序
BOOL _SmockWrite( TCSG_FULL_FRAME_AFN_BASE *pAfnBase, TCSG_DATA_SHELL_BASE *pShBaseUp, FM_ORDER fo );

typedef enum WRITE_UP_RESULT{ WR_ERR, WR_OK, WR_NOT_NEED_ANSWER } WRITE_UP_RESULT;
WRITE_UP_RESULT SmockWriteAFNup( TCSGTxCtrl *pTxCtrl, TCSG_FULL_FRAME_AFN_BASE *pAfnBaseUp, TCSG_DATA_SHELL_BASE *pShBaseUp, 
					 AFN_TYPE at, TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

BOOL SmockReadAFNdwn( TCSG_FULL_FRAME_AFN_BASE *pAfnBase, TCSG_DATA_SHELL_BASE *pShBase, AFN_TYPE at );
DWORD GetFrameLength( TCSG_FULL_FRAME_AFN_BASE *pAfnBase );
DWORD GetFrameSize( TCSG_FULL_FRAME_AFN_BASE *pAfnBase );
void* Data( TCSG_DATA_SHELL_BASE *pShBase );
BOOL CSGBufIsEnough( TCSG_DATA_SHELL_BASE *pShBaseUp, DWORD dwFnSize );

///////////////////////////////////////////////////////////////
//	函 数 名 : GetAFNType
//	函数功能 : 获取AFN类型
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月22日
//	返 回 值 : AFN类型
//	参数说明 :	pAfnBase - 帧指针，不可为空
///////////////////////////////////////////////////////////////
AFN_TYPE GetAFNType( TCSG_FULL_FRAME_AFN_BASE *pAfnBase );
void ModifyAFN(TCSG_DATA_SHELL_BASE *pShBase,AFN_TYPE at);
void SetDataUnitID(  TCSG_DATA_UNIT_ID *pDUI, DWORD dwDI, WORD pn );
BOOL GetTpValid( TCSG_FULL_FRAME_AFN_BASE *pAfnBase );
TCSG_DATA_PW* PW( TCSG_FULL_FRAME_AFN_BASE *pAfnBase );
TCSG_DATA_Tp* Tp( TCSG_FULL_FRAME_AFN_BASE *pAfnBase );
TCSG_DATA_UNIT_ID GetDataUnitID( DWORD dwDI, WORD pn );
DWORD GetCurpns( TCSG_DATA_SHELL_BASE *pShBase, WORD pnArray[MAX_MP_NUM] );

void Add( TCSG_DATA_SHELL_BASE *pShBase, AFN_TYPE at);
void StartNewFrame(TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp);
void BufFullProc( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp, DWORD dwDISize);
void AddUnitID( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp, DWORD dwDI, WORD pn, DWORD dwFnSize );
void MoveFirst( TCSG_DATA_SHELL_BASE *pShBase );
void MovePrev( TCSG_DATA_SHELL_BASE *pShBase, AFN_TYPE at, DWORD dwDI );
BOOL MoveNext( TCSG_DATA_SHELL_BASE *pShBase,  AFN_TYPE at, DWORD dwDI  );
void AddTail( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp );
void AddTp( TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, TCSG_DATA_SHELL_BASE *pShBaseUp );
BOOL HaveData( TCSG_DATA_SHELL_BASE *pShBase );
BOOL NoData( TCSG_DATA_SHELL_BASE *pShBase);
BOOL CSGCheckPassWord(TCSG_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE *szPwd, BYTE *rErrType, BYTE *rErrData );
void CSGWriteCtrlEvent(BYTE byCtrlType,WORD wMPNo);
BOOL DataReverse(BYTE * pSrcData,DWORD dwSize);
WORD DA2Pn(BYTE byDa1,BYTE byDa2);
WORD Pn2DA(WORD pn);
BOOL HaveRate(DWORD dwDI);
BOOL GetRealDIandCnt(const TDI2Size byArrfn2Size[],DWORD dwDI,TDI2Size ** pFirstDI2Size,BYTE * pCnt,WORD *pInc);
BOOL DealMetDiffTime(TCSG_E1009D00 *pE1009D00,DWORD *dwValue);

BOOL CSG_DTToTimeYYMDHm(  TCSG_DateTimeYYMDHM *pType, TTime *pTm, TRANS_DIR td );
BOOL CSG_DTToTimeYDMHm( TCSG_DateTimeYMDHm *pType, TTime *pTm, TRANS_DIR td );
BOOL CSG_DTToTimeSmHDMY( TCSG_DateTimeSmHDMY *pType, TTime *pTm, TRANS_DIR td );
BOOL CSG_DTToTimeYMDHmS( TCSG_DateTimeYMDHmS *pType, TTime *pTm, TRANS_DIR td );
BOOL CSG_DTToTimeYDMW( TCSG_DateTimeYMDW *pType, TTime *pTm, TRANS_DIR td );
BOOL CSG_DTToTimeMDHm( TCSG_DateTimeMDHm *pType, TTime *pTm, TRANS_DIR td );
BOOL CSG_DTToTimeHmS( TCSG_CurTimeHmS *pType, TTime *pTm, TRANS_DIR td );
void CSG_DDESwitch(BYTE * Density,BYTE *pPeriod,BYTE *byUnit,BYTE byRatio,TRANS_DIR td);
void IncTime(TTime *pTime,TCSG_DTField *pDTFiled,BYTE byClass);
DWORD CalcTTimesRetMins(TCSG_DTField *pDTFiled, FUNC_TYPE fType);
DWORD GetDISize(const TDI2Size DISizeArray[],DWORD dwDI);
DWORD SearchDI(const TDI2Size DISizeArray[],DWORD dwDI);
void SetAttachSize(DWORD dwSize);
DWORD GetAttachSize(void);
BOOL EventAlmErrProc(TCSG_DATA_SHELL_BASE*pShBaseUp, TCSG_DATA_SHELL_BASE*pShBaseDwn,BYTE * pCalDCnt,BYTE * pErrCnt);
BOOL doSomeRelayStuff(TCSG_E3020001dwn *pDwn,
					  TCSG_DATA_SHELL_BASE *pShBase);
BOOL csgTaskDataProcess(TCSG_DATA_UNIT_ID tmpDUId,TCSG_DATA_SHELL_BASE *pShBase,TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn,
					 TASK_PARA_TYPE	curTaskParaType ,TCSG_DTField	*pDTFiled,WORD* pnArray);
BOOL LoopGetDataByTime(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn,
					   TCSG_DATA_SHELL_BASE *pShBaseUp,
					   TCSG_LoopInfo *pLoopInfo);
T3Bytes Dword2T3Byte(DWORD dwSrc);
void DataofDB2CSGBCD(BYTE byType, void * pOut,const void * pIn);
DWORD Long2CSGSignBcd(long nData,BYTE bySize,BYTE byUnit);
//CSG2015TaskFunc.c
BOOL TaskInfoGet(DWORD dwDI,void* pPara ,TASK_PARA_TYPE tpType);
BOOL GetTaskDIPNByTaskID(DWORD dwTaskId,DWORD DIArray[],BYTE *pDICnt,WORD pnArray[],BYTE * pPnCnt);
BOOL CurTaskIsUpTime(TCSG2015 *p,BYTE *CurTaskId,TASK_PARA_TYPE tpType);
BOOL GetRelayMessage(DWORD dwDI,void * message);
void SetTaskInfo(DWORD dwDI,void *para);
void CaliTimeByPara(DWORD *pLastSendT,BYTE byUpUnit,BYTE byPeriod);
BOOL AlignTimeByDDE(TTime * pTime,DWORD dwStartMins,DWORD dwEndMins,BYTE byDDE,AFN_TYPE at);
//CSG2015Event.c
void csgWriteEvent(WORD wMPNo,TCsgEvent *pEvent);
DWORD csgGetEventNum(WORD wType,TTime *pSTime,TTime *pETime);
BOOL csgReadEvent(WORD wMPNo,WORD wType,TTime *pTime,DWORD dwNo,TCsgEvent *pEvent);
BOOL Event2Buf(TCsgEvent *pEvent,BYTE *pBuf);
//返回序号个数及存储的数组
//返回值代表是否有事件
BOOL csgGetEventNo(/*WORD wMPNo,*/WORD wType,DWORD * pNoBuf,BYTE *pbyCount);
//根据序号取事件
void csgGetEventByNo(DWORD dwNo,TCsgEvent *pEvent);
//CSG2015Alm.c
void csgWriteAlm(WORD wMPNo,TCsgAlm *pAlm);
DWORD csgGetAlmNum(WORD wType,TTime *pSTime,TTime *pETime);
DWORD csgAllAlmCnt(void);
BOOL csgReadAlm(WORD wMPNo,WORD wType,TTime *pTime,DWORD dwNo,TCsgAlm *pAlm);
BOOL Alm2Buf(TCsgAlm *pAlm,BYTE *pBuf);
void AlmUpComplete(void);
BOOL AlmNeedsUp(void);
void AlmACDSet(BYTE byNeedAcd);
BYTE AlmACDGet(void);
BYTE ReadAlmInfo(void);
//CSG2015jl.c
void csgJLW_M2S(BYTE *pBuf,DWORD dwLen);
void JLSDevUpDaemon(void);
BOOL CSGJL_IsEnSlaveUp(void);
void CSGJL_SetSlaveUpStatus(BOOL bYes);
void CSGJL_SetMStep(BYTE status);
BYTE CSGJL_GetMStep(void);
BYTE CSGJL_GetTxNext(void);
void CSGJL_SetMTxNext(BYTE status);
BOOL CSGJL_CanSDisTxNext(void);
void CSGJL_ModifySDisTxNext(BOOL bYes);
void CSGJL_IncReqNo(void);
BYTE CSGJL_CurrentReqNo(void);
void CSGJL_SetCurCodeAddr(DWORD dwCode,DWORD dwAddr);
#endif
