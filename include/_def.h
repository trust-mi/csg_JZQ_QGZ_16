/*===============================================
//
//有关系统级常用变量及操作的宏定义
//
===============================================*/
#ifndef __DEF_H__
#define __DEF_H__

///////////////////////////////////////////////////////////////
//	宏 名 称 : 模块类型定义 MT_MODULE
//	功    能 : 用于区分不同的模块平台
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年1月30日
///////////////////////////////////////////////////////////////
#define	MT_DF6203_FK			0xDF04		//负控终端
#define	MT_DF6203_JZQ			0xDF07		//集中器
#define MT_DF6204				0xDF05		//配变终端
#define MT_CHL064_3C			0xDF06		//CHL064-3C采集器

///////////////////////////////////////////////////////////////
//	宏 名 称 : 模块类型定义 MT_MODULE
//	功    能 : 用于区分不同的模块硬件平台
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年3月12日
///////////////////////////////////////////////////////////////
//国网负控
#define HT_DF6203C				0xDF2303	//国网2013壳负控33	
#define HT_DF6203D				0xDF2307	//国网2013壳集中器		
#define HT_DF6203E				0xDF230A	//南网2015壳负控		
#define HT_DF6203F				0xDF230B	//南网2015壳集中器
#define HT_DF6203G				0xDF230C	//南网2015壳配变

///////////////////////////////////////////////////////////////
//	宏 名 称 : CPU类型定义
//	功    能 : 用于区分具体的CPU
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define MCT_ARM9260				0x00919260	

///////////////////////////////////////////////////////////////
//	宏 名 称 : 文件类型定义
//	功    能 : 用于区分X86格式与68K格式的文件
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define MFF_X86					0x86		//X86格式
#define MFF_68K					0x68		//68K格式

///////////////////////////////////////////////////////////////
//	宏 名 称 : LCD类型定义
//	功    能 : MTP_LCD的值
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年3月3日
///////////////////////////////////////////////////////////////
#define MLCD_160X160			0x160160	//160X160点阵的LCD


#define LCD_DRV_160X160_7529	0x7529		//160X160液晶驱动(7529)
#define LCD_DRV_160X160_1698	0x1698		//160X160液晶驱动(信利)

#define LSM_CSG_CON				10			//南网集中器界面
#define LSM_CSG_LCT				11			//南网负控界面

///////////////////////////////////////////////////////////////
//	宏 名 称 : 规约平台SearchOneFrame返回值
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define FM_SHIELD				0xFFFF0000  //控制码屏蔽字
#define FM_OK					0x00010000  //检测到一个完整的帧
#define FM_ERR					0x00020000  //检测到一个校验错误的帧
#define FM_LESS					0x00030000  //检测到一个不完整的帧（还未收齐）

///////////////////////////////////////////////////////////////
//	宏 名 称 : 交流采样类型定义
//	功    能 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2006年7月31日
///////////////////////////////////////////////////////////////
#define MJC_TYPE_ATT7022		0x7022		//芯片ATT7022E
#define MJC_TYPE_RN8302			0x8302		//芯片RN8302

#define	MJC_33					0x33		//三相三线交流采样
#define	MJC_34_220				0x34220		//三线四线交流采样
#define MJC_34_57				0x3457		//三相四线57.7电压
#define MJC_NULL				0x0			//无交采

