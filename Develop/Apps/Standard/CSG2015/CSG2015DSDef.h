///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015DSDef.h
//	文件功能 :定义南网规约条文组成结构
//	作    者 :YBJ
//	创建时间 :2015.1.13
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSG代表南方电网(China Southern Grid );
//			  DS(Data Structure)数据结构。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015DSDef_H
#define _CSG2015DSDef_H
//普通DI指针声明宏
#define DIpDeclare(x)		TCSG_##x	*pDI##x	
//事件数据指针声明宏
#define EventpDeclare(x)	\
  TCSG_ERD##x *pEventERD##x	
//告警数据指针声明宏
#define AlmpDeclare(x)		\
  TCSG_ARD##x *pAlmARD##x
typedef union _pDI{
//04 0A
	TCSG_E0000100 *pDIE0000100;
	TCSG_E0000101 *pDIE0000101;
	TCSG_E0000102 *pDIE0000102;
	TCSG_E0000103 *pDIE0000103;
	TCSG_E0000104 *pDIE0000104;
	TCSG_E0000105 *pDIE0000105;
	TCSG_E0000106 *pDIE0000106;

	TCSG_E0000120 *pDIE0000120;
	TCSG_E0000121 *pDIE0000121;
	TCSG_E0000122 *pDIE0000122;
	TCSG_E0000123 *pDIE0000123;
	TCSG_E0000124 *pDIE0000124;
	TCSG_E0000125 *pDIE0000125;
	TCSG_E0000126 *pDIE0000126;
	TCSG_E0000127 *pDIE0000127;
	DIpDeclare(E0000130);
	DIpDeclare(E0000131);
	DIpDeclare(E0000134);
	DIpDeclare(E0000200);
	DIpDeclare(E0000B01);
	DIpDeclare(E0000B04);
	TCSG_CommTaskPara *pCommTaskPara;
	TCSG_RelayTaskPara *pRelayTaskPara;
	DIpDeclare(E0000500);
	DIpDeclare(E0000600);
	DIpDeclare(E0000700);
	DIpDeclare(E0000800);
	DIpDeclare(E0000501);
	DIpDeclare(E0000601);
	DIpDeclare(E0000701);
	DIpDeclare(E0000801);
	DIpDeclare(E00005FE);
	DIpDeclare(E00006FE);
	DIpDeclare(E00007FE);
	DIpDeclare(E00008FE);
	DIpDeclare(E0000900);
	DIpDeclare(E0000A01);
	DIpDeclare(E0000A20);
	DIpDeclare(E0000A21);
	DIpDeclare(E0000A22);
	DIpDeclare(E0000A23);
	DIpDeclare(E0000A24);
	DIpDeclare(E0000A25);
	DIpDeclare(E0000A26);
	DIpDeclare(E0001210);
	DIpDeclare(E080020F);

	DIpDeclare(XLFL);
	TCSG_DateTimeMDHm			*pTMDHm;
	TCSG_DateTimeYMDHm			*pTYMDHm;
	TCSG_DateTimeYMDHmS			*pTYMDHmS;
	TCSG_CurTimeHmS				*pTHmS;
	TCSG_DateTimeYMDW			*pTYMDW;
	TCSG_DateTimeYYMDHM			*pTYYMDHM;
	TCSG_DateTimeSmHDMY			*pTSmHDMY;
//0C
	DIpDeclare(E1800009);
	DIpDeclare(E1800018);
	DIpDeclare(E1009D00);
	DIpDeclare(03010000);
	DIpDeclare(E1004030);
	DIpDeclare(E1000033);
	DIpDeclare(E100001B);
	DIpDeclare(E100001C);
	DIpDeclare(E100401B);
	DIpDeclare(E100401C);
//0D
	DIpDeclare(E1008021);
	DIpDeclare(E1008020);
	DIpDeclare(E1008043);
	DIpDeclare(E1008100);
	DIpDeclare(E100C020);
	DIpDeclare(E100C021);
	DIpDeclare(E100C043);
	DIpDeclare(E100C100);
	DIpDeclare(E100A000);
	DIpDeclare(E100A00C);
	DIpDeclare(E100A101);
	DIpDeclare(E100A112);
//0E
	EventpDeclare(1);
	EventpDeclare(2);
	EventpDeclare(3);
	EventpDeclare(4);
	EventpDeclare(5);
	EventpDeclare(6);
	EventpDeclare(7);
	EventpDeclare(8);
	EventpDeclare(9);
//0F
	DIpDeclare(E3010001);			//FD1
	DIpDeclare(E3010002);			//FD2
	DIpDeclare(E3010003);			//FD3
//10
	DIpDeclare(E3020001dwn);
	DIpDeclare(E3020001up);
//13
	AlmpDeclare(1);
	AlmpDeclare(2);
	AlmpDeclare(3);
	AlmpDeclare(4);
	AlmpDeclare(5);
	AlmpDeclare(6);
	AlmpDeclare(7);
	AlmpDeclare(8);
	AlmpDeclare(9);
	AlmpDeclare(10);
	AlmpDeclare(11);
	AlmpDeclare(12);
	AlmpDeclare(13);
	AlmpDeclare(14);
	AlmpDeclare(15);
	AlmpDeclare(16);
	AlmpDeclare(17);
	AlmpDeclare(18);
	AlmpDeclare(19);
	AlmpDeclare(20);
	AlmpDeclare(21);
	AlmpDeclare(22); 
#if(MD_LPK101)
	AlmpDeclare(23);
#endif
	AlmpDeclare(99);
}TCSG_POINT;
//数据转换宏
#define DATA_PTR_TRANS(x,shBase)		\
		do{afnPoint.pDI##x = (TCSG_##x * )Data(&(shBase));}while(0)
#define AFN_Declare3B(DI)				\
		{(DI),sizeof(T3Bytes)} 
#define AFN_DeclareBY(DI)				\
		{(DI),sizeof(BYTE)}
#define AFN_DeclareDW(DI)				\
		{(DI),sizeof(DWORD)}
#define AFN_DeclareW(DI)				\
		{(DI),sizeof(WORD)}

#undef    CSG_WORK								//关闭它就可测试数据项

#undef    CSG_AFN12_TIMESTAMP					//如果定义这个宏那么任务上报的时间戳是5个字节，否则和0D的一样是6个字节
#endif /*_CSG2015DSDef_H*/
