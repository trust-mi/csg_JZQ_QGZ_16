///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015Jl.c
//	文件功能 :级联收发控制
//	作    者 : jiangjianyue
//	创建时间 : 2015年3月17日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
TTx gJL_M2S,gJL_S2M;
static TJLCtrlInfo	sg_JLInfo;
#define JL_POLL_DELAY_TIME  (5*60*1000)
#define JL_CTRL_SEND_GAP	 (10*1000)		//级联控制帧10秒的发送间隔
#define MAX_JLBUF_SIZE		2048	
void InitCSGJL(void)
{
	memset(&gJL_M2S,0,sizeof(TTx));
	memset(&gJL_S2M,0,sizeof(TTx));

	gJL_M2S.pBuf	= MemAlloc(MAX_JLBUF_SIZE,0);
	gJL_M2S.dwSize	= MAX_JLBUF_SIZE;

	gJL_S2M.pBuf	= MemAlloc(MAX_JLBUF_SIZE,0);
	gJL_S2M.dwSize	= MAX_JLBUF_SIZE;

	sg_JLInfo.bEnSlaveUp			= FALSE;				//初始化上报禁止				
	sg_JLInfo.byJLMStep				= CSG_JL_IDLE;			//初始化空闲
	sg_JLInfo.byJLMTxNext			= CSG_JL_IDLE;			//初始化空闲
	sg_JLInfo.byReqNo				= 0;					//当前轮询从终端号
	sg_JLInfo.byTxFmSeq				= 0;					//召唤的从站序号
	sg_JLInfo.dwCurAddr				= 0xFFFFFFFF;			//从口从上报口记录地址信息
	sg_JLInfo.dwCurScode            = 0xFFFFFFFF;
	sg_JLInfo.dwJLLastCPSendTime    = 0;					//上次轮询或控制报文发送时间
}

BOOL CSGJL_IsEnSlaveUp(void)
{//返回允许上报状态
	return sg_JLInfo.bEnSlaveUp;
}

void CSGJL_SetSlaveUpStatus(BOOL bYes)
{//设置允许上报状态
	sg_JLInfo.bEnSlaveUp = bYes;
}

void CSGJL_SetMStep(BYTE status)
{//设置当前状态
	sg_JLInfo.byJLMStep = status;
}

BYTE CSGJL_GetMStep(void)
{//返回状态机的当前状态
	return sg_JLInfo.byJLMStep ;
}

BYTE CSGJL_GetTxNext(void)
{//返回主口通过接收来发送的状态
	return sg_JLInfo.byJLMTxNext;
}

void CSGJL_SetMTxNext(BYTE status)
{//设置主口通过接收来发送的状态
	sg_JLInfo.byJLMTxNext = status;
}

void CSGJL_IncReqNo(void)
{//轮询号+1
	sg_JLInfo.byReqNo++;
}

BYTE CSGJL_CurrentReqNo(void)
{//当前轮询到的终端号
	return sg_JLInfo.byReqNo;
}

void CSGJL_SetCurCodeAddr(DWORD dwCode,DWORD dwAddr)
{//设置当前终端地址和行政区码
	sg_JLInfo.dwCurScode = dwCode;
	sg_JLInfo.dwCurAddr = dwAddr;
}

void csgJLW_M2S(BYTE *pBuf,DWORD dwLen)
{//上行口到下行口缓冲区控制
DWORD dwI;

	CHECKPTR0(gJL_M2S.pBuf);
	CHECKPTR0(pBuf);

	for(dwI=0;dwI<dwLen;dwI++)	
	{
		gJL_M2S.pBuf[gJL_M2S.dwWptr%MAX_JLBUF_SIZE]	= pBuf[dwI];
		gJL_M2S.dwWptr++;
	}
}

void csgJLW_S2M(BYTE *pBuf,DWORD dwLen)
{//下行口到上行口
DWORD dwI;

	CHECKPTR0(gJL_S2M.pBuf);
	CHECKPTR0(pBuf);

	for(dwI=0;dwI<dwLen;dwI++)
	{
		gJL_S2M.pBuf[gJL_S2M.dwWptr%MAX_JLBUF_SIZE]	= pBuf[dwI];
		gJL_S2M.dwWptr++;
	}
}

