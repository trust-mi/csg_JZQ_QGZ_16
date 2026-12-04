#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0C.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
/*	历史记录 :
zd  2015年9月30日 增加本日失压、失流、断相数据招测；增加本日及冻结复位次数的招测；增加终端信号强度的招测
YBJ 2015年9月30日 增加终端状态字的招测
zd  2015年9月30日 增加测量点总数，普通用户、多功能表、重点用户，终端抄表状态信息，本地模块信息的数据招测
*/
#endif///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
extern BOOL pGetRouterInfo_CSG(TRouterInfo_CSG *pRouInfo);
extern BOOL bDirectReadData(WORD wMPNo,DWORD dwDI,BYTE *pDataBuf);
static BOOL bDirectGetData(WORD wMPNo,DWORD dwDI,HPARA pBuf);
extern BOOL mpReadMetDiffInfo(WORD wMPNo,DWORD *dwValue);
extern void mpWriteMetDiffInfo(WORD wMPNo,DWORD dwNo,DWORD dwSec,BYTE byFlag);
#define AFN_DeclareXLFL(start)			\
	{(start)+0x0,sizeof(TCSG_XLFL)},	\
	{(start)+0x100,sizeof(TCSG_XLFL)},	\
	{(start)+0x200,sizeof(TCSG_XLFL)},	\
	{(start)+0x300,sizeof(TCSG_XLFL)},	\
	{(start)+0x400,sizeof(TCSG_XLFL)},	\
	{(start)+0xff00,DI_SETS(0,0x100,5)}
#define AFN_DeclareTDW(start)			\
	{(start)+0x0,sizeof(DWORD)},		\
	{(start)+0x100,sizeof(DWORD)},		\
	{(start)+0x200,sizeof(DWORD)},		\
	{(start)+0x300,sizeof(DWORD)},		\
	{(start)+0x400,sizeof(DWORD)},		\
	{(start)+0xff00,DI_SETS(0,0x100,5)}
#define AFN_DeclareTW(start)			\
	AFN_DeclareW(start),				\
	AFN_DeclareW(start+1),				\
	AFN_DeclareW(start+2),				\
	AFN_DeclareW(start+3),				\
	AFN_DeclareW(start+4),				\
	AFN_DeclareW(start+5),				\
	AFN_DeclareW(start+6),				\
	AFN_DeclareW(start+7),				\
	AFN_DeclareW(start+8),				\
	AFN_DeclareW(start+9),				\
	AFN_DeclareW(start+0xA),			\
	AFN_DeclareW(start+0xB),			\
	AFN_DeclareW(start+0xC),			\
	AFN_DeclareW(start+0xD),			\
	AFN_DeclareW(start+0xE),			\
	AFN_DeclareW(start+0xF),			\
	AFN_DeclareW(start+0x10),			\
	AFN_DeclareW(start+0x11),			\
	AFN_DeclareW(start+0x12),			\
	AFN_DeclareW(start+0x13),			\
	AFN_DeclareW(start+0x14),			\
	AFN_DeclareW(start+0x15),			\
	{(start)+0xff,DI_SETS(0,0x1,0x16)}
#define AFN_DeclareTW_XB(start)			\
	AFN_DeclareW(start),				\
	AFN_DeclareW(start+2),				\
	AFN_DeclareW(start+3),				\
	AFN_DeclareW(start+4),				\
	AFN_DeclareW(start+5),				\
	AFN_DeclareW(start+6),				\
	AFN_DeclareW(start+7),				\
	AFN_DeclareW(start+8),				\
	AFN_DeclareW(start+9),				\
	AFN_DeclareW(start+0xA),			\
	AFN_DeclareW(start+0xB),			\
	AFN_DeclareW(start+0xC),			\
	AFN_DeclareW(start+0xD),			\
	AFN_DeclareW(start+0xE),			\
	AFN_DeclareW(start+0xF),			\
	AFN_DeclareW(start+0x10),			\
	AFN_DeclareW(start+0x11),			\
	AFN_DeclareW(start+0x12),			\
	AFN_DeclareW(start+0x13),			\
	AFN_DeclareW(start+0x14),			\
	AFN_DeclareW(start+0x15),			\
	{(start)+0xff,DI_SETS(0,0x1,21)}
