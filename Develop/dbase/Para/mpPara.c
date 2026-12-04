///////////////////////////////////////////////////////////////
//	文 件 名 :mpPara.c
//	文件功能 :基本测量点参数配置
//	作    者 : jiangjy
//	创建时间 : 2015年4月3日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

BOOL mp_IsValid(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
#if(CSG_PROVINCE == _CGS_GUANGXI_)
	if(wMPNo == 0)
		return (pMP->byValid != 0);
	else
		return (pMP->byValid != 0)&&(pMP->Cfg.Met.byRunOrStop == 1);
#else
	return (pMP->byValid != 0);
#endif
}
///////////////////////////////////////////////////////////////
//	函 数 名 : mp_MeterSeq2MPNo
//	函数功能 : 根据电表序号得到测量点号
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPSeq,
//				WORD *pwMPNo
///////////////////////////////////////////////////////////////
BOOL mp_MeterSeq2MPNo(WORD wMPSeq,WORD *pwMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((WORD)(wMPSeq-1) >= MAX_MP_NUM)
		return FALSE;
	*pwMPNo	= pSysCfg->MetNoMP[wMPSeq-1];
	return ((WORD)(*pwMPNo-MP_STARTNO) < MAX_MP_NUM);
}

static BOOL AddMPCfgEx(WORD wMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;
WORD wI;

	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if(pSysCfg->awPubDev[wI] == wMPNo)		
			return TRUE;
	}
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if((WORD)(pSysCfg->awPubDev[wI]-MP_STARTNO) >= MAX_MP_NUM)
		{
			pSysCfg->awPubDev[wI] = wMPNo;
			return TRUE;
		}
	}
	return FALSE;
}

void DelMPCfgEx(WORD wMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;
WORD wI;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return;
	for(wI=0;wI<MAX_MULTIMETER_NUM;wI++)
	{
		if(pSysCfg->awPubDev[wI] == wMPNo)	
			pSysCfg->awPubDev[wI] = 0xFFFF;
	}
}

BOOL IsPubMP(WORD wMPNo,TMetCfg *pCfg)
{
#if(MD_GB2008)
#elif(MD_CSG2015)
	return IsCSGPubMP(wMPNo,pCfg);
#endif
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsMutiMeter
//	函数功能 : 是否是多功能表(数据采集量会多点)
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月21日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
BOOL IsMutiMeter(WORD wMPNo)
{
#if(MD_CSG2015)
	return IsCSGMutiMeter(wMPNo);
#elif(MD_GB2008)
#endif
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_AddMP
//	函数功能 : 配置测量点
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				BYTE byType,
//				TMetCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_AddMP(WORD wMPNo,BYTE byType,TMetCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
TMP *pMP;
WORD wI;
WORD wNo;

	//1、参数有效性检查
	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	if((byType == MP_SAMPLE) || (byType == MP_METER)
#if(MD_LPK101)
		||(byType == MP_FPOINTER)
#endif
		)
	{//电表序号发生变化
		if((WORD)(pCfg->wNo-1) >= MAX_MP_NUM)
		{//序号异常则认为错误
			return FALSE;
		}	
	}
	//2、测量点加入
	pMP	= pGetMP(wMPNo);
	if(pMP->byValid)
	{
		sys_DelMP(wMPNo);
	}
	if((byType == MP_METER)||(byType == MP_SAMPLE)
#if(MD_LPK101)
		||(byType == MP_FPOINTER)
#endif
		)
	{//序号占用
		if((WORD)(pSysCfg->MetNoMP[pCfg->wNo-1]-MP_STARTNO) < MAX_MP_NUM)
		{
			sys_DelMP(pSysCfg->MetNoMP[pCfg->wNo-1]);
		}
		if(IsPubMP(wMPNo,pCfg))
			AddMPCfgEx(wMPNo);

		memcpy(&pMP->Cfg.Met,pCfg,sizeof(TMetCfg));
#if(MAX_ZBMULTIMETER_NUM)	
		if(IsMutiMeter(wMPNo))
		{
			wNo = 0xFFFF;
			for(wI=20;wI<MAX_ZBMULTIMETER_NUM;wI++)
			{
				if (pSysCfg->awVipDev[wI] == 0xFFFF)
				{
					if (wNo == 0xFFFF)
						wNo = wI;
				}
				else if (pSysCfg->awVipDev[wI] == wMPNo)
					break;
			}

			if (wNo < MAX_ZBMULTIMETER_NUM)
				pSysCfg->awVipDev[wNo] = wMPNo;			
		}
#endif
	}
	else
	{
		AddMPCfgEx(wMPNo);
	}
	pMP->byValid	= 1;			
	pMP->byType		= byType;	
	if(IsMeter(wMPNo,NULLP,NULLP))
	{
	#if(CSG_PROVINCE == _CGS_GUANGXI_)	
		if(pMP->Cfg.Met.byRunOrStop == 1)
	#endif
		DB_AddMeter(wMPNo);
	}		
	FreshPara(FLAG_MP);
	return TRUE;
}

BOOL sys_DelMP(WORD wMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;
TMP	*pMP;
WORD wI;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	pMP	= pGetMP(wMPNo);
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		if(pSysCfg->MetNoMP[wI] == wMPNo)
		{
			pSysCfg->MetNoMP[wI] = 0xFFFF;
			break;
		}	
	}
	//从运行任务中删除		
	if(pMP->byType == MP_METER)
		DB_DelMeter(wMPNo);
	DelMPCfgEx(wMPNo);
	pMP->byValid	= 0;
	mpInitData(wMPNo,3);
	FreshPara(FLAG_MP);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_MeterStrCfgWrite
//	函数功能 : 电度表字符串相关的配置写
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo
//				DWORD dwNo,0-通信密码,1-用户名，2-资产号 ,3-电能表显示号
//				char *pszstr
///////////////////////////////////////////////////////////////
BOOL mp_MeterStrCfgWrite(WORD wMPNo,DWORD dwNo,char *pszstr)
{
TMP *pMP=pGetMP(wMPNo);	

	if(NULLP == pMP)
		return FALSE;
	if(dwNo == 0)
	{
		memcpy(pMP->Cfg.Met.Pass,pszstr,8);
	}
	else if(dwNo == 1)
	{
		memcpy(pMP->Cfg.Met.UserID,pszstr,8);
	}
	else if(dwNo == 2)
	{
		memcpy(pMP->Cfg.Met.szMeterAssetNo,pszstr,15);
	}
	else if(dwNo == 3)
	{
		memcpy(pMP->Cfg.Met.szShowDesc,pszstr,12);
	}
	FreshPara(FLAG_MP);
	return TRUE;
}

BOOL mp_MeterStrCfgRead(WORD wMPNo,DWORD dwNo,char *pszstr)
{
TMP *pMP=pGetMP(wMPNo);	

	if(NULLP == pMP)
		return FALSE;
	if(dwNo == 0)
	{
		memcpy(pszstr,pMP->Cfg.Met.Pass,8);
	}
	else if(dwNo == 1)
	{
		memcpy(pszstr,pMP->Cfg.Met.UserID,8);
	}
	else if(dwNo == 2)
	{
		memcpy(pszstr,pMP->Cfg.Met.szMeterAssetNo,15);
	}
	else if(dwNo == 3)
	{
		memcpy(pszstr,pMP->Cfg.Met.szShowDesc,12);
	}
	return TRUE;
}

/**************************************************************
 *	函 数 名 : mp_BaseCfgWrite
 *	函数功能 : 测量点基本配置参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月13日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wMPNo,
//				WORD wFlag,
//				BIT0--额定电压(0.01V),BIT1--额定电流(0.001A)
//				BIT2--电源接线模式（0x33--三相三线，0x34--三相四线，0--备用， 0xN1-单相,N: 代表接线方式：0-不确定、1-A、2-B、3-C）
//				BIT3--额定负荷(0.1w)
//				BIT4--PT,BIT5-CT
//				BIT6--用户申报容量,BIT7-变压器容量
//				DWORD *pPara
**************************************************************/
BOOL mp_BaseCfgWrite(WORD wMPNo,WORD wFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
TMP *pMP=pGetMP(wMPNo);
BYTE byI=0;
#if(MD_CSG2015)
BYTE byPTCTC=0;
WORD wOldPT,wOldCT;
#endif

	if(((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
#if(MT_MODULE!=MT_DF6203_JZQ)
		||(NULLP == pCfgEx)
#endif
		)
		return FALSE;
#if(MT_MODULE == MT_DF6203_JZQ)
	if(wFlag & (BIT4|BIT5))
	{
		wOldPT	= pMP->wPT;
		wOldCT	= pMP->wCT;		
	}
	else if(NULLP == pCfgEx)
		return FALSE;
#else
	if(NULLP != pCfgEx)	
	{
		wOldPT	= pCfgEx->wPT;
		wOldCT	= pMP->wCT;
	}
#endif
	if(wFlag & BIT0)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->wV_Rated	= (WORD)pPara[byI++];
		else
			byI++;
	}
	if(wFlag & BIT1)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->dwI_Rated_CON	= pPara[byI++];
		else
			byI++;
	}
	if(wFlag & BIT2)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->byConnectMode	= (BYTE)pPara[byI++];
		else
			byI++;
	}
	if(wFlag & BIT3)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->dwW_Rated	= pPara[byI++];		
		else
			byI++;
	}
