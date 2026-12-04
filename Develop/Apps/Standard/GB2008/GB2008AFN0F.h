#ifndef _GB_2008_AFN_0F_H_
#define _GB_2008_AFN_0F_H_
/********************************************************************
	created:	2007/11/19
	created:	19:11:2007   10:41
	filename: 	D:\网络表\GB2008\GB2008AFN0F.h
	file path:	D:\网络表\GB2008
	file base:	GB2008AFN0F
	file ext:	h
	author:		WFG
	
	purpose:	文件传输
*********************************************************************/

#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


#if(!__arm)
#pragma pack(1)
#endif

#define FI_NOERR	0	//没有错误
#define FI_FULERR	1	//空间不足
#define FI_ERR		2	//写入错误/校验错误/长度错误
#define FI_UNNEED	3	//时间一致无需升级

#define FI_EXIST	0xFF//文件存在

typedef struct GB28_DATA_AFN0F_F1_DWN
{
	BYTE byFileID;		//文件标识 BIN 1
	BYTE byFileArrib;	//文件属性 BIN 1
	BYTE byFileOrder;	//文件指令 BIN 1
	WORD wSectCnt;	//总段数n BIN 2
	DWORD dwIOffset;//第i 段标识或偏移（i=0~n） BIN 4
	WORD wDataLen;	//第i 段数据长度Lf BIN 2
	BYTE _byDataStartAddr;//文件数据 BIN Lf
}PACK GB28_DATA_AFN0F_F1_DWN;

typedef struct GB28_DATA_AFN0F_F1_UP
{
	DWORD dwIOffset;//第i 段标识或偏移（i=0~n） BIN 4
}PACK GB28_DATA_AFN0F_F1_UP;

typedef struct GB28_DATA_AFN0F_F10_DWN
{
	BYTE  byType1;    //标识位
	BYTE  byRouter;  //有效无效
	DWORD dwType2;   //标识位
	BYTE byFlags;    //有效无效
}PACK GB28_DATA_AFN0F_F10_DWN;
typedef struct GB28_DATA_AFN0F_F10_UP 
{
	BYTE  byRouter;  
	DWORD dwType2;   //标识位
}PACK GB28_DATA_AFN0F_F10_UP;

typedef struct GB28_DATA_AFN0F_F11_DWN
{
	BYTE byRWFlag; //设置命令和读取标识
	BYTE byNumArray[6];
}PACK GB28_DATA_AFN0F_F11_DWN;

typedef GB28_DATA_AFN0F_F11_DWN GB28_DATA_AFN0F_F11_UP;
#if(!__arm)
#pragma pack()
#endif

static BYTE RecFileHead(BYTE *pBuf,WORD *pdwOkSegNum);
static BYTE RecFileTail(BYTE *pBuf,WORD *pdwOkSegNum);
static BYTE RecFile(BYTE *pBuf,WORD *pdwOkSegNum);
static BOOL CompareFile(char *FileName,TFileInfo *pFI);

//afn0F下行报文移动当前指针
void MoveNextAfn0Fdwn( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
//afn0F上行报文移动当前指针
void MoveNextAfn0Fup( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
//处理AFN0F请求
void DealAfn0F( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_0F_H_

