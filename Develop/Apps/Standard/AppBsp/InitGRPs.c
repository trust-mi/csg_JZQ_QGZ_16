#if(0) 
///////////////////////////////////////////////////////////////
//	文 件 名 :InitGRPs.c
//	文件功能 :初始化总加组配置
//	作    者 : jjy
//	创建时间 : 2007年11月5日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
/*	历史记录 :
zd 2015年8月29日 增加剩余电量和告警电量的存储 
*//////////////////////////////////////////////////////////////
#endif
#include "Flats.h"

TGrp gGrp[MAX_GRP_NUM];

static BOOL GrpCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
TGrp *pGrp;
BYTE i,byGrpNo,byJ;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 52)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_GRP_NUM);i++)
	{
		byGrpNo	= (BYTE)(i+1);
		pGrp	= pGetGrp(byGrpNo);
		pGrp->byValid		= AR_RB(hAR);	
		pGrp->Cfg.byNo		= byGrpNo;
		pGrp->byMin_Slide	= AR_RB(hAR);		//功率计算滑差时间
		pGrp->Cfg.byMPNum	= AR_RB(hAR);		//总加测量点个数 
		pGrp->Cfg.byCSGAddFlag =AR_RB(hAR);
		if(pGrp->Cfg.byMPNum > 16)
			pGrp->Cfg.byMPNum	= 16;
		for(byJ=0;byJ<16;byJ++)
		{
			if(byJ < sizeof(pGrp->Cfg.MP)/sizeof(WORD))
			{
				pGrp->Cfg.MP[byJ]		= AR_RW(hAR);
				pGrp->Cfg.AddFlag[byJ]	= AR_RB(hAR);	
			}	
			else
				AR_Skip(hAR,3);
		}
	}
	if(pSysCfg->byGRPNum < i)
		pSysCfg->byGRPNum = i;	
	return TRUE;
}

#if(MAX_YK_NUM)	
#if(MD_CSG2015)
static BOOL CSGGrpCtrlCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TGrp *pGrp;
BYTE i,byGrpNo;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 50)//42
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_GRP_NUM);i++)
	{
		byGrpNo	= (BYTE)(i+1);
		pGrp	= pGetGrp(byGrpNo);
		pGrp->byFlag_PK		= AR_RB(hAR);
		pGrp->byFlag_EK		= AR_RB(hAR);
		pGrp->byFlag_PKSw	= AR_RB(hAR);
		pGrp->byFlag_MEKSw	= AR_RB(hAR);
		pGrp->byFlag_BEKSw	= AR_RB(hAR);
		pGrp->byCoft_PDPK	= AR_RB(hAR);
		pGrp->nPower_PDPKFix= AR_RDW(hAR);
		pGrp->dwPDOnTime	= AR_RDW(hAR);
		pGrp->nDD_MonFix	= AR_RDW(hAR);		//月电度定值
		pGrp->nDD_SWSkp		= AR_RDW(hAR);		//轮次电量
		pGrp->dwBEKSheetNo	= AR_RDW(hAR);		//购电单号
		pGrp->byBEKFlag		= AR_RB(hAR);		//购电标志
		pGrp->nDD_BEK		= AR_RDW(hAR);		//购电量
		pGrp->nPower_FRFix	= AR_RDW(hAR);		//厂休控定值
		pGrp->wMins_FRStart	= AR_RW(hAR);		//厂休控限电起始日期
		pGrp->wMins_XD		= AR_RW(hAR);		//限电时间
		pGrp->byFlag_FRXD	= AR_RB(hAR);		//厂休限电标志
 		pGrp->wMins_PD	= AR_RW(hAR);
		pGrp->nLEFT_BEK		= AR_RDW(hAR);		//剩余电量
		pGrp->nDD_BEKAlarm	= AR_RDW(hAR);		//告警电量
	}
	return TRUE;
}
#endif
#endif

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	if(pDH->byType == 1)
		return GrpCfgRead(hAR,hPara,hDH);
#if(MAX_YK_NUM)	
#if(MD_CSG2015)
	if(pDH->byType == 2)
		return CSGGrpCtrlCfgRead(hAR,hPara,hDH);	
#endif
#endif
	return TRUE;
}

void InitGRPs(void)
{
TParaRead PR;

	memset(gGrp,0,sizeof(TGrp)*MAX_GRP_NUM);
	//初始化总加组配置参数
	PR.ipszFileName = "GRPCFGS.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
	grpInitData();
}

static BOOL GrpCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
BYTE i,byJ,byGrpNo;
TGrp *pGrp;
BYTE Res[20]={0};

	AR_WW(hAR,52);
	for(i=0;i<MAX_GRP_NUM;i++)
	{
		byGrpNo	= (BYTE)(i+1);
		pGrp	= pGetGrp(byGrpNo);
		AR_WB(hAR,pGrp->byValid);			
		AR_WB(hAR,pGrp->byMin_Slide);			//功率计算滑差时间
		AR_WB(hAR,pGrp->Cfg.byMPNum);			//总加测量点个数
		AR_WB(hAR,pGrp->Cfg.byCSGAddFlag);		//总加测量点累加标识
		for(byJ=0;byJ<16;byJ++)
		{
			if(byJ < sizeof(pGrp->Cfg.MP)/sizeof(WORD))
			{
				AR_WW(hAR,pGrp->Cfg.MP[byJ]);
				AR_WB(hAR,pGrp->Cfg.AddFlag[byJ]);	
			}	
			else
				AR_Write(hAR,Res,3);
		}		
	}
	return TRUE;
}

#if(MAX_YK_NUM)
#if(MD_CSG2015)
static BOOL CSGGrpCtrlCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
BYTE i,byGrpNo;
TGrp *pGrp;

	AR_WW(hAR,50);//42
	for(i=0;i<MAX_GRP_NUM;i++)
	{
		byGrpNo	= (BYTE)(i+1);
		pGrp	= pGetGrp(byGrpNo);
		AR_WB(hAR,pGrp->byFlag_PK);
		AR_WB(hAR,pGrp->byFlag_EK);
		AR_WB(hAR,pGrp->byFlag_PKSw);
		AR_WB(hAR,pGrp->byFlag_MEKSw);
		AR_WB(hAR,pGrp->byFlag_BEKSw);
		AR_WB(hAR,pGrp->byCoft_PDPK);
		AR_WDW(hAR,pGrp->nPower_PDPKFix);
		AR_WDW(hAR,pGrp->dwPDOnTime);
		AR_WDW(hAR,pGrp->nDD_MonFix);		//月电度定值
		AR_WDW(hAR,pGrp->nDD_SWSkp);		//轮次电量
		AR_WDW(hAR,pGrp->dwBEKSheetNo);		//购电单号
		AR_WB(hAR,pGrp->byBEKFlag);			//购电标志
		AR_WDW(hAR,pGrp->nDD_BEK);		//购电量
		AR_WDW(hAR,pGrp->nPower_FRFix);		//厂休控定值
		AR_WW(hAR,pGrp->wMins_FRStart);		//厂休控限电起始日期
		AR_WW(hAR,pGrp->wMins_XD);		//限电时间
		AR_WB(hAR,pGrp->byFlag_FRXD);		//厂休限电标志
		AR_WW(hAR,pGrp->wMins_PD);
		AR_WDW(hAR,pGrp->nLEFT_BEK);		//剩余电量
		AR_WDW(hAR,pGrp->nDD_BEKAlarm);		//告警电量
	}
	return TRUE;
}
#endif
#endif

static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	if(pDH->byType == 1)
		return GrpCfgWrite(hAR,hPara,hDH);			//总加组配置信息
#if(MAX_YK_NUM)
#if(MD_CSG2015)
	if(pDH->byType == 2)
		return CSGGrpCtrlCfgWrite(hAR,hPara,hDH);	//总加组配置信息
#endif
#endif
	return TRUE;
}

static BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	if(pDH->byType == 1)
		pDH->wNum	= MAX_GRP_NUM;
#if(MD_CSG2015)
	else if(pDH->byType == 2)
		pDH->wNum	= MAX_GRP_NUM;	
#elif(MD_GB2008)
	else if(pDH->byType == 3)
		pDH->wNum	= MAX_GRP_NUM;	
#endif
	else
		pDH->wNum = 0;
	return TRUE;
}

void WriteGRPCfgs(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/GRPCFGS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);

	PW.ipszFileName = "/PARABAK/GRPCFGS.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGetGrp
//	函数功能 : 获得总加组配置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : TGrp
//	参数说明 : BYTE byGRPNo
///////////////////////////////////////////////////////////////
TGrp *pGetGrp(BYTE byGRPNo)
{
	if ((BYTE)(byGRPNo-1)>=MAX_GRP_NUM)
	{
		return NULLP;
	}
	return &gGrp[byGRPNo-1];
}

void InitGrpParas(void)
{//初始化测量点参数
	memset(gGrp,0,sizeof(TGrp)*MAX_GRP_NUM);
	WriteGRPCfgs();	
}