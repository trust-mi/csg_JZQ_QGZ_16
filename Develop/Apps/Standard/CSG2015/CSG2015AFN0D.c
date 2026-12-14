///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0D.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
/*	历史记录 :
zd  2015年9月30日 修改终端默认抄表密度
*/
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
#define AFN_DeclareTDW0(start)			\
		{(start)+0x0,sizeof(DWORD)},	\
		{(start)+0x1,sizeof(DWORD)},	\
		{(start)+0x2,sizeof(DWORD)},	\
		{(start)+0x3,sizeof(DWORD)},	\
		{(start)+0x4,sizeof(DWORD)},	\
		{(start)+0xff,DI_SETS(0,0x1,5)}
#define AFN_DeclareTDW1(start)			\
		{(start)+0x0,sizeof(DWORD)},	\
		{(start)+0x100,sizeof(DWORD)},	\
		{(start)+0x200,sizeof(DWORD)},	\
		{(start)+0x300,sizeof(DWORD)},	\
		{(start)+0x400,sizeof(DWORD)},	\
		{(start)+0xff00,DI_SETS(0,0x100,5)}
#define AFN_DeclareXL(DI)				\
		{(DI),sizeof(TCSG_05060900)}
#define AFN_DeclareTXL0(start)			\
		{(start)+0x0,sizeof(TCSG_05060900)},	\
		{(start)+0x1,sizeof(TCSG_05060900)},	\
		{(start)+0x2,sizeof(TCSG_05060900)},	\
		{(start)+0x3,sizeof(TCSG_05060900)},	\
		{(start)+0x4,sizeof(TCSG_05060900)},	\
		{(start)+0xff,DI_SETS(0,0x1,5)}
#define AFN_DeclareTXL1(start)			\
		{(start)+0x0,sizeof(TCSG_05060900)},	\
		{(start)+0x100,sizeof(TCSG_05060900)},	\
		{(start)+0x200,sizeof(TCSG_05060900)},	\
		{(start)+0x300,sizeof(TCSG_05060900)},	\
		{(start)+0x400,sizeof(TCSG_05060900)},	\
		{(start)+0xff00,DI_SETS(0,0x100,5)}
#define AFN_DeclareTW(start)			\
		AFN_DeclareW(start+0),			\
		AFN_DeclareW(start+2),			\
		AFN_DeclareW(start+3),			\
		AFN_DeclareW(start+4),			\
		AFN_DeclareW(start+5),			\
		AFN_DeclareW(start+6),			\
		AFN_DeclareW(start+7),			\
		AFN_DeclareW(start+8),			\
		AFN_DeclareW(start+9),			\
		AFN_DeclareW(start+10),			\
		AFN_DeclareW(start+11),			\
		AFN_DeclareW(start+12),			\
		AFN_DeclareW(start+13),			\
		AFN_DeclareW(start+14),			\
		AFN_DeclareW(start+15),			\
		AFN_DeclareW(start+16),			\
		AFN_DeclareW(start+17),			\
		AFN_DeclareW(start+18),			\
		AFN_DeclareW(start+19),			\
		AFN_DeclareW(start+20),			\
		AFN_DeclareW(start+21),			\
		{(start)+0xff,DI_SETS(0,0x1,21)}
