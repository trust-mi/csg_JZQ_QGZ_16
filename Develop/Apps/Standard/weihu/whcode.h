#ifndef _whCode_H_
#define _whCode_H_

//功能码定义
#define WH_UNKNOW		0x00	//无效命令
#define SYS_RESET       0x01	//系统复位 
#define COMM_BUF		0x02	//察看通讯缓冲区
#define GY_MESSAGE		0x03	//查看规约报文
#define SYS_INFO		0x04	//查看系统运行信息
#define RESET_SYSINFO	0x05	//复位系统运行信息读指针
#define TIMEREQ         0x06	//请求时钟
#define TIMESET         0x07	//对钟

#define FILE_WRITE		0x08	//文件下装
#define FILE_READ		0x09	//文件上装
#define	FILE_DIR		0x0A	//目录列表
#define FILE_DEL		0x0B	//文件删除

#define FILE_WRITE_HEAD		0x14	//文件下装头
#define FILE_WRITE_TAIL		0x15	//文件下装尾

#define ON_WATCH	    0x16	//打开端口监视
#define GET_WATCHDATA   0x17	//读监视报文
#define OFF_WATCH       0x18	//关闭监视
#define INIT_VIEW_PULSE 0x19	//初始化查看脉冲计数
#define VIEW_PULSE		0x1A	//查看脉冲计数
#define PULSE_RECVINFO  0x1B	//查看接收信息
#define INIT_YXSTATUS	0x1C	//初始化读遥信状态
#define SET_PULSEBASE   0x1D    //设置脉冲底值

#define CF_FORMAT		0x1E	//格式化CF卡
#define READ_MIMA		0x1F	//读取用户密码
#define READ_SYSTEM     0x20    //读取系统信息
#define RENFILE         0x39    //重命名文件
#define FILETIME        0x3A    //修改文件时间
#define YK_ACT          0x3E    //遥控执行命令
#define FILE_WRITE2		0x41	//带地址信息的文件下装
#define ZHENGDING		0x43	//系数整定

#define CLEAR_ENERGY	0x4D	//清电能数据
#define CLEAR_XL		0x4E	//清需量数据
#define TEST_ALARM		0x4F	//测试告警
#define	TEMPADJUST		0x50	//温度校准	
#define RESTORE         0x51    //现场抄表
#define GPRSINFO        0x52    //无线通讯状态
#define I0ADJUST		0x53    //零序电流整定
#define CAPACT			0x54    //电容器投切
#define PARAFAC			0x55    //出厂参数设置
#define PARAFACREAD		0x56    //出厂参数读取
#define TASKINFO_R		0x57
#define DEBUGINFO_R		0x58    //调试信息 读
#define DEBUGINFO_W		0x59    //调试信息 写
#define CODEADDR_R		0x60    //行政区码终端地址 读
#define CODEADDR_W		0x61    //行政区码终端地址 写
#define LOCAL_NET_R		0x62    //本地网络地址 读
#define LOCAL_NET_W		0x63    //本地网络地址 写
#define ROUTEINFO		0x64    //载波版本
#define ESAM			0x65    //ESAM
#define TRACEINFO		0x66    //车间调试
#define METERNO_R		0x67    //本地网络地址 读
#define METERNO_W		0x68    //本地网络地址 写
//版本号定义
#define VERSION_01		0x01
#define VERSION_02		0x02
#define VERSION_03		0x03

#endif
