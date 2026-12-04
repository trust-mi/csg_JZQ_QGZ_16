#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : sysCSGFuncs.c
//	文件功能 : 南网终端数据处理
//	作    者 : jiangjy
//	创建时间 : 2015年4月7日
//	项目名称 : VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
zd  2015-10-08 增加终端状态字、
ZSM 2015-10-08 修复终端摇信BUG
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)

#if(MAX_YX_INPUT)
#if(MT_HARDTYPE == HT_DF6203G)
const BYTE YXMask[MAX_YX_INPUT]={BIT2,BIT6,BIT1,BIT4,BIT5,BIT7};
#else
const BYTE YXMask[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,(1<<(YX_DOOR-1))};
#endif
static void YX_Collect(BYTE byStatus)
{
TYx *pYx=pRI->Yx;
BYTE byNo,byTmp;
#if(MT_HARDTYPE == HT_DF6203G)
BYTE YXOffset[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,BIT4,(1<<(YX_DOOR-1))};//0~5路遥信,门节点BIT5
#else
BYTE YXOffset[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,(1<<(YX_DOOR-1))};//0~3路遥信,门节点
#endif
	for(byNo=0;byNo<MAX_YX_INPUT;byNo++,pYx++)
	{
		byTmp	= byStatus&YXMask[byNo];
		if(pYx->byOldStatus != byTmp)
		{
#if (MD_CSG2015)
			if(pYx->dwTM > 1000*7)//8
#else
			if(pYx->dwTM >= 300)
#endif
			{
				pYx->dwTM	= 0;
				if(byTmp)
					pRI->byYXStatus	&= ~YXOffset[byNo];
				else
					pRI->byYXStatus	|= YXOffset[byNo];
				pRI->byYXBWStatus	|= YXOffset[byNo];
				pRI->byYXBWStatus2	|= YXOffset[byNo];
				pYx->byOldStatus	= byTmp;
			}
			else
				pYx->dwTM	+= 100;
		}
		else
			pYx->dwTM	= 0;
	}
}
#endif