#if(MT_MODULE == MT_DF6203_JZQ)
	if(wFlag & BIT4)
		pMP->wPT			= (WORD)pPara[byI++];		
	if(wFlag & BIT5)
		pMP->wCT			= (WORD)pPara[byI++];
#else
	if(wFlag & BIT4)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->wPT			= (WORD)pPara[byI++];		
		else
			byI++;
	}
	if(wFlag & BIT5)
	{
		pMP->wCT			= (WORD)pPara[byI++];		
	}
#endif
	if(wFlag & BIT6)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->nPower_UserReq	= pPara[byI++];		
		else
			byI++;
	}
	if(wFlag & BIT7)
	{
		if(NULLP != pCfgEx)		
			pCfgEx->nPower_Transformer	= pPara[byI++];		
		else
			byI++;
	}
	if(byI == 0)
		return FALSE;
	if(wFlag & BIT5)
		FreshPara(FLAG_MP);	
	else
	{
#if(MD_CSG2015)
		FreshPara(FLAG_MP_CSG);	
#elif(MD_GB2008)
		FreshPara(FLAG_MP_GDW);	
#endif
	}
#if(MD_CSG2015)
	#if(MT_MODULE == MT_DF6203_JZQ)
	if((wFlag & (BIT4 | BIT5)))	
	{
		if(((wOldPT	!= pMP->wPT)||(wOldCT != pMP->wCT))
			&&(CSGAlmIsCheck(0x38)))
		{
			WORD Data[4];
			Data[0]	= wOldPT;
			Data[1]	= wOldCT;
			Data[2]	= pMP->wPT;
			Data[3]	= pMP->wCT;
			mpCSGWriteAlmARD5(wMPNo,0x38,Data);
		}
	}
	#else
	if((NULLP != pCfgEx)&&(wFlag & (BIT4 | BIT5)))	
	{
		if(((wOldPT	!= pCfgEx->wPT)||(wOldCT != pMP->wCT))
			&&(CSGAlmIsCheck(0x38)))
		{
			WORD Data[4];
			Data[0]	= wOldPT;
			Data[1]	= wOldCT;
			Data[2]	= pCfgEx->wPT;
			Data[3]	= pMP->wCT;
			mpCSGWriteAlmARD5(wMPNo,0x38,Data);
		}
	}
	#endif
#endif
	return TRUE;
}

BOOL mp_BaseCfgRead(WORD wMPNo,WORD wFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
TMP *pMP=pGetMP(wMPNo);
BYTE byI=0;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;

	if(wFlag & BIT0)
	{
		if(NULLP != pCfgEx)
			pPara[byI++]	= pCfgEx->wV_Rated;
		else
			pPara[byI++]	= 0;
	}
	if(wFlag & BIT1)
	{
		if(NULLP != pCfgEx)
			pPara[byI++]	= pCfgEx->dwI_Rated_CON;
		else
			pPara[byI++]	= 0;
	}
	if(wFlag & BIT2)
	{
		if(NULLP != pCfgEx)
			pPara[byI++]	= pCfgEx->byConnectMode;
		else
			pPara[byI++]	= 0;
	}
	if(wFlag & BIT3)
	{
		if(NULLP != pCfgEx)
			pPara[byI++]	= pCfgEx->dwW_Rated;		
		else
			pPara[byI++]	= 0;
	}
	if(wFlag & BIT4)
	{
#if(MT_MODULE!=MT_DF6203_JZQ)
		if(NULLP != pCfgEx)
			pPara[byI++]	= pCfgEx->wPT;		
		else
			pPara[byI++]	= 0;
#else
		pPara[byI++]	= pMP->wPT;	
#endif
	}
	if(wFlag & BIT5)
	{
		pPara[byI++]	= pMP->wCT;		
	}
	if(wFlag & BIT6)
	{
		if(NULLP != pCfgEx)		
			pPara[byI++]	= pCfgEx->nPower_UserReq;		
		else
			pPara[byI++]	= 0;	
	}
	if(wFlag & BIT7)
	{
		if(NULLP != pCfgEx)		
			pPara[byI++]	= pCfgEx->nPower_Transformer;		
		else
			pPara[byI++]	= 0;	
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetMPNum
//	函数功能 : 0-所有测量点，1、普通用户表 ,2、多功能表,3、重点用户表总数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月27日
//	返 回 值 : WORD
//	参数说明 : BYTE byType
///////////////////////////////////////////////////////////////
WORD GetMPNum(BYTE byType)	
{//系统中有效测量点个数
WORD wI,wMPNum=0,wMPNo;
TSysCfg *pSysCfg=&gSysCfg;

	if(byType == 3)
	{//重点用户表个数
		return pSysCfg->byVipNum;
	}
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
#if(MT_MODULE == MT_DF6203_JZQ)
		wMPNo	= (WORD)(wI+MP_STARTNO+1);
#else
		wMPNo	= (WORD)(wI+MP_STARTNO);
#endif
		if(mp_IsValid(wMPNo))
		{
			if(byType == 0)
				wMPNum++;
			else if(byType == 1)
			{//单相表
				if(!IsMutiMeter(wMPNo))
					wMPNum++;
			}
			else if(byType == 2)
			{//多功能表
				if(IsMutiMeter(wMPNo))
					wMPNum++;
			}
		}		
	}
	return wMPNum;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetMinFrzInterval
//	函数功能 : 获取公变考核测量点最小冻结密度
//	处理过程 : 
//	备    注 : 冻结密度以交采和总表测量点中设置的最小值执行
//	作    者 : 赵红军
//	时    间 : 2014年8月14日
//	返 回 值 : BYTE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BYTE GetMinFrzInterval(void)
{
#if(MD_GB2008)
WORD wMPNo,wNo;
BYTE byMin=15;
TMP *pMP;
BYTE byIntval;

	for(wNo=0; wNo<MAX_MP_NUM; wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(pMP->Cfg.Met.byPortNo == PORT_ZB)
			continue;
		byIntval = mp_GDWGetFrzInterval(wMPNo);
		if(byIntval < byMin)
			byMin = byIntval;
	}	
	return byMin;
#else
	return 15;
#endif
}
BYTE mp_PhaseRead(WORD wMPNo)
{
TMP *pMP = NULL;
	pMP = pGetMP(wMPNo);
	return (pMP?pMP->Cfg.Met.tMeterWork.byPhase:0);

}