///////////////////////////////////////////////////////////////
//	宏 名 称 : 数据类型宏定义
//	功    能 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2015年3月20日
///////////////////////////////////////////////////////////////
#define	MTP_AI					1			//遥测（瞬时量）
#define	MTP_CI					2 			//电度 (电量)
#define	MTP_XL					3 			//需量
#define MTP_MM					4 			//极值
#define MTP_STA					5 			//统计数据
#define	MTP_MXL					6			//月需量
#define	MTP_DCI					7			
#define	MTP_MCI					8			
#define	MTP_DAISTA				9			
#define	MTP_MAISTA				10
#define	MTP_DCIEX				11  		//预付费
#define	MTP_XBMM				12			
#define	MTP_XBSTA				13			
#define MTP_MM_PAY				14			//预付费控制
#define	MTP_MM_BP				15			//国网698报批稿极值
#define MTP_CJTIME				16 			//采集时间
#define MTP_METSTATUS			17 			//电表状态字
#define MTP_PF					18 			//功率因数区段			
///////////////////////////////////////////////////////////////
//	宏 名 称 : AT_GPRS
//	功    能 : 响应的模块类型定义
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2015年3月20日
///////////////////////////////////////////////////////////////
//响应AT模块的类型
#define AT_GPRS					1			//GPRS
#define AT_CDMA					2			//CDMA
#define AT_PSTN					3			//PSTN
#define AT_WIFI					4			//WIFI
//AT命令模块状态
#define AT_STS_MT_CHECK			0			//模块识别
#define AT_STS_POWEROFF			1			//模块断电
#define AT_STS_POWERON			2			//模块上电
#define AT_STS_MT_ON			3			//模块开机
#define AT_STS_MT_SIM			4			//查询SIM卡
#define AT_STS_MT_SIGAL			5			//检查信号强度
#define AT_STS_MT_CREG			6			//网络注册
#define AT_STS_MT_MODLE			7			//SIM当前网络
#define AT_STS_MT_APN			8			//配置连接参数
#define AT_STS_MT_NETACT 		9			//动态IP分配
#define AT_STS_MT_READY 		10			//模块就绪
#define AT_MT_STS_ToM			11			//连接到主IP!
#define AT_MT_STS_ToB			12			//连接到备1IP
#define AT_MT_WAIT_ToNEXT		13			//下一次拨号等待中
#define AT_MT_STS_ToB2			14			//连接到备2IP!

//WIFI命令
#define WIFI_NAME_PWD			21			//配置用名和密码
#define WIFI_STA				22			//配置模块类别
#define	WIFI_Z					23			//等待参数生效
#define WIFI_A					24			//查询模块状态
#define WIFI_NO_NAME			25			//无效wifi
///////////////////////////////////////////////////////////////
//	宏 名 称 : PWR_AC
//	功    能 : 系统电源状态 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年11月13日
///////////////////////////////////////////////////////////////
#define PWR_AC					0			//交流供电
#define PWR_DC					1			//直流供电
#define PWR_AC_CHARGING			2			//电池充电

///////////////////////////////////////////////////////////////
//	宏 名 称 : MAR_MAKELIB
//	功    能 : 编译选项
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
///////////////////////////////////////////////////////////////
#define MAR_STANDARD			1			//标准版本
#define MAR_SHAN_DONG			9   		//山东省
#define MAR_HE_NAN				11			//河南
#define MAR_SHAN_XI				12  		//山西
#define MAR_BEI_JING			14  		//北京
#define MAR_HU_BEI				16  		//湖北
#define MAR_HU_NAN				17  		//湖南
#define MAR_JIANG_SU			19  		//江苏
#define MAR_ZHE_JIANG			20  		//浙江
#define MAR_AN_HUI				21  		//安徽
#define MAR_JIANG_XI			22  		//江西
#define MAR_GUANG_DONG			23  		//广东
#define MAR_GUANG_XI			24			//广西
#define MAR_SI_CHUAN			27  		//四川
#define MAR_CHONG_QING			28  		//重庆
#define MAR_GAN_SU				33			//甘肃
#define MAR_NING_XIA			34			//宁夏
#define MAR_QING_HAI			35			//青海
#define MAR_JI_LIN				38			//吉林
#define MAR_HEI_LONG_JIANG		39			//黑龙江
#define MAR_JI_BEI				42			//冀北
#define MAR_PENG_LAI			64			//蓬莱128X128
#define MAR_GUI_ZHOU			2			//贵州
#define MAR_YI_TI_HUA			3			//广州一体化终端
		
///////////////////////////////////////////////////////////////
//	宏 名 称 : OEM_WISDOM
//	功    能 : OEM厂商代码
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2015年3月20日
///////////////////////////////////////////////////////////////
#define OEM_WISDOM		 		0			//威思顿电气
#define OEM_HTKJ		 		7			//四川合同科技

