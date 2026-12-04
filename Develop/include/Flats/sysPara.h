#ifndef _SYSPARA_H_
#define	_SYSPARA_H_
BOOL sys_CfgApp(BYTE *pBuf);
/**************************************************************
 *	函 数 名 : sys_IPPortWrite
 *	函数功能 : 主站IP地址和端口写
**************************************************************/
BOOL sys_IPPortWrite(WORD wFlag,DWORD *pPara);
BOOL sys_IPPortRead(WORD wFlag,DWORD *pPara);

BOOL sys_APNParaWrite(WORD wFlag,char *pPara);
BOOL sys_APNParaRead(WORD wFlag,char *pPara);

BOOL sys_SysParaWrite(WORD wFlag,DWORD *pPara);
BOOL sys_SysParaRead(WORD wFlag,DWORD *pPara);
BOOL sys_SysParaWriteEx(DWORD wFlag,DWORD *pPara);
BOOL sys_SysParaReadEx(DWORD wFlag,DWORD *pPara);
BOOL sys_AnalogAdd(BYTE byAnalogNo,BYTE byYCType,WORD wMPNo);
BOOL sys_AnalogCfgRead(BYTE byAnalogNo,WORD *pwMPNo,BYTE *pbyYCType);
void sys_SetAnalogNum(BYTE byMaxNum);
BYTE sys_GetAnalogNum(void);
DWORD sys_GetAnalogValid(void);
BOOL sys_PulsAdd(BYTE byPulsNo,BYTE byDDType,WORD wConst,WORD wMPNo);
BOOL sys_PulsCfgRead(BYTE byPulsNo,WORD *pwMPNo,BYTE *pbyDDType,WORD *pwConst);
void sys_SetPulseNum(BYTE byMaxNum);
BYTE sys_GetPulseNum(void);
DWORD sys_GetPulseValid(void);
BOOL sys_CfgDwnPort(BYTE byPortNo,BYTE byPortContrl,DWORD dwPortRate,BYTE byFunc);
BOOL sys_GetDwnPortCfg(BYTE byPortNo,TPortSetCfg *pCfg);
BYTE sys_Yk2LC(BYTE byYKNo);
BYTE sys_LC2Yk(BYTE bySWNo);
BOOL sys_PKTmParaWrite(BYTE byNo,TPkTM *pPkTM);
BOOL sys_PKTmParaRead(BYTE byNo,TPkTM *pPkTM);
BOOL sys_CSGPKTmParaWrite(BYTE byNo,BYTE byPKTMNo,BYTE *pBuf);
BOOL sys_CSGPKTmParaRead(BYTE byNo,BYTE byPKTMNo,BYTE *pBuf);
BOOL sys_CSGSetDMDataMode(DWORD dwMode);
DWORD sys_CSGGetDMDataMode(void);
//南网专用参数
#if(MD_CSG2015)
BOOL sys_CSGComParaWrite(WORD wFlag,WORD *pPara);
BOOL sys_CSGComParaRead(WORD wFlag,WORD *pPara);
BOOL sys_CSGCfgAlmMask(WORD wFlag,BYTE *pMask);
BOOL sys_CSGGetAlmMask(WORD wFlag,BYTE *pMask);
BOOL sys_CSGCfgAccount(WORD wFlag,WORD *pAuto);
BOOL sys_CSGGetAccount(WORD wFlag,WORD *pAuto);
BOOL sys_CSGCfgThreshold(WORD wFlag,DWORD *pThreshold);
BOOL sys_CSGGetThreshold(WORD wFlag,DWORD *pThreshold);
BOOL sys_CSGCjCfgWrite(BYTE byPortNo,TCSGCJCfg *pCfg);
BOOL sys_CSGCjCfgRead(BYTE byPortNo,TCSGCJCfg *pCfg);
BOOL sys_CSGMeterCjCfgWrite(BYTE byMeterType,BYTE byMeterAttr,DWORD dwNo,DWORD dwData);
BOOL sys_CSGMeterCjCfgRead(BYTE byMeterType,BYTE byMeterAttr,DWORD dwNo,DWORD *pdwData);
BOOL sys_CSGCalcAdd(BYTE byCalNo,TCSGCalCfg *pCfg);
BOOL sys_CSGCalcGet(BYTE byCalNo,TCSGCalCfg *pCfg);
void sys_CSGSetCalcNum(BYTE byMaxNum);
BYTE sys_CSGGetCalcNum(void);
DWORD sys_CSGGetCalValid(void);
BOOL sys_CSGDiffAdd(BYTE byDiffNo,TCSGDiffCfg *pCfg);
BOOL sys_CSGDiffGet(BYTE byDiffNo,TCSGDiffCfg *pCfg);
void sys_CSGSetDiffNum(BYTE byMaxNum);
BYTE sys_CSGGetDiffNum(void);
DWORD sys_CSGGetDiffValid(void);
void sys_CSGSetDiffValid(DWORD dwFlag);
BOOL sys_CSGJLCfgWrite(DWORD dwFlag,DWORD *pPara);
BOOL sys_CSGJLCfgRead(DWORD dwFlag,DWORD *pPara);
BOOL sys_CSGGetVer(BYTE byFlag,WORD *pVer);
BOOL sys_CSGCfgSysPara(DWORD dwFlag,DWORD *pdwPara);
BOOL ParaMode_APQ_Def(void);
BOOL sys_CSGGetSysPara(DWORD dwFlag,DWORD *pdwPara);
BOOL CSGAlmIsCheck(BYTE byAlmNo);
BOOL CSGEventIsRec(BYTE byAlmNo);
BOOL CSGAlmIsUp(BYTE byAlmNo);
BOOL sys_CSGCfgYXType(BYTE byYXNo,BYTE byType);
BOOL sys_CSGGetYXType(BYTE byYXNo,BYTE *pbyType);
BOOL sys_CSGCfgYK(BYTE byYKNo,BYTE byType);
BOOL sys_CSGFKParaWrite(BYTE byNo,DWORD dwVal);
BOOL sys_CSGFKParaRead(BYTE byNo,DWORD *pdwVal);
BOOL sys_CSGCfgGrp(BYTE byNo,BYTE *pBuf);
BOOL sys_CSGGetGrpCfg(BYTE byNo,BYTE *pBuf);
BOOL sys_CSGEKTmParaWrite(BYTE byNo,BYTE *pBuf);
BOOL sys_CSGEKTmParaRead(BYTE byNo,BYTE *pBuf);
BOOL sys_CSGFRParaWrite(BYTE *pBuf);
BOOL sys_CSGFRParaRead(BYTE *pBuf);
BOOL sys_CSGJSCfgWrite(WORD wMPNo,WORD wRelTime);
BOOL sys_CSGJSCfgRead(WORD *pPara);
#if(MT_MODULE == MT_DF6204)
BOOL sys_CSGPParaWrite(BYTE byNo,DWORD dwVal);
BOOL sys_CSGPParaRead(BYTE byNo,DWORD *pdwVal);
#endif
#if(FUNC_AUTOMATER)
BOOL sys_CSGSearchParaWrite(BYTE byNo,BYTE *pBuf);
BOOL sys_CSGSearchParaRead(BYTE byNo,BYTE *pBuf);
#endif
#if(MD_LPK101 == YES)
BOOL sys_CSGGetLPKPara(DWORD dwFlag,BYTE *pData);
BOOL sys_CSGSetLPKPara(DWORD dwFlag,const BYTE *pData);
#endif
BOOL sys_CSGCTParaWrite(WORD wFlag,DWORD *pPara);
BOOL sys_CSGCTParaRead(WORD wFlag,DWORD *pPara);
//国网参数
#elif(MD_GB2008)
BOOL sys_GDWSysParaWrite(WORD wFlag,WORD *pPara);
BOOL sys_GDWSysParaRead(WORD wFlag,WORD *pPara);
BOOL sys_GDWFwdParaWrite(DWORD dwFlag,WORD *pPara);
BOOL sys_GDWFwdParaRead(DWORD dwFlag,WORD *pPara);
BOOL sys_GDWPhoneWrite(WORD wFlag,char *pPara);
BOOL sys_GDWPhoneRead(WORD wFlag,char *pPara);
BOOL sys_GDWGAddrWrite(WORD *pPara);
BOOL sys_GDWGAddrRead(WORD *pPara);
BOOL sys_GDWProxyInfoWrite(char *pUsr,char *pPsw);
BOOL sys_GDWProxyInfoRead(char *pUsr,char *pPsw);
BOOL sys_GDWCfgAlmMask(WORD wFlag,BYTE *pMask);
BOOL sys_GDWGetAlmMask(WORD wFlag,BYTE *pMask);
BOOL sys_GDWCjCfgWrite(BYTE byPortNo,TGDWCJCfg *pCfg);
BOOL sys_GDWCjCfgRead(BYTE byPortNo,TGDWCJCfg *pCfg);
BOOL sys_GDWDifCfgWrite(TDiffCfg *pCfg);
BOOL sys_GDWDifCfgRead(BYTE byDiffNo,TDiffCfg *pCfg);
BOOL sys_GDWJLCfgWrite(DWORD dwFlag,DWORD *pPara);
BOOL sys_GDWJLCfgRead(DWORD dwFlag,DWORD *pPara);
#endif










