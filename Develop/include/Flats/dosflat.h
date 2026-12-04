/*===============================================
//
//有关文件的应用接口
//
===============================================*/
#ifndef _DOSFLAT_H_
#define _DOSFLAT_H_
#include "userdos.h"
#if(MOS_MSVC)
#define DATA_PATH		"C:/DF6203FS(CSG)"
#define ZK_PATH			"./VCLiB/VLinux"
#else
#define DATA_PATH		"/DF6203FS"
#define ZK_PATH			"/usr/lib"
#endif

typedef struct  _TCFInfo  {  
    BYTE   FatType; //FAT表类型
    DWORD  dwFreeBytes;		//空闲字节数
    DWORD  dwUsedBytes;		//已用字节数
    DWORD  dwBadBytes;		//已坏字节数
}TCFInfo;

/*------------------------------------------------------------------------------------------*/
/*说明:由于定长文件不能进行追加,因此特定义如下扩展文件的长度的函数;                         */
/*函数入口:filename    :文件名                                                              */
/*         count       :扩展长度                                                            */
/*         control     :保留字                                                              */
/*函数出口:                                                                                 */
/*------------------------------------------------------------------------------------------*/
DWORD FileSetLen(char *filename,DWORD len,BOOL bFill);
#define  CreateFixed  FileSetLen

/*------------------------------------------------------------------------------------------*/
/*说明:扫描存储卡,对存储卡的总容量,已用容量,空闲容量,损坏容量进行上报(单位:字节)            */
/*函数入口:*stCFStatus :传回上述各种值的结构体,每个值代表的意义请参看FS_CFOperate.h中的定义 */
/*函数出口:                                                                                 */
/*------------------------------------------------------------------------------------------*/
void GetCFInfo(TCFInfo *pCFI);

//***********************************************************************************//
//  功  能：取目录
//  参  数：filename -- 目录名
//          offset -- 读取文件的偏移量
//          length -- 读取的字节数
//          len    -- 数据缓冲区的长度
//  输  出：buf    -- 存放数据的缓冲区
//          len    -- 返回数据的长度  
//***********************************************************************************//
typedef struct _TReadDir{
	char *iszName;			//输入项：文件名
	void *ipvBuf;			//输入项：缓冲区
	DWORD idwBufLen;		//输入项：缓冲区大小
	DWORD idwOffset;		//输入项：文件名偏移量
	DWORD odwReadLen;		//输出项：实际读的长度
}TReadDir;

typedef struct _TFileInfo{
	DWORD FileLen;			//输出项：文件长度
	TTime Time;				//输出项：  文件时间
}TFileInfo;

BOOL FileGetInfo(char *FileName,TFileInfo *pFI);
DWORD Format(BYTE mode);
BOOL FileCopy(char *pSFileName,char *pDFileName);
BOOL CompFile(char *szSoure,char *szTarget);
#endif