///////////////////////////////////////////////////////////////
//	宏 名 称 : ESAM类型定义
//	功    能 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2015年3月20日
///////////////////////////////////////////////////////////////
#define ESAM_GDW				1			//国网
#define ESAM_CSG				2			//南网
#define ESAM_NULL				0			//无

///////////////////////////////////////////////////////////////
//	宏 名 称 : 常用宏定义S
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#undef  YES
#define YES						1
		
#undef	NO					
#define NO						0
		
#undef  ON
#define ON              		1
		
#undef  OFF
#define OFF             		0
		
#undef  NULLP
#define NULLP					0
			
#define NONE					0
		
#define FALSE					0			//错误
#define TRUE					1			//正确


#ifdef _MSC_VER  //MSVC编译器
#define MOS_MSVC				YES
#define MDATATYPE				MFF_X86		//68K格式
#else
#define MOS_MSVC				NO
#define MOS_LINUX				YES
#define MDATATYPE				MFF_X86		//68K格式
#endif		

///////////////////////////////////////////////////////////////
//	宏 名 称 : 常用格式转换
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#undef  LOBYTE
#define LOBYTE(w)		(BYTE)(w)					//取一个WORD的低字节
#undef  HIBYTE
#define HIBYTE(w)		(BYTE)((WORD)w >> 8)		//取一个WORD的高字节
#undef  LOWORD
#define LOWORD(l)		(WORD)(l)					//取一个DWORD的低WORD
#undef  HIWORD
#define HIWORD(l)		(WORD)((DWORD)l >> 16)		//取一个DWORD的高WORD

#define LLBYTE(w)		((BYTE)(w))					//取一个DWORD的最低字节
#define LHBYTE(w)		((BYTE)((WORD)(w) >> 8))	//取一个DWORD的次低字节
#define HLBYTE(w)		((BYTE)((DWORD)(w) >> 16))	//取一个DWORD的次高字节
#define HHBYTE(w)		((BYTE)((DWORD)(w) >>24))	//取一个DWORD的最高字节

#define ArraySize(a)	(sizeof(a)/sizeof(a[0]))	//计算数缓大小


///////////////////////////////////////////////////////////////
//	宏 名 称 : 常用类型定义
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
typedef unsigned long   DWORD;
typedef unsigned long   ULONG;
typedef int             BOOL;
typedef unsigned char   BYTE;
typedef unsigned char   UCHAR;
typedef unsigned short  WORD;
typedef unsigned short  USHORT;
typedef void*			PVOID;
typedef char*			PCHAR;
typedef int             INT;
typedef unsigned int    UINT;
typedef unsigned int    *PUINT;
typedef unsigned int    size_t;

#if(MOS_MSVC)
typedef __int64			DLONG;
#else
typedef long long		DLONG;
#endif

#define INVALID(ptr)   (((DWORD)ptr==0x0)||((DWORD)ptr%4!=0))

///////////////////////////////////////////////////////////////
//	宏 名 称 : INVALIDB
//	功    能 : 地址有效性检测
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
//	参数说明 : ptr
///////////////////////////////////////////////////////////////
#define INVALIDB(ptr)  (((DWORD)ptr==0x0))

#define	IMAGIC_START	0x12345678
#define	IMAGIC_END		0x87654321

///////////////////////////////////////////////////////////////
//	宏 名 称 : 常用函数指针类型定义
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
typedef void*	HNPARA;  //指针与ID智能识别型，
typedef void*	HPARA;

typedef BOOL (*FB_V  )(void);
typedef BOOL (*FB_D  )(DWORD);
typedef BOOL (*FB_DD )(DWORD,DWORD);
typedef BOOL (*FB_DDH)(DWORD,DWORD,HPARA);

typedef BOOL (*FB_H  )(HPARA);
typedef BOOL (*FB_HH )(HPARA,HPARA);
typedef BOOL (*FB_HD )(HPARA,DWORD);
typedef BOOL (*FB_DHD)(DWORD,HPARA,DWORD);
typedef BOOL (*FB_HDD)(HPARA,DWORD,DWORD);
typedef BOOL (*FB_HDH)(HPARA,DWORD,HPARA);
typedef BOOL (*FB_HHH)(HPARA,HPARA,HPARA);

