  ///////////////////////////////////////////////////////////////
//	文 件 名 :InitMPs.c
//	文件功能 :初始化测量点配置
//	作    者 : jjy
//	创建时间 : 2007年11月5日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//	2014.07.21 zhj 移值专变电能表事件分级上报功能
//	2014.08.14 zhj 修改CurDensityCfgRead、CurDensityCfgWrite、GetInfo函数，将曲线密度控制变量移到gMutiMetCfgEx中
///////////////////////////////////////////////////////////////
#include "Flats.h"

extern void InitCSGMPs(void);
extern void InitGDWMPs(void);
extern void WriteCSGMPCfgs(void);
TMP gMP[MAX_MP_NUM];
TMutiMetCfgEx gMutiMetCfgEx[MAX_MULTIMETER_NUM];

void InitMeters(void)
{
WORD wI,wMPNo;
TMP *pMP;

	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		wMPNo	= (WORD)(wI+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(pMP->byType == MP_METER)
		{//启动规约
			DB_AddMeter(wMPNo);
		}
	}
}

static BOOL MPBaseCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
WORD i,wMPNo;
TMP *pMP;

	if(pDH->byVersion < 1)
		return FALSE;
#if(MT_MODULE == MT_DF6203_JZQ)//zd
	if(pDH->wLen < 82)
		return FALSE;
#else
	if(pDH->wLen < 80)
		return FALSE;
#endif
	for(i=0;i<(pDH->wNum)&&(i<MAX_MP_NUM);i++)
	{//测量点编号
		wMPNo	= (WORD)(i+MP_STARTNO); 
		pMP		= pGetMP(wMPNo);
		pMP->byType		= AR_RB(hAR);	
		pMP->byValid	= AR_RB(hAR);	
		pMP->wCT		= AR_RW(hAR);
#if(MT_MODULE == MT_DF6203_JZQ)//zd
		pMP->wPT		= AR_RW(hAR);
#endif
		pMP->Cfg.Met.wNo		= AR_RW(hAR);		//序号
		pMP->Cfg.Met.wDrvID		= AR_RW(hAR);		//通信规约类型
		pMP->Cfg.Met.byPortNo	= AR_RB(hAR);		//通信端口
		AR_Read(hAR,pMP->Cfg.Met.UserID,8);			//用户名
		AR_Read(hAR,pMP->Cfg.Met.Pass,8);			//通信密码
		pMP->Cfg.Met.byCharSize	= AR_RB(hAR);		//数据位
		pMP->Cfg.Met.dwBaud		= AR_RDW(hAR);		//通信波特率
		pMP->Cfg.Met.dwFlags	= AR_RDW(hAR);		//标志（停止位、校验位）
		pMP->Cfg.Met.dwAddr		= AR_RDW(hAR);		//地址
		pMP->Cfg.Met.wAddrEx	= AR_RW(hAR);		//地址高位
		pMP->Cfg.Met.byFvNum	= AR_RB(hAR);		//费率个数
		pMP->Cfg.Met.byBits_Dec	= AR_RB(hAR);		//小数位个数
		pMP->Cfg.Met.byBits_Int	= AR_RB(hAR);		//整数位个数
		pMP->Cfg.Met.byDrvInd	= AR_RB(hAR);		//通信规约下标
		AR_Read(hAR,pMP->Cfg.Met.szMeterAssetNo,15);//电表资产号
		AR_Read(hAR,pMP->Cfg.Met.byCHLAddr,6);		//采集器地址
		pMP->Cfg.Met.byUserType	= AR_RB(hAR);		//用户大类号及用户小类号D7~D4：编码表示本电能表所属的用户大类号，数值范围0~15，依次表示16个用户大类号。
													//D3~D0：编码表示本电能表所属的用户小类号，数值范围0~15，依次表示16套1类和2类数据项的配置
		AR_Read(hAR,pMP->Cfg.Met.szShowDesc,12);	//当地电能表显示号
		pMP->Cfg.Met.byRunOrStop= AR_RB(hAR);		//停抄投抄标志							
		pMP->Cfg.Met.byMeterLevel = AR_RB(hAR);		//电能表数据分级归类参数
		if((pMP->byType == MP_METER) || (pMP->byType == MP_SAMPLE))
		{
			if(pMP->byValid && ((WORD)(pMP->Cfg.Met.wNo-1) <MAX_MP_NUM))
			{//更新序号
				pSysCfg->MetNoMP[pMP->Cfg.Met.wNo-1]	= wMPNo;
			}
		}
	}
	return TRUE;
}

static BOOL VipMPInfoRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
#if(MAX_ZBMULTIMETER_NUM)	
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
WORD i;
BOOL bAdd=TRUE;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 2)
		return FALSE;
	pSysCfg->byVipNum	= 0;
	for(i=0;i<(pDH->wNum)&&(i<MAX_ZBMULTIMETER_NUM);i++)
	{
		pSysCfg->awVipDev[i]	= AR_RW(hAR);		
		if((WORD)(pSysCfg->awVipDev[i]-MP_STARTNO) >= MAX_MP_NUM)	
			bAdd	= FALSE;
		if(bAdd && (i < 20))
			pSysCfg->byVipNum++;
	}