extern const TDI2Size afn0CDI2Size[];
extern const TDI2Size afnComDI2Size[] ;
const TDI2Size afn0DCurvDI2Size[] = {
	{0x06100101,2},//A相电压,2字节XXX.X
	{0x06100102,2},//B相电压,2字节XXX.X
	{0x06100103,2},//C相电压,2字节XXX.X
	{0x061001ff,6},//电压曲线数据块,6字节

	{0x06100201,3},//A相电流，3字节XXX.XXX
	{0x06100202,3},//B相电流，3字节XXX.XXX
	{0x06100203,3},//C相电流，3字节XXX.XXX
	{0x061002ff,9},//电流曲线数据块，9字节

	{0x06100300,3},//总有功功率，3字节XX.XXXX
	{0x06100301,3},//A相有功功率，3字节XX.XXXX
	{0x06100302,3},//B相有功功率，3字节XX.XXXX
	{0x06100303,3},//C相有功功率，3字节XX.XXXX
	{0x061003ff,12},//有功功率曲线数据块，12字节

	{0x06100400,3},//总无功功率，3字节XX.XXXX
	{0x06100401,3},//A相无功功率，3字节XX.XXXX
	{0x06100402,3},//B相无功功率，3字节XX.XXXX
	{0x06100403,3},//C相无功功率，3字节XX.XXXX
	{0x061004ff,12},//无功功率曲线数据块，12字节

	{0x06100500,2},//总功率因数，2字节X.XXX
	{0x06100501,2},//A功率因数，2字节X.XXX
	{0x06100502,2},//B功率因数，2字节X.XXX
	{0x06100503,2},//C功率因数，2字节X.XXX
	{0x061005ff,8},//功率因数数据块，8字节

	{0x06100601,4},//正向有功总电能，4字节XXXXXX.XX
	{0x06100602,4},//反向有功总电能，4字节XXXXXX.XX
	{0x06100603,4},//组合无功1总电能，4字节XXXXXX.XX
	{0x06100604,4},//组合无功2总电能，4字节XXXXXX.XX
	{0x061006ff,16},//有功、无功曲线总电能数据块，16字节

	{0x06100701,4},//第一象限无功总电能，4字节XXXXXX.XX
	{0x06100702,4},//第二象限无功总电能，4字节XXXXXX.XX
	{0x06100703,4},//第三象限无功总电能，4字节XXXXXX.XX
	{0x06100704,4},//第四象限无功总电能，4字节XXXXXX.XX
	{0x061007ff,16},//四象限无功曲线数据块，16字节

	{0x06100801,3},//当前有功需量，3字节XX.XXXX
	{0x06100802,3},//当前无功需量，3字节XX.XXXX
	{0x061008ff,6},//当前需量曲线数据块，6字节
	{UNLIGAL_DI,0}
};
const TDI2Size afn0DDayDI2Size[] = {
	//历史日数据 C3 

	AFN_DeclareTDW0(0x05060000),
	AFN_DeclareTDW0(0x05060100),
	AFN_DeclareTDW0(0x05060200),
	AFN_DeclareTDW0(0x05060300),
	AFN_DeclareTDW0(0x05060400),
	AFN_DeclareTDW0(0x05060500),
	AFN_DeclareTDW0(0x05060600),
	AFN_DeclareTDW0(0x05060700),
	AFN_DeclareTDW0(0x05060800),

	AFN_DeclareTXL0(0x05060900),
	AFN_DeclareTXL0(0x05060A00),
	AFN_DeclareTXL0(0x05060B00),
	AFN_DeclareTXL0(0x05060C00),
	{0xE1008010,sizeof(TCSG_E1008010)},
	{0xE1008011,sizeof(TCSG_E1008010)},
	{0xE1008012,sizeof(TCSG_E1008010)},
	{0xE1008013,sizeof(TCSG_E1008010)},
	{0xE1008014,sizeof(TCSG_E1008014)},
	{0xE1008015,sizeof(TCSG_E1008015)},
	{0xE1008016,sizeof(TCSG_E1008015)},
	{0xE1008017,sizeof(TCSG_E1008015)},
	{0xE1008018,sizeof(TCSG_E1008018)},
	{0xE1008019,sizeof(TCSG_E1008018)},
	{0xE100801A,sizeof(TCSG_E100801A)},
	{0xE100801B,sizeof(TCSG_E100801B)},
	{0xE100801C,sizeof(TCSG_E100801B)},
	{0xE100801D,sizeof(TCSG_E100801B)},
	{0xE1008020,sizeof(TCSG_E1008020)},
	{0xE1008021,sizeof(TCSG_E1008021)},
	{0xE1008022,sizeof(TCSG_E1008021)},
	{0xE1008023,sizeof(TCSG_E1008021)},
	{0xE1008024,sizeof(TCSG_E1008021)},
	{0xE1008025,sizeof(TCSG_E1008025)},
	{0xE1008026,sizeof(TCSG_E1008025)},
	{0xE1008027,sizeof(TCSG_E1008025)},
	{0xE1008028,sizeof(TCSG_E1008028)},
	{0xE1008029,sizeof(TCSG_E1008028)},
	{0xE100802A,sizeof(TCSG_E1008028)},
	AFN_Declare3B(0xE1008030),
	AFN_Declare3B(0xE1008031),
#if(0)
	{0xE1008040,sizeof(TCSG_E1008040)},
	{0xE1008041,sizeof(TCSG_E1008041)},
	{0xE1008042,sizeof(TCSG_E1008042)},
#endif
	{0xE1008043,sizeof(TCSG_E1008043)},
	{0xE1008044,sizeof(TCSG_E1008043)},
	{0xE1008045,sizeof(TCSG_E1008043)},
	{0xE1008046,sizeof(TCSG_E1008043)},
	AFN_DeclareTW(0xE1008100),
	AFN_DeclareTW(0xE1008200),
	AFN_DeclareTW(0xE1008300),
	AFN_DeclareTW(0xE1008400),
	AFN_DeclareTW(0xE1008500),
	AFN_DeclareTW(0xE1008600),
	AFN_DeclareTW(0xE1008700),
	AFN_DeclareTW(0xE1008800),
	AFN_DeclareTW(0xE1008900),
	AFN_DeclareTW(0xE1008A00),
	AFN_DeclareTW(0xE1008B00),
	AFN_DeclareTW(0xE1008C00),
	
	AFN_DeclareTW(0xE1009000),
	AFN_DeclareTW(0xE1009100),
	AFN_DeclareTW(0xE1009200),
	AFN_DeclareTW(0xE1009300),
	AFN_DeclareTW(0xE1009400),
	AFN_DeclareTW(0xE1009500),
	AFN_DeclareTW(0xE1009600),
	AFN_DeclareTW(0xE1009700),
	AFN_DeclareTW(0xE1009800),
	AFN_DeclareTW(0xE1009900),
	AFN_DeclareTW(0xE1009A00),
	AFN_DeclareTW(0xE1009B00),
	AFN_DeclareTW(0xE1009C00),
	AFN_DeclareTW(0xE1009C20),

	{0xE100A000,sizeof(TCSG_E100A000)},
	{0xE100A00C,sizeof(TCSG_E100A00C)},
	{0xE100A101,sizeof(TCSG_E100A101)},
	{0xE100A112,sizeof(TCSG_E100A112)},
	{UNLIGAL_DI,0}
};
const TDI2Size afn0DMonDI2Size[] = {
	//历史月数据 C4
	AFN_DeclareTDW1(0x00000001),
	AFN_DeclareTDW1(0x00010001),
	AFN_DeclareTDW1(0x00020001),
	AFN_DeclareTDW1(0x00030001),
	AFN_DeclareTDW1(0x00040001),
	AFN_DeclareTDW1(0x00050001),
	AFN_DeclareTDW1(0x00060001),
	AFN_DeclareTDW1(0x00070001),
	AFN_DeclareTDW1(0x00080001),
	AFN_DeclareTDW1(0x00090001),
	AFN_DeclareTDW1(0x000A0001),

	AFN_DeclareDW(0x00800001),
	AFN_DeclareDW(0x00810001),
	AFN_DeclareDW(0x00820001),
	AFN_DeclareDW(0x00830001),
	AFN_DeclareDW(0x00840001),
	AFN_DeclareDW(0x00850001),
	AFN_DeclareDW(0x00860001),

	AFN_DeclareDW(0x00150001),
	AFN_DeclareDW(0x00160001),
	AFN_DeclareDW(0x00170001),
	AFN_DeclareDW(0x00180001),
	AFN_DeclareDW(0x00190001),
	AFN_DeclareDW(0x001A0001),
	AFN_DeclareDW(0x001B0001),
	AFN_DeclareDW(0x001C0001),
	AFN_DeclareDW(0x001D0001),
	AFN_DeclareDW(0x001E0001),
	AFN_DeclareDW(0x00940001),
	AFN_DeclareDW(0x00950001),
	AFN_DeclareDW(0x00960001),
	AFN_DeclareDW(0x00970001),
	AFN_DeclareDW(0x00980001),
	AFN_DeclareDW(0x00990001),
	AFN_DeclareDW(0x009A0001),

	AFN_DeclareDW(0x00290001),
	AFN_DeclareDW(0x002A0001),
	AFN_DeclareDW(0x002B0001),
	AFN_DeclareDW(0x002C0001),
	AFN_DeclareDW(0x002E0001),
	AFN_DeclareDW(0x002F0001),
	AFN_DeclareDW(0x00300001),
	AFN_DeclareDW(0x00310001),
	AFN_DeclareDW(0x00320001),
	AFN_DeclareDW(0x00A80001),
	AFN_DeclareDW(0x00A90001),
	AFN_DeclareDW(0x00AA0001),
	AFN_DeclareDW(0x00AB0001),
	AFN_DeclareDW(0x00AC0001),
	AFN_DeclareDW(0x00AD0001),
	AFN_DeclareDW(0x003D0001),
	AFN_DeclareDW(0x003E0001),
	AFN_DeclareDW(0x003F0001),
	AFN_DeclareDW(0x00400001),
	AFN_DeclareDW(0x00410001),
	AFN_DeclareDW(0x00420001),
	AFN_DeclareDW(0x00430001),
	AFN_DeclareDW(0x00440001),
	AFN_DeclareDW(0x00450001),
	AFN_DeclareDW(0x00460001),
	AFN_DeclareDW(0x00BC0001),
	AFN_DeclareDW(0x00BD0001),
	AFN_DeclareDW(0x00BE0001),
	AFN_DeclareDW(0x00BF0001),
	AFN_DeclareDW(0x00C00001),
	AFN_DeclareDW(0x00C10001),
	AFN_DeclareDW(0x00C20001),

	AFN_DeclareTXL1(0x01010001),
	AFN_DeclareTXL1(0x01020001),
	AFN_DeclareTXL1(0x01030001),
	AFN_DeclareTXL1(0x01040001),
	AFN_DeclareTXL1(0x01050001),
	AFN_DeclareTXL1(0x01060001),
	AFN_DeclareTXL1(0x01070001),
	AFN_DeclareTXL1(0x01080001),
	AFN_DeclareTXL1(0x01090001),
	AFN_DeclareTXL1(0x010A0001),

	AFN_DeclareXL(0x01150001),
	AFN_DeclareXL(0x01160001),
	AFN_DeclareXL(0x01170001),
	AFN_DeclareXL(0x01180001),
	AFN_DeclareXL(0x01190001),
	AFN_DeclareXL(0x011A0001),
	AFN_DeclareXL(0x011C0001),
	AFN_DeclareXL(0x011D0001),
	AFN_DeclareXL(0x011E0001),
	AFN_DeclareXL(0x01290001),
	AFN_DeclareXL(0x012A0001),
	AFN_DeclareXL(0x012B0001),
	AFN_DeclareXL(0x012E0001),
	AFN_DeclareXL(0x012F0001),
	AFN_DeclareXL(0x01300001),
	AFN_DeclareXL(0x01310001),
	AFN_DeclareXL(0x01320001),
	AFN_DeclareXL(0x013D0001),
	AFN_DeclareXL(0x013E0001),
	AFN_DeclareXL(0x013F0001),
	AFN_DeclareXL(0x01400001),
	AFN_DeclareXL(0x01410001),
	AFN_DeclareXL(0x01420001),
	AFN_DeclareXL(0x01430001),
	AFN_DeclareXL(0x01440001),
	AFN_DeclareXL(0x01450001),
	AFN_DeclareXL(0x01460001),
	{0xE100C010,sizeof(TCSG_E100C010)},
	{0xE100C011,sizeof(TCSG_E100C010)},
	{0xE100C012,sizeof(TCSG_E100C010)},
	{0xE100C013,sizeof(TCSG_E100C010)},
	{0xE100C014,sizeof(TCSG_E100C014)},
	{0xE100C015,sizeof(TCSG_E100C015)},
	{0xE100C016,sizeof(TCSG_E100C015)},
	{0xE100C017,sizeof(TCSG_E100C015)},
	{0xE100C018,sizeof(TCSG_E100C018)},
	{0xE100C019,sizeof(TCSG_E100C018)},
	{0xE100C01A,sizeof(TCSG_E100C01A)},
	{0xE100C01B,sizeof(TCSG_E100C01B)},
	{0xE100C01C,sizeof(TCSG_E100C01B)},
	{0xE100C01D,sizeof(TCSG_E100C01B)},
	{0xE100C020,sizeof(TCSG_E100C020)},
	{0xE100C021,sizeof(TCSG_E100C021)},
	{0xE100C022,sizeof(TCSG_E100C021)},
	{0xE100C023,sizeof(TCSG_E100C021)},
	{0xE100C024,sizeof(TCSG_E100C021)},
	{0xE100C025,sizeof(TCSG_E100C025)},
	{0xE100C026,sizeof(TCSG_E100C025)},
	{0xE100C027,sizeof(TCSG_E100C025)},
	{0xE100C028,sizeof(TCSG_E100C028)},
	{0xE100C029,sizeof(TCSG_E100C028)},
	{0xE100C02A,sizeof(TCSG_E100C028)},
	AFN_Declare3B(0xE100C030),
	AFN_Declare3B(0xE100C031),
	{0xE100C040,sizeof(TCSG_E100C040)},
	{0xE100C041,sizeof(TCSG_E100C041)},
	{0xE100C042,sizeof(TCSG_E100C042)},
	{0xE100C043,sizeof(TCSG_E100C043)},
	{0xE100C044,sizeof(TCSG_E100C043)},
	{0xE100C045,sizeof(TCSG_E100C043)},
	{0xE100C046,sizeof(TCSG_E100C043)},

	AFN_DeclareTW(0xE100C100),
	AFN_DeclareTW(0xE100C200),
	AFN_DeclareTW(0xE100C300),
	AFN_DeclareTW(0xE100C400),
	AFN_DeclareTW(0xE100C500),
	AFN_DeclareTW(0xE100C600),
	AFN_DeclareTW(0xE100C700),
	AFN_DeclareTW(0xE100C800),
	AFN_DeclareTW(0xE100C900),
	AFN_DeclareTW(0xE100CA00),
	AFN_DeclareTW(0xE100CB00),
	AFN_DeclareTW(0xE100CC00),
	
	AFN_DeclareTW(0xE100D000),
	AFN_DeclareTW(0xE100D100),
	AFN_DeclareTW(0xE100D200),
	AFN_DeclareTW(0xE100D300),
	AFN_DeclareTW(0xE100D400),
	AFN_DeclareTW(0xE100D500),
	AFN_DeclareTW(0xE100D600),
	AFN_DeclareTW(0xE100D700),
	AFN_DeclareTW(0xE100D800),
	AFN_DeclareTW(0xE100D900),
	AFN_DeclareTW(0xE100DA00),
	AFN_DeclareTW(0xE100DB00),
	AFN_DeclareTW(0xE100DB20),
	{UNLIGAL_DI,0}
};
extern const TDI2Size afnComDI2Size[];
extern BOOL mpReadMetDiffInfo(WORD wMPNo,DWORD *dwValue);

void MoveNextAfn0D( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn0DDISize( pShBase, dwDI) );
}
void MovePreAfn0D( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor - GetAfn0DDISize( pShBase, dwDI) );
}

void DealAfn0D(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG_DTField		 *pDTFiled;			//数据时间数据密度域
TCSG2015	*p = (TCSG2015*)GethApp();
WORD wMPCnt,wDIInc;						//测量点总个数和时间戳个数,时间戳循环变量，时间戳个数							
TCSG_DATA_UNIT_ID tmpDUId;				//存储的临时的测量点信息和数据标识
TDI2Size		  *pFirstDI2Size;		//加上数据集子项后的DI
BYTE byDISetsCnt;
TCSG_LoopInfo  loopGetInfo;				
								

	
	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0D ))
	{
		return;	
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0D, pAfnBaseDwn ) )
	{
		
		do 
		{	//获取实际的DI和当前数据标识集合中的DI个数用于循环解析	
			tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);
			if( (GetRealDIandCnt(afn0CDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt,&wDIInc )
				||GetRealDIandCnt(afnComDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt ,&wDIInc)
				||GetRealDIandCnt(afn0DDayDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt,&wDIInc )
				||GetRealDIandCnt(afn0DMonDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt ,&wDIInc)
				||GetRealDIandCnt(afn0DCurvDI2Size, tmpDUId.dwDI,&pFirstDI2Size,&byDISetsCnt ,&wDIInc))				
				&&(0!=(wMPCnt=(WORD)GetCurpns(&shBaseDwn,p->pnArray))))//获取测量点个数
			{
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					AllDeny(&shBaseUp);
					return;
				}
				//记录时间数据密度等信息
				pDTFiled = (TCSG_DTField*)Data(&shBaseDwn);
#if(CSG_PROVINCE != _CGS_GUIZHOU_)
/*				CSG_DTToTimeYYMDHm(&pDTFiled->StartTime,&QTime,TD12);
				TimeMOne(0,pDTFiled->byDataDensity-4,&QTime);
				CSG_DTToTimeYYMDHm(&pDTFiled->StartTime,&QTime,TD21);
				CSG_DTToTimeYYMDHm(&pDTFiled->Deadline,&QTime,TD12);
				TimeMOne(0,pDTFiled->byDataDensity-4,&QTime);
				CSG_DTToTimeYYMDHm(&pDTFiled->Deadline,&QTime,TD21);*/
#endif
				//数据密度如果为默认，终端上传有效数据，且不带时间(华立处理方式)
				if(!MoveNext(&shBaseDwn,ATE_DTFIELD,0))
				{
					AllDeny(&shBaseUp);
					return;
				}
				//初始化loopGetInfo结构体
				loopGetInfo.at = AT_AFN_0D;
				loopGetInfo.byDISetsCnt = byDISetsCnt;
				loopGetInfo.combinType = PNDI;
				loopGetInfo.pDTFiled = pDTFiled;
				loopGetInfo.pnArray = p->pnArray;
				loopGetInfo.tmpDI = tmpDUId.dwDI;
				loopGetInfo.wMPCnt = wMPCnt;
				loopGetInfo.pFirstDI2Size = pFirstDI2Size;

				if(!LoopGetDataByTime(pAfnBaseDwn,
					&shBaseUp,&loopGetInfo))
				{
					AllDeny(&shBaseUp);
					return;
				}

			}//if(GetRealDIandCnt)
			else
			{//如果数据标识不存在
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 )||
					!MoveNext(&shBaseDwn,ATE_DTFIELD,0))
				{
					AllDeny(&shBaseUp);
					return;
				}
				continue;
			}
		} while (HaveData(&shBaseDwn));	
		if (NoData(&shBaseUp))
		{//当前无数据说明应该回复全否认
			AllDeny(&shBaseUp);
			return;
		}
		//加尾即可
		AddTail( pAfnBaseDwn, &shBaseUp );
		return;
	}//if(SmockWriteAFNup)	
}
 static BOOL CSGFrzReadUnbal(BYTE byDMType,BYTE byType,TTime *pTime,
							DWORD dwNo,DWORD *pData,DWORD *pSecs)
 {
 BOOL bRc = FALSE;
 TMM2 mm;

	if(MTP_MM == byType)	
	{
		if (0 == byDMType)
		{//日
			bRc =  sys_ReadDStaMM(byType,pTime,dwNo,(BYTE*)&mm);
		}
		else
		{//月
			bRc =  sys_ReadMStaMM(byType,pTime,dwNo,(BYTE*)&mm);
		}
		*pSecs = mm.dwTime;
		*pData = mm.dwVal;
	}
	else
	{
		if (0 == byDMType)
		{//日
			bRc =  sys_ReadDStaMM(byType,pTime,dwNo,(BYTE *)pData);
		}
		else
		{//月
			bRc =  sys_ReadMStaMM(byType,pTime,dwNo,(BYTE *)pData);
		}
	}
	return bRc;
 }
//0正有、5反有、10正无、15反无、20, 25, 30, 35 一~四象限  
//40 A相正有、41 B相正有、42 C相正有 43 A相反有、44 B相反有、45 C相反有
//46 A相正无、47 B相正无、48 C相正无 49 A相反无、50 B相反无、51 C相反无
//52 铜损、53 铁损 55_59 组合有功，60~64-正向视在电能 65~69-反向向视在电能
static BOOL IsHaveErrData(BYTE *pData,BYTE byCheckNum)
{
BYTE byI;
DWORD dwData;

	for (byI=0;byI<byCheckNum;byI++)
	{
		memcpy(&dwData,&pData[byI*4],sizeof(DWORD));
		if ((dwData == 0x94967295)||(dwData == 0x80000001))
		{
			memset(&pData[0],0xFF,sizeof(DWORD)*byCheckNum);
			return FALSE;
		}
	}
	return TRUE;
}

static BOOL GetFrzData(char cType,WORD wMPNo,DWORD dwPoint,TTime *pTQuery,BYTE *pData)
{
BYTE byMSepFlag = (BYTE)((dwPoint&0xff000000)>>24);
BYTE byTag;
BOOL bRc=FALSE;
TTime Time;
DWORD dwDD,dwTmp;
TXL XL;
long nYC;
long lTmp;
TCSG_POINT afnDIPtr;
	
	if (cType == 'D')
	{//日
		if((dwPoint >= 0x05060000) && (dwPoint <= 0x05060004))
		{//组合有功
			bRc	= mpReadDData(wMPNo,MTP_CI,pTQuery,55+(dwPoint&0xf),&dwDD);			
		}
		else if((dwPoint >= 0x05060100) && (dwPoint <= 0x05060104))
		{//正向有功
			bRc	= mpReadDData(wMPNo,MTP_CI,pTQuery,0+(dwPoint&0xf),&dwDD);
		}
		else if((dwPoint >= 0x05060200) && (dwPoint <= 0x05060204))
		{//反向有功
			bRc	= mpReadDData(wMPNo,MTP_CI,pTQuery,5+(dwPoint&0xf),&dwDD);
		}
		else if((dwPoint >= 0x05060300) && (dwPoint <= 0x05060304))
		{//正向无功1
			bRc	= mpReadDData(wMPNo,MTP_CI,pTQuery,10+(dwPoint&0xf),&dwDD);
		}
		else if((dwPoint >= 0x05060400) && (dwPoint <= 0x05060404))
		{//正向无功2
			bRc	= mpReadDData(wMPNo,MTP_CI,pTQuery,15+(dwPoint&0xf),&dwDD);
		}
		else if ((dwPoint >= 0x05060500) && (dwPoint <= 0x05060804))
		{//一~四象限无功
			bRc	= mpReadDData(wMPNo,MTP_CI,pTQuery,5*((BYTE)(dwPoint>>8)-1)+(dwPoint&0xf),&dwDD);
		}
//..add by zsm for 日冻结需量
		else if ((dwPoint >= 0x05060900) && (dwPoint <= 0x05060904))
		{//正向有功需量
			bRc	= mpReadDData(wMPNo,MTP_XL,pTQuery,0+(dwPoint&0xf),(DWORD*)&XL);
		}
		else if ((dwPoint >= 0x05060A00) && (dwPoint <= 0x05060A04))
		{
			bRc	= mpReadDData(wMPNo,MTP_XL,pTQuery,5+(dwPoint&0xf),(DWORD*)&XL);
		}
		else if ((dwPoint >= 0x05060B00) && (dwPoint <= 0x05060B04))
		{
			bRc	= mpReadDData(wMPNo,MTP_XL,pTQuery,10+(dwPoint&0xf),(DWORD*)&XL);
		}
		else if ((dwPoint >= 0x05060C00) && (dwPoint <= 0x05060C04))
		{
			bRc	= mpReadDData(wMPNo,MTP_XL,pTQuery,15+(dwPoint&0xf),(DWORD*)&XL);
		}
//..add end
		else if((dwPoint >= 0xE1008010) && (dwPoint <= 0xE1008013))
		{//日电压合格率统计数据
			bRc	= mpCSGReadHisDHg(wMPNo,pTQuery,(dwPoint-0xE1008010),pData);
			return bRc;
		}
		else if((dwPoint == 0xE1008030) || (dwPoint == 0xE1008031))
		{//停电总次数、停电时间
			if(wMPNo == 0)
				bRc	= sysCSGReadHisDTD(pTQuery,(dwPoint-0xE1008030),pData);
			return bRc;
		}
		else if (dwPoint == 0xE1008020)//日电流不平衡度
		{
			if (0 == wMPNo)
			{
			DWORD dwSecs = 0;
			DWORD dwValue = 0;
			TTime theTime;

				afnDIPtr.pDIE1008020 = (TCSG_E1008020 *)pData;
				bRc = CSGFrzReadUnbal(0,MTP_MM,pTQuery,2,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008020->wMaxCUnb,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE1008020->tMaxMDhm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(0,MTP_MM,pTQuery,4,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008020->wMinCUnb,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE1008020->tMinMDhm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(0,MTP_STA,pTQuery,15,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008020->wAvgCUnb,&dwValue);
				}
				bRc = CSGFrzReadUnbal(0,MTP_MM,pTQuery,6,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008020->wAvgCUnb95,&dwValue);
				}
				return bRc;
			}
		}
		else if (dwPoint == 0xE1008021)
		{//电压不平衡
			if (0 == wMPNo)
			{
				DWORD dwTotal=0,dwUPTime=0,dwSecs;
				DWORD dwValue;
				TTime theTime;
				
				afnDIPtr.pDIE1008021 = (TCSG_E1008021 *)pData;
				bRc = CSGFrzReadUnbal(0,MTP_STA,pTQuery,14,&dwTotal,&dwSecs);
				if(bRc)
				{//检测累计时间
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008021->wVMTime,&dwTotal);
				}
				bRc = CSGFrzReadUnbal(0,MTP_STA,pTQuery,12,&dwUPTime,&dwSecs);
				if(dwTotal)
				{
					if(dwUPTime>=dwTotal)
						dwUPTime = dwTotal;
					dwValue = (dwTotal - dwUPTime)*10000/dwTotal;//合格率
					DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE1008021->VQRate,&dwValue);
					dwValue = (dwUPTime*10000)/dwTotal;//越上限率
					DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE1008021->VORate,&dwValue);
				}
				if(bRc)
				{//越上限累计时间
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008021->wVUTime,&dwUPTime);
				}
				bRc = CSGFrzReadUnbal(0,MTP_MM,pTQuery,3,&dwValue,&dwSecs);
				if(bRc)
				{//最大值及发生时间
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008021->wVMaxRate,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE1008021->tMaxMDHm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(0,MTP_MM,pTQuery,5,&dwValue,&dwSecs);
				if(bRc)
				{//最小值及发生时间
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008021->wVMinRate,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE1008021->tMinMDHm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(0,MTP_STA,pTQuery,16,&dwValue,&dwSecs);
				if(bRc)
				{//平均值
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008021->wVAvg,&dwValue);
				}
				bRc = CSGFrzReadUnbal(0,MTP_MM,pTQuery,7,&dwValue,&dwSecs);
				if(bRc)
				{//95%概率值
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008021->wV95,&dwValue);
				}
				return bRc;
			}
		}
		else if(((dwPoint >= 0xE1008043)
			&&(dwPoint <= 0xE1008046)))
		{//功率因数区段统计数据
			if(0 == wMPNo)
			{
				DWORD dwValue[10] = {0};
				DWORD dwCal = 0;
				BYTE byI;
				BYTE byType = ((0xff&(dwPoint >> 8)) == 0x80)?0x01:0x02;			//日、月

				afnDIPtr.pDIE1008043  = (TCSG_E1008043 *)pData;
				if(byType == 0x01)
				bRc = sys_ReadDStaMM(MTP_PF,pTQuery,dwPoint-0xE1008043,(BYTE*)dwValue);
				else
					bRc = sys_ReadMStaMM(MTP_PF,pTQuery,dwPoint-0xE100C043,(BYTE*)dwValue);
				if(bRc)
				{
					for (byI = 0; byI < 10; byI++)
					{
						dwCal += dwValue[byI];
						DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE1008043->VarTime[byI+1],&dwValue[byI]);
					}
					DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE1008043->VarTime[0],&dwCal);
				}
				return bRc;
			}
		}
		else if((dwPoint >= 0xE1008100)&&(dwPoint <= 0xE1008613))
		{//谐波统计数据
		BYTE byABC = LHBYTE(dwPoint)&0x0F;
		BYTE byXBNo = LLBYTE(dwPoint);
		TMM2 dwXBValue;

			if(0 == wMPNo)
			{
				if(byXBNo<=19)
				{
					afnDIPtr.pDIE1008100 = (TCSG_E1008100 *)pData;
					bRc	= mpReadDData(wMPNo,MTP_XBMM,pTQuery, (byABC>3?(byABC-4):(byABC+2))+(byXBNo==0?0:(byXBNo-1))*6,&dwXBValue);
					if(bRc)
					{
						DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE1008100->wXBData,&dwXBValue.dwVal);
					}
				}
			}
			return bRc;
		}
		else if (dwPoint == 0xE100A000)
		{
			afnDIPtr.pDIE100A000  = (TCSG_E100A000 *)pData;
			if( mpReadLostPowerData(wMPNo,pTQuery,28,&dwDD))
			{
				afnDIPtr.pDIE100A000->LostPowerCnt.by3Bytes[0] = LLBYTE(dwDD);
				afnDIPtr.pDIE100A000->LostPowerCnt.by3Bytes[1] = LHBYTE(dwDD);
				afnDIPtr.pDIE100A000->LostPowerCnt.by3Bytes[2] = HLBYTE(dwDD);
			}
			return bRc;
		}
		else if (dwPoint == 0xE100A00C)
		{
			afnDIPtr.pDIE100A00C  = (TCSG_E100A00C *)pData;
			if( mpReadLostPowerData(wMPNo,pTQuery,31,&dwDD))
			{
				afnDIPtr.pDIE100A00C->LostPowerTotalTime.by3Bytes[0] = LLBYTE(dwDD);
				afnDIPtr.pDIE100A00C->LostPowerTotalTime.by3Bytes[1] = LHBYTE(dwDD);
				afnDIPtr.pDIE100A00C->LostPowerTotalTime.by3Bytes[2] = HLBYTE(dwDD);
			}
			return bRc;
		}
		else if (dwPoint == 0xE100A101)
		{
			afnDIPtr.pDIE100A101  = (TCSG_E100A101 *)pData;
			if( mpReadLostPowerData(wMPNo,pTQuery,29,&dwDD))
			{
				memset(&Time,0,sizeof(TTime));
				Sec2Time(dwDD,&Time);
				CSG_DTToTimeSmHDMY(&afnDIPtr.pDIE100A101->LostPowerHappenTime,&Time,TD21);
			}
			return bRc;
		}
		else if (dwPoint == 0xE100A112)
		{
			afnDIPtr.pDIE100A112  = (TCSG_E100A112 *)pData;
			if( mpReadLostPowerData(wMPNo,pTQuery,30,&dwDD))
			{
				memset(&Time,0,sizeof(TTime));
				Sec2Time(dwDD,&Time);
				CSG_DTToTimeSmHDMY(&afnDIPtr.pDIE100A112->LostPowerOverTime,&Time,TD21);
			}
			return bRc;
		}
		if((dwPoint >= 0x05060900) && (dwPoint <= 0x05060C04))//..日冻结需量
		{
			if(bRc)
			{
				pData[0]	= Bin2Bcd(XL.Time.Min);
				pData[1]	= Bin2Bcd(XL.Time.Hour);
				pData[2]	= Bin2Bcd(XL.Time.Day);
				pData[3]	= Bin2Bcd(XL.Time.Mon);
				pData[4]	= Bin2Bcd((BYTE)(XL.Time.wYear%100));
				dwTmp		= DWBin2Bcd(XL.dwValue);
				pData[5]	= LLBYTE(dwTmp);
				pData[6]	= LHBYTE(dwTmp);
				pData[7]	= HLBYTE(dwTmp);
				return TRUE;
			}
		}
		if(bRc)
		{
			pData[3] = 0x00;
			if ((DWORD)(dwPoint&0x05060300) == 0x05060300)
			{	
				lTmp = (long)dwDD;
				lTmp /= 10;
				if (lTmp < 0)
				{
					dwDD = (DWORD)(0 - lTmp);
					pData[3] = 0x80;
				}
				else
					dwDD = (DWORD)lTmp;
			}
			else if ((DWORD)(dwPoint&0x05060400) == 0x05060400)
			{
				lTmp = (long)dwDD;
				lTmp /= 10;
				if (lTmp < 0)
				{
					dwDD = (DWORD)(0 - lTmp);
					pData[3] = 0x80;
				}
				else
					dwDD = (DWORD)lTmp;
			}
			else			
				dwDD /= 10;
			
			dwDD = DWBin2Bcd(dwDD);
			pData[0] = LLBYTE(dwDD);
			pData[1] = LHBYTE(dwDD);
			pData[2] = HLBYTE(dwDD);
			pData[3] |= HHBYTE(dwDD);	
		}
		return bRc;
	}
	if (cType == 'M')
	{//月
		if (byMSepFlag == 0x00)
		{//电能
			if((dwPoint >=0x00000001) && (dwPoint <= 0X00000401))
			{//组合有功
				bRc	= mpReadMData(wMPNo,MTP_CI,pTQuery,55+((dwPoint>>8)&0xf),&dwDD);
			}
			if((dwPoint >=0x0010001) && (dwPoint <= 0X0010401))
			{//正向有功
				bRc	= mpReadMData(wMPNo,MTP_CI,pTQuery,0+((dwPoint>>8)&0xf),&dwDD);
			}
			if((dwPoint >=0x0020001) && (dwPoint <= 0X0020401))
			{//反向有功
				bRc	= mpReadMData(wMPNo,MTP_CI,pTQuery,5+((dwPoint>>8)&0xf),&dwDD);
			}
			if((dwPoint >=0x0030001) && (dwPoint <= 0X0030401))
			{//正向无功
				bRc	= mpReadMData(wMPNo,MTP_CI,pTQuery,10+((dwPoint>>8)&0xf),&dwDD);
			}
			if((dwPoint >=0x0040001) && (dwPoint <= 0X0040401))
			{//反向无功
				bRc	= mpReadMData(wMPNo,MTP_CI,pTQuery,15+((dwPoint>>8)&0xf),&dwDD);
			}
			if((dwPoint >=0x0050001) && (dwPoint <= 0X0080401))
			{//1~4象限无功
				bRc	= mpReadMData(wMPNo,MTP_CI,pTQuery,5*((BYTE)(dwPoint>>16)-1)+((dwPoint>>8)&0xf),&dwDD);
			}
			if(bRc)
			{
				pData[3] = 0x00;
				if ((DWORD)(dwPoint&0x00030001) == 0x00030001)
				{	
					lTmp = (long)dwDD;
					lTmp /= 10;
					if (lTmp < 0)
					{
						dwDD = (DWORD)(0 - lTmp);
						pData[3] = 0x80;
					}
					else
						dwDD = (DWORD)lTmp;
				}
				else if ((DWORD)(dwPoint&0x00040001) == 0x00040001)
				{
					lTmp = (long)dwDD;
					lTmp /= 10;
					if (lTmp < 0)
					{
						dwDD = (DWORD)(0 - lTmp);
						pData[3] = 0x80;
					}
					else
						dwDD = (DWORD)lTmp;
				}
				else			
					dwDD /= 10;
				
				dwDD = DWBin2Bcd(dwDD);
				pData[0] = LLBYTE(dwDD);
				pData[1] = LHBYTE(dwDD);
				pData[2] = HLBYTE(dwDD);
				pData[3] |= HHBYTE(dwDD);
				return TRUE;
			}
		}
		if (byMSepFlag == 0x01)
		{//需量		
			if((dwPoint >=0x01010001) && (dwPoint <= 0X01010401))
			{//正向有功需量
				bRc	= mpReadMData(wMPNo,MTP_XL,pTQuery,0+((dwPoint>>8)&0xf),(DWORD*)&XL);
			}
			if((dwPoint >=0x01020001) && (dwPoint <= 0X01020401))
			{//反向有功需量
				bRc	= mpReadMData(wMPNo,MTP_XL,pTQuery,5+((dwPoint>>8)&0xf),(DWORD*)&XL);
			}
			if((dwPoint >=0x01030001) && (dwPoint <= 0X01030401))
			{//正向无功需量
				bRc	= mpReadMData(wMPNo,MTP_XL,pTQuery,10+((dwPoint>>8)&0xf),(DWORD*)&XL);
			}
			if((dwPoint >=0x01040001) && (dwPoint <= 0X01040401))
			{//反向无功需量
				bRc	= mpReadMData(wMPNo,MTP_XL,pTQuery,15+((dwPoint>>8)&0xf),(DWORD*)&XL);
			}			
			if(bRc)
			{
				pData[0]	= Bin2Bcd(XL.Time.Min);
				pData[1]	= Bin2Bcd(XL.Time.Hour);
				pData[2]	= Bin2Bcd(XL.Time.Day);
				pData[3]	= Bin2Bcd(XL.Time.Mon);
				pData[4]	= Bin2Bcd((BYTE)(XL.Time.wYear%100));
				dwTmp		= DWBin2Bcd(XL.dwValue);
				pData[5]	= LLBYTE(dwTmp);
				pData[6]	= LHBYTE(dwTmp);
				pData[7]	= HLBYTE(dwTmp);
				return TRUE;
			}
		}
		else if((dwPoint >= 0xE100C010) && (dwPoint <= 0xE100C013))
		{//月电压合格率统计数据
			bRc	= mpCSGReadHisMHg(wMPNo,pTQuery,(dwPoint-0xE100C010),pData);
			return bRc;
		}
		else if((dwPoint == 0xE100C030) || (dwPoint == 0xE100C031))
		{//停电总次数、停电时间
			if(wMPNo == 0)
				bRc	= sysCSGReadHisMTD(pTQuery,(dwPoint-0xE100C030),pData);
			return bRc;
		}	
		else if (dwPoint == 0xE100C020)
		{//月电流不平衡
			//0日最小信号强度及发生时间，1日最大信号强度及发生时间 
			//2~3电流/电压不平衡度最大 4~5电流/电压不平衡度最小 6~7电流、电压不平衡度95%概率值 //8~13 电流/电压零序、正序、负序最大值、电流/电压14~19 零序、正序、负序最小值
			//0供电时间，1复位次数，2月电控跳闸次数
			//3购电控跳闸次数，4--功控跳闸次数，5遥控跳闸次数
			//6停电时间、7停电次数,8日流量统计,9登录次数，10掉线次数
			//11-12电流/电压不平衡越限累计时间 13~14电流/电压不平衡运行时间 15~16电流/电压不平衡度平均值,//(17~19 零序、正序、负序平均值)
			if (0 == wMPNo)
			{
			DWORD dwSecs;
			DWORD dwValue;
			TTime theTime;
				
				afnDIPtr.pDIE100C020 = (TCSG_E1008020 *)pData;
				bRc = CSGFrzReadUnbal(1,MTP_MM,pTQuery,2,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C020->wMaxCUnb,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE100C020->tMaxMDhm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(1,MTP_MM,pTQuery,4,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C020->wMinCUnb,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE100C020->tMinMDhm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(1,MTP_STA,pTQuery,15,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C020->wAvgCUnb,&dwValue);
				}
				bRc = CSGFrzReadUnbal(1,MTP_MM,pTQuery,6,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C020->wAvgCUnb95,&dwValue);
				}
				return bRc;
			}
		}
		else if (dwPoint == 0xE100C021)
		{//月电压不平衡
			if (0 == wMPNo)
			{
			DWORD dwSecs,dwTotal=0,dwUPTime=0;
			DWORD dwValue;
			TTime theTime;
				
				afnDIPtr.pDIE100C021 = (TCSG_E100C021 *)pData;
				bRc = CSGFrzReadUnbal(1,MTP_STA,pTQuery,14,&dwTotal,&dwSecs);
				if(bRc)
				{//监测时间 
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C021->wVMTime,&dwTotal);
				}
				bRc = CSGFrzReadUnbal(1,MTP_STA,pTQuery,12,&dwUPTime,&dwSecs);
				if(dwTotal)
				{
					if(dwUPTime>=dwTotal)
						dwUPTime = dwTotal;
					dwValue = (dwTotal - dwUPTime)*10000/dwTotal;//合格率
					DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE100C021->VQRate,&dwValue);
					dwValue = (dwUPTime*10000)/dwTotal;//越上限率
					DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE100C021->VORate,&dwValue);
				}				
				if(bRc)
				{//电压不平衡
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C021->wVUTime,&dwUPTime);
				}
				bRc = CSGFrzReadUnbal(1,MTP_MM,pTQuery,1,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C021->wVMaxRate,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE100C021->tMaxMDHm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(1,MTP_MM,pTQuery,3,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C021->wVMinRate,&dwValue);
					Sec2Time(dwSecs,&theTime);
					CSG_DTToTimeMDHm(&afnDIPtr.pDIE100C021->tMinMDHm,&theTime,TD21);
				}
				bRc = CSGFrzReadUnbal(1,MTP_STA,pTQuery,16,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C021->wVAvg,&dwValue);
				}
				bRc = CSGFrzReadUnbal(1,MTP_MM,pTQuery,5,&dwValue,&dwSecs);
				if(bRc)
				{
					DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C021->wV95,&dwValue);
				}
				return bRc;
			}
		}
		else if((dwPoint >= 0xE100C100)&&(dwPoint <= 0xE100C613))
		{//谐波统计数据
		BYTE byABC = LHBYTE(dwPoint)&0x0F;
		BYTE byXBNo = LLBYTE(dwPoint);
		TMM2 dwXBValue;

			if(0 == wMPNo)
			{
				if(byXBNo<=19)
				{
					afnDIPtr.pDIE100C100 = (TCSG_E100C100 *)pData;
					bRc	= mpReadMData(wMPNo,MTP_XBMM,pTQuery, (byABC>3?(byABC-4):(byABC+2))+(byXBNo==0?0:(byXBNo-1))*6,&dwXBValue);
					if(bRc)
					{
						DataofDB2CSGBCD(sizeof(WORD),&afnDIPtr.pDIE100C100->wXBData,&dwXBValue.dwVal);
					}
				}
			}
			return bRc;
		}
		else if((((dwPoint >= 0xE100C043)
			&&(dwPoint <= 0xE100C046))))
		{//功率因数区段统计数据
			if(0 == wMPNo)
			{
				DWORD dwValue[10] = {0};
				DWORD dwCal = 0;
				BYTE byI;
				BYTE byType = ((0xff&(dwPoint >> 8)) == 0x80)?0x01:0x02;			//日、月
				
				afnDIPtr.pDIE1008043  = (TCSG_E1008043 *)pData;
				if(byType == 0x01)
					bRc = sys_ReadDStaMM(MTP_PF,pTQuery,dwPoint-0xE1008043,(BYTE*)dwValue);
				else
					bRc = sys_ReadMStaMM(MTP_PF,pTQuery,dwPoint-0xE100C043,(BYTE*)dwValue);
				if(bRc)
				{
					for (byI = 0; byI < 10; byI++)
					{
						dwCal += dwValue[byI];
						DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE1008043->VarTime[byI+1],&dwValue[byI]);
					}
					DataofDB2CSGBCD(sizeof(T3Bytes),&afnDIPtr.pDIE1008043->VarTime[0],&dwCal);
				}
				return bRc;
			}
		}
	}
	
	//0~2A~C电压、3~5A~C电流、6~9总及A~C有、10~13无功率、14~17总及A~C功率因素、
	//18零序电流、19~21A~C电压相位角、22~24A~C电流相位角、25~28视在功率、29 频率~32 15分钟平均功率
	if (cType == 'Q')
	{//曲线数据
		if((dwPoint >=0x00010000) && (dwPoint <= 0x00010400))
		{//正有
			bRc =  mpReadHData(wMPNo,MTP_CI,pTQuery,0+((dwPoint>>8)&0xf),&dwDD);
		}
		if((dwPoint >=0x00020000) && (dwPoint <= 0x00020400))
		{//反有
			bRc =  mpReadHData(wMPNo,MTP_CI,pTQuery,5+((dwPoint>>8)&0xf),&dwDD);
		}
		if((dwPoint >=0x00030000) && (dwPoint <= 0x00040400))
		{//正无
			bRc =  mpReadHData(wMPNo,MTP_CI,pTQuery,10+((dwPoint>>8)&0xf),&dwDD);
		}
		if((dwPoint >=0x00040000) && (dwPoint <= 0x00040400))
		{//反无
			bRc =  mpReadHData(wMPNo,MTP_CI,pTQuery,15+((dwPoint>>8)&0xf),&dwDD);
		}
		if (bRc)
		{
			pData[3] = 0x00;
			if ((DWORD)(dwPoint&0x00030000) == 0x00030000)
			{	
				lTmp = (long)dwDD;
				lTmp /= 10;
				if (lTmp < 0)
				{
					dwDD = (DWORD)(0 - lTmp);
					pData[3] = 0x80;
				}
				else
					dwDD = (DWORD)lTmp;
			}
			else if ((DWORD)(dwPoint&0x00040000) == 0x00040000)
			{
				lTmp = (long)dwDD;
				lTmp /= 10;
				if (lTmp < 0)
				{
					dwDD = (DWORD)(0 - lTmp);
					pData[3] = 0x80;
				}
				else
					dwDD = (DWORD)lTmp;
			}
			else			
				dwDD /= 10;
			
			dwDD = DWBin2Bcd(dwDD);
			pData[0] = LLBYTE(dwDD);
			pData[1] = LHBYTE(dwDD);
			pData[2] = HLBYTE(dwDD);
			pData[3] |= HHBYTE(dwDD);
			return TRUE;
		}
		if((dwPoint >=0x02010100) && (dwPoint <= 0x02010300))
		{//电压
			bRc =  mpReadHData(wMPNo,MTP_AI,pTQuery,(((dwPoint>>8)&0xf) -1),(DWORD *)&nYC);
		}
		if(dwPoint ==0x02800002)
		{//频率
			bRc =  mpReadHData(wMPNo,MTP_AI,pTQuery,29,&nYC);
		}
		if (bRc)
		{
			dwTmp = nYC/10;
			DataofDB2CSGBCD(sizeof(WORD),pData,&dwTmp);
			return TRUE;
		}
		if((dwPoint >=0x02060000) && (dwPoint <= 0x02060300))
		{//功率因数
			bRc =  mpReadHData(wMPNo,MTP_AI,pTQuery,14+((dwPoint>>8)&0xf),&nYC);
		}
		if (bRc)
		{
			dwTmp = Long2CSGSignBcd(nYC,2,10);
			pData[0]= LLBYTE(dwTmp);
			pData[1]= LHBYTE(dwTmp);
			return TRUE;
		}
		if((dwPoint >=0x02020100) && (dwPoint <= 0x02020300))
		{//电流
			bRc =  mpReadHData(wMPNo,MTP_AI,pTQuery,2+((dwPoint>>8)&0xf),&nYC);
		}
		if((dwPoint >=0x02030000) && (dwPoint <= 0x02030300))
		{//有功功率
			bRc =  mpReadHData(wMPNo,MTP_AI,pTQuery,6+((dwPoint>>8)&0xf),&nYC);
		}
		if((dwPoint >=0x02040000) && (dwPoint <= 0x02040300))
		{//无功功率
			bRc =  mpReadHData(wMPNo,MTP_AI,pTQuery,10+((dwPoint>>8)&0xf),&nYC);
		}
		if (bRc)
		{
			dwTmp =  Long2CSGSignBcd(nYC,3,1);
			pData[0] = LLBYTE(dwTmp);
			pData[1] = LHBYTE(dwTmp);
			pData[2] = HLBYTE(dwTmp);
			return TRUE;
		}
		if(dwPoint == 0xE1009D00)
		{
			TSysCfg *pSysCfg=&gSysCfg;
			DWORD dwArrayTmp[3] = {0};
			DWORD dwDelay0 = pSysCfg->dwCommDelaySec;				//通信延时阈值
			DWORD dwDelay1 = 0;										//实际通信延时
			TTime T1={0},T2={0},T3={0};
			TCSG_E1009D00 *pData1 = (TCSG_E1009D00 *)pData;
			if(mpReadMetDiffInfo(wMPNo,dwArrayTmp))
			{
				bRc = DealMetDiffTime(pData1,dwArrayTmp);
				return bRc;
			}
		}
	}
	if(cType == 'q')//负荷曲线
	{
		if((dwPoint >= 0x06100101)&&(dwPoint <= 0x06100103))//电压
		{
			bRc = mpReadCurvData(wMPNo,MTP_AI,pTQuery,((dwPoint&0xf)-1),&dwTmp);
		}
		if((dwPoint >= 0x06100500)&&(dwPoint <= 0x06100503))//功率因数
		{
			bRc = mpReadCurvData(wMPNo,MTP_AI,pTQuery,((dwPoint&0xf)+14),&dwTmp);
		}
		if(bRc)
		{
			if(dwTmp&BIT31)
			{
				dwTmp = (DWORD)(0-dwTmp);
				DataofDB2CSGBCD(2,pData,&dwTmp);
				pData[1] |= BIT7;
			}
			else
				DataofDB2CSGBCD(2,pData,&dwTmp);
			return TRUE;
		}

		if((dwPoint >= 0x06100201)&&(dwPoint <= 0x06100203))//电流
		{
			bRc = mpReadCurvData(wMPNo,MTP_AI,pTQuery,((dwPoint&0xf)+2),&dwTmp);
		}
		if((dwPoint >= 0x06100300)&&(dwPoint <= 0x06100303))//有功功率
		{
			bRc = mpReadCurvData(wMPNo,MTP_AI,pTQuery,((dwPoint&0xf)+6),&dwTmp);
		}
		if((dwPoint >= 0x06100400)&&(dwPoint <= 0x06100403))//无功功率
		{
			bRc = mpReadCurvData(wMPNo,MTP_AI,pTQuery,((dwPoint&0xf)+10),&dwTmp);
		}
		if((dwPoint >= 0x06100801)&&(dwPoint <= 0x06100802))//需量
		{
			bRc = mpReadCurvData(wMPNo,MTP_AI,pTQuery,((dwPoint&0xf)+17),&dwTmp);
		}
		if(bRc)
		{
			if(dwTmp&BIT31)
			{
				dwTmp = (DWORD)(0-dwTmp);
				DataofDB2CSGBCD(3,pData,&dwTmp);
				pData[2] |= BIT7;
			}
			else
				DataofDB2CSGBCD(3,pData,&dwTmp);
			return TRUE;
		}

		if((dwPoint >= 0x06100601)&&(dwPoint <= 0x06100604))//电能
		{
			bRc = mpReadCurvData(wMPNo,MTP_CI,pTQuery,((dwPoint&0xf)-1)*5,&dwTmp);
		}
		if((dwPoint >= 0x06100701)&&(dwPoint <= 0x06100704))//四象限电能
		{
			bRc = mpReadCurvData(wMPNo,MTP_CI,pTQuery,((dwPoint&0xf)+3)*5,&dwTmp);
		}
		if(bRc)
		{
			if(dwTmp&BIT31)
			{
				dwTmp = (DWORD)(0-dwTmp);
				DataofDB2CSGBCD(4,pData,&dwTmp);
				pData[3] |= BIT7;
			}
			else
				DataofDB2CSGBCD(4,pData,&dwTmp);
			if (IsHaveErrData(&pData[0],1))
				return TRUE;
		}

		if(dwPoint == 0x061001ff)//电压曲线数据块
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,0,&dwTmp))
			{
				DataofDB2CSGBCD(2,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,1,&dwTmp))
			{
				DataofDB2CSGBCD(2,&pData[2],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,2,&dwTmp))
			{
				DataofDB2CSGBCD(2,&pData[4],&dwTmp);
				byTag |= BIT2;
			}
			if (byTag)
				return TRUE;
		}

		if(dwPoint == 0x061002ff)//电流曲线数据块
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,3,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[0],&dwTmp);
					pData[2] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,4,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[3],&dwTmp);
					pData[5] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[3],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,5,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[6],&dwTmp);
					pData[8] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[6],&dwTmp);
				byTag |= BIT2;
			}
			if (byTag)
				return TRUE;
		}

		if(dwPoint == 0x061003ff)//有功功率曲线数据块
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,6,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[0],&dwTmp);
					pData[2] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,7,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[3],&dwTmp);
					pData[5] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[3],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,8,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[6],&dwTmp);
					pData[8] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[6],&dwTmp);
				byTag |= BIT2;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,9,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[9],&dwTmp);
					pData[11] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[9],&dwTmp);
				byTag |= BIT3;
			}
			if (byTag)
				return TRUE;
		}

		if(dwPoint == 0x061004ff)//无功功率曲线数据块
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,10,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[0],&dwTmp);
					pData[2] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,11,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[3],&dwTmp);
					pData[5] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[3],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,12,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[6],&dwTmp);
					pData[8] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[6],&dwTmp);
				byTag |= BIT2;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,13,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(3,&pData[9],&dwTmp);
					pData[11] |= BIT7;
				}
				else
					DataofDB2CSGBCD(3,&pData[9],&dwTmp);
				byTag |= BIT3;
			}
			if (byTag)
				return TRUE;
		}

		if(dwPoint == 0x061005ff)//功率因数数据块
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,14,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(2,&pData[0],&dwTmp);
					pData[1] |= BIT7;
				}
				else
					DataofDB2CSGBCD(2,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,15,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(2,&pData[2],&dwTmp);
					pData[3] |= BIT7;
				}
				else
					DataofDB2CSGBCD(2,&pData[2],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,16,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(2,&pData[4],&dwTmp);
					pData[5] |= BIT7;
				}
				else
					DataofDB2CSGBCD(2,&pData[4],&dwTmp);
				byTag |= BIT2;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,17,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(2,&pData[6],&dwTmp);
					pData[7] |= BIT7;
				}
				else
					DataofDB2CSGBCD(2,&pData[6],&dwTmp);
				byTag |= BIT3;
			}
			if (byTag)
				return TRUE;
		}

		if(dwPoint == 0x061006ff)//有无功电能
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,0,&dwTmp))
			{
				DataofDB2CSGBCD(4,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,5,&dwTmp))
			{
				DataofDB2CSGBCD(4,&pData[4],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,10,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(4,&pData[8],&dwTmp);
					pData[11] |= BIT7;
				}
				else
					DataofDB2CSGBCD(4,&pData[8],&dwTmp);
				byTag |= BIT2;
			}
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,15,&dwTmp))
			{
				if(dwTmp&BIT31)
				{
					dwTmp = (DWORD)(0-dwTmp);
					DataofDB2CSGBCD(4,&pData[12],&dwTmp);
					pData[15] |= BIT7;
				}
				else
					DataofDB2CSGBCD(4,&pData[12],&dwTmp);
				byTag |= BIT3;
			}
			if (byTag && IsHaveErrData(&pData[0],4))
				return TRUE;
		}

		if(dwPoint == 0x061007ff)//四象限电能
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,20,&dwTmp))
			{
				DataofDB2CSGBCD(4,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,25,&dwTmp))
			{
				DataofDB2CSGBCD(4,&pData[4],&dwTmp);
				byTag |= BIT1;
			}
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,30,&dwTmp))
			{
				DataofDB2CSGBCD(4,&pData[8],&dwTmp);
				byTag |= BIT2;
			}
			if(mpReadCurvData(wMPNo,MTP_CI,pTQuery,35,&dwTmp))
			{
				DataofDB2CSGBCD(4,&pData[12],&dwTmp);
				byTag |= BIT3;
			}
			if (byTag && IsHaveErrData(&pData[0],4))
				return TRUE;
		}

		if(dwPoint == 0x061008ff)//需量曲线
		{
			byTag = 0;
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,18,&dwTmp))
			{
				DataofDB2CSGBCD(3,&pData[0],&dwTmp);
				byTag |= BIT0;
			}
			if(mpReadCurvData(wMPNo,MTP_AI,pTQuery,19,&dwTmp))
			{
				DataofDB2CSGBCD(3,&pData[3],&dwTmp);
				byTag |= BIT1;
			}
			if (byTag)
				return TRUE;
		}
	}
	return FALSE;
}

//获取日/月流量
static BOOL GetFrzRTUFlow(BYTE byType,TTime *pTime,void *pData)
{
	if (byType == 0x01)
	{//日数据数据
		return sys_ReadDStaMM(MTP_STA,pTime,8,pData);
	}
	else if (byType == 0x02)
	{
		return sys_ReadMStaMM(MTP_STA,pTime,8,pData);
	}	
	return FALSE;
}

//获取电表状态字
static void GetFrzMeterSW(BYTE byType,TTime*pTime,DWORD dwPoint,void* pData)
{
	
}
DWORD GetAfn0DDISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
DWORD dwRet;

	 dwRet = GetAfn0CDISize(pShBase,dwDI);
     if(0 == dwRet)
	 {
		dwRet = GetDISize(afn0DDayDI2Size,dwDI);
		if(dwRet!=0)
		{
			return dwRet;
		}
		dwRet = GetDISize(afn0DMonDI2Size,dwDI);
		if(dwRet!=0)
		{
			return dwRet;
		}
		return GetDISize(afn0DCurvDI2Size,dwDI);
	 }
	 return dwRet;
}



BOOL LoopGetDataByTime(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn,TCSG_DATA_SHELL_BASE *pShBaseUp,TCSG_LoopInfo *pLoopInfo)
{
BYTE byI;							//DI循环变量，DI总个数，
WORD wPn;							//测量点总个数
TTime	 tDwnS,tDwnE,tQuery,TimeUp;		//下行报文的开始时间和结束时间，以及查询的数据时间戳,数据库和上报用时间戳
DWORD    dwSMins,dwEMins,dwSMinsEx,dwEMinsEx;			//下行报文中的开始时间和结束时间分钟数									//用于判断的DI
DWORD	dwCurDI;					//加上数据集子项后的DI
TCSG_DateTimeYYMDHM		 *pUpDTTime;//时间（已经转换）用于查询
#ifdef CSG_AFN12_TIMESTAMP
TCSG_DateTimeYMDHm		  *pUpReportT;//时间用于上报
#endif
BOOL			 bRc	 = FALSE,bAlign;
WORD			 wErrCnt = 0;
WORD			 wMP_NoDataCnt = 0;
BYTE			 byClass = 0;		//BIT0日冻结、BIT1月冻结、0曲线
	
	CHECKPTR( pShBaseUp ,FALSE);
	CHECKPTR(pLoopInfo,FALSE);
	
	CSG_DTToTimeYYMDHm(&pLoopInfo->pDTFiled->StartTime,&tDwnS,TD12);
	dwSMinsEx = Time2Min(&tDwnS);
	CSG_DTToTimeYYMDHm(&pLoopInfo->pDTFiled->Deadline,&tDwnE,TD12);
	dwEMinsEx = Time2Min(&tDwnE);
	if(dwSMinsEx >= dwEMinsEx)
	{
		return FALSE;
	}
	//将查询时间指向下行报文的开始时间;
	for(wPn = 0 ; wPn < pLoopInfo->wMPCnt; wPn++)
	{
		if (AT_AFN_0D == pLoopInfo->at)
		{//此处可能分帧
			AddUnitID( pAfnBaseDwn, pShBaseUp,pLoopInfo->tmpDI, pLoopInfo->pnArray[wPn],
				GetAfn0DDISize( pShBaseUp, pLoopInfo->tmpDI));
			MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );									
		}
		wMP_NoDataCnt = 0;
		tQuery = tDwnS;
		dwSMins = dwSMinsEx;
		dwEMins = dwEMinsEx;
		//将时间点规整为与数据密度相同的点;
		bAlign = AlignTimeByDDE(&tQuery,dwSMins,dwEMins,pLoopInfo->pDTFiled->byDataDensity,pLoopInfo->at);
		while(dwSMins < dwEMins)
		{
			if (bAlign||(pLoopInfo->at != AT_AFN_0D))
			{
				if (AT_AFN_0D == pLoopInfo->at)
				{
					if (!CSGBufIsEnough(pShBaseUp,GetAfn0DDISize( pShBaseUp, pLoopInfo->tmpDI)))
					{
						StartNewFrame(pAfnBaseDwn,pShBaseUp);
						*(TCSG_DATA_UNIT_ID*)Data( pShBaseUp ) = GetDataUnitID(pLoopInfo->tmpDI, pLoopInfo->pnArray[wPn]);
						MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );	
					}								
				}
				else
					if (pLoopInfo->combinType == PNDI)
					{
						if(!CSGBufIsEnough(pShBaseUp,GetAfn0DDISize(NULL,pLoopInfo->dwNeedArrySize)))
						{//分帧前先把数据组数调整好:
							SetSelfTaskDataArr(pShBaseUp,pLoopInfo->wCurFrameSelfCnt);											//先修改当前组
							StartNewFrame(pAfnBaseDwn,pShBaseUp);																//切换到下一帧
							*(TCSG_DATA_UNIT_ID*)Data( pShBaseUp ) = GetDataUnitID(pLoopInfo->dwTaskNo,0);						//信息点和任务号
							MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );																			
							SetSelfDesDataHead(pShBaseUp,pLoopInfo->wNextFrameSelfCnt);											//下一帧的任务类型和数据组数
							*(TCSG_DATA_UNIT_ID*)Data( pShBaseUp ) = GetDataUnitID(pLoopInfo->tmpDI, pLoopInfo->pnArray[wPn]);	//当前帧第一个信息点和数据标识
							MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );
						}
						else
						{
							*(TCSG_DATA_UNIT_ID*)Data( pShBaseUp ) = GetDataUnitID(pLoopInfo->tmpDI, pLoopInfo->pnArray[wPn]);
							MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );
						}
					}
					else
					{
						//任务数据格式
						if(!CSGBufIsEnough(pShBaseUp,GetAfn0DDISize(NULL,pLoopInfo->tmpDI)))
						{//缓冲区满
							StartNewFrame(pAfnBaseDwn,pShBaseUp);
							*(TCSG_DATA_UNIT_ID*)Data( pShBaseUp ) = GetDataUnitID(pLoopInfo->dwTaskNo,0);		//信息点任务任务号
							MoveNext( pShBaseUp, ATE_UNIT_ID, 0 );	
							SetTaskDataHead(pShBaseUp);														
							SetDataUnitID((TCSG_DATA_UNIT_ID*)(Data(pShBaseUp)),0,pLoopInfo->pnArray[wPn]);		//实际只设置了测量点
							MoveNext(pShBaseUp,ATE_DA,0);
						}
					}
					
					if (HaveRate(pLoopInfo->tmpDI))
					{//费率个数的添加
						//F查询费率个数
						*(BYTE*)Data(pShBaseUp) = 0x04;
						MoveNext( pShBaseUp, ATE_RATECNT, 0 );
					}
					wErrCnt = 0;			
					for(byI = 0; byI < pLoopInfo->byDISetsCnt; byI++)
					{
						dwCurDI = pLoopInfo->pFirstDI2Size[byI].dwDI;
						if (((dwCurDI >= 0x05060000) && (dwCurDI <= 0x05060804))
							||((dwCurDI >= 0x04000501) && (dwCurDI <=0x04000507))
							||((dwCurDI >= 0xE1008010) && (dwCurDI <=0xE1008013))
							||(dwCurDI == 0xE1008030)//日停电总次数
							||(dwCurDI == 0xE1008031)//日停电时间
							||(dwCurDI == 0xE1008020)//日电流不平衡度
							||(dwCurDI == 0xE1008021)//日电压不平衡度
							||((dwCurDI >= 0xE1008043)&&(dwCurDI <= 0xE1008046))//功率因数区段
							||((dwCurDI >= 0xE1008100)&&(dwCurDI <= 0xE1008613))//谐波统计数据
							||((dwCurDI >= 0x05060900) && (dwCurDI <= 0x05060C04))//日冻结需量  zsm 20160508
							||(dwCurDI == 0xE100A000)//掉电总次数
							||(dwCurDI == 0xE100A00C)//掉电总次数
							||(dwCurDI == 0xE100A101)//(上1次)掉电发生时刻
							||(dwCurDI == 0xE100A112)//(上1次)掉电结束时刻
							)
						{//日冻结数据
							byClass = BIT0;
							bRc	= GetFrzData('D',pLoopInfo->pnArray[wPn],dwCurDI,&tQuery,Data(pShBaseUp));
						}
						else
						if(((dwCurDI >=0x00000001) && (dwCurDI <=0x00080401) && ((dwCurDI&0x000000FF) == 0x00000001))
							||((dwCurDI >=0x01010001) && (dwCurDI <=0x01080401))
							||((dwCurDI >= 0xE100C010) && (dwCurDI <=0xE100C013))
							||(dwCurDI == 0xE100C030)//月停电总次数
							||(dwCurDI == 0xE100C031)//月停电时间
							||(dwCurDI == 0xE100C020)//月电流不平衡统计数据
							||(dwCurDI == 0xE100C021)//月电压不平衡统计数据
							||((dwCurDI >= 0xE100C043)&&(dwCurDI <= 0xE100C046))//功率因数区段
							||((dwCurDI >= 0xE100C100)&&(dwCurDI <= 0xE100C613))//谐波统计数据
							)
						{//月冻结
							byClass = BIT1;
							bRc	= GetFrzData('M',pLoopInfo->pnArray[wPn],dwCurDI,&tQuery,Data(pShBaseUp));
						}
						else
						if (((dwCurDI >= 0x00010000) && (dwCurDI <= 0x000A0400 )  //..zsm 20160512 
							&&(((BYTE)dwCurDI&0xff)==0))
							||((dwCurDI >= 0x02010100) && (dwCurDI <= 0x02800001))
							||((dwCurDI >=0x02030000) && (dwCurDI <= 0x02030300))
							||((dwCurDI >=0x02040000) && (dwCurDI <= 0x02040300))
							||(dwCurDI ==0x02800002)
							||(dwCurDI == 0x00000000) 
							)
						{//曲线数据
							bRc =  GetFrzData('Q',pLoopInfo->pnArray[wPn],dwCurDI,&tQuery,Data(pShBaseUp));
						}
						else if(((dwCurDI >= 0x06100101)&&(dwCurDI <= 0x06100103))
							||(dwCurDI == 0x061001ff)
							||((dwCurDI >= 0x06100201)&&(dwCurDI <= 0x06100203))
							||(dwCurDI == 0x061002ff)
							||((dwCurDI >= 0x06100300)&&(dwCurDI <= 0x06100303))
							||(dwCurDI == 0x061003ff)
							||((dwCurDI >= 0x06100400)&&(dwCurDI <= 0x06100403))
							||(dwCurDI == 0x061004ff)
							||((dwCurDI >= 0x06100500)&&(dwCurDI <= 0x06100503))
							||(dwCurDI == 0x061005ff)
							||((dwCurDI >= 0x06100601)&&(dwCurDI <= 0x06100604))
							||(dwCurDI == 0x061006ff)
							||((dwCurDI >= 0x06100701)&&(dwCurDI <= 0x06100704))
							||(dwCurDI == 0x061007ff)
							||((dwCurDI >= 0x06100801)&&(dwCurDI <= 0x06100802))
							||(dwCurDI == 0x061008ff))
						{//表内负荷曲线数据
							bRc = GetFrzData('q',pLoopInfo->pnArray[wPn],dwCurDI,&tQuery,Data(pShBaseUp));
						}
						MoveNext( pShBaseUp, AT_AFN_0D, dwCurDI );//上行帧滚动
						if(!bRc)
						{
							wErrCnt++;
						}
					}//for(byI);
					
#ifdef CSG_WORK
					if ( wErrCnt >= pLoopInfo->byDISetsCnt )
					{//当前数不存在，测量点数据不存在点加1.
						wMP_NoDataCnt ++;
					}
#endif
					if(pLoopInfo->combinType == PNDI)
					{
#ifdef CSG_AFN12_TIMESTAMP
						if (pLoopInfo->at == AT_AFN_12)
						{
							pUpReportT = (TCSG_DateTimeYMDHm*)Data(pShBaseUp);
							CSG_DTToTimeYDMHm(pUpReportT,&tQuery,TD21);
							MoveNext(pShBaseUp,ATE_DTYMDHM,0);
						}
						if (pLoopInfo->at == AT_AFN_0D)
						{
#endif
							pUpDTTime = (TCSG_DateTimeYYMDHM*)Data(pShBaseUp);
							TimeUp = tQuery;
							CSG_DTToTimeYYMDHm(pUpDTTime,&TimeUp,TD21);
							MoveNext(pShBaseUp,ATE_DTIME,0);
#ifdef CSG_AFN12_TIMESTAMP
						}
#endif
					}
			}//(if( bAlign))//只有时间规整成功的情况下才能进行数据查询等操作。
			IncTime(&tQuery,pLoopInfo->pDTFiled,byClass);
			dwSMins = Time2Min(&tQuery);
		}//while(dwSMins <= dwEMins);
#ifdef CSG_WORK
		if(wMP_NoDataCnt >= CalcTTimesRetMins(pLoopInfo->pDTFiled,RETTIMES)
			&&(pLoopInfo->at != AT_AFN_12))
		{//当前测量点数据全部不存在回退时间戳和数据标识
		BYTE	byk;

			for (byk = 0 ; byk < wMP_NoDataCnt; byk++)
			{
				if (pLoopInfo->at == AT_AFN_0D)
				{
					MovePrev(pShBaseUp,ATE_DTIME,UNLIGAL_DI);
				}
				if (pLoopInfo->at == AT_AFN_12)
				{
					MovePrev(pShBaseUp,ATE_DTYMDHM,UNLIGAL_DI);
				}
				if (HaveRate(pLoopInfo->tmpDI))
				{//费率个数的添加
					//F查询费率个数 如果带费率个数也要把费率个数减掉。zsm  20160508
					MovePrev(pShBaseUp,ATE_RATECNT,UNLIGAL_DI);
				}
				MovePrev(pShBaseUp,AT_AFN_0D,pLoopInfo->tmpDI);
			}
			if(pLoopInfo->combinType == PNDI)
				MovePrev(pShBaseUp,ATE_UNIT_ID,UNLIGAL_DI);
		}
#else 
		if (NoData(pShBaseUp))
		{
			return FALSE;
		}
#endif
	}//for(wPn);
	return TRUE;
}

BOOL GetTaskData(WORD wPn,DWORD dwDI,TTime *pTime,TCSG_DATA_SHELL_BASE *pShBaseUp)
{
BOOL bRc = FALSE;
DWORD dwSize;

	CHECKPTR(pTime,FALSE);
	CHECKPTR(pShBaseUp,FALSE);
	dwSize = GetAfn0DDISize(pShBaseUp,dwDI);
	if (dwSize == 0)
		return FALSE;
	memset(Data(pShBaseUp),0xFF,dwSize);

	if (((dwDI >= 0x05060000) && (dwDI <= 0x05060804))
		||((dwDI >= 0x04000501) && (dwDI <= 0x04000507))
		||((dwDI >= 0xE1008010) && (dwDI <= 0xE1008013))
		||(dwDI == 0xE1008030)
		||(dwDI == 0xE1008031)
		||(dwDI == 0xE1008020)
		||(dwDI == 0xE1008021)
		||((dwDI >= 0xE1008043)&&(dwDI <= 0xE1008046))
		||((dwDI >= 0xE1008100)&&(dwDI <= 0xE1008613))
		||((dwDI >= 0x05060900) && (dwDI <= 0x05060C04))
		||(dwDI == 0xE100A000)
		||(dwDI == 0xE100A00C)
		||(dwDI == 0xE100A101)
		||(dwDI == 0xE100A112))
	{
		bRc = GetFrzData('D',wPn,dwDI,pTime,Data(pShBaseUp));
	}
	else if (((dwDI >= 0x00000001) && (dwDI <= 0x00080401) && ((dwDI&0x000000FF) == 0x00000001))
		||((dwDI >= 0x01010001) && (dwDI <= 0x01080401))
		||((dwDI >= 0xE100C010) && (dwDI <= 0xE100C013))
		||(dwDI == 0xE100C030)
		||(dwDI == 0xE100C031)
		||(dwDI == 0xE100C020)
		||(dwDI == 0xE100C021)
		||((dwDI >= 0xE100C043)&&(dwDI <= 0xE100C046))
		||((dwDI >= 0xE100C100)&&(dwDI <= 0xE100C613)))
	{
		bRc = GetFrzData('M',wPn,dwDI,pTime,Data(pShBaseUp));
	}
	else if (((dwDI >= 0x00010000) && (dwDI <= 0x000A0400) && (((BYTE)dwDI&0xff) == 0))
		||((dwDI >= 0x02010100) && (dwDI <= 0x02800001))
		||((dwDI >= 0x02030000) && (dwDI <= 0x02030300))
		||((dwDI >= 0x02040000) && (dwDI <= 0x02040300))
		||(dwDI == 0x02800002)
		||(dwDI == 0x00000000))
	{
		bRc = GetFrzData('Q',wPn,dwDI,pTime,Data(pShBaseUp));
	}
	else if (((dwDI >= 0x06100101) && (dwDI <= 0x06100103))
		||(dwDI == 0x061001FF)
		||((dwDI >= 0x06100201) && (dwDI <= 0x06100203))
		||(dwDI == 0x061002FF)
		||((dwDI >= 0x06100300) && (dwDI <= 0x06100303))
		||(dwDI == 0x061003FF)
		||((dwDI >= 0x06100400) && (dwDI <= 0x06100403))
		||(dwDI == 0x061004FF)
		||((dwDI >= 0x06100500) && (dwDI <= 0x06100503))
		||(dwDI == 0x061005FF)
		||((dwDI >= 0x06100601) && (dwDI <= 0x06100604))
		||(dwDI == 0x061006FF)
		||((dwDI >= 0x06100701) && (dwDI <= 0x06100704))
		||(dwDI == 0x061007FF)
		||((dwDI >= 0x06100801) && (dwDI <= 0x06100802))
		||(dwDI == 0x061008FF))
	{
		bRc = GetFrzData('q',wPn,dwDI,pTime,Data(pShBaseUp));
	}

	MoveNext(pShBaseUp,AT_AFN_0D,dwDI);
	return bRc;
}
#endif
