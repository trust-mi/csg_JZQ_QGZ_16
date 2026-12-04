#ifndef __MPPARA_H_
#define __MPPARA_H_
BOOL mp_IsValid(WORD wMPNo);
BOOL mp_MeterSeq2MPNo(WORD wMPSeq,WORD *pwMPNo);
BOOL sys_AddMP(WORD wMPNo,BYTE byType,TMetCfg *pCfg);
BOOL sys_DelMP(WORD wMPNo);
BOOL mp_MeterStrCfgWrite(WORD wMPNo,DWORD dwNo,char *pszstr);
BOOL mp_MeterStrCfgRead(WORD wMPNo,DWORD dwNo,char *pszstr);
BOOL mp_BaseCfgWrite(WORD wMPNo,WORD wFlag,DWORD *pPara);
BOOL mp_BaseCfgRead(WORD wMPNo,WORD wFlag,DWORD *pPara);
BOOL IsCfgMPMonFrz(WORD wMPNo,BYTE byType);
BOOL Addr2MPNo(DWORD dwAddr,WORD wAddrEx,WORD *pwMPNo);
WORD GetMPNum(BYTE byType);
BYTE mp_PhaseRead(WORD wMPNo);
#if(MD_GB2008)
BOOL mp_GDWDelMeter(BYTE byPortNo);
#elif(MD_CSG2015)
BOOL IsCSGPubMP(WORD wMPNo,TMetCfg *pCfg);
BOOL IsCSGMutiMeter(WORD wMPNo);
BOOL mp_CSGCfgMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
BOOL mp_CSGCfgMPAlmPara(WORD wMPNo,WORD wNo,BYTE *pPara);
BOOL mp_CSGGetMPAlmPara(WORD wMPNo,WORD wNo,BYTE *pBuf);
BOOL sys_CSGDelMP(WORD wMPNo);
BOOL mp_CSGCfgCtrl(WORD wMPNo,BYTE *pAddr,BYTE byType,DWORD dwCtrlPass,DWORD dwOpCode,BYTE byValidMin);
BOOL mp_CSGCtrlIsValid(WORD wMPNo,BYTE *byCtrlType);
BOOL mp_CSGGetCtrlPara(WORD wMPNo,DWORD *pdwCtrlPass,DWORD *pdwOpCode,BYTE *pbyValidMin);
void mp_CSGWriteCtrlType(WORD wMPNo,BYTE byCtrl);
#endif

void InitMPParas(void);
#endif