const TDI2Size afn0CDI2Size[] = {
//附录C1-C2
	{0xE1800001,sizeof(TCSG_E1800001)},
	{0xE1800002,sizeof(TCSG_E1800002)},
	{0xE1800003,sizeof(TCSG_E1800003)},
	{0xE1800004,sizeof(TCSG_E1800004)},
	{0xE1800005,sizeof(TCSG_E1800005)},
	{0xE1800006,sizeof(TCSG_E1800006)},
	{0xE1800007,sizeof(TCSG_E1800007)},
	{0xE1800008,sizeof(TCSG_E1800008)},
	{0xE1800009,sizeof(TCSG_E1800009)},
	{0xE1800010,sizeof(TCSG_E1800010)},
	{0xE1800011,sizeof(TCSG_E1800011)},
	{0xE1800012,sizeof(TCSG_E1800012)},
	{0xE1800013,sizeof(TCSG_E1800013)},
	{0xE1800014,sizeof(TCSG_E1800014)},
	{0xE1800015,sizeof(TCSG_E1800015)},
	{0xE1800016,sizeof(TCSG_E1800016)},
	{0xE1800017,sizeof(TCSG_E1800017)},
	{0xE1800018,sizeof(TCSG_E1800018)},
	{0xE1800020,sizeof(TCSG_E1800020)},
	AFN_DeclareTDW(0x00000000),
	AFN_DeclareTDW(0x00010000),
	AFN_DeclareTDW(0x00020000),
	AFN_DeclareTDW(0x00030000),
	AFN_DeclareTDW(0x00040000),
	AFN_DeclareTDW(0x00050000),
	AFN_DeclareTDW(0x00060000),
	AFN_DeclareTDW(0x00070000),
	AFN_DeclareTDW(0x00080000),
	AFN_DeclareTDW(0x00090000),
	AFN_DeclareTDW(0x000A0000),
	AFN_DeclareDW(0x00800000),
	AFN_DeclareDW(0x00810000),
	AFN_DeclareDW(0x00820000),
	AFN_DeclareDW(0x00830000),
	AFN_DeclareDW(0x00840000),
	AFN_DeclareDW(0x00850000),
	AFN_DeclareDW(0x00860000),
	AFN_DeclareDW(0x00800000),
	AFN_DeclareDW(0x00810000),
	AFN_DeclareDW(0x00820000),
	AFN_DeclareDW(0x00830000),
	AFN_DeclareDW(0x00840000),
	AFN_DeclareDW(0x00850000),
	AFN_DeclareDW(0x00860000),
	AFN_DeclareDW(0x00150000),
	AFN_DeclareDW(0x00160000),
	AFN_DeclareDW(0x00170000),
	AFN_DeclareDW(0x00180000),
	AFN_DeclareDW(0x00190000),
	AFN_DeclareDW(0x001A0000),
	AFN_DeclareDW(0x001B0000),
	AFN_DeclareDW(0x001C0000),
	AFN_DeclareDW(0x001D0000),
	AFN_DeclareDW(0x001E0000),
	AFN_DeclareDW(0x00940000),
	AFN_DeclareDW(0x00950000),
	AFN_DeclareDW(0x00960000),
	AFN_DeclareDW(0x00970000),
	AFN_DeclareDW(0x00980000),
	AFN_DeclareDW(0x00990000),
	AFN_DeclareDW(0x009A0000),
	AFN_DeclareDW(0x00290000),
	AFN_DeclareDW(0x002A0000),
	AFN_DeclareDW(0x002B0000),
	AFN_DeclareDW(0x002C0000),
	AFN_DeclareDW(0x002D0000),
	AFN_DeclareDW(0x002E0000),
	AFN_DeclareDW(0x002F0000),
	AFN_DeclareDW(0x00300000),
	AFN_DeclareDW(0x00310000),
	AFN_DeclareDW(0x00320000),
	AFN_DeclareDW(0x00A80000),
	AFN_DeclareDW(0x00A90000),
	AFN_DeclareDW(0x00AA0000),
	AFN_DeclareDW(0x00AB0000),
	AFN_DeclareDW(0x00AC0000),
	AFN_DeclareDW(0x00AD0000),
	AFN_DeclareDW(0x00AE0000),
	AFN_DeclareDW(0x003D0000),
	AFN_DeclareDW(0x003E0000),
	AFN_DeclareDW(0x003F0000),
	AFN_DeclareDW(0x00400000),
	AFN_DeclareDW(0x00410000),
	AFN_DeclareDW(0x00420000),
	AFN_DeclareDW(0x00430000),
	AFN_DeclareDW(0x00440000),
	AFN_DeclareDW(0x00450000),
	AFN_DeclareDW(0x00460000),
	AFN_DeclareDW(0x00BC0000),
	AFN_DeclareDW(0x00BD0000),
	AFN_DeclareDW(0x00BE0000),
	AFN_DeclareDW(0x00C00000),
	AFN_DeclareDW(0x00C10000),
	AFN_DeclareDW(0x00C20000),
	AFN_DeclareDW(0x00C30000),

	AFN_DeclareXLFL(0x01010000),
	AFN_DeclareXLFL(0x01020000),
	AFN_DeclareXLFL(0x01030000),
	AFN_DeclareXLFL(0x01040000),

	AFN_DeclareW(0x02010100),
	AFN_DeclareW(0x02010200),
	AFN_DeclareW(0x02010300),
	AFN_DeclareW(0x02010400),
	AFN_DeclareW(0x02010500),
	AFN_DeclareW(0x02010600),
	AFN_DeclareW(0x02010700),
	AFN_DeclareW(0x02010800),
	AFN_DeclareW(0x02010900),
	{0x0201ff00,DI_SETS(0,0x100,9)},

	AFN_Declare3B(0x02020100),
	AFN_Declare3B(0x02020200),
	AFN_Declare3B(0x02020300),
	AFN_Declare3B(0x02020400),
	AFN_Declare3B(0x02020500),
	AFN_Declare3B(0x02020600),
	{0x0202ff00,DI_SETS(0,0x100,6)},

	
	AFN_Declare3B(0x02030000),
	AFN_Declare3B(0x02030100),
	AFN_Declare3B(0x02030200),
	AFN_Declare3B(0x02030300),
	{0x0203ff00,DI_SETS(0,0x100,4)},
	AFN_Declare3B(0x02040000),
	AFN_Declare3B(0x02040100),
	AFN_Declare3B(0x02040200),
	AFN_Declare3B(0x02040300),
	{0x0204ff00,DI_SETS(0,0x100,4)},
	AFN_Declare3B(0x02050000),
	AFN_Declare3B(0x02050100),
	AFN_Declare3B(0x02050200),
	AFN_Declare3B(0x02050300),
	{0x0205ff00,DI_SETS(0,0x100,4)},
	AFN_DeclareW(0x02060000),
	AFN_DeclareW(0x02060100),
	AFN_DeclareW(0x02060200),
	AFN_DeclareW(0x02060300),
	{0x0206ff00,DI_SETS(0,0x100,4)},

	AFN_DeclareW(0x02070100),
	AFN_DeclareW(0x02070200),
	AFN_DeclareW(0x02070300),
	AFN_DeclareW(0x02070400),
	AFN_DeclareW(0x02070500),
	AFN_DeclareW(0x02070600),
	{0x0207ff00,DI_SETS(0,0x100,6)},
	AFN_DeclareW(0x02080100),
	AFN_DeclareW(0x02080200),
	AFN_DeclareW(0x02080300),
	{0x0208ff00,DI_SETS(0,0x100,3)},
	
	AFN_DeclareW(0x02090100),
	AFN_DeclareW(0x02090200),
	AFN_DeclareW(0x02090300),
	{0x0209ff00,DI_SETS(0,0x100,3)},
	AFN_Declare3B(0x02800001),
	AFN_DeclareW(0x02800002),
	AFN_Declare3B(0x02800003),
	AFN_Declare3B(0x02800004),
	AFN_Declare3B(0x02800005),
	AFN_Declare3B(0x02800006),
	AFN_DeclareW(0x02800007),
	AFN_DeclareW(0x02800008),
	AFN_DeclareW(0x02800009),
	AFN_DeclareDW(0x0280000A),

	AFN_DeclareW(0x02800101),
	AFN_DeclareW(0x02800102),
	AFN_DeclareW(0x02800103),
	AFN_DeclareW(0x02800104),
	AFN_DeclareW(0x02800105),
	AFN_DeclareW(0x02800106),
	AFN_Declare3B(0x02800107),
	AFN_Declare3B(0x02800108),
	AFN_Declare3B(0x02800109),
	AFN_DeclareW(0x0280010A),
	AFN_Declare3B(0x0280010B),
	AFN_Declare3B(0x0280010C),
	AFN_Declare3B(0x0280010D),
	AFN_DeclareW(0x0280010E),
	{0x028001ff,DI_SETS(0,0x01,14)},
	AFN_DeclareDW(0xE1000001),
	AFN_DeclareDW(0xE1000002),
	AFN_Declare3B(0xE1000003),
	AFN_Declare3B(0xE1000004),
	AFN_DeclareTW_XB(0x020A0100),
	AFN_DeclareTW_XB(0x020A0200),
	AFN_DeclareTW_XB(0x020A0300),
	AFN_DeclareTW_XB(0x020B0100),
	AFN_DeclareTW_XB(0x020B0200),
	AFN_DeclareTW_XB(0x020B0300),
	{0x04000101,sizeof(TCSG_DateTimeYMDW)},
	{0x04000102,sizeof(TCSG_CurTimeHmS)},
	{0x03010000,sizeof(TCSG_03010000)},
	{0x030B0000,sizeof(TCSG_03010000)},
	{0x030E0000,sizeof(TCSG_03010000)},
	AFN_Declare3B(0x03300000),
	AFN_Declare3B(0x03300100),
	AFN_Declare3B(0x03300200),
	AFN_DeclareDW(0xE1000008),
	{0xE1000010,sizeof(TCSG_E1000010)},
	{0xE1000011,sizeof(TCSG_E1000010)},
	{0xE1000012,sizeof(TCSG_E1000010)},
	{0xE1000013,sizeof(TCSG_E1000010)},
	{0xE1000014,sizeof(TCSG_E1000014)},
	{0xE1000015,sizeof(TCSG_E1000014)},
	{0xE1000016,sizeof(TCSG_E1000014)},
	{0xE1000017,sizeof(TCSG_E1000014)},
	{0xE1000018,sizeof(TCSG_E1000018)},
	{0xE1000019,sizeof(TCSG_E1000018)},
	{0xE100001A,sizeof(TCSG_E100001A)},
	{0xE100001B,sizeof(TCSG_E100001B)},
	{0xE100001C,sizeof(TCSG_E100001B)},
	AFN_Declare3B(0xE1000020),
	AFN_Declare3B(0xE1000021),
	{0xE1000030,sizeof(TCSG_E1000030)},
	{0xE1000031,sizeof(TCSG_E1000031)},
	{0xE1000032,sizeof(TCSG_E1000032)},
	AFN_Declare3B(0xE1000040),
	AFN_Declare3B(0xE1000041),
	AFN_Declare3B(0xE1000042),
	AFN_Declare3B(0xE1000043),
	AFN_Declare3B(0xE1000044),
	AFN_Declare3B(0xE1000045),
	AFN_DeclareW(0xE1000101),
	AFN_DeclareW(0xE1000102),
	AFN_DeclareW(0xE1000103),
	AFN_DeclareBY(0xE1000104),
	AFN_DeclareW(0xE1000105),
	AFN_DeclareW(0xE1000106),
	AFN_DeclareW(0xE1000107),
	AFN_DeclareW(0xE1000108),
	AFN_DeclareW(0xE1000109),
	AFN_DeclareW(0xE100010A),
	AFN_DeclareW(0xE100010B),
	AFN_DeclareW(0xE100010C),
	AFN_DeclareW(0xE100010D),
	AFN_DeclareBY(0xE100010E),
	AFN_DeclareBY(0xE100010F),
	AFN_DeclareW(0xE1000110),
	AFN_DeclareW(0xE1000111),
	AFN_DeclareW(0xE1000112),
	AFN_DeclareW(0xE1000113),
	AFN_DeclareW(0xE1000114),
	{0xE10001ff,DI_SETS(0,0x01,0x14)},
	AFN_DeclareW(0xE1000201),
	AFN_DeclareW(0xE1000202),
	AFN_DeclareW(0xE1000203),
	AFN_DeclareBY(0xE1000204),
	AFN_DeclareW(0xE1000205),
	AFN_DeclareW(0xE1000206),
	AFN_DeclareW(0xE1000207),
	AFN_DeclareW(0xE1000208),
	AFN_DeclareW(0xE1000209),
	AFN_DeclareW(0xE100020A),
	AFN_DeclareW(0xE100020B),
	AFN_DeclareW(0xE100020C),
	AFN_DeclareBY(0xE100020D),
	AFN_DeclareBY(0xE100020E),
	AFN_DeclareW(0xE100020F),
	AFN_DeclareW(0xE1000210),
	AFN_DeclareW(0xE1000211),
	AFN_DeclareW(0xE1000212),
	AFN_DeclareW(0xE1000213),
	AFN_DeclareW(0xE1000214),
	{0xE10002ff,DI_SETS(0,0x01,0x14)},
	AFN_DeclareW(0xE1000301),
	AFN_DeclareW(0xE1000302),
	AFN_DeclareW(0xE1000303),
	AFN_DeclareBY(0xE1000304),
	AFN_DeclareW(0xE1000305),
	AFN_DeclareW(0xE1000306),
	AFN_DeclareW(0xE1000307),
	AFN_DeclareW(0xE1000308),
	AFN_DeclareW(0xE1000309),
	AFN_DeclareW(0xE100030A),
	AFN_DeclareW(0xE100030B),
	AFN_DeclareW(0xE100030C),
	AFN_DeclareBY(0xE100030D),
	AFN_DeclareBY(0xE100030E),
	AFN_DeclareW(0xE100030F),
	AFN_DeclareW(0xE1000310),
	AFN_DeclareW(0xE1000311),
	AFN_DeclareW(0xE1000312),
	AFN_DeclareW(0xE1000313),
	AFN_DeclareW(0xE1000314),
	{0xE10003ff,DI_SETS(0,0x01,0x14)},
	{0x03100000,sizeof(TCSG_03100000)},
	{0x03100100,sizeof(TCSG_03100000)},
	{0x03100200,sizeof(TCSG_03100000)},
	{0x03100300,sizeof(TCSG_03100000)},
	{0xE1004014,sizeof(TCSG_E1004014)},
	{0xE1004015,sizeof(TCSG_E1004014)},
	{0xE1004016,sizeof(TCSG_E1004014)},
	{0xE1004017,sizeof(TCSG_E1004014)},
	{0xE1004018,sizeof(TCSG_E1004018)},
	{0xE1004019,sizeof(TCSG_E1004018)},
	{0xE100401A,sizeof(TCSG_E100401A)},
	{0xE100401B,sizeof(TCSG_E100401B)},
	{0xE100401C,sizeof(TCSG_E100401B)},
	AFN_Declare3B(0xE1004020),
	AFN_Declare3B(0xE1004021),
	{0xE1004031,sizeof(TCSG_E1004031)},
	{0xE1004032,sizeof(TCSG_E1004032)},

	{0xE1000033,sizeof(TCSG_E1000033)},
	{0xE1000034,sizeof(TCSG_E1000033)},
	{0xE1000035,sizeof(TCSG_E1000033)},
	{0xE1000036,sizeof(TCSG_E1000033)},

	{0xE1004030,sizeof(TCSG_E1000030)},
	{0xE1004031,sizeof(TCSG_E1000031)},
	{0xE1004032,sizeof(TCSG_E1000032)},
	{0xE1004033,sizeof(TCSG_E1004033)},
	{0xE1004034,sizeof(TCSG_E1004033)},
	{0xE1004035,sizeof(TCSG_E1004033)},
	{0xE1004036,sizeof(TCSG_E1004033)},
	{0xE1009D00,sizeof(TCSG_E1009D00)},
	{UNLIGAL_DI,0}
};

const TDI2Size afnComDI2Size[] = {
//附录C 5
	AFN_DeclareW(0x04000501),
	AFN_DeclareW(0x04000502),
	AFN_DeclareW(0x04000503),
	AFN_DeclareW(0x04000504),
	AFN_DeclareW(0x04000505),
	AFN_DeclareW(0x04000506),
	AFN_DeclareW(0x04000507),
	{0x040005ff,DI_SETS(0,0x01,7)},
	{UNLIGAL_DI,0}
};

typedef struct _TCSGDI_645DI{
	DWORD	dwCSGDI;
	WORD	w97DI;
	BYTE	byMutiData;						//只有多功能表支持的数据项
	DWORD	dw07DI;
}TCSGDI_645DI;

