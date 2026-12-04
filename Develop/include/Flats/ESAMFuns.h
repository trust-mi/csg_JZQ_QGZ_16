#ifndef _ESAM_FUNS_H_
#define _ESAM_FUNS_H_
#if(ESAM_TP == ESAM_GDW)
#include "../Apps/Standard/GB2008/GB2008DataDef.h"
#if(MOS_MSVC)
#	pragma pack(1)
#endif
typedef struct _TESAM_CMD{
	BYTE Guide;
	BYTE Cla;
	BYTE Ins;
	BYTE P1;
	BYTE P2;
	WORD wLen;
}PACK TESAM_CMD;
#if(MOS_MSVC)
#pragma pack()
#endif
BOOL InitESAM(void);
BOOL ResetYff(void);

BOOL TSend_Command(TESAM_CMD *pCmd);
DWORD TESAM_CardInfo(  BYTE ByTYPE,BYTE byLen,BYTE *pData );
DWORD TESAM_CardNo(  BYTE ByTYPE,BYTE byLen,BYTE *pData );
DWORD TESAM_SesionSetUpOrRecovery(WORD wLen, BYTE* pSendData, BYTE* pRevData );
DWORD TESAM_SesionAuth(WORD wLen, BYTE* pSendData, BYTE* pRevData );
BOOL TESAM_PrivateKeyUpdate(WORD wLen, BYTE* pSendData);
BOOL TESAM_PrivateKeyGen( BYTE *pDataSign );
BOOL TESAM_CardUpdate(  BYTE byP1Key, BYTE byP2Key, WORD wDataLen, BYTE *pData);
BOOL TESAM_IntelAuth(WORD wDataLen, BYTE *pData);
BOOL TESAM_OutAuth(WORD wDataLen, BYTE *pData);
BOOL TESAM_KeyStatusChange(BYTE byP1, WORD wDataLen, BYTE *pData );
BOOL TESAM_NumReset(WORD wDataLen, BYTE *pData );
BOOL TESAM_MACVerify( GB28_FULL_FRAME_AFN_BASE *pAfnBase, GB28_DATA_PW *pPW);
BOOL TESAM_GetRandom( BYTE *prRand );
BOOL TESAM_TranInterMeter(BYTE byP2,WORD wlen,BYTE *pSData,BYTE *pRData);
BOOL TESAM_TranMeterDriect(BYTE byP1,BYTE byP2,BYTE byType,WORD wlen,BYTE *pData,BYTE *pMeterData,BYTE *pDisperData,BYTE *pInitData,BYTE *pbyReval);
BOOL TESAM_TranMeterInit(WORD wLen,BYTE *byData);
BOOL TESAM_WriteShareFile(void);
BOOL TESAM_Trans(BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen,DWORD dwTimeOut);
#endif//#if(FUN_ESAM)

#endif//_ESAM_FUNS_H_