/**************************************************************
 *	函 数 名 : sys_APNPhoneEvWrite
 *	函数功能 : 设置主站、短信中心电话号码和APN、事件记录配置
**************************************************************/
BOOL sys_APNPhoneEvWrite(WORD wFlag,char *pPara);
BOOL sys_APNPhoneEvRead(WORD wFlag,char *pPara);
/**************************************************************
 *	函 数 名 : sys_CfgWrite
 *	函数功能 : 终端配置数量表
**************************************************************/
BOOL sys_CfgWriteEx(DWORD dwFlag,DWORD *pPara);
BOOL sys_CfgReadEx(DWORD dwFlag,DWORD *pPara);
BOOL sys_CfgWriteIni(DWORD dwFlag,DWORD *pPara);
BOOL sys_CfgReadIni(DWORD dwFlag,DWORD *pPara);
BOOL sys_CfgWriteHuBeiEx(DWORD dwFlag,DWORD *pPara);
BOOL sys_CfgReadHuBeiEx(DWORD dwFlag,DWORD *pPara);

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CfgWriteF38F39
//	函数功能 : 
///////////////////////////////////////////////////////////////
BOOL sys_CfgWriteF38F39(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType);
BOOL sys_CfgReadF38F39(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType);
BOOL sys_CfgWriteF38F39Ex(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType,BYTE byNum);
BOOL sys_CfgReadF38F39Ex(BYTE byFn,BYTE *pPara,BYTE byBigType,BYTE bySmallType);
void sys_CfgWriteF91(BYTE *byLong,BYTE *byLat);
void sys_CfgReadF91(BYTE *byLong,BYTE *byLat);
/**************************************************************
 *	函 数 名 : sys_VIPUsr
 *	函数功能 : 重点用户
**************************************************************/
BOOL sys_VIPUsrWrite( BYTE byFlag, WORD *pPara );
BOOL sys_VIPUsrRead(WORD *pPara);