#endif
	return TRUE;
}

static BOOL PubMPInfoRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
WORD i;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 2)
		return FALSE;
	for(i=0;i<(pDH->wNum)&&(i<MAX_MULTIMETER_NUM);i++)
	{
		pSysCfg->awPubDev[i]	= AR_RW(hAR);		
	}
	return TRUE;
}

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{		
	case 1: return MPBaseCfgRead(hAR,hPara,hDH);		//测量点基本信息(电表参数)
	case 2: return VipMPInfoRead(hAR,hPara,hDH);		//重点用户和三相工商用户信息读
	case 3: return PubMPInfoRead(hAR,hPara,hDH);		//公变用户信息
	}
	return TRUE;
}

void InitMPs(void)
{
TSysCfg *pSysCfg=&gSysCfg;
TParaRead PR;
WORD wI;

	memset(gMP,0,sizeof(TMP)*(MAX_MP_NUM));
	memset(gMutiMetCfgEx,0,sizeof(TMutiMetCfgEx)*MAX_MULTIMETER_NUM);
	//初始化通过测量点号无效多功能表的扩展配置信息
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
		pSysCfg->awPubDev[wI]	= 0xFFFF;
	PR.ipszFileName = "MPCFGS.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
	//初始化特定规约配置
#if(MD_GB2008)
	InitGDWMPs();
#elif(MD_CSG2015)
	InitCSGMPs();
	if(gMP[0].byValid == 0)
		gMP[0].byValid	= 1;
#endif
	mpDataInit();
	//初始化表，启动规约
#if(!__WORKSHOP_DEBUG__)
	InitMeters();	
#endif
}

static BOOL MPBaseCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TMP *pMP;
WORD i,wMPNo;

#if(MT_MODULE == MT_DF6203_JZQ)//zd
	AR_WW(hAR,82);
#else
	AR_WW(hAR,80);
#endif
	for(i=0;i<MAX_MP_NUM;i++)
	{//测量点编号
		wMPNo	= (WORD)(i+MP_STARTNO); 
		pMP		= pGetMP(wMPNo);
		AR_WB(hAR,pMP->byType);	
		AR_WB(hAR,pMP->byValid);	
		AR_WW(hAR,pMP->wCT);
#if(MT_MODULE == MT_DF6203_JZQ)//zd
		AR_WW(hAR,pMP->wPT);
#endif
		AR_WW(hAR,pMP->Cfg.Met.wNo);				//序号
		AR_WW(hAR,pMP->Cfg.Met.wDrvID);				//通信规约类型
		AR_WB(hAR,pMP->Cfg.Met.byPortNo);			//通信端口
		AR_Write(hAR,pMP->Cfg.Met.UserID,8);		//用户名
		AR_Write(hAR,pMP->Cfg.Met.Pass,8);			//通信密码
		AR_WB(hAR,pMP->Cfg.Met.byCharSize);			//数据位
		AR_WDW(hAR,pMP->Cfg.Met.dwBaud);			//通信波特率
		AR_WDW(hAR,pMP->Cfg.Met.dwFlags);			//标志（停止位、校验位）
		AR_WDW(hAR,pMP->Cfg.Met.dwAddr);			//地址
		AR_WW(hAR,pMP->Cfg.Met.wAddrEx);			//地址高位
		AR_WB(hAR,pMP->Cfg.Met.byFvNum);			//费率个数
		AR_WB(hAR,pMP->Cfg.Met.byBits_Dec);			//小数位个数
		AR_WB(hAR,pMP->Cfg.Met.byBits_Int);			//整数位个数
		AR_WB(hAR,pMP->Cfg.Met.byDrvInd);			//通信规约下标
		AR_Write(hAR,pMP->Cfg.Met.szMeterAssetNo,15);//电表资产号
		AR_Write(hAR,pMP->Cfg.Met.byCHLAddr,6);		//采集器地址
		AR_WB(hAR,pMP->Cfg.Met.byUserType);			//用户大类号及用户小类号D7~D4：编码表示本电能表所属的用户大类号，数值范围0~15，依次表示16个用户大类号。
													//D3~D0：编码表示本电能表所属的用户小类号，数值范围0~15，依次表示16套1类和2类数据项的配置
		AR_Write(hAR,pMP->Cfg.Met.szShowDesc,12);	//当地电能表显示号
		AR_WB(hAR,pMP->Cfg.Met.byRunOrStop);		//停抄投抄标志							
		AR_WB(hAR,pMP->Cfg.Met.byMeterLevel);		//电能表数据分级归类参数			
	}
	return TRUE;
}