typedef int	  (*ID_HHI)(HPARA hPort,HPARA hBuf,int nSize);
typedef DWORD (*FD_V  )(void);
typedef DWORD (*FD_H  )(HPARA);
typedef DWORD (*FD_HH )(HPARA,HPARA);
typedef DWORD (*FD_HHD)(HPARA,HPARA,DWORD);
typedef DWORD (*FD_HD )(HPARA,DWORD);
typedef DWORD (*FD_HDD)(HPARA,DWORD,DWORD);
typedef DWORD (*FD_HDH)(HPARA,DWORD,HPARA);
typedef DWORD (*FD_D)(DWORD);
typedef DWORD (*FD_DD)(DWORD,DWORD);

typedef HPARA (*FH_V  )(void);
typedef HPARA (*FH_H  )(HPARA);
typedef HPARA (*FH_HH )(HPARA,HPARA);
typedef HPARA (*FH_HD )(HPARA,DWORD);
typedef HPARA (*FH_HDD)(HPARA,DWORD,DWORD);
typedef HPARA (*FH_HDH)(HPARA,DWORD,HPARA);

typedef void  (*FV_D  )(DWORD);
typedef void  (*FV_B  )(BOOL);
typedef void  (*FV_V  )(void);
typedef void  (*FV_H  )(HPARA);
typedef void  (*FV_HB )(HPARA,BOOL);
typedef void  (*FV_HH )(HPARA,HPARA);
typedef void  (*FV_HHH)(HPARA,HPARA,HPARA);
typedef void  (*FV_HHHH)(HPARA,HPARA,HPARA,HPARA);
typedef void  (*FV_HD )(HPARA,DWORD);
typedef void  (*FV_HDB)(HPARA,DWORD,BYTE);
typedef void  (*FV_HDS)(HPARA,DWORD,short);
typedef void  (*FV_HDD)(HPARA,DWORD,DWORD);
typedef void  (*FV_HDH)(HPARA,DWORD,HPARA);
typedef void  (*FV_HDHH)(HPARA,DWORD,HPARA,HPARA);
typedef void  (*FV_DD)(DWORD,DWORD);
typedef void  (*FV_DDD)(DWORD,DWORD,DWORD);
typedef void*  (*FPV_PV)(void*);


///////////////////////////////////////////////////////////////
//	宏 名 称 : 常用位操作宏定义
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define BIT31		0x80000000
#define BIT30       0x40000000
#define BIT29       0x20000000
#define BIT28       0x10000000
#define BIT27       0x8000000
#define BIT26       0x4000000
#define BIT25       0x2000000
#define BIT24       0x1000000
#define BIT23       0x800000
#define BIT22       0x400000
#define BIT21       0x200000
#define BIT20       0x100000
#define BIT19       0x80000
#define BIT18       0x40000
#define BIT17       0x20000
#define BIT16       0x10000
#define BIT15       0x8000
#define BIT14       0x4000
#define BIT13       0x2000
#define BIT12       0x1000
#define BIT11       0x800
#define BIT10       0x400
#define BIT9        0x200
#define BIT8        0x100
#define BIT7        0x80
#define BIT6        0x40
#define BIT5        0x20
#define BIT4        0x10
#define BIT3        0x08
#define BIT2        0x04
#define BIT1        0x02
#define BIT0        0x01



#if(MOS_MSVC)
#define PACK 
#pragma pack(1)
#else
#define PACK __attribute__ ((packed,aligned(1)))  
#endif

typedef struct _TPW{
	WORD aV[10000];
}PACK TPW;


typedef struct _TPDW{
	DWORD aV[10000];
}PACK TPDW;

#define VAR_RESERVATION(x) do {(x) = (x);} while (0);		//对于未使用变量为了避免警告。
#if(MOS_MSVC)
#pragma pack()
#endif
#endif