void sysYXDaemon(void)
{//调用的频率决定事件识别高低(100ms)
#if(MAX_YX_INPUT)
TSysData *p=gpSysData;					//标志	
TSysCfg *pSysCfg=&gSysCfg;				//配置
BYTE byStatus,byBWStatus,byNo;   
#if(MT_HARDTYPE == HT_DF6203G)
BYTE YXOffset2[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,BIT4,(1<<(YX_DOOR-1))};//BIT5
#else
BYTE YXOffset2[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,(1<<(YX_DOOR-1))};
#endif
TCsgAlm Alm={0};
static BYTE byCount=0;
#if(MT_DF6204 == MT_MODULE)
	byStatus	= ioReadb(OFFT_YX);	
#else
	byStatus = sysYXReadFromModule();
#endif
	YX_Collect(byStatus);
	p->byYXStatus= pRI->byYXStatus^pSysCfg->byFlag_YXType;	//byYXStatus 遥信当前状态
	byStatus	= pRI->byYXBWStatus;								//byYXBWStatus 遥信变位状态
	if( byStatus == 0 )
		return;
	//发生了状态改变
	pRI->byYXBWStatus	= 0;
	byBWStatus	= byStatus;
	if (!(Var.bySysInit & BIT2))
	{//需判断是否初始化
		return;
	}

	for(byNo=0;byNo<MAX_YX_INPUT;byNo++)			
	{
		if(byBWStatus & YXOffset2[byNo])
		{//写遥信变位事件			
			if(byNo == (MAX_YX_INPUT-1))
			{
				if(p->byYXStatus & YXOffset2[byNo])
					mpCSGWriteAlmARD2(0,1,indw(MREG_Y2KSECS),1);
				else
					mpCSGWriteAlmARD2(0,1,indw(MREG_Y2KSECS),0);	
			}
			else
			{//遥信没有回复
				Alm.byStatus	= 1;
				Alm.dwTime		= indw(MREG_Y2KSECS);
				Alm.wMPNo		= 0;
				Alm.byType		= 9;	
				Alm.byAlmNo		= 0x39;
				Alm.Ard.Ard9.dwOldYX	= pRI->byYXStatus^byBWStatus;
				Alm.Ard.Ard9.dwNewStatus= pRI->byYXStatus;
				csgWriteAlm(0,&Alm);
			}
			
		}
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sysCSGGetStatus
//	函数功能 : 读终端状态字
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月27日
//	返 回 值 : WORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
extern BYTE ykJumpStatus(BYTE byType);
extern BOOL IsYKJump(void);	
WORD  sysCSGGetStatus(void)
{
WORD wRc=0;
#if(MT_MODULE == MT_DF6203_FK)
BYTE byStatus;
#endif
WORD wRcTmp = 0;
TSysCfg *pSysCfg=&gSysCfg;
TGrp * pGrpPk	= pGetGrp(GRP_PK);
TGrp * pGrpEk	= pGetGrp(GRP_EK);
TGRPSData *p=gpGRPSData;

#if(MAX_YX_INPUT)//..遥信
#if(MT_HARDTYPE == HT_DF6203G)	//..
	wRc	|= (BYTE)((pRI->byYXStatus<<3)&0xF8);
	if(pRI->byYXStatus & BIT5)
	wRc	|= BIT0;		//..??á?1?-bit0 ??×ó??-bit1  ±?ì???-bit2 ó?????2aê?ê±?¨?￡
#else
	wRc	|= (BYTE)((pRI->byYXStatus<<3)&0x78);
	if(pRI->byYXStatus & (1<<(YX_DOOR-1)))
	wRc	|= BIT0;		//..计量柜-bit0 端子盖-bit1  本体门-bit2 用哪个测试时定。
#endif
#endif
#if(MT_MODULE == MT_DF6203_FK)
//遥控 (1 2 3 4 轮)
	byStatus = ykJumpStatus(0);
	byStatus = (BYTE)~byStatus;
	wRcTmp = (WORD)((byStatus)&0x0F)<<3;			//南网状态字为1合0开
	wRc = ((wRcTmp << 8)&0xFF00)|wRc;
	if(IsYKJump())
		wRc |= BIT10;
//保电状态
	if(pSysCfg->wFlag_Ctrl&BIT0)
		wRc |=BIT15;
//功率控制
	if(pGrpPk->byFlag_PK&0x01)
		wRc |=BIT9;
//电量控制
	if(pGrpEk->byFlag_EK&0x03)
		wRc |= BIT8;
//遥控投入
	if(pSysCfg->wFlag_Ctrl&YK_MASK_OFFLAG)
		wRc |= BIT11;
#endif
#if(GUANGXI_DEBUG)
//	Trace("终端状态字%d",wRc);
#endif
	return wRc;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sysCSGGetYX
//	函数功能 : 读指定遥信的当前状态
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byYXNo,
//				BYTE *pbyStatus
///////////////////////////////////////////////////////////////
BOOL sysCSGGetYX(BYTE byYXNo,BYTE *pbyStatus)
{
BYTE byYXNo2=byYXNo;

	if(byYXNo >= MAX_YX_INPUT)
		return FALSE;
	if(byYXNo == 0)
#if(MT_HARDTYPE == HT_DF6203G)
		byYXNo2 = 6;
#else
		byYXNo2	= YX_DOOR;
#endif
	if(pRI->byYXStatus & (1<<(byYXNo2-1)))
		*pbyStatus	= 1;
	else
		*pbyStatus	= 0;
	return TRUE;
}

BOOL sysCSGReadTDInfo(BYTE byRStaType,DWORD dwNo,BYTE *pBuf)
{
DWORD dwSta;

	if(dwNo == 0)
	{//停电次数
		sys_ReadRSta(7,byRStaType,&dwSta);		
	}
	else
	{
		sys_ReadRSta(6,byRStaType,&dwSta);
	}
	dwSta	= DWBin2Bcd(dwSta);
	pBuf[0]	= LLBYTE(dwSta);
	pBuf[1]	= LHBYTE(dwSta);
	pBuf[2]	= HLBYTE(dwSta);
	return TRUE;
}

BOOL sysCSGReadHisDTD(TTime *pTime,DWORD dwNo,BYTE *pBuf)
{//日冻结停电次数、停电时间
BOOL bRc=FALSE;
DWORD dwSta;

	if(dwNo == 0)
	{
		bRc	= sys_ReadDStaMM(MTP_STA,pTime,7,(BYTE *)&dwSta);
	}
	else
	{
		bRc	= sys_ReadDStaMM(MTP_STA,pTime,6,(BYTE *)&dwSta);
	}
	if(bRc)
	{
		dwSta	= DWBin2Bcd(dwSta);
		pBuf[0]	= LLBYTE(dwSta);
		pBuf[1]	= LHBYTE(dwSta);
		pBuf[2]	= HLBYTE(dwSta);
	}
	return bRc;
}

BOOL sysCSGReadHisMTD(TTime *pTime,DWORD dwNo,BYTE *pBuf)
{//月冻结停电次数、停电时间
BOOL bRc=FALSE;
DWORD dwSta;

	if(dwNo == 0)
	{
		bRc	= sys_ReadMStaMM(MTP_STA,pTime,7,(BYTE *)&dwSta);
	}
	else
	{
		bRc	= sys_ReadMStaMM(MTP_STA,pTime,6,(BYTE *)&dwSta);
	}
	if(bRc)
	{
		dwSta	= DWBin2Bcd(dwSta);
		pBuf[0]	= LLBYTE(dwSta);
		pBuf[1]	= LHBYTE(dwSta);
		pBuf[2]	= HLBYTE(dwSta);
	}
	return bRc;
}
#endif