#if(MAX_ZBMULTIMETER_NUM)
static BOOL VipMPInfoWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
WORD i;

	AR_WW(hAR,2);
	for(i=0;(i<MAX_ZBMULTIMETER_NUM);i++)
	{
		AR_WW(hAR,pSysCfg->awVipDev[i]);				
	}
	return TRUE;
}
#endif

static BOOL PubMPInfoWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
WORD i;

	AR_WW(hAR,2);
	for(i=0;(i<MAX_MULTIMETER_NUM);i++)
	{
		AR_WW(hAR,pSysCfg->awPubDev[i]);		
	}
	return TRUE;
}

static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return MPBaseCfgWrite(hAR,hPara,hDH);	//测量点基本配置信息
#if(MAX_ZBMULTIMETER_NUM)
	case 2: return VipMPInfoWrite(hAR,hPara,hDH);	//重点用户信息
#endif
	case 3: return PubMPInfoWrite(hAR,hPara,hDH);	//多功能电表/交采扩展配置信息
	}
	return TRUE;
}

static BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: pDH->wNum = MAX_MP_NUM;				return TRUE;	//测量点基本配置信息
	case 2: pDH->wNum = MAX_ZBMULTIMETER_NUM;	return TRUE;	//重点用户配置信息
	case 3: pDH->wNum = MAX_MULTIMETER_NUM;		return TRUE;	//多功能表信息
	default:
		pDH->wNum = 0;
		return TRUE;
	}
}

void WriteMPCfgs(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/MPCFGS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/MPCFGS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGetMP
//	函数功能 : 获得测量点配置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : TMP
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
TMP *pGetMP(WORD wMPNo)
{
	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)  
		return NULLP;
	return &gMP[wMPNo-MP_STARTNO];
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetMPNo
//	函数功能 : 由序号得到测量点号
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年7月8日
//	返 回 值 : WORD
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
WORD GetMPNo(WORD wNo)
{
TMP *pMP;
WORD wMPNo;

	for(wMPNo=MP_STARTNO; wMPNo<MAX_MP_NUM; wMPNo++)
	{
		if(!mp_IsValid(wMPNo))
			continue;
		pMP	= pGetMP(wMPNo);
		if(pMP->Cfg.Met.wNo == wNo)
			return wMPNo;
	}
	return 0xFFFF;
}

WORD GetMPNoByAddr(DWORD dwAddr,WORD wAddrEx)
{
WORD wMPNo;
TMP *pMP;

	for(wMPNo=MP_STARTNO; wMPNo<MAX_MP_NUM; wMPNo++)
	{
		if(!mp_IsValid(wMPNo))
			continue;
		pMP	= pGetMP(wMPNo);
		if((pMP->Cfg.Met.dwAddr == dwAddr) 
			&& (pMP->Cfg.Met.wAddrEx == wAddrEx))
			return wMPNo;
	}
	return 0xFFFF;
}

TMutiMetCfgEx *pGetMetCfgEx(WORD wMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;
TMutiMetCfgEx *pCfgEx=gMutiMetCfgEx;
WORD wI;

	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if(pSysCfg->awPubDev[wI] == wMPNo)
			return &pCfgEx[wI];
	}
	return NULLP;
}

BOOL IsZbMP(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);	

	if(!mp_IsValid(wMPNo))
		return FALSE;
	if((pMP->byType == MP_METER) 
		&& (pMP->Cfg.Met.byPortNo==PORT_ZB)) 
		return TRUE;
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : InitMPParas
//	函数功能 : 初始化测量点参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月30日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void InitMPParas(void)
{
TSysCfg *pSysCfg=&gSysCfg;
WORD wI,wMPNo;
#if(CSG_PROVINCE == _CGS_GUANGXI_)
TMP *pMP;
#endif

	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		wMPNo	= (WORD)(wI+MP_STARTNO);
		if(mp_IsValid(wMPNo))
		{
#if(CSG_PROVINCE == _CGS_GUANGXI_)
			pMP=pGetMP(wMPNo);
			pMP->Cfg.Met.byRunOrStop = 0;
#endif
			sys_DelMP(wMPNo);
		}
	}
	memset(pSysCfg->MetNoMP,0,sizeof(pSysCfg->MetNoMP));
#if(MAX_ZBMULTIMETER_NUM)	
	memset(pSysCfg->awVipDev,0xFF,sizeof(pSysCfg->awVipDev));
	pSysCfg->byVipNum	= 0;
#endif
	memset(pSysCfg->awPubDev,0,sizeof(pSysCfg->awPubDev));
	memset(gMP,0,sizeof(TMP)*(MAX_MP_NUM));
	memset(gMutiMetCfgEx,0,sizeof(TMutiMetCfgEx)*MAX_MULTIMETER_NUM);
	//初始化通过测量点号无效多功能表的扩展配置信息
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
		pSysCfg->awPubDev[wI]	= 0xFFFF;
	WriteMPCfgs();
#if(MD_CSG2015)
	WriteCSGMPCfgs();
#endif	
}
