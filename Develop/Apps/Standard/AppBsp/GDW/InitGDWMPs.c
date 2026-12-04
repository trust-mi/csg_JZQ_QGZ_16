///////////////////////////////////////////////////////////////
//	文 件 名 :InitGDWMPs.c
//	文件功能 :初始化国网配变表规约
//	作    者 : jiangjy
//	创建时间 : 2015年4月6日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
extern TMutiMetCfgEx gMutiMetCfgEx[];

static BOOL BaseCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
BYTE byJ;
WORD i;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 51)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{//测量点编号
//.		pCfg->wMPNo			= AR_RW(hAR);				//测量点号
		pCfg->wAutoDay		= AR_RW(hAR);				//自动结算日
		pCfg->wI_Max		= AR_RW(hAR);				//最大电流
		pCfg->byMode_QPCal	= AR_RB(hAR);				//正向无功计算模式
		pCfg->byMode_QRCal	= AR_RB(hAR);				//反向无功计算模式

		pCfg->wPT			= AR_RW(hAR);						
//.		pCfg->wCT			= AR_RW(hAR);
		pCfg->wV_Rated		= AR_RW(hAR);				//额定电压
		pCfg->dwI_Rated_CON	= AR_RDW(hAR);				//额定电流			
		pCfg->dwW_Rated		= AR_RDW(hAR);				//额定负荷 0.1w(用户申报容量)
		pCfg->byConnectMode	= AR_RB(hAR);				//接线模式
		for(byJ=0;byJ<12;byJ++)
			pCfg->wTT[byJ]	= AR_RW(hAR);				//ABC电阻R(0.001Ω)、电抗X(0.001Ω)、电导G(0.001S)、电纳B(0.001S)
		pCfg->wPer_Factor1	= AR_RW(hAR);				//功率因素分段限值1
		pCfg->wPer_Factor2	= AR_RW(hAR);				//功率因素分段限值2
	}
	return TRUE;
}

static BOOL AlmCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 56)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{//测量点编号
		pCfg->wV_MaxHg			= AR_RW(hAR);			//合格电压上限
		pCfg->wV_MinHg			= AR_RW(hAR);			//合格电压下限
		pCfg->wV_DXOn			= AR_RW(hAR);			//断相门限
		pCfg->wV_Over			= AR_RW(hAR);			//过压门限
		pCfg->byVOver_Min		= AR_RB(hAR);			//过压越限持续时间(min)
		pCfg->wVOver_ResPer		= AR_RW(hAR);			//过压越限恢复系数(0.01%)
		pCfg->wV_Lack			= AR_RW(hAR);			//欠压门限
		pCfg->byVLack_Min		= AR_RB(hAR);			//欠压越限持续时间(min)
		pCfg->wVLack_ResPer		= AR_RW(hAR);			//欠压越限恢复系数(0.01%)
		pCfg->wI_Over			= AR_RW(hAR);			//过流门限
		pCfg->byIOver2_Min		= AR_RB(hAR);			//过流越限持续时间(min)
		pCfg->wIOver2_ResPer	= AR_RW(hAR);			//过流越限恢复系数(0.01%)
		pCfg->wI_Rated			= AR_RW(hAR);			//额定电流门限
		pCfg->byIOver_Min		= AR_RB(hAR);			//超额定电流越限持续时间(min)
		pCfg->wIOver_ResPer		= AR_RW(hAR);			//超额定电流越限恢复系数(0.01%)
		pCfg->wI_MaxPhase0		= AR_RW(hAR);			//0序电流上限
		pCfg->byI0Over_Min		= AR_RB(hAR);			//超零序电流越限持续时间(min)
		pCfg->wI0Over_ResPer	= AR_RW(hAR);			//超零序电流越限恢复系数(0.01%)
		pCfg->nPowerApparent_Max= AR_RDW(hAR);			//视在功率上上限
		pCfg->byPAppOver2_Min	= AR_RB(hAR);			//视在功率上上限越限持续时间(min)
		pCfg->wPAppOver2_ResPer	= AR_RW(hAR);			//视在功率上上限越限恢复系数(0.01%)
		pCfg->nPowerApparent_Rated = AR_RDW(hAR);		//视在功率上限
		pCfg->byPAppOver_Min	= AR_RB(hAR);			//视在功率上限越限持续时间(min)
		pCfg->wPAppOver_ResPer	= AR_RW(hAR);			//视在功率上限越限恢复系数(0.01%)
		pCfg->wPer_VUnbalOn		= AR_RW(hAR);			//三相电压不平衡限值
		pCfg->byVUnbal_Min		= AR_RB(hAR);			//电压不平衡越限持续时间(min)
		pCfg->wVUnbal_ResPer	= AR_RW(hAR);			//电压不平衡越限恢复系数(0.01%)	
		pCfg->wPer_IUnbalOn		= AR_RW(hAR);			//三相电流不平衡限值	
		pCfg->byIUnbal_Min		= AR_RB(hAR);			//电流不平衡越限持续时间(min)
		pCfg->wIUnbal_ResPer	= AR_RW(hAR);			//电流不平衡越限恢复系数(0.01%)
		pCfg->byMin_Sy			= AR_RB(hAR);			//连续失压时间限值
	}
	return TRUE;
}