/**************************************************************
 *	函 数 名 : sys_DifCfgWrite
 *	函数功能 : 写差动配置
**************************************************************/
BOOL sys_DifCfgWrite(/*BYTE byDiffNo,*/TDiffCfg *pCfg);
BOOL sys_DifCfgRead(BYTE byDiffNo,TDiffCfg *pCfg);
/**************************************************************
 *	函 数 名 : sys_EKTmParaWrite
 *	函数功能 : 电控时段写
**************************************************************/
BOOL sys_EKTmParaWrite(TEkTM *pEkTM);
BOOL sys_EKTmParaRead(TEkTM *pEkTM);
/**************************************************************
 *	函 数 名 : sys_AnalogWrite
 *	函数功能 : 写直流模拟量参数
**************************************************************/
BOOL sys_AnalogWrite(BYTE byAnalogNo,WORD wFlag,DWORD *pPara);
BOOL sys_AnalogRead(BYTE byAnalogNo,WORD wFlag,DWORD *pPara);
/**************************************************************
 *	函 数 名 : sys_HarmonyMaxWrite
 *	函数功能 : 谐波含有率上限
**************************************************************/
BOOL sys_HarmonyMaxWrite(DWORD dwFlag,DWORD *pPara);
BOOL sys_HarmonyMaxRead(DWORD dwFlag,DWORD *pPara);
BOOL sys_HarmonyMaxWriteEx(DWORD dwFlag,DWORD *pPara);
BOOL sys_HarmonyMaxReadEx(DWORD dwFlag,DWORD *pPara);

BOOL sys_AlmCfgWrite(DWORD dwFlag,WORD *pPara);
BOOL sys_AlmCfgRead(DWORD dwFlag,WORD *pPara);
/**************************************************************
 *	函 数 名 : sys_COMUserPswdWrite
 *	函数功能 : 通信参数用户名\用户密码设置
**************************************************************/
BOOL sys_COMUserPswdWrite(BYTE byFlag,char *pPara);
BOOL sys_COMUserPswdRead(BYTE byFlag,char *pPara);

BOOL sys_StatusIsOn(DWORD dwNo);
void sys_SetStatus(DWORD dwNo,DWORD dwArg0);
void sys_ClrStatus(DWORD dwNo,BYTE byFlag);

void chinaInfoWrite(BYTE byType,BYTE byBNo,char *pszInfo, BYTE byLen );
BYTE chinaInfoRead(BYTE byOffset,DWORD *pdwTime,BYTE *pbyType, BYTE *bRead, BYTE *pbyBNo,char *pszInfo);
BOOL sys_SetYK(BYTE bySwNo,DWORD dwAlmTime,DWORD dwXDTime);
BOOL sys_CloseYK(BYTE bySwNo);
BOOL newMeterNum_Read(WORD *pPara);
BYTE* strReverse( BYTE *pStr,BYTE bylen);

BOOL newMeterNum_Read(WORD *pPara);
WORD getTaskExCfgNum(BYTE byType);
BOOL TaskExCfgSuccess(WORD wMetIndex,BYTE byType,BYTE *pBuf);
BOOL sys_CfgTaskEx(WORD byP1p2,BYTE byType,WORD wlen,BYTE *pBuf);
BOOL sys_CfgTaskMeterEx(BYTE byType,WORD wMetNum, BYTE *pBuf);

BYTE sys_CfgReadTypeDINum(BYTE byDataType);
BOOL sys_CfgReadNoDI(BYTE byDataType,BYTE byNo,DWORD *pdwDI,BYTE *pbyLevel);
BOOL sys_CfgEventCJPara(BYTE byEventLevel,BYTE byPeriod,BYTE byUnit);
BOOL sys_ReadEventCJPara(BYTE byEventLevel,BYTE *pbyPeriod,BYTE *pbyUnit);
BOOL sys_CfgWriteJQDSEx(DWORD dwFlag,DWORD *pPara);
BOOL sys_CfgReadJQDSEx(DWORD dwFlag,DWORD *pPara);

#endif