const TCSGDI_645DI CSGDI_645DI[] = {
	{0x0000FF00,   NULLP,	1, 0x0000FF00},	//组合有功
	{0x0001FF00,   0x901F , 0, 0x0001FF00},	//正向有功
	{0x0003FF00,   0x911F , 1, 0x0003FF00},	//正向无功	
	{0x0002FF00,   0x902F , 0, 0x0002FF00},	//反向有功		
	{0x0004FF00,   0x912F , 1, 0x0004FF00},	//反向无功	
	{0x0005FF00,   0x913F , 1, 0x0005FF00},	//1无功	
	{0x0006FF00,   0x915F , 1, 0x0006FF00},	//2无功
	{0x0007FF00,   0x916F , 1, 0x0007FF00},	//3无功
	{0x0008FF00,   0x914F , 1, 0x0008FF00},	//4无功
	{0x0101FF00,   0xA01F , 1, 0x0101FF00},	//当月正向有功最大需量及发生时间
	{0x0102FF00,   0xA02F , 1, 0x0102FF00},	//当月反向有功最大需量及发生时间	
	{0x0203ff00,   0xB630 , 0, 0x0203ff00},	//有功功率	
	{0x0204ff00,   0xB640 , 0, 0x0204ff00},	//无功功率	
	{0x0206ff00,   0xB650 , 0, 0x0206ff00},	//功率因数	
	{0x0201ff00,   0xB611 , 0, 0x0201ff00},	//电压	
	{0x0202ff00,   0xB621 , 0, 0x0202ff00},	//电流	
	{0x0207FF00,   NULLP,	0, 0x0207FF00},	//电压、电流相位角

	{0x04000101,   0xc010,	0, 0x04000101},	//日期
	{0x04000102,   0xc011,	0, 0x04000102},	//时间

	{0x03300000,   0xB220,	0, 0x03300000},	//编程总次数
	{0xE1000008,   NULLP,	0, 0x00900200},	//剩余金额
	{0x040005FF,   NULLP,   0, 0x040005FF},	//运行状态字

	{0x03010000,	NULLP,	1, 0x10010001},	//失压次数及累计时间 0x10020001,0x10030001 0x10020002,0x10030003
	{0x030B0000,    NULLP,	1, 0x18010001},	//失流次数及累计时间
	{0x030E0000,	NULLP,	1, 0x1B010001},	//潮流反向次数及累计时间
	{0x02800002,	NULLP,	1, 0x02800002},	//电网频率
	{0x02800001,	NULLP,	1, 0x02800001}	//零序电流
};

static DWORD CSGDI2645DI(DWORD dwDI,BOOL b64507,BOOL bMutiMeter)
{
BYTE byNo;

	if((HHBYTE(dwDI) < 3)&&(HIWORD(dwDI) != 0x0280))
		dwDI	|= 0xFF00;
	else if((dwDI&0xFFFFFF00) == 0x04000500)
		dwDI	|= 0xFF;
    for(byNo=0;byNo<ArraySize(CSGDI_645DI);byNo++)
	{
		if(dwDI == CSGDI_645DI[byNo].dwCSGDI)
		{
			if(b64507)
			{
				if(!bMutiMeter)
				{//单相表只抄读部分数据项
					if(CSGDI_645DI[byNo].byMutiData)
						return 0;
				}
				return CSGDI_645DI[byNo].dw07DI;
			}	
			else
				return CSGDI_645DI[byNo].w97DI;
		}
	}
	return 0;
}

static BOOL IsZBPubDev(WORD wMPNo)
{//是否为公变载波
TMP *pMP;
WORD wNo;

	wNo = MP2PubDev(wMPNo);
	if(wNo >= MAX_MULTIMETER_NUM)
		return FALSE;
	pMP = pGetMP(wMPNo);
	if(pMP->Cfg.Met.byPortNo == PORT_ZB)
		return TRUE;
	return FALSE;
}

static BYTE Make64597RFrame(WORD wMPNo,WORD wCode,BYTE *pBuf)
{//组64597帧
TMP *pMP=pGetMP(wMPNo);
T645FmTx *pTxFm=(T645FmTx *)pBuf;
BYTE *pBuf2=(BYTE *)(pTxFm+1);
DWORD dwAddr=pMP->Cfg.Met.dwAddr;
WORD wExAddr=pMP->Cfg.Met.wAddrEx;
BYTE byHDI,byLDI;

	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	pTxFm->dwAddr	= DWX86(dwAddr);
	pTxFm->wAddrEx	= WX86(wExAddr);	
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x01;
	pTxFm->byDataLen= 0x02;
	byHDI           = HIBYTE(wCode) + 0x33;
	byLDI           = LOBYTE(wCode) + 0x33;
	pTxFm->wDI		= WX86(MW(byHDI,byLDI));

	pBuf2[0]		= CheckSum(&pTxFm->byS68,12);	 
	pBuf2[1]		= 0x16;
	return 0x12;
}

static BYTE Make64507RFrame(WORD wMPNo,DWORD dwCode,BYTE *pBuf2)
{//组64507帧
TMP *pMP=pGetMP(wMPNo);
T645FmTx *pTxFm=(T645FmTx *)pBuf2;
BYTE *pBuf=(BYTE *)(&pTxFm->byDataLen);
DWORD dwAddr=pMP->Cfg.Met.dwAddr;
WORD wExAddr=pMP->Cfg.Met.wAddrEx;
	
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	pTxFm->dwAddr	= DWX86(dwAddr);
	pTxFm->wAddrEx	= WX86(wExAddr);
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x11;
	pTxFm->byDataLen= 0x04;
	pBuf++;
	pBuf[0]          = LLBYTE(dwCode) + 0x33;
	pBuf[1]          = LHBYTE(dwCode) + 0x33;
	pBuf[2]          = HLBYTE(dwCode) + 0x33;
	pBuf[3]          = HHBYTE(dwCode) + 0x33;
	pBuf[4]			= CheckSum(&pTxFm->byS68,14);	 
	pBuf[5]			= 0x16;
	return 0x14;
}

static BOOL FineOk645Frame(BYTE *pBuf2,BYTE byRxLen,BOOL b645_07,DWORD *pdwDI,DWORD *pdwOffset)
{	
T645FmRx *pRxFm;
BYTE *pBuf;
DWORD dwFmLen,dwRc;
BYTE byFmLen;

	if(byRxLen<MIN_RX645FM_SIZE)
		return FALSE;
	dwRc	= SearchHead2(pBuf2,byRxLen,0,0x68,7,0x68);
	byFmLen	= (BYTE)(byRxLen-dwRc);
	pRxFm	= (T645FmRx *)&pBuf2[dwRc];
	//检验帧长度是否合格
	dwFmLen = pRxFm->byDataLen + LEN_645FM_HEAD + LEN_645FM_TAIL;
	if(dwFmLen>byFmLen)
		return FALSE;
	pBuf	= &pRxFm->byDataLen;
	pBuf++;
	//检验结束字符是否存在
	if(pBuf[pRxFm->byDataLen+1] != 0x16 )
		return FALSE;
	//判断传送方向
	if((pRxFm->byCtrl&0x80)==0)
		return FALSE;
	//检验校验是否合格
	if(pBuf[pRxFm->byDataLen] != CheckSum(&pBuf2[dwRc],pRxFm->byDataLen + LEN_645FM_HEAD))
		return FALSE;
	if(pRxFm->byCtrl&0x40)
		return FALSE;
	*pdwDI	= 0;
	if(b645_07)
	{
		*pdwDI	= MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	}
	else
		*pdwDI	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	*pdwOffset	= dwRc;
	return TRUE;
}

static void Rx_Time(WORD wMPNo,BYTE *pData,BOOL b645_07)
{
TCSG2015 *p=(TCSG2015*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
DWORD dwTmp;

	pBuf	+= 3;
	if(b645_07)
		pBuf	+= 2;
	p->Time.Hour= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	p->Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	p->Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	if(!TimeIsValid(&p->Time))
		return;
	dwTmp	= Time2Sec(&p->Time);
	mpWriteOther(wMPNo,6,dwTmp);
}

static void Rx_Date(WORD wMPNo,BYTE *pData,BOOL b645_07)
{//日期
TCSG2015 *p=(TCSG2015*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);

	pBuf	+= 3;
	if(b645_07)
		pBuf	+= 2;
	p->Time.wYear	= 2000+Bcd2Bin((BYTE)(pBuf[3]-0x33));
	p->Time.Mon		= Bcd2Bin((BYTE)(pBuf[2]-0x33));
	p->Time.Day		= Bcd2Bin((BYTE)(pBuf[1]-0x33));
}

static void Rx_MetStatus2(WORD wMPNo,BYTE *pData)
{//07规约测量点状态字
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
BYTE byNo;
WORD wTmp;

	pBuf	+= 5;
	for(byNo=0;byNo<7;byNo++)
	{
		wTmp	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		mpWriteOther(wMPNo,10+byNo,wTmp);
		pBuf += 2;
	}
}

static void Rx_DD(WORD wMPNo,BYTE *pData,BOOL b645_07,WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
DWORD dwDD;
BYTE byNo,byDataNum;

	pBuf	+= 3;
	if(b645_07)
	{
		byDataNum	= (pRxFm->byDataLen-4)/4;
		pBuf+= 2;
	}
	else
		byDataNum	= (pRxFm->byDataLen-2)/4;
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		//将BCD转化为二进制
		dwDD = MDW((BYTE)((pBuf[3]-0x33)),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
		mpWriteCI(wMPNo,(byNo+wNo),dwDD);
		//指向下一数据块
		pBuf += 4;
	}
}

static void SaveTmp97XL(BYTE *pData)
{
TCSG2015 *p=(TCSG2015*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwXLValue;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//将BCD转化为二进制
		dwXLValue = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		p->XLValue[byNo] = DWBcd2Bin(dwXLValue);
		//指向下一数据块
		pBuf += 3;
	}
}

static void Rx_XLTM97(WORD wMPNo,BYTE *pData,BYTE byStartNo)
{
TCSG2015 *p=(TCSG2015*)GethApp();
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo;
DWORD dwTmp;
TXL XL;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		//保存需量
		XL.dwValue	= p->XLValue[byNo];
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		dwTmp	= MDW(XL.Time.Mon,XL.Time.Day,XL.Time.Hour,XL.Time.Min);
		XL.Time.wYear	= 2000;
		if(dwTmp == 0)
		{
			XL.Time.Mon = 1;
			XL.Time.Day = 1;
		}
		mpWriteXL(wMPNo,(DWORD)(byNo+byStartNo),&XL);
		//指向下一数据块
		pBuf += 4;
	}
}

static void Rx_XL07(WORD wMPNo,BYTE *pData,WORD wNo)
{//07
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
BYTE byNo,byDataNum;
TXL XL;
	
	pBuf	+= 5;
	byDataNum	= (pRxFm->byDataLen-4)/8;
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
        XL.Time.wYear= Bcd2Bin((BYTE)(pBuf[7]-0x33))+2000;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[6]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[5]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[4]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.dwValue=DWBcd2Bin(MDW(0,(BYTE)((pBuf[2]-0x33)),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
		mpWriteXL(wMPNo,wNo+byNo,&XL);
		//指向下一数据块
		pBuf += 8;
	}
}

static void Rx_PA(WORD wMPNo,BYTE *pData,BOOL b645_07,WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
DWORD dwData;
BYTE byNo,byDataNum;

	pBuf	+= 3;
	if(b645_07)
	{
		pBuf	+= 2;
		byDataNum = (BYTE)((pRxFm->byDataLen-4)/3);
	}	
	else 
	{
		if(wNo >= 10)//645 97无功
		{
			byDataNum	= (BYTE)((pRxFm->byDataLen-2)/2);
			for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
			{
				//将BCD转化为二进制
				dwData		= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
				dwData		= WBcd2Bin((WORD)dwData)*100;
				//保存功率
				mpWriteAI(wMPNo,byNo+wNo,dwData);				
				//指向下一数据块
				pBuf += 2;
			}
			return;
		}	
		else
			byDataNum	= (BYTE)((pRxFm->byDataLen-2)/3);	
	}	
	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData		= MDW(0,(BYTE)((pBuf[2]-0x33)&0x7f),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if( dwData!=0x007FFFFF )
		{
			dwData		= DWBcd2Bin(dwData);
			//保存功率
			if(((BYTE)(pBuf[2]-0x33)&0x80)==0x80)		//取符号
			{
				mpWriteAI(wMPNo,byNo+wNo,(long)(0-dwData));
			}
			else
				mpWriteAI(wMPNo,byNo+wNo,dwData);
		}
		//指向下一数据块
		pBuf += 3;
	}
}

static void Rx_PE(WORD wMPNo,BYTE *pData,BOOL b645_07,WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
BYTE byDataNum;
WORD wPEVal;
BYTE byNo;

	pBuf	+= 3;
	if(b645_07)
	{
		pBuf	+= 2;
		byDataNum = (BYTE)((pRxFm->byDataLen-4)/2);
	}	
	else
		byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		wPEVal = MW((BYTE)((pBuf[1]-0x33)&0x7f),(BYTE)(pBuf[0]-0x33));
		if( wPEVal!=0x7FFF )
		{
			wPEVal = WBcd2Bin(wPEVal)*10;			
			//保存功率因素
			if(((BYTE)(pBuf[1]-0x33)&0x80)==0x80)		//取符号
				mpWriteAI(wMPNo,byNo+wNo,(long)(0-wPEVal));
			else
				mpWriteAI(wMPNo,byNo+wNo,wPEVal);
		}
		//指向下一数据块
		pBuf += 2;
	}
}


static void Rx_VCV(WORD wMPNo,BYTE *pData,BOOL b645_07,WORD wNo)
{//电压
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
BYTE byNo,byDataNum;
WORD wVCV;

	pBuf	+= 3;
	if(b645_07)
	{
		pBuf	+= 2;
		byDataNum = (BYTE)((pRxFm->byDataLen-4)/2);
	}
	else
		byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{//将BCD转化为二进制
		wVCV = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if( wVCV!= 0xFFFF )
		{
			if(b645_07)
				wVCV = WBcd2Bin(wVCV)*10;
			else
			{
				if((wNo<3)&&(wVCV>0x600))//华立645电压1位小数
					wVCV>>=4;
				wVCV = WBcd2Bin(wVCV)*100;
			}
		    //保存电压
			mpWriteAI(wMPNo,byNo+wNo,wVCV);
		    //指向下一数据块
			if(wNo == 19)//台体测试同时判断电压与电流相角，而07规约只有电压与电流之间相角
				mpWriteAI(wMPNo,byNo+wNo+3,wVCV);
		}
		pBuf += 2;
	}
}

static void Rx_VCI(WORD wMPNo,BYTE *pData,BOOL b645_07,WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
BYTE byNo,byDataNum;
DWORD dwVCI;
WORD wVC;
	
	pBuf	+= 3;
	if(b645_07)
	{
		pBuf	+= 2;
		byDataNum = (BYTE)((pRxFm->byDataLen-4)/2);
	}
	else
		byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{
		//将BCD转化为二进制
		if (b645_07)
		{
			dwVCI = MDW(0,(BYTE)((pBuf[2]-0x33)&0x7f),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
			if( dwVCI!=0x007FFFFF )
			{
				dwVCI = DWBcd2Bin(dwVCI);			
				if(((BYTE)(pBuf[2]-0x33)&0x80)==0x80)		//取符号	
					//保存电流
					mpWriteAI(wMPNo,byNo+wNo,(long)(0-dwVCI));
				else
					mpWriteAI(wMPNo,byNo+wNo,dwVCI);
			}
			//指向下一数据块
			pBuf += 3;
		}
		else
		{
			wVC = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
			wVC = WBcd2Bin(wVC)*10;
			mpWriteAI(wMPNo,byNo+wNo,(long)wVC);
			//指向下一数据块
			pBuf += 2;
		}

	}
}

void Rx_ProNum(WORD wMPNo,BYTE *pData,BOOL b645_07)	
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
DWORD dwCount=0;
	
	if(b645_07)
	{
		pBuf	+= 5;
		//将BCD转化为二进制
		dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwCount = DWBcd2Bin(dwCount);
	}	
	else
	{
		pBuf	+= 3;
		dwCount = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwCount = WBcd2Bin((WORD)dwCount);
	}	
	mpWriteOther(wMPNo,1,dwCount);
}

static void Rx_Pre(WORD wMPNo,BYTE *pData,WORD wNo,BYTE byMaxNum)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/4);
DWORD dwDD;

	pBuf	+= 5;
	for(byNo=0;(byNo<byDataNum)&&(byNo<byMaxNum);byNo++)
	{
		//将BCD转化为二进制
		dwDD = MDW((BYTE)((pBuf[3]-0x33)),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
		mpWritePrepaid(wMPNo,byNo+wNo,dwDD);
		//指向下一数据块
		pBuf += 4;
	}
}

static BOOL RxMonitor97(WORD wMPNo,BYTE *pBuf,BYTE byRxLen)
{
DWORD dwDI,dwOffset;
BYTE *pData;

	if(!FineOk645Frame(pBuf,byRxLen,FALSE,&dwDI,&dwOffset))
		return FALSE;
	pData	= &pBuf[dwOffset];	
	switch(dwDI)
	{
	case 0xc010	: Rx_Date(wMPNo,pData,FALSE);	break; //时间
	case 0xc011	: Rx_Time(wMPNo,pData,FALSE);	break; //日期
	case 0x901F	: Rx_DD(wMPNo,pData,FALSE,0);	break;//正向有功
	case 0x902F	: Rx_DD(wMPNo,pData,FALSE,5);	break;//反向有功
	case 0x911F	: Rx_DD(wMPNo,pData,FALSE,10);	break;//正向无功
	case 0x912F	: Rx_DD(wMPNo,pData,FALSE,15);	break;//反向无功
	case 0x913F	: Rx_DD(wMPNo,pData,FALSE,20);	break;//一象限无功
	case 0x915F	: Rx_DD(wMPNo,pData,FALSE,25);	break;//二象限无功
	case 0x916F	: Rx_DD(wMPNo,pData,FALSE,30);	break;//三象限无功
	case 0x914F	: Rx_DD(wMPNo,pData,FALSE,35);	break;//四象限无功
	case 0xA02F	:
	case 0xA01F : SaveTmp97XL(pData);			break;//正向有功需量
	case 0xB01F : Rx_XLTM97(wMPNo,pData,0);		break;//正向有功需量
	case 0xB02F : Rx_XLTM97(wMPNo,pData,5);		break;//正向有功需量
	case 0xB631:
	case 0xB632:
	case 0xB633:
	case 0xB630:  Rx_PA(wMPNo,pData,FALSE,(WORD)((dwDI&0x0f)+6));	break;//有功功率
	case 0xB641:
	case 0xB642:
	case 0xB643:
	case 0xB640:  Rx_PA(wMPNo,pData,FALSE,(WORD)((dwDI&0x0f)+10));	break;//无功功率
	case 0xB651:
	case 0xB652:
	case 0xB653:
	case 0xB650:  Rx_PE(wMPNo,pData,FALSE,(WORD)((dwDI&0x0f)+14));   break;//功率因数
	case 0xB611:  
	case 0xB612:  
	case 0xB613:  
		Rx_VCV(wMPNo,pData,FALSE,(WORD)((dwDI&0x0f)-1));   break;//电压
	case 0xB621:  
	case 0xB622:  
	case 0xB623:  
		Rx_VCI(wMPNo,pData,FALSE,(WORD)((dwDI&0x0f)+2));   break;//电流
	case 0xB220:  Rx_ProNum(wMPNo,pData,FALSE);	break;	//最近一次编程次数
	}
	return TRUE;
}

static void Rx_SYSLCLTime(WORD wMPNo,BYTE *pData,WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
DWORD dwTmp;
	
	pBuf	+= 5;
	//潮流反向时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	mpWriteAIEx(wMPNo,wNo,dwTmp);
}

static void Rx_SYSLCLCount(WORD wMPNo,BYTE *pData,WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)pData;
BYTE *pBuf=(BYTE*)(&pRxFm->byDataLen);
DWORD dwTmp;
	
	pBuf	+= 5;
	//失压次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	mpWriteAIEx(wMPNo,wNo,dwTmp);
}