static BOOL FrzCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 100)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{
		AR_Read(hAR,pCfg->FnCurvTab,50);				//曲线冻结代号
		AR_Read(hAR,pCfg->FnCurvFrz,50);				//曲线冻结密度
	}
	return TRUE;
}

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{		
	case 1: return BaseCfgRead(hAR,hPara,hDH);
	case 2: return AlmCfgRead(hAR,hPara,hDH);		
	case 3: return FrzCfgRead(hAR,hPara,hDH);		
	}
	return TRUE;
}

void InitGDWMPs(void)
{
TParaRead PR;

	PR.ipszFileName = "MPGDWCFG.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
}

static BOOL BaseCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i;
BYTE byJ;

	AR_WW(hAR,51);
	for(i=0;i<MAX_MULTIMETER_NUM;i++)
	{//测量点编号
//.		AR_WW(hAR,pCfg->wMPNo);						//测量点号
		AR_WW(hAR,pCfg->wAutoDay);					//自动结算日
		AR_WW(hAR,pCfg->wI_Max);					//最大电流
		AR_WB(hAR,pCfg->byMode_QPCal);				//正向无功计算模式
		AR_WB(hAR,pCfg->byMode_QRCal);				//反向无功计算模式

		AR_WW(hAR,pCfg->wPT);						
//.		AR_WW(hAR,pCfg->wCT);
		AR_WW(hAR,pCfg->wV_Rated);					//额定电压
		AR_WDW(hAR,pCfg->dwI_Rated_CON);				//额定电流			
		AR_WDW(hAR,pCfg->dwW_Rated);				//额定负荷 0.1w(用户申报容量)
		AR_WB(hAR,pCfg->byConnectMode);				//接线模式
		for(byJ=0;byJ<12;byJ++)
			AR_WW(hAR,pCfg->wTT[byJ]);				//ABC电阻R(0.001Ω)、电抗X(0.001Ω)、电导G(0.001S)、电纳B(0.001S)
		AR_WW(hAR,pCfg->wPer_Factor1);				//功率因素分段限值1
		AR_WW(hAR,pCfg->wPer_Factor2);				//功率因素分段限值2
	}
	return TRUE;
}

static BOOL AlmCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i;

	AR_WW(hAR,56);
	for(i=0;(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{//测量点编号
		AR_WW(hAR,pCfg->wV_MaxHg);					//合格电压上限
		AR_WW(hAR,pCfg->wV_MinHg);					//合格电压下限
		AR_WW(hAR,pCfg->wV_DXOn);					//断相门限
		AR_WW(hAR,pCfg->wV_Over);					//过压门限
		AR_WB(hAR,pCfg->byVOver_Min);				//过压越限持续时间(min)
		AR_WW(hAR,pCfg->wVOver_ResPer);				//过压越限恢复系数(0.01%)
		AR_WW(hAR,pCfg->wV_Lack);					//欠压门限
		AR_WB(hAR,pCfg->byVLack_Min);				//欠压越限持续时间(min)
		AR_WW(hAR,pCfg->wVLack_ResPer);				//欠压越限恢复系数(0.01%)
		AR_WW(hAR,pCfg->wI_Over);					//过流门限
		AR_WB(hAR,pCfg->byIOver2_Min);				//过流越限持续时间(min)
		AR_WW(hAR,pCfg->wIOver2_ResPer);			//过流越限恢复系数(0.01%)
		AR_WW(hAR,pCfg->wI_Rated);					//额定电流门限
		AR_WB(hAR,pCfg->byIOver_Min);				//超额定电流越限持续时间(min)
		AR_WW(hAR,pCfg->wIOver_ResPer);				//超额定电流越限恢复系数(0.01%)
		AR_WW(hAR,pCfg->wI_MaxPhase0);				//0序电流上限
		AR_WB(hAR,pCfg->byI0Over_Min);				//超零序电流越限持续时间(min)
		AR_WW(hAR,pCfg->wI0Over_ResPer);			//超零序电流越限恢复系数(0.01%)
		AR_WDW(hAR,pCfg->nPowerApparent_Max);		//视在功率上上限
		AR_WB(hAR,pCfg->byPAppOver2_Min);			//视在功率上上限越限持续时间(min)
		AR_WW(hAR,pCfg->wPAppOver2_ResPer);			//视在功率上上限越限恢复系数(0.01%)
		AR_WDW(hAR,pCfg->nPowerApparent_Rated);		//视在功率上限
		AR_WB(hAR,pCfg->byPAppOver_Min);			//视在功率上限越限持续时间(min)
		AR_WW(hAR,pCfg->wPAppOver_ResPer);			//视在功率上限越限恢复系数(0.01%)
		AR_WW(hAR,pCfg->wPer_VUnbalOn);				//三相电压不平衡限值
		AR_WB(hAR,pCfg->byVUnbal_Min);				//电压不平衡越限持续时间(min)
		AR_WW(hAR,pCfg->wVUnbal_ResPer);			//电压不平衡越限恢复系数(0.01%)	
		AR_WW(hAR,pCfg->wPer_IUnbalOn);				//三相电流不平衡限值	
		AR_WB(hAR,pCfg->byIUnbal_Min);				//电流不平衡越限持续时间(min)
		AR_WW(hAR,pCfg->wIUnbal_ResPer);			//电流不平衡越限恢复系数(0.01%)
		AR_WB(hAR,pCfg->byMin_Sy);					//连续失压时间限值
	}
	return TRUE;
}

static BOOL FrzCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
WORD i;
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;

	AR_WW(hAR,100);
	for(i=0;(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{
		AR_Write(hAR,pCfg->FnCurvTab,50);				//曲线冻结代号
		AR_Write(hAR,pCfg->FnCurvFrz,50);				//曲线冻结密度
	}
	return TRUE;
}

static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return BaseCfgWrite(hAR,hPara,hDH);
	case 2: return AlmCfgWrite(hAR,hPara,hDH);		
	case 3: return FrzCfgWrite(hAR,hPara,hDH);		
	}
	return TRUE;
}

BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: pDH->wNum = MAX_MULTIMETER_NUM;		return TRUE;	
	case 2: pDH->wNum = MAX_MULTIMETER_NUM;		return TRUE;	
	case 3: pDH->wNum = MAX_MULTIMETER_NUM;		return TRUE;	
	default:
		pDH->wNum = 0;
		return TRUE;
	}
}

void WriteGDWMPCfgs(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/MPGDWCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/MPGDWCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}
#endif