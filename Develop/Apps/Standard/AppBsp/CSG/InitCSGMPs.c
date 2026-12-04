///////////////////////////////////////////////////////////////
//	文 件 名 :InitCSGMPs.c
//	文件功能 :南网测量点专用参数
//	作    者 : jiangjy
//	创建时间 : 2015年4月6日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern TMutiMetCfgEx gMutiMetCfgEx[];

static BOOL BaseCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i;

	if(pDH->byVersion < 1)
		return FALSE;
#if(MT_MODULE != MT_DF6203_JZQ)//zd
	if(pDH->wLen < 27)
#else
	if(pDH->wLen < 25)
#endif
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{//测量点编号
		pCfg->wAutoDay		= AR_RW(hAR);				//自动结算日
		pCfg->wI_Max		= AR_RW(hAR);				//最大电流
		pCfg->byMode_QPCal	= AR_RB(hAR);				//正向无功计算模式
		pCfg->byMode_QRCal	= AR_RB(hAR);				//反向无功计算模式
#if(MT_MODULE != MT_DF6203_JZQ)//zd
		pCfg->wPT			= AR_RW(hAR);
#endif
		//.pCfg->wCT			= AR_RW(hAR);
		pCfg->wV_Rated		= AR_RW(hAR);				//额定电压
		pCfg->dwI_Rated_CON	= AR_RDW(hAR);				//额定电流			
		pCfg->dwW_Rated		= AR_RDW(hAR);				//额定负荷 0.1w(用户申报容量)
		pCfg->byConnectMode	= AR_RB(hAR);				//接线模式
		pCfg->nPower_Transformer = AR_RDW(hAR);			//变压器容量 0.1w
		pCfg->nPower_UserReq = AR_RDW(hAR);				//用户申报容量
	}
	return TRUE;
}

static BOOL AlmCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i,j;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 75)
		return FALSE;
	for(i=0;(i<pDH->wNum)&&(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{//测量点编号
		pCfg->wPer_IUnbalOn		= AR_RW(hAR);			//三相电流不平衡限值
		pCfg->wPer_IUnbalOff	= AR_RW(hAR);			//三相电流不平衡恢复限值
		pCfg->wV_MaxHg			= AR_RW(hAR);			//合格电压上限
		pCfg->wV_MinHg			= AR_RW(hAR);			//合格电压下限
		pCfg->wPer_IExLoad		= AR_RW(hAR);			//电流过负荷比例
		pCfg->wPer_PowerExLoad	= AR_RW(hAR);			//判断负荷过载相对额定值的比例
		pCfg->wPer_PowerExLoadOff= AR_RW(hAR);			//负荷过载恢复
		pCfg->wPer_I0AlmOn		= AR_RW(hAR);			//0序电流报警	
		pCfg->wPer_I0AlmOff		= AR_RW(hAR);			//0序电流报警恢复	
		pCfg->wPer_IExLoadOff	= AR_RW(hAR);			//电流过负荷恢复系数
		pCfg->wPer_VUnbalOn		= AR_RW(hAR);			//三相电压不平衡限值
		pCfg->wPer_VUnbalOff	= AR_RW(hAR);			//三相电压不平衡恢复值
		pCfg->wPer_VStart		= AR_RW(hAR);			//启动电压
		pCfg->wPer_VResume		= AR_RW(hAR);			//恢复电压
		pCfg->wPer_Istart		= AR_RW(hAR);			//启动电流
		pCfg->wPer_IResume		= AR_RW(hAR);			//启动电压
		pCfg->wPer_Vdistort		= AR_RW(hAR);			//电压畸变阀值
		pCfg->wPer_Idistort		= AR_RW(hAR);			//电流畸变阀值
		pCfg->wPer_VdistortOff	= AR_RW(hAR);			//电压畸变恢复阀值
		pCfg->wPer_IdistortOff	= AR_RW(hAR);			//电流畸变恢复阀值
		for(j=0;j<9;j++)
			pCfg->wPer_Factor[j]= AR_RW(hAR);			//功率因素分段限值1
		pCfg->byHarmonicNum		= AR_RB(hAR);			//监测谐波次数
		pCfg->wPer_VdeviaionUp	= AR_RW(hAR);			//电压偏差上限
		pCfg->wPer_VdeviaionDwn	= AR_RW(hAR);			//电压偏差下限
		pCfg->wPer_FdeviaionUp	= AR_RW(hAR);			//频率偏差上限
		pCfg->wPer_FdeviaionDwn	= AR_RW(hAR);			//频率偏差下限
		pCfg->wFlick_long		= AR_RW(hAR);			//电压长闪变
		pCfg->wFlick_short		= AR_RW(hAR);			//电压短闪变
		pCfg->wPer_QStart		= AR_RW(hAR);			//无功告警发生阀值
		pCfg->wPer_QResume		= AR_RW(hAR);			//无功告警恢复阀值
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
	}
	return TRUE;
}

void InitCSGMPs(void)
{
TParaRead PR;

	PR.ipszFileName = "MPCSGCFG.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
}

static BOOL BaseCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i;

#if(MT_MODULE != MT_DF6203_JZQ)//zd
	AR_WW(hAR,27);
#else
	AR_WW(hAR,25);
#endif
	for(i=0;i<MAX_MULTIMETER_NUM;i++,pCfg++)
	{//测量点编号
		AR_WW(hAR,pCfg->wAutoDay);					//自动结算日
		AR_WW(hAR,pCfg->wI_Max);					//最大电流
		AR_WB(hAR,pCfg->byMode_QPCal);				//正向无功计算模式
		AR_WB(hAR,pCfg->byMode_QRCal);				//反向无功计算模式
#if(MT_MODULE != MT_DF6203_JZQ)//zd
		AR_WW(hAR,pCfg->wPT);
#endif
		//.AR_WW(hAR,pCfg->wCT);
		AR_WW(hAR,pCfg->wV_Rated);					//额定电压
		AR_WDW(hAR,pCfg->dwI_Rated_CON);			//额定电流			
		AR_WDW(hAR,pCfg->dwW_Rated);				//额定负荷 0.1w(用户申报容量)
		AR_WB(hAR,pCfg->byConnectMode);				//接线模式
		AR_WDW(hAR,pCfg->nPower_Transformer);
		AR_WDW(hAR,pCfg->nPower_UserReq);			//用户申报容量
	}
	return TRUE;
}

static BOOL AlmCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TMutiMetCfgEx *pCfg=gMutiMetCfgEx;
WORD i,j;

	AR_WW(hAR,75);
	for(i=0;(i<MAX_MULTIMETER_NUM);i++,pCfg++)
	{//测量点编号
		AR_WW(hAR,pCfg->wPer_IUnbalOn);				//三相电流不平衡限值
		AR_WW(hAR,pCfg->wPer_IUnbalOff);			//三相电流不平衡恢复限值
		AR_WW(hAR,pCfg->wV_MaxHg);					//合格电压上限
		AR_WW(hAR,pCfg->wV_MinHg);					//合格电压下限
		AR_WW(hAR,pCfg->wPer_IExLoad);				//电流过负荷比例
		AR_WW(hAR,pCfg->wPer_PowerExLoad);			//判断负荷过载相对额定值的比例
		AR_WW(hAR,pCfg->wPer_PowerExLoadOff);		//负荷过载恢复
		AR_WW(hAR,pCfg->wPer_I0AlmOn);				//0序电流报警	
		AR_WW(hAR,pCfg->wPer_I0AlmOff);				//0序电流报警恢复	
		AR_WW(hAR,pCfg->wPer_IExLoadOff);			//电流过负荷恢复系数
		AR_WW(hAR,pCfg->wPer_VUnbalOn);				//三相电压不平衡限值
		AR_WW(hAR,pCfg->wPer_VUnbalOff);			//三相电压不平衡恢复值
		AR_WW(hAR,pCfg->wPer_VStart);				//启动电压
		AR_WW(hAR,pCfg->wPer_VResume);				//恢复电压
		AR_WW(hAR,pCfg->wPer_Istart);				//启动电流
		AR_WW(hAR,pCfg->wPer_IResume);				//恢复电流
		AR_WW(hAR,pCfg->wPer_Vdistort);				//电压畸变阀值
		AR_WW(hAR,pCfg->wPer_Idistort);				//电流畸变阀值
		AR_WW(hAR,pCfg->wPer_VdistortOff);			//电压畸变恢复阀值
		AR_WW(hAR,pCfg->wPer_IdistortOff);			//电流畸变恢复阀值
		for(j=0;j<9;j++)
		{
			AR_WW(hAR,pCfg->wPer_Factor[j]);		//功率因素分段限值
		}
		AR_WB(hAR,pCfg->byHarmonicNum);				//监测谐波次数
		AR_WW(hAR,pCfg->wPer_VdeviaionUp);			//电压偏差上限
		AR_WW(hAR,pCfg->wPer_VdeviaionDwn);			//电压偏差下限
		AR_WW(hAR,pCfg->wPer_FdeviaionUp);			//频率偏差上限
		AR_WW(hAR,pCfg->wPer_FdeviaionDwn);			//频率偏差下限
		AR_WW(hAR,pCfg->wFlick_long);				//电压长闪变
		AR_WW(hAR,pCfg->wFlick_short);				//电压短闪变
		AR_WW(hAR,pCfg->wPer_QStart);				//无功告警发生阀值
		AR_WW(hAR,pCfg->wPer_QResume);				//无功告警恢复阀值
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
	}
	return TRUE;
}

static BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: pDH->wNum = MAX_MULTIMETER_NUM;	return TRUE;	
	case 2: pDH->wNum = MAX_MULTIMETER_NUM;	return TRUE;	
	default:
		pDH->wNum = 0;
		return TRUE;
	}
}

void WriteCSGMPCfgs(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/MPCSGCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/MPCSGCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}
#endif