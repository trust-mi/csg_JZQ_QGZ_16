///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0F.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN0F_H__
#define _CSG2015AFN0F_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif
typedef struct _TCSG_E3010001{
	WORD	wFileProperties;			//文件性质
	WORD	wFileSegSum;				//文件总段数
	DWORD	dwFileSize;					//文件大小
	char	szFileName[32];				//文件名
	WORD	wCrc16;						//文件总校验
}PACK TCSG_E3010001;

typedef struct _TCSG_E3010002{
	WORD   wFileSegNum;					//文件段号
	WORD   wFileSegSize;				//文件段长度
	BYTE   byFileCon;					//文件内容
	//缺个段校验
}PACK TCSG_E3010002;

typedef struct _TCSG_E3010003{
	TCSG_E3010001 FD1;
	WORD	wFileStartSegNo;
	WORD	wFileEndSegNo;
}PACK TCSG_E3010003;

typedef struct _TUpDataFileInfo{
	TCSG_E3010001 FileInfo;
	BYTE RxOkFlag[2048/8];				//每包最小256字节,可升级的文件最大长度为512KB
	WORD wSegLen;						//分段长度
}PACK TUpDataFileInfo;
#if (MOS_MSVC)
#pragma pack()
#endif

#define MAX_UPDATE_FILELEN (2*1024*1024)
void MoveNextAfn0Fup( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MoveNextAfn0Fdwn( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void DealAfn0F(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn);
#endif
