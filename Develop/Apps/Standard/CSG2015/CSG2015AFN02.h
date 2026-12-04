///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN02.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN02_H__
#define _CSG2015AFN02_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif

//登陆帧	
typedef struct _afn02_e0001000{
	WORD	 wPVersion;		
}PACK TCSG_AFN02_E0001000;

//登陆帧带时标	
typedef struct _afn02_e0001000_t{
	WORD	 wPVersion;					//版本号
	BYTE	 bySafeModule;				//是否有安全模块，有则需要安全认证
	TCSG_DateTimeSmHDMY	 LoginTime;		//当前时间标签
}PACK TCSG_AFN02_E0001000_t;

//心跳帧带时标	
typedef struct _afn02_e0001001_t{
	TCSG_DateTimeSmHDMY	 LoginTime;
}PACK TCSG_AFN02_E0001001_t;

#if (MOS_MSVC)
#pragma pack()
#endif
#endif
