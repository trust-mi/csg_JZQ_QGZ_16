///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0E.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN0E_H__
#define _CSG2015AFN0E_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif
typedef struct csgERD1{
	TCSG_DateTimeSmHDMY eTime;
	BYTE byCommType;
	BYTE byDICnt;
	BYTE byContent;
}PACK TCSG_ERD1;
typedef TCSG_DateTimeSmHDMY TCSG_ERD2;
typedef struct csgERD3{
	TCSG_DateTimeSmHDMY stTime;
	TCSG_DateTimeSmHDMY edTime;
	DWORD DD[4];
}PACK TCSG_ERD3;
typedef struct csgERD4{
	TCSG_DateTimeSmHDMY stTime;
	TCSG_DateTimeSmHDMY edTime;
}PACK TCSG_ERD4;
typedef struct csgERD5{
	TCSG_DateTimeSmHDMY stTime;
	TCSG_DateTimeSmHDMY edTime;
	DWORD YC[8];
}PACK TCSG_ERD5;
typedef struct csgERD6{
	TCSG_DateTimeSmHDMY eTime;
	BYTE byCtrlEType;
	DWORD DD[2];
}PACK TCSG_ERD6;
typedef struct csgERD7{
	TCSG_DateTimeSmHDMY eTime;
	BYTE byPw[16];
	BYTE byMAddr;
}PACK TCSG_ERD7;
typedef struct csgERD8{
	TCSG_DateTimeSmHDMY eTime;
	DWORD dwDI;
}PACK TCSG_ERD8;
typedef struct csgERD9{
	TCSG_DateTimeSmHDMY eTime;
	DWORD dwDD[2];
}PACK TCSG_ERD9;
#define ERD2NUMDeclare(FR,SEC)		typedef TCSG_ERD##SEC TCSG_E20100##FR


ERD2NUMDeclare(01,1);				//编程记录
ERD2NUMDeclare(02,2);
ERD2NUMDeclare(03,2);
ERD2NUMDeclare(04,3);
ERD2NUMDeclare(05,3);
ERD2NUMDeclare(06,3);
ERD2NUMDeclare(07,3);
ERD2NUMDeclare(08,3);
ERD2NUMDeclare(09,3);
ERD2NUMDeclare(0A,4);
ERD2NUMDeclare(0B,3);
ERD2NUMDeclare(0C,3);
ERD2NUMDeclare(0D,3);
ERD2NUMDeclare(0E,6);
ERD2NUMDeclare(0F,3);
ERD2NUMDeclare(10,9);
ERD2NUMDeclare(11,3);
ERD2NUMDeclare(12,3);
ERD2NUMDeclare(13,7);
ERD2NUMDeclare(14,8);
ERD2NUMDeclare(15,3);
#if (MOS_MSVC)
#pragma pack()

#endif
void DealAfn0E(TCSG_FULL_FRAME_AFN_BASE	*pAfnBase);
DWORD GetAfn0EDISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MoveNextAfn0EUp( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
#endif