static BOOL RxMonitor07(WORD wMPNo,BYTE *pBuf,BYTE byRxLen)
{
DWORD dwDI,dwOffset;
BYTE *pData;

	if(!FineOk645Frame(pBuf,byRxLen,TRUE,&dwDI,&dwOffset))
		return FALSE;
	pData	= &pBuf[dwOffset];	
	switch(dwDI)
	{
	case 0x04000101	: Rx_Date(wMPNo,pData,TRUE);	break; //时间
	case 0x04000102	: Rx_Time(wMPNo,pData,TRUE);	break; //日期
	case 0x040005FF : Rx_MetStatus2(wMPNo,pData);	break;
	case 0x0000FF00 : Rx_DD(wMPNo,pData,TRUE,55);	break;//当前组合有功
	case 0x0001FF00	: Rx_DD(wMPNo,pData,TRUE,0);	break;//正向有功
	case 0x00010000	: Rx_DD(wMPNo,pData,TRUE,0);	break;//正向有功总
	case 0x0002FF00	: Rx_DD(wMPNo,pData,TRUE,5);	break;//反向有功
	case 0x00020000	: Rx_DD(wMPNo,pData,TRUE,5);	break;//反向有功总
	case 0x0003FF00	: Rx_DD(wMPNo,pData,TRUE,10);	break;//正向无功
	case 0x0004FF00	: Rx_DD(wMPNo,pData,TRUE,15);	break;//反向无功
	case 0x0005FF00	: Rx_DD(wMPNo,pData,TRUE,20);	break;//一象限无功
	case 0x0006FF00	: Rx_DD(wMPNo,pData,TRUE,25);	break;//二象限无功
	case 0x0007FF00	: Rx_DD(wMPNo,pData,TRUE,30);	break;//三象限无功
	case 0x0008FF00	: Rx_DD(wMPNo,pData,TRUE,35);	break;//四象限无功
	case 0x0101FF00:  Rx_XL07(wMPNo,pData,0);		break;//正向有功需量及发生时间
	case 0x0102FF00:  Rx_XL07(wMPNo,pData,5);		break;//反向有功需量及发生时间    
	case 0x0203ff00:  Rx_PA(wMPNo,pData,TRUE,6);	break;//有功功率
	case 0x0204ff00:  Rx_PA(wMPNo,pData,TRUE,10);	break;//无功功率
	case 0x0206ff00:  Rx_PE(wMPNo,pData,TRUE,14);   break;//功率因数
	case 0x0201ff00:  Rx_VCV(wMPNo,pData,TRUE,0);   break;//电压
	case 0x0202ff00:  Rx_VCI(wMPNo,pData,TRUE,3);   break;//电流
	case 0x0207FF00:  Rx_VCV(wMPNo,pData,TRUE,19);  break; //相位角
	case 0x03300000:  Rx_ProNum(wMPNo,pData,TRUE);	break;	//最近一次编程次数
	case 0x00900200:  Rx_Pre(wMPNo,pData,4,1);		break; //剩余金额			

	case 0x10010002:  Rx_SYSLCLTime(wMPNo,pData,1);	break;	//接收失压时间	
	case 0x10020002:  Rx_SYSLCLTime(wMPNo,pData,3);	break;	//接收失压时间	
	case 0x10030002:  Rx_SYSLCLTime(wMPNo,pData,5);	break;	//接收失压时间	

	case 0x10010001:  Rx_SYSLCLCount(wMPNo,pData,0); break;	//接收失压次数	
	case 0x10020001:  Rx_SYSLCLCount(wMPNo,pData,2); break;	//接收失压次数	
	case 0x10030001:  Rx_SYSLCLCount(wMPNo,pData,4);break;	//接收失压次数	
	
	case 0x18010001: Rx_SYSLCLCount(wMPNo,pData,6);	break;	//A失流次数
	case 0x18020001: Rx_SYSLCLCount(wMPNo,pData,8);	break;	//B失流次数
	case 0x18030001: Rx_SYSLCLCount(wMPNo,pData,10);	break;	//C失流次数
	case 0x18010002: Rx_SYSLCLTime(wMPNo,pData,7);	break;	//A失流累计时间
	case 0x18020002: Rx_SYSLCLTime(wMPNo,pData,9);	break;	//B失流累计时间
	case 0x18030002: Rx_SYSLCLTime(wMPNo,pData,11);	break;	//C失流累计时间

	case 0x1B010001: Rx_SYSLCLCount(wMPNo,pData,12);	break;	//A潮流反向次数
	case 0x1B020001: Rx_SYSLCLCount(wMPNo,pData,14);	break;	//B潮流反向次数
	case 0x1B030001: Rx_SYSLCLCount(wMPNo,pData,16);	break;	//C潮流反向次数	
	
	case 0x1B010002: Rx_SYSLCLTime(wMPNo,pData,13);	break;	//A潮流反向累计时间
	case 0x1B020002: Rx_SYSLCLTime(wMPNo,pData,15);	break;	//B潮流反向累计时间
	case 0x1B030002: Rx_SYSLCLTime(wMPNo,pData,17);	break;	//C潮流反向累计时间
	case 0x02800002: Rx_VCV(wMPNo,pData,TRUE,29);   break;//电压
	case 0x02800001: Rx_VCI(wMPNo,pData,TRUE,18);	break;//零序电流
	}
	return TRUE;
}
DWORD GetAfn0CDISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
DWORD dwSize;
		
	CHECKPTR( pShBase, 0);
	dwSize = GetDISize(afn0CDI2Size,dwDI);
	if(dwSize!=0)
	{
		return dwSize;
	}
	return GetDISize(afnComDI2Size,dwDI);	
}

void MoveNextAfn0C( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn0CDISize( pShBase, dwDI) );
}

void MovePreAfn0C( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor - GetAfn0CDISize( pShBase, dwDI) );
}

//电度序号0~4正有、5~9反有、10~14正无、15~19反无
//20~39 1~4象限无功、40~42A~C相正有、43~45A~C反有、46~48A~C相正无、49~51A~C反无	、52铜损、53铁损\54-剩余电度
//55-64组合有功
static BOOL GetCurEnergyData(WORD wMPNo,DWORD dwPoint ,BYTE *pEnergy)
{//获取当前电能数据
BYTE byRated = (BYTE)(dwPoint>>8);
DWORD dwDD;

	if((dwPoint >= 0x00000000) && (dwPoint <= 0x00000400))
	{//组合有功
		if(mpReadCI(wMPNo,55+byRated,&dwDD))
		{
			dwDD	= DWBin2Bcd(dwDD/10);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	= HHBYTE(dwDD);
			return TRUE;
		}
	}
	if((dwPoint >= 0x00010000) && (dwPoint <= 0x00010400))
	{//正向有功
		if(mpReadCI(wMPNo,0+byRated,&dwDD))
		{
			dwDD	= DWBin2Bcd(dwDD/10);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	= HHBYTE(dwDD);
			return TRUE;
		}
	}
	if((dwPoint >= 0x00020000) && (dwPoint <= 0x00020400))
	{//反向有功
		if(mpReadCI(wMPNo,5+byRated,&dwDD))
		{
			dwDD	= DWBin2Bcd(dwDD/10);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	= HHBYTE(dwDD);
			return TRUE;
		}
	}
	if((dwPoint >= 0x00030000) && (dwPoint <= 0x00030400))
	{//组合无功1
		if(mpReadCI(wMPNo,10+byRated,&dwDD))
		{
			long lTmp;

			pEnergy[3] = 0x00;
			lTmp = (long)dwDD;
			lTmp /= 10;
			if (lTmp < 0)
			{
				dwDD = (DWORD)(0 - lTmp);
				pEnergy[3] = 0x80;
			}
			else
				dwDD = (DWORD)lTmp;
			dwDD = DWBin2Bcd(dwDD);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	|= HHBYTE(dwDD);
			return TRUE;
		}
	}
	if((dwPoint >= 0x00040000) && (dwPoint <= 0x00040400))
	{//组合无功2
		if(mpReadCI(wMPNo,15+byRated,&dwDD))
		{
			long lTmp;
			
			pEnergy[3] = 0x00;
			lTmp = (long)dwDD;
			lTmp /= 10;
			if (lTmp < 0)
			{
				dwDD = (DWORD)(0 - lTmp);
				pEnergy[3] = 0x80;
			}
			else
				dwDD = (DWORD)lTmp;
			dwDD = DWBin2Bcd(dwDD);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	|= HHBYTE(dwDD);
			return TRUE;
		}
	}
	if((dwPoint >= 0x00050000) && (dwPoint <= 0x00080400))
	{//第一~四象限无功
		if(mpReadCI(wMPNo,5*(BYTE)((dwPoint>>16)-1)+byRated,&dwDD))
		{
			dwDD	= DWBin2Bcd(dwDD/10);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	= HHBYTE(dwDD);
			return TRUE;
		}
	}
	//40~42A~C相正有、43~45A~C反有、46~48A~C相正无、49~51A~C反无
	if(((dwPoint >= 0x00150000)&&(dwPoint <= 0x00180000))
		||((dwPoint >= 0x00290000)&&(dwPoint <= 0x002C0000))
		||((dwPoint >= 0x003D0000)&&(dwPoint <= 0x00400000))
		)
	{
        if(mpReadCI(wMPNo,40+(BYTE)((dwPoint>>16)-0x15)/20+(BYTE)((dwPoint>>16)-0x15)%20*3,&dwDD))
		{
			dwDD	= DWBin2Bcd(dwDD/10);
			pEnergy[0]	= LLBYTE(dwDD);
			pEnergy[1]	= LHBYTE(dwDD);
			pEnergy[2]	= HLBYTE(dwDD);
			pEnergy[3]	= HHBYTE(dwDD);
			return TRUE;
		}
	}
	return FALSE;
}

static BOOL GetCurXLData(WORD wMPNo,DWORD dwPoint ,BYTE *pXL)
{//需量数据
BYTE byRated=(BYTE)(dwPoint>>8);
DWORD dwNo=(BYTE)(dwPoint>>16);
TXL XL;
DWORD dwBcd; 

	dwNo	= (dwNo-1)*5+byRated;
	if(mpReadXL(wMPNo,dwNo,&XL))
	{
		pXL[0]	= Bin2Bcd(XL.Time.Min);
		pXL[1]	= Bin2Bcd(XL.Time.Hour);
		pXL[2]	= Bin2Bcd(XL.Time.Day);
		pXL[3]	= Bin2Bcd(XL.Time.Mon);
		pXL[4]	= Bin2Bcd((BYTE)(XL.Time.wYear%100));
		dwBcd	= DWBin2Bcd(XL.dwValue);
		pXL[5]	= LLBYTE(dwBcd);
		pXL[6]	= LHBYTE(dwBcd);
		pXL[7]	= HLBYTE(dwBcd);
		return TRUE;
	}
	return FALSE;
}

