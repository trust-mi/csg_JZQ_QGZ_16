#ifndef _YXDAEMON_H_
#define	_YXDAEMON_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif	
#endif
	
#define MAX_RXYXANDANALOGFM_SIZE		32
#define MAX_TXYXANDANALOGFM_SIZE		16
	
#define MIN_MYXANDANALOGFM_SIZE			5	
	
	//功能码定义
#define REQ_TXYXANDANALOG				0x02		//请求直流模拟量数据		
#define REQ_RXYXANDANALOG				0x82		//请求直流模拟量数据
	
#if(!__arm)
#pragma pack(1)
#endif
	typedef struct _TMYXAndAnalogFm{
		BYTE    byEB;
		BYTE    by90;
		BYTE	byContrl;
		BYTE	byOffset;
		BYTE	byDatalen;
		BYTE    Data[1];
	}PACK TMYXAndAnalogFm;
	
#if(!__arm)
#pragma pack()
#endif
	static void YX232Init(void);
	static void ResetYXCJ(void);
	static void RxFromeYX(void);
	static void Tx2YX(void);
	static BYTE ReadYKLed(void);
	static void LedBDDaemon(void);
	static void sys_WriteYX(DWORD dwRc);
	static void sys_WriteYXModuleVer(DWORD dwRc);
	static void sys_WriteAnalog(BYTE byAnalogNo,WORD wVal);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif