///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN04.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
/*	历史记录 :
zd 2015年9月29日 增加终端电量清零标识OxEFFFFFFF、增加终端组合统计标识的设置
YBJ 2015年9月29日 修改终端对时接口、修改终端月流量单位、修改差动规则参数数据类型

*//////////////////////////////////////////////////////////////
#include "CSG2015.h"	
#if(MD_CSG2015 == YES)
#define			MAX_DEAL_RESULT				128
const TDI2Size afn04DI2Size[] = {
	{0xE0000100,sizeof(TCSG_E0000100)},		//数据的定义必须按顺序定义
	{0xE0000101,sizeof(TCSG_E0000101)},
	{0xE0000102,sizeof(TCSG_E0000102)},
	{0xE0000103,sizeof(TCSG_E0000103)},
	{0xE0000104,sizeof(TCSG_E0000104)},
	{0xE0000105,sizeof(TCSG_E0000105)},
	{0xE0000106,sizeof(TCSG_E0000106)},
	{0xE0000107,sizeof(TCSG_E0000107)},
	{0xE0000108,sizeof(TCSG_E0000108)},
	{0xE0000109,sizeof(TCSG_E0000109)},
	{0xE000010A,sizeof(TCSG_E000010A)},
	{0xE000010B,sizeof(BYTE)},				//压缩方式
	{0xE000010F,DI_SETS(0,0x1,12)},			//对于数据集大小为DI_SETS标识，方便程序的处理
	{0xE0000120,sizeof(TCSG_E0000120)},
	{0xE0000121,sizeof(TCSG_E0000121)},
	{0xE0000122,sizeof(TCSG_E0000122)},
	{0xE0000123,sizeof(TCSG_E0000123)},
	{0xE0000124,sizeof(TCSG_E0000124)},
	{0xE0000125,sizeof(TCSG_E0000125)},
	{0xE0000126,sizeof(TCSG_E0000126)},
	{0xE0000127,sizeof(TCSG_E0000127)},
	{0xE000012F,DI_SETS(0,0x1,8)},
	{0xE0000130,sizeof(TCSG_E0000130)},
	{0xE0000131,sizeof(TCSG_E0000131)},
	{0xE0000134,sizeof(TCSG_E0000134)},
	{0xE0000140,sizeof(TCSG_E0000140)},
	{0xE0000150,sizeof(TCSG_E0000150)},
	{0xE0000151,sizeof(TCSG_E0000151)},
	{0xE0000152,sizeof(TCSG_E0000152)},

	{0xE0000160,sizeof(TCSG_E0000160)},
	{0xE0000161,sizeof(TCSG_E0000161)},
	{0xE0000162,sizeof(TCSG_E0000162)},
	{0xE0000163,sizeof(TCSG_E0000163)},

	{0xE0000180,sizeof(TCSG_E0000180)},
	{0xE0000181,sizeof(TCSG_E0000181)},
	{0xE0000182,sizeof(TCSG_E0000182)},
	{0xE0000183,sizeof(TCSG_E0000183)},
	{0xE0000184,sizeof(TCSG_E0000184)},
	{0xE0000185,sizeof(TCSG_E0000185)},
	{0xE0000186,sizeof(TCSG_E0000186)},
	{0xE0000187,sizeof(TCSG_E0000187)},
	{0xE0000188,sizeof(TCSG_E0000188)},
	{0xE0000189,sizeof(TCSG_E0000189)},
	{0xE000018A,sizeof(TCSG_E000018A)},
	{0xE000018B,sizeof(TCSG_E000018B)},
	{0xE000018C,sizeof(TCSG_E000018C)},
	{0xE000018F,DI_SETS(0,0x1,13)},
	{0xE0000200,sizeof(TCSG_E0000200)},
	{0xE0000201,sizeof(TCSG_E0000201)},
	{0xE0000202,sizeof(TCSG_E0000202)},
	{0xE0000203,sizeof(TCSG_E0000203)},
	{0xE0000204,sizeof(TCSG_E0000204)},
	{0xE0000205,sizeof(TCSG_E0000205)},
	{0xE0000206,sizeof(TCSG_E0000206)},
	{0xE0000207,sizeof(TCSG_E0000207)},
	{0xE0000208,sizeof(TCSG_E0000208)},
	{0xE0000209,sizeof(TCSG_E0000209)},
	{0xE000020A,sizeof(TCSG_E000020A)},
	{0xE000020B,sizeof(TCSG_E000020B)},
	{0xE000020C,sizeof(TCSG_E000020C)},
	{0xE000020D,sizeof(TCSG_E000020D)},
	{0xE000020E,sizeof(TCSG_E000020E)},
	{0xE000020F,sizeof(TCSG_E000020F)},
	{0xE0000210,sizeof(TCSG_E0000210)},
	{0xE0000211,sizeof(TCSG_E0000211)},
	{0xE0000212,sizeof(TCSG_E0000212)},
	{0xE0000213,sizeof(TCSG_E0000213)},
	{0xE0000214,sizeof(TCSG_E0000214)},
	{0xE0000215,sizeof(TCSG_E0000215)},
	{0xE0000216,sizeof(TCSG_E0000216)},
	{0xE0000217,sizeof(TCSG_E0000217)},
	{0xE0000218,sizeof(TCSG_E0000218)},
	{0xE0000219,sizeof(TCSG_E0000219)},
	{0xE000021A,sizeof(TCSG_E000021A)},
	{0xE000021B,sizeof(TCSG_E000021B)},
	{0xE000021C,sizeof(TCSG_E000021C)},
	{0xE000021D,sizeof(TCSG_E000021D)},
	{0xE000021E,sizeof(TCSG_E000021E)},
	{0xE000021F,sizeof(TCSG_E000021F)},
	{0xE0000220,sizeof(TCSG_E0000220)},
	{0xE0000221,sizeof(TCSG_E0000221)},
	{0xE00002FE,sizeof(TCSG_E00002FE)},
	{0xE0000300,sizeof(TCSG_E0000300)},
	{0xE0000400,sizeof(TCSG_E0000400)},
	{0xE0000500,sizeof(TCSG_E0000500)},
	{0xE00005FE,sizeof(TCSG_E00005FE)},
	{0xE0000600,sizeof(TCSG_E0000600)},
	{0xE00006FE,sizeof(TCSG_E00006FE)},
	{0xE0000700,sizeof(TCSG_E0000700)},
	{0xE00007FE,sizeof(TCSG_E00007FE)},
	{0xE0000800,sizeof(TCSG_E0000800)},
	{0xE00008FE,sizeof(TCSG_E00008FE)},
	{0xE0000900,sizeof(TCSG_E0000900)},
	{0xE0000A20,sizeof(TCSG_E0000A20)},
	{0xE0000A21,sizeof(TCSG_E0000A21)},
	{0xE0000A22,sizeof(TCSG_E0000A22)},
	{0xE0000A23,sizeof(TCSG_E0000A23)},
	{0xE0000A24,sizeof(TCSG_E0000A24)},
	{0xE0000A25,sizeof(TCSG_E0000A25)},
	{0xE0000A26,sizeof(TCSG_E0000A26)},
	//版本参数
	{0xE0000B00,sizeof(TCSG_E0000B00)},
	{0xE0000B01,sizeof(TCSG_E0000B01)},
	{0xE0000B02,sizeof(TCSG_E0000B02)},
	{0xE0000B04,sizeof(TCSG_E0000B04)},
	//负荷管理参数
	{0xE0000C40,sizeof(TCSG_E0000C40)},
	{0xE0000C50,sizeof(TCSG_E0000C50)},
	{0xE0000C60,sizeof(TCSG_E0000C60)},
	{0xE0000C61,sizeof(TCSG_E0000C61)},
	{0xE0000C62,sizeof(TCSG_E0000C62)},
	{0xE0000C63,sizeof(TCSG_E0000C63)},
	{0xE0000C64,sizeof(TCSG_E0000C64)},
	{0xE0000C65,sizeof(TCSG_E0000C65)},
	{0xE0000C66,sizeof(TCSG_E0000C66)},
	{0xE0000C67,sizeof(TCSG_E0000C67)},
	{0xE0000C68,sizeof(TCSG_E0000C68)},
	{0xE0000C69,sizeof(TCSG_E0000C69)},
	{0xE0000C6A,sizeof(TCSG_E0000C6A)},
	{0xE0000C6B,sizeof(TCSG_E0000C6B)},
	{0xE0000C6C,sizeof(TCSG_E0000C6C)},
	{0xE0000C6D,sizeof(TCSG_E0000C6D)},
	{0xE0000C70,sizeof(TCSG_E0000C70)},
	{0xE0000C71,sizeof(TCSG_E0000C71)},

	{0xE0000D00,sizeof(TCSG_E0000D00)},
	{0xE0000D01,sizeof(TCSG_E0000D01)},
	{0xE0000D02,sizeof(TCSG_E0000D01)},
	{0xE0000D03,sizeof(TCSG_E0000D01)},
	{0xE0000D04,sizeof(TCSG_E0000D01)},
	{0xE0000D05,sizeof(TCSG_E0000D01)},
	{0xE0000D06,sizeof(TCSG_E0000D01)},
	{0xE0000D07,sizeof(TCSG_E0000D01)},
	{0xE0000D08,sizeof(TCSG_E0000D01)},
	{0xE0000D09,sizeof(TCSG_E0000D09)},
	{0xE0000D0F,DI_SETS(0,0x1,10)},
	{0xE0000D10,sizeof(TCSG_E0000D10)},
	{0xE0000D11,sizeof(TCSG_E0000D11)},
	{0xE0000D12,sizeof(TCSG_E0000D11)},
	{0xE0000D13,sizeof(TCSG_E0000D11)},
	{0xE0000D14,sizeof(TCSG_E0000D11)},
	{0xE0000D15,sizeof(TCSG_E0000D11)},
	{0xE0000D16,sizeof(TCSG_E0000D11)},
	{0xE0000D17,sizeof(TCSG_E0000D11)},
	{0xE0000D18,sizeof(TCSG_E0000D11)},
	{0xE0000D19,sizeof(TCSG_E0000D19)},
	{0xE0000D1F,DI_SETS(0,0x1,10)},
	{0xE0000D20,sizeof(TCSG_E0000D20)},
	{0xE0000D21,sizeof(TCSG_E0000D21)},
	{0xE0000D22,sizeof(TCSG_E0000D21)},
	{0xE0000D23,sizeof(TCSG_E0000D21)},
	{0xE0000D24,sizeof(TCSG_E0000D21)},
	{0xE0000D25,sizeof(TCSG_E0000D21)},
	{0xE0000D26,sizeof(TCSG_E0000D21)},
	{0xE0000D27,sizeof(TCSG_E0000D21)},
	{0xE0000D28,sizeof(TCSG_E0000D21)},
	{0xE0000D29,sizeof(TCSG_E0000D29)},
	{0xE0000D2F,DI_SETS(0,0x1,10)},

	{0xE0000D30,sizeof(TCSG_E0000D30)},
	{0xE0000D31,sizeof(TCSG_E0000D31)},
	{0xE0000D32,sizeof(TCSG_E0000D31)},
	{0xE0000D33,sizeof(TCSG_E0000D31)},
	{0xE0000D34,sizeof(TCSG_E0000D31)},
	{0xE0000D35,sizeof(TCSG_E0000D31)},
	{0xE0000D36,sizeof(TCSG_E0000D31)},
	{0xE0000D37,sizeof(TCSG_E0000D31)},
	{0xE0000D38,sizeof(TCSG_E0000D31)},
	{0xE0000D39,sizeof(TCSG_E0000D39)},
	{0xE0000D0F,DI_SETS(0,0x1,10)},
	{0xE0000E00,sizeof(TCSG_E0000E00)},
	{0xE0000E01,sizeof(TCSG_E0000E01)},
	{0xE0000E02,sizeof(TCSG_E0000E02)},
	{0xE0000E03,sizeof(TCSG_E0000E03)},
	{0xE0000E04,sizeof(TCSG_E0000E04)},
	{0xE0000E05,sizeof(TCSG_E0000E05)},
	{0xE0000E10,sizeof(TCSG_E0000E10)},
	{0xE0000E11,sizeof(TCSG_E0000E11)},
	// 测量点控制参数
	{0xE0001100,sizeof(TCSG_E0001100)},
	{0xE0001101,sizeof(TCSG_E0001101)},
	{0xE0001102,sizeof(TCSG_E0001102)},
	{0xE0001103,sizeof(TCSG_E0001103)},
	{0xE0001104,sizeof(TCSG_E0001104)},

	{0xE0001210,sizeof(TCSG_E0001210)},
#if(FUNC_AUTOMATER)
	{0xE0003000,sizeof(TCSG_E0003000)},
	{0xE0003001,sizeof(TCSG_E0003001)},
#endif
	//测量点参数
	{0xE0800000,sizeof(TCSG_E0800000)},
	{0xE0800001,sizeof(TCSG_E0800001)},
	{0xE0800002,sizeof(TCSG_E0800002)},
	{0xE0800003,sizeof(TCSG_E0800003)},
	{0xE0800004,sizeof(TCSG_E0800004)},
	{0xE0800005,sizeof(TCSG_E0800005)},
	{0xE0800006,sizeof(TCSG_E0800006)},
	{0xE0800007,sizeof(TCSG_E0800007)},
	{0xE0800008,sizeof(TCSG_E0800008)},
	{0xE0800009,sizeof(TCSG_E0800009)},
	{0xE080000A,sizeof(TCSG_E080000A)},
	{0xE080000B,sizeof(TCSG_E080000B)},
	{0xE080000C,sizeof(TCSG_E080000C)},
	{0xE080000D,sizeof(TCSG_E080000D)},
	{0xE080000F,DI_SETS(0,0x1,14)},
	{0xE0800010,sizeof(TCSG_E0800010)},
	{0xE0800011,sizeof(TCSG_E0800011)},
	{0xE0800012,sizeof(TCSG_E0800012)},
	{0xE0800013,sizeof(TCSG_E0800013)},
	{0xE0800014,sizeof(TCSG_E0800014)},
	{0xE080001F,DI_SETS(0,0x1,5)},
	{0xE0800021,sizeof(TCSG_E0800021)},
	{0xE0800022,sizeof(TCSG_E0800022)},
	{0xE080002F,DI_SETS(0,0x1,2)},
	{0xE0800100,sizeof(TCSG_E0800100)},
	{0xE0800101,sizeof(TCSG_E0800101)},
	{0xE0800102,sizeof(TCSG_E0800102)},
	{0xE0800103,sizeof(TCSG_E0800103)},
	{0xE0800104,sizeof(TCSG_E0800104)},
	{0xE0800105,sizeof(TCSG_E0800105)},
	{0xE0800106,sizeof(TCSG_E0800106)},
	{0xE0800107,sizeof(TCSG_E0800107)},
	{0xE0800108,sizeof(TCSG_E0800108)},
	{0xE0800109,sizeof(TCSG_E0800109)},
	{0xE080010A,sizeof(TCSG_E080010A)},
	{0xE080010B,sizeof(TCSG_E080010B)},
	{0xE080010C,sizeof(TCSG_E080010C)},
	{0xE080010F,DI_SETS(0,0x1,13)},
	{0xE0800200,sizeof(TCSG_E0800200)},
	{0xE0800201,sizeof(TCSG_E0800201)},
	{0xE0800202,sizeof(TCSG_E0800202)},
	{0xE0800203,sizeof(TCSG_E0800203)},
	{0xE0800205,sizeof(TCSG_E0800205)},
	{0xE0800206,sizeof(TCSG_E0800206)},
	{0xE0800207,sizeof(TCSG_E0800207)},
	{0xE0800208,sizeof(TCSG_E0800208)},
	{0xE0800209,sizeof(TCSG_E0800209)},
	{0xE080020A,sizeof(TCSG_E080020A)},
	{0xE080020B,sizeof(TCSG_E080020B)},
	{0xE080020C,sizeof(TCSG_E080020C)},
	{0xE080020D,sizeof(TCSG_E080020D)},
	{0xE080020E,sizeof(TCSG_E080020E)},
	{0xE080020F,sizeof(TCSG_E080020F)},
	{0xE0800030,sizeof(TCSG_E0800030)},
#if(MD_LPK101)
	{0xE0800300,sizeof(WORD)},			//高低压电流比对阀值 100.0%;
	{0xE0800301,sizeof(BYTE)},			//比对时间
	{0xE0800302,sizeof(BYTE)},			//比对时段数
	{0xE0900303,sizeof(WORD)},			//比对测量点号
#endif
	//电能质量监测参数
/********************************自己扩展分界线********************************/
	{0xEFFFFFFF,sizeof(BYTE)},			//清电能
/********************************自己扩展分界线********************************/
	{UNLIGAL_DI,0}
};
extern void DeleteMeterFile(void);
extern BOOL bLocalWriteEnable;//................20160408 修改费率必须要按编程按键
extern void ResetCollect_CSG(void);
extern void HandSearchAction(BOOL bStart);
extern BOOL sys_CommDelayPara_Write(DWORD dwDelaySec);
extern BOOL sys_CSGFDJSParaWrite(BYTE byValid,BYTE byJSNum,BYTE byBroadInterval,BYTE byJSInterval,TTime *pTimeS,TTime *pTimeE);
DWORD GetAfn04DISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{//pShBase为空时返回最大值
	CHECKPTR( pShBase, 0);
	if ((dwDI >= 0xE0000301)&&(dwDI <= 0xE00003FE))
	{//有效任务;
		if (NULL== pShBase)
		{
			return (DWORD)(sizeof(TCSG_CommTaskPara)+255);
		}
		return (DWORD)(sizeof(TCSG_CommTaskPara)+GetAttachSize());
	}
	if((dwDI >= 0xE0000401)&&(dwDI<=0xE00004FE))
	{//中继任务
		if (NULL == pShBase)
		{
			return (DWORD)(sizeof(TCSG_RelayTaskPara)+255);
		}
		return (DWORD)(sizeof(TCSG_RelayTaskPara)+GetAttachSize());
	}
	if((dwDI >= 0xE0000501)&&(dwDI<= 0xE00005FD))
	{//模拟量
		return sizeof(TCSG_E0000501);
	}
	if((dwDI >= 0xE0000601)&&(dwDI<= 0xE00006FD))
	{//脉冲量
		return sizeof(TCSG_E0000601);
	}
	if((dwDI >= 0xE0000701)&&(dwDI<= 0xE00007FD))
	{//运算量
		return sizeof(TCSG_E0000701);
	}
	if((dwDI >= 0xE0000801)&&(dwDI<= 0xE00008FD))
	{//差动规则
		return sizeof(TCSG_E0000801);
	}
	if((dwDI == 0xE00005FF)
			||(dwDI == 0xE00006FF)
			||(dwDI == 0xE00007FF)
			||(dwDI == 0xE00008FF))
	{//运算量参数
		if (NULL == pShBase)
		{
			return 256;
		}
		return (GetAttachSize()+1);					
	}
	if((dwDI >= 0xE0000A00)&&(dwDI<= 0xE0000A1E))
	{//端口参数
		return sizeof(TCSG_E0000A01);
	}
	//开关量
	if((dwDI>= 0xE0000C00)&&(dwDI<= 0xE0000C0E))
	{
		return sizeof(TCSG_E0000C00);
	}
	if((dwDI>= 0xE0000C10)&&(dwDI <= 0xE0000C1E))
	{
		return sizeof(TCSG_E0000C00);
	}
	if((dwDI>= 0xE0000C20)&&(dwDI <= 0xE0000C2E))
	{
		return sizeof(TCSG_E0000C00);
	}
	if((dwDI>= 0xE0000C30)&&(dwDI <= 0xE0000C3E))
	{
		return sizeof(TCSG_E0000C00);
	}
	if((dwDI == 0xE0000C0F)
			||(dwDI == 0xE0000C1F)
			||(dwDI == 0xE0000C2F)
			||(dwDI == 0xE0000C3F))
	{
		return 0xF*sizeof(TCSG_E0000C00);
	}
	if((dwDI>=0xE0000230) &&(dwDI<=0xE0000250))
	{
		if(NULL == pShBase)
		{//获取最大空间作为判定
			return	(sizeof(TCSG_E0000230)+255);
		}
		else
		{//作为偏移这个值必须准确
			return (sizeof(TCSG_E0000230)+GetAttachSize()) ;
		}
	}
	return GetDISize(afn04DI2Size,dwDI);
}

void MoveNextAfn04( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn04DISize( pShBase, dwDI) );
}

void DealAfn04(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
TDealResult	dealResult[MAX_DEAL_RESULT];					//放这里会不会出现爆栈的问题。还得讨论
BYTE byErrType,byI,byDISetsCnt,byN;
WORD wMPCnt,wPn;
BYTE byErrData;
WORD wDealRCount = 0;										//当前处理结果的下标	
WORD wDICalc,wDIInc;
TCSG_DATA_UNIT_ID tmpDUId;									//存储的临时的测量点信息和数据标识
TCSG_POINT		  afnPoint;								//各类型指针
FLAG_ARRAY_UNION  uArray;									//对于规约类型转换成数据库类型来存储
FLAG_UNION		  uFlag;									//标志集合，用于存储到数据库时判别存储的类型
TDI2Size		  *pFirstDI2Size;
DWORD			  dwCurDI;
DWORD			  dwTmpSecs;
DWORD			  dwBCDtmp;			
TTime			  upTmpTime;
TCSGCJCfg		  tmpCjCfg;										
TCSGCalCfg		  tmpCalCfg;	
TCSGDiffCfg		  tmpDiffCfg;
BYTE			  byPortCtrl = 0;	
BYTE			  byReset;		
BYTE *pBuf;
DWORD dwTmp;

	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_04 ))
	{
		return;	
	}
	memset(dealResult,0,sizeof(TDealResult)*MAX_DEAL_RESULT);
	if(CSGCheckPassWord(pAfnBaseDwn, PW(pAfnBaseDwn)->szPW, &byErrType, &byErrData))
	{//密码验证通过			
		do 
		{	
			memcpy(&tmpDUId,Data(&shBaseDwn),sizeof(TCSG_DATA_UNIT_ID));
			//获取实际的DI和当前数据标识集合中的DI个数,测量点个数
			if( GetRealDIandCnt(afn04DI2Size,tmpDUId.dwDI, &pFirstDI2Size, &byDISetsCnt,&wDIInc ) 
				&&(0 != ( wMPCnt = (WORD)GetCurpns( &shBaseDwn , p->pnArray ))))
			{
				MoveNext(&shBaseDwn,ATE_UNIT_ID,0);
				for (wPn = 0; wPn <wMPCnt; wPn++)
				{
					dealResult[wDealRCount].unitID = GetDataUnitID(tmpDUId.dwDI,p->pnArray[wPn]) ;
					dealResult[wDealRCount].byEdc = EDC_NO_DATA_ITEM;//默认无此数据项
					for(byI = 0; byI < byDISetsCnt; byI++)
					{
						dwCurDI = pFirstDI2Size[byI].dwDI;
						switch(dwCurDI)
						{
						case 0xE0000100: 
						case 0xE0000101:				
						case 0xE0000102: //主站参数
							if(0xE0000100 == dwCurDI)
							{
								uFlag.dwFlag = 0x00000301;
							}
							else if(0xE0000101 == dwCurDI)
							{
								uFlag.dwFlag = 0x00000C02;
							}
							else if(0xE0000102 == dwCurDI)
							{
								uFlag.dwFlag = 0x00030004;
							}
							DATA_PTR_TRANS(E0000100,shBaseDwn);
							switch (afnPoint.pDIE0000100->byComType)
							{
							case COT_GPRS_CMDA:
							case COT_ETHERNET:
								uArray.dwArry[0] = afnPoint.pDIE0000100->MasterAddr.theIPPort.dwMasterIP;				//IP
								uArray.dwArry[1] = afnPoint.pDIE0000100->MasterAddr.theIPPort.wPort;					//端口		
								uArray.dwArry[2] = afnPoint.pDIE0000100->byComType;									//通信类型
								sys_CSGComParaWrite((WORD)(uFlag.dwFlag&0xFF),(WORD*)&uArray.dwArry[2]);
								uFlag.wFlag = (WORD)(uFlag.dwFlag>>8);
								sys_IPPortWrite(uFlag.wFlag,uArray.dwArry);
								break;
							case COT_PSTN:
								break;
							}
							dealResult[wDealRCount].byEdc = EDC_OK;
							break;
							case 0xE0000103: 
								DATA_PTR_TRANS(E0000103,shBaseDwn);
								uArray.dwArry[0] = afnPoint.pDIE0000103->dwMasterIP;
								uArray.dwArry[1] = afnPoint.pDIE0000103->wPort;
								uFlag.wFlag = (WORD)(BIT6|BIT7);
								if(sys_IPPortWrite(uFlag.wFlag,uArray.dwArry))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE0000104:
							case 0xE0000105:
							case 0xE0000106:
								uFlag.wFlag = (1<<(dwCurDI - 0xE0000104));
								if(sys_APNParaWrite(uFlag.wFlag,(char*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;						
								break;
							case 0xE0000107:
							case 0xE0000108:
							case 0xE0000109:
							case 0xE000010A:
							case 0xE0000122:
							case 0xE0000127:						
								if(dwCurDI == 0xE0000107)
								{
									uFlag.dwFlag = BIT0;
								}
								else if(dwCurDI == 0xE0000108)
								{
									uFlag.dwFlag = BIT1;
								}
								else if(dwCurDI == 0xE0000109)
								{
									uFlag.dwFlag = BIT2;
								}
								else if(dwCurDI == 0xE000010A)
								{
									uFlag.dwFlag = BIT3;
								}
								else if(dwCurDI == 0xE0000122)
								{
									uFlag.dwFlag = BIT4;                             
								}
								else if (dwCurDI == 0xE0000127)
								{
									uFlag.dwFlag = BIT7;
								}
								dwBCDtmp = (DWORD)Bcd2Bin(*(BYTE*)Data(&shBaseDwn));
								if(sys_SysParaWrite(uFlag.wFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE000010B:						
								dwBCDtmp = (DWORD)Bcd2Bin(*(BYTE*)Data(&shBaseDwn));
								if (sys_CSGCfgSysPara(BIT0,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000120:
							case 0xE0000121: //终端地址3字节
								dwBCDtmp	= 0;
								memcpy(&dwBCDtmp,Data(&shBaseDwn),3);
								if(dwCurDI == 0xE0000120)
								{ 
									uFlag.dwFlag = BIT5;							
									dwBCDtmp = DWBcd2Bin(dwBCDtmp);
									dealResult[wDealRCount].byEdc = sys_SysParaWrite(uFlag.wFlag,&dwBCDtmp)==TRUE?EDC_OK:EDC_ILLEGAL_SETTING;
								}
								else
								{
									uFlag.dwFlag = BIT6;
									sys_SysParaRead(uFlag.wFlag,&dwTmp);
									if (dwTmp == dwBCDtmp)
										dealResult[wDealRCount].byEdc = EDC_OK;
									else
									{
										dealResult[wDealRCount].byEdc = sys_SysParaWrite(uFlag.wFlag,&dwBCDtmp)==TRUE?EDC_OK:EDC_ILLEGAL_SETTING;
										ResetCollect_CSG();										
									}
								}
								break;
							case 0xE0000123:
							case 0xE0000124:
							case 0xE0000125:
							case 0xE0000126:
								dwBCDtmp	= 0;
								if (dwCurDI == 0xE0000123)
								{
									memcpy(&dwBCDtmp,Data(&shBaseDwn),2);
									uFlag.wFlag = BIT11;
								}
								if(dwCurDI == 0xE0000124)
								{
									memcpy(&dwBCDtmp,Data(&shBaseDwn),4);
									uFlag.wFlag = BIT10;
								}
								if(dwCurDI == 0xE0000125)
								{
									memcpy(&dwBCDtmp,Data(&shBaseDwn),4);
									uFlag.wFlag = BIT12;
								}
								if (dwCurDI == 0xE0000126)
								{
									memcpy(&dwBCDtmp,Data(&shBaseDwn),4);
									uFlag.wFlag = BIT4;
								}
								if(sys_IPPortWrite(uFlag.wFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000130:
								//时间参数	
								DATA_PTR_TRANS(E0000130,shBaseDwn);						
								CSG_DTToTimeSmHDMY(afnPoint.pDIE0000130,&upTmpTime,TD12);
								if(SetTime(&upTmpTime))
								{
									mpCSGWriteERD9CaliTime(0,indw(MREG_Y2KSECS));
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE0000131://实时校时
								//时间参数	
								DATA_PTR_TRANS(E0000131,shBaseDwn);
								if(sys_CSGJSCfgWrite(afnPoint.pDIE0000131->wMPNo,afnPoint.pDIE0000131->wTimeRE))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;					
								break;
							case 0xE0000134://分段广播校时
								{
									TTime TimeS = {0},TimeE = {0};
									DATA_PTR_TRANS(E0000134,shBaseDwn);
									CSG_DTToTimeSmHDMY(&afnPoint.pDIE0000134->JSBeginTime,&TimeS,TD12);
									CSG_DTToTimeSmHDMY(&afnPoint.pDIE0000134->JSEndTime,&TimeE,TD12);
									if(sys_CSGFDJSParaWrite(afnPoint.pDIE0000134->byValid,Bcd2Bin(afnPoint.pDIE0000134->byJSNum),Bcd2Bin(afnPoint.pDIE0000134->byBroadInterval),
										Bcd2Bin(afnPoint.pDIE0000134->byJSInterval),&TimeS,&TimeE))
										dealResult[wDealRCount].byEdc = EDC_OK;
									else
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE0000140:
								//复位操作
								byReset	=	*(BYTE*)Data(&shBaseDwn);
								if (byReset == 00)
								{
									InitFKData();
									InitPara(1);
#if(MOS_LINUX)
									p->bResetSystem = BIT0;
#endif
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else if (byReset == 01)
								{
									InitFKData();								
									p->bResetSystem = BIT0;
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else if (byReset == 02)
								{								
									p->bResetSystem = BIT0;
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000150:
							case 0xE0000151:
							case 0xE0000152:
								//告警屏蔽字
								uFlag.wFlag = (1<<(dwCurDI - 0xE0000150));
								if (sys_CSGCfgAlmMask(uFlag.wFlag,(BYTE*)Data(&shBaseDwn)))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000160:
							case 0xE0000161:
							case 0xE0000162:
							case 0xE0000163:
								//结算日参数
								uFlag.wFlag = (1<<(dwCurDI - 0xE0000160));
								if(0xE0000163 == dwCurDI)
									uArray.wArry[0]	= *(BYTE*)Data(&shBaseDwn);
								else
									memcpy(&uArray.wArry[0],Data(&shBaseDwn),2);
								if (sys_CSGCfgAccount(uFlag.wFlag,uArray.wArry))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;						
								}
								break;
							case 0xE0000180:
							case 0xE0000181:
							case 0xE0000182:
							case 0xE0000183:
							case 0xE0000184:
							case 0xE0000185:
							case 0xE0000186:
							case 0xE0000187:
							case 0xE0000188:
							case 0xE0000189://阈值参数
								uFlag.wFlag = (1<<(dwCurDI - 0xE0000180));
								dwBCDtmp = (DWORD)Bcd2Bin(*(BYTE*)Data(&shBaseDwn));
								if (sys_CSGCfgThreshold(uFlag.wFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE000018A:
								dwBCDtmp	= 0;
								memcpy(&uArray.wArry[0],Data(&shBaseDwn),2);
								dwBCDtmp = (DWORD)WBcd2Bin(uArray.wArry[0]);
								if (sys_CSGCfgThreshold(BIT10,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE000018B://3字节注意
								uArray.dwArry[0] = 0;
								memcpy(&uArray.dwArry[0],Data(&shBaseDwn),3); 
								dwBCDtmp = DWBcd2Bin(uArray.dwArry[0] );
								if (sys_CSGCfgThreshold(BIT11,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE000018C:
								uFlag.wFlag = BIT0;
								uArray.dwArry[0] = 0;
								memcpy(&uArray.dwArry[0],Data(&shBaseDwn),3); 
								dwBCDtmp = DWBcd2Bin(uArray.dwArry[0] );
								dwBCDtmp *= 1024;
								if (sys_SysParaWriteEx(uFlag.wFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}		
								break;
								/*	case 0xE0000222:
								DATA_PTR_TRANS(E0000222,shBaseDwn);
								sys_CSGMeterCjCfgWrite(afnPoint.pDIE0000222->byType,afnPoint.pDIE0000222->byVipAttribute,0,
								afnPoint.pDIE0000222->byValid);//有效信
								sys_CSGMeterCjCfgWrite(afnPoint.pDIE0000222->byType,afnPoint.pDIE0000222->byVipAttribute,1,
								afnPoint.pDIE0000222->bySave);//存储点数
								sys_CSGMeterCjCfgWrite(afnPoint.pDIE0000222->byType,afnPoint.pDIE0000222->byVipAttribute,2,
								afnPoint.pDIE0000222->byDACnt);//信息点数]
								pW = (WORD*)&afnPoint.pDIE0000222->byContent;
								for (byN = 0; byN < afnPoint.pDIE0000222->byDACnt; byN++)
								{
								sys_CSGMeterCjCfgWrite(afnPoint.pDIE0000222->byType,afnPoint.pDIE0000222->byVipAttribute,4+byN,
								pW[byN]);//信息点
								}
								byDICnt = *(BYTE*)(&afnPoint.pDIE0000222->byContent+byN*sizeof(WORD));
								pDW = (DWORD*)(&afnPoint.pDIE0000222->byContent+byN*sizeof(WORD));
								sys_CSGMeterCjCfgWrite(afnPoint.pDIE0000222->byType,afnPoint.pDIE0000222->byVipAttribute,4,
								byDICnt);//数据标识点数
								for (byM = 0 ; byM <byDICnt; byM++)
								{
								sys_CSGMeterCjCfgWrite(afnPoint.pDIE0000222->byType,afnPoint.pDIE0000222->byVipAttribute,104+byN,
								pDW[byM]);//数据标识
								}
								dealResult[wDealRCount].byEdc = EDC_OK;
								SetAttachSize(afnPoint.pDIE0000222->byDACnt*2+byDICnt*4);								
								break;
								*/
							case 0xE0000300: //有效的普通任务总数
								dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								break;
							case 0xE0000400://有效的中继任务总数
								dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;	
								break;
							case 0xE0000500:
								DATA_PTR_TRANS(E0000500,shBaseDwn);
								sys_SetAnalogNum(*(afnPoint.pDIE0000500));
								dealResult[wDealRCount].byEdc = EDC_OK;						
								break;
							case 0xE0000600:
								DATA_PTR_TRANS(E0000600,shBaseDwn);
								sys_SetPulseNum(*(afnPoint.pDIE0000500));
								dealResult[wDealRCount].byEdc = EDC_OK;						
								break;
							case 0xE0000700:
								DATA_PTR_TRANS(E0000700,shBaseDwn);
								sys_CSGSetCalcNum(*(afnPoint.pDIE0000500));
								dealResult[wDealRCount].byEdc = EDC_OK;						
								break;
							case 0xE0000800:
								DATA_PTR_TRANS(E0000800,shBaseDwn);
								sys_CSGSetDiffNum(*(afnPoint.pDIE0000500));
								dealResult[wDealRCount].byEdc = EDC_OK;						
								break;
							case 0xE00005FE:
							case 0xE00006FE:
							case 0xE00007FE:
								dealResult[wDealRCount].byEdc = EDC_OK;
								break;
							case 0xE00008FE:
								memcpy(&dwTmp,Data(&shBaseDwn),4);
								sys_CSGSetDiffValid(dwTmp);
								dealResult[wDealRCount].byEdc = EDC_OK;
								break;
							case 0xE0000900:
								DATA_PTR_TRANS(E0000900,shBaseDwn);
								uArray.dwArry[0] = MDW(0,afnPoint.pDIE0000900->byReac2PowSFlag,
									afnPoint.pDIE0000900->byReacPowSFlag,afnPoint.pDIE0000900->byAcPowSFlag);
								if(!bLocalWriteEnable)   //..20160408 增加编程按键
								{
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								else
								{
									if (sys_CSGCfgSysPara(BIT1,uArray.dwArry))
									{
										dealResult[wDealRCount].byEdc = EDC_OK;
									}
									else
									{
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
									}
								}
								break;
							case 0xE0000B01:
								//版本号不能被设置					
								dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;						
								break;
							case 0xE0000A20:
								DATA_PTR_TRANS(E0000A20,shBaseDwn);
								//地址域
								uArray.dwArry[0] = MDW(0, afnPoint.pDIE0000A20->jlAddr[0].Addr[2], 
									afnPoint.pDIE0000A20->jlAddr[0].Addr[1], afnPoint.pDIE0000A20->jlAddr[0].Addr[0]);
								uArray.dwArry[1] = MDW(0, afnPoint.pDIE0000A20->jlAddr[1].Addr[2], 
									afnPoint.pDIE0000A20->jlAddr[1].Addr[1], afnPoint.pDIE0000A20->jlAddr[1].Addr[0]);
								uArray.dwArry[2] = MDW(0, afnPoint.pDIE0000A20->jlAddr[2].Addr[2], 
									afnPoint.pDIE0000A20->jlAddr[2].Addr[1], afnPoint.pDIE0000A20->jlAddr[2].Addr[0]);
								uArray.dwArry[3] = MDW(0, afnPoint.pDIE0000A20->jlAddr[3].Addr[2], 
									afnPoint.pDIE0000A20->jlAddr[3].Addr[1], afnPoint.pDIE0000A20->jlAddr[3].Addr[0]);
								
								//区域码
								uArray.dwArry[4] = MDW(0, afnPoint.pDIE0000A20->jlAddr[0].AreaCode[2], 
									afnPoint.pDIE0000A20->jlAddr[0].AreaCode[1], afnPoint.pDIE0000A20->jlAddr[0].AreaCode[0]);
								uArray.dwArry[5] = MDW(0, afnPoint.pDIE0000A20->jlAddr[1].AreaCode[2], 
									afnPoint.pDIE0000A20->jlAddr[1].AreaCode[1], afnPoint.pDIE0000A20->jlAddr[1].AreaCode[0]);
								uArray.dwArry[6] = MDW(0, afnPoint.pDIE0000A20->jlAddr[2].AreaCode[2], 
									afnPoint.pDIE0000A20->jlAddr[2].AreaCode[1], afnPoint.pDIE0000A20->jlAddr[2].AreaCode[0]);
								uArray.dwArry[7] = MDW(0, afnPoint.pDIE0000A20->jlAddr[3].AreaCode[2], 
									afnPoint.pDIE0000A20->jlAddr[3].AreaCode[1], afnPoint.pDIE0000A20->jlAddr[3].AreaCode[0]);
								
								uFlag.dwFlag	=	BIT0|BIT1|BIT2|BIT3|BIT6|BIT7|BIT8|BIT9;
								if (sys_CSGJLCfgWrite(uFlag.dwFlag,uArray.dwArry))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000A21:						
								uFlag.dwFlag = BIT4|BIT10;
								DATA_PTR_TRANS(E0000A21,shBaseDwn);
								uArray.dwArry[0] = MDW(0, afnPoint.pDIE0000A21->Addr[2],
									afnPoint.pDIE0000A21->Addr[1],afnPoint.pDIE0000A21->Addr[0]);
								uArray.dwArry[1] = MDW(0, afnPoint.pDIE0000A21->AreaCode[2],
									afnPoint.pDIE0000A21->AreaCode[1],afnPoint.pDIE0000A21->AreaCode[0]);
								if (sys_CSGJLCfgWrite(uFlag.dwFlag,uArray.dwArry))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000A22:
								uFlag.dwFlag = BIT5|BIT11;
								DATA_PTR_TRANS(E0000A22,shBaseDwn);
								uArray.dwArry[0] = MDW(0, afnPoint.pDIE0000A22->Addr[2],
									afnPoint.pDIE0000A22->Addr[1],afnPoint.pDIE0000A22->Addr[0]);
								uArray.dwArry[1] = MDW(0, afnPoint.pDIE0000A21->AreaCode[2],
									afnPoint.pDIE0000A22->AreaCode[1],afnPoint.pDIE0000A22->AreaCode[0]);
								if (sys_CSGJLCfgWrite(uFlag.dwFlag,uArray.dwArry))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000A23:
							case 0xE0000A24:
							case 0xE0000A25:
							case 0xE0000A26: //需要根据数据库的变更修改
								uFlag.dwFlag = (1<<(dwCurDI-0xE0000A17));
								if(dwCurDI < 0xE0000A25)
									dwBCDtmp = (DWORD)Bcd2Bin(*(BYTE*)Data(&shBaseDwn));
								else
								{
									memcpy(&uArray.wArry,Data(&shBaseDwn),2);
									dwBCDtmp = (DWORD)WBcd2Bin(uArray.wArry[0]);
								}
								if (sys_CSGJLCfgWrite(uFlag.dwFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0000C0F:
							case 0xE0000C1F:
							case 0xE0000C2F:
							case 0xE0000C3F:
								{
									dealResult[wDealRCount].byEdc = EDC_OK;	
								}
								break;
							case 0xE0800000:
							case 0xE0800001:
								uFlag.dwFlag = (1<<(dwCurDI - 0xE080000));
								dwBCDtmp = (DWORD)Bcd2Bin(*(BYTE*)Data(&shBaseDwn));
								if(mp_CSGCfgMPPara(p->pnArray[wPn],uFlag.dwFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}						
								break;
							case 0xE0800002:
								uFlag.dwFlag =BIT2;
								uFlag.dwFlag |=BIT3;
								{
									BYTE *pBufTmp=Data(&shBaseDwn);
									memcpy(uArray.dwArry,pBufTmp,4);
									uArray.dwArry[1]	= 0;
									memcpy(&uArray.dwArry[1],&pBufTmp[4],2);
									if(mp_CSGCfgMPPara(p->pnArray[wPn],uFlag.dwFlag,uArray.dwArry))
									{
										dealResult[wDealRCount].byEdc = EDC_OK;
									}
									else
									{
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;						
									}
								}						
								break;
							case 0xE0800003:
							case 0xE0800004:
							case 0xE0800005:
							case 0xE0800006:
							case 0xE0800007:
							case 0xE0800008:
								uFlag.dwFlag = (BIT4<<(dwCurDI - 0xE080003));
								dwBCDtmp = (DWORD)Bcd2Bin(*(BYTE*)Data(&shBaseDwn));
								if(mp_CSGCfgMPPara(p->pnArray[wPn],uFlag.dwFlag,&dwBCDtmp))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE0800009:
								uFlag.dwFlag =BIT10;
								uFlag.dwFlag |=BIT11;
								{
									BYTE *pBufTmp=Data(&shBaseDwn);
									memcpy(uArray.dwArry,pBufTmp,4);
									uArray.dwArry[1]	= 0;
									memcpy(&uArray.dwArry[1],&pBufTmp[4],2);
									if(mp_CSGCfgMPPara(p->pnArray[wPn],uFlag.dwFlag,uArray.dwArry))
									{
										dealResult[wDealRCount].byEdc = EDC_OK;
									}
									else
									{
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
									}
								}
								break;
							case 0xE080000A:
							case 0xE080000B:
								uFlag.dwFlag = (BIT12<<(dwCurDI - 0xE08000A));						
								if (dwCurDI == 0xE080000B)
								{
									memcpy(uArray.dwArry,Data(&shBaseDwn),4);
									DataReverse(uArray.byArry,4);
								}
								else
									uArray.dwArry[0] = *(BYTE*)Data(&shBaseDwn);
								if(mp_CSGCfgMPPara(p->pnArray[wPn],uFlag.dwFlag,uArray.dwArry))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;						
								}
								break;
							case 0xE080000C:
							case 0xE080000D:
								memcpy(uArray.wArry,Data(&shBaseDwn),2);
								if(0xE080000C == dwCurDI)
									uFlag.wFlag	= (WORD)BIT5;
								else
									uFlag.wFlag	= (WORD)BIT4;
								uArray.dwArry[0]	= WBcd2Bin(uArray.wArry[0]);
								if(mp_BaseCfgWrite(p->pnArray[wPn],uFlag.wFlag,&uArray.dwArry[0]))
									dealResult[wDealRCount].byEdc = EDC_OK;						
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;						
								break;
							case 0xE0800010:
								uArray.dwArry[0]	= *(BYTE*)Data(&shBaseDwn);
								uArray.dwArry[0]	= Bcd2Bin((BYTE)uArray.dwArry[0]);
								if(!mp_BaseCfgWrite(p->pnArray[wPn],BIT2,&uArray.dwArry[0]))
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
#if(MT_MODULE != MT_DF6203_JZQ)//测量点参数2、3不存储，要返回确认，否则主站下发时会提示出错
								else
#endif
									dealResult[wDealRCount].byEdc = EDC_OK;
								break;
							case 0xE0800011:
								memcpy(&uArray.wArry[0],Data(&shBaseDwn),2);
								dwBCDtmp	= WBcd2Bin(uArray.wArry[0])*10;
								if(!mp_BaseCfgWrite(p->pnArray[wPn],BIT0,&dwBCDtmp))
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
#if(MT_MODULE != MT_DF6203_JZQ)
								else
#endif
									dealResult[wDealRCount].byEdc = EDC_OK;
								break;
							case 0xE0800012:
								dwBCDtmp	= 0;
								memcpy(&dwBCDtmp,Data(&shBaseDwn),3);
								dwBCDtmp			= DWBcd2Bin(dwBCDtmp);
								if(!mp_BaseCfgWrite(p->pnArray[wPn],BIT1,&dwBCDtmp))
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
#if(MT_MODULE != MT_DF6203_JZQ)
								else
#endif
									dealResult[wDealRCount].byEdc = EDC_OK;
								break;
							case 0xE0800013:
							case 0xE0800014:
								dwBCDtmp	= 0;
								memcpy(&dwBCDtmp,Data(&shBaseDwn),2);
								dwBCDtmp	= WBcd2Bin((WORD)dwBCDtmp)*100;
								if(!mp_BaseCfgWrite(p->pnArray[wPn],(WORD)(1<<(dwCurDI-0xE0800013+6)),&dwBCDtmp))
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
#if(MT_MODULE != MT_DF6203_JZQ)
								else
#endif
									dealResult[wDealRCount].byEdc = EDC_OK;								
								break;
							case 0xE0800021: //电能表通信密码
							case 0xE0800022: //电能表通信用户名
								if(!mp_MeterStrCfgWrite((WORD)p->pnArray[wPn],(DWORD)(dwCurDI-0xE0800021),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
#if(MT_MODULE != MT_DF6203_JZQ)
								else
#endif
									dealResult[wDealRCount].byEdc = EDC_OK;								
								break;
							case 0xE0001100: //对电能表拉闸
							case 0xE0001101: //对电能表遥控合闸
							case 0xE0001102: //对电能表保电
							case 0xE0001103: //对电能表解除保电
								pBuf	= (BYTE*)Data(&shBaseDwn);
								uArray.dwArry[0]	= MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
								uArray.dwArry[1]	= MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);								
								uArray.byArry[20]	= LLBYTE(dwCurDI);
								if((dwCurDI == 0xE0001101)&&pBuf[15])
								{
									uArray.byArry[20]	|= BIT3;	
								}
								if(mp_CSGCfgCtrl(p->pnArray[wPn],pBuf,uArray.byArry[20],uArray.dwArry[0],uArray.dwArry[1],Bcd2Bin(pBuf[14])))								
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;							
								break;
							case 0xE0001104: //删除测量点
								pBuf	= (BYTE*)Data(&shBaseDwn);
								uArray.wArry[5]		= MW(pBuf[1],pBuf[0]);
								uArray.wArry[5]		= WBcd2Bin(uArray.wArry[5]);
								pBuf	+= 2;
								uArray.dwArry[0]	= MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
								uArray.wArry[6]		= MW(pBuf[5],pBuf[4]);																
								{
									TMP *pMP=pGetMP(uArray.wArry[5]);
									if(NULLP != pMP)
									{
										if((pMP->Cfg.Met.dwAddr==uArray.dwArry[0]) && (pMP->Cfg.Met.wAddrEx==uArray.wArry[6]) && (uArray.wArry[5]))
										{//0号测量点不能删除
											sys_CSGDelMP(uArray.wArry[5]);
											dealResult[wDealRCount].byEdc = EDC_OK;											
										}
										else
											dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;								
									}
									else
										dealResult[wDealRCount].byEdc = EDC_OK;
								}
								break;
							case 0xE0001210://心跳帧时标开关
								pBuf = (BYTE*)Data(&shBaseDwn);
								if(sys_SysParaWrite(BIT14,(DWORD*)pBuf))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								break;
							case 0xE080020F:
								memcpy(&dwTmp,Data(&shBaseDwn),4);
								if(sys_CommDelayPara_Write(dwTmp))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								break;
							case 0xE00002FE:
								dwBCDtmp	= 0;
								memcpy(&dwBCDtmp,Data(&shBaseDwn),4);
								if (sys_CSGSetDMDataMode(dwBCDtmp))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								break;
#if(MD_LPK101 == YES)
							case 0xE0800300:
							case 0xE0900303:
								{
								WORD wTmp;

									memcpy(&wTmp,Data(&shBaseDwn),2);
									wTmp = WBin2Bcd(wTmp);
									if(sys_CSGSetLPKPara(1<<(dwCurDI - 0xE0800300+1),(BYTE*)&wTmp))
									{
										dealResult[wDealRCount].byEdc = EDC_OK;
									}
									else
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
							case 0xE0800301:
							case 0xE0800302:
								{
								BYTE  byTmp;

									memcpy(&byTmp,Data(&shBaseDwn),1);
									byTmp = Bin2Bcd(byTmp);
									if(sys_CSGSetLPKPara(1<<(dwCurDI - 0xE0800300+1),&byTmp))
									{
										dealResult[wDealRCount].byEdc = EDC_OK;
									}
									else
										dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								break;
#endif
/********************************自己扩展分界线********************************/
							case 0xEFFFFFFF:
#if(MTP_JC != MJC_NULL)		
								ParaMode_APQ_Def();//无功计量方式默认配置
								if(!ClearEnergy())
								{
									Trace("清除电能失败!");
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								if(!ClearMaxDemand())
								{
									Trace("清除需量失败!");
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;	
								}
#endif
								{	//删除所有的除参数以外的其它
									DeleteMeterFile();
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								break;
/********************************自己扩展分界线********************************/
							default:
								break;
							}//switch
							
							if((dwCurDI>=0xE0000200)&&
								(dwCurDI <= 0xE0000220))
							{//有效抄表通道定义
								afnPoint.pDIE0000200 = (TCSG_E0000200*)Data(&shBaseDwn);
								CSG_DTToTimeYDMHm(&afnPoint.pDIE0000200->meterReadBaseTime,&upTmpTime,TD12);
								dwTmpSecs = Time2Sec(&upTmpTime);
								if(0 == dwTmpSecs)
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
								tmpCjCfg.dwCBStartTime = dwTmpSecs;												//秒数
								tmpCjCfg.byCjInterval = afnPoint.pDIE0000200->meterReadPeriod;				//周期
								tmpCjCfg.byCjUnit = afnPoint.pDIE0000200->meterReadPeriodUnit;				//单位
								if (sys_CSGCjCfgWrite((BYTE)(dwCurDI&0xff),&tmpCjCfg))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
								}
							}
							if(( dwCurDI>=0xE0000230 ) 
								&&( dwCurDI<=0xE0000250 ))
							{//抄表参数配置表
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							if (( dwCurDI >= 0xE0000301 )
								&&( dwCurDI<= 0xE00003FE ))
							{//	普通任务号
								BYTE *pByDINum;
								afnPoint.pCommTaskPara = (TCSG_CommTaskPara *)Data(&shBaseDwn);
								SetTaskInfo(dwCurDI,afnPoint.pCommTaskPara);
								pByDINum = (BYTE *)(&afnPoint.pCommTaskPara->byContent+1+afnPoint.pCommTaskPara->byContent*2);
								SetAttachSize(afnPoint.pCommTaskPara->byContent*2+1+pByDINum[0]*4);	//附加的变长参数 = 2*信息点个数+4*DI个数;
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							if(( dwCurDI >= 0xE0000401 )
								&&( dwCurDI <= 0xE00004FE ))
							{//中继任务号
								
								afnPoint.pRelayTaskPara = (TCSG_RelayTaskPara *)Data(&shBaseDwn);
								SetTaskInfo(dwCurDI,afnPoint.pRelayTaskPara);
								SetAttachSize(afnPoint.pRelayTaskPara->byRMessageLen - 1);//减去一字节bycontent;
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							//运算量参数
							if (( dwCurDI >= 0xE0000501 )
								&&( dwCurDI <= 0xE00005FD ))
							{
								DATA_PTR_TRANS(E0000501,shBaseDwn);
								sys_AnalogAdd((BYTE)(dwCurDI&0xff),afnPoint.pDIE0000501->byYP,afnPoint.pDIE0000501->wMPNo);
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							if (( dwCurDI >= 0xE0000601 )
								&&( dwCurDI <= 0xE00006FD ))
							{
								DATA_PTR_TRANS(E0000601,shBaseDwn);
								sys_PulsAdd((BYTE)(dwCurDI&0xff),afnPoint.pDIE0000601->byYY,
									*(WORD*)afnPoint.pDIE0000601->arrPluseConst,afnPoint.pDIE0000601->wMPNo);
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							if (( dwCurDI >=0xE0000701 )
								&& ( dwCurDI <= 0xE00007FD ))
							{
								DATA_PTR_TRANS(E0000701,shBaseDwn);
								tmpCalCfg.wMPNo = afnPoint.pDIE0000701->wMPNo;
								tmpCalCfg.dwDI = afnPoint.pDIE0000701->dwDI;
								for (byN = 0; byN < 8; byN++)
								{
									tmpCalCfg.awMPS[byN] = afnPoint.pDIE0000701->Op[byN].wMPNo;
									tmpCalCfg.AddFlag[byN] = afnPoint.pDIE0000701->Op[byN].CCn;
								}
								sys_CSGCalcAdd((BYTE)(dwCurDI&0xff),&tmpCalCfg);
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							if (( dwCurDI >=0xE0000801 )
								&&(dwCurDI <= 0xE00008FD))
							{
								DATA_PTR_TRANS(E0000801,shBaseDwn);
								tmpDiffCfg.dwDI = afnPoint.pDIE0000801->dwDI;
								tmpDiffCfg.dwAbsErr = MDW(0x0,afnPoint.pDIE0000801->arrDifAlmAbs[2],
									afnPoint.pDIE0000801->arrDifAlmAbs[1],
									afnPoint.pDIE0000801->arrDifAlmAbs[0]);
								tmpDiffCfg.dwAbsErr = DWBcd2Bin(tmpDiffCfg.dwAbsErr);
								tmpDiffCfg.wMP_Comp = WBcd2Bin(afnPoint.pDIE0000801->wMPNo[0]);
								tmpDiffCfg.wMP_ByComp = WBcd2Bin(afnPoint.pDIE0000801->wMPNo[1]);
								tmpDiffCfg.wVal_Happen = WBcd2Bin(afnPoint.pDIE0000801->wDiffRateAlmThreshold);
								tmpDiffCfg.wVal_Recv = WBcd2Bin(afnPoint.pDIE0000801->wDiffRateAlmRecThreshold);
								sys_CSGDiffAdd((BYTE)(dwCurDI&0xff),&tmpDiffCfg);
								dealResult[wDealRCount].byEdc = EDC_OK;
							}
							if (( dwCurDI>=0xE0000A00 )
								&&( dwCurDI<=0xE0000A1E ))
							{//端口参数
								DATA_PTR_TRANS(E0000A01,shBaseDwn);
								byPortCtrl = 0;
								byPortCtrl |= (afnPoint.pDIE0000A01->byDD - 5);				//数据位
								byPortCtrl |= ((afnPoint.pDIE0000A01->byPP==0?0:(((BYTE)(afnPoint.pDIE0000A01->byPP+1))<<2))&0xC);		//奇偶校验位
								byPortCtrl |= ((afnPoint.pDIE0000A01->bySS<<4) & 0x30);		//停止位
								if (sys_CfgDwnPort((BYTE)((dwCurDI&0xff)+2),byPortCtrl,
									(DWORD)(afnPoint.pDIE0000A01->byBB*300),afnPoint.pDIE0000A01->byFF))
								{
									dealResult[wDealRCount].byEdc = EDC_OK;
								}
								else
								{
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
								}
							}							
							if (( dwCurDI >= 0xE0000C00 )
								&& (dwCurDI <= 0xE0000C0E ))
							{//开关节点类型									
								if(sys_CSGCfgYXType(LLBYTE(dwCurDI),*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置									
							}		
					#if(MAX_YK_NUM)				
							if (( dwCurDI >= 0xE0000C20 ) 
								&&( dwCurDI <= 0xE0000C2E ))
							{//设置输出开关状态
								if(sys_CSGCfgYK((BYTE)(dwCurDI&0x0F),*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置																	
							}
							else if (( dwCurDI >= 0xE0000C30 ) 
								&&( dwCurDI <= 0xE0000C3E ))
							{//输出开关编号
								if(sys_CSGCfgYKSw((BYTE)((dwCurDI&0x0F)+1),*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
							}
							else if(dwCurDI == 0xE0000C40)
							{//遥控参数
								TCSG_E0000C40	*pCSG_E0000C40;
								pCSG_E0000C40	= (TCSG_E0000C40 *)Data(&shBaseDwn);
								if(sys_CSGCfgYKTime(0,pCSG_E0000C40->whhmm))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
							}
							else if(dwCurDI == 0xE0000C61)
							{//月电量控制是否有效
								sys_CSGCfgStatus(2,*(BYTE*)Data(&shBaseDwn));
								dealResult[wDealRCount].byEdc = EDC_OK;								
							}
							else if(dwCurDI == 0xE0000C62)
							{//购电控是否有效
								sys_CSGCfgStatus(3,*(BYTE*)Data(&shBaseDwn));
								dealResult[wDealRCount].byEdc = EDC_OK;								
							}
							else if(dwCurDI == 0xE0000C64)
							{//月电控轮次
								if(sys_CSGCfgCtrlSw(1,*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C65)
							{//购电控轮次
								if(sys_CSGCfgCtrlSw(2,*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if((dwCurDI == 0xE0000C66)||(dwCurDI == 0xE0000C67))
							{//超过设定值跳闸/合闸时间
								BYTE *pTBuf=(BYTE*)Data(&shBaseDwn);
								if(sys_CSGFKParaWrite((BYTE)(dwCurDI-0xE0000C66),MDW(0,pTBuf[2],pTBuf[1],pTBuf[0])))
									dealResult[wDealRCount].byEdc = EDC_OK;				
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C68)
							{//拉闸命令告警时间
								if(sys_CSGCfgYKTime(1,*(WORD*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C69)
							{//功率控制累加标识
								if(sys_CSGCfgGrp(0,(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C6A)
							{//电量控制累加标识
								if(sys_CSGCfgGrp(1,(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C6C)
							{//月电量控定值浮动系数
								if(sys_CSGFKParaWrite(3,*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C70)
							{//临时限电有效标识
								DWORD dwValTmp;
								BYTE *pBufT=(BYTE*)Data(&shBaseDwn);
								dwValTmp	= MDW(pBufT[3],pBufT[2],pBufT[1],pBufT[0]);
								if(sys_CSGFKParaWrite(5,dwValTmp))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C71)
							{//临时限电滑差时间
								DWORD dwValTmp=*(BYTE*)Data(&shBaseDwn);								
								if(sys_CSGFKParaWrite(6,dwValTmp))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;			
							}
							/*if((dwCurDI == 0xE0000D00)||(dwCurDI == 0xE0000D10)||(dwCurDI == 0xE0000D20)||(dwCurDI == 0xE0000D30))
							{//功率控制序列x时段数								
								if(sys_CSGPKTmParaWrite((BYTE)(dwCurDI&0x0F),(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;			
							}
							else if(((dwCurDI >= 0xE0000D01)&&(dwCurDI <= 0xE0000D08))
								||((dwCurDI >= 0xE0000D11)&&(dwCurDI <= 0xE0000D18))
								||((dwCurDI >= 0xE0000D21)&&(dwCurDI <= 0xE0000D28))
								||((dwCurDI >= 0xE0000D31)&&(dwCurDI <= 0xE0000D38)))
							{//功率控制序列x时段								
								if(sys_CSGPKTmParaWrite((BYTE)(dwCurDI&0x0F),(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;			
							}
							else if((dwCurDI == 0xE0000D09)||(dwCurDI == 0xE0000D19)||(dwCurDI == 0xE0000D29)||(dwCurDI == 0xE0000D39))
							{//功率控制序列x执行时间
								if(sys_CSGPKTmParaWrite((BYTE)(dwCurDI&0x0F),(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;			
							}*/
							else if((dwCurDI == 0xE0000E00)||(dwCurDI == 0xE0000E01))
							{//月电量控定额,轮次电量
								DWORD dwValTmp;
								BYTE *pBufT=(BYTE*)Data(&shBaseDwn);
								dwValTmp	= MDW(pBufT[3],pBufT[2],pBufT[1],pBufT[0]);
								if(sys_CSGFKParaWrite((BYTE)(dwCurDI-0xE0000E00+7),dwValTmp))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;	
							}							
							else if((dwCurDI == 0xE0000E02)||(dwCurDI == 0xE0000E03)||(dwCurDI == 0xE0000E04))
							{//本次购电量,剩余电量
								if(sys_CSGEKTmParaWrite((BYTE)(dwCurDI-0xE0000E02),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		
							}													
							else if(dwCurDI == 0xE0000E10)
							{//厂休控是否投入
								sys_CSGCfgStatus(4,*(BYTE*)Data(&shBaseDwn));
								dealResult[wDealRCount].byEdc = EDC_OK;									
							}
							else if(dwCurDI == 0xE0000E11)
							{//厂休控参数
								if(sys_CSGFRParaWrite((BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
					#endif			
#if((MAX_YK_NUM)||(MT_MODULE == MT_DF6204))
							else if(dwCurDI == 0xE0000C50)
							{//保电状态
					#if(MAX_YK_NUM)
								sys_CSGCfgStatus(0,*(BYTE*)Data(&shBaseDwn));
					#else
								sys_CSGPParaWrite(3,*(BYTE*)Data(&shBaseDwn));
					#endif
								dealResult[wDealRCount].byEdc = EDC_OK;								
							}
							else if(dwCurDI == 0xE0000C60)
							{//功率控制是否有效
					#if(MAX_YK_NUM)
								sys_CSGCfgStatus(1,*(BYTE*)Data(&shBaseDwn));
					#else
								sys_CSGPParaWrite(2,*(BYTE*)Data(&shBaseDwn));
					#endif
								dealResult[wDealRCount].byEdc = EDC_OK;								
							}
							else if(dwCurDI == 0xE0000C63)
							{//功控轮次
					#if(MAX_YK_NUM)
								if(sys_CSGCfgCtrlSw(0,*(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
					#else
								dealResult[wDealRCount].byEdc = EDC_OK;	
					#endif
							}
							else if(dwCurDI == 0xE0000C6B)
							{//功率定值浮动系数

							#if(MAX_YK_NUM)
								if(sys_CSGFKParaWrite(2,*(BYTE*)Data(&shBaseDwn)))
							#else
								if(sys_CSGPParaWrite(1,*(BYTE*)Data(&shBaseDwn)))
							#endif								
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if(dwCurDI == 0xE0000C6D)
							{//最低负荷
								DWORD dwValTmp;
								BYTE *pBufT=(BYTE*)Data(&shBaseDwn);
								dwValTmp	= MDW(pBufT[3],pBufT[2],pBufT[1],pBufT[0]);
							#if(MAX_YK_NUM)
								if(sys_CSGFKParaWrite(4,dwValTmp))
							#else
								if(sys_CSGPParaWrite(0,dwValTmp))
							#endif
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
							else if((dwCurDI>= 0xE0000D00)
									&&( dwCurDI <=0xE0000D39))
							{
								if(sys_CSGPKTmParaWrite((BYTE)(dwCurDI&0x0F),(BYTE)(((dwCurDI>>4)&0x0F)+1),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;	
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
							}
#endif
#if(FUNC_AUTOMATER)
							else if((dwCurDI >= 0xE0003000)
								&&(dwCurDI <= 0xE0003001))
							{
								if (dwCurDI == 0xE0003001)
								{
									TCSG_E0003001 *pCSG_E0003001 = NULL;
									pCSG_E0003001 = (TCSG_E0003001 *)Data(&shBaseDwn);
									if (pCSG_E0003001->byHMStartFlag&BIT0)
										HandSearchAction(TRUE);
									else
										HandSearchAction(FALSE);
								}
								if(sys_CSGSearchParaWrite((BYTE)(dwCurDI-0xE0003000),(BYTE*)Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
							}
#endif
							else if((dwCurDI >= 0xE0800100)
								&&(dwCurDI <= 0xE080010B))
							{							
								if(mp_CSGCfgMPAlmPara(p->pnArray[wPn],(WORD)(dwCurDI-0xE0800100),Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
							}
							else if(dwCurDI == 0xE080010C)
							{//失压或断相的报警阀值
								BYTE byJJ,byErr=0;
								BYTE *pBufT=(BYTE*)Data(&shBaseDwn);
								for(byJJ=0;byJJ<4;byJJ+=1)
								{
									if(!mp_CSGCfgMPAlmPara(p->pnArray[wPn],(WORD)(12+byJJ),&pBufT[byJJ*2]))	
										byErr	= 1;
								}
								if(!byErr)
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
							}
							else if((dwCurDI >= 0xE0800200)
								&&(dwCurDI <= 0xE0800203))
							{							
								if(mp_CSGCfgMPAlmPara(p->pnArray[wPn],(WORD)(16+dwCurDI-0xE0800200),Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置
							}
							else if(dwCurDI == 0xE0800205)
							{//功率因素分段限值
								BYTE byJJ,byErr=0;
								BYTE *pBufT=(BYTE*)Data(&shBaseDwn);
								for(byJJ=0;byJJ<9;byJJ++)
								{
									if(!mp_CSGCfgMPAlmPara(p->pnArray[wPn],(WORD)(20+byJJ),&pBufT[byJJ*2]))
										byErr	= 1;
								}
								if(!byErr)
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置	
							}
							else if((dwCurDI >= 0xE0800206)
								&&(dwCurDI <= 0xE080020E))
							{							
								if(mp_CSGCfgMPAlmPara(p->pnArray[wPn],(WORD)(29+dwCurDI-0xE0800206),Data(&shBaseDwn)))
									dealResult[wDealRCount].byEdc = EDC_OK;
								else
									dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;		//非法设置	
							}	
							if ( !MoveNext( &shBaseDwn, AT_AFN_04, dwCurDI ) )
							{//结束了
								wDealRCount++;	//处理结果+1
								goto ENDWHILE;
							}
						}//for(byI);
						wDealRCount++;	//处理结果+1
						if (wDealRCount >= MAX_DEAL_RESULT)
						{
							goto ENDWHILE;
						}
				}//for(wPn)
			}
			else
			{//设置内容非法
				dealResult[wDealRCount].byEdc = EDC_ILLEGAL_SETTING;
				goto ENDWHILE;
			}
		} while (HaveData(&shBaseDwn));			
	ENDWHILE:
		//写参数变更事件
		CSGAfn04EventWrite(dealResult,wDealRCount);	
		if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_04, pAfnBaseDwn ) )
		{//组上行帧	
			for(wDICalc = 0; wDICalc < wDealRCount; wDICalc++)
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp,dealResult[wDICalc].unitID.dwDI, 
					DA2Pn(dealResult[wDICalc].unitID.byDA1,dealResult[wDICalc].unitID.byDA2), 1);				
					MoveNext( &shBaseUp, ATE_UNIT_ID, 0 );
					*(BYTE*)Data(&shBaseUp) = dealResult[wDICalc].byEdc;
					MoveNext( &shBaseUp,ATE_EDC,0);
				if(dealResult[wDICalc].byEdc != EDC_OK)
					uArray.wArry[0]++;
			}
			//此时结构为：帧头|数据单元标识|数据单元|数据单元标识|数据单元|...
			AddTp(pAfnBaseDwn, &shBaseUp);										//协议未定义TpV但是华立的样机回TpV							
			AddTail( pAfnBaseDwn, &shBaseUp );
		}
	}
	else if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_04, pAfnBaseDwn ) )
		AllDeny(&shBaseUp);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CSGAfn04EventWrite
//	函数功能 : 参数变更事件记录
//	处理过程 : 
//	备    注 : 
//	作    者 : 游博杰
//	时    间 : 2015年3月25日
//	返 回 值 : 
//	参数说明 : TDealResult *pDR(处理结果),WORD DrCnt(处理结果个数)
///////////////////////////////////////////////////////////////
void CSGAfn04EventWrite(TDealResult *pDR,WORD DrCnt)
{
	BYTE byEvnDICnt = 0,byI;
	DWORD dwCurTime = indw(MREG_Y2KSECS);
	TCsgEvent tmpEvent;
	
	if(!CSGEventIsRec(0x14))
	{
		return;
	}
	memset(&tmpEvent,0,sizeof(TCsgEvent));
	tmpEvent.wMPNo = 0;										
	tmpEvent.ERD.ERD8.dwTime = tmpEvent.dwTime = dwCurTime;	//当前时间
	tmpEvent.byType	= 0x14;									//0xE2010014	
	for(byI = 0; ((byI < DrCnt)&&							//处理结果正确的才纳入事件记录
		(EDC_OK == pDR[byI].byEdc)&&
		(byEvnDICnt < 32)); byI++,byEvnDICnt++)
	{//记录发生参数变更的数据标识
		tmpEvent.ERD.ERD8.DI[byEvnDICnt] = pDR[byI].unitID.dwDI;
	}
	if (byEvnDICnt > 0)
	{
		tmpEvent.ERD.ERD8.byDINum = byEvnDICnt;
		csgWriteEvent(0,&tmpEvent);
	}
}
#endif