//0~2A~C电压、3~5A~C电流、6~9总及A~C有、10~13无功率、14~17总及A~C功率因素、
//18零序电流、19~21A~C电压相位角、22~24A~C电流相位角、25~28视在功率、29-电网频率 
static BOOL GetCurYC ( WORD wMPNo,DWORD dwPoint ,BYTE *pYC)
{
long nYC;
DWORD dwBcd;
BOOL IsNegative = FALSE;

	if((dwPoint >= 0x02010100) && (dwPoint <= 0x02010300))
	{//电压/频率
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)-1,&nYC))
		{
			nYC		/= 10;
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE((DWORD)dwBcd);	
			pYC[1]	= LHBYTE((DWORD)dwBcd);	
			return TRUE;
		}	
	}
	else if((dwPoint >= 0x02020100)	&& (dwPoint <= 0x02020300))
	{//电流
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)+2,&nYC))
		{			
			if(nYC < 0)
			{
				nYC	= 0-nYC;				
				IsNegative = TRUE;
			}			
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);	
			pYC[2]	= (HLBYTE(dwBcd)|((IsNegative==TRUE)?BIT7:0));	
			return TRUE;
		}
	}
	else if((dwPoint >= 0x02030000)	&& (dwPoint <= 0x02030300))
	{//有功功率
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)+6,&nYC))
		{
			if(nYC < 0)
			{
				nYC	= 0-nYC;
				IsNegative = TRUE;
			}
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);	
			pYC[2]	= (HLBYTE(dwBcd)|((IsNegative==TRUE)?BIT7:0));	
			return TRUE;
		}
	}
	else if((dwPoint >= 0x02040000)	&& (dwPoint <= 0x02040300))
	{//无功功率
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)+10,&nYC))
		{
			if(nYC < 0)
			{
				nYC	= 0-nYC;
				IsNegative = TRUE;
			}
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);	
			pYC[2]	= (HLBYTE(dwBcd)|((IsNegative==TRUE)?BIT7:0));	
			return TRUE;
		}
	}
	else if((dwPoint >= 0x02050000) && (dwPoint <= 0x02050300))
	{//视在功率
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)+25,&nYC))
		{
			if(nYC < 0)
			{
				nYC	= 0-nYC;
				IsNegative = TRUE;
			}
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);	
			pYC[2]	= (HLBYTE(dwBcd)|((IsNegative==TRUE)?BIT7:0));	
			return TRUE;
		}
	}
	else if((dwPoint >= 0x02060000)	&& (dwPoint <= 0x02060300))
	{//功率因数
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)+14,&nYC))
		{
			if(nYC < 0)
			{
				nYC	= 0-nYC;
				IsNegative = TRUE;
			}
			nYC		/= 10;
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= (LHBYTE(dwBcd)|((IsNegative==TRUE)?BIT7:0));				
			return TRUE;
		}
	}
	else if((dwPoint >= 0x02070100)	&& (dwPoint <= 0x02070600))
	{//相位角
		if(mpReadAI(wMPNo,(BYTE)(dwPoint>>8)+18,&nYC))
		{
			nYC		/= 10;
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);				
			return TRUE;
		}
	}
	else if (dwPoint == 0x02800001)
	{//零线电流
		if(mpReadAI(wMPNo,18,&nYC))
		{
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);				
			pYC[2]	= HLBYTE(dwBcd);				
			return TRUE;
		}
	}
	else if (dwPoint == 0x02800002)
	{//电网频率
		if(mpReadAI(wMPNo,29,&nYC))
		{
			nYC		/= 10;
			dwBcd	= DWBin2Bcd((DWORD)nYC);
			pYC[0]	= LLBYTE(dwBcd);	
			pYC[1]	= LHBYTE(dwBcd);							
			return TRUE;
		}
	}
	return FALSE;
}

static BOOL GetMetCfg ( WORD wMPNo,DWORD dwPoint ,BYTE *pCfg)
{
DWORD dwData;
BOOL bRc=FALSE;

	if((dwPoint == 0xE1000003)||(dwPoint == 0xE1000004))
	{
		if(!mpReadMetCfg(wMPNo,(dwPoint-0xE1000002),&dwData))
			dwData	= 0xFFFFFFFF;
		else
			bRc		= TRUE;
		DataofDB2CSGBCD(sizeof(T3Bytes),pCfg,&dwData);
	}
	return bRc;
}


//获取当日/月流量
static BOOL GetCurRTUFlow(DWORD dwPoint,BYTE *pData)
{
DWORD dwFlow;
BYTE byType=1;

	if(LLBYTE(dwPoint) == 0x11)
		byType	= 0;
	if(sys_ReadRSta(8,byType,&dwFlow))
	{
		dwFlow	/= 1024;
		dwFlow	= DWBin2Bcd(dwFlow);
		pData[0]= LLBYTE(dwFlow);
		pData[1]= LHBYTE(dwFlow);
		if(byType)
			pData[2]= HLBYTE(dwFlow);
		return TRUE;
	}
	return FALSE;
}

//获取日/月流量
static BOOL GetFrzRTUFlow(DWORD dwPoint,BYTE *pData)
{
TTime Time;
BOOL bRc;
DWORD dwFlow;

	GetTime(&Time);
	Time.Hour	= 0;
	Time.Min	= 0;
	if(LLBYTE(dwPoint) == 0x14)
	{//上月冻结
		Time.Day= 1;
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.wYear--;
			Time.Mon	= 12;	
		}
		bRc	= sys_ReadMStaMM(MTP_STA,&Time,8,(BYTE*)&dwFlow);
	}
	else
		bRc	= sys_ReadDStaMM(MTP_STA,&Time,8,(BYTE*)&dwFlow);
	
	if(bRc)
	{
		dwFlow	/= 1024;
		dwFlow	= DWBin2Bcd(dwFlow);
		pData[0]= LLBYTE(dwFlow);
		pData[1]= LHBYTE(dwFlow);
		if(LLBYTE(dwPoint) == 0x14)
			pData[2]= HLBYTE(dwFlow);
		return TRUE;
	}
	return FALSE;
}

static BOOL GetFrzMRsetNo(DWORD dwPoint,BYTE *pData)
{
TTime Time;
BOOL bRc;
DWORD dwTmp;

	if(LLBYTE(dwPoint) == 0x16)
	{//当月复位次数
		bRc = sys_ReadRSta(1,1,&dwTmp);
	}
	else
	{//上月复位次数
		GetTime(&Time);
		Time.Hour	= 0;
		Time.Min	= 0;
		Time.Day= 1;
		Time.Mon--;
		if(Time.Mon == 0)
		{
			Time.wYear--;
			Time.Mon	= 12;	
		}	
		bRc = sys_ReadMStaMM(MTP_STA,&Time,1,(BYTE *)&dwTmp);
	}
	if(bRc)
	{
		dwTmp = DWBin2Bcd(dwTmp);
		pData[0]= LLBYTE(dwTmp);
		pData[1]= LHBYTE(dwTmp);
		return TRUE;
	}
	return FALSE;
}

//获取电表状态字
static BOOL GetCurMeterSW(WORD wMPNo,DWORD dwPoint,BYTE *pData)
{
BYTE byNo=(BYTE)(dwPoint);
DWORD dwData;

	byNo	+= 9;
	if(mpReadOther(wMPNo,byNo,&dwData))
	{
		pData[0]	= LLBYTE(dwData);
		pData[1]	= LHBYTE(dwData);
		return TRUE;
	}
	return FALSE;
}

static BOOL GetSysSignal(BYTE *pData)
{
BYTE bySignal;

	if(HIBYTE(Var.wModuleType) == MT_AT)
	{
		if((LOBYTE(Var.wModuleType) == AT_GPRS)||(LOBYTE(Var.wModuleType) == AT_CDMA))
		{//获得GPRS或CDMA信号强度值		
			if(Var.byModuleSignal>31)
				bySignal = 31;
			else
				bySignal = Var.byModuleSignal;
		}
		else
			bySignal = 0;
	}
	else if(HIBYTE(Var.wModuleType) == MT_NOAT)
	{//网络模块
		bySignal = 31;
	}
	pData[0] = Bin2Bcd(bySignal);
	return TRUE;
}

//获取ABC/ 失压 失流 潮流反向 总次数及累计时间
static BOOL GetCurABCVCExc(WORD wMPNo,DWORD dwPoint,BYTE *pData)
{
BYTE byNo=0,byI,byLen=0;
DWORD dwTmp;
BOOL bRc=FALSE;

	if(HLBYTE(dwPoint) == 0x0B)	
		byNo	= 6;
	else if(HLBYTE(dwPoint) == 0x0E)
		byNo	= 12;
	for(byI=0;byI<6;byI++)
	{
		if(mpCSGReadAIEx(wMPNo,byI+byNo,&dwTmp))
		{
			dwTmp	= DWBin2Bcd(dwTmp);
			pData[byLen]	= LLBYTE(dwTmp);
			pData[byLen+1]	= LHBYTE(dwTmp);
			pData[byLen+2]	= HLBYTE(dwTmp);
			bRc		= TRUE;
		}
		byLen	+= 3;
	}
	return bRc;
}
static BOOL CSGReadUnbal(BYTE byDMType,BYTE byType,DWORD dwNo,DWORD * dwSecs,DWORD *pData)
{
TMM2 mm;
BOOL bRc;
	
	if(MTP_MM == byType)
	{
		bRc = 	mpCSGReadUnbal(byDMType,byType,dwNo,(BYTE *)&mm);
		*dwSecs = mm.dwTime;
		*pData = mm.dwVal;
	}
	else 
		bRc = mpCSGReadUnbal(byDMType,byType,dwNo,(BYTE*)pData);

	return bRc;
	
}
static BOOL DIUnbalGet(DWORD dwCurDI,TCSG_POINT afnPoint,TCSG_DATA_SHELL_BASE *pShBaseUp,
					   BYTE byIndex0,BYTE byIndex1)
{
DWORD dwValue;
DWORD dwTime ;
BYTE byType = !!((dwCurDI>>8)&0xff);//0日1月
TTime tTime;
BOOL bRc;
	
	afnPoint.pDIE100001B = (TCSG_E100001B *)Data(pShBaseUp);
	bRc = CSGReadUnbal(byType,MTP_MM,byIndex0,&dwTime,&dwValue);
	if (bRc)
	{//电流不平衡度最大值
		DataofDB2CSGBCD(sizeof(WORD),&afnPoint.pDIE100001B->wOr,&dwValue);
		Sec2Time(dwValue,&tTime);
		CSG_DTToTimeMDHm(&afnPoint.pDIE100001B->orApTime,&tTime,TD21);
	}
	bRc = CSGReadUnbal(byType,MTP_STA,byIndex1,&dwTime,&dwValue);
	DataofDB2CSGBCD(sizeof(T3Bytes),&afnPoint.pDIE100001B->orCalTime,&dwValue);	
	
	return bRc;
}

