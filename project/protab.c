#include"user.h"
#include"gyentry.h"
extern void TK_WeiHu(void);
extern void TK_376_2(void);
extern void TK_Router_CSG(void);
///////////////////////////////////////////////////////////////
//	宏 名 称 : MTK_STACK
//	功    能 : 任务堆栈大小定义
//	备    注 : 该数据严重影响系统的稳定，慎改
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define MTK_STACK		(1024*3+8192)				//如果改小，需严格测试

#define NO_WEIHU		0							//不绑定维护
#define WITH_WEIHU		1							//绑定维护
#define MAX_PRO_NUM		ArraySize(TaskCfgTab)

#if(MD_GB2008)
char *strSoftName="国网2013版";
#elif(MD_CSG2015)
char *strSoftName="南网2016版";
#endif

typedef struct _TTranID{
	WORD	wSysGyID;								//本机的规约ID
	WORD	wFKGyID;								//变换后的规约ID
}TTranID;

const TProCfg TaskCfgTab[]={
	{""			,NULLP		,MTK_STACK,  NO_WEIHU},	//0
	{"维护规约",TK_WeiHu	,MTK_STACK,  NO_WEIHU},	//1 WEIHU
	{"国标负控",TK_GB2008	,MTK_STACK,WITH_WEIHU},	//2 国电负控规约
	{"南网负控",TK_CSG2015	,MTK_STACK,WITH_WEIHU},	//3 广电负控规约
 	{"上行645" ,TK_SDLT645  ,MTK_STACK,  NO_WEIHU},	//4 从站645-97规约
	{"上行2007"	,TK_SDLT2007,MTK_STACK,	 NO_WEIHU},	//5 从站2007规约
#if(MT_MODULE == MT_DF6203_JZQ)
	#if(CSG_PROVINCE == _CGS_GUIZHOU_)
	{"Router_CSG_16",TK_Router_CSG,MTK_STACK,  NO_WEIHU},//6 广东16规范
	#else
	{"376.2协议",TK_376_2	,MTK_STACK,  NO_WEIHU},	//6 路由376.2协议
	#endif
#elif(MT_MODULE == MT_DF6203_FK && MD_LPK101)
	{"故障指示器",TK_LPK101,MTK_STACK,  NO_WEIHU},//6
#else
	{""			,NULLP		,MTK_STACK,  NO_WEIHU},	//6
#endif
	{"645搜表", TK_SK645    ,MTK_STACK,  NO_WEIHU},	//7 645规约搜表
	{""			,NULLP		,MTK_STACK,  NO_WEIHU},	//8
	{""			,NULLP   	,MTK_STACK,  NO_WEIHU},	//9
//起始下行规约处，上行规约不能再往下
	{"国标645",TK_MWs645	,MTK_STACK,  NO_WEIHU},	//10 威胜645规约
	{"威胜3.0",TK_WS30		,MTK_STACK,  NO_WEIHU},	//11 威胜3.0规约
	{"江西兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//12 江西九江
	{"江苏兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//13 江苏
	{"福建兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//14 福建永安
	{"盐城兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//15 江苏盐城
	{"广西兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//16
	{"广东兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//17
	{"定制兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//18 CUSTOMIZE
	{"缺省兰吉尔", TK_MZFB446	,MTK_STACK,  NO_WEIHU},//19 DEFAULT
	{"北京块抄",	TK_MWs645	,MTK_STACK,  NO_WEIHU},//20 北京645块抄
	{"",			NULLP		,MTK_STACK,  NO_WEIHU},//21 北京645单抄
	{"645监测",		TK_MWs645	,MTK_STACK,  NO_WEIHU},//22 645侦听规约
	{"ABB",			TK_MAbb		,MTK_STACK,  NO_WEIHU},//23 ABB规约
	{"内蒙645",		TK_MWs645	,MTK_STACK,  NO_WEIHU},//24 内蒙645规约
	{"科陆645",		TK_MWs645	,MTK_STACK,  NO_WEIHU},//25 科陆645
	{"鄂网电子式",	TK_HBM645	,MTK_STACK,  NO_WEIHU},//26 
	{"鄂网多功能",	TK_HBM645	,MTK_STACK,  NO_WEIHU},//27 
	{"645_2007"	,	TK_XDlt645	,MTK_STACK,  NO_WEIHU},//28 国标645_2007
	{"MODBUS"	,	TK_MMODBUS	,MTK_STACK,  NO_WEIHU},//29 Modbus
};

static TTranID TranIDS[]={
	{10,1},	//国标645
	{0 ,2},	//交流采样
	{28,30},//国标645-2007
    {24,11},//费率顺序：总、峰平谷尖，调用内蒙645
#if(MUSER == MAR_JIANG_SU)
	{25,12},//仅支持单费率读取：总、峰谷，调用科陆645
	{11,13},//威胜规约
#else
	{11,12},//威胜规约
	{25,13},//仅支持单费率读取：总、峰谷，调用科陆645
#endif
	{4,100},//上行645规约用于调试
	{1,101},//上行维护规约用于调试
	{29,6},//MODBUS规约
};

BOOL GetGyInfo(WORD wProID,TProCfg *pTC)
{//获取规约信息
	if((wProID>=MAX_PRO_NUM)
		||(TaskCfgTab[wProID].fTask == NULLP))
	{
		pTC->szName2 = "无效规约";
		return FALSE;
	}
	memcpy(pTC,&TaskCfgTab[wProID],sizeof(TProCfg));
	return TRUE;
}

BOOL GetGyComInfo(WORD wProID,WORD *pwBaud,BYTE *pbyCharSize,DWORD *pdwFlag)
{//获取规约的缺省端口信息
	switch(wProID)
	{
	default:
	case 10: //国标645规约
	case 11: //威胜规约
	case 20: //北京645块抄
	case 21: //北京645单抄
	case 22: //645侦听
		*pwBaud		= 1200;
		*pbyCharSize= 8;
		*pdwFlag	= 0x40 | 0x20;
		break; 
	case 28:
	case 5:
		*pwBaud		= 2400;
		*pbyCharSize= 8;
		*pdwFlag	= 0x40 | 0x20;
		break; 
	case 23: //ABB
	case 29: //MODBUS
		*pwBaud		= 9600;
		*pbyCharSize= 8;
		*pdwFlag	= 0x40;//无校验
		break; 
	case 12://兰吉尔446规约
	case 13:
	case 14:
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
		*pwBaud		= 1200;
		*pbyCharSize= 7;
		*pdwFlag	= 0x40 | 0x20;
		break;
	}
	return TRUE;
}

BOOL SysIDIsExistConst( WORD wSysID )
{//系统驱动号是否存在于固定的(TranIDS[])对应列表中
int i,nNum=ArraySize(TranIDS);

	for(i=0;i<nNum;++i)
	{
		if(TranIDS[i].wSysGyID == wSysID )
		{
			return TRUE;
		}
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : FKGy2SysGy
 *	函数功能 : 负控规约号到系统规约号
 *	处理过程 : 未找到对应的规约返回0xFFFF
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月17日
 *	返 回 值 : WORD
 *	参数说明 : WORD wDrvID
**************************************************************/
WORD FKGy2SysGy(WORD wFKID)
{
BYTE byI,byNum=ArraySize(TranIDS);
TProCfg tCfg;

	for(byI=0;byI<byNum;byI++)
	{
		if(TranIDS[byI].wFKGyID == wFKID)
		{
			if( 0 != TranIDS[byI].wSysGyID )
			{
				if ( !GetGyInfo(TranIDS[byI].wSysGyID, &tCfg) )
					break;
			}
			return TranIDS[byI].wSysGyID;
		}
	}
	return 0xFFFF;
}

BOOL IsDlt645_07(WORD wDrvID)
{//是否是DLT07规约
	if((wDrvID>=MAX_PRO_NUM)
		||(TaskCfgTab[wDrvID].fTask == NULLP))
		return FALSE;
	return ((DWORD)(TaskCfgTab[wDrvID].fTask) == (DWORD)(TK_XDlt645));
}

BOOL IsDlt645_97(WORD wDrvID)
{//是否是DLT97规约
	if((wDrvID>=MAX_PRO_NUM)
		||(TaskCfgTab[wDrvID].fTask == NULLP))
		return FALSE;
	return ((DWORD)(TaskCfgTab[wDrvID].fTask) == (DWORD)(TK_MWs645));
}