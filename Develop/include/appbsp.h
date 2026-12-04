  ///////////////////////////////////////////////////////////////
//	文 件 名 :appbsp.h
//	文件功能 : BSP板级支持包的基本函数
//	作    者 : 吴成谱
//	创建时间 : 2005年4月8日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef _APPBSP_H_
#define _APPBSP_H_
#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif

BOOL IsACSupply(void);
void InitLCD(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : DisRstDogOn/Off
//	函数功能 : 当禁止系统复位功能时，可调用DisRstDogOn，如磁盘操作期间
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DisRstDogOn (void);//禁止复位看门狗
void DisRstDogOff(void);//允许复位看门狗
void RstDogOn(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : HW_ReBoot
//	函数功能 : 系统直接复位
//	处理过程 : 
//	备    注 : 最底层的复位函数， 尽量调用SystemReset来复位
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : DWORD FStart程序入口指令的地址
///////////////////////////////////////////////////////////////
void HW_ReBoot(DWORD FStart);

///////////////////////////////////////////////////////////////
//	函 数 名 : SysCheck
//	函数功能 : 系统自检
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SysCheck(void);

BOOL eepromWrite(WORD wAddr,BYTE *pBuf,WORD wLen);
BOOL eepromRead(WORD wAddr,WORD wLen,BYTE *pBuf);
BOOL eepromReadOldRunTime(TOldRunTime *pOldRunTime);
BOOL eepromWriteOldRunTime(TOldRunTime *pOldRunTime);

void YXInit(void);
void yxHWInit(void);
void pulseInit(void);
void pulseAdd2(BYTE byLine);
BOOL pulseGetPower(BYTE byPulseNo,long *pAI );
BOOL pulseGetAvgPower(BYTE byPulseNo,long *pAI );
void pulseConstWrite(BYTE byPulseNo,WORD wConst);
void pulseFvWrite(BYTE *pFv);
void pulseTask(void);
void SavePulseDD(void);
void pulseClear(void);
void almAlarmDaemon(void);

void batCharge(DWORD dwCtrl);
BOOL adResultRead(BYTE byType,WORD *pwVal);
BOOL batInCharging(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : TimeEnable
//	函数功能 : 对钟允许标志检测
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : BOOL 
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TimeEnable(void);
void pulseFvWrite(BYTE *pFv);

///////////////////////////////////////////////////////////////
//	函 数 名 : ContrastBright
//	函数功能 : LCD调亮
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年3月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ContrastBright(WORD wStep);

BOOL BackLightIsOn(void);
void OpenBackLight(void);
void CloseBackLight(void);

void bspSetCtrlLeds(WORD wLedStatus);
void sysSaveSysInfo(void);

#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif	
#endif
