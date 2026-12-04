#ifndef _GB2008_FUNS_H_
#define _GB2008_FUNS_H_

#include "GB2008DataDef.h"
#include "GB2008.h"
#if(MD_GB2008==YES)

/********************************************************************
	created:	2007/12/06
	created:	6:12:2007   15:53
	filename: 	D:\DF6203\研发库\Apps\Standard\GB2008\GB2008Funs.h
	file path:	D:\DF6203\研发库\Apps\Standard\GB2008
	file base:	GB2008Funs
	file ext:	h
	author:		wfg
	
	purpose:	GB基本函数，单位0.01V;0.001A;0.001kWh/kvarh;0.0001kW/kvar
*********************************************************************/

#ifdef __cplusplus
#	if __cplusplus
		extern "C" {
#	endif
#endif //#ifdef __cplusplus	


//////////////////////////////////////////////////////////////////////////
//数据转换
///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT01ToTime
//	函数功能 : 
//			   
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月22日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空; pTm-不可为空; td-转换方向
///////////////////////////////////////////////////////////////
BOOL GB28_DT01ToTime( GB28_DATA_TYPE_01 *pType, TTime *pTm, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT02ToLong
//	函数功能 : GB28_DATA_TYPE_02 <-> long 扩大1000倍
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月22日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT02ToLong( GB28_DATA_TYPE_02 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT03ToLong
//	函数功能 : 将数据格式03转换成long类型
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : DR_ERR - 失败; 成功 - 返回和du相同的值
//	参数说明 : GB28_DATA_TYPE_03 *pType 03类型指针,不可为空;
//			   long *pLong 返回转换后的long值;
//			   DT03_UNIT du 希望转换的单位；DR_KWH - 单位为kWh、厘; DR_MWH - MWh、元
///////////////////////////////////////////////////////////////
typedef enum DT03_UNIT{ DU_ERR, DU_KWH_LI, DU_MWH_YUAN, DU_DEFUALT } DT03_UNIT;
DT03_UNIT GB28_DT03ToLong( GB28_DATA_TYPE_03 *pType, long *pLong, DT03_UNIT du, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT04ToDW
//	函数功能 : GB28_DATA_TYPE_04 <-> DWORD 
//	处理过程 : DWORD 为02格式中低位(word)为数值单位 %, 高位(word)0-上浮;1-下浮
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月22日
//	返 回 值 : DWORD, 低位(word)为数值单位 %, BIT31: 0-上浮;1-下浮
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT04ToDW( GB28_DATA_TYPE_04 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT05ToLong
//	函数功能 : GB28_DATA_TYPE_05 <-> long
//	处理过程 : long 扩大10倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT05ToLong( GB28_DATA_TYPE_05 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT06ToShort
//	函数功能 : GB28_DATA_TYPE_06 <-> long
//	处理过程 : long 扩大100倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT06ToLong( GB28_DATA_TYPE_06 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT07ToDW
//	函数功能 : GB28_DATA_TYPE_07 <-> WORD
//	处理过程 : WORD 扩大10倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT07ToW( GB28_DATA_TYPE_07 *pType, WORD *pW, TRANS_DIR td, MULTIPLE mul  );
BOOL GB28_DT07ToDW( GB28_DATA_TYPE_07 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT08ToDW
//	函数功能 : GB28_DATA_TYPE_08 <-> WORD
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT08ToDW( GB28_DATA_TYPE_08 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT09ToLong
//	函数功能 : GB28_DATA_TYPE_09 <-> long
//	处理过程 : long 扩大10000倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空;long *pLong 不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT09ToLong( GB28_DATA_TYPE_09 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul  );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT10ToDW
//	函数功能 : GB28_DATA_TYPE_10 <-> DWORD
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月06日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空;
///////////////////////////////////////////////////////////////
BOOL GB28_DT10ToDW( GB28_DATA_TYPE_10 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT11ToDW
//	函数功能 : GB28_DATA_TYPE_11 <-> DWORD
//	处理过程 : 扩大100倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月06日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空;
///////////////////////////////////////////////////////////////
BOOL GB28_DT11ToDW( GB28_DATA_TYPE_11 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  );


///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT12ToDWW
//	函数功能 : GB28_DATA_TYPE_12 <-> WORD 和 DWORD
//	处理过程 : WORD 为高位; DWORD 为低位 不进行BCD与BIN转换
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
//				DWORD *pDW, WORD *pW 为
///////////////////////////////////////////////////////////////
BOOL GB28_DT12ToDWW( GB28_DATA_TYPE_12 *pType, DWORD *pDW, WORD *pW, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT13ToDW
//	函数功能 : GB28_DATA_TYPE_13 <-> DWORD
//	处理过程 : 理论扩大10000倍，但因为外部精度到0.001kWh,且扩大10000倍，TD12时，DWORD可能越限，
//				mul 与其他的相反，为缩小倍数，即当 mul=M_10时，扩大1000倍
//	备    注 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT13ToDW( GB28_DATA_TYPE_13 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT14ToDW
//	函数功能 : GB28_DATA_TYPE_14 <-> DWORD
//	处理过程 : 理论扩大10000倍，但因为外部精度到0.001kWh,且扩大10000倍，TD12时，DWORD可能越限，
//	备    注 : 故当TD12时，扩大1000倍，0.0001kWh精度损失;TD21按外部精度0.001kWh转换
//	作    者 : 王福广
//	时    间 : 2007年12月06日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空;
///////////////////////////////////////////////////////////////
BOOL GB28_DT14ToDW( GB28_DATA_TYPE_14 *pType, DWORD *pDW, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT15ToTime
//	函数功能 : 
//			   
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月22日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空; pTm-不可为空; td-转换方向
///////////////////////////////////////////////////////////////
BOOL GB28_DT15ToTime( GB28_DATA_TYPE_15 *pType, TTime *pTm, TRANS_DIR td );
BOOL GB28_DT15ToDW( GB28_DATA_TYPE_15 *pType, DWORD *pDW, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT16ToTime
//	函数功能 : 当td=TD12时，pTm的年月取当前系统时间的年月值
//			   
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月22日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空; pTm-不可为空; td-转换方向
///////////////////////////////////////////////////////////////
BOOL GB28_DT16ToTime( GB28_DATA_TYPE_16 *pType, TTime *pTm, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT17ToDW
//	函数功能 : GB28_DATA_TYPE_17 <-> DWORD
//	处理过程 : DWORD 为相对于2000年1月1日0点0分的秒数
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT17ToDW( GB28_DATA_TYPE_17 *pType, DWORD *pDW, TRANS_DIR td );
BOOL GB28_DT17ToTime( GB28_DATA_TYPE_17 *pType, TTime *pTm, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT18ToTime
//	函数功能 : GB28_DATA_TYPE_18 <-> TTime
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT18ToTime( GB28_DATA_TYPE_18 *pType, TTime *pTm, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT19ToDW
//	函数功能 : GB28_DATA_TYPE_19 <-> DWORD
//	处理过程 : DWORD 为相对于0点0分的分钟数
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT19ToDW( GB28_DATA_TYPE_19 *pType, DWORD *pDW, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT19ToHM
//	函数功能 : GB28_DATA_TYPE_19 <-> HM
//	处理过程 : HM 高字节为时 低字节为分
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年6月12日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT19ToHM( GB28_DATA_TYPE_19 *pType, WORD *pwHM, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT20ToDW
//	函数功能 : GB28_DATA_TYPE_20 <-> DWORD
//	处理过程 : DWORD 相对于2000年1月1号0点0分的秒数
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT20ToDW( GB28_DATA_TYPE_20 *pType, DWORD *pDW, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT20ToTime
//	函数功能 : GB28_DATA_TYPE_21 <-> TTime
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT20ToTime( GB28_DATA_TYPE_20 *pType, TTime *pTm, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT21ToTime
//	函数功能 : GB28_DATA_TYPE_21 <-> TTime
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT21ToTime( GB28_DATA_TYPE_21 *pType, TTime *pTm, TRANS_DIR td );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT22ToW GB28_DT22ToDW
//	函数功能 : GB28_DATA_TYPE_22 <-> WORD DWORD
//	处理过程 : WORD 扩大10倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT22ToW( GB28_DATA_TYPE_22 *pType, WORD *pW, TRANS_DIR td, MULTIPLE mul );
BOOL GB28_DT22ToDW( GB28_DATA_TYPE_22 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT23ToDW
//	函数功能 : GB28_DATA_TYPE_23 <-> DWORD
//	处理过程 : DWORD 扩大10000倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月28日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT23ToDW( GB28_DATA_TYPE_23 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT25ToLong
//	函数功能 : GB28_DATA_TYPE_26 <-> LONG
//	处理过程 : DWORD 扩大1000倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年01月04日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT25ToLong( GB28_DATA_TYPE_25 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT26ToDW
//	函数功能 : GB28_DATA_TYPE_26 <-> DWORD
//	处理过程 : WORD 扩大1000倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年01月04日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT26ToDW( GB28_DATA_TYPE_26 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  );

///////////////////////////////////////////////////////////////
//	函 数 名 : GB28_DT27ToDW
//	函数功能 : GB28_DATA_TYPE_27 <-> DWORD
//	处理过程 : WORD 扩大1倍
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年01月04日
//	返 回 值 : 
//	参数说明 :	pType - 数据格式指针，不可为空
///////////////////////////////////////////////////////////////
BOOL GB28_DT27ToDW( GB28_DATA_TYPE_27 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  );

//////////////////////////////////////////////////////////////////////////
//组固定格式的上行报文
void MakeDataType03Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_03 **ppType, long *pnValue );
void MakeDataType14Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_14 **pType, DWORD *pdwValue );
void MakeDataType11Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_11 **pType, DWORD *pdwValue );
void MakeDT23XLUp( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_23 **ppType, TXL *xlArry );
void MakeDT17XLUp( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_17 **ppType, TXL *xlArry );
void MakeDT2317XLUp( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_23 **ppType, TXL *xlArry );
void MakeDataType13Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_13 **ppType, DWORD *pdwValue );


///////////////////////////////////////////////////////////////
//	函 数 名 : IsGroupAddr
//	函数功能 : 判断组地址是否有效
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2008年1月2日
//	返 回 值 : 0-不是组地址，其他值-组地址1~8
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
DWORD IsGroupAddr( WORD wAddr );

//////////////////////////////////////////////////////////////////////////
//密码
BOOL GB28CheckPassWord( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE *szPwd, BYTE *rErrType, BYTE rErrData[16] );

///////////////////////////////////////////////////////////////
//	函 数 名 : GetCurveNextPoint
//	函数功能 : 获取曲线数据的下一个时间点
//	处理过程 : 
//	备    注 : 不进行时间与当前时间判断
//	作    者 : 王福广
//	时    间 : 2007年12月18日
//	返 回 值 : T - 成功； F - 失败
//	参数说明 :	pTm - 输入当前时间点，输出下一个时间点
//				dwStep - 时间递增幅度，必须为15的倍数
//				dwR - 倍率(1-96)
///////////////////////////////////////////////////////////////
BOOL GetCurveNextPoint( TTime *pTm, DWORD dwStep, DWORD dwR );

//临时使用
extern DWORD sys_GetStatusInfo(DWORD dwNo);

///////////////////////////////////////////////////////////////
//	函 数 名 : EacCRC
//	函数功能 : 科陆算法方案号1，参数为算法中的密钥。
//	处理过程 : 求CRC, 从报文中的第7个字节开始共12个字节求CRC, 设置的密码为算法中的密钥
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2008年3月3日
//	返 回 值 : WORD
//	参数说明 : BYTE *pBuf,
//				WORD wLen
///////////////////////////////////////////////////////////////
WORD EacCRC(BYTE *pBuf,WORD wLen);

///////////////////////////////////////////////////////////////
//	函 数 名 : GetTimeOfLate
//	函数功能 : 获取输入时间减去TIME_LATE后的时间。
//	处理过程 : 自动取整，即 如果TIME_LATE是 TL_DAY,则天后面（时分秒）的全部清零
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2008年12月17日
//	返 回 值 : void
//	参数说明 : TTime *pTM, TIME_LATE tl
///////////////////////////////////////////////////////////////
typedef enum TIME_LATE{ TL_MON, TL_DAY, TL_HOUR } TIME_LATE;
void CalcuTimeOfLate( TTime *pTM, TIME_LATE tl );
//获取标准的曲线时间
GB28_Td_c GetStandTdc( const GB28_Td_c *pTdc );
//保存/读取1类数据任务最近一次上报报文
BOOL Task1LastWrite( BYTE byTaskNo, BYTE *byData, DWORD dwLen );
BOOL Task1LastRead( BYTE byTaskNo, BYTE **rbyData, DWORD *rdwLen );
//清除此任务（任务删除）
void Task1LastClear( BYTE byTaskNo );
void InversionBuf(DWORD BufLen, BYTE *pBuf);
WORD AddPn(WORD wPn);
#ifdef __cplusplus
	#if __cplusplus
	}
	#endif	
#endif

#endif //#if(MD_GB2008==YES)
#endif //_GB2008_FUNS_H_