BOOL TxBufIsNotIdle(void)
{//是否未发送完毕
	TTx *pTx=(TTx *)GetTx();
	
	if(pTx->dwRptr < pTx->dwWptr)
	{
		return TRUE;
	}
	
	return FALSE;
}

BOOL ChannelLos(void)
{//信道是否丢失
	if((!((Var.byLogStat & BIT1)&&(Var.byLinkStat & BIT1)))
		&&(!((Var.byLogStat & BIT0)&&(Var.byLinkStat & BIT0))))
	{
		return TRUE;	
	}
	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : MakeJLCtrlFram
//	函数功能 : 组级联轮询及控制帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年5月22日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void MakeJLCtrlFram(DWORD dwAreaCode,DWORD dwAddr,DWORD dwDI)
{
TTx *pTx=(TTx *)GetTx();
TCSG_EXCEPT_TAIL *pFram=(TCSG_EXCEPT_TAIL *)pTx->pBuf;
BYTE *pBuf=&pFram->_byDataStartAddr;

	pFram->Head.byStart_1	= 0x68;
	pFram->Head.byStart_2	= 0x68;
	pFram->Head.wFmLen_1	= 16;
	pFram->Head.wFmLen_2	= 16;
	
	pFram->Ctrl.byCtrl		= (BYTE)(PRM | 9);
	memcpy(pFram->Addr.AreaCode,&dwAreaCode,3);
	memcpy(pFram->Addr.Addr,&dwAddr,3);
	pFram->dataUnitID.byDA1	= 0;
	pFram->dataUnitID.byDA2	= 0;
	pFram->dataUnitID.dwDI	= dwDI;

	pFram->dataHead.byAFN	= AT_AFN_14;
	pFram->dataHead.bySeq	= (sg_JLInfo.byTxFmSeq&0x0F) | 0x70;
	pBuf[0]					= CheckSum(&pFram->Ctrl.byCtrl,16);
	pBuf[1]					= 0x16;
	sg_JLInfo.byTxFmSeq++;
	pTx->dwRptr				= 0;
	pTx->dwWptr				= 16+8;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : NeedEnableSlaveUp
//	函数功能 : 是否需要开启从设备上报
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年5月22日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
static BOOL NeedEnableSlaveUp(void)
{
BYTE byI,byJ;
TSysCfg *pSysCfg=&gSysCfg;

	for(byI=0;byI<4;byI++)
	{
		if((pSysCfg->JLSCode[byI] != 0xFFFFFF)
			&&(pSysCfg->JLSlavePB[byI] != 0xFFFFFF))
		{//轮询级联地址
			for(byJ=0;byJ<MAX_DWONPORT_NUM;byJ++)
			{//轮询下行端口是否为级联
				if(pSysCfg->PortSetCfg[byJ].byFunc == 1)
				{
					return TRUE;
				}
			}
			return TRUE;
		}
	}

	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : S2M_BufferToTx
//	函数功能 : (从到主)缓冲区数据运送到规约发送缓冲区 
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年5月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL S2M_BufferToTx(void)
{
DWORD dwTmp=(DWORD)(gJL_S2M.dwWptr-gJL_S2M.dwRptr),dwI=0,dwLen;
TTx *pTx=(TTx *)GetTx();
	
	if(dwTmp > MAX_JLBUF_SIZE)
	{
		dwTmp	= MAX_JLBUF_SIZE;
		gJL_S2M.dwRptr	= gJL_S2M.dwWptr-MAX_JLBUF_SIZE;
	}
	if(pTx->dwRptr)
	{
		dwLen	= pTx->dwWptr-pTx->dwRptr;
		for(dwI=0;dwI<dwLen;dwI++)
		{
			pTx->pBuf[dwI]	= pTx->pBuf[pTx->dwRptr+dwI];
		}
		pTx->dwRptr	= 0;
		pTx->dwWptr	= dwLen;
	}
	dwLen	= pTx->dwSize-pTx->dwWptr;
	for(dwI=0;(dwI<dwTmp) && (dwI<dwLen);dwI++)
	{
		pTx->pBuf[dwI]	= gJL_S2M.pBuf[gJL_S2M.dwRptr%MAX_JLBUF_SIZE];
		gJL_S2M.dwRptr++;
	}
	if(dwI)
	{//有数据帧
		pTx->dwWptr		+= dwI;
		return TRUE;
	}	

	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : M2S_BufferToTx
//	函数功能 : (主到从)缓冲区数据运送到规约发送缓冲区 
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL M2S_BufferToTx(void)
{
DWORD dwTmp=(DWORD)(gJL_M2S.dwWptr-gJL_M2S.dwRptr),dwI;
TTx *pTx=(TTx *)GetTx();

	if(dwTmp > MAX_JLBUF_SIZE)
	{
		dwTmp	= MAX_JLBUF_SIZE;
		gJL_M2S.dwRptr	= gJL_M2S.dwWptr-MAX_JLBUF_SIZE;
	}
	for(dwI=0;(dwI<dwTmp)&&(dwI<pTx->dwSize);dwI++)
	{
		pTx->pBuf[dwI]	= gJL_M2S.pBuf[gJL_M2S.dwRptr%MAX_JLBUF_SIZE];
		gJL_M2S.dwRptr++;
	}
	if(dwI)
	{//有主站发往从终端的报文或转往级联口的报文
		pTx->dwWptr		+= dwI;			
		return TRUE;
	}
	return FALSE;
}
BOOL JLNeedSendCtrlByRecv(void)
{
	//根据是否收到报文来决定是否发送级联控制
	if((sg_JLInfo.byJLMTxNext&0x3F) == 1)
	{//请求发送下一帧控制报文(经过了一个超时)
		if(sg_JLInfo.byJLMTxNext & BIT6)
		{//上一帧已处理完毕(上送到主站)
			if((sg_JLInfo.byJLMTxNext & BIT7) == 0)
			{//开始发送下一帧可以上送通知
				sg_JLInfo.byJLMTxNext	|= BIT7;
				MakeJLCtrlFram(sg_JLInfo.dwCurScode,sg_JLInfo.dwCurAddr,0xE0000A31);						
			}
			else//超时
			{
				sg_JLInfo.byJLMTxNext = 0;
			}
		}
		return TRUE;
	}
	return FALSE;
}

static void _combination(DWORD DI,DWORD dwOverTime)
{

	if((sg_JLInfo.byJLMStep & BIT7) == 0)
	{
		MakeJLCtrlFram(sg_JLInfo.dwCurScode,sg_JLInfo.dwCurAddr,DI);
		sg_JLInfo.byJLMStep |= BIT7;	
		sg_JLInfo.dwJLLastCPSendTime = gdwRunCount;
	}
	else
	{//没有应答
		if (((DWORD)(gdwRunCount - sg_JLInfo.dwJLLastCPSendTime)) > dwOverTime)
		{
			sg_JLInfo.byJLMStep	= CSG_JL_DDCALL;
		}
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : MFrame2S_byMStep
//	函数功能 : 通发送状态来控制轮询/控制/招测电量帧发送 
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年5月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void MFrame2S_byMStep(void)
{
DWORD dwOverTime;
	
	if(!sys_CSGJLCfgRead(BIT12,&dwOverTime))
	{
		dwOverTime = 20;						//规约缺省20秒
	}
	dwOverTime *= 1000;							//转换成ms

	switch(sg_JLInfo.byJLMStep&0x3F)
	{
	default:			
	case CSG_JL_NEED_SEND_POLL: //发送轮询命令
		_combination(0xE0000A30,dwOverTime);
		break; 
	case CSG_JL_NEED_SEND_CTRL: //发送控制
		if(sg_JLInfo.byJLMStep & CSG_JL_AREADY_UP)
		{
			if (((DWORD)(gdwRunCount - sg_JLInfo.dwJLLastCPSendTime)) < JL_CTRL_SEND_GAP)
			{//10秒等待主站确认发送到从终端
				return;
			}
			_combination(0xE0000A31,dwOverTime);
		}
		break; 
	case CSG_JL_DDCALL: //召唤电度数据
		MakeJLCtrlFram(sg_JLInfo.dwCurScode,sg_JLInfo.dwCurAddr,0xE0000A33);
		sg_JLInfo.byReqNo++;			
		sg_JLInfo.byJLMStep	= CSG_JL_NEED_SEND_POLL;
		break;
	}			
}
///////////////////////////////////////////////////////////////
//	函 数 名 : JLSDevUpDaemon
//	函数功能 : 级联从设备上送处理
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void JLSDevUpDaemon(void)
{
TCSG2015 *p=(TCSG2015*)GethApp();
	
	CHECKPTR0(gJL_S2M.pBuf);

	if(!NeedEnableSlaveUp())
	{//是否已经设置从终端和从端口
		return ;
	}
	if(S2M_BufferToTx())
	{
		return;
	}
	if( sg_JLInfo.byJLMTxNext == 1)
	{//可以启动上送了下一帧
		sg_JLInfo.byJLMTxNext	|= BIT6;
		return;
	}
	if(!CSGJL_IsEnSlaveUp()											//从终端主动上报未开启
		&&((DWORD)(gdwRunCount-p->dwLastJLReqTime) >= JL_POLL_DELAY_TIME))		//5分钟轮询时间到									
	{
		CSGJL_SetSlaveUpStatus(TRUE);		
		p->dwLastJLReqTime	= gdwRunCount;
		return;
	}
	if(CSGJL_GetMStep() == CSG_JL_NEED_SEND_CTRL) 
	{//数据已上送
		CSGJL_SetMStep((BYTE)(CSG_JL_NEED_SEND_CTRL
			|CSG_JL_AREADY_UP));	
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : JLSDevDwnDaemon
//	函数功能 : 级联从设备下发处理
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void JLSDevDwnDaemon(void)
{
TCSG2015 *p=(TCSG2015*)GethApp();

	CHECKPTR0(gJL_M2S.pBuf);
	
	if(TxBufIsNotIdle())
	{
		return;
	}
	if (M2S_BufferToTx())
	{//有数据发送
		sg_JLInfo.byJLMTxNext = 0;
		return;
	}
	if (ChannelLos())
	{//信道丢失
		CSGJL_SetSlaveUpStatus(FALSE);
		p->dwLastJLReqTime	= gdwRunCount;
		sg_JLInfo.byJLMTxNext = 0;
	}
	if (JLNeedSendCtrlByRecv())
	{
		return;
	}
	if(CSGJL_IsEnSlaveUp())
	{//轮询检查流程
		TSysCfg *pSysCfg=&gSysCfg;
		//是否是最后一个			
		if( CSGJL_CurrentReqNo() >= 4)
		{//一轮问询已结束(最多4个从配变终端) No.E
			sg_JLInfo.byReqNo		= 0;
			CSGJL_SetMStep(CSG_JL_IDLE);
			CSGJL_SetSlaveUpStatus(FALSE);
			return;
		}

		if(((pSysCfg->JLSCode[CSGJL_CurrentReqNo()] == 0xFFFFFF)
			&&(pSysCfg->JLSlavePB[CSGJL_CurrentReqNo()] == 0xFFFFFF))
			||((pSysCfg->JLSCode[CSGJL_CurrentReqNo()] == 0x00)
			&&(pSysCfg->JLSlavePB[CSGJL_CurrentReqNo()] == 0x00)))
		{//无效地址
			CSGJL_IncReqNo();
			CSGJL_SetMStep(CSG_JL_NEED_SEND_POLL);
			return;
		}
		CSGJL_SetCurCodeAddr(pSysCfg->JLSCode[CSGJL_CurrentReqNo()],
							pSysCfg->JLSlavePB[CSGJL_CurrentReqNo()]);		//设置当前地址为目的地址
		MFrame2S_byMStep();
	}
}
#endif