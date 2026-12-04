///////////////////////////////////////////////////////////////
//	文 件 名 :errid.h
//	文件功能 :错误信息宏定义
//	作    者 : DF6200软件组
//	创建时间 : 2004年2月5日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef _ERRID_H_
#define _ERRID_H_

///////////////////////////////////////////////////////////////
//	宏 名 称 : 文件系统错误信息码
//	功    能 : 
//	备    注 : 1000-1099
//	作    者 : DF6200软件组
//	时    间 : 2004年2月5日
///////////////////////////////////////////////////////////////
#define MF_DOSERR			1000   //DOS初始化错
#define MF_SEEK_SIZE		1001   //长度
#define MF_ENTRY			1002  //入口
#define MF_CLUSTER			1003  //入口
#define MF_CFREAD			1004  //入口
#define MF_CFWRITE			1005
#define MF_NOMEM			1006   
#define MF_NAME				1007   
#define MF_PATH				1008   
#define MF_NOFDT			1009   
#define MF_NOSPACE			1010   
#define MF_OPEN				1011  
#define MF_LINK				1012
#define MF_TOOLARGE			1013


#endif
