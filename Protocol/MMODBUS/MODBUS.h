
#ifndef _MMODBUS_H_
#define _MMODBUS_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

// ========= 定时任务标志 =========
//////////////////////////////////////////

#define MSF_SS			0		
#define MSF_AP			1		
#define MSF_V			2		

#define MAX_TXDFM_SIZE  50		//最大发送帧长
#define MAX_RXDFM_SIZE  256		//最大接收帧长
#define MIN_RXDFM_SIZE  4		//最小接收帧长


#define FUNC_01         0x01
#define FUNC_02         0x02
#define FUNC_03         0x03
#define FUNC_04         0x04
#define FUNC_05         0x05


typedef struct 
{
	BYTE  m_byReqType;			//召唤数据类型
}TMDWATER;

typedef struct 
{
	BYTE  m_byReqType;			//召唤数据类型
}TMDHOT;


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