void DealAfn0C(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TSysCfg		*pCfg=&gSysCfg;		//获取系统配置参数
TCSG2015	*p = (TCSG2015*)GethApp();
BYTE byI,byDISetsCnt;
WORD wMPCnt,wPn,wDIInc;			
TCSG_DATA_UNIT_ID tmpDUId;		//存储的临时的测量点信息和数据标识
TCSG_POINT	 afnPoint;			//各类型指针
TDI2Size  *pFirstDI2Size;		//加上数据集子项后的DI
DWORD  dwCurDI;					//加上数据集子项后的DI
BYTE  byEDC;
DWORD dwSecs=0,dwOldCount=gdwRunCount;
TTime Time;
BOOL bRc = FALSE;
DWORD dwTmp;
BYTE *pBuf;
BYTE byRxBuf[512];				//透抄接收缓冲区
TRouterInfo_CSG pRInfo;	
DWORD dwArrayTmp[3] = {0};
DWORD dwDelay0 = pCfg->dwCommDelaySec;	//通信延时阈值
DWORD dwDelay1 = 0;						//实际通信延时
TTime T1={0},T2={0},T3={0}; 

	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0C ))
	{
		return;	
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0C, pAfnBaseDwn ) )
	{
		do 
		{	//获取实际的DI和当前数据标识集合中的DI个数用于循环解析,获取测量点个数
			tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);						
			if( (GetRealDIandCnt(afn0CDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt,&wDIInc ) 
				||GetRealDIandCnt(afnComDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt,&wDIInc ))
				&&(0!=(wMPCnt=(WORD)GetCurpns(&shBaseDwn,p->pnArray))))								
			{	
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					AllDeny(&shBaseUp);
					return;
				}
				for(wPn = 0 ; wPn < wMPCnt; wPn++)
				{
					AddUnitID( pAfnBaseDwn, &shBaseUp,tmpDUId.dwDI, p->pnArray[wPn],  GetAfn0CDISize(&shBaseUp,tmpDUId.dwDI));
					MoveNext( &shBaseUp, ATE_UNIT_ID, 0 );												//上行帧滚动
					if (HaveRate(tmpDUId.dwDI))
					{//费率个数的添加
						//F查询费率个数
						*(BYTE*)Data(&shBaseUp) = 0x04;
						MoveNext( &shBaseUp, ATE_RATECNT, 0 );
					}
					byEDC	= 0;
					for(byI = 0; byI <byDISetsCnt; byI++)
					{
						dwCurDI = pFirstDI2Size[byI].dwDI;						//获取实际的DI值
						switch(dwCurDI)
						{
						case 0xE1009D00:
							{
								memset(&byRxBuf,0xFF,sizeof(byRxBuf));
								bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,byRxBuf);
								Time.wYear = (2000+Bcd2Bin(byRxBuf[6]));
								Time.Mon = Bcd2Bin(byRxBuf[5]);
								Time.Day = Bcd2Bin(byRxBuf[4]);
								Time.Hour = Bcd2Bin(byRxBuf[2]);
								Time.Min = Bcd2Bin(byRxBuf[1]);
								Time.Sec = Bcd2Bin(byRxBuf[0]);
								if(TimeIsValid(&Time))
								{
									dwTmp = Time2Sec(&Time);
									mpWriteMetDiffInfo(p->pnArray[wPn],1,indw(MREG_Y2KSECS),BIT0);
									mpWriteMetDiffInfo(p->pnArray[wPn],2,dwTmp,BIT0);
								}
								afnPoint.pDIE1009D00 = (TCSG_E1009D00*)Data(&shBaseUp);
								if(mpReadMetDiffInfo(p->pnArray[wPn],dwArrayTmp) && bRc==TRUE)
									bRc = DealMetDiffTime(afnPoint.pDIE1009D00,dwArrayTmp);
								else
									bRc = FALSE;
							}
							break;
						case 0x03300000: //编程总次数
						case 0x03300200: //需量清零总次数
							pBuf	= (BYTE*)Data(&shBaseUp);
							bRc		= mpReadOther(p->pnArray[wPn],LHBYTE(dwCurDI)+1,&dwTmp);
							if(bRc)
							{
								dwTmp	= DWBin2Bcd(dwTmp);
								pBuf[0] = LLBYTE(dwTmp);
								pBuf[1] = LHBYTE(dwTmp);
								pBuf[2] = HLBYTE(dwTmp);
							}
							break;						
						case 0xE1800001: //终端状态字
							{
								WORD	wTmp = sysCSGGetStatus();
								
								memcpy(Data(&shBaseUp),&wTmp,sizeof(WORD));
								if (!bRc)
								{
									bRc = !bRc;
								}
							}
							break;
						case 0xE1800005://测量点总数
						case 0xE1800006://终端普通用户总数
						case 0xE1800007://终端多功能表总数
						case 0xE1800008://终端重点用户总数
							{
							WORD wTmp = GetMPNum((BYTE)(dwCurDI-0xE1800005));

								memcpy(Data(&shBaseUp),&wTmp,sizeof(WORD));
								if (!bRc)
								{
									bRc = !bRc;
								}
							}
							break;
						case 0xE1800009://终端抄表信息
#if(MT_MODULE == MT_DF6203_JZQ)
							afnPoint.pDIE1800009 = (TCSG_E1800009*)Data(&shBaseUp);
							if (pGetRouterInfo_CSG(&pRInfo))
							{
								afnPoint.pDIE1800009->wReadMeterCnt = pRInfo.wIDNum;
								afnPoint.pDIE1800009->wRSuccessCnt = pRInfo.wCollectOkNum;
								Sec2Time(pRInfo.dwStarTime,&Time);
								CSG_DTToTimeSmHDMY(&afnPoint.pDIE1800009->tStart,&Time,TD21);
								Sec2Time(pRInfo.dwEndTime,&Time);
								CSG_DTToTimeSmHDMY(&afnPoint.pDIE1800009->tEnd,&Time,TD21);								
							}
							else
								memset(&afnPoint.pDIE1800009,0xEE,sizeof(TCSG_E1800009));
#else
							afnPoint.pDIE1800009 = (TCSG_E1800009*)Data(&shBaseUp);
							afnPoint.pDIE1800009->wReadMeterCnt = GetMPNum(0);
							afnPoint.pDIE1800009->wRSuccessCnt	= mpSuccessNum();
#endif
							if (!bRc)
								bRc = !bRc;							
							break;
						case 0xE1800018://本地模块信息							
#if(MT_MODULE == MT_DF6203_JZQ)
							afnPoint.pDIE1800018 = (TCSG_E1800018*)Data(&shBaseUp);
							if (pGetRouterInfo_CSG(&pRInfo))
							{
								memcpy(afnPoint.pDIE1800018->sChipCOde,pRInfo.szChip,2);
								memcpy(afnPoint.pDIE1800018->sIncCode,pRInfo.szFactory,2);
								afnPoint.pDIE1800018->byYear = HLBYTE(pRInfo.dwVerTime);
								afnPoint.pDIE1800018->byMon = LHBYTE(pRInfo.dwVerTime);
								afnPoint.pDIE1800018->byDate = LLBYTE(pRInfo.dwVerTime);
								afnPoint.pDIE1800018->wVersion = pRInfo.wVer;
							}
							else
								memset(&afnPoint.pDIE1800018,0xEE,sizeof(TCSG_E1800018));				
#endif
							if (!bRc)
								bRc = !bRc;	
							break;
						case 0xE1800015://信号强度
							bRc	= GetSysSignal(Data(&shBaseUp));
							break;						
						case 0xE1000008://剩余金额
							pBuf	= (BYTE*)Data(&shBaseUp);
							bRc		= mpReadPrepaid(p->pnArray[wPn],4,&dwTmp);
							if(bRc)
							{
								dwTmp	= DWBin2Bcd(dwTmp/1000);
								pBuf[0] = LLBYTE(dwTmp);
								pBuf[1] = LHBYTE(dwTmp);
								pBuf[2] = HLBYTE(dwTmp);
								pBuf[3] = HHBYTE(dwTmp);
							}							
							break;
						case 0xE1000010://当日总电压合格率统计数据
						case 0xE1000011://当日A相电压合格率统计数据
						case 0xE1000012://当日B相电压合格率统计数据
						case 0xE1000013://当日C相电压合格率统计数据
							bRc	= mpCSGReadHg(p->pnArray[wPn],dwCurDI-0xE1000010,Data(&shBaseUp));
							break;
						case 0x04000101://电表日期
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							afnPoint.pTYMDW = (TCSG_DateTimeYMDW *)Data(&shBaseUp);
							bRc	= mpReadOther(p->pnArray[wPn],6,&dwSecs);
							if(bRc)
							{
								Sec2Time(dwSecs,&Time);
								CSG_DTToTimeYDMW(afnPoint.pTYMDW,&Time,TD21);
							}
#endif
							break;
						case 0x04000102://电表时间
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							afnPoint.pTHmS = (TCSG_CurTimeHmS *)Data(&shBaseUp);
							bRc	= mpReadOther(p->pnArray[wPn],6,&dwSecs);
							if(bRc)
							{
								Sec2Time(dwSecs,&Time);
								CSG_DTToTimeHmS(afnPoint.pTHmS,&Time,TD21);							
							}
#endif
							break;
						case 0x03010000:
						case 0x030B0000:
						case 0x030E0000:
							//失压、失流、潮流反向
							afnPoint.pDI03010000 = (TCSG_03010000*)Data(&shBaseUp);
							bRc	= GetCurABCVCExc(p->pnArray[wPn],dwCurDI,(BYTE*)afnPoint.pDI03010000);
							break;
						case 0xE1004030:
						case 0xE1000030:
							{//断相
							DWORD dwValue;
							BYTE *pByte;
							TTime theTime;
							BYTE byType = !!((dwCurDI>>8)&0xff);//0日1月

								pByte = (BYTE *)Data(&shBaseUp);
								for(byI = 0; byI <= 15; byI++)
								{
									bRc = mpReadDxSySl(byType,p->pnArray[wPn],byI,&dwValue);
									if (bRc)
									{
										if(byI < 8)
											DataofDB2CSGBCD(sizeof(T3Bytes),pByte,&dwValue);
										else
										{
											Sec2Time(dwValue,&theTime);
											CSG_DTToTimeYMDHmS((TCSG_DateTimeYMDHmS*)pByte,&theTime,TD21);
										}
									}
									if(byI<8)
										pByte += sizeof(T3Bytes);
									else
										pByte += sizeof(TCSG_DateTimeYMDHmS);
									
								}
							}
							break;
						case 0xE1004031:
						case 0xE1000031:
							{//失压
								//0~3-断相次数、4~7断相累计时间(分)、8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数)
								//16-18失压累计时间、19-22失压累计电量	
								//23-25失流累计时间、26-29失压累计电量	
								//30+(0-3功率为零时间、4-5电压电流不平衡越限累计时间、6-7视在功率越上限上上限累计时间)
								//30+(8-10功率因素区段运行时间、11-25((电压越上上限*3、下下限*3、上限*3、下限*3、累计运行时间*3)))
								//30+(26-31(3*(电流越上上限、上限累计时间))、32零序电流越上限累计时间)
								//30+(33~38 A~C电压超上限次数,A~C越下限次数)
								//30+(39~41 平均电压,42~44计算平均电压的次数
								//45-48失压总ABC次数49总累计时间50-53失流总ABC次数51失流总时间
							DWORD dwValue;
							BYTE *pByte;
							BYTE byQIndex;	
							BYTE byType = !!((dwCurDI>>8)&0xff);//0日1月
								pByte = (BYTE *)Data(&shBaseUp);
								
								for(byI = 0; byI < 12; byI++)
								{
									if(byI < 4)
									{
										byQIndex = (30+45+byI);
									}
									if (byI == 4)
									{
										byQIndex = (30+49);
									}
									if(byI > 4)
									{
										byQIndex = 16+(byI-5);
									}
									bRc = mpReadDxSySl(byType,p->pnArray[wPn],byQIndex,&dwValue);
									if (bRc)
									{
										if(byI < 8)
											DataofDB2CSGBCD(sizeof(T3Bytes),pByte,&dwValue);
										else
										{
										}
									}
									if(byI<8)
										pByte += sizeof(T3Bytes);
									else
										pByte += sizeof(DWORD);
									
								}
							}
							break;
						case 0xE1004032:
						case 0xE1000032:
							{//失流
							DWORD dwValue;
							BYTE *pByte;
							BYTE byQIndex;	
							BYTE byType = !!((dwCurDI>>8)&0xff);//0日1月
								pByte = (BYTE *)Data(&shBaseUp);
								
								for(byI = 0; byI < 12; byI++)
								{
									if(byI < 4)
									{
										byQIndex = (30+50+byI);
									}
									if (byI == 4)
									{
										byQIndex = (30+54);
									}
									if(byI > 4)
									{
										byQIndex = 23+(byI-5);
									}
									bRc = mpReadDxSySl(byType,p->pnArray[wPn],byQIndex,&dwValue);
									if (bRc)
									{
										if(byI < 8)
											DataofDB2CSGBCD(sizeof(T3Bytes),pByte,&dwValue);
										else
										{
										}
									}
									if(byI<8)
										pByte += sizeof(T3Bytes);
									else
										pByte += sizeof(DWORD);
									
								}
							}
							break;
						case 0x03100000://当月总电压合格率统计数据
							bRc	= mpCSGReadHg_M(p->pnArray[wPn],0,Data(&shBaseUp));
							break;
						case 0x03100100://当月A相电压合格率统计数据
							bRc	= mpCSGReadHg_M(p->pnArray[wPn],1,Data(&shBaseUp));
							break;
						case 0x03100200://当月B相电压合格率统计数据
							bRc	= mpCSGReadHg_M(p->pnArray[wPn],2,Data(&shBaseUp));
							break;
						case 0x03100300://当月C相电压合格率统计数据
							bRc	= mpCSGReadHg_M(p->pnArray[wPn],3,Data(&shBaseUp));
							break;
						case 0xE1800011: //当日流量
						case 0xE1800013: //当月流量
							bRc	= GetCurRTUFlow(dwCurDI,Data(&shBaseUp));	
							break;
						case 0xE1800012: //上日流量
						case 0xE1800014: //上月流量
							bRc	= GetFrzRTUFlow(dwCurDI,Data(&shBaseUp));
							break;
						case 0xE1800016: //本月复位次数
						case 0xE1800017: //上月复位次数
							bRc	= GetFrzMRsetNo(dwCurDI,Data(&shBaseUp));
							break;
						case 0xE1000020: //本日停电次数
						case 0xE1000021: //本日停电时间
							if(p->pnArray[wPn] == 0)
								bRc	= sysCSGReadTDInfo(0,dwCurDI-0xE1000020,Data(&shBaseUp));
							break;
						case 0xE1004020: //本月停电次数						
						case 0xE1004021: //本月停电时间
							if(p->pnArray[wPn] == 0)
								bRc	= sysCSGReadTDInfo(1,dwCurDI-0xE1004020,Data(&shBaseUp));
							break;
						case 0xE1000033: //本日/月功率因数区段统计数据
						case 0xE1000034:
						case 0xE1000035:
						case 0xE1000036:
						case 0xE1004033:
						case 0xE1004034: //包括ABC
						case 0xE1004035:
						case 0xE1004036:
							if (0 == p->pnArray[wPn])
							{
							DWORD dwValue;
							DWORD dwCal = 0;
							BYTE byType = !!((dwCurDI>>8)&0xff);//0日1月
							BYTE byABCT = (BYTE)((dwCurDI&0xff) - 0x33);

								afnPoint.pDIE1000033 = (TCSG_E1000033 *)Data(&shBaseUp);
								for (byI = 0; byI < 10; byI++)
								{
									bRc = mpCSGReadPF(byType,byABCT,&dwValue,byI);
									if(bRc)
									{
										dwCal += dwValue;
									}
									DataofDB2CSGBCD(sizeof(T3Bytes),&afnPoint.pDIE1000033->VarTime[byI+1],&dwValue);
								}
								DataofDB2CSGBCD(sizeof(T3Bytes),&afnPoint.pDIE1000033->VarTime[0],&dwCal);
							}
							break;
						case 0xE100001B:
						case 0xE100401B:
							{//日月电流越限统计
								if (0 == p->pnArray[wPn])
									bRc = DIUnbalGet(dwCurDI,afnPoint,&shBaseUp,2,11);
							}
							break;
						case 0xE100001C:
						case 0xE100401C:
							{//日月电压越限统计
								if (0 == p->pnArray[wPn])
									bRc = DIUnbalGet(dwCurDI,afnPoint,&shBaseUp,3,12);		
							}
							break;
						case 0xE1000105:
							{//电压最大							
							DWORD dwValue;
							DWORD dwTime = 0;
								
								bRc = CSGReadUnbal(0,MTP_MM,3,&dwTime,&dwValue);
								DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
							break;
						case 0xE1000109:
							{//电流最大值							
							DWORD dwValue;
							DWORD dwTime = 0;
								
								bRc = CSGReadUnbal(0,MTP_MM,2,&dwTime,&dwValue);
								DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
						case 0xE1000205:
							{//电压最小							
							DWORD dwValue;
							DWORD dwTime = 0;
								
								bRc = CSGReadUnbal(0,MTP_MM,5,&dwTime,&dwValue);
								DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
							break;
						case 0xE1000209:
							{//电流最小 							
							DWORD dwValue;
							DWORD dwTime = 0;
								
								bRc = CSGReadUnbal(0,MTP_MM,4,&dwTime,&dwValue);
								DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
						case 0xE1000305:
							{//电压平均							
								DWORD dwValue;
								DWORD dwTime = 0;
								
								bRc = CSGReadUnbal(0,MTP_STA,16,&dwTime,&dwValue);
								DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
							break;
						case 0xE1000309:
							{//电流平均 							
								DWORD dwValue;
								DWORD dwTime = 0;
								
								bRc = CSGReadUnbal(0,MTP_STA,15,&dwTime,&dwValue);
								DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
							break;
						case 0x02800008://时钟电池电压(内部)
							if(p->pnArray[wPn]==0)//终端测量点
							{
								DWORD dwValue = 0;
								bRc = sys_ReadAI(2,&dwValue);
								if(bRc)
									DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&dwValue);
							}
							else
								bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
							break;
						default:
							break;
						}//switch

						if ((dwCurDI >= 0x00000000) && (dwCurDI <= 0x000AFF00))
						{//电能数据
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurEnergyData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if ((dwCurDI >= 0x00150000) && (dwCurDI <= 0x001E0000))
						{//A相电能
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurEnergyData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if ((dwCurDI >= 0x00290000) && (dwCurDI <= 0x00320000))
						{//B相电能
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurEnergyData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if ((dwCurDI >= 0x003D0000) && (dwCurDI <= 0x00460000))
						{//C相电能
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurEnergyData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if ((dwCurDI >= 0x01010000) && (dwCurDI <= 0x0104FF00))
						{//需量数据
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurXLData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if ((dwCurDI >=0x04000501)&&(dwCurDI <= 0x04000507))
						{//电表状态字
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurMeterSW(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if (((dwCurDI >= 0x02010100) && (dwCurDI <= 0x0208FF00))
							||(dwCurDI == 0x02800001)||(dwCurDI == 0x02800002))
						{//遥测数据
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetCurYC(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}	
						else if ((dwCurDI == 0xE1000003) || (dwCurDI == 0xE1000004))
						{//读电表配置
#if(CSG_PROVINCE == _CGS_GUIZHOU_)
							bRc = bDirectGetData(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#else
							bRc	= GetMetCfg(p->pnArray[wPn],dwCurDI,Data(&shBaseUp));
#endif
						}
						else if(((dwCurDI >= 0x020A0100)
								&&(dwCurDI <= 0x020A0113))
								||((dwCurDI >= 0x020A0200)
								&&(dwCurDI <= 0x020A0213))
								||((dwCurDI >= 0x020A0300)
								&&(dwCurDI <= 0x020A0313))
								||((dwCurDI >= 0x020B0100)
								&&(dwCurDI <= 0x020B0113))
								||((dwCurDI >= 0x020B0200)
								&&(dwCurDI <= 0x020B0213))
								||((dwCurDI >= 0x020B0300)
								&&(dwCurDI <= 0x020B0313)))
						{//谐波含有量(最多到19次)
						BYTE vcType = (BYTE)((dwCurDI>>16)&0xff);
						BYTE byPType = (BYTE)((dwCurDI>>8)&0xff);
						BYTE xbType = (BYTE)(dwCurDI&0xff);
						long lvalue;

							if(0 == xbType)
							{//总
								bRc = mpReadXB(p->pnArray[wPn],(byPType-1)+(vcType-0x0A)*3,&lvalue);
								if (bRc)
								{
									DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&lvalue);
								}
							}
							else
							{
								bRc = mpReadXB(p->pnArray[wPn],(byPType-1)+(vcType-0x0A)*3+12+(xbType-2)*12,&lvalue);
								if(bRc)
								{
									DataofDB2CSGBCD(sizeof(WORD),Data(&shBaseUp),&lvalue);
								}
							}						
						}
						MoveNext( &shBaseUp, AT_AFN_0C, dwCurDI );//上行帧滚动
						if(!bRc)
							byEDC++;
					}//for(byI);
#ifdef		CSG_WORK
					if(byEDC >= byDISetsCnt)
					{//测量点所有数据均无效,回退
						MovePrev(&shBaseUp,AT_AFN_0D,tmpDUId.dwDI);
						if (HaveRate(tmpDUId.dwDI))
						{
							MovePrev(&shBaseUp,ATE_RATECNT,UNLIGAL_DI);
						}
						MovePrev(&shBaseUp,ATE_UNIT_ID,UNLIGAL_DI);
					}
#endif
				}//for(wPn);
			}//if(GetRealDIandCnt)
			else
			{//如果数据标识不存在
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					AllDeny(&shBaseUp);
					AddTail( pAfnBaseDwn, &shBaseUp );
					return;
				}
				continue;
			}
		} while (HaveData(&shBaseDwn));
		if (NoData(&shBaseUp))
		{
			AllDeny(&shBaseUp);
		}else
		AddTail( pAfnBaseDwn, &shBaseUp );
		return;
	}//if(SmockWriteAFNup)	
}
////////////////////////////////////////////
//	函 数 名 : bDirectGetData
//	函数功能 : 立即采集电能表数据
//	处理过程 : 
//	备    注 : 用于主站立即抄表模式
//	作    者 : 张顺
//	时    间 : 2019年10月15日
//	返 回 值 : TRUE 收到合法数据 其他情况均返回FALSE
//	参数说明 : wMPNo 测量点号  dwDI数据标识 pBuf数据缓冲区指针
////////////////////////////////////////////
BOOL bDirectGetData(WORD wMPNo,DWORD dwDI,HPARA pBuf)
{
BYTE *pData = NULL;
BOOL bRc;

	bRc = FALSE;
	if (TRUE == mp_IsValid(wMPNo))
	{
		pData = (BYTE *)pBuf;
		bRc = bDirectReadData(wMPNo,dwDI,pData);
	}
	return bRc;
}
#endif
