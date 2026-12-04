#ifndef _HWFLAT_H_
#define _HWFLAT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

DWORD GetNvRamBase(void);
DWORD GetNvRamSize(void);

void WatchDog(DWORD dwStatus);

//====VSerChip驱动====
BOOL WinCommDrv(HPARA hPort);

//====ARM 端口驱动====
//RS485口
BOOL RS485Drv(HPARA hPort);
//GPRS/CDMA模块驱动
BOOL ModuleDrv(HPARA hPort);

BYTE ioReadb(BYTE byOfft);

void LedOn(WORD wLedType);
void LedOff(WORD wLedType);
void LedFlicker(WORD wLedType);
void gpioSet(BYTE byPinNo,DWORD dwStatus);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif

