#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :mpCSGPara.c
//	文件功能 :南网测量点参数设置
//	作    者 : jiangjy
//	创建时间 : 2015年4月2日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
zd  2015年9月30日 修改测量点有效无效设置
YBJ 2015-10-08 增加101规约
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern void FINDICATORAddrSet(void);
extern void DelMPCfgEx(WORD wMPNo);

BOOL IsCSGPubMP(WORD wMPNo,TMetCfg *pCfg)
{
#if(MT_MODULE == MT_DF6203_JZQ)
	if(wMPNo <= MAX_MULTIMETER_NUM)
		return TRUE;
	if((pCfg->byUserType&0xF0) == 0x40)
		return FALSE;
	else if(pCfg->byPortNo != PORT_ZB)
	{//485口
		return TRUE;
	}
	return FALSE;
#else//负控和配变全部为公变用户
	return TRUE;
#endif
}

BOOL IsCSGMutiMeter(WORD wMPNo)
{//是否是三相表
TMP *pMP=pGetMP(wMPNo);

	return ((pMP->Cfg.Met.byUserType & 0xF0) == 0x30);
}

static WORD CSGGy2SysGy(WORD wGyNo)
{
	switch(wGyNo)
	{	
	case 2:	//广东97电表
	case 0:	return 10;		//97规约
	case 4: return 11;		//威胜规约
	default:
	case 3:	//广东07电表
	case 1:	return 28;
	}
	return 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_CSGCfgMPPara
//	函数功能 : 配置测量点参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月2日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				DWORD dwFlag,
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL mp_CSGCfgMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara)
{
BYTE byI=0,byDel=TRUE,byAdd=TRUE;
TMP *pMP=pGetMP(wMPNo);
TMetCfg MPCfg={0};
BYTE byType=MP_METER;
TSysCfg *pSysCfg=&gSysCfg;
WORD wI;
WORD wOldMPNo;
WORD wJ;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	memcpy(&MPCfg,&pMP->Cfg.Met,sizeof(TMetCfg));
	if(dwFlag & BIT0)
	{
		if(pPara[byI] == 0)
		{
			byAdd	= FALSE;
			MPCfg.byRunOrStop	= 0;
		}
		else
			MPCfg.byRunOrStop	= 1;
		byI++;
	}
	if(dwFlag & BIT1)
	{
		if(pPara[byI] == 2)
			byType	= MP_ANALOG;
		else if(pPara[byI] == 3)
			byType	= MP_PULSE;
		else if(pPara[byI] == 4)
			byType	= MP_CALCUL;
		else if(pPara[byI] == 5)
			byType	= MP_SAMPLE;
#if(MD_LPK101 == YES)
		else if(pPara[byI] == 0x1F)
		{	
			byType  = MP_FPOINTER;
			FINDICATORAddrSet();		//故障指示器
		}
#endif
		byI++;
	}
	if(dwFlag & BIT2)
	{
		MPCfg.dwAddr	= pPara[byI++];
	}
	if(dwFlag & BIT3)
	{
		MPCfg.wAddrEx	= (WORD)pPara[byI++];
	}
	if(dwFlag & BIT4)
	{
		MPCfg.wDrvID	= CSGGy2SysGy((WORD)pPara[byI]);
		MPCfg.byDrvInd	= (BYTE)pPara[byI];
		byI++;
	}
	if(dwFlag & BIT5)
	{//单相表、三相表
		if(pPara[byI] == 1)//单相表
			MPCfg.byUserType= ((MPCfg.byUserType&0x0F) | 0x40);	
		else if(pPara[byI] == 2)//三相表
			MPCfg.byUserType= ((MPCfg.byUserType&0x0F) | 0x30);	
		else 
#if(MD_LPK101 == YES)
			if((pPara[byI] >= __FP_A)&&(pPara[byI] <= __FP_E))
			{
				MPCfg.byUserType = pPara[byI];
			}
			else
#endif
			MPCfg.byUserType= ((MPCfg.byUserType&0x0F) | 0x50);	
		
		byI++;
	}
	if(dwFlag & BIT6)
	{//总、分类型
		if(!(MPCfg.byUserType >= __FP_A) 
			&& (MPCfg.byUserType <= __FP_E))
		{//故障指示器时不判断
			MPCfg.byUserType= (BYTE)((MPCfg.byUserType&0xF0) | (pPara[byI++]&0x0F));
		}	
	}
	if(dwFlag & BIT7)
	{//重点用户
#if(MAX_ZBMULTIMETER_NUM)	
		if(pPara[byI])
		{//加入
			for(wI=0;wI<20;wI++)
			{
				if(pSysCfg->awVipDev[wI] == wMPNo)
					break;
			}	
			if(wI >= 20)
			{
				for(wI=0;wI<20;wI++)
				{
					if(pSysCfg->awVipDev[wI] == 0xFFFF)
					{
						if (pSysCfg->byVipNum < 20)
						{
							pSysCfg->awVipDev[wI] = wMPNo;
							pSysCfg->byVipNum ++;
							break;							
						}
					}
				}
				if(wI >= 20)
				{
					for(wI=0;wI<19;wI++)
					{
						wOldMPNo	= pSysCfg->awVipDev[wI];	
						for(wJ=(wI+1);wJ<20;wJ++)
						{
							if(wOldMPNo == pSysCfg->awVipDev[wJ])
							{
								pSysCfg->awVipDev[wJ] = wMPNo;
								break;
							}	
						}
					}
				}
			}
		}
		else
		{//删除
			for(wI=0;wI<20;wI++)
			{
				if(pSysCfg->awVipDev[wI] == wMPNo)
				{
					pSysCfg->awVipDev[wI] = 0xFFFF;
					if (pSysCfg->byVipNum)
						pSysCfg->byVipNum --;
				}
			}
		}
#endif
		byI++;
	}
	if(dwFlag & BIT8)
	{//拉闸功能
		if(pPara[byI] == 0)//不带拉合闸
			MPCfg.byBits_Dec	= 0x55;
		else
			MPCfg.byBits_Dec	= 1;
		byI++;
	}
	if(dwFlag & BIT9)
	{//最大费率数
		MPCfg.byFvNum		= (BYTE)pPara[byI++];	
	}
	if(dwFlag & BIT10)
	{
		DWORD dwAddr		= pPara[byI++];
		memcpy(MPCfg.byCHLAddr,(BYTE*)&dwAddr,4);		
	}
	if(dwFlag & BIT11)
	{
		WORD wAddrEx		= (WORD)pPara[byI++];
		memcpy(&MPCfg.byCHLAddr[4],(BYTE*)&wAddrEx,2);		
	}
	if(dwFlag & BIT12)
	{//端口号
		MPCfg.byBits_Int	= (BYTE)pPara[byI++];			
		if(MPCfg.byBits_Int < 0x1F)
			MPCfg.byPortNo	= (BYTE)(MPCfg.byBits_Int+1);
		else if((MPCfg.byBits_Int == 0x1F)||(MPCfg.byBits_Int == 0x20))
			MPCfg.byPortNo	= PORT_ZB;
	}
	if(dwFlag & BIT13)
	{
		MPCfg.dwBaud		= HHBYTE(pPara[byI])*300;
	//5,4:  00:无效验  10:偶校验 01：奇校验  
		MPCfg.dwFlags		= 0x00;
		if(HLBYTE(pPara[byI]) == 1)
			MPCfg.dwFlags	|= 0x02<<4;
		else if(HLBYTE(pPara[byI]) == 2)
			MPCfg.dwFlags	|= 0x01<<4;
		MPCfg.byCharSize	= LHBYTE(pPara[byI]);
	//7,6:    00：无效 01：1位停止位 10：2位停止位 11：1.5位停止位
		MPCfg.dwFlags		|= (LLBYTE(pPara[byI])+1)<<6;
		byI++;
	}
	if(byI == 0)
		return FALSE;
	if(byAdd)
	{//加入
		if(byDel)
			sys_DelMP(wMPNo);
		MPCfg.wNo	= GetMetIdleNo(wMPNo);
		if(wMPNo)
		{
			sys_AddMP(wMPNo,byType,&MPCfg);
		}	
		else
			sys_AddMP(wMPNo,MP_SAMPLE,&MPCfg);
	}
	else
	{//测量点无效
		memcpy(&pMP->Cfg.Met,&MPCfg,sizeof(TMetCfg));
		if(byDel&&pMP->byValid!=0)
			sys_DelMP(wMPNo);
	}
	FreshPara(FLAG_MP_CSG);		
	return TRUE;
}

BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara)
{
BYTE byI=0;
TMP *pMP=pGetMP(wMPNo);
TSysCfg *pSysCfg=&gSysCfg;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	if(dwFlag & BIT0)
	{
		if(mp_IsValid(wMPNo)
	#if(CSG_PROVINCE == _CGS_GUANGXI_)	
			&&(pMP->Cfg.Met.byRunOrStop == 1||wMPNo == 0)
	#endif
			)
		{
			pPara[byI++]	= 1;
		}	
		else
			pPara[byI++]	= 0;
	}
	if(dwFlag & BIT1)
	{
		if(pMP->byType == MP_ANALOG)
			pPara[byI++]	= 2;
		else if(pMP->byType == MP_PULSE)
			pPara[byI++]	= 3;
		else if(pMP->byType == MP_CALCUL)
			pPara[byI++]	= 4;
		else if(pMP->byType == MP_SAMPLE)
			pPara[byI++]	= 5;
#if(MD_LPK101 == YES)
		else if(pMP->byType == MP_FPOINTER)
		{	
			pPara[byI++] = 0x1F;
		}
#endif
		else
			pPara[byI++]	= 1;
	}
	if(dwFlag & BIT2)
	{
		pPara[byI++]	= pMP->Cfg.Met.dwAddr;
	}
	if(dwFlag & BIT3)
	{
		pPara[byI++]	= pMP->Cfg.Met.wAddrEx;
	}
	if(dwFlag & BIT4)
	{
		pPara[byI++]	= pMP->Cfg.Met.byDrvInd;
	}
	if(dwFlag & BIT5)
	{//单相表、三相表

		if((pMP->Cfg.Met.byUserType&0xF0) == 0x40)
			pPara[byI++] = 1;
		else if((pMP->Cfg.Met.byUserType&0xF0) == 0x30)	
			pPara[byI++] = 2;
		else
#if(MD_LPK101 == YES)
			if((pMP->Cfg.Met.byUserType >= __FP_A)&&(pMP->Cfg.Met.byUserType <= __FP_E))
			{
				pPara[byI++]  = pMP->Cfg.Met.byUserType;
			}
			else
#endif
			pPara[byI++] = 3;		
	}
	if(dwFlag & BIT6)
	{//总、分类型
		if(pMP->Cfg.Met.byUserType >= __FP_A)
			pPara[byI++] = pMP->Cfg.Met.byUserType;
		else
		pPara[byI++]	= (BYTE)(pMP->Cfg.Met.byUserType&0x0F);
	}
	if(dwFlag & BIT7)
	{//重点用户
#if(MAX_ZBMULTIMETER_NUM)
		WORD wI;
		for(wI=0;wI<20;wI++)
		{
			if(pSysCfg->awVipDev[wI] == wMPNo)
			{
				pPara[byI++]	= 1;
				break;
			}	
		}
		if(wI >= 20)
			pPara[byI++]	= 0;
#else
		pPara[byI++]	= 0;
#endif
	}
	if(dwFlag & BIT8)
	{//拉闸功能
		if(pMP->Cfg.Met.byBits_Dec == 0x55)//不带拉合闸
			pPara[byI++]	= 0;
		else
			pPara[byI++]	= 1;		
	}
	if(dwFlag & BIT9)
	{//最大费率数
		pPara[byI++]	= pMP->Cfg.Met.byFvNum;	
	}
	if(dwFlag & BIT10)
	{
		DWORD dwAddr;
		memcpy((BYTE*)&dwAddr,pMP->Cfg.Met.byCHLAddr,4);		
		pPara[byI++]	= dwAddr;
	}
	if(dwFlag & BIT11)
	{
		WORD wAddrEx;
		memcpy((BYTE*)&wAddrEx,&pMP->Cfg.Met.byCHLAddr[4],2);		
		pPara[byI++]	= wAddrEx;
	}
	if(dwFlag & BIT12)
	{//端口号		
		pPara[byI++]	= pMP->Cfg.Met.byBits_Int;
	}
	if(dwFlag & BIT13)
	{
		DWORD dwTmp=0;
		dwTmp			|= (pMP->Cfg.Met.dwBaud/300)<<24;
		if((pMP->Cfg.Met.dwFlags & 0x30) == 0x20)
			dwTmp		|= 1<<16;
		else if((pMP->Cfg.Met.dwFlags & 0x30) == 0x10)
			dwTmp		|= 2<<16;
		dwTmp			|= pMP->Cfg.Met.byCharSize<<8;
		if(pMP->Cfg.Met.dwFlags & 0xC0)
			dwTmp		|= (BYTE)(((pMP->Cfg.Met.dwFlags & 0xC0) >> 6)-1);
		pPara[byI++]	= dwTmp;
	}
	
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_CSGCfgMPAlmPara
//	函数功能 : 配置测量点扩充参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月2日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				WORD wNo,0-三相电流不平衡限值,1-三相电流不平衡恢复限值,2-合格电压上限,3-合格电压下限
//			4-电流过负荷比例,5-判断负荷过载相对额定值的比例,6-负荷过载恢复 7-0序电流报警
//			8-0序电流报警恢复 9-电流过负荷恢复系数 10-三相电压不平衡限值, 11-三相电压不平衡恢复值
//			12-启动电压 13-返回电压 14-启动电流 15-返回电流 16-电压畸变阀值
//			17-电流畸变阀值 18-电压畸变恢复阀值 19-电流畸变恢复阀值,
//			20~28-功率因素分段限值1~9,29-监测谐波次数,30-电压偏差上限
//			31-电压偏差下限,32-频率偏差上限,33-频率偏差下限,34-电压长闪变
//			35-电压短闪变,36-无功过补偿、欠补偿告警发生阀值,37--无功过补偿、欠补偿告警恢复阀值,
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL mp_CSGCfgMPAlmPara(WORD wMPNo,WORD wNo,BYTE *pPara)
{
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);
WORD wTmp=MW(pPara[1],pPara[0]);
	
	if(NULLP == pCfg)
		return FALSE;
	if(wNo == 29)
		wTmp	= Bcd2Bin((BYTE)wTmp);
	else
		wTmp	= WBcd2Bin(wTmp);
	if(wNo == 0)
		pCfg->wPer_IUnbalOn		= wTmp;
	else if(wNo == 1)
		pCfg->wPer_IUnbalOff	= wTmp;
	else if(wNo == 2)
		pCfg->wV_MaxHg			= wTmp;	//合格电压上限
	else if(wNo == 3)
		pCfg->wV_MinHg			= wTmp;	//合格电压下限
	else if(wNo == 4)
		pCfg->wPer_IExLoad		= wTmp;	//电流过负荷比例
	else if(wNo == 5)
		pCfg->wPer_PowerExLoad	= wTmp;	//判断负荷过载相对额定值的比例
	else if(wNo == 6)
		pCfg->wPer_PowerExLoadOff= wTmp;//负荷过载恢复
	else if(wNo == 7)
		pCfg->wPer_I0AlmOn		= wTmp;	//0序电流报警	
	else if(wNo == 8)
		pCfg->wPer_I0AlmOff		= wTmp;	//0序电流报警恢复	
	else if(wNo == 9)
		pCfg->wPer_IExLoadOff	= wTmp;	//电流过负荷恢复系数
	else if(wNo == 10)
		pCfg->wPer_VUnbalOn		= wTmp;	//三相电压不平衡限值
	else if(wNo == 11)
		pCfg->wPer_VUnbalOff	= wTmp;	//三相电压不平衡恢复值
	else if(wNo == 12)
		pCfg->wPer_VStart		= wTmp;	//启动电压
	else if(wNo == 13)
		pCfg->wPer_VResume		= wTmp;	//恢复电压
	else if(wNo == 14)
		pCfg->wPer_Istart		= wTmp;	//启动电电流
	else if(wNo == 15)
		pCfg->wPer_IResume		= wTmp;	//恢复电流
	else if(wNo == 16)
		pCfg->wPer_Vdistort		= wTmp;	//电压畸变阀值
	else if(wNo == 17)
		pCfg->wPer_Idistort		= wTmp;	//电流畸变阀值
	else if(wNo == 18)
		pCfg->wPer_VdistortOff	= wTmp;	//电压畸变恢复阀值
	else if(wNo == 19)
		pCfg->wPer_IdistortOff	= wTmp;	//电流畸变恢复阀值
	else if((wNo >= 20) && (wNo < 29))
		pCfg->wPer_Factor[wNo-20]	= wTmp;	//功率因素分段限值
	else if(wNo == 29)
		pCfg->byHarmonicNum		= (BYTE)wTmp;//监测谐波次数
	else if(wNo == 30)
		pCfg->wPer_VdeviaionUp	= wTmp;	//电压偏差上限
	else if(wNo == 31)
		pCfg->wPer_VdeviaionDwn	= wTmp;	//电压偏差下限
	else if(wNo == 32)
		pCfg->wPer_FdeviaionUp	= wTmp;	//频率偏差上限
	else if(wNo == 33)
		pCfg->wPer_FdeviaionDwn	= wTmp;	//频率偏差下限
	else if(wNo == 34)
		pCfg->wFlick_long		= wTmp;	//电压长闪变
	else if(wNo == 35)
		pCfg->wFlick_short		= wTmp;	//电压短闪变
	else if(wNo == 36)
		pCfg->wPer_QStart		= wTmp;	
	else if(wNo == 37)
		pCfg->wPer_QResume		= wTmp;	
	FreshPara(FLAG_MP_CSG);	
	return TRUE;
}

