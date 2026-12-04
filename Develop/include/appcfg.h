///////////////////////////////////////////////////////////////
//	文 件 名 : appcfg.h
//	文件功能 : 
//	作    者 : 
//	创建时间 : 2009年3月25日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 :  
// 2014.05.17 zhj 加入安徽规范，版本升级为11.1.00
// 2014.05.21 zhj 修正安徽电表冻结数据不连续时485补采62天数据不完整的BUG，版本升级为11.1.01
// 2014.06.06 zhj 因376.1查询版本只支持4位ASCII码，故调整集中器版本号为B.X.XX格式，液晶和维护软件仍显示为11.x.xx
// 2014.06.11 zhj 加入湖北规范，版本升级为11.1.03
// 2014.07.15 zhj 解决湖北每次上电加交采测量点写文件问题，版本升级为11.1.04
// 2014.08.14 zhj 增加曲线冻结密度可设，版本升级为11.1.05
// 2014.11.11 zhj 解决停上电事件比对表设为载波表时，载波口不停抄读该表不切换其它表的问题，版本升级为11.1.06
// 2014.12.09 jjy 优化载波抄表及部分应用 版本升级为11.2.00
///////////////////////////////////////////////////////////////
#ifndef _APPCFGS_H_
#define _APPCFGS_H_

#include "_def.h"
#include "SysDef.h"
#include "module.h"
#include "ostype.h"
#include "UserCfg.h" 
#include "DF6203Cfg.h"
#include "Configs/CFG_DF6203.h"
#include "Configs/ABC_DF6203.h"
#include "../Apps/DF6203/Sample/Sample.h"
#include "../Apps/DF6203/Meter/meter.h"
#include "../Apps/DF6203/Sample/Harmonytask.h"     
///////////////////////////////////////////////////////////////
//	宏 名 称 : MTST_HISPEED
//	功    能 : 超速调试模式
//	备    注 : 0-不超速；其他为每秒增加的秒数,即倍数
//	作    者 : 吴成谱
//	时    间 : 2004年2月13日
///////////////////////////////////////////////////////////////
#define MTST_HISPEED   0
#ifndef MCPUSN
	#define MCPUSN NO
#endif

#define MFUN_MEMWATCH		YES			//功能—内存监视
#define MLCD_SCHAR			YES			//特殊字符
#define MVER_SOFTWARE		0x1307		//版本号
///////////////////////////////////////////////////////////////
//	宏 名 称 : 系统寄存器定义
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月10日
///////////////////////////////////////////////////////////////
#define MREGBASE			0
#define MREG_ROM_ANCHOR   (MREGBASE+0x00)  //ROM Anchor寄存器, pSOS专用
#define MREG_RAM_ANCHOR   (MREGBASE+0x04)  //ROM Anchor寄存器, pSOS专用

//以上为PSOS系统专用，以下为用户自定义，从0x408到0x1000有效
#define MREG_MAGIC        (MREGBASE+0x08)  //寄存器有效的 MAGIC
#define MREG_NVSIZE       (MREGBASE+0x0C)  //NVRAM大小的寄存器
#define MREG_RST_CNT      (MREGBASE+0x10)  //异常复位寄存器,
#define MREG_AUTORST      (MREGBASE+0x14)  //自动复位状态寄存器,
#define MREG_DOGCHK       (MREGBASE+0x18)  //检狗状态状态寄存器,
#define MREG_CHKRESULT    (MREGBASE+0x1C)  //系统自检状态
#define MREG_LASTTASK     (MREGBASE+0x20)  //最后一个运行的任务
#define MREG_DOUBLE       (MREGBASE+0x24)  //双机标志
#define MREG_TRACEOK      (MREGBASE+0x28)  //用于屏蔽BOOT内已显示的Trace信息
#define MREG_WORKSTATUS	  (MREGBASE+0x2C)  //用于保留主备机工作状态
#define MREG_SCANDISKTM	  (MREGBASE+0x30)  //磁盘扫描的间隔时间（单位分钟）
#define MREG_Y2KSECS	  (MREGBASE+0x34)  //当前相对于2000/1/1零时的秒数
#define MREG_OFFTIME	  (MREGBASE+0x38)  //系统停运的时间
#define MREG_CPUTSTOK	  (MREGBASE+0x3C)  //CPU板自检结果
#define MREG_APPERRCNT	  (MREGBASE+0x40)  //BIOSV2专用
#define MREG_HZKANCHOR	  (MREGBASE+0x44)  //V7字库专用
#define MREG_WHADDR1  	  (MREGBASE+0x48)  //维护规约专用地址1（本机地址）
#define MREG_WHADDR2  	  (MREGBASE+0x4C)  //维护规约专用地址2（本机地址）
#define MREG_PARACH		  (MREGBASE+0x50)  //参数变化标志寄存器
#define MREG_CHARGE		  (MREGBASE+0x54)  //电池充电标志标志寄存器
#define MREG_ONTIME		  (MREGBASE+0x58)  //系统最近一次上电时间
#define MREG_FLASHTYPE	  (MREGBASE+0x5C)	//FLASH类型
#define MREG_FASTRESET	  (MREGBASE+0x60)	//系统快速复位标识(此时引导不检测文件是否升级)	
#define MREG_DBG		  (MREGBASE+0x100)  //调试字
#if(MOS_MSVC)
#define	KEY_CS			  (MREGBASE+0x104)  
#endif

#define MSPI_BASE		  (MREGBASE+0x300)  //300-C00 
#define MTRACE_BASE		  (MREGBASE+0xC00)  //Trace信息 

///////////////////////////////////////////////////////////////
//	宏 名 称 : REGMAGIC
//	功    能 : 标记REG区完好的标志位
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月15日
///////////////////////////////////////////////////////////////
#define MREGMAGIC   0x4E564F4B

///////////////////////////////////////////////////////////////
//	宏 名 称 : MTRACE_BASE
//	功    能 : Trace信息的地址
//	备    注 : 以下数据不许调整
//	作    者 : 吴成谱
//	时    间 : 2004年2月15日
//	参数说明 : SDRAM_BASE+0x1000
///////////////////////////////////////////////////////////////
#define MNUM_TRACEINFO       50//系统错误信息记录缓冲区
#define MLEN_TRACEINFO       60//每条错误记录的最大长度 //共占用0xFA0个空间

///////////////////////////////////////////////////////////////
//	宏 名 称 : 系统自检结果状态位定义
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月10日
//	参数说明 : 1<<0
///////////////////////////////////////////////////////////////
#define MCR_DOG    (1<<0)  //看门狗状态
#define MCR_HW     (1<<1)  //硬件自检
#define MCR_BOOT   (1<<2)  //BIOS自检
#define MCR_APP    (1<<3)  //ROM自检
#define MCR_DOS    (1<<4)  //DOS自检
#define MCR_SPACE  (1<<5)  //CF卡剩余空间小，由APP检测
#define MCR_PARA   (1<<6)  //参数错误
#define MCR_NOMEM  (1<<7)  //内存耗尽
#define MCR_ZK	   MCR_HW //字库自检 V7TRUE,V8检测内嵌字库是否正常,由BIOS检测
//不掉电RAM区
#define NVRAM_USER_SIZE	  (3*1024*1024)

#endif  


