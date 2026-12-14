//////////////////////////////////////////////////////////////////////////
//	文 件 名 : RouterBase_CSG.c
//	文件功能 : 路由模块基本函数定义
//	作    者 : 张顺
//	创建时间 : 2017年1月4日
//	项目名称 :
//	操作系统 :
//////////////////////////////////////////////////////////////////////////
#include "RouterDriver_CSG.h"
#include "RouterTask_CSG.h"
//////////////////////////////////////////////////////////////////////////
const TDICfg_CSG DICfg_CSG[]=
{
	{MSF_DTM,				NULLP,		0x05060001},	//(上1次)日冻结时间
	{MSF_DAP,				NULLP,		0x05060101},	//(上1次)日冻结正向有功电能
	{MSF_DAR,				NULLP,		0x05060201},	//(上1次)日冻结反向有功电能
	{MSF_DRP,				NULLP,		0x05060301},	//(上1次)日冻结正向无功电能
	{MSF_DRR,				NULLP,		0x05060401},	//(上1次)日冻结反向无功电能

	{MSF_AP,				0x901F,		0x0001FF00},	//正向有功电能
	{MSF_AR,				0x902F,		0x0002FF00},	//反向有功电能
	{MSF_RP,				0x911F,		0x0003FF00},	//正向无功电能
	{MSF_RR,				0x912F,		0x0004FF00},	//反向无功电能

	{MSF_V,					NULLP,		0x0201FF00},	//三相电压数据块
	{MSF_I,					NULLP,		0x0202FF00},	//三相电流数据块
	{MSF_P,					NULLP,		0x0203FF00},	//有功功率数据块
	{MSF_Q,					NULLP,		0x0204FF00},	//无功功率数据块
	{MSF_PE,				NULLP,		0x0206FF00},	//功率因素数据块
	{MSF_PE0,				0xB650,		0x02060000},	//总功率因数
	{MSF_SPALL,             NULLP,      0x0205FF00},    //视在功率
	{MSF_I0,                NULLP,      0x02800001},    //零序电流

	{MSF_AP0,				0x9010,		0x00010000},	//正向有功电能总
	{MSF_AP1,				0x9011,		0x00010100},	//正向有功电能1
	{MSF_AP2,				0x9012,		0x00010200},	//正向有功电能2
	{MSF_AP3,				0x9013,		0x00010300},	//正向有功电能3
	{MSF_AP4,				0x9014,		0x00010400},	//正向有功电能4


	{MSF_AR0,				0x9020,		0x00020000},	//反向有功电能总 
	{MSF_AR1,				0x9021,		0x00020100},	//反向有功电能1	
	{MSF_AR2,				0x9022,		0x00020200},	//反向有功电能2
	{MSF_AR3,				0x9023,		0x00020300},	//反向有功电能3
	{MSF_AR4,				0x9024,		0x00020400},	//反向有功电能4


	{MSF_RP0,				0x9110,		0x00030000},	//正向无功电能总
	{MSF_RP1,				0x9111,		0x00030100},	//正向无功电能1
	{MSF_RP2,				0x9112,		0x00030200},	//正向无功电能2
	{MSF_RP3,				0x9113,		0x00030300},	//正向无功电能3
	{MSF_RP4,				0x9114,		0x00030400},	//正向无功电能4


	{MSF_RR0,				0x9120,		0x00040000},	//反向无功电能总
	{MSF_RR1,				0x9121,		0x00040100},	//反向无功电能1
	{MSF_RR2,				0x9122,		0x00040200},	//反向无功电能2
	{MSF_RR3,				0x9123,		0x00040300},	//反向无功电能3
	{MSF_RR4,				0x9124,		0x00040400},	//反向无功电能4

	{MSF_VA,				0xB611,		0x02010100},	//A相电压
	{MSF_VB,				0xB612,		0x02010200},	//B相电压
	{MSF_VC,				0xB613,		0x02010300},	//C相电压


	{MSF_IA,				0xB621,		0x02020100},	//A相电流
	{MSF_IB,				0xB622,		0x02020200},	//B相电流
	{MSF_IC,				0xB623,		0x02020300},	//C相电流
	
	{MSF_DATE,				0xC010,		0x04000101},	//日期及星期
	{MSF_TIME,				0xC011,		0x04000102},	//时间
	{MSF_DATETIME,			NULLP,		0x0400010C},	//日期、星期、时间

	{MSF_APR,				NULLP,		0x0000FF00},	//组合有功
	{MSF_APR0,				NULLP,      0x00000000},    //组合有功(总)
	{MSF_APR1,				NULLP,		0x00000100},    //组合有功(尖)
	{MSF_APR2,				NULLP,		0x00000200},    //组合有功(峰)
	{MSF_APR3,				NULLP,		0x00000300},    //组合有功(平)
	{MSF_APR4,				NULLP,		0x00000400},    //组合有功(谷)

	{MSF_MAP,				NULLP,		0x0001FF01},	//上月正向有功电能
	{MSF_MAR,				NULLP,		0x0002FF01},	//上月反向有功电能
	{MSF_MRP,				NULLP,		0x0003FF01},	//上月正向无功电能
	{MSF_MRR,				NULLP,		0x0004FF01},	//上月反向无功电能
	{MSF_R1,				0x913F,		0x0005FF00},	//1象限无功电能
	{MSF_R2,				0x915F,		0x0006FF00},	//2象限无功电能
	{MSF_R3,				0x916F,		0x0007FF00},	//3象限无功电能
	{MSF_R4,				0x914F,		0x0008FF00},	//4象限无功电能

	{MSF_METSTS1,			NULLP,		0x04000501},	//电表运行状态字1

	{MSF_CNT_COVER,			NULLP,		0x03300D00},	//开表盖总次数
	{MSF_REC_COVER,			NULLP,		0x03300D01},	//(上1次)开表盖记录

	{MSF_CNT_LV_A,			NULLP,		0x10010001},	//A相失压总次数
	{MSF_CNT_LV_B,			NULLP,		0x10020001},	//B相失压总次数
	{MSF_CNT_LV_C,			NULLP,		0x10030001},	//C相失压总次数

	{MSF_CNT_LC_A,			NULLP,		0x18010001},	//A相失流总次数
	{MSF_CNT_LC_B,			NULLP,		0x18020001},	//B相失流总次数
	{MSF_CNT_LC_B,			NULLP,		0x18030001},	//C相失流总次数

	{MSF_CNT_TR_A,			NULLP,		0x1B010001},	//A相潮流反向总次数
	{MSF_CNT_TR_B,			NULLP,		0x1B020001},	//B相潮流反向总次数
	{MSF_CNT_TR_B,			NULLP,		0x1B030001},	//C相潮流反向总次数
	{MSF_LP_CNT,			NULLP,		0x03110000},	//掉电总次数
	{MSF_LP_TIME_TOTAL,		NULLP,		0x0311000C},	//掉电总累计时间
	{MSF_LP_TIME_HAPPEN,	NULLP,		0x03110101},	//(上一次)掉电发生时刻
	{MSF_LP_TIME_OVER,		NULLP,		0x03111201},	//(上一次)掉电结束时刻
	{MSF_LOAD_MODE,			NULLP,		0x04000901},	//负荷记录模式字
	{MSF_LOAD_GAP_1,		NULLP,		0x04000A02},	//第1类负荷记录间隔时间
	{MSF_LOAD_GAP_2,		NULLP,		0x04000A03},	//第2类负荷记录间隔时间
	{MSF_LOAD_GAP_3,		NULLP,		0x04000A04},	//第3类负荷记录间隔时间
	{MSF_LOAD_GAP_4,		NULLP,		0x04000A05},	//第4类负荷记录间隔时间
	{MSF_LOAD_GAP_5,		NULLP,		0x04000A06},	//第5类负荷记录间隔时间
	{MSF_LOAD_GAP_6,		NULLP,		0x04000A07},	//第6类负荷记录间隔时间
	{MSF_LOAD_VA,			NULLP,		0x06100101},	//A相电压
	{MSF_LOAD_VB,			NULLP,		0x06100102},	//B相电压
	{MSF_LOAD_VC,			NULLP,		0x06100103},	//C相电压
	{MSF_LOAD_V,			NULLP,		0x061001FF},	//电压曲线数据块
	{MSF_LOAD_IA,			NULLP,		0x06100201},	//A相电流
	{MSF_LOAD_IB,			NULLP,		0x06100202},	//B相电流
	{MSF_LOAD_IC,			NULLP,		0x06100203},	//C相电流
	{MSF_LOAD_I,			NULLP,		0x061002FF},	//电流曲线数据块
	{MSF_LOAD_P0,			NULLP,		0x06100300},	//总有功功率
	{MSF_LOAD_PA,			NULLP,		0x06100301},	//A相有功功率
	{MSF_LOAD_PB,			NULLP,		0x06100302},	//B相有功功率
	{MSF_LOAD_PC,			NULLP,		0x06100303},	//C相有功功率
	{MSF_LOAD_P,			NULLP,		0x061003FF},	//有功功率曲线数据块
	{MSF_LOAD_Q0,			NULLP,		0x06100400},	//总无功功率
	{MSF_LOAD_QA,			NULLP,		0x06100401},	//A相无功功率
	{MSF_LOAD_QB,			NULLP,		0x06100402},	//B相无功功率
	{MSF_LOAD_QC,			NULLP,		0x06100403},	//C相无功功率
	{MSF_LOAD_Q,			NULLP,		0x061004FF},	//无功功率曲线数据块
	{MSF_LOAD_PE0,			NULLP,		0x06100500},	//总功率因数
	{MSF_LOAD_PEA,			NULLP,		0x06100501},	//A相功率因数
	{MSF_LOAD_PEB,			NULLP,		0x06100502},	//B相功率因数
	{MSF_LOAD_PEC,			NULLP,		0x06100503},	//C相功率因数
	{MSF_LOAD_PE,			NULLP,		0x061005FF},	//功率因数曲线数据块
	{MSF_LOAD_AP,			NULLP,		0x06100601},	//正向有功总电能
	{MSF_LOAD_AR,			NULLP,		0x06100602},	//反向有功总电能
	{MSF_LOAD_RP,			NULLP,		0x06100603},	//组合无功1总电能
	{MSF_LOAD_RR,			NULLP,		0x06100604},	//组合无功2总电能
	{MSF_LOAD_PR,			NULLP,		0x061006FF},	//有功、无功总电能数据块
	{MSF_LOAD_R1,			NULLP,		0x06100701},	//第一象限无功总电能
	{MSF_LOAD_R2,			NULLP,		0x06100702},	//第二象限无功总电能
	{MSF_LOAD_R3,			NULLP,		0x06100703},	//第三象限无功总电能
	{MSF_LOAD_R4,			NULLP,		0x06100704},	//第四象限无功总电能
	{MSF_LOAD_RF,			NULLP,		0x061007FF},	//四象限无功曲线数据块
	{MSF_LOAD_XLP,			NULLP,		0x06100801},	//当前有功需量
	{MSF_LOAD_XLQ,			NULLP,		0x06100802},	//当前无功需量
	{MSF_LOAD_XL,			NULLP,		0x061008FF}		//当前需量曲线数据块
};

typedef struct
{
	DWORD blockDI;
	DWORD subDIs[4];
	BYTE subCount;
	BYTE byteLen;
}DIGroup;

static const DIGroup g_MultDIGroup[] = {
	{0x061001FF, {0x06100101, 0x06100102, 0x06100103},				3,2},
	{0x061002FF, {0x06100201, 0x06100202, 0x06100203},				3,3},
	{0x061003FF, {0x06100300, 0x06100301, 0x06100302, 0x06100303},	4,3},
	{0x061004FF, {0x06100400, 0x06100401, 0x06100402, 0x06100403},	4,3},
	{0x061005FF, {0x06100500, 0x06100501, 0x06100502, 0x06100503},	4,2},
	{0x061006FF, {0x06100601, 0x06100602, 0x06100603, 0x06100604},	4,4},
	{0x061007FF, {0x06100701, 0x06100702, 0x06100703, 0x06100704},	4,4},
	{0x061008FF, {0x06100801, 0x06100802},							2,3},
};

static const DIGroup g_SingDIGroup[] = {
	{0x061001FF, {0x06100101},	1,2},
	{0x061002FF, {0x06100201},	1,3},
	{0x061003FF, {0x06100300},	1,3},
	{0x061004FF, {0x06100400},	1,3},
	{0x061005FF, {0x06100500},	1,2},
	{0x061006FF, {0x06100601},	1,4},
	{0x061008FF, {0x06100801},	1,3},
};
//////////////////////////////////////////////////////////////////////////
extern BOOL bSaveErrFrameEn;
static BYTE UpDateBuf[sizeof(TTransFileInfo)+MAX_UPDATE_SIZE+sizeof(WORD)];
extern BOOL mpReadMetDiffInfo(WORD wMPNo,DWORD *dwValue);
extern void mpWriteMetDiffInfo(WORD wMPNo,DWORD dwNo,DWORD dwSec,BYTE byFlag);
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RouterTxCmd
//	函数功能 : 路由报文发送
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : void
//	参数说明 : BYTE byAfn,DWORD dwDI,BYTE* pData,WORD wLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr
//////////////////////////////////////////////////////////////////////////
BOOL RouterTxCmd(BYTE byAfn,DWORD dwDI,HPARA pData,WORD wLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr)
{
TGy *pRouterGy = NULL;
TPort *pRouterPort = NULL;
TTx *pRouterTx = NULL;
BYTE *Result;
BYTE byTimes;
BYTE byRes;
DWORD dwLen;

	pRouterGy = GetRouterGy_CSG();
	CHECKPTR(pRouterGy,FALSE);
	pRouterPort = GetRouterPort_CSG();
	CHECKPTR(pRouterPort,FALSE);
	pRouterTx = GetRouterTx_CSG();
	CHECKPTR(pRouterTx,FALSE);

	byTimes = byReTimes;
	*szPtr = NULL;
	while(byTimes--)
	{
		pRouterGy->byJLFlag = TRUE; //锁定端口防止RxMonitor抢先接收数据
		RouterPortRxClear(pRouterPort);
		pRouterTx->dwRptr = 0;
		pRouterTx->dwWptr = 0;
		MakeRTFrame_CSG(byAfn, dwDI, pData, wLen,NULL,NULL);
		RouterTxDirect();
		Result = RouterRxDirect(dwDelay,&byRes,&dwLen);
		pRouterGy->byJLFlag = FALSE; //释放端口
		if(byRes == MAT_OK)
		{
			*szPtr = Result;
			return TRUE;
		}
	}
	return FALSE;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RouterTxCmdEx
//	函数功能 : 路由报文发送扩展命令
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : void
//	参数说明 : BYTE byAfn,DWORD dwDI,BYTE* pData,WORD wLen,BOOL bDelay
//////////////////////////////////////////////////////////////////////////
void RouterTxCmdEx(BYTE byAfn,DWORD dwDI,HPARA pData,WORD wLen,BOOL bDelay)
{
TGy *pGy = NULL;

	pGy = (TGy *)GethGy();
	CHECKPTR0(pGy);
	MakeRTFrame_CSG(byAfn, dwDI, pData, wLen,NULL,NULL);
	RouterTxDirect();

	if (bDelay)
		pGy->Tx.dwBusy = gdwRunCount;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RouterPortRxClear
//	函数功能 : 清除路由端口接收缓冲区
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : void
//	参数说明 : TPort *pPort
//////////////////////////////////////////////////////////////////////////
void RouterPortRxClear(TPort *pPort)
{
TRx *pRouterRx = NULL;	
DWORD dwDelay=0;
DWORD dwTmp=0;

	pRouterRx = GetRouterRx_CSG();
	CHECKPTR0(pRouterRx);

	pRouterRx->dwWptr =0;
	while((dwDelay<100)&&(dwTmp<10000))
	{
		MySleep(10);
		dwTmp	+= 10;
		if(pPort->fRead(pPort,pRouterRx))
			dwDelay	= 0;
		else
			dwDelay	+= 10;
#if(FALSE)
		if(IsInWatching(pPort))
		{
			if (pRouterRx->dwWptr)
				WriteRxWatch(pRouterRx->pBuf,pRouterRx->dwWptr,NULL);
		}
#endif
		pRouterRx->dwWptr =0;
	}
	pRouterRx->dwRptr = 0;
	memset(pRouterRx->pBuf,0,pRouterRx->dwSize);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RouterTxDirect
//	函数功能 : 调用路由端口直接发送
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RouterTxDirect(void)
{
TPort *pRouterPort = NULL;
TTx	*pRouterTx = NULL;

	pRouterPort = GetRouterPort_CSG();
	CHECKPTR0(pRouterPort);
	pRouterTx = GetRouterTx_CSG();
	CHECKPTR0(pRouterTx);
#if(MFUN_GYWATCH)
	if(IsInWatching(pRouterPort))
		WriteTxWatch(pRouterTx->pBuf,pRouterTx->dwWptr,NULL);	
	
		FrameTrace(1,pRouterTx->pBuf,pRouterTx->dwWptr);
#endif
	pRouterPort->fWrite(pRouterPort,pRouterTx);
	pRouterPort->fTxStart(pRouterPort); 
	pRouterPort->byStatus = MPS_TX;
	pRouterPort->dwCtrlTime = gdwRunCount;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RouterTxDirect
//	函数功能 : 调用路由端口直接接收
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : BYTE
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BYTE *RouterRxDirect(DWORD dwTime, BYTE* pResult, DWORD* pdwLen)
{
TPort *pRouterPort = NULL;
TRouter_CSG *pRouterApp = NULL;
TRx *pRouterRx = NULL;	
TTask *pRouterTask = NULL;
DWORD dwMsgLen;
DWORD dwLen;
DWORD dwRc;
DWORD dwTimes;
DWORD dwPtr;

	pRouterPort = GetRouterPort_CSG();
	CHECKPTR(pRouterPort,NULL);
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,NULL);
	pRouterRx = GetRouterRx_CSG();
	CHECKPTR(pRouterRx,NULL);
	pRouterTask = GetRouterTask_CSG();
	CHECKPTR(pRouterTask,NULL);

	*pResult = 0;
	*pdwLen  = 0;
	dwTimes = dwTime;
	dwTimes += 9;
	dwTimes /= 10;
	if(dwTimes == 0)
		dwTimes	= 1;
	
	while(dwTimes--)
	{
		pRouterTask->dwRunTime = gdwRunCount;						//防止被判死机
		MySleep(10);
		dwLen = pRouterPort->fRead(pRouterPort,pRouterRx);

		if (pRouterRx->dwWptr <= pRouterRx->dwRptr)
		{
			pRouterRx->dwWptr = 0;
			pRouterRx->dwRptr =0;
		}
		dwMsgLen = (DWORD)(pRouterRx->dwWptr - pRouterRx->dwRptr);
		if (dwMsgLen == 0)
			continue;
		pRouterRx->dwBusy = gdwRunCount;						    //防止标准RxMonitor函数判为字符超时

		dwRc = SearchOneFrame(&pRouterRx->pBuf[pRouterRx->dwRptr],dwMsgLen);
		dwLen = dwRc & ~FM_SHIELD;									//已处理过的字节数
		switch(dwRc & FM_SHIELD)
		{
		case FM_OK:													//接收正确报文
			*pResult = MAT_OK;
			*pdwLen  = dwLen;
#if(MFUN_GYWATCH)
			if(IsInWatching(pRouterPort))
				WriteRxWatch(pRouterRx->pBuf,dwLen,"[Ok]");

			FrameTrace(0,pRouterRx->pBuf,pRouterRx->dwWptr);
#endif
			dwPtr = pRouterRx->dwRptr;
			pRouterRx->dwRptr += dwLen;
			return &pRouterRx->pBuf[dwPtr];
		case FM_ERR:												//接收错误报文
			if(dwLen)
				pRouterRx->dwRptr += dwLen; 
			else
				pRouterRx->dwRptr ++;
#if(MFUN_GYWATCH)
			if(IsInWatching(pRouterPort))
				WriteRxWatch(pRouterRx->pBuf,pRouterRx->dwWptr,"[Err]");

			FrameTrace(0,pRouterRx->pBuf,pRouterRx->dwWptr);
#endif
			break;
		case FM_LESS:												//接收不完整报文			
			break;
		}
	}
	if(pRouterRx->dwWptr != pRouterRx->dwRptr)
		*pResult = MAT_ERR;
	else
		*pResult = MAT_NOASW;

	return &pRouterRx->pBuf[pRouterRx->dwRptr];
}

//////////////////////////////////////////////////////////////////////////
//	函 数 名 : MakeRouFrame_CSG
//	函数功能 : 组路由通信帧（广东电网）
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : BYTE byAfn,DWORD dwDI,BYTE* pBuf,WORD wLen
//////////////////////////////////////////////////////////////////////////
void MakeRTFrame_CSG(BYTE byAfn, DWORD dwDI, BYTE *pBuf, WORD wLen,BYTE *pSrc,BYTE *pDes)
{
TTx *pRouterTx = NULL;
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
TRxFm_Tail_CSG *pTail = NULL;
Data_Addr_CSG *pAddr = NULL;
TRouter_CSG *pRouterApp = NULL;
BYTE *pPtr = NULL;
DWORD dwAddr;
WORD wAddr;

	pRouterTx = GetRouterTx_CSG();
	CHECKPTR0(pRouterTx);
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	pRouterTx->dwRptr = 0;
	pRouterTx->dwWptr = 0;
	pHead = (TRxFm_Head_CSG *)pRouterTx->pBuf;
	pHead->byS68 = 0x68;
	pHead->byCtrl = 0;

	if (pRouterApp->byRecCtrl&BIT6)
	{
		pHead->byCtrl &= ~BIT6;
		pRouterApp->byRecCtrl &= ~BIT6;
	}
	else
		pHead->byCtrl |= BIT6;
	
	if ((byAfn==AFN02) && (dwDI==0xE8020201))
		pHead->byCtrl |= BIT5;

	pHead->wLen = sizeof(TRxFm_Head_CSG) + sizeof(TRxFm_Data_CSG);

	if (pHead->byCtrl&BIT5)
	{
		CHECKPTR0(pSrc);
		CHECKPTR0(pDes);
		pAddr = (Data_Addr_CSG *)(pHead+1);
		MDByte2DWW(pSrc,&dwAddr,&wAddr);
		pAddr->dwAddr_SRC = dwAddr;
		pAddr->wAddr_SRC = wAddr;
		MDByte2DWW(pDes,&dwAddr,&wAddr);
		pAddr->dwAddr_DST = dwAddr;
		pAddr->wAddr_DST = wAddr;
		pData = (TRxFm_Data_CSG *)(pAddr+1);
		pHead->wLen += sizeof(Data_Addr_CSG);
	}
	else
		pData = (TRxFm_Data_CSG *)(pHead+1);

	if (pBuf)
	{
		pPtr = (BYTE *)(pData+1);
		memcpy(pPtr,pBuf,wLen);
		pHead->wLen += wLen;
	}
	pData->byAFN = byAfn;
	if (pHead->byCtrl&BIT6)
		pData->bySEQ = pRouterApp->bySEQ++;
	else
		pData->bySEQ = pRouterApp->byRecSEQ;

	pData->dwDI = dwDI;
	pTail = (TRxFm_Tail_CSG *)(pRouterTx->pBuf+pHead->wLen);
	pTail->byCS = CheckSum(&pHead->byCtrl,(DWORD)(pHead->wLen-sizeof(BYTE)-sizeof(WORD)));
	pTail->byE16 = 0x16;
	pHead->wLen += sizeof(TRxFm_Tail_CSG);
	pRouterTx->dwWptr = pHead->wLen;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : QueryVerInfo
//	函数功能 : 查询厂商代码及版本信息
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月5日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BOOL QueryVerInfo(void)
{
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
BYTE *pResult;
BYTE *pPtr = NULL;

	if (RouterTxCmd(AFN03,0xE8000302,NULL,0,1000,3,&pResult))
	{
		pHead = (TRxFm_Head_CSG *)pResult;
		CHECKPTR(pHead,FALSE);
		if (pHead->byCtrl&BIT5)
		{
			pAddr = (Data_Addr_CSG *)(pHead+1);
			pData = (TRxFm_Data_CSG *)(pAddr+1);
		}
		else
			pData = (TRxFm_Data_CSG *)(pHead+1);
		pPtr = (BYTE *)(pData+1);
		RecVerInfo(pPtr);
		return TRUE;
	}
	else
		return FALSE;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : QueryMainAddr
//	函数功能 : 查询主节点地址，并检查是否一致
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BOOL QueryMainAddr(void)
{
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
TRouter_CSG *pRouterApp = NULL;
BYTE *pResult;
BYTE *pPtr = NULL;
WORD wMainAddr;
DWORD dwMainAddr;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,FALSE);
	if (RouterTxCmd(AFN03,0xE8000303,NULL,0,1000,3,&pResult))
	{
		pHead = (TRxFm_Head_CSG *)pResult;
		CHECKPTR(pHead,FALSE);
		if (pHead->byCtrl&BIT5)
		{
			pAddr = (Data_Addr_CSG *)(pHead+1);
			pData = (TRxFm_Data_CSG *)(pAddr+1);
		}
		else
			pData = (TRxFm_Data_CSG *)(pHead+1);
		pPtr = (BYTE *)(pData+1);
		dwMainAddr = MDW(pPtr[3],pPtr[2],pPtr[1],pPtr[0]);
		wMainAddr = MW(pPtr[5],pPtr[4]);
		if ((pRouterApp->dwMainAddr==dwMainAddr) && (pRouterApp->wMainAddr==wMainAddr))
			return TRUE;
		else
			return FALSE;
	}
	else
		return FALSE;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecRouFrame_CSG
//	函数功能 : 接收路由报文帧
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月5日
//	返 回 值 : void
//	参数说明 : HPARA pBuf
//////////////////////////////////////////////////////////////////////////
void RecRouFrame_CSG(HPARA pBuf)
{
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
TRouter_CSG *pRouterApp = NULL;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	pHead = (TRxFm_Head_CSG *)pBuf;
	CHECKPTR0(pHead);
	pRouterApp->byRecCtrl = pHead->byCtrl;
	if (pHead->byCtrl&BIT5)
	{
		pAddr = (Data_Addr_CSG *)(pHead+1);
		pData = (TRxFm_Data_CSG *)(pAddr+1);
	}
	else
		pData = (TRxFm_Data_CSG *)(pHead+1);
	if (pHead->byCtrl&BIT6)
		pRouterApp->byRecSEQ = pData->bySEQ;
	switch(pData->byAFN)
	{
	case AFN00:
		break;
	case AFN01:
		break;
	case AFN02:
		Deal_AFN02(pData);
		break;
	case AFN03:
		Deal_AFN03(pData);
		break;
	case AFN04:
		break;
	case AFN05:
		Deal_AFN05(pData);
		break;
	case AFN06:
		Deal_AFN06(pData);
		break;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : Deal_AFN02
//	函数功能 : 处理AFN02相关报文
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月20日
//	返 回 值 : void
//	参数说明 : HPARA pBuf
//////////////////////////////////////////////////////////////////////////
void Deal_AFN02(HPARA pBuf)
{
TRouter_CSG *pRouter = NULL;
TRxFm_Data_CSG *pData = NULL;
BYTE *pPtr = NULL;

	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);

	pData = (TRxFm_Data_CSG *)pBuf;
	CHECKPTR0(pData);
	pPtr = (BYTE *)(pData+1);
	switch(pData->dwDI)
	{
	case 0xE8000203:
		RecUnCompleteTask(pPtr);
		break;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : Deal_AFN03
//	函数功能 : 处理AFN03相关报文
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月5日
//	返 回 值 : void
//	参数说明 : HPARA pBuf
//////////////////////////////////////////////////////////////////////////
void Deal_AFN03(HPARA pBuf)
{
TRouter_CSG *pRouter = NULL;
TRxFm_Data_CSG *pData = NULL;
WORD wData = 0;
BYTE *pPtr = NULL;

	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);

	pData = (TRxFm_Data_CSG *)pBuf;
	CHECKPTR0(pData);
	pPtr = (BYTE *)(pData+1);
	switch(pData->dwDI)
	{
	case 0xE8000302:
		RecVerInfo(pPtr);
		RouterTxCmdEx(AFN00,0xE8010001,&wData,sizeof(WORD),FALSE);
		pRouter->byInitStatus = MODULE_INIT;
		DeleteUpDateFile();
		break;
	case 0xE8000307:
		RecSearchInfo(pPtr);
		break;
	case 0xE8000305:
		RecIDNum(pPtr);
		break;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : Deal_AFN05
//	函数功能 : 处理AFN05相关报文
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月5日
//	返 回 值 : void
//	参数说明 : HPARA pBuf
//////////////////////////////////////////////////////////////////////////
void Deal_AFN05(HPARA pBuf)
{
TRxFm_Data_CSG *pData = NULL;
WORD wData = 0;
BYTE *pPtr = NULL;

	pData = (TRxFm_Data_CSG *)pBuf;
	CHECKPTR0(pData);
	pPtr = (BYTE *)(pData+1);
	switch(pData->dwDI)
	{
	case 0xE8050501:
		RecUpTaskData(pPtr);
		break;
	case 0xE8050503:
		RecSearchRes(pPtr);
		break;
	case 0xE8050504:
		RecSearchStop();
		return;
	case 0xE8050505:
		RecUpTaskStatus(pPtr);
		break;
	case 0xE80505F0:
		RecOverPlatInfo(pPtr);
		break;
	}
	RouterTxCmdEx(AFN00,0xE8010001,&wData,sizeof(WORD),FALSE);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : Deal_AFN06
//	函数功能 : 处理AFN06相关报文
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月13日
//	返 回 值 : void
//	参数说明 : HPARA pBuf
//////////////////////////////////////////////////////////////////////////
void Deal_AFN06(HPARA pBuf)
{
TRxFm_Data_CSG *pData = NULL;

	pData = (TRxFm_Data_CSG *)pBuf;
	CHECKPTR0(pData);
	switch(pData->dwDI)
	{
	case 0xE8060601:
		SendDeviceTime();
		break;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecVerInfo
//	函数功能 : 接收厂商代码及版本信息
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月5日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RecVerInfo(BYTE *pBuf)
{
TLocalModuleInfo *pModuleInfo = NULL;
TRouter_CSG *pRouterApp = NULL;
WORD wData;
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	pModuleInfo = (TLocalModuleInfo *)pBuf;
	CHECKPTR0(pModuleInfo);
	pRouterApp->byCommMode = pModuleInfo->byCommMode&0x0F;
	pRouterApp->wMaxMessSize = pModuleInfo->wMaxMessSize;
	pRouterApp->wMaxFileSize = pModuleInfo->wMaxFileSize;
	pRouterApp->byUpdateIdle = pModuleInfo->byUpdateIdle;
	if (pRouterApp->byUpdateIdle == 0xFF)				//默认路由升级操作时间
		pRouterApp->byUpdateIdle = 0x14;		
	pRouterApp->wMaxIDNum = pModuleInfo->wMaxNodeNum;
	pRouterApp->wIDNum = pModuleInfo->wCurNodeNum;
	pRouterApp->wMaxRWNum = pModuleInfo->wMaxReadNum;
	pRouterApp->wMainAddr = pModuleInfo->wMainAddr;
	pRouterApp->dwMainAddr = pModuleInfo->dwMainAddr;
	memcpy(pRouterApp->byProRelDate,pModuleInfo->byProRelDate,3);
	pRouterApp->byProRelDate[3] = '\0';
	memcpy(pRouterApp->szFactory,pModuleInfo->szFac,2);
	pRouterApp->szFactory[2] = '\0';
	memcpy(pRouterApp->szChip,pModuleInfo->szChip,2);
	pRouterApp->szChip[2] = '\0';
	pRouterApp->dwVerTime = MDW(0,pModuleInfo->byVerTime[2],pModuleInfo->byVerTime[1],pModuleInfo->byVerTime[0]);
	pRouterApp->wVer = MW(pModuleInfo->byVer[1],pModuleInfo->byVer[0]);
	pRouterApp->bLogon = TRUE;
	wData = MW(pModuleInfo->szFac[1],pModuleInfo->szFac[0]);
	switch(wData)
	{
	case 0x4643:
	case 0x4346:
		pRouterApp->byChipType = MCHIP_FC;
		break;
	case 0x5443:
	case 0x4354:
		pRouterApp->byChipType = MCHIP_TC;
		break;
	case 0x5248:
	case 0x4852:
		pRouterApp->byChipType = MCHIP_HR;
		break;
	default:
		pRouterApp->byChipType = MCHIP_UNKNOWN;
		break;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecIDNum
//	函数功能 : 接收从节点数量
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RecIDNum(BYTE *pBuf)
{
TRouter_CSG *pRouterApp = NULL;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	pRouterApp->wIDNum = MW(pBuf[1],pBuf[0]);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecUpTaskData
//	函数功能 : 接收任务上报数据
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月12日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
//////////////////////////////////////////////////////////////////////////
void RecUpTaskData(BYTE *pBuf)
{
TRouter_CSG *pRouterApp = NULL;
TMP *pMp = NULL;
BYTE *pData = NULL;
WORD wTaskNo;
BYTE byLen;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	pData = pBuf;
	wTaskNo = MW(pData[1],pData[0]);
	pRouterApp->wTaskNo = wTaskNo;
	pData += 2;
	byLen = *pData;
	pData ++;

	if (wTaskNo == TRANSTASK_NO)
	{
		pRouterApp->byTransLen = byLen>MAX_TRANSLEN_RX?MAX_TRANSLEN_RX:byLen;		
		memcpy(pRouterApp->byTransBuf,pData,pRouterApp->byTransLen);
	}
	else
	{
		pMp = pGetMP(pRouterApp->MpTask.TInfo[wTaskNo].wMPNo);
		if (pMp)
		{
			pMp->Cfg.Met.tMeterWork.byReCnt = 0;
			if(byLen >= MIN_RX645FM_SIZE)
			{
				DealRecData(pData,byLen,wTaskNo);
				if (IsMp97Drive(pRouterApp->MpTask.TInfo[wTaskNo].wMPNo))
					SetCJTaskFlag(pRouterApp->MpTask.TInfo[wTaskNo].wMPNo,BIT1|BIT2);
				else
					SetCJTaskFlag(pRouterApp->MpTask.TInfo[wTaskNo].wMPNo,BIT1);	
			}
		}
	}
	Task_Clean(wTaskNo);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecUpTaskStatus
//	函数功能 : 接收任务状态
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月13日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
//////////////////////////////////////////////////////////////////////////
void RecUpTaskStatus(BYTE *pBuf)
{
TASK_STATUS *pStatus = NULL;
TRouter_CSG *pRouterApp = NULL;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);

	pStatus = (TASK_STATUS *)pBuf;	
	if (pStatus->byStatus == TASK_NOACK)
	{
		if (pStatus->wTaskID == TRANSTASK_NO)
			pRouterApp->byTransLen = 0xFF;
				
		Task_Clean(pStatus->wTaskID);
	}

	if (pStatus->byStatus == TASK_SUCC)
		Task_Clean(pStatus->wTaskID);	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecUnCompleteTask
//	函数功能 : 接收未完成任务
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月13日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
//////////////////////////////////////////////////////////////////////////
void RecUnCompleteTask(BYTE *pBuf)
{
TRouter_CSG *pRouterApp = NULL;
WORD wUnCompleteTask;
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	wUnCompleteTask = MW(pBuf[1],pBuf[0]);
	if (wUnCompleteTask != pRouterApp->wUnCompleteTask)
		pRouterApp->byInitStatus = MODULE_READY;

	pRouterApp->byCheckTimes = 0;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : SendDeviceTime
//	函数功能 : 发送集中器时间
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月13日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void SendDeviceTime(void)
{
DATATYPE_TIME DeviceTime;
TTime Time;	

	GetTime(&Time);
	DeviceTime.bySec = Bin2Bcd(Time.Sec);
	DeviceTime.byMin = Bin2Bcd(Time.Min);
	DeviceTime.byHou = Bin2Bcd(Time.Hour);
	DeviceTime.byDay = Bin2Bcd(Time.Day);
	DeviceTime.byMon = Bin2Bcd(Time.Mon);
	DeviceTime.byYea = Bin2Bcd((BYTE)(Time.wYear-2000));
	RouterTxCmdEx(AFN06,0xE8060601,&DeviceTime,sizeof(DATATYPE_TIME),FALSE);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : DelIDPara
//	函数功能 : 删除档案参数
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年6月21日
//	返 回 值 : void
//	参数说明 : IDDELARRY *pBuf删除列表
//////////////////////////////////////////////////////////////////////////
void DelIDPara(IDDELARRY *pBuf)
{
TRouter_CSG *pRouterApp = NULL;
IDPARA *pIDArry = NULL;
IDPARA IDArry;
BYTE byPack;
BYTE byIndex;
BYTE byNum;

	CHECKPTR0(pBuf);

	pIDArry = &IDArry;
	CHECKPTR0(pIDArry);

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);

	byPack = (pBuf->byDelNum+9)/MAX_DEALIDNUM;
	byNum = (pBuf->byDelNum%MAX_DEALIDNUM)?pBuf->byDelNum%MAX_DEALIDNUM:MAX_DEALIDNUM;
	for (byIndex=0;byIndex<byPack;byIndex++)
	{
		if (byIndex == (byPack-1))
		{
			pIDArry->byNum = byNum;
			memcpy(&pIDArry->ParaArry[0],&pBuf->ParaArry[byIndex*MAX_DEALIDNUM],sizeof(IDADDR)*byNum);
		}
		else
		{
			pIDArry->byNum = MAX_DEALIDNUM;
			memcpy(&pIDArry->ParaArry[0],&pBuf->ParaArry[byIndex*MAX_DEALIDNUM],sizeof(IDADDR)*MAX_DEALIDNUM);			
		}
		if (DealIDPara(FALSE,pIDArry))
			memset(pIDArry,0,sizeof(IDPARA));
		else
		{
			InitIDPara();
			pRouterApp->wIDNum = 0;
			return;
		}
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : DealIDPara
//	函数功能 : 处理档案参数
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : BOOL
//	参数说明 : BOOL bFlag TRUE 表示添加 FALSE 表示删除,IDPARA *pBuf待处理内容
//////////////////////////////////////////////////////////////////////////
BOOL DealIDPara(BOOL bFlag,IDPARA *pBuf)
{
WORD wLen;
BYTE *pRes;
	
	CHECKPTR(pBuf,FALSE);
	if (pBuf->byNum > MAX_DEALIDNUM)
	{
		wLen = MAX_DEALIDNUM *sizeof(IDADDR);	//从节点地址
		pBuf->byNum = MAX_DEALIDNUM;
	}
	else
		wLen = pBuf->byNum*sizeof(IDADDR);		//从节点地址

	wLen += sizeof(BYTE);						//从节点数量	
	
	if (bFlag)
	{
		if (RouterTxCmd(AFN04,0xE8020402,pBuf,wLen,5000,3,&pRes))
			return RecFrame_ACK(pRes);
		else
			return FALSE;
	}
	else
	{
		if (RouterTxCmd(AFN04,0xE8020403,pBuf,wLen,5000,3,&pRes))
			return RecFrame_ACK(pRes);
		else
			return FALSE;		
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : CheckIDPara_CSG
//	函数功能 : 检查档案参数
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BOOL CheckIDPara_CSG(void)
{
TRouter_CSG *pRouter = NULL;
TGy *pGy = NULL;
TMP *pMp = NULL;
TMPInfo *pDI = NULL;
IDPARA *pIDArry = NULL;
IDDELARRY *pDelArry= NULL;
IDPARA IDArry;
IDDELARRY DelArry;
BYTE byIndex;
BYTE byCheckTimes;
WORD wIndex;
WORD wIDNum;
WORD wPack;
WORD wAddr;
BOOL bChange;
DWORD dwAddr;

	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);
	pGy = GetRouterGy_CSG();
	CHECKPTR(pGy,FALSE);
	pDelArry = &DelArry;

	if (InitTask() == FALSE)
		return FALSE;
	
 	if (pGy->wMPNum)
	{
		for (byCheckTimes=0;byCheckTimes<MAX_CHECKIDTIMES;byCheckTimes++)
		{
			bChange = FALSE;
			ClearAllSynFlag();
			memset(pDelArry,0,sizeof(pDelArry));
			wIDNum = GetIDNum();
			if (wIDNum)
			{			
				wPack = (wIDNum+9)/MAX_DEALIDNUM;
				for (wIndex=0;wIndex<wPack;wIndex++)
				{
					if (wIndex == (wPack-1))
						pIDArry = pGetIDInfo((WORD)(wIndex*MAX_DEALIDNUM),(BYTE)((wIDNum%MAX_DEALIDNUM)?wIDNum%MAX_DEALIDNUM:MAX_DEALIDNUM));
					else
						pIDArry = pGetIDInfo((WORD)(wIndex*MAX_DEALIDNUM),MAX_DEALIDNUM);
					if (pIDArry)
					{
						for (byIndex=0;byIndex<pIDArry->byNum;byIndex++)
						{
							MDByte2DWW((BYTE *)&pIDArry->ParaArry[byIndex],&dwAddr,&wAddr);
							pMp = pGetMPEx_CSG(dwAddr,wAddr);
							if (pMp)
							{
								if (pMp->byValid == TRUE)
									pMp->bySynFlag |= BIT0;
								else
								{
									bChange = TRUE;
									if (pDelArry->byDelNum >= MAX_DEL_NUM)
										break;
									else
										memcpy(&pDelArry->ParaArry[pDelArry->byDelNum++],&pIDArry->ParaArry[byIndex],6);									
								}
							}
							else
							{
								bChange = TRUE;
								if (pDelArry->byDelNum >= MAX_DEL_NUM)
									break;
								else
									memcpy(&pDelArry->ParaArry[pDelArry->byDelNum++],&pIDArry->ParaArry[byIndex],6);
							}
						}
						if (pDelArry->byDelNum >= MAX_DEL_NUM)
						{
							ClearAllSynFlag();
							if (InitIDPara())
							{
								pDelArry->byDelNum = 0;
								pRouter->wIDNum = 0;
							}
							break;
						}
					}
				}
				if(bChange == FALSE)
				{
					if (wIDNum == pGy->wMPNum)
						bChange = FALSE;
					else
						bChange = TRUE;
				}				
			}
			else
				bChange = TRUE;

			if (bChange)
			{
				if (pDelArry->byDelNum)
				{
					DelIDPara(pDelArry);
					pDelArry->byDelNum = 0;
				}

				pIDArry = &IDArry;
				pIDArry->byNum = 0;
				memset(pIDArry->ParaArry,0,sizeof(pIDArry->ParaArry));
				pDI = pGy->apDI;
				CHECKPTR(pDI,FALSE);
				for (wIndex=0;wIndex<pGy->wMPNum;wIndex++,pDI++)
				{
					pMp = pGetMP(pDI->wMPNo);
					if (pMp)
					{
						if (pMp->byValid == FALSE)
							continue;
					
						if ((pMp->bySynFlag&BIT0) == 0)
						{
							if (pIDArry->byNum >= MAX_DEALIDNUM)
							{
								DealIDPara(TRUE,pIDArry);
								pIDArry->byNum = 0;
								memset(pIDArry->ParaArry,0,sizeof(pIDArry->ParaArry));
							}
							pMp->bySynFlag |= BIT0;
							MDDWW2Byte(pMp->Cfg.Met.dwAddr,pMp->Cfg.Met.wAddrEx,(BYTE *)&pIDArry->ParaArry[pIDArry->byNum++]);
						}
					}
				}
				if (pIDArry->byNum)
				{
					DealIDPara(TRUE,pIDArry);
					pIDArry->byNum = 0;
					memset(pIDArry->ParaArry,0,sizeof(pIDArry->ParaArry));
				}
			}
			else
				return TRUE;
		}
		return TRUE;
	}
	else
	{
		if (InitIDPara())
		{
			pRouter->wIDNum = 0;
			return TRUE;
		}
		else
			return FALSE;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : ClearAllSynFlag
//	函数功能 : 清除所有测量点同步标志
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void ClearAllSynFlag(void)
{
TGy *pGy = NULL;
TMPInfo *pDI = NULL;
TMP *pMp = NULL;
WORD wIndex;

	pGy = GetRouterGy_CSG();
	CHECKPTR0(pGy);

	if (pGy->wMPNum)
	{
		pDI = pGy->apDI;
		CHECKPTR0(pDI);
		for (wIndex=0;wIndex<pGy->wMPNum;wIndex++,pDI++)
		{
			pMp = pGetMP(pDI->wMPNo);
			if (pMp)
				pMp->bySynFlag &= ~BIT0;
		}
	}	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : GetIDNum
//	函数功能 : 获取路由结点数量
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
WORD GetIDNum(void)
{
TRouter_CSG *pRouter = NULL;
BYTE *pRes;
WORD wIDNum = 0;
	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);
	if (RouterTxCmd(AFN03,0xE8000305,NULL,NULLP,1000,3,&pRes))
	{
		RecRouFrame_CSG(pRes);
		wIDNum = pRouter->wIDNum;
	}
	return wIDNum;	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : pGetIDInfo
//	函数功能 : 获取路由结点信息
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
IDPARA *pGetIDInfo(WORD wStartNo,BYTE byNum)
{
TRouter_CSG *pRouter = NULL;
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
BYTE *pPtr;
BYTE *pRes;
WORD wData;
BYTE byData[3];

	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);

	byData[0] = LOBYTE(wStartNo);
	byData[1] = HIBYTE(wStartNo);
	byData[2] = byNum;
	if (RouterTxCmd(AFN03,0xE8030306,byData,3,5000,3,&pRes))
	{
		pHead = (TRxFm_Head_CSG *)pRes;

		pRouter->byRecCtrl = pHead->byCtrl;
		if (pHead->byCtrl&BIT5)
		{
			pAddr = (Data_Addr_CSG *)(pHead+1);
			pData = (TRxFm_Data_CSG *)(pAddr+1);
		}
		else
			pData = (TRxFm_Data_CSG *)(pHead+1);
		
		if (pHead->byCtrl&BIT6)
			pRouter->byRecSEQ = pData->bySEQ;

		if ((pData->byAFN==AFN03) && (pData->dwDI==0xE8040306))
		{
			pPtr = (BYTE *)(pData+1);
			pPtr += 2;//跳过从节点总数量
			return (IDPARA *)pPtr;
		}
		else
		{
			wData = 0;
			RouterTxCmdEx(AFN00,0xE8010001,&wData,sizeof(WORD),FALSE);
			return NULL;
		}
	}
	else
		return NULL;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : pGetMPEx_CSG
//	函数功能 : 获取表计信息
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 张顺
//	时    间 : 2017年1月10日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
TMP *pGetMPEx_CSG(DWORD dwAddr, WORD wAddrEx)
{
TGy *pGy = NULL;
TMPInfo *pDI= NULL;
TMP *pMP = NULL;
WORD wMPNum;
WORD wIndex;

	pGy = GetRouterGy_CSG();
	CHECKPTR(pGy,NULL);
	wMPNum = pGy->wMPNum;
	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(pMP)
		{
			if((dwAddr == pMP->Cfg.Met.dwAddr)&&(wAddrEx == pMP->Cfg.Met.wAddrEx))
				return pMP;
		}
	}
	return NULL;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : AddTask
//	函数功能 : 添加任务
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月16日
//	返 回 值 : BOOL
//	参数说明 : HPARA pData,WORD wLen,BYTE *pSrc,BYTE *pDes
//////////////////////////////////////////////////////////////////////////
BOOL AddTask(HPARA pData,WORD wLen,BYTE *pSrc,BYTE *pDes)
{
TGy *pRouterGy = NULL;
TPort *pRouterPort = NULL;
TPort *pPort = NULL;
TTx *pRouterTx = NULL;
BYTE *pRes;
BYTE byRes;
BYTE byTimes;
DWORD dwLen;
BOOL bRes;

	pRouterGy = GetRouterGy_CSG();
	CHECKPTR(pRouterGy,FALSE);
	pRouterPort = GetRouterPort_CSG();
	CHECKPTR(pRouterPort,FALSE);
	pRouterTx = GetRouterTx_CSG();
	CHECKPTR(pRouterTx,FALSE);	
	
	pRouterGy->byJLFlag = TRUE; //锁定端口防止RxMonitor抢先接收数据
	RouterPortRxClear(pRouterPort);
	pRouterTx->dwRptr = 0;
	pRouterTx->dwWptr = 0;
	MakeRTFrame_CSG(AFN02, 0xE8020201, pData, wLen,pSrc,pDes);
	RouterTxDirect();
	byTimes = MAXRETRYCNT;
	bRes = FALSE;
	while (byTimes--)
	{
		pRes = RouterRxDirect(5*1000,&byRes,&dwLen);
		if(byRes == MAT_OK)
		{
			if (TRUE == RecFrame_ACK(pRes))
			{
				bRes = TRUE;
				break;
			}
			else
			{
				pPort = (TPort*)GethPort();
				if(pPort == pRouterPort)
					RecRouFrame_CSG(pRes);				
			}
		}
		else
			break;	
	}
	pRouterGy->byJLFlag = FALSE; //释放端口
	return bRes;
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : DeletTask
//	函数功能 : 删除任务
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月16日
//	返 回 值 : BOOL
//	参数说明 : WORD wTaskNo
//////////////////////////////////////////////////////////////////////////
BOOL DeleteTask(WORD wTaskNo)
{
BYTE *pRes;	

	if (RouterTxCmd(AFN02, 0xE8020202,(BYTE *)&wTaskNo,sizeof(WORD),2000,1,&pRes))
		return RecFrame_ACK(pRes);
	else
		return FALSE;	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : CheckUnCompleteTask
//	函数功能 : 检查未完成任务数量
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月16日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void CheckUnCompleteTask(void)
{
	RouterTxCmdEx(AFN02,0xE8000203,NULL,NULLP,TRUE);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : ClearAllFoundMet
//	函数功能 : 清除搜表结果
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月10日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void ClearAllFoundMet(void)
{
TSysData *pSysData = gpSysData;
WORD wIndex;

	pSysData->addNewMeterNum = 0;
	for (wIndex=0;wIndex<MAX_MP_NUM;wIndex++)
	{
		pSysData->NewMeter[wIndex].byDelFlag = 0;
		memset(pSysData->NewMeter[wIndex].byAddress,0,sizeof(pSysData->NewMeter[wIndex].byAddress));
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : WriteFoundMet
//	函数功能 : 记录搜到表计
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月10日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void WriteFoundMet(BYTE *pAddr,BYTE byFlag)
{
TSysData *pSysData = gpSysData;
WORD wIndex;

	for (wIndex=0;wIndex<MAX_MP_NUM;wIndex++)
	{
		if (pSysData->NewMeter[wIndex].byDelFlag&BIT7)
		{
			if (memcmp(pAddr,pSysData->NewMeter[wIndex].byAddress,6) == 0)
				return;
		}
		else
		{
			pSysData->NewMeter[wIndex].byDelFlag = BIT7;
			pSysData->NewMeter[wIndex].byDelFlag |= byFlag;
			memcpy(pSysData->NewMeter[wIndex].byAddress,pAddr,sizeof(pSysData->NewMeter[wIndex].byAddress));
			pSysData->addNewMeterNum ++;
			return;			
		}
	}	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : StartNewSearch
//	函数功能 : 启动新一轮从节点注册
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月13日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BOOL StartNewSearch(void)
{
BYTE *pRes;	

	ClearAllFoundMet();	
	if (RouterTxCmd(AFN04,0xE8020405,NULL,NULLP,2000,1,&pRes))
		return RecFrame_ACK(pRes);
	else
		return FALSE;	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : StopNewSearch
//	函数功能 : 停止从节点注册
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月13日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BOOL StopNewSearch(void)
{
BYTE *pRes;
	
	CheckNodeInfo();
	CheckUnknownMet();

	if (RouterTxCmd(AFN04,0xE8020406,NULL,NULLP,2000,1,&pRes))
		return RecFrame_ACK(pRes);
	else
		return FALSE;	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecSearchStop
//	函数功能 : 接收从节点主动上报结束
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月13日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RecSearchStop(void)
{
TRouter_CSG *pRouter = NULL;
WORD wData = 0;
	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	RouterTxCmdEx(AFN00,0xE8010001,&wData,sizeof(WORD),FALSE);

	CheckNodeInfo();
	CheckUnknownMet();
	
	pRouter->byWorkStatus = WORK_COLLECT;	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : CheckSearchInfo
//	函数功能 : 检查从节点主动注册进度
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月13日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void CheckSearchInfo(void)
{
	RouterTxCmdEx(AFN03,0xE8000307,NULL,NULLP,TRUE);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecSearchInfo
//	函数功能 : 接收从节点主动注册进度
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月13日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RecSearchInfo(BYTE *pBuf)
{
TRouter_CSG *pRouter = NULL;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	if (*pBuf == SEARCH_STOP)
	{
		CheckNodeInfo();
		CheckUnknownMet();
		pRouter->byWorkStatus = WORK_COLLECT;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecSearchRes
//	函数功能 : 接收从节点主动注册信息
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月13日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RecSearchRes(BYTE *pBuf)
{
TSysData *pSysData = gpSysData;
TMP *pMp = NULL;
DWORD dwAddr;
WORD wAddr;
BYTE byNum;
BYTE byIndex;

	byNum = *pBuf;
	pBuf += 1;
	for (byIndex=0;byIndex<byNum;byIndex++)
	{
		MDByte2DWW(pBuf,&dwAddr,&wAddr);
		pMp = pGetMPEx_CSG(dwAddr,wAddr);
		if (pMp == NULL)
			WriteFoundMet(pBuf,BIT0);
		else
			WriteFoundMet(pBuf,~BIT0);
		pBuf += 6;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ResetCollect_CSG
//	函数功能 : 重新抄表
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年6月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ResetCollect_CSG(void)
{
TRouter_CSG *pRouter = NULL;
	
	pRouter = (TRouter_CSG *)GetRouterApp_CSG();
	CHECKPTR0(pRouter);	
	pRouter->byInitStatus = MODULE_INIT;	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsMp97Drive
//	函数功能 : 判断测量点规约是否为97规约
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年6月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL IsMp97Drive(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);

	if(pMP)
		return pMP->Cfg.Met.wDrvID==10?TRUE:FALSE;
	else
		return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : FreshGatherInfo
//	函数功能 : 更新数据采集信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年6月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void FreshGatherInfo(void)
{
TRouter_CSG *pRouter = NULL;
TMPSData *p = gMPSData;
TMP *pMp = NULL;
WORD wNo;
WORD wMPNo;
WORD wCollectOkNum;
WORD wVipOkNum;
DWORD dwTime; 
static DWORD dwLastTime	 = 0;
BOOL bFinished=TRUE;
	
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);	
	dwTime = indw(MREG_Y2KSECS);
	COMPARECHK0(dwLastTime,dwTime);
	COMPARECHK(dwLastTime,dwTime);
	wCollectOkNum = 0;
	wVipOkNum = 0;

	if (pRouter->wIDNum)
	{
		if((dwTime-dwLastTime) < CYCLE_FRESHINFO)
			return;

		dwLastTime = dwTime;
		
		for(wNo=0;wNo<MAX_MP_NUM;wNo++)
		{
			wMPNo	= (WORD)(wNo+MP_STARTNO);
			pMp = pGetMP(wMPNo);
			if (pMp)
			{
				if (pMp->byValid == FALSE)
					continue;
				if (pMp->Cfg.Met.byPortNo == PORT_ZB)
				{
					if(p->mpSingData1[wNo].DSingMPCI[0].dwValidFlag & BIT0)
					{				
						wCollectOkNum ++;
						if(IsVipMP(wNo))
							wVipOkNum ++;
					}
					else
						bFinished = FALSE;	
				}
			}			
		}

		pRouter->wCollectOkNum = wCollectOkNum;
		pRouter->wVIPOkNum = wVipOkNum;
		
		if(bFinished)
		{
			if (pRouter->bCollectOkFlag == FALSE)
			{
				pRouter->bCollectOkFlag = TRUE;
				pRouter->dwEndTime = Time2Sec(&gSysTime);
			}		
		}
	}	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : FreshIDPara_CSG
//	函数功能 : 刷新路由节点参数
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年6月21日
//	返 回 值 : void
//	参数说明 : bThisTime - 1:立即执行同步 0:延时30s执行
///////////////////////////////////////////////////////////////
void FreshIDPara_CSG(BOOL bThisTime)
{
TRouter_CSG *pRouter = NULL;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);

	if(Var.bySysInit & BIT0)
	{		
		if(bThisTime)
			pRouter->dwFreshIDTime = (DWORD)(gdwRunCount-30*1000);
		else
			pRouter->dwFreshIDTime = gdwRunCount;
		pRouter->bFreshIDFlag = TRUE;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : pGetRouterInfo_CSG
//	函数功能 : 获取路由信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年8月14日
//	返 回 值 : BOOL
//	参数说明 : pRouInfo 路由信息指针
///////////////////////////////////////////////////////////////
BOOL pGetRouterInfo_CSG(TRouterInfo_CSG *pRouInfo)
{
TRouter_CSG *pRouter = NULL;

	CHECKPTR(pRouInfo,FALSE);
	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);

	memcpy(pRouInfo->szFactory,pRouter->szFactory,sizeof(pRouter->szFactory));
	memcpy(pRouInfo->szChip,pRouter->szChip,sizeof(pRouter->szChip));
	pRouInfo->dwVerTime = pRouter->dwVerTime;
	pRouInfo->wIDNum = pRouter->wIDNum;
	pRouInfo->wCollectOkNum = pRouter->wCollectOkNum;
	pRouInfo->dwStarTime = pRouter->dwStarTime;
	pRouInfo->dwEndTime = pRouter->dwEndTime;
	pRouInfo->bCollectOkFlag = pRouter->bCollectOkFlag;
	pRouInfo->wVer = pRouter->wVer;
	return TRUE;
}
////////////////////////////////////////////
//	函 数 名 : SetAllFlag
//	函数功能 : 设置数据采集标识
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2017年1月12日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void SetAllFlag(void)
{
TGy *pGy = NULL;
TMP *pMP = NULL;
WORD wIndex;
WORD wMPNum;

	pGy = GetRouterGy_CSG();
	CHECKPTR0(pGy);
	wMPNum = pGy->wMPNum;
	pGy->pDI = pGy->apDI;
	for (wIndex=0;wIndex<wMPNum;wIndex++,pGy->pDI++)
	{
		pMP = pGetMP(pGy->pDI->wMPNo);
		if (pMP)
		{			
			if (IsMp97Drive(pGy->pDI->wMPNo))
				SetDataDIFlag(BIT1,pMP->Cfg.Met.byUserType);
			else
				SetDataDIFlag(BIT0,pMP->Cfg.Met.byUserType);			
		}	
	}
}
////////////////////////////////////////////
//	函 数 名 : SetDataDIFlag
//	函数功能 : 设置数据采集标识
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2017年8月15日
//	返 回 值 : void
//	参数说明 : byFlag  BIT0-日、月冻结数据采集标识BIT1-普通用户实时数据采集标识BIT2-重点用户及曲线数据采集标识
////////////////////////////////////////////
void SetDataDIFlag(BYTE byFlag,BYTE byType)
{
DWORD dwDMDataMode=sys_CSGGetDMDataMode();

	if (byFlag&BIT0)
	{
		if ((byType&0x30) == 0x30)
		{
			if((dwDMDataMode & BIT0) == 0)
			{
				SetSFlag(MSF_DTM,0);		//日冻结时标
				SetSFlag(MSF_DAP,0);		//日冻结数据采集标识
				SetSFlag(MSF_DRP,0);
				SetSFlag(MSF_DAR,0);
				SetSFlag(MSF_DRR,0);
			}
			SetSFlag(MSF_MAP,0);			//月冻结数据采集标识
			SetSFlag(MSF_MRP,0);
			SetSFlag(MSF_MAR,0);
			SetSFlag(MSF_MRR,0);
		}
		else
		{
			if((dwDMDataMode & BIT0) == 0)
			{
				SetSFlag(MSF_DTM,0);		//日冻结时标
				SetSFlag(MSF_DAP,0);		//日冻结数据采集标识
				SetSFlag(MSF_DAR,0);
			}
			SetSFlag(MSF_MAP,0);			//月冻结数据采集标识
			SetSFlag(MSF_MAR,0);
		}
	}
	if (byFlag&BIT1)						//用户实时数据采集标识
	{
		if ((byType&0x30) == 0x30)
		{
			SetSFlag(MSF_V,0);
			SetSFlag(MSF_VA,0);
			SetSFlag(MSF_I,0);
			SetSFlag(MSF_IA,0);
			SetSFlag(MSF_P,0);
			SetSFlag(MSF_Q,0);
			SetSFlag(MSF_PE,0);
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_AP0,0);
			SetSFlag(MSF_AR,0);
			SetSFlag(MSF_AR0,0);
			SetSFlag(MSF_RP,0);
			SetSFlag(MSF_RP0,0);
			SetSFlag(MSF_RR,0);
			SetSFlag(MSF_RR0,0);
			SetSFlag(MSF_R1,0);
			SetSFlag(MSF_R2,0);
			SetSFlag(MSF_R3,0);
			SetSFlag(MSF_R4,0);
			SetSFlag(MSF_DATE,0);
			SetSFlag(MSF_TIME,0);
			SetSFlag(MSF_CNT_COVER,0);
			SetSFlag(MSF_LP_CNT,0);
			SetSFlag(MSF_LP_TIME_TOTAL,0);
			SetSFlag(MSF_LP_TIME_HAPPEN,0);
			SetSFlag(MSF_LP_TIME_OVER,0);
		}
		else
		{
			SetSFlag(MSF_V,0);
			SetSFlag(MSF_VA,0);
			SetSFlag(MSF_I,0);
			SetSFlag(MSF_IA,0);
			SetSFlag(MSF_P,0);
			SetSFlag(MSF_Q,0);
			SetSFlag(MSF_PE,0);
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_AP0,0);
			SetSFlag(MSF_AR,0);
			SetSFlag(MSF_AR0,0);
			SetSFlag(MSF_DATE,0);
			SetSFlag(MSF_TIME,0);
			SetSFlag(MSF_CNT_COVER,0);
			SetSFlag(MSF_LP_CNT,0);
			SetSFlag(MSF_LP_TIME_TOTAL,0);
			SetSFlag(MSF_LP_TIME_HAPPEN,0);
			SetSFlag(MSF_LP_TIME_OVER,0);
		}
	}
	if (byFlag&BIT2)						//曲线数据采集标识(24点)
	{
		if ((byType&0x30) == 0x30)
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_AP0,0);
			SetSFlag(MSF_AR,0);
			SetSFlag(MSF_AR0,0);
			SetSFlag(MSF_RP,0);
			SetSFlag(MSF_RP0,0);
			SetSFlag(MSF_RR,0);
			SetSFlag(MSF_RR0,0);
			SetSFlag(MSF_V,0);
			SetSFlag(MSF_I,0);
			SetSFlag(MSF_PE,0);
			SetSFlag(MSF_P,0);
			SetSFlag(MSF_Q,0);
		}
		else
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_AP0,0);
			SetSFlag(MSF_AR,0);
			SetSFlag(MSF_AR0,0);
			SetSFlag(MSF_VA,0);
		}
	}
	if (byFlag&BIT3)						//事件周期采集
	{
		SetSFlag(MSF_METSTS1,0);
		SetSFlag(MSF_CNT_LV_A,0);			//A相失压次数
		SetSFlag(MSF_CNT_LV_B,0);			//B相失压次数	
		SetSFlag(MSF_CNT_LV_C,0);			//C相失压次数
		SetSFlag(MSF_CNT_LC_A,0);			//A相失流次数
		SetSFlag(MSF_CNT_LC_B,0);			//B相失流次数	
		SetSFlag(MSF_CNT_LC_C,0);			//C相失流次数
	}
	if (byFlag&BIT4)						//曲线数据采集(96点)
	{
		if ((byType&0x30) == 0x30)
		{
			SetSFlag(MSF_I,0);
		}
		else
		{
			SetSFlag(MSF_IA,0);
		}
	}
	if (byFlag&BIT5)						//负荷记录采集
	{
		if ((byType&0x30) == 0x30)
		{
			SetSFlag(MSF_LOAD_PR,0);
			SetSFlag(MSF_LOAD_RF,0);
			SetSFlag(MSF_LOAD_V,0);
			SetSFlag(MSF_LOAD_I,0);
			SetSFlag(MSF_LOAD_P,0);
			SetSFlag(MSF_LOAD_Q,0);
			SetSFlag(MSF_LOAD_PE,0);
		}
		else
		{
			SetSFlag(MSF_LOAD_AP,0);
			SetSFlag(MSF_LOAD_AR,0);
			SetSFlag(MSF_LOAD_VA,0);
			SetSFlag(MSF_LOAD_IA,0);
			SetSFlag(MSF_LOAD_P0,0);
			SetSFlag(MSF_LOAD_PE0,0);
		}
	}
}
////////////////////////////////////////////
//	函 数 名 : SetVIPDIFlag
//	函数功能 : 设置重点用户数据采集标识
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2017年8月15日
//	返 回 值 : void
//	参数说明 : byType-采集间隔:BIT0-1h;BIT1-15min
////////////////////////////////////////////
void SetVIPDIFlag(BYTE byType)
{
TGy *pGy = NULL;
TMP *pMP = NULL;
WORD wIndex;
WORD wMPNum;

	pGy = GetRouterGy_CSG();
	CHECKPTR0(pGy);
	wMPNum = pGy->wMPNum;
	pGy->pDI = pGy->apDI;
	for (wIndex=0;wIndex<wMPNum;wIndex++,pGy->pDI++)
	{
		if (IsVipMP(pGy->pDI->wMPNo))
		{
			pMP = pGetMP(pGy->pDI->wMPNo);
			if (pMP)
			{
				if(byType == BIT0)
					SetDataDIFlag(BIT2,pMP->Cfg.Met.byUserType);
				if(byType == BIT1)
					SetDataDIFlag(BIT4,pMP->Cfg.Met.byUserType);
				pMP->Cfg.Met.tMeterWork.byTaskFlag &= ~BIT3;
			}
		}
	}
}
////////////////////////////////////////////
//	函 数 名 : GetSendDI
//	函数功能 : 获取发送数据标识
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2017年1月12日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
DWORD GetSendDI(WORD wMPNo)
{
TGy *pGy = NULL;
TMP *pMp = NULL;
WORD wIndex;
WORD wMPNum;
	
	pGy = GetRouterGy_CSG();
	CHECKPTR(pGy,NULLP);
	wMPNum = pGy->wMPNum;
	pGy->pDI = pGy->apDI;
	for (wIndex=0;wIndex<wMPNum;wIndex++,pGy->pDI++)
	{
		if (pGy->pDI->wMPNo == wMPNo)
			break;
	}
	if (wIndex >= wMPNum)
		return NULLP;
	
	for (wIndex=0;wIndex<ArraySize(DICfg_CSG);wIndex++)
	{
		if(GetSFlag(DICfg_CSG[wIndex].wMSF,0))
		{
			pMp = pGetMP(wMPNo);
			if (pMp)
			{
				if (pMp->Cfg.Met.tMeterWork.byReCnt <= 3)
				{
					if (IsMp97Drive(wMPNo))
					{
						if (DICfg_CSG[wIndex].w97DI == NULLP)
							ClearSFlag(DICfg_CSG[wIndex].wMSF,0);
						else
							return DICfg_CSG[wIndex].w97DI;
					}
					else
					{
						if (DICfg_CSG[wIndex].dw07DI == NULLP)
							ClearSFlag(DICfg_CSG[wIndex].wMSF,0);
						else
							return DICfg_CSG[wIndex].dw07DI;
					}
				}
				else
				{
					pMp->Cfg.Met.tMeterWork.byReCnt = 0;
					ClearSFlag(DICfg_CSG[wIndex].wMSF,0);
				}
			}
		}
	}
	return NULLP;
}
////////////////////////////////////////////
//	函 数 名 : DealRecData
//	函数功能 : 处理接收数据
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2017年1月12日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void DealRecData(BYTE *pBuf,BYTE byLen,WORD wTaskNo)
{
TRouter_CSG *pRouterApp = NULL;
T645Fm *pHead = NULL;
T645Tail *pTail = NULL;
TMP *pMP = NULL;
BYTE *pData = NULL;
BYTE byCS;
WORD wMSF;
WORD wMPNo; 
DWORD dwRc = 0;
DWORD dwDI;
	
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	
	dwRc = SearchHead2(pBuf,byLen,0,0x68,7,0x68);
	pBuf += dwRc;
	byLen -= (BYTE)dwRc;
	pHead = (T645Fm *)pBuf;
	if (SwitchToExAddr(pHead->dwAddr,pHead->wAddEx))
	{
		if ((pHead->byS68!=0x68) || (pHead->byE68!=0x68))
			return;
		if ((pHead->byCtrl&BIT7) == 0)
			return;
		if(pHead->byDLen>(byLen-12))
			return;
		pTail = (T645Tail *)&pBuf[pHead->byDLen+sizeof(T645Fm)];
		byCS = CheckSum(pBuf,pHead->byDLen+sizeof(T645Fm));
		if (byCS != pTail->byCS)
			return;
		if (pTail->byE16 != 0x16)
			return;		
		
		wMPNo = GetMPNoByAddr(pHead->dwAddr,pHead->wAddEx);
		if (wMPNo == 0xFFFF)
			return;
		
		if (pHead->byCtrl&BIT6)
		{
			dwDI = pRouterApp->MpTask.TInfo[wTaskNo].dwDI;
			if (IsMp97Drive(wMPNo))
				wMSF = DITOMSF(FALSE,dwDI);
			else
				wMSF = DITOMSF(TRUE,dwDI);

			if (wMSF == 0xFFFF)
				return;

			if (MSF_DTM == wMSF)
			{
				pMP = pGetMP(wMPNo);
				if (pMP)
					ClearDataFlag(BIT0,pMP->Cfg.Met.byUserType);			
			}
			if (0x061000FF == (dwDI & 0xFFFF00FF))
			{
				SetMpFlagExpand(wMPNo,dwDI);
			}
		}
		else
		{
			pData = (BYTE *)(pHead+1);
			byLen -= sizeof(T645Fm);
			byLen -= sizeof(T645Tail);
			
			if (IsMp97Drive(wMPNo))
			{
				dwDI = MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
				wMSF = DITOMSF(FALSE,dwDI);
				byLen -= sizeof(WORD);
				pData += sizeof(WORD);
			}
			else
			{
				dwDI = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
				wMSF = DITOMSF(TRUE,dwDI);
				byLen -= sizeof(DWORD);
				pData += sizeof(DWORD);
			}
			
			if (wMSF == 0xFFFF)
				return;

			pRouterApp->dwRxDI = dwDI;
			
			switch(wMSF)
			{
			case MSF_DTM:
				Rec_DayDTM_CSG(pData,byLen);
				break;
			case MSF_DAP:
				Rec_DayDD_CSG(pData,byLen,0);		//(日冻结)正向有功
				break; 
			case MSF_DAR:
				Rec_DayDD_CSG(pData,byLen,5);		//(日冻结)反向有功
				break; 
			case MSF_DRP:
				Rec_DayDD_CSG(pData,byLen,10);		//(日冻结)正向无功
				break; 
			case MSF_DRR:
				Rec_DayDD_CSG(pData,byLen,15);		//(日冻结)反向无功
				break;
			case MSF_AP:
				ClearSFlag(MSF_AP0,0);
				ClearSFlag(MSF_AP1,0);
				ClearSFlag(MSF_AP2,0);
				ClearSFlag(MSF_AP3,0);
				ClearSFlag(MSF_AP4,0);
				Rec_DD_CSG(pData,byLen,0);				//正向有功
				break; 
			case MSF_AP0:
				Rec_DD_CSG(pData,byLen,0);				//正向有功总
				break; 
			case MSF_AP1:
				Rec_DD_CSG(pData,byLen,1);				//正向有功1
				break; 
			case MSF_AP2:
				Rec_DD_CSG(pData,byLen,2);				//正向有功2
				break; 	
			case MSF_AP3:
				Rec_DD_CSG(pData,byLen,3);				//正向有功3
				break; 
			case MSF_AP4:
				Rec_DD_CSG(pData,byLen,4);				//正向有功4
				break; 
				
			case MSF_AR:
				ClearSFlag(MSF_AR0,0);
				ClearSFlag(MSF_AR1,0);
				ClearSFlag(MSF_AR2,0);
				ClearSFlag(MSF_AR3,0);
				ClearSFlag(MSF_AR4,0);
				Rec_DD_CSG(pData,byLen,5);				//反向有功
				break; 	
			case MSF_AR0:
				Rec_DD_CSG(pData,byLen,5);				//反向有功总
				break; 
			case MSF_AR1:
				Rec_DD_CSG(pData,byLen,6);				//反向有功1
				break; 
			case MSF_AR2:
				Rec_DD_CSG(pData,byLen,7);				//反向有功2
				break; 
			case MSF_AR3:
				Rec_DD_CSG(pData,byLen,8);				//反向有功3
				break; 
			case MSF_AR4:
				Rec_DD_CSG(pData,byLen,9);				//反向有功4
				break; 
				
			case MSF_RP:
				ClearSFlag(MSF_RP0,0);
				ClearSFlag(MSF_RP1,0);
				ClearSFlag(MSF_RP2,0);
				ClearSFlag(MSF_RP3,0);
				ClearSFlag(MSF_RP4,0);
				Rec_DD_CSG(pData,byLen,10);				//正向无功
				break; 
			case MSF_RP0:
				Rec_DD_CSG(pData,byLen,10);				//正向无功总
				break; 
			case MSF_RP1:
				Rec_DD_CSG(pData,byLen,11);				//正向无功1
				break; 
			case MSF_RP2:
				Rec_DD_CSG(pData,byLen,12);				//正向无功2
				break; 
			case MSF_RP3:
				Rec_DD_CSG(pData,byLen,13);				//正向无功3
				break;
			case MSF_RP4:
				Rec_DD_CSG(pData,byLen,14);				//正向无功4
				break; 
				
			case MSF_RR:
				ClearSFlag(MSF_RR0,0);
				ClearSFlag(MSF_RR1,0);
				ClearSFlag(MSF_RR2,0);
				ClearSFlag(MSF_RR3,0);
				ClearSFlag(MSF_RR4,0);
				Rec_DD_CSG(pData,byLen,15);				//反向无功
				break; 
			case MSF_RR0:
				Rec_DD_CSG(pData,byLen,15);				//反向无功总
				break; 
			case MSF_RR1:
				Rec_DD_CSG(pData,byLen,16);				//反向无功1
				break; 
			case MSF_RR2:
				Rec_DD_CSG(pData,byLen,17);				//反向无功2
				break; 
			case MSF_RR3:
				Rec_DD_CSG(pData,byLen,18);				//反向无功3
				break; 
			case MSF_RR4:
				Rec_DD_CSG(pData,byLen,19);				//反向无功4
				break;

			case MSF_R1:
				Rec_DD_CSG(pData,byLen,20);				//1象限无功
				break;
			case MSF_R2:
				Rec_DD_CSG(pData,byLen,25);				//2象限无功
				break;
			case MSF_R3:
				Rec_DD_CSG(pData,byLen,30);				//3象限无功
				break;
			case MSF_R4:
				Rec_DD_CSG(pData,byLen,35);				//4象限无功
				break;
				
			case MSF_V:
				ClearSFlag(MSF_VA,0);
				ClearSFlag(MSF_VB,0);
				ClearSFlag(MSF_VC,0);
				Rec_VCV(pData,byLen,0);				//电压数据块
				break;
			case MSF_VA:
				Rec_VCV(pData,byLen,0);				//A相电压数据
				break;
			case MSF_VB:
				Rec_VCV(pData,byLen,1);				//B相电压数据
				break;
			case MSF_VC:
				Rec_VCV(pData,byLen,2);				//C相电压数据
				break;

			case MSF_I:
				ClearSFlag(MSF_IA,0);
				ClearSFlag(MSF_IB,0);
				ClearSFlag(MSF_IC,0);
				Rec_VCI(pData,byLen,3);				//电流数据块
				break;
			case MSF_IA:
				Rec_VCI(pData,byLen,3);				//A相电流数据
				break;
			case MSF_IB:
				Rec_VCI(pData,byLen,4);				//B相电流数据
				break;
			case MSF_IC:
				Rec_VCI(pData,byLen,5);				//C相电流数据
				break;

			case MSF_P:
				Rec_PA(pData,byLen,6);				//有功功率数据块
				break;
			case MSF_Q:
				Rec_PA(pData,byLen,10);				//无功功率数据块
				break;
			case MSF_PE:
				Rec_PE(pData,byLen,14);				//功率因数数据块
				break;
				
			case MSF_DATE:
				Rec_MetDate(pData);					//电能表日期
				break; 
			case MSF_TIME:
				Rec_MetTime(pData);					//电能表时间
				break;								
			case MSF_DATETIME:
				Rec_MetDateTime(pData);				//电能表日期星期时间			
				break;
 
			case MSF_MAP:
				Rec_MonDD(pData,byLen,0);
				break;								//上月正向有功
			case MSF_MAR:
				Rec_MonDD(pData,byLen,5);
				break;								//上月反向有功
			case MSF_MRP:
				Rec_MonDD(pData,byLen,10);
				break;								//上月正向无功
			case MSF_MRR:
				Rec_MonDD(pData,byLen,15);
				break;								//上月反向无功
			case MSF_CNT_COVER:
			case MSF_REC_COVER:
				Rec_CoverInfo(pData,LLBYTE(pRouterApp->dwRxDI));
				break;								//开表盖信息
			case MSF_CNT_LV_A:						//A相失压次数
			case MSF_CNT_LV_B:						//B相失压次数
			case MSF_CNT_LV_C:						//C相失压次数
				Rec_LossVolInfo(pData,HLBYTE(pRouterApp->dwRxDI));
				break;
			case MSF_CNT_LC_A:						//A相失流次数
			case MSF_CNT_LC_B:						//B相失流次数
			case MSF_CNT_LC_C:						//C相失流次数
				Rec_LossCurInfo(pData,HLBYTE(pRouterApp->dwRxDI));
				break;
			case MSF_CNT_TR_A:						//A相潮流反向次数
			case MSF_CNT_TR_B:						//B相潮流反向次数
			case MSF_CNT_TR_C:						//C相潮流反向次数
				Rec_TideReversal(pData,HLBYTE(pRouterApp->dwRxDI));
				break;
			case MSF_METSTS1:
				Rx_MetStatus0(pData,byLen,1);		//电表状态字1
				break;
			case MSF_LP_CNT:
				Rec_LostPowerInfo(pData,byLen,28);	//掉电总次数
				break;			
			case MSF_LP_TIME_HAPPEN:
				Rec_LostPowerInfo(pData,byLen,29);	//(上1次)掉电发生时刻
				break;
			case MSF_LP_TIME_OVER:
				Rec_LostPowerInfo(pData,byLen,30);	//(上1次)掉电结束时刻
				break;
			case MSF_LP_TIME_TOTAL:
				Rec_LostPowerInfo(pData,byLen,31);	//掉电总累计时间
				break;
			case MSF_LOAD_MODE:
				Rec_Load_Mode(pData,byLen);
				break;
			case MSF_LOAD_GAP_1:
			case MSF_LOAD_GAP_2:
			case MSF_LOAD_GAP_3:
			case MSF_LOAD_GAP_4:
			case MSF_LOAD_GAP_5:
			case MSF_LOAD_GAP_6:
				Rec_Load_Gap(pData,byLen,LLBYTE(dwDI));
				break;
			case MSF_LOAD_AP:
			case MSF_LOAD_AR:
			case MSF_LOAD_RP:
			case MSF_LOAD_RR:
			case MSF_LOAD_PR:
			case MSF_LOAD_R1:
			case MSF_LOAD_R2:
			case MSF_LOAD_R3:
			case MSF_LOAD_R4:
			case MSF_LOAD_RF:
			case MSF_LOAD_V:
			case MSF_LOAD_VA:
			case MSF_LOAD_VB:
			case MSF_LOAD_VC:
			case MSF_LOAD_I:
			case MSF_LOAD_IA:
			case MSF_LOAD_IB:
			case MSF_LOAD_IC:
			case MSF_LOAD_P:
			case MSF_LOAD_P0:
			case MSF_LOAD_PA:
			case MSF_LOAD_PB:
			case MSF_LOAD_PC:
			case MSF_LOAD_Q:
			case MSF_LOAD_Q0:
			case MSF_LOAD_QA:
			case MSF_LOAD_QB:
			case MSF_LOAD_QC:
			case MSF_LOAD_PE:
			case MSF_LOAD_PE0:
			case MSF_LOAD_PEA:
			case MSF_LOAD_PEB:
			case MSF_LOAD_PEC:
			case MSF_LOAD_XLP:
			case MSF_LOAD_XLQ:
			case MSF_LOAD_XL:
				Rec_LoadData(pData,byLen,LHBYTE(dwDI),LLBYTE(dwDI));
				break;
			}
		}
		ClearSFlag(wMSF,0);
	}
}
////////////////////////////////////////////
//	函 数 名 : DITOMSF
//	函数功能 : 根据驱动类型及DI追索标识号
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2017年1月12日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
WORD DITOMSF(BOOL bDrvType_07,DWORD dwDI)
{
WORD wNo;

	if(bDrvType_07)
	{//07规约
		if(dwDI == 0xE1009D00)
			dwDI = 0x0400010C;
		for(wNo=0;wNo<ArraySize(DICfg_CSG);wNo++)
		{
			if(DICfg_CSG[wNo].dw07DI == dwDI)
				return DICfg_CSG[wNo].wMSF;
		}
	}
	else
	{//97规约
		for(wNo=0;wNo<ArraySize(DICfg_CSG);wNo++)
		{
			if(DICfg_CSG[wNo].w97DI == (WORD)(dwDI))
				return DICfg_CSG[wNo].wMSF;
		}
	}
	return 0xFFFF;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_DayDTM_CSG
//	函数功能 : 接收日冻结时间
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2020年12月31日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byLen 接收数据长度
///////////////////////////////////////////////////////////////
void Rec_DayDTM_CSG(BYTE *pData,BYTE byLen)
{
TMP *pMP = NULL;
TTime FrzTime;
TTime SysTime;
WORD wMPNo;
DWORD dwFrzTime;
DWORD dwSysTime;
BOOL bRc;

	memset(&FrzTime,0,sizeof(TTime));
	FrzTime.Min	= Bcd2Bin((BYTE)(pData[0]-0x33));
	FrzTime.Hour	= Bcd2Bin((BYTE)(pData[1]-0x33));
	FrzTime.Day	= Bcd2Bin((BYTE)(pData[2]-0x33));
	FrzTime.Mon	= Bcd2Bin((BYTE)(pData[3]-0x33));
	FrzTime.wYear	= (WORD)(Bcd2Bin((BYTE)(pData[4]-0x33))+2000);
	dwFrzTime = Time2Min(&FrzTime);
	dwFrzTime /= 1440;
	dwFrzTime *= 1440;

	GetTime(&SysTime);
	dwSysTime = Time2Min(&SysTime);
	dwSysTime /= 1440;
	dwSysTime *= 1440;

	bRc = FALSE;
	if (dwSysTime == dwFrzTime)
		bRc = TRUE;

	if (FALSE == bRc)
	{
		wMPNo = GetMP();
		pMP = pGetMP(wMPNo);
		if (pMP)
			ClearDataFlag(BIT0,pMP->Cfg.Met.byUserType);		
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_DD_CSG
//	函数功能 : 接收当前电能示值
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2021年09月30日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byLen 接收数据长度 wNo 接收数据电度号
///////////////////////////////////////////////////////////////
void Rec_DD_CSG(BYTE *pData,BYTE byLen,WORD wNo)
{
TRouter_CSG *pRouter = NULL;
BYTE byNo;
BYTE byDataNum;
DWORD dwDD;	
long lTmp;
BOOL bSign;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	byDataNum = (BYTE)(byLen/4);
	byDataNum = min(5,byDataNum);
	Sub33(pData,byLen);

	for(byNo=0;byNo<byDataNum;byNo++)
	{		
		if((pData[3]==0xFF) && (pData[2]==0xFF) &&(pData[1]==0xFF) &&(pData[0]==0xFF))
		{
			pData += 4;
			continue;
		}
		dwDD = MDW(pData[3],pData[2],pData[1],pData[0]);
		bSign = FALSE;
		if ((wNo==10) || (wNo==15))
		{
			if (pData[3]&BIT7)
				bSign = TRUE;
		}
		if (bSign)
		{
			dwDD = MDW((BYTE)(pData[3]&0x7F),pData[2],pData[1],pData[0]);
			dwDD = DWBcd2Bin(dwDD);
			lTmp = (long)(0 - dwDD);
			lTmp *= 10;
			dwDD = (DWORD)lTmp;
		}
		else
		{
			dwDD = DWBcd2Bin(dwDD);
			dwDD *= 10;
		}
		WriteDD((DWORD)(byNo+wNo),dwDD);
		pData += 4;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_DayDD_CSG
//	函数功能 : 接收日冻结电能示值
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2017年8月21日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byLen 接收数据长度 wNo 接收数据电度号
///////////////////////////////////////////////////////////////
void Rec_DayDD_CSG(BYTE *pData,BYTE byLen,WORD wNo)
{
TRouter_CSG *pRouter = NULL;
BYTE byNo;
BYTE byDataNum;
DWORD dwDD;	
long lTmp;
BOOL bSign;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	byDataNum = (BYTE)(byLen/4);
	byDataNum = min(5,byDataNum);
	Sub33(pData,byLen);

	for(byNo=0;byNo<byDataNum;byNo++)
	{		
		if((pData[3]==0xFF) && (pData[2]==0xFF) &&(pData[1]==0xFF) &&(pData[0]==0xFF))
		{
			pData += 4;
			continue;
		}
		dwDD = MDW(pData[3],pData[2],pData[1],pData[0]);
		bSign = FALSE;
		if ((wNo==10) || (wNo==15))
		{
			if (pData[3]&BIT7)
				bSign = TRUE;
		}
		if (bSign)
		{
			dwDD = MDW((BYTE)(pData[3]&0x7F),pData[2],pData[1],pData[0]);
			dwDD = DWBcd2Bin(dwDD);
			lTmp = (long)(0 - dwDD);
			lTmp *= 10;
			dwDD = (DWORD)lTmp;
		}
		else
		{
			dwDD = DWBcd2Bin(dwDD);
			dwDD *= 10;
		}
		WriteDayDD((BYTE)(pRouter->dwRxDI&0xFF),(DWORD)(byNo+wNo),dwDD);
		pData += 4;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_MonDD_CSG
//	函数功能 : 接收月冻结电能示值
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2017年8月21日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byLen 接收数据长度 wNo 接收数据电度号
///////////////////////////////////////////////////////////////
void Rec_MonDD_CSG(BYTE *pData,BYTE byLen,WORD wNo)
{
TRouter_CSG *pRouter = NULL;
BYTE byNo;
BYTE byDataNum;
DWORD dwDD;	
long lTmp;
BOOL bSign;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	byDataNum = (BYTE)(byLen/4);
	byDataNum = min(5,byDataNum);
	Sub33(pData,byLen);

	for(byNo=0;byNo<byDataNum;byNo++)
	{		
		if((pData[3]==0xFF) && (pData[2]==0xFF) &&(pData[1]==0xFF) &&(pData[0]==0xFF))
		{
			pData += 4;
			continue;
		}
		dwDD = MDW(pData[3],pData[2],pData[1],pData[0]);
		bSign = FALSE;
		if ((wNo==10) || (wNo==15))
		{
			if (pData[3]&BIT7)
				bSign = TRUE;
		}
		if (bSign)
		{
			dwDD = MDW((BYTE)(pData[3]&0x7F),pData[2],pData[1],pData[0]);
			dwDD = DWBcd2Bin(dwDD);
			lTmp = (long)(0 - dwDD);
			lTmp *= 10;
			dwDD = (DWORD)lTmp;
		}
		else
		{
			dwDD = DWBcd2Bin(dwDD);
			dwDD *= 10;
		}
		WriteMonDD((DWORD)(byNo+wNo),dwDD);
		pData += 4;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_MetDate
//	函数功能 : 接收电表日期
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2017年8月21日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区
///////////////////////////////////////////////////////////////
void Rec_MetDate(BYTE *pData)
{
TRouter_CSG *pRouter = NULL;
TTime Time;
DWORD dwTime;
WORD wMPNo;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	wMPNo = GetMP();
	if (wMPNo == 0xFFFF)
		return;
	memset(&Time,0,sizeof(TTime));
	Time.wYear = (WORD)(2000+Bcd2Bin((BYTE)(pData[3]-0x33)));
	Time.Mon = Bcd2Bin((BYTE)(pData[2]-0x33));
	Time.Day = Bcd2Bin((BYTE)(pData[1]-0x33));
	dwTime = Time2Sec(&Time);
	pRouter->dwMetTime[wMPNo] = dwTime;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_MetTime
//	函数功能 : 接收电表时间
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2017年8月21日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区
///////////////////////////////////////////////////////////////
void Rec_MetTime(BYTE *pData)
{
TRouter_CSG *pRouter = NULL;
TTime Time;
WORD wMPNo;
DWORD dwTime;
	
	wMPNo = GetMP();
	if (wMPNo == 0xFFFF)
		return;
	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	memset(&Time,0,sizeof(TTime));
	dwTime = pRouter->dwMetTime[wMPNo];
	Sec2Time(dwTime,&Time);
	Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
	Time.Min = Bcd2Bin((BYTE)(pData[1]-0x33));
	Time.Sec = Bcd2Bin((BYTE)(pData[0]-0x33));
	if(TimeIsValid(&Time))
	{
		dwTime = Time2Sec(&Time);
		WriteOther(6,dwTime);
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_MetDateTime
//	函数功能 : 接收电表日期及时间0400010C
//	处理过程 :
//	备    注 : 用于载波抄表数据接收
//	作    者 : 
//	时    间 : 2022年10月14日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区
///////////////////////////////////////////////////////////////
void Rec_MetDateTime(BYTE *pData)
{
TRouter_CSG *pRouter = NULL;
TTime Time;
WORD wMPNo;
DWORD dwTime;
	
	wMPNo = GetMP();
	if (wMPNo == 0xFFFF)
		return;
	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	memset(&Time,0,sizeof(TTime));
	Time.wYear = (WORD)(2000+Bcd2Bin((BYTE)(pData[6]-0x33)));
	Time.Mon = Bcd2Bin((BYTE)(pData[5]-0x33));
	Time.Day = Bcd2Bin((BYTE)(pData[4]-0x33));
	Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
	Time.Min = Bcd2Bin((BYTE)(pData[1]-0x33));
	Time.Sec = Bcd2Bin((BYTE)(pData[0]-0x33));
	if(TimeIsValid(&Time))
	{
		dwTime = Time2Sec(&Time);
		WriteOther(6,dwTime);
		mpWriteMetDiffInfo(wMPNo,1,indw(MREG_Y2KSECS),BIT1);
		mpWriteMetDiffInfo(wMPNo,2,dwTime,BIT1);
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_CoverInfo
//	函数功能 : 接收开盖信息
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2020年08月28日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byType:00 开表盖总次数 01 (上1次)开盖记录
///////////////////////////////////////////////////////////////
void Rec_CoverInfo(BYTE *pData,BYTE byType)
{
TCsgAlm Alm;
TTime Time;
DWORD dwCnt;
DWORD dwValue;
BOOL bRec;
WORD wMPNo;
BYTE byIndex;

	if (byType == 0x00)
	{
		dwValue = MDW(0x33,pData[2],pData[1],pData[0]);
		dwValue = DWSub33(dwValue);
		dwValue = DWBcd2Bin(dwValue);

		if (TRUE == ReadPre(8,&dwCnt))
		{
			bRec = TRUE;
			if (dwValue == dwCnt)
				bRec = FALSE;
			
			if (TRUE == bRec)
				SetSFlag(MSF_REC_COVER,0);
		}

		WritePre(8,dwValue);
	}
	else if (byType == 0x01)
	{
		bRec = TRUE;
		if (FALSE == ReadPre(8,&dwCnt))
			bRec = FALSE;
		
		wMPNo = GetMP();

		memset(&Time,0,sizeof(TTime));
		Time.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		Time.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		Time.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		if (FALSE == TimeIsValid(&Time))									//发生时刻		
			bRec = FALSE;
		
		pData += 6;

		memset(&Time,0,sizeof(TTime));
		Time.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		Time.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		Time.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		if (FALSE == TimeIsValid(&Time))									//结束时刻
			bRec = FALSE;
		
		pData += 6;

		if (TRUE == bRec)
		{
			Alm.byStatus	= 1;
			Alm.dwTime		= indw(MREG_Y2KSECS);
			Alm.wMPNo		= wMPNo;
			Alm.byType		= 22;	
			Alm.byAlmNo		= 0x4E;
			Alm.Ard.Ard11.dwNum = dwCnt;
			
			for (byIndex=0;byIndex<6;byIndex++)								//开盖前电能
			{
				dwValue = MDW(pData[3],pData[2],pData[1],pData[0]);
				dwValue = DWSub33(dwValue);
				Alm.Ard.Ard11.DDbef[byIndex] = dwValue;
				pData += sizeof(DWORD);				
			}
			
			for (byIndex=0;byIndex<6;byIndex++)								//开盖后电能
			{
				dwValue = MDW(pData[3],pData[2],pData[1],pData[0]);
				dwValue = DWSub33(dwValue);
				Alm.Ard.Ard11.DDaft[byIndex] = dwValue;
				pData += sizeof(DWORD);				
			}
			csgWriteAlm(wMPNo,&Alm);
		}
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_LossVolInfo
//	函数功能 : 接收失压相关信息
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2020年11月19日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byPhase:0-A相 1-B相 2-C相
///////////////////////////////////////////////////////////////
void Rec_LossVolInfo(BYTE *pData,BYTE byPhase)
{
DWORD dwNo;
DWORD dwValue;
WORD wMPNo;
BOOL bRc;
	
	wMPNo = GetMP();	
	dwValue = MDW(0x33,pData[2],pData[1],pData[0]);
	dwValue = DWSub33(dwValue);
	dwValue = DWBcd2Bin(dwValue);
	bRc = TRUE;
	if (byPhase == 1)
		dwNo = 0;
	else if (byPhase == 2)
		dwNo = 1;
	else if (byPhase == 3)
		dwNo = 2;
	else
		bRc = FALSE;
	if (TRUE == bRc)
	{
		dwNo *= 2;
		mpCSGWriteAIEx(wMPNo,dwNo,dwValue);
	}				
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_LossCurInfo
//	函数功能 : 接收失流相关信息
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2020年11月19日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byPhase:0-A相 1-B相 2-C相
///////////////////////////////////////////////////////////////
void Rec_LossCurInfo(BYTE *pData,BYTE byPhase)
{
DWORD dwNo;
DWORD dwValue;
WORD wMPNo;
BOOL bRc;
	
	wMPNo = GetMP();	
	
	dwValue = MDW(0x33,pData[2],pData[1],pData[0]);
	dwValue = DWSub33(dwValue);
	dwValue = DWBcd2Bin(dwValue);
	bRc = TRUE;
	if (byPhase == 1)
		dwNo = 0;
	else if (byPhase == 2)
		dwNo = 1;
	else if (byPhase == 3)
		dwNo = 2;
	else
		bRc = FALSE;
	if (TRUE == bRc)
	{
		dwNo *= 2;
		dwNo += 6;
		mpCSGWriteAIEx(wMPNo,dwNo,dwValue);
	}	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_TideReversal
//	函数功能 : 接收潮流反向数据
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2020年11月19日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byPhase:0-A相 1-B相 2-C相
///////////////////////////////////////////////////////////////
void Rec_TideReversal(BYTE *pData,BYTE byPhase)
{
DWORD dwNo;
DWORD dwValue;
WORD wMPNo;
BOOL bRc;
	
	wMPNo = GetMP();	
	dwValue = MDW(0x33,pData[2],pData[1],pData[0]);
	dwValue = DWSub33(dwValue);
	dwValue = DWBcd2Bin(dwValue);
	bRc = TRUE;
	if (byPhase == 1)
		dwNo = 0;
	else if (byPhase == 2)
		dwNo = 1;
	else if (byPhase == 3)
		dwNo = 2;
	else
		bRc = FALSE;
	if (TRUE == bRc)
	{
		dwNo *= 2;
		dwNo += 12;
		mpCSGWriteAIEx(wMPNo,dwNo,dwValue);
	}				
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_LostPowerInfo
//	函数功能 : 接收电能表停电信息
//	处理过程 : 
//	备    注 : 用于载波抄表数据接收
//	作    者 : 张顺
//	时    间 : 2021年05月25日
//	返 回 值 : void
//	参数说明 : pData 接收数据缓冲区 byLen 接收数据长度  byNo 序号
///////////////////////////////////////////////////////////////
void Rec_LostPowerInfo(BYTE *pData,BYTE byLen,BYTE byNo)
{
DWORD dwTmp;
TTime Time;

	Sub33(pData,byLen);
	if ((byNo==28) || (byNo==31))
	{
		dwTmp = MDW(0x00,pData[2],pData[1],pData[0]);
		WritePre(byNo,dwTmp);
	}
	else if ((byNo==29) || (byNo==30))
	{
		memset(&Time,0,sizeof(TTime));
		Time.Sec	= Bcd2Bin(pData[0]);
		Time.Min	= Bcd2Bin(pData[1]);
		Time.Hour	= Bcd2Bin(pData[2]);
		Time.Day	= Bcd2Bin(pData[3]);
		Time.Mon	= Bcd2Bin(pData[4]);
		Time.wYear	= (WORD)(Bcd2Bin(pData[5])+2000);
		dwTmp = Time2Sec(&Time);
		WritePre(byNo,dwTmp);
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : CheckTaskTimeOut
//	函数功能 : 检查任务超时时间
//	处理过程 : 
//	备    注 : 由于抄表任务均使用2的优先级，故该超时时间仅取优先级2的超时时间，修改时同时修改此处和抄表任务优先级
//	作    者 : 张顺
//	时    间 : 2018年6月14日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void CheckTaskTimeOut(void)
{
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
TRouter_CSG *pRouterApp = NULL;
BYTE *pResult;
WORD *pPtr = NULL;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	if (RouterTxCmd(AFN03,0xE800030B,NULL,0,1000,3,&pResult))
	{
		pHead = (TRxFm_Head_CSG *)pResult;
		CHECKPTR0(pHead);
		if (pHead->byCtrl&BIT5)
		{
			pAddr = (Data_Addr_CSG *)(pHead+1);
			pData = (TRxFm_Data_CSG *)(pAddr+1);
		}
		else
			pData = (TRxFm_Data_CSG *)(pHead+1);
		if (0xE800030B == pData->dwDI)
		{
			pPtr = (WORD *)(pData+1);
			pPtr += TASK_PRI_2;
			pRouterApp->wTimeOut = *pPtr;			
		}		
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : DealBoradCastTime
//	函数功能 : 处理广播校时
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2019年10月14日
//	返 回 值 : void 
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DealBoradCastTime(WORD wDealyTime)
{
BYTE *pData;
BYTE Data[50];
BYTE byTxLen;

	pData = Data;
	CHECKPTR0(pData);
	byTxLen = Make645BroadCastFrame(pData,wDealyTime);
	if (byTxLen)
		bBroadCastTask(pData,byTxLen,BROADCAST_TIMEOUT);	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Make645BroadCastFrame
//	函数功能 : 组645广播校时帧
//	处理过程 : 
//	备    注 : 用于主站进行广播校时
//	作    者 : 张顺
//	时    间 : 2019年10月14日
//	返 回 值 : pBuf 帧缓冲区指针
//	参数说明 : BYTE 返回帧长度
///////////////////////////////////////////////////////////////
BYTE Make645BroadCastFrame(BYTE *pBuf,WORD wDealyTime)
{
T645Fm *pTxFm = NULL;
BYTE *pData = NULL;
BYTE byIndex;
BYTE byCS;
TTime Time;
DWORD dwTime;
WORD wTmp;

	CHECKPTR(pBuf,0);
	byIndex = 0;

	pTxFm = (T645Fm *)pBuf;
	pData = (BYTE *)(pTxFm+1);
	pTxFm->byS68 = 0x68;
	pTxFm->byE68 = 0x68;	
	pTxFm->dwAddr = 0x99999999;
	pTxFm->wAddEx = 0x9999;
	pTxFm->byCtrl = 0x08;
	pTxFm->byDLen = 0x06;
	if (GetTime(&Time))
	{
		dwTime = Time2Sec(&Time);
		wTmp = (WORD)(wDealyTime&0x7FFF);
		if (wDealyTime&BIT15)		
			dwTime -= wTmp;		
		else
			dwTime += wTmp;
		Sec2Time(dwTime,&Time);
		pData[byIndex++]	= Bin2Bcd(Time.Sec)	+ 0x33;
		pData[byIndex++]	= Bin2Bcd(Time.Min)	+ 0x33;
		pData[byIndex++]	= Bin2Bcd(Time.Hour)+ 0x33;
		pData[byIndex++]	= Bin2Bcd(Time.Day)	+ 0x33;
		pData[byIndex++]	= Bin2Bcd(Time.Mon)	+ 0x33;
		pData[byIndex++]	= Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33;
		
		byCS = CheckSum(&pTxFm->byS68,(DWORD)(byIndex+sizeof(T645Fm)));
		pData[byIndex++]	= byCS;	
		pData[byIndex++]	= 0x16;
		return (BYTE)(byIndex+sizeof(T645Fm));
	}

	return NULLP;	
}
////////////////////////////////////////////
//	函 数 名 : bDirectReadData
//	函数功能 : 用于透传数据标识
//	处理过程 : 
//	备    注 : 用于主站立即抄表模式
//	作    者 : 张顺
//	时    间 : 2019年10月15日
//	返 回 值 : TRUE 收到合法数据 其他情况均返回FALSE
//	参数说明 : wMPNo 测量点号  dwDI数据标识 pDataBuf数据缓冲区指针
////////////////////////////////////////////
BOOL bDirectReadData(WORD wMPNo,DWORD dwDI,BYTE *pDataBuf)
{
T645Fm *pHead = NULL;
T645Tail *pTail = NULL;
TMP *pMp = NULL;
BYTE byRxLen;
BYTE byCS;
BYTE byLen;
BYTE *pRec;
BYTE *pData = NULL;
BYTE Data[64];
BYTE byIndex;
BYTE byPack;
WORD wRxMPNo;
BOOL bRc;
DWORD dwRc;
TCommCfg ComConfig;
TTx JLTx;
TRx *pJLRx = NULL;
	
	bRc = FALSE;
	pMp = pGetMP(wMPNo);
	if (pMp)
	{
		if (pMp->Cfg.Met.byPortNo == PORT_ZB)
		{
			if (TransparentDI(wMPNo,dwDI,&pRec,&byRxLen))
				bRc = TRUE;
		}
		else
		{
			memset(Data,0,sizeof(Data));
			byLen = Make645CtrlFrame(wMPNo,0x11,Data,dwDI);
			JLTx.dwRptr = 0;
			JLTx.dwWptr = byLen;
			JLTx.dwSize = byLen;
			JLTx.pBuf	= Data;
			memset(&ComConfig,0,sizeof(TCommCfg));
			ComConfig.byCharSize = 8;						//8位数据位
			ComConfig.byPhyNo = pMp->Cfg.Met.byPortNo;		//端口
			if(pMp->Cfg.Met.dwBaud == 0)					//波特率，除默认配置外按档案配置赋值
			{
				if (IsMp97Drive(wMPNo))							
					ComConfig.dwComBaud	= 1200;
				else
					ComConfig.dwComBaud	= 2400;
			}
			else
				ComConfig.dwComBaud	= pMp->Cfg.Met.dwBaud;

			ComConfig.dwMaxRxTimeOut = 3000;				//超时时间
			ComConfig.dwFlags = 0x60;						//偶校验 1位停止位
			if(jlWrite(&ComConfig,&JLTx))
			{		
				pJLRx = pGetJLRx();
				byRxLen	= (BYTE)pJLRx->dwWptr;
				pRec = pJLRx->pBuf;	
				bRc = TRUE;
			}			
		}
		if (TRUE == bRc)
		{
			bRc = FALSE;
			if (byRxLen >= MIN_RX645FM_SIZE)
			{
				dwRc = SearchHead2(pRec,byRxLen,0,0x68,7,0x68);
				pRec += dwRc;
				pHead = (T645Fm *)pRec;
				if ((pHead->byS68==0x68) && (pHead->byE68==0x68))
				{
					wRxMPNo = GetMPNoByAddr(pHead->dwAddr,pHead->wAddEx);
					if (wMPNo == wRxMPNo)
					{
						if (pHead->byCtrl&BIT7)
						{
							if ((pHead->byCtrl&BIT6) == 0)
							{
								pTail = (T645Tail *)&pRec[pHead->byDLen+sizeof(T645Fm)];
								byCS = CheckSum(pHead,pHead->byDLen+sizeof(T645Fm));
								if (byCS == pTail->byCS)
								{
									if (pTail->byE16 == 0x16)
									{
										pData = (BYTE *)(pHead+1);
										Sub33(pData,pHead->byDLen);
										byLen = pHead->byDLen;
										if (IsMp97Drive(wMPNo))
										{
											if (byLen >= sizeof(WORD))
											{
												byLen -= sizeof(WORD);
												pData += sizeof(WORD);
												memcpy(pDataBuf,pData,byLen);
												bRc = TRUE;
											}
										}
										else
										{
											if (byLen >= sizeof(DWORD))
											{
												byLen -= sizeof(DWORD);
												pData += sizeof(DWORD);
												if ((HHBYTE(dwDI)==0x01) && (HLBYTE(dwDI) <= 0x46))
												{
													byPack = (BYTE)(byLen/8);
													for (byIndex=0;byIndex<byPack;byIndex++)
													{
														memcpy(&pDataBuf[byIndex*8+0],&pData[byIndex*8+3],5);
														memcpy(&pDataBuf[byIndex*8+5],&pData[byIndex*8+0],3);
													}																								
												}
												else
													memcpy(pDataBuf,pData,byLen);
												bRc = TRUE;
											}
										}										
									}
								}
							}
						}
					}
				}
			}
		}		
	}
	return bRc;
}
////////////////////////////////////////////
//	函 数 名 : bStartFileTrans
//	函数功能 : 启动文件传输
//	处理过程 : 
//	备    注 : 用于路由远程升级
//	作    者 : 张顺
//	时    间 : 2020年01月14日
//	返 回 值 : TRUE 启动成功 其他情况均返回FALSE
//	参数说明 : bClear 是否清除下装文件
////////////////////////////////////////////
BOOL bStartFileTrans(BOOL bClear)
{
TRouter_CSG *pRouter = NULL;
UpDateFileInfo *pUpDateInfo = NULL;
TFileTrans FileTrans;
BYTE *pRes;	
WORD wSegCnt;
WORD wSegSize;
BOOL bRc;
	
	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);	
	pUpDateInfo = (UpDateFileInfo *)gpSysData->CSGGyApp;
	CHECKPTR(pUpDateInfo,FALSE);
	memset(&FileTrans,0,sizeof(TFileTrans));
	bRc = TRUE;
	if (TRUE == bClear)
	{
		FileTrans.byFilePropertie = FILE_CLEAR;
		FileTrans.dwAddr = pRouter->dwMainAddr;
		FileTrans.wAddr = pRouter->wMainAddr;
		FileTrans.byFileID = 0xFF;
	}
	else
	{
		FileTrans.byFileID = 0x01;	
		
		if (TRUE == IsLocalModuleUpDate())
		{
			FileTrans.byFilePropertie = FILE_LOCAL;
			FileTrans.dwAddr = pRouter->dwMainAddr;
			FileTrans.wAddr = pRouter->wMainAddr;
		}
		else if (TRUE == IsSubNodeUpDate())
		{
			FileTrans.byFilePropertie = FILE_NODE;
			FileTrans.dwAddr = 0x99999999;
			FileTrans.dwAddr = 0x9999;
		}
		else
			bRc = FALSE;			
	}

	if (TRUE == bRc)
	{
		FileTrans.dwFileSize = pUpDateInfo->dwFileSize;					//文件大小
			
		if (pRouter->byChipType == MCHIP_TC)
			wSegSize = 216;
		else
			wSegSize = MAX_UPDATE_SIZE;

		if (wSegSize > pRouter->wMaxFileSize)
			wSegSize = pRouter->wMaxFileSize;

		pRouter->UpDateInfo.wSegSize = wSegSize;						//数据包长度
		
		wSegCnt = (WORD)((pUpDateInfo->dwFileSize+wSegSize-1)/wSegSize);
		FileTrans.wSegCnt = wSegCnt;									//文件总段数
		pRouter->UpDateInfo.wSegCnt = wSegCnt;
		
		FileTrans.wCrc16 = pUpDateInfo->wCrc16;							//文件总校验

		FileTrans.byTimeOut = 1;										//文件传输超时时间:1min
		if (TRUE == RouterTxCmd(AFN07,0xE8020701,(BYTE *)&FileTrans,sizeof(TFileTrans),3000,3,&pRes))
			bRc = RecFrame_ACK(pRes);
		else
			bRc = FALSE;
	}
	return bRc;
}
////////////////////////////////////////////
//	函 数 名 : bFileTrans
//	函数功能 : 文件内容传输
//	处理过程 : 
//	备    注 : 用于路由远程升级
//	作    者 : 张顺
//	时    间 : 2020年01月14日
//	返 回 值 : TRUE 传输成功 其他情况均返回FALSE
//	参数说明 : wSegNo 发送段号
////////////////////////////////////////////
BOOL bFileTrans(WORD wSegNo)
{
TTransFileInfo *pFileInfo = NULL;
TRouter_CSG *pRouter = NULL;
UpDateFileInfo *pUpDateInfo = NULL;
TFileRead pFR;
char szFileName[32+1];
char szFullName[128];
BYTE *pData = NULL;
BYTE *pRes;
WORD *pwCrc = NULL;
WORD wLen;
BOOL bRc;

	pFileInfo = (TTransFileInfo *)UpDateBuf;
	CHECKPTR(pFileInfo,FALSE);
	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);
	pUpDateInfo = (UpDateFileInfo *)gpSysData->CSGGyApp;
	CHECKPTR(pUpDateInfo,FALSE);

	memset(pFileInfo,0,sizeof(TTransFileInfo));

	memcpy(szFileName,pUpDateInfo->szFileName,sizeof(szFileName)-1);
	szFileName[sizeof(szFileName)-1] = '\0';
	
	memset(szFullName,0,sizeof(szFullName));
	GetFileFullName(szFileName,szFullName);

	bRc = FALSE;
	pFileInfo->wSegNo = wSegNo;
	pData = &pFileInfo->byData;

	wLen = sizeof(TTransFileInfo);
	wLen -= sizeof(BYTE);

	pFR.idwBufLen = pRouter->UpDateInfo.wSegSize;
	pFR.idwOffset = (DWORD)(wSegNo*pRouter->UpDateInfo.wSegSize);
	pFR.ipvBuf = pData;
	pFR.iszName = szFullName;
	if (0 == FileRead(&pFR))
	{
		pFileInfo->wSegSize = (WORD)pFR.odwReadLen;
		wLen += (WORD)pFR.odwReadLen;
		pwCrc = (WORD *)(pData+pFR.odwReadLen);
		*pwCrc = Crc16(0x0000,pData,pFR.odwReadLen);
		wLen += sizeof(WORD);		
		
		if (TRUE == RouterTxCmd(AFN07,0xE8020702,pFileInfo,wLen,3000,1,&pRes))
			bRc = RecFrame_ACK(pRes);	
	}	
	return bRc;
}
////////////////////////////////////////////
//	函 数 名 : bCheckFile
//	函数功能 : 文件检查
//	处理过程 : 
//	备    注 : 用于路由远程升级
//	作    者 : 张顺
//	时    间 : 2020年01月15日
//	返 回 值 : 文件存在且长度正确返回TRUE,其他均返回FALSE
//	参数说明 : void
////////////////////////////////////////////
BOOL bCheckFile(BOOL bLocalFile)
{
UpDateFileInfo *pUpDateInfo = NULL;
TCheckFile *pCheckFile = NULL;
TRouter_CSG *pRouter = NULL;
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
TFileInfo FileInfo;
char szFileName[32+1];
char szFullName[128];
BYTE *pRes;
BOOL bRc;
	
	pUpDateInfo = (UpDateFileInfo *)gpSysData->CSGGyApp;
	CHECKPTR(pUpDateInfo,FALSE);
	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);
	
	bRc = FALSE;
	if (TRUE == bLocalFile)
	{
		memcpy(szFileName,pUpDateInfo->szFileName,sizeof(szFileName)-1);
		szFileName[sizeof(szFileName)-1] = '\0';
		
		memset(szFullName,0,sizeof(szFullName));
		GetFileFullName(szFileName,szFullName);
		if (TRUE == FileGetInfo(szFullName,&FileInfo))
		{
			if (FileInfo.FileLen == pUpDateInfo->dwFileSize)
				bRc = TRUE;
		}
	}
	else
	{
		bRc = FALSE;
		if (TRUE == RouterTxCmd(AFN07,0xE8000703,NULL,NULLP,3000,3,&pRes))
		{
			pHead = (TRxFm_Head_CSG *)pRes;
			pData = (TRxFm_Data_CSG *)(pHead+1);
			if (0xE8000703 == pData->dwDI)
			{
				pCheckFile = (TCheckFile *)(pData+1);
				if (pCheckFile->wSegCnt == pRouter->UpDateInfo.wSegCnt)
				{
					if (pCheckFile->dwFileSize == pUpDateInfo->dwFileSize)
					{
						if (pCheckFile->wCrc16 == pUpDateInfo->wCrc16)
						{
							if (pCheckFile->wRxSuccCnt == pRouter->UpDateInfo.wSegCnt)
								bRc = TRUE;
						}
					}
				}						
			}
			else
			{
				bRc = TRUE;
				RecRouFrame_CSG(pRes);
			}
		}
		else
			bRc = TRUE;
	}	
	return bRc;	
}
////////////////////////////////////////////
//	函 数 名 : IsLocalModuleUpDate
//	函数功能 : 是否本地通信模块升级
//	处理过程 : 
//	备    注 : 用于路由远程升级
//	作    者 : 张顺
//	时    间 : 2020年01月15日
//	返 回 值 : BOOL
//	参数说明 : void
////////////////////////////////////////////
BOOL IsLocalModuleUpDate(void)
{
UpDateFileInfo *pUpDateInfo = NULL;
BOOL bRc;

	pUpDateInfo = (UpDateFileInfo *)gpSysData->CSGGyApp;
	CHECKPTR(pUpDateInfo,FALSE);
	if (LOCAL_UPDATE == pUpDateInfo->wFilePropertie)
		bRc = TRUE;
	else
		bRc = FALSE;
	return bRc;
}
////////////////////////////////////////////
//	函 数 名 : IsSubNodeUpDate
//	函数功能 : 是否从节点模块升级
//	处理过程 : 
//	备    注 : 用于路由远程升级
//	作    者 : 张顺
//	时    间 : 2020年01月15日
//	返 回 值 : BOOL
//	参数说明 : void
////////////////////////////////////////////
BOOL IsSubNodeUpDate(void)
{
UpDateFileInfo *pUpDateInfo = NULL;
BOOL bRc;

	pUpDateInfo = (UpDateFileInfo *)gpSysData->CSGGyApp;
	CHECKPTR(pUpDateInfo,FALSE);

	if (NODE_UPDATE == pUpDateInfo->wFilePropertie)
		bRc = TRUE;
	else
		bRc = FALSE;
	return bRc;
}
////////////////////////////////////////////
//	函 数 名 : DeleteUpDateFile
//	函数功能 : 删除升级文件
//	处理过程 : 
//	备    注 : 用于路由远程升级
//	作    者 : 张顺
//	时    间 : 2020年01月17日
//	返 回 值 : void
//	参数说明 : void
////////////////////////////////////////////
void DeleteUpDateFile(void)
{
char szFileName[32+1];
char szFullName[128];
UpDateFileInfo *pUpDateInfo = NULL;
	
	pUpDateInfo = (UpDateFileInfo *)gpSysData->CSGGyApp;
	CHECKPTR0(pUpDateInfo);
	if (TRUE == IsNullBuf((BYTE *)pUpDateInfo->szFileName,sizeof(szFileName)))
		return;
	
	memcpy(szFileName,pUpDateInfo->szFileName,sizeof(szFileName));
	szFileName[sizeof(szFileName)-1] = '\0';
	
	memset(szFullName,0,sizeof(szFullName));
	GetFileFullName(szFileName,szFullName);
	FileDelete(szFullName);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : CheckNodeInfo
//	函数功能 : 检查从节点其他信息
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月27日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void CheckNodeInfo(void)
{
TSysData *pSysData=gpSysData;
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
BYTE byIndex;
BYTE byPack;
BYTE *pResult;
BYTE *pPtr = NULL;
BYTE Buf[MAX_DEALIDNUM*6+1];
BYTE byLen;
BYTE byJ;
BYTE byNum;

	CHECKPTR0(pSysData);
	byPack = (BYTE)(pSysData->addNewMeterNum+MAX_DEALIDNUM-1)/MAX_DEALIDNUM;
	for (byIndex=0;byIndex<byPack;byIndex++)
	{
		memset(Buf,0,sizeof(Buf));
		byLen = 1;
		
		if ((BYTE)(byIndex+1) == byPack)
			byNum = (BYTE)(pSysData->addNewMeterNum%MAX_DEALIDNUM);
		else
			byNum = MAX_DEALIDNUM;

		Buf[0] = byNum;

		for (byJ=0;byJ<byNum;byJ++)
		{
			memcpy(&Buf[byLen],pSysData->NewMeter[byIndex*MAX_DEALIDNUM+byJ].byAddress,6);
			byLen += 6;
		}

		if (RouterTxCmd(AFN03,0xE803030C,Buf,byLen,5000,3,&pResult))
		{
			pHead = (TRxFm_Head_CSG *)pResult;
			CHECKPTR0(pHead);
			if (pHead->byCtrl&BIT5)
			{
				pAddr = (Data_Addr_CSG *)(pHead+1);
				pData = (TRxFm_Data_CSG *)(pAddr+1);
			}
			else
				pData = (TRxFm_Data_CSG *)(pHead+1);
			pPtr = (BYTE *)(pData+1);
			RecNodeInfo(pPtr);
		}
		else
			break;
	}	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecNodeInfo
//	函数功能 : 接收从节点其他信息
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月27日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void RecNodeInfo(BYTE *pStr)
{
BYTE byNum;
BYTE byIndex;
BYTE *pData = NULL;

	pData = pStr;
	byNum = *pData;
	pData ++;
	for (byIndex=0;byIndex<byNum;byIndex++)
	{
		WriteNodeInfo(pData);
		pData += 8;
	}	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : WriteNodeInfo
//	函数功能 : 写从节点其他信息
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月27日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void WriteNodeInfo(BYTE *pStr)
{
TSysData *pSysData = gpSysData;
TMP *pMp = NULL;
DWORD dwAddr;
WORD wAddr;
WORD wIndex;
WORD wNum;
BYTE byData;
	
	wNum = pSysData->addNewMeterNum;

	for (wIndex=0;wIndex<wNum;wIndex++)
	{
		if (pSysData->NewMeter[wIndex].byDelFlag&BIT7)
		{
			if (memcmp(pStr,pSysData->NewMeter[wIndex].byAddress,6) == 0)
				break;
		}		
	}

	if (wIndex < wNum)
	{
		MDByte2DWW(pSysData->NewMeter[wIndex].byAddress,&dwAddr,&wAddr);
		pMp =pGetMPEx_CSG(dwAddr,wAddr);
		byData = pStr[6];
		byData &= 0x1F;
		if (pMp)
			pMp->Cfg.Met.tMeterWork.byPhase = byData;

		pSysData->NewMeter[wIndex].byPhase = byData;

		byData = pStr[7];
		if (byData > 3)
			pSysData->NewMeter[wIndex].byRule = 0xFF;
		else
			pSysData->NewMeter[wIndex].byRule = byData;
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : CheckUnknownMet
//	函数功能 : 检查未知电表
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月27日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
void CheckUnknownMet(void)
{
TSysData *pSysData=gpSysData;
TCsgAlm Alm;
WORD wIndex;
WORD wNum;
BYTE byMetNum;

	CHECKPTR0(pSysData);
	memset(&Alm,0,sizeof(Alm));
	byMetNum = 0;
	Alm.byStatus	= 1;
	Alm.dwTime		= indw(MREG_Y2KSECS);
	Alm.wMPNo		= 0;
	Alm.byType		= 22;	
	Alm.byAlmNo		= 0x4C;

	wNum = pSysData->addNewMeterNum;
	
	for (wIndex=0;wIndex<wNum;wIndex++)
	{
		if (pSysData->NewMeter[wIndex].byDelFlag&(BIT7|BIT0) == (BIT7|BIT0))
		{
			if (byMetNum < MAX_UNKNOWNMET)
			{
				memcpy(Alm.Ard.Ard22.SMeter[byMetNum].Addr,pSysData->NewMeter[wIndex].byAddress,6);

				if (pSysData->NewMeter[wIndex].byRule == 1)
					Alm.Ard.Ard22.SMeter[byMetNum].byProtocol = 0;
				else if (pSysData->NewMeter[wIndex].byRule == 2)
					Alm.Ard.Ard22.SMeter[byMetNum].byProtocol = 1;
				else
					Alm.Ard.Ard22.SMeter[byMetNum].byProtocol = 0xFF;

				if (pSysData->NewMeter[wIndex].byPhase == 0xFF)
					Alm.Ard.Ard22.SMeter[byMetNum].byPhase = 0;
				else
					Alm.Ard.Ard22.SMeter[byMetNum].byPhase = pSysData->NewMeter[wIndex].byPhase;
				
				Alm.Ard.Ard22.SMeter[byMetNum].byPhase <<= 5;
				byMetNum ++;
			}
			else
			{
				Alm.Ard.Ard22.byNum = byMetNum;
				csgWriteAlm(0,&Alm);
				byMetNum = 0;
			}			
		}
	}
	Alm.Ard.Ard22.byNum = byMetNum;
	csgWriteAlm(0,&Alm);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : HandSearchAction
//	函数功能 : 手动搜表操作
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月27日
//	返 回 值 : void
//	参数说明 : bStart TRUE表示启动 FALSE表示停止
//////////////////////////////////////////////////////////////////////////
void HandSearchAction(BOOL bStart)
{
TRouter_CSG *pRouter = NULL;
	
	pRouter = (TRouter_CSG*)GetRouterApp_CSG();

	if (TRUE  == bStart)
	{
		if (pRouter->byWorkStatus == WORK_COLLECT)
		{
			pRouter->bStartSearch = TRUE;
			pRouter->byWorkStatus = WORK_SEARCH;
			pRouter->bySearchType = SEARCH_HAND;
			pRouter->dwStarSearchTime = gdwRunCount;
		}
	}
	else
	{
		if (pRouter->byWorkStatus == WORK_SEARCH)
		{
			StopNewSearch();
			pRouter->byWorkStatus = WORK_COLLECT;
		}		
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : RecOverPlatInfo
//	函数功能 : 接收跨台区上报信息
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月27日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
//////////////////////////////////////////////////////////////////////////
void RecOverPlatInfo(BYTE *pBuf)
{
TCsgAlm Alm;
TTime Time;
DWORD dwAddr;
WORD wAddr;
WORD wMPNo;
BYTE byType;
BYTE byLen;
BYTE byIndex;
BYTE byNum;
BYTE byMetNum;
BYTE *pData = NULL;	

	pData = pBuf;
	byType = *pData;
	pData ++;
	if (byType == 1)
	{
		byLen = *pData;
		pData ++;
		memset(&Alm,0,sizeof(Alm));
		byMetNum = 0;
		Alm.byStatus	= 1;
		Alm.dwTime		= indw(MREG_Y2KSECS);
		Alm.wMPNo		= 0;
		Alm.byType		= 99;	
		Alm.byAlmNo		= 0xFE;

		byNum = (BYTE)(byLen/12);
		for (byIndex=0;byIndex<byNum;byIndex++)
		{
			if (byMetNum < MAX_OVERPLATNUM)
			{
				MDByte2DWW(pData,&dwAddr,&wAddr);
				wMPNo = GetMPNoByAddr(dwAddr,wAddr);				
				Alm.Ard.Ard99.Zone[byMetNum].wZoneMPNo = (wMPNo==0xFFFF)?0xFFFF:MW((BYTE)((wMPNo/8)+1),(BYTE)(1<<((wMPNo%8)-1)));
				memcmp(Alm.Ard.Ard99.Zone[byMetNum].MaterAddr,pData,6);
				pData += 6;
				memcmp(Alm.Ard.Ard99.Zone[byMetNum].DcuAddr,pData,6);
				pData += 6;

				memset(&Time,0,sizeof(TTime));
				GetTime(&Time);
				
				Alm.Ard.Ard99.Zone[byMetNum].byTime[0] = Bin2Bcd(Time.Sec);
				Alm.Ard.Ard99.Zone[byMetNum].byTime[1] = Bin2Bcd(Time.Min);
				Alm.Ard.Ard99.Zone[byMetNum].byTime[2] = Bin2Bcd(Time.Hour);
				Alm.Ard.Ard99.Zone[byMetNum].byTime[3] = Bin2Bcd(Time.Day);
				Alm.Ard.Ard99.Zone[byMetNum].byTime[4] = Bin2Bcd(Time.Mon);
				Alm.Ard.Ard99.Zone[byMetNum].byTime[5] = Bin2Bcd((BYTE)(Time.wYear%2000));
				byMetNum ++;
			}
			else
			{
				Alm.Ard.Ard99.byNum = byMetNum;
				csgWriteAlm(0,&Alm);
				byMetNum = 0;
			}
		}
		Alm.Ard.Ard99.byNum = byMetNum;
		csgWriteAlm(0,&Alm);	
	}
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : EventUpInit
//	函数功能 : 允许上报从节点事件
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年08月28日
//	返 回 值 : BOOL
//	参数说明 : void
//////////////////////////////////////////////////////////////////////////
BOOL EnableEventUp(void)
{
BYTE byStatus;
BOOL bRc;
BYTE *pRes;
	
	bRc = FALSE;
	byStatus = 1;
	if (TRUE == RouterTxCmd(AFN04,0xE8020404,&byStatus,sizeof(BYTE),3000,1,&pRes))
		bRc = RecFrame_ACK(pRes);
	return bRc;	
}
////////////////////////////////////////////
//	函 数 名 : SetVIPDIFlag
//	函数功能 : 设置事件周期采集标识
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2020年11月04日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void SetEventDIFlag(void)
{
TGy *pGy = NULL;
TMP *pMP = NULL;
WORD wIndex;
WORD wMPNum;

	pGy = GetRouterGy_CSG();
	CHECKPTR0(pGy);
	wMPNum = pGy->wMPNum;
	pGy->pDI = pGy->apDI;
	for (wIndex=0;wIndex<wMPNum;wIndex++,pGy->pDI++)
	{		
		pMP = pGetMP(pGy->pDI->wMPNo);
		if (pMP)
		{
			if ((pMP->Cfg.Met.byUserType&0x30) == 0x30)
			{
				SetDataDIFlag(BIT3,pMP->Cfg.Met.byUserType);
				pMP->Cfg.Met.tMeterWork.byTaskFlag &= ~BIT3;
			}			
		}		
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : DealPlcCtrl
//	函数功能 : 处理载波控制命令
//	处理过程 : 
//	备    注 : 用于主站进行拉合闸操作
//	作    者 : 张顺
//	时    间 : 2018年1月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DealPlcCtrl(void)
{
TRouter_CSG *pRouter = NULL;
TMP *pMp = NULL;
BYTE *pData;
TCsgAlm Alm;
BYTE Data[50];
BYTE byTxLen;
WORD wStatus;
	
	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	pData = Data;
	CHECKPTR0(pData);
	byTxLen = 0;
	memset(&Alm,0,sizeof(TCsgAlm));
	if (pRouter->byCtrlStep == STEP_START)
		pRouter->byCtrlStep = STEP_CTRL_TX;
	else if (pRouter->byCtrlStep == STEP_CTRL_TX)
	{
		memset(Data,0,sizeof(Data));
		byTxLen = Make645CtrlFrame(pRouter->wMPNo_Ctrl,pRouter->byCtrlCode,pData,NULLP);
		if (byTxLen)
		{	
			if (pRouter->bTaskStatus == TRUE)
				StopTask();
			if (bTransReadBuf(pRouter->wMPNo_Ctrl,0xFFFFFFFF,pData,byTxLen,(DWORD)(pRouter->dwCtrlTime*1000)))
			{
				pRouter->byTransLen = 0;
				pRouter->dwTransTime = indw(MREG_Y2KSECS);
				pRouter->byCtrlStep = STEP_CTRL_RX;
			}
			else
				pRouter->byCtrlStep = STEP_END;
		}
		else
			pRouter->byCtrlStep = STEP_END;	
		return;
	}
	else if (pRouter->byCtrlStep == STEP_CTRL_RX)
	{
		if(pRouter->byTransLen)
		{
			if (pRouter->byTransLen == 0xFF)
			{
				Alm.byStatus	= 1;
				Alm.dwTime		= indw(MREG_Y2KSECS);
				Alm.wMPNo		= pRouter->wMPNo_Ctrl;
				Alm.byType		= 12;	
				Alm.byAlmNo		= 0x3C;
				Alm.Ard.Ard12.wStatus	= 0x0000;
				csgWriteAlm(pRouter->wMPNo_Ctrl,&Alm);
				pRouter->byCtrlStep = STEP_END;
			}
			else
				pRouter->byCtrlStep = STEP_STA_TX;
		}
		else
		{
			if ((DWORD)(indw(MREG_Y2KSECS)-pRouter->dwTransTime) > pRouter->dwCtrlTime)
			{
				Alm.byStatus	= 1;
				Alm.dwTime		= indw(MREG_Y2KSECS);
				Alm.wMPNo		= pRouter->wMPNo_Ctrl;
				Alm.byType		= 12;	
				Alm.byAlmNo		= 0x3C;
				Alm.Ard.Ard12.wStatus	= 0x0000;
				csgWriteAlm(pRouter->wMPNo_Ctrl,&Alm);
				pRouter->byCtrlStep = STEP_END;
			}
		}
		return;
	}
	else if (pRouter->byCtrlStep == STEP_STA_TX)
	{
		memset(Data,0,sizeof(Data));
		byTxLen = Make645CtrlFrame(pRouter->wMPNo_Ctrl,pRouter->byCtrlCode,pData,0x04000503);
		if (byTxLen)
		{
			if (pRouter->bTaskStatus == TRUE)
				StopTask();
			if (bTransReadBuf(pRouter->wMPNo_Ctrl,0xFFFFFFFF,pData,byTxLen,MAX_TRANS_TIMEOUT))
			{
				pRouter->byTransLen = 0;
				pRouter->dwTransTime = indw(MREG_Y2KSECS);
				pRouter->byCtrlStep = STEP_STA_RX;
			}
			else
				pRouter->byCtrlStep = STEP_END;
		}
		else
			pRouter->byCtrlStep = STEP_END;
		return;
	}
	else if (pRouter->byCtrlStep == STEP_STA_RX)
	{
		if(pRouter->byTransLen)
		{
			if (pRouter->byTransLen == 0xFF)
				pRouter->byCtrlStep = STEP_END;
			else
			{
				if (bGetMetSta(pRouter->byTransBuf,&wStatus))
				{
					if ((pRouter->byCtrlCode&0x0F) == 0x00)												//拉闸
					{
						if ((wStatus&BIT4) == 0)														//拉闸失败
						{
							Alm.byStatus	= 1;
							Alm.dwTime		= indw(MREG_Y2KSECS);
							Alm.wMPNo		= pRouter->wMPNo_Ctrl;
							Alm.byType		= 12;	
							Alm.byAlmNo		= 0x3C;
							Alm.Ard.Ard12.wStatus	= wStatus;
							csgWriteAlm(pRouter->wMPNo_Ctrl,&Alm);
						}
						mpCSGWriteCtrlEvent(pRouter->wMPNo_Ctrl,(BYTE)(pRouter->byCtrlCode&0x0F));
					}
					else if (((pRouter->byCtrlCode&0x0F)==0x01) || ((pRouter->byCtrlCode&0x0F)==0x09))	//合闸
					{
						if (wStatus&BIT4)																//合闸失败
						{
							Alm.byStatus	= 1;
							Alm.dwTime		= indw(MREG_Y2KSECS);
							Alm.wMPNo		= pRouter->wMPNo_Ctrl;
							Alm.byType		= 12;	
							Alm.byAlmNo		= 0x3C;
							Alm.Ard.Ard12.wStatus	= wStatus;
							csgWriteAlm(pRouter->wMPNo_Ctrl,&Alm);
						}
						mpCSGWriteCtrlEvent(pRouter->wMPNo_Ctrl,(BYTE)(pRouter->byCtrlCode&0x0F));
					}
					else
						pRouter->byCtrlStep = STEP_END;
				}
				else
					pRouter->byCtrlStep = STEP_END;
			}
		}
		else
		{
			if ((DWORD)(indw(MREG_Y2KSECS)-pRouter->dwTransTime) > (DWORD)(MAX_TRANS_TIMEOUT/1000))
				pRouter->byCtrlStep = STEP_END;	
		}
		return;
	}
	else
	{
		pRouter->bPlcCtrl = FALSE;
		pRouter->wMPNo_Ctrl = 0xFFFF;
		pRouter->byCtrlCode = 0xFF;
		return;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Make645CtrlFrame
//	函数功能 : 组645控制帧
//	处理过程 : 
//	备    注 : 用于主站进行拉合闸操作
//	作    者 : 张顺
//	时    间 : 2018年1月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BYTE Make645CtrlFrame(WORD wMPNo,BYTE byCtrl,BYTE *pBuf,DWORD dwDI)
{
T645Fm *pTxFm = NULL;
BYTE *pData = NULL;
TMP *pMP = NULL;
BYTE byIndex;
DWORD dwPass;
DWORD dwOpcode;
DWORD dwTime;
BYTE byValidMin;
BYTE byCS;
TTime Time;

	CHECKPTR(pBuf,0);
	pTxFm = (T645Fm *)pBuf;
	pData = (BYTE *)(pTxFm+1);
	pTxFm->byS68 = 0x68;
	pTxFm->byE68 = 0x68;
	byIndex = 0;
	if (wMPNo == 0xFFFF)
	{
		pTxFm->dwAddr = 0x99999999;
		pTxFm->wAddEx = 0x9999;
		pTxFm->byCtrl = 0x08;
		pTxFm->byDLen = 0x06;
		if (GetTime(&Time))
		{
			pData[byIndex++]	= Bin2Bcd(Time.Sec)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Min)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Hour)+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Day)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Mon)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33;
		}
		else
			return 0;
	}
	else
	{
		pMP = pGetMP(wMPNo);
		CHECKPTR(pMP,0);		
		pTxFm->dwAddr = pMP->Cfg.Met.dwAddr;
		pTxFm->wAddEx = pMP->Cfg.Met.wAddrEx;
		if (dwDI == NULLP)
		{
			pTxFm->byCtrl = 0x1C;
			pTxFm->byDLen = 16;
			mp_CSGGetCtrlPara(wMPNo,&dwPass,&dwOpcode,&byValidMin);
			pData[byIndex++]	= LLBYTE(dwPass)+0x33;
			pData[byIndex++]	= LHBYTE(dwPass)+0x33;
			pData[byIndex++]	= HLBYTE(dwPass)+0x33;
			pData[byIndex++]	= HHBYTE(dwPass)+0x33;
			pData[byIndex++]	= LLBYTE(dwOpcode)+0x33;
			pData[byIndex++]	= LHBYTE(dwOpcode)+0x33;
			pData[byIndex++]	= HLBYTE(dwOpcode)+0x33;
			pData[byIndex++]	= HHBYTE(dwOpcode)+0x33;
			dwTime	= (DWORD)(indw(MREG_Y2KSECS)+byValidMin*60);
			if(byCtrl == 0)
				byCtrl	= 0x1A;
			else if(byCtrl == 1)
				byCtrl	= 0x1B;
			else if(byCtrl == 9)
				byCtrl	= 0x1C;
			else if(byCtrl == 2)
				byCtrl	= 0x3A;
			else if(byCtrl == 3)
				byCtrl	= 0x3B;	
			else 
				return 0;
			pData[byIndex++]	= byCtrl + 0x33;
			pData[byIndex++]	= 0x33;
			Sec2Time(dwTime,&Time);
			pData[byIndex++]	= Bin2Bcd(Time.Sec)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Min)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Hour)+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Day)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd(Time.Mon)	+ 0x33;
			pData[byIndex++]	= Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33;
		}
		else
		{
			pTxFm->byCtrl = 0x11;
			pTxFm->byDLen = 4;
			pData[byIndex++] = LLBYTE(dwDI)+0x33;
			pData[byIndex++] = LHBYTE(dwDI)+0x33;
			pData[byIndex++] = HLBYTE(dwDI)+0x33;
			pData[byIndex++] = HHBYTE(dwDI)+0x33;
		}
	}		
	byCS = CheckSum(&pTxFm->byS68,(DWORD)(byIndex+sizeof(T645Fm)));
	pData[byIndex++]	= byCS;	
	pData[byIndex++]	= 0x16;
	
	return (BYTE)(byIndex+sizeof(T645Fm));
}
///////////////////////////////////////////////////////////////
//	函 数 名 : bGetMetSta
//	函数功能 : 获取电能表状态字
//	处理过程 : 
//	备    注 : 用于主站进行拉合闸操作
//	作    者 : 张顺
//	时    间 : 2018年1月14日
//	返 回 值 : BOOL 
//	参数说明 : *pBuf 返回报文指针,wSta电能表状态字
///////////////////////////////////////////////////////////////
BOOL bGetMetSta(BYTE *pBuf,WORD *wSta)
{
T645Fm *pFrame = NULL;
BYTE *pData = NULL;
DWORD dwDI;

	CHECKPTR(pBuf,FALSE);
	pFrame = (T645Fm *)pBuf;
	if (pFrame->byCtrl&BIT6)
		return FALSE;
	pData = (BYTE *)(pFrame+1);
	Sub33(pData,pFrame->byDLen);
	dwDI = MDW(pData[3],pData[2],pData[1],pData[0]);
	pData += sizeof(DWORD);
	if (dwDI == 0x04000503)
	{
		*wSta = MW(pData[1],pData[0]);
		return TRUE;
	}
	else
		return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ClearDataFlag
//	函数功能 : 清除数据标识
//	处理过程 : 
//	备    注 : 用于载波抄表
//	作    者 : 张顺
//	时    间 : 2020年12月31日
//	返 回 值 : void 
//	参数说明 : byFlag 标识类型 byType用户类型
///////////////////////////////////////////////////////////////
void ClearDataFlag(BYTE byFlag,BYTE byType)
{
	if (byFlag&BIT0)						//日冻结数据采集标识
	{
		if ((byType&0x30) == 0x30)
		{
			ClearSFlag(MSF_DAP,0);
			ClearSFlag(MSF_DRP,0);
			ClearSFlag(MSF_DAR,0);
			ClearSFlag(MSF_DRR,0);
		}
		else
		{
			ClearSFlag(MSF_DAP,0);
			ClearSFlag(MSF_DAR,0);
		}
	}
}
////////////////////////////////////////////
//	函 数 名 : bGetCfgDataDI
//	函数功能 : 根据07规约数据标识获取对应97规约数据标识
//	处理过程 :
//	备    注 : 用于透传抄表
//	作    者 : 张顺
//	时    间 : 2021年03月08日
//	返 回 值 : WORD
//	参数说明 : dwDI
////////////////////////////////////////////
WORD bGetCfgDataDI(DWORD dwDI)
{
WORD wIndex;
WORD wDI;

	wDI = NULLP;
	for (wIndex=0;wIndex<ArraySize(DICfg_CSG);wIndex++)
	{
		if(DICfg_CSG[wIndex].dw07DI == dwDI)
		{
			wDI = DICfg_CSG[wIndex].w97DI;
			break;
		}
	}
	return wDI;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : BroadcastSetTimeDaemon
//	函数功能 : 根据E0000134参数下发广播校时命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void BroadcastSetTimeDaemon(void)
{
TRouter_CSG *pRouter = NULL;
TSysCfg *pSysCfg = &gSysCfg;
BYTE byBroadInteerval = pSysCfg->byFDBroadInterval;
BYTE byJSNum = pSysCfg->byFDJSNum;

	DEFAULT_VAL(byBroadInteerval,20);
	DEFAULT_VAL(byJSNum,20);
	
	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	
	if(indw(MREG_Y2KSECS) < pSysCfg->dwFDJSStartTime)//还未到校时开始时间
		return;
	if(indw(MREG_Y2KSECS) > pSysCfg->dwFDJSEndTime)//超过校时结束时间，关闭校时功能
	{
		if(pSysCfg->byFDJSValid)
		{
			pSysCfg->byFDJSValid = FALSE;
			pRouter->byFDJSNum = 0;
			pRouter->byFDJSFlag &= ~BIT0;
#if(MOS_MSVC)
			Trace("Close FDJS");
#endif
			FreshPara(FLAG_SYS_CSG);
		}
		return;
	}
	if(pSysCfg->byFDJSValid)//分段校时开关为开
	{	
		if(!GetMinDelayTime())
			pRouter->dwMinDelayTime = 0;		//获取最小通信延时失败则默认为0
		if(pRouter->dwLastFDJSTime > indw(MREG_Y2KSECS))
			pRouter->dwLastFDJSTime = 0;
		if((indw(MREG_Y2KSECS)-pRouter->dwLastFDJSTime) >= (DWORD)(byBroadInteerval*60))
		{
			if((pRouter->byFDJSFlag & BIT0) == 0)//首次校时使用当前时间
			{
				if(DealBroadcastSetTime())
				{
					pRouter->byFDJSNum++;
					pRouter->dwLastFDJSTime = indw(MREG_Y2KSECS);
					pRouter->byFDJSFlag |= BIT0;
					return;
				}
			}
			if(DealBroadcastSetTime())
			{
				pRouter->byFDJSNum++;
				pRouter->dwLastFDJSTime = indw(MREG_Y2KSECS);
			}
		}
		if(pRouter->byFDJSNum > byJSNum)
		{
			pRouter->byFDJSFlag &= ~BIT0;
			pRouter->byFDJSNum = 0;
			pSysCfg->byFDJSValid = FALSE;
#if(MOS_MSVC)
			Trace("Close FDJS");
#endif
			FreshPara(FLAG_SYS_CSG);
		}
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : DealBroadcastSetTime
//	函数功能 : 按任务处理电能表广播校时
//	处理过程 : 
//	备    注 : 无空闲任务或添加任务失败时等待
//	作    者 : 张顺
//	时    间 : 2021年11月04日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL DealBroadcastSetTime(void)
{
TRouter_CSG *pRouter = NULL;
T645Fm *pFrame = NULL;
TMP *pMp = NULL;
DATA_TASK *pTaskData = NULL;
BYTE *pBuf = NULL;
TSysCfg *pSysCfg = &gSysCfg;
BYTE byJSInterval = pSysCfg->byFDJSInterval;
BYTE byNoMax = pSysCfg->byFDJSNum;
BYTE byNo = 0;
TTime Time;
DWORD dwTime=0;
BOOL bRc;
WORD wTaskNo;
BYTE Data[256];
BYTE bySrc[6];
BYTE byDes[6];
BYTE byLen;
BYTE byCS;

	bRc = FALSE;
	for(wTaskNo=MIN_CJTASK_NO;wTaskNo<=MAX_CJTASK_NO;wTaskNo++)			//检索空闲任务
	{
		if(FALSE == Task_Check(wTaskNo))
		{
			bRc = TRUE;													
			break;
		}
	}

	if (bRc)															//检索到空闲任务
	{
		pRouter = GetRouterApp_CSG();
		CHECKPTR(pRouter,FALSE);
		byNo = pRouter->byFDJSNum;
		dwTime = indw(MREG_Y2KSECS);
			
		if(byNo)
		{
			if(byNo%2)			//奇数次+对时间隔
				dwTime += pRouter->dwMinDelayTime+((byJSInterval*60)*((byNo-1)/2)+30);
			else				//偶数次-对时间隔
				dwTime += pRouter->dwMinDelayTime-((byJSInterval*60)*((byNo-1)/2)+30);
		}
			
		Sec2Time(dwTime,&Time);
#if(MOS_MSVC)
		Trace("[%d]FDJS: %04d-%02d-%02d %02d:%02d:%02d",pRouter->byFDJSNum,Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
#endif
		memset(Data,0,sizeof(Data));
		pTaskData = (DATA_TASK *)Data;
		pBuf = (BYTE *)(pTaskData+1);
		memset(pBuf,0xFE,NUM_FE);
		byLen = 0;

		pBuf += NUM_FE;
		pFrame = (T645Fm *)pBuf;
		pFrame->byS68 = 0x68;
		pFrame->byE68 = 0x68;
		pFrame->dwAddr = 0x99999999;
		pFrame->wAddEx = 0x9999;
		byLen += sizeof(T645Fm);				
		pFrame->byCtrl = 0x08;
		pFrame->byDLen = 0x06;
		pBuf[byLen++] = Bin2Bcd(Time.Sec) + 0x33;
		pBuf[byLen++] = Bin2Bcd(Time.Min) + 0x33;
		pBuf[byLen++] = Bin2Bcd(Time.Hour)+ 0x33;
		pBuf[byLen++] = Bin2Bcd(Time.Day) + 0x33;
		pBuf[byLen++] = Bin2Bcd(Time.Mon) + 0x33;
		pBuf[byLen++] = Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33;				
		byCS = CheckSum(pBuf,byLen);
		pBuf[byLen++] = byCS;
		pBuf[byLen++] = 0x16;				
		byLen += NUM_FE;

		pTaskData->wID = wTaskNo;
		pTaskData->byTaskMode &= ~BIT7;							//不需要返回数据				
		pTaskData->byTaskMode |= TASK_PRI_1;					//任务优先级,广播采用高优先级
		pTaskData->wTimeOut = pRouter->wTimeOut;
		pTaskData->byLen = byLen;
		
		byLen += sizeof(DATA_TASK);
		
		MDDWW2Byte(pRouter->dwMainAddr,pRouter->wMainAddr,bySrc);//源地址
		memset(byDes,0x99,6);									//目的地址		
		
		if (AddTask(Data,byLen,bySrc,byDes))
		{
			pRouter->MpTask.TaskFlag[wTaskNo/8] |= 1<<(wTaskNo%8);
			pRouter->MpTask.TInfo[wTaskNo].dwStarTime = gdwRunCount;
			pRouter->MpTask.TInfo[wTaskNo].wMPNo = 0xFFFF;
			pRouter->MpTask.TInfo[wTaskNo].dwDI = 0xFFFFFFFF;
			pRouter->MpTask.TInfo[wTaskNo].wTimeOut = pTaskData->wTimeOut;
			pRouter->MpTask.TInfo[wTaskNo].byStatus = TASK_SUCC;
			pRouter->MpTask.TInfo[wTaskNo].dwStatusTime = gdwRunCount;
			pRouter->wUnCompleteTask ++;
			
			if (pRouter->bTaskStatus == FALSE)
				StartTask();
		}
		else
			bRc = FALSE;										//任务添加失败
	}
	return bRc;
}
BOOL GetMinDelayTime(void)
{
TRouter_CSG *pRouter = GetRouterApp_CSG();
DWORD dwArrayTmp[3] = {0};
DWORD dwDelay = 0;
DWORD dwTmp = 0;
WORD wMPNo = pRouter->wIDNum;
WORD wNo;

	CHECKPTR(pRouter,FALSE);
	for (wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)
	{
		if(mpReadMetDiffInfo(wNo,dwArrayTmp))
		{
			if(dwArrayTmp[0]&&dwArrayTmp[1])
			{
				dwDelay = (dwArrayTmp[1]-dwArrayTmp[0])/2;
				if(dwTmp<dwDelay)
				{
					dwTmp = dwDelay;
					pRouter->dwMinDelayTime = dwTmp;
				}
			}
			else
				return FALSE;
		}
	}
	return TRUE;
}


static BOOL IsAllBcd(BYTE *pdata, BYTE len)
{
BYTE byI;

	for(byI=0; byI<len; byI++)
	{
		if(((*pdata & 0x0F) > 0x09)||((*pdata & 0xF0) > 0x90))
			return FALSE;
		pdata++;
	}
	return TRUE;
}

static BYTE DA2MP(WORD wDA,WORD *wArry)
{
BYTE byDA1;
BYTE byDA2;
BYTE byI;
BYTE byNum;

	byNum = 0;
	if (wDA == 0xFFFF)
		wArry[byNum++] = 0xFFFF;
	else if (wDA == 0x0000)
		wArry[byNum++] = 0xFFFF;
	else
	{
		byDA1 = LOBYTE(wDA);
		byDA2 = HIBYTE(wDA);
		if ((byDA1==0x00) || (byDA2==0x00))
			wArry[byNum++] = 0xFFFF;
		else
		{
			for(byI=0;byI<8;byI++)
			{
				if(byDA1&(BYTE)(1<<byI))
					wArry[byNum++] = (WORD)((byDA2-1)*8+byI+1);
			}
		}
	}
	return byNum;
}

void SetLoadInfoFlag(void)
{
	SetSFlag(MSF_LOAD_MODE,0);
	SetSFlag(MSF_LOAD_GAP_1,0);
	SetSFlag(MSF_LOAD_GAP_2,0);
	SetSFlag(MSF_LOAD_GAP_3,0);
	SetSFlag(MSF_LOAD_GAP_4,0);
	SetSFlag(MSF_LOAD_GAP_5,0);
	SetSFlag(MSF_LOAD_GAP_6,0);
}

void SetLoadDIFlag(void)
{
TGy *pGy = NULL;
TMP *pMP = NULL;
WORD wIndex;
WORD wMPNum;
BOOL bRc;

	pGy = GetRouterGy_CSG();
	CHECKPTR0(pGy);
	wMPNum = pGy->wMPNum;
	pGy->pDI = pGy->apDI;
	for (wIndex=0;wIndex<wMPNum;wIndex++,pGy->pDI++)
	{
		pMP = pGetMP(pGy->pDI->wMPNo);
		if (pMP)
		{
			bRc = TRUE;
			if (IsMp97Drive(pGy->pDI->wMPNo))
				bRc = FALSE;
			if (bRc)
			{
				if (pMP->Cfg.Met.tMeterWork.LoadInfo.wLoadMode)
				{
					SetDataDIFlag(BIT5,pMP->Cfg.Met.byUserType);
					pMP->Cfg.Met.tMeterWork.byTaskFlag &= ~BIT3;
				}
			}
		}
	}
}

void SetMpGatherFlag(WORD wMPNo,BYTE byCnt,DWORD *pDI)
{
TGy *pGy = NULL;
TMP *pMP = NULL;
BYTE byI;
WORD wIndex;
WORD wMPNum;
WORD wMSF;
DWORD dwDI;
BOOL bRc;

	bRc = FALSE;
	pGy = GetRouterGy_CSG();
	if (pGy)
	{
		wMPNum = pGy->wMPNum;
		pGy->pDI = pGy->apDI;
		for (wIndex=0;wIndex<wMPNum;wIndex++,pGy->pDI++)
		{
			if (pGy->pDI->wMPNo == wMPNo)
			{
				pMP = pGetMP(wMPNo);
				if (pMP)
				{
					if (pMP->byValid == 1)
						bRc = TRUE;
				}
				break;
			}
		}
	}

	if (bRc && (pDI != NULL))
	{
		for (byI=0;byI<byCnt;byI++)
		{
			dwDI = pDI[byI];
			if (IsMp97Drive(wMPNo))
				wMSF = DITOMSF(FALSE,dwDI);
			else
				wMSF = DITOMSF(TRUE,dwDI);
			if (wMSF != 0xFFFF)
				SetSFlag(wMSF,0);
		}
	}
}

void SetMpFlagExpand(WORD wMPNo, DWORD id)
{
BYTE byI;

	if (IsVipMP(wMPNo))
	{
		for (byI = 0; byI < sizeof(g_MultDIGroup)/sizeof(g_MultDIGroup[0]); byI++)
		{
			if (g_MultDIGroup[byI].blockDI == id)
			{
				SetMpGatherFlag(wMPNo, g_MultDIGroup[byI].subCount, (DWORD*)g_MultDIGroup[byI].subDIs);
				return;
			}
		}
	}
	else
	{
		for (byI = 0; byI < sizeof(g_SingDIGroup)/sizeof(g_SingDIGroup[0]); byI++)
		{
			if (g_SingDIGroup[byI].blockDI == id)
			{
				SetMpGatherFlag(wMPNo, g_SingDIGroup[byI].subCount, (DWORD*)g_SingDIGroup[byI].subDIs);
				return;
			}
		}
	}
}

void SetTaskFlag(TCSGGTaskCfg *pCfg)
{
TMP *pMp = NULL;
TGy *pGy = NULL;
TMPInfo *pDI = NULL;
WORD wMPNo;
WORD wMPNum;
WORD wMpList[8];
WORD wI;
BYTE byDANum;
BYTE byDINum;
BYTE byMpNum;
BYTE byI;
BYTE byJ;

	CHECKPTR0(pCfg);
	byDANum = (pCfg->byDANum>ArraySize(pCfg->awDA))?ArraySize(pCfg->awDA):pCfg->byDANum;
	byDINum = (pCfg->byDINum>ArraySize(pCfg->adwDI))?ArraySize(pCfg->adwDI):pCfg->byDINum;
	for (byI=0;byI<byDANum;byI++)
	{
		byMpNum = DA2MP(pCfg->awDA[byI],wMpList);
		for (byJ=0;byJ<byMpNum;byJ++)
		{
			wMPNo = wMpList[byJ];
			if (wMPNo == 0xFFFF)
			{
				pGy = GetRouterGy_CSG();
				if (pGy)
				{
					wMPNum = pGy->wMPNum;
					pDI = pGy->apDI;
					for (wI=0;wI<wMPNum;wI++,pDI++)
					{
						wMPNo = pDI->wMPNo;
						pMp = pGetMP(wMPNo);
						if (pMp)
						{
							SetMpGatherFlag(wMPNo,byDINum,pCfg->adwDI);
							pMp->Cfg.Met.tMeterWork.byTaskFlag &= ~BIT3;
						}
					}
				}
			}
			else
			{
				pMp = pGetMP(wMPNo);
				if (pMp)
				{
					SetMpGatherFlag(wMPNo,byDINum,pCfg->adwDI);
					pMp->Cfg.Met.tMeterWork.byTaskFlag &= ~BIT3;
				}
			}
		}
	}
}

void Rec_Load_Mode(BYTE *pData,BYTE byLen)
{
BYTE byMode;
WORD wMPNo;
TMP *pMp = NULL;

	Sub33(pData,byLen);
	byMode = *pData;

	wMPNo = GetMP();
	pMp = pGetMP(wMPNo);
	if (pMp)
		pMp->Cfg.Met.tMeterWork.LoadInfo.wLoadMode = byMode;
}

void Rec_Load_Gap(BYTE *pData,BYTE byLen,BYTE byType)
{
WORD wData;
WORD wMPNo;
BYTE byNo;
TMP *pMp = NULL;

	Sub33(pData,byLen);
	wData = MW(pData[1],pData[0]);
	if ((byType>=2) && (byType<=0x07))
	{
		byNo = (BYTE)(byType-2);
		wMPNo = GetMP();
		pMp = pGetMP(wMPNo);
		if (pMp)
			pMp->Cfg.Met.tMeterWork.LoadInfo.wLoadGap[byNo] = wData;
	}
}

void WriteMpLoadData(DWORD dwTime,BYTE byType,BYTE byNo,DWORD dwValue,BOOL block)
{
TMpLoadData *pMpLoadData = NULL;
TMultMpLoadDataUnit *pMultUnit = NULL;
TSingMpLoadDataUnit *pSingUnit = NULL;
TSingMpLoadData *pSingMpLoadData = NULL;
TMultMpLoadData *pMultMpLoadData = NULL;
TMP *pMp = NULL;
BYTE byTmp;
WORD wMPNo;
WORD wNo;
WORD wFrz;
BOOL bRc;
DWORD dwTimeNow = 0;
DWORD dwDTime;

	wMPNo = GetMP();
	pMp = pGetMP(wMPNo);
	CHECKPTR0(pMp);

	dwTimeNow = Time2Min(&gSysTime);
	dwDTime = dwTime/60;
#if (MUSER == MAR_GUI_ZHOU)
	mpSaveLoadData(dwTimeNow);
#endif
	pMpLoadData = pGetMpLoadData();
	CHECKPTR0(pMpLoadData);

	SM_P(MPV_HIS);
#if (MUSER == MAR_GUI_ZHOU)
	if (dwDTime != gMPSData->dwMpLoadDataSTM/60)
	{
		SM_V(MPV_HIS);
		return;
	}
#endif
	wFrz = (WORD)(dwTime%60);
	wFrz /= 15;
	if (IsVipMP(wMPNo))
	{
		wNo = MP2VipDev(wMPNo);
		if (wNo < MAX_ZBMULTIMETER_NUM)
		{
			pMultMpLoadData = &pMpLoadData->MultMpLoadData[wNo];
			bRc = TRUE;
			if ((pMultMpLoadData->dwAddr==pMp->Cfg.Met.dwAddr) && (pMultMpLoadData->wAddrEx==pMp->Cfg.Met.wAddrEx))
				bRc = FALSE;
			if (bRc)
			{
				pMultMpLoadData->wAddrEx = pMp->Cfg.Met.wAddrEx;
				pMultMpLoadData->dwAddr = pMp->Cfg.Met.dwAddr;
				memset(pMultMpLoadData->MultMpLoadDataUnit,0,sizeof(pMultMpLoadData->MultMpLoadDataUnit));
			}

			pMultUnit = &pMultMpLoadData->MultMpLoadDataUnit[wFrz];
			if ((byType==0x01) || (byType==0x02))
			{
				if ((byNo>=1) && (byNo<=0x03))
				{
					byTmp = (BYTE)(byNo-1);
					if (byType == 0x02)
						byTmp += 3;
					pMultUnit->YC[byTmp] = dwValue;
					pMultUnit->dwYCFlag |= (DWORD)(1<<byTmp);
				}
			}
			else if ((byType == 0x03) || (byType==0x04) || (byType==0x05))
			{
				if (byNo <= 0x03)
				{
					byTmp = byNo;
					if (byType == 0x03)
						byTmp += 6;
					else if (byType == 0x04)
						byTmp += 10;
					else
						byTmp += 14;
					pMultUnit->YC[byTmp] = dwValue;
					pMultUnit->dwYCFlag |= (DWORD)(1<<byTmp);
				}
			}
			else if ((byType==0x06) || (byType==0x07))
			{
				if ((byNo>=0x01) && (byNo<=0x04))
				{
					byTmp = (BYTE)(byNo-1);
					if (byType == 0x07)
						byTmp += 4;
					pMultUnit->CI[byTmp] = dwValue;
					pMultUnit->dwCIFlag |= (DWORD)(1<<byTmp);
				}
			}
			else if (byType==0x08)
			{
				if ((byNo>=0x01) && (byNo<=0x02))
				{
					byTmp = (BYTE)(byNo-1);
					byTmp += 18;
					pMultUnit->YC[byTmp] = dwValue;
					pMultUnit->dwYCFlag |= (DWORD)(1<<byTmp);
				}
			}
		}
	}
	else
	{
		if ((wMPNo >= MP_STARTNO) && (wMPNo < MP_STARTNO + MAX_MP_NUM))
		{
			pSingMpLoadData = &pMpLoadData->SingMpLoadData[wMPNo-MP_STARTNO];
			bRc = TRUE;
			if ((pSingMpLoadData->dwAddr==pMp->Cfg.Met.dwAddr) && (pSingMpLoadData->wAddrEx==pMp->Cfg.Met.wAddrEx))
				bRc = FALSE;
			if (bRc)
			{
				pSingMpLoadData->wAddrEx = pMp->Cfg.Met.wAddrEx;
				pSingMpLoadData->dwAddr = pMp->Cfg.Met.dwAddr;
				memset(pSingMpLoadData->SingMpLoadDataUnit,0,sizeof(pSingMpLoadData->SingMpLoadDataUnit));
			}

			pSingUnit = &pSingMpLoadData->SingMpLoadDataUnit[wFrz];
			if (byType == 0x01)
			{
				if (byNo == 0x01)
				{
					pSingUnit->YC[0] = dwValue;
					pSingUnit->byYCFlag |= BIT0;
				}
			}
			else if (byType == 0x02)
			{
				if (byNo == 0x01)
				{
					pSingUnit->YC[1] = dwValue;
					pSingUnit->byYCFlag |= BIT1;
				}
			}
			else if (byType == 0x03)
			{
				if (byNo == 0x00)
				{
					pSingUnit->YC[2] = dwValue;
					pSingUnit->byYCFlag |= BIT2;
				}
			}
			else if (byType == 0x05)
			{
				if (byNo == 0x00)
				{
					pSingUnit->YC[3] = dwValue;
					pSingUnit->byYCFlag |= BIT3;
				}
			}
			else if (byType == 0x08)
			{
				if (byNo == 0x01)
				{
					pSingUnit->YC[4] = dwValue;
					pSingUnit->byYCFlag |= BIT4;
				}
			}
			else if (byType == 0x06)
			{
				if ((byNo>=0x01) && (byNo<=0x02))
				{
					byTmp = (BYTE)(byNo-1);
					pSingUnit->CI[byTmp] = dwValue;
					pSingUnit->byCIFlag |= (BYTE)(1<<byTmp);
				}
			}
		}
	}
	if ((byType>=1) && (byType<=8))
	{
		if (byType <= 2)
			byTmp = 0;
		else if (byType <= 4)
			byTmp = 1;
		else
			byTmp = (BYTE)(byType-3);
		pMp->Cfg.Met.tMeterWork.LoadInfo.wLoadFlag |= (BYTE)(1<<byTmp);
	}
	SM_V(MPV_HIS);
}

void Rec_LoadData(BYTE *pData,BYTE byLen,BYTE byType,BYTE byNo)
{
BYTE byPack;
BYTE byI;
BYTE byJ;
BYTE byTmp;
BYTE byNum;
WORD wTmp;
DWORD dwTmp;
DWORD dwTime;
TTime Time;
BOOL bSign;

	CHECKPTR0(pData);
	if (byLen >= 5)
	{
		Sub33(pData,byLen);
		memset(&Time,0,sizeof(TTime));
		Time.Min = Bcd2Bin(pData[0]);
		Time.Hour = Bcd2Bin(pData[1]);
		Time.Day = Bcd2Bin(pData[2]);
		Time.Mon = Bcd2Bin(pData[3]);
		Time.wYear = (WORD)(Bcd2Bin(pData[4])+2000);
		if (TimeIsValid(&Time))
		{
			dwTime = Time2Min(&Time);
			byLen -= 5;
			pData += 5;

			if ((byType==0x01) || (byType==0x05))
			{
				if (byNo == 0xFF)
				{
					byTmp = (BYTE)((byType==0x05)?0:1);
					byPack = (byType==0x05)?(BYTE)(byLen/8):(BYTE)(byLen/6);
					for (byI=0;byI<byPack;byI++)
					{
						for (byJ=0;byJ<(BYTE)((byType==0x05)?4:3);byJ++)
						{
							if(IsAllBcd(pData,2))
							{
								wTmp = MW(pData[1],pData[0]);
								bSign = FALSE;
								if (byType == 0x05)
								{
									if (pData[1]&BIT7)
										bSign = TRUE;
								}
								if (bSign)
								{
									wTmp = MW((BYTE)(pData[1]&0x7F),pData[0]);
									dwTmp = WBcd2Bin(wTmp);
									dwTmp = (DWORD)(0-dwTmp);
								}
								else
									dwTmp = WBcd2Bin(wTmp);
								WriteMpLoadData((DWORD)(dwTime+byI*15),byType,(BYTE)(byJ+byTmp),dwTmp,TRUE);
							}
							pData += 2;
						}
					}
				}
				else
				{
					byPack = (BYTE)(byLen/2);
					for (byI=0;byI<byPack;byI++)
					{
						if(IsAllBcd(pData,2))
						{
							wTmp = MW(pData[1],pData[0]);
							bSign = FALSE;
							if (byType == 0x05)
							{
								if (pData[1]&BIT7)
									bSign = TRUE;
							}
							if (bSign)
							{
								wTmp = MW((BYTE)(pData[1]&0x7F),pData[0]);
								dwTmp = WBcd2Bin(wTmp);
								dwTmp = (DWORD)(0-dwTmp);
							}
							else
								dwTmp = WBcd2Bin(wTmp);
							WriteMpLoadData((DWORD)(dwTime+byI*15),byType,byNo,dwTmp,FALSE);
						}
						pData += 2;
					}
				}
			}
			else if ((byType==0x02) || (byType==0x03) || (byType==0x04) || (byType==0x08))
			{
				if (byNo == 0xFF)
				{
					if(byType==0x02)
					{
						byTmp = 1;
						byNum = 3;
						byPack = (BYTE)(byLen/9);
					}
					else if(byType==0x08)
					{
						byTmp = 1;
						byNum = 2;
						byPack = (BYTE)(byLen/6);
					}
					else
					{
						byTmp = 0;
						byNum = 4;
						byPack = (BYTE)(byLen/12);
					}
					for (byI=0;byI<byPack;byI++)
					{
						for (byJ=0;byJ<byNum;byJ++)
						{
							if(IsAllBcd(pData,3))
							{
								dwTmp = MDW(0,pData[2],pData[1],pData[0]);
								bSign = FALSE;
								if (pData[2]&BIT7)
									bSign = TRUE;
								if (bSign)
								{
									dwTmp = MDW(0,(BYTE)(pData[2]&0x7F),pData[1],pData[0]);
									dwTmp = DWBcd2Bin(dwTmp);
									dwTmp = (DWORD)(0-dwTmp);
								}
								else
									dwTmp = DWBcd2Bin(dwTmp);
								WriteMpLoadData((DWORD)(dwTime+byI*15),byType,(BYTE)(byJ+byTmp),dwTmp,TRUE);
							}
							pData += 3;
						}
					}
				}
				else
				{
					byPack = (BYTE)(byLen/3);
					for (byI=0;byI<byPack;byI++)
					{
						if(IsAllBcd(pData,3))
						{
							dwTmp = MDW(0,pData[2],pData[1],pData[0]);
							bSign = FALSE;
							if (pData[2]&BIT7)
								bSign = TRUE;
							if (bSign)
							{
								dwTmp = MDW(0,(BYTE)(pData[2]&0x7F),pData[1],pData[0]);
								dwTmp = DWBcd2Bin(dwTmp);
								dwTmp = (DWORD)(0-dwTmp);
							}
							else
								dwTmp = DWBcd2Bin(dwTmp);
							WriteMpLoadData((DWORD)(dwTime+byI*15),byType,byNo,dwTmp,FALSE);
						}
						pData += 3;
					}
				}
			}
			else if ((byType==0x06) || (byType==0x07))
			{
				if (byNo == 0xFF)
				{
					byPack = (BYTE)(byLen/16);
					for (byI=0;byI<byPack;byI++)
					{
						for (byJ=1;byJ<=4;byJ++)
						{
							if(IsAllBcd(pData,4))
							{
								dwTmp = MDW(pData[3],pData[2],pData[1],pData[0]);
								bSign = FALSE;
								if ((byJ==0x03) || (byJ==0x04))
								{
									if (pData[3]&BIT7)
										bSign = TRUE;
								}
								if (bSign)
								{
									dwTmp = MDW((BYTE)(pData[3]&0x7F),pData[2],pData[1],pData[0]);
									dwTmp = DWBcd2Bin(dwTmp);
									dwTmp = (DWORD)(0-dwTmp);
								}
								else
									dwTmp = DWBcd2Bin(dwTmp);
								WriteMpLoadData((DWORD)(dwTime+byI*15),byType,byJ,dwTmp,TRUE);
							}
							pData += 4;
						}
					}
				}
				else
				{
					byPack = (BYTE)(byLen/4);
					for (byI=0;byI<byPack;byI++)
					{
						if(IsAllBcd(pData,4))
						{
							dwTmp = MDW(pData[3],pData[2],pData[1],pData[0]);
							bSign = FALSE;
							if ((byNo==0x03) || (byNo==0x04))
							{
								if (pData[3]&BIT7)
									bSign = TRUE;
							}
							if (bSign)
							{
								dwTmp = MDW((BYTE)(pData[3]&0x7F),pData[2],pData[1],pData[0]);
								dwTmp = DWBcd2Bin(dwTmp);
								dwTmp = (DWORD)(0-dwTmp);
							}
							else
								dwTmp = DWBcd2Bin(dwTmp);
							WriteMpLoadData((DWORD)(dwTime+byI*15),byType,byNo,dwTmp,FALSE);
						}
						pData += 4;
					}
				}
			}
		}
	}
}
