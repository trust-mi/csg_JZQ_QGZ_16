#ifndef _GRPPARA_H_
#define	_GRPPARA_H_
//总加组是否有效标志
BOOL grp_IsValid(BYTE byGRPNo);
BYTE grp_NumRead(void);
/**************************************************************
 *	函 数 名 : grp_Add
 *	函数功能 : 添加一个总加组设备
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : pGrpCfg 
//				TGrpCfg *pGrpCfg
**************************************************************/
BOOL grp_Add(TGrpCfg *pGrpCfg);
BOOL grp_Get(BYTE byNo,TGrpCfg *pGrpCfg);
BOOL grp_Del(BYTE byGRPNo);
/**************************************************************
 *	函 数 名 : grp_ParaWrite
 *	函数功能 : 总加组参数写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0~BIT3--功率/电能冻结密度
//				BIT4--功率控制的功率计算滑差时间(分)，BIT5--功控轮次设定
//				BIT6--电控轮次设定，BIT7--月电量定值（0.01kwh）
//				DWORD * pPara
**************************************************************/
BOOL grp_ParaWrite(BYTE byGRPNo,WORD wFlag, DWORD *pPara);
BOOL grp_ParaRead(BYTE byGRPNo,WORD wFlag, DWORD *pPara);
BOOL grp_CfgCtrlStatus(BYTE byGRPNo,DWORD dwNo,BYTE byStatus,DWORD dwArg0);
BOOL grp_GetCtrlStatus(BYTE byGRPNo,DWORD dwNo,BYTE *pbyStatus,DWORD *pdwArg0);
/**************************************************************
 *	函 数 名 : grp_PKFRParaWrite
 *	函数功能 : 厂休功控参数设置
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0--厂休控定值(0.1w),BIT1--限电起始时间（相对于零点的分钟数）
//				BIT2--限电持续时间(分)，BIT3--限电标志
//				DWORD *pPara
**************************************************************/
BOOL grp_PKFRParaWrite(BYTE byGRPNo,WORD wFlag,DWORD *pPara);
BOOL grp_PKFRParaRead(BYTE byGRPNo,WORD wFlag,DWORD *pPara);

/**************************************************************
 *	函 数 名 : grp_PKBTParaWrite
 *	函数功能 : 营业报停参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0--报停起始时间（相对于2000年的秒数）
//				BIT1--报停结束时间（相对于2000年的秒数）
//				BIT2--报停功率定值(0.1w)
//				DWORD *pPara
**************************************************************/
BOOL grp_PKBTParaWrite(BYTE byGRPNo,WORD wFlag,DWORD *pPara);
BOOL grp_PKBTParaRead(BYTE byGRPNo,WORD wFlag,DWORD *pPara);

/**************************************************************
 *	函 数 名 : grp_BEKParaWrite
 *	函数功能 : 购电控参数设置
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0--购电单号,BIT1--追加/刷新标志
//				BIT2--购电量（0.01kwh），BIT3--报警门限(0.01kwh)
//				BIT4--跳闸门限(0.01kwh)
//				DWORD *pPara
**************************************************************/
BOOL grp_BEKParaWrite(BYTE byGRPNo,WORD wFlag,DWORD *pPara);
BOOL grp_BEKParaRead(BYTE byGRPNo,WORD wFlag,DWORD *pPara);

/**************************************************************
 *	函 数 名 : grp_PKPDParaWrite
 *	函数功能 : 当前功率下浮控
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月14日
 *	返 回 值 : BOOL
 *	参数说明 : BYTE byGRPNo,
//				WORD wFlag,
//				BIT0--当前功率下浮控定值滑差时间(分)
//				BIT1--当前功率下浮控定值浮动系数,BIT2--控后总加有功功率冻结延时时间(分)
//				DWORD *pPara
**************************************************************/
BOOL grp_PKPDParaWrite(BYTE byGRPNo,WORD wFlag,DWORD *pPara);
BOOL grp_PKPDParaRead(BYTE byGRPNo,WORD wFlag,DWORD *pPara);

/**************************************************************
 *	函 数 名 : grp_SetStatus
 *	函数功能 : 设置终端控制状态
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月3日
 *	返 回 值 : void
 *	参数说明 : DWORD dwNo,
//				0--时段控（dwArg0最高位--时段功控投入标志，dwArg0次高位--功控方案号）
//				1--厂休控
//				2--营业报停控
//				3--当前功率下浮控（dwArg0最高位-下浮控滑差时间(分)，dwArg0次高位-下浮控浮动系数,
//									dwArg0次次高位-浮动系数方向(0/1反向)，dwArg0最低位-下浮控总加有功功率冻结延时）
//				4--月电控投入
//				5--购电控投入
//				dwArg0
**************************************************************/
BOOL grp_SetStatus(BYTE byGRPNo,DWORD dwNo,DWORD dwArg0);
BOOL grp_ClrStatus(BYTE byGRPNo,DWORD dwNo);
DWORD grp_GetStatusInfo(BYTE byGRPNo,DWORD dwFlag,DWORD *pData);

BOOL grp_GetPKFixVal(BYTE byGRPNo,TTime *pTime,BYTE *pbyType,long *pnFixVal,DWORD *pdwRc);
BOOL grp_GetEKFixVal(BYTE byGRPNo,BYTE byType,long *pnFixVal);
BOOL grp_GetEKAlmVal(BYTE byGRPNo,BYTE byType,long *pnAlmVal);

DWORD grp_GetCtrlSwStat(BYTE byGRPNo);
#endif
