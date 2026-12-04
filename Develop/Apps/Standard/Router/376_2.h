#include "_def.h"
#include "funFlat.h"
#include "Flats.h"


extern BYTE	gbyInAskAnsw;
void Tx_698Fm1(DWORD dwDAddr,WORD wDAddEx,BYTE byRelay,BYTE* pbyRelayAddr,BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen);
void TxAfn00_F1(DWORD dwChlSta,WORD wDelay);
BOOL TxAfn01_F1(void);
BOOL TxAfn01_F2(void);
BOOL TxAfn01_F3(void);
BYTE TxAfn02_F1(DWORD dwDAddr,WORD wDAddEx,BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen);
BOOL TxAfn03_F1(void);
BOOL TxAfn03_F4(void);
BOOL TxAfn03_F5(void);
BOOL TxAfn03_F7(void);
BOOL TxAfn03_F8(void);
BOOL TxAfn03_F9(BYTE byType, BYTE byLen, BYTE *pBuf, WORD *pwDly);
BOOL TxAfn03_F10(void);
BOOL TxAfn03_F11(BYTE byAfn, BYTE *pFnList);
BOOL TxAfn04_F1(BYTE byTime);
BOOL TxAfn04_F2(void);
BOOL TxAfn04_F3(BYTE byBaud, DWORD dwAddr, WORD wAddrEx, BYTE byPro, BYTE byLen, BYTE *pBuf);
BOOL TxAfn05_F1(BYTE byAddr[6]);
BOOL TxAfn05_F2(void);
BOOL TxAfn05_F3(BYTE byLen, BYTE* pBuf);
BOOL TxAfn05_F4(BYTE byTimeOut);
BOOL TxAfn05_F5(BYTE byChanelNo, BYTE byPower);
BOOL TxAfn10_F1(void);
BOOL ExTxAfn10_F2(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum);
BOOL TxAfn10_F3(DWORD dwAddr,WORD wAddrEx);
BOOL TxAfn10_F4(void);
BOOL TxAfn11_F5(TTime* pTime, WORD wMin);
BOOL TxAfn11_F1(DWORD dwAddr, WORD wAddEx, WORD wNo, BYTE byRule);
BOOL TxAfn11_F2(DWORD dwAddr,WORD wAddrEx);
BOOL ExTxAfn11_F2(TAddr *pAddr,WORD wNum);
BOOL TxAfn11_F4(BYTE byRigster, BYTE byStudy);
BOOL TxAfn11_F6(void);
BOOL TxAfn11_F102(void);
BOOL TxAfn12_F1(void);
BOOL TxAfn12_F2(void);
BOOL TxAfn12_F3(void);
BYTE TxAfn13_F1(DWORD dwDAddr,WORD wDAddEx,BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen);
void TxAfn14_F1(DWORD dwDAddr,WORD wDAddEx,BYTE byType, BYTE* pData, BYTE byLen);
void TxAfn14_F2(void);
BOOL TxAfn14_F3(BYTE *pData, BYTE byLen);
BOOL TxAfn10_F5(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum);
BOOL RecDeal(BYTE byAfn, WORD wFn, BYTE* pBuf,  FB_HD AfnFun);
BOOL ExTxAfn11_F1(HPARA *pPara);
BYTE HR_TxAfnF0_Fn(BYTE byFn, BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen, BYTE *pbyRFn);
BOOL MI_TxAfnF0_F4(TTime *pTime);
BOOL RxAfn03_F10(BYTE* pBuf, DWORD dwLen);
BOOL RxAfn03_F1(BYTE* pBuf, DWORD dwLen);
BOOL TxAfn15_F1(WORD wLen, BYTE* szPtr, DWORD *pdwOKNum);