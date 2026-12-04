/*===============================================
//
//有关文件的应用接口
//
===============================================*/
#ifndef _USERDOS_H_
#define _USERDOS_H_
void MakeSystemDir(void);
/*------------------------------------------------------------------------------------------*/
/*在文件的尾部追加文件数据项                                                                */
/*输入:filename 文件名称,buffer存放追加数据缓冲区指针,count追加的数据长度,control保留控制字 */
/*------------------------------------------------------------------------------------------*/
typedef struct _TFileAppend{
	char *iszName;					//输入项：文件名
	void *ipvBuf;					//输入项：缓冲区
	DWORD idwBufLen;				//输入项：缓冲区大小
}TFileAppend;

///////////////////////////////////////////////////////////////
//	函 数 名 : FileAppend
//	函数功能 : 文件追加
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD 错误代码
//	参数说明 : TFileAppend *pA,
//				DWORD dwMaxSize 文件的最大长度,防止文件过长
///////////////////////////////////////////////////////////////
DWORD FileAppend(TFileAppend *pA,DWORD dwMaxSize);

///////////////////////////////////////////////////////////////
//	函 数 名 : FileRename
//	函数功能 : 文件重命名
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD
//	参数说明 : char *szOldFileName,原文件名
//				char *szNewFileName  新文件名
///////////////////////////////////////////////////////////////
DWORD FileRename(char *szOldFileName,char *szNewFileName);

//读文件结构
typedef struct _TFileRead{
	char *iszName;					//输入项：文件名
	void *ipvBuf;					//输入项：缓冲区
	DWORD idwBufLen;				//输入项：缓冲区大小
	DWORD idwOffset;				//输入项：文件偏移量
	DWORD odwReadLen;				//输出项：实际读的长度
}TFileRead;

///////////////////////////////////////////////////////////////
//	函 数 名 : FileRead
//	函数功能 : 读文件
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD
//	参数说明 : TFileRead *pR
///////////////////////////////////////////////////////////////
DWORD FileRead(TFileRead *pR);

typedef struct _TFileWrite{
	char *iszName;					//输入项：文件名
	void *ipvBuf;					//输入项：缓冲区
	DWORD idwBufLen;				//输入项：缓冲区大小
	DWORD idwOffset;				//输入项：文件偏移量
}TFileWrite;
///////////////////////////////////////////////////////////////
//	函 数 名 : FileWrite
//	函数功能 : 写文件
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD
//	参数说明 : TFileWrite *pW
///////////////////////////////////////////////////////////////
DWORD FileWrite(TFileWrite *pW);

///////////////////////////////////////////////////////////////
//	函 数 名 : FileDelete
//	函数功能 : 文件删除
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD
//	参数说明 : char *szFileName
///////////////////////////////////////////////////////////////
DWORD FileDelete(char *szFileName);
BOOL GetFileFullName(char *szfileName,char *szFullName);
//读文件长度结构
typedef struct _TGetFileLen{
	char *iszName;					//输入项：文件名
	DWORD odwLen;					//输出项：长度
}TGetFileLen;
///////////////////////////////////////////////////////////////
//	函 数 名 : GetFileLen
//	函数功能 : 攻取文件长度
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : BOOL
//	参数说明 : TGetFileLen *pGFL
///////////////////////////////////////////////////////////////
BOOL  GetFileLen(TGetFileLen *pGFL);
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : FileUpDate
//	函数功能 : 更新文件内容
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2018年03月06日
//	返 回 值 : void
//	参数说明 : TFileAppend *pA
//////////////////////////////////////////////////////////////////////////
DWORD FileUpDate(TFileAppend *pA);
#endif