BOOL mp_CSGGetMPAlmPara(WORD wMPNo,WORD wNo,BYTE *pBuf)
{
TMutiMetCfgEx *pCfg=pGetMetCfgEx(wMPNo);
WORD wTmp;
	
	if(NULLP == pCfg)
		return FALSE;
	if(wNo == 0)
		wTmp	= pCfg->wPer_IUnbalOn;
	else if(wNo == 1)
		wTmp	= pCfg->wPer_IUnbalOff;
	else if(wNo == 2)
		wTmp	= pCfg->wV_MaxHg;	//合格电压上限
	else if(wNo == 3)
		wTmp	= pCfg->wV_MinHg;	//合格电压下限
	else if(wNo == 4)
		wTmp	= pCfg->wPer_IExLoad;	//电流过负荷比例
	else if(wNo == 5)
		wTmp	= pCfg->wPer_PowerExLoad;	//判断负荷过载相对额定值的比例
	else if(wNo == 6)
		wTmp	= pCfg->wPer_PowerExLoadOff;//负荷过载恢复
	else if(wNo == 7)
		wTmp	= pCfg->wPer_I0AlmOn;	//0序电流报警	
	else if(wNo == 8)
		wTmp	= pCfg->wPer_I0AlmOff;	//0序电流报警恢复	
	else if(wNo == 9)
		wTmp	= pCfg->wPer_IExLoadOff;	//电流过负荷恢复系数
	else if(wNo == 10)
		wTmp	= pCfg->wPer_VUnbalOn;	//三相电压不平衡限值
	else if(wNo == 11)
		wTmp	= pCfg->wPer_VUnbalOff;	//三相电压不平衡恢复值
	else if(wNo == 12)
		wTmp	= pCfg->wPer_VStart;	//启动电压
	else if(wNo == 13)
		wTmp	= pCfg->wPer_VResume;	//恢复电压
	else if(wNo == 14)
		wTmp	= pCfg->wPer_Istart;	//启动电电流
	else if(wNo == 15)
		wTmp	= pCfg->wPer_IResume;	//恢复电流
	else if(wNo == 16)
		wTmp	= pCfg->wPer_Vdistort;	//电压畸变阀值
	else if(wNo == 17)
		wTmp	= pCfg->wPer_Idistort;	//电流畸变阀值
	else if(wNo == 18)
		wTmp	= pCfg->wPer_VdistortOff;	//电压畸变恢复阀值
	else if(wNo == 19)
		wTmp	= pCfg->wPer_IdistortOff;	//电流畸变恢复阀值
	else if((wNo >= 20) && (wNo < 29))
		wTmp	= pCfg->wPer_Factor[wNo-20];	//功率因素分段限值
	else if(wNo == 29)
		wTmp	= pCfg->byHarmonicNum;//监测谐波次数
	else if(wNo == 30)
		wTmp	= pCfg->wPer_VdeviaionUp;	//电压偏差上限
	else if(wNo == 31)
		wTmp	= pCfg->wPer_VdeviaionDwn;	//电压偏差下限
	else if(wNo == 32)
		wTmp	= pCfg->wPer_FdeviaionUp;	//频率偏差上限
	else if(wNo == 33)
		wTmp	= pCfg->wPer_FdeviaionDwn;	//频率偏差下限
	else if(wNo == 34)
		wTmp	= pCfg->wFlick_long;	//电压长闪变
	else if(wNo == 35)
		wTmp	= pCfg->wFlick_short;	//电压短闪变
	else if(wNo == 36)
		wTmp	= pCfg->wPer_QStart;	
	else if(wNo == 37)
		wTmp	= pCfg->wPer_QResume;	
	if(wNo == 29)
	{
		pBuf[0]	= Bin2Bcd((BYTE)wTmp);
	}	
	else
	{
		wTmp	= WBin2Bcd(wTmp);
		pBuf[0]	= LOBYTE(wTmp);
		pBuf[1]	= HIBYTE(wTmp);
	}	
	return TRUE;
}

BOOL sys_CSGDelMP(WORD wMPNo)
{
TSysCfg *pSysCfg=&gSysCfg;
TMutiMetCfgEx *pMetCfg;
TMP	*pMP;
WORD wI;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	pMP		= pGetMP(wMPNo);
	for(wI=0;wI<MAX_MP_NUM;wI++)
	{
		if(pSysCfg->MetNoMP[wI] == wMPNo)
		{
			pSysCfg->MetNoMP[wI]	= 0xFFFF;
			break;
		}	
	}	
	for(wI=0;wI<20;wI++)
	{
		if(pSysCfg->awVipDev[wI] == wMPNo)
		{
			pSysCfg->awVipDev[wI] = 0xFFFF;
			if (pSysCfg->byVipNum)
				pSysCfg->byVipNum --;
			break;
		}
	}
	if(pMP->byType == MP_METER)
		DB_DelMeter(wMPNo);
	pMetCfg		= pGetMetCfgEx(wMPNo);
	if(NULLP != pMetCfg)
	{
		memset(pMetCfg,0,sizeof(TMutiMetCfgEx));
		DelMPCfgEx(wMPNo);
	}	
	pMP->byValid	= 0;
	mpInitData(wMPNo,3);
	memset(pMP,0,sizeof(TMP));
	FreshPara(FLAG_MP);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_CSGCfgCtrl
//	函数功能 : 配置测量点控制参数
//	处理过程 : 
//	备    注 : 485表在采集数据时执行(在645_07/97规约中实现)，载波表通过透传实现
//	作    者 : jiangjy
//	时    间 : 2015年6月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				BYTE *pAddr,
//				BYTE byType, 0-遥控拉闸，1-合闸（手动）,9-直接合闸，2-对电能表保电，3-对电能表解除保电
//				DWORD dwCtrlPass,
//				DWORD dwOpCode,
//				BYTE byValidMin
///////////////////////////////////////////////////////////////
BOOL mp_CSGCfgCtrl(WORD wMPNo,BYTE *pAddr,BYTE byType,DWORD dwCtrlPass,DWORD dwOpCode,BYTE byValidMin)
{//南网只有07规约支持拉合闸
TMP *pMP = NULL;
DWORD dwAddr;
WORD wNo;
WORD wAddrEx;
WORD wIndex;

	if(NULLP == gMPSData)
		return FALSE;
	dwAddr = MDW(pAddr[3],pAddr[2],pAddr[1],pAddr[0]);
	wAddrEx = MW(pAddr[5],pAddr[4]);
	if(wMPNo == 0)
	{//终端
		for(wIndex=0;wIndex<MAX_MP_NUM;wIndex++)
		{
			wMPNo	= (WORD)(wIndex+MP_STARTNO);
			if(!mp_IsValid(wMPNo) || (wMPNo == 0))
				continue;
			pMP	= pGetMP(wMPNo);
			if (pMP == NULL)
				continue;

			if((pMP->Cfg.Met.dwAddr==dwAddr) &&  (pMP->Cfg.Met.wAddrEx==wAddrEx))
			{
				wNo	= wIndex;
				break;
			}	
		}
		if(wIndex >= MAX_MP_NUM)
			return FALSE;
	}
	else
	{
		if(!mp_IsValid(wMPNo))	
			return FALSE;
		pMP	= pGetMP(wMPNo);
		if (pMP == NULL)
			return FALSE;
		if((pMP->Cfg.Met.dwAddr!=dwAddr) || (pMP->Cfg.Met.wAddrEx!=wAddrEx))
			return FALSE;
	}
	wNo = (WORD)(wMPNo-MP_STARTNO);
	if(IsDlt645_07(pMP->Cfg.Met.wDrvID))
	{
		if(pMP->Cfg.Met.byBits_Dec == 0x55)
			return FALSE;
		gMPSData->CsgCtrlType[wNo]	= (BYTE)(byType | BIT7);
		gMPSData->CtrlPass[wNo]		= dwCtrlPass;
		gMPSData->OpCode[wNo]		= dwOpCode;
		gMPSData->CsgCtrlMins[wNo]	= byValidMin;
		return TRUE;
	}
	return FALSE;
}

BOOL mp_CSGCtrlIsValid(WORD wMPNo,BYTE *byCtrlType)
{
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(wNo >= MAX_MP_NUM)
		return FALSE;
	*byCtrlType	= gMPSData->CsgCtrlType[wNo];
	return ((gMPSData->CsgCtrlType[wNo]&BIT7) != 0);
}

BOOL mp_CSGGetCtrlPara(WORD wMPNo,DWORD *pdwCtrlPass,DWORD *pdwOpCode,BYTE *pbyValidMin)
{
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(wNo >= MAX_MP_NUM)
		return FALSE;
	*pdwCtrlPass	= gMPSData->CtrlPass[wNo];
	*pdwOpCode		= gMPSData->OpCode[wNo];
	*pbyValidMin	= gMPSData->CsgCtrlMins[wNo];
	return TRUE;
}

void mp_CSGWriteCtrlType(WORD wMPNo,BYTE byCtrl)
{
WORD wNo=(WORD)(wMPNo-MP_STARTNO);

	if(wNo >= MAX_MP_NUM)
		return;
	gMPSData->CsgCtrlType[wNo]	= byCtrl;
}
#endif