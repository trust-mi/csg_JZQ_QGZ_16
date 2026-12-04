#include "Flats.h"
#include "m645fun.h"

/**************************************************************
 *	函 数 名 : Tx_645Broadcast
 *	函数功能 : 发送645广播报文
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : void
 *	参数说明 : BYTE byCtrl,
//				BYTE *pBuf,
//				BYTE byLen
**************************************************************/
void Tx_645Broadcast(BYTE byCtrl,BYTE *pBuf,BYTE byLen)
{
TTx *pTx=GetTx();
T645FmTx *pTxFm=(T645FmTx *)pTx->pBuf;
BYTE *pData=&pTxFm->byDataLen;
WORD wI;
WORD wJSdata[2];
TMP *pMP;

	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	sys_CSGJSCfgRead(wJSdata);
	if(wJSdata[0] == 0xFFFF)
	{
	pTxFm->dwAddr	= 0x99999999;
	pTxFm->wAddrEx	= 0x9999;
	}
	else
	{
		pMP = pGetMP(wJSdata[0]);
		if(NULLP == pMP)
			return;
		pTxFm->dwAddr	= pMP->Cfg.Met.dwAddr;
		pTxFm->wAddrEx	= pMP->Cfg.Met.wAddrEx;
	}
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= byCtrl;
	pTxFm->byDataLen= byLen;
	pData++;
	for(wI=0;wI<byLen;wI++)
	{
		if(byCtrl == 0x0A)
			pData[wI]	= pBuf[wI]	+ 0x33;			//设置地址
		else
			pData[wI]	= Bin2Bcd(pBuf[wI])	+ 0x33;
	}
	pData[wI++] 	= CheckSum(&pTxFm->byS68,byLen+10);	
	pData[wI++]		= 0x16;
	pTx->dwWptr		= byLen+16;
}

#if(MUSER==MAR_ZHE_JIANG)
///////////////////////////////////////////////////////////////
//	函 数 名 : CheckClearSetTimeFlag
//	函数功能 : 是否对时标识
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2014年11月21日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckClearSetTimeFlag(void)
{
	return FALSE;
}

/**************************************************************
 *	函 数 名 : Tx_645BCTime
 *	函数功能 : 发送645广播对时命令
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : 孙宏伟
 *	时    间 : 2014年11月17日
 *	返 回 值 : void
 *	参数说明 : BYTE byType 0- 广播 1-带地址广播
**************************************************************/
void Tx_645BCTime(BYTE byType)
{
TTx *pTx=GetTx();
T645FmTx *pTxFm=(T645FmTx *)pTx->pBuf;
BYTE *pData=&pTxFm->byDataLen;
WORD wI;
TTime tNow;
WORD wExAddr=GetAddrEx();
DWORD dwAddr=GetAddr();

	if(byType == 0)
	{
		wExAddr		= 0x9999;
		dwAddr		= 0x99999999;
	}
	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	
	pTxFm->dwAddr	= dwAddr;
	pTxFm->wAddrEx	= wExAddr;
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x08;
	pTxFm->byDataLen= 0x06;
	pData++;
	GetTime(&tNow);
	pData[0] = Bin2Bcd(tNow.Sec)	+ 0x33;
	pData[1] = Bin2Bcd(tNow.Min)	+ 0x33;
	pData[2]= Bin2Bcd(tNow.Hour)+ 0x33;
	pData[3] = Bin2Bcd(tNow.Day)	+ 0x33;
	pData[4]= Bin2Bcd(tNow.Mon)	+ 0x33;
	pData[5]= Bin2Bcd((BYTE)(tNow.wYear%100)) + 0x33;
	pData[6] 	= CheckSum(&pTxFm->byS68,16);	
	pData[7]		= 0x16;
	pTx->dwWptr		= 22;
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_Fm645
//	函数功能 : 标准645规约召唤数据命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wCode
///////////////////////////////////////////////////////////////
void Tx_Fm645(WORD wCode)
{
TTx *pTx=GetTx();
T645FmTx *pTxFm=(T645FmTx *)pTx->pBuf;
BYTE *pBuf=(BYTE *)(pTxFm+1);
BYTE *pTmp=(BYTE *)pTxFm;
WORD wDrvID,wExAddr=GetAddrEx();
DWORD dwAddr=GetAddr();
BYTE byHDI,byLDI,byI;

	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	wDrvID			= GetDriveID();
	if(DRV_QINGDAO_645 == wDrvID)
	{
		dwAddr	   &= 0xffffff;
		dwAddr	   |= 0xA0000000;	
		wExAddr		= 0xA0A0;
	}
	if(DRV_TJ645	== wDrvID)
	{
		wExAddr     &= 0x00FF;
		wExAddr		|= 0xF100;
	}

	pTxFm->dwAddr	= DWX86(dwAddr);
	pTxFm->wAddrEx	= WX86(wExAddr);

	if((DRV_BJ645	== wDrvID)||(wDrvID == DRV_BJ645S))
	{
		pTmp+= 5;
		for(byI=0;byI<5;byI++)
		{	
			if(pTmp[5-byI])
				break;
			else
				pTmp[5-byI]	= 0xAA;	
		}
	}
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x01;
	pTxFm->byDataLen= 0x02;
	byHDI           = HIBYTE(wCode) + 0x33;
	byLDI           = LOBYTE(wCode) + 0x33;
	pTxFm->wDI		= WX86(MW(byHDI,byLDI));

	pBuf[0]			= CheckSum(&pTxFm->byS68,12);	 
	pBuf[1]			= 0x16;
	pTx->dwWptr		= 0x12;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Search645Frame
//	函数功能 : 标准645规约检索有效帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,
//				DWORD dwLen
///////////////////////////////////////////////////////////////
DWORD Search645Frame(HPARA hBuf,DWORD dwLen)
{
T645FmRx *pRxFm=(T645FmRx *)hBuf;
BYTE *pBuf=(BYTE *)(pRxFm+1);
BYTE *pBuf1=(BYTE *)hBuf;
DWORD dwAddr,dwFmLen,dwRc;
WORD wExAddr,wDrvID;
BYTE byNo;

	if(dwLen<MIN_RX645FM_SIZE)
		return FM_LESS;
	dwRc = SearchHead2(hBuf,dwLen,0,0x68,7,0x68);
	if(dwRc)
		return FM_ERR | dwRc;

	//检验帧长度是否合格
	dwFmLen = pRxFm->byDataLen + LEN_645FM_HEAD + LEN_645FM_TAIL;
	if(dwFmLen>=MAX_RX645FM_SIZE)
		return FM_ERR | 1;
	if(dwFmLen>dwLen)
		return FM_LESS;

	//检验结束字符是否存在
	if(pBuf[pRxFm->byDataLen-2+1] != 0x16 )
		return FM_ERR | dwFmLen;
	//判断传送方向
	if((pRxFm->byCtrl&0x80)==0)
		return FM_ERR | dwFmLen;
	//检验校验是否合格
	if(pBuf[pRxFm->byDataLen-2] != CheckSum(hBuf,pRxFm->byDataLen + LEN_645FM_HEAD))
		return FM_ERR | dwFmLen;
	wDrvID	= GetDriveID();
//..if((DRV_BJ645 == wDrvID)||(wDrvID == DRV_BJ645S))
	{
		for(byNo=1;byNo<7;byNo++)
		{
			if(pBuf1[byNo]>0xA0)
				pBuf1[byNo] = 0;
		}//beijin
	}
	//检查地址是否在合格
	dwAddr	= DWX86(pRxFm->dwAddr);	
	wExAddr = WX86(pRxFm->wAddrEx);
	if(DRV_QINGDAO_645 == wDrvID)
	{
		dwAddr	   &= 0xffffff;
		wExAddr		= 0;
	}
	if(DRV_TJ645	== wDrvID)
		wExAddr     &= 0x00FF;

	if(!SwitchToExAddr(dwAddr,wExAddr))
		return FM_ERR | dwFmLen;
	//设置表地址应答
	if(pRxFm->byCtrl == 0x8A)
	{
		tSetAdd.byResult = 2;
		tSetAdd.byCount  = 0;
	}
	return FM_OK | dwLen;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DD645
//	函数功能 : 标准645电度数据接收处理
//	处理过程 : 
//	备    注 : 3位小数点(0.001kWh)
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_DD645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-2)/4);
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD  wDrvID = GetDriveID();
DWORD dwDD;
	if(DRV_TJ645 == wDrvID)
		pBuf += 3;
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		//将BCD转化为二进制
		dwDD = MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD);
		if(wDrvID != 25)//科陆645规约电能为3位小数点
			dwDD *= 10;
		//保存电度
		WriteDD(byNo+wNo,dwDD);
		//指向下一数据块
		pBuf += 4;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_VC645
//	函数功能 : 标准645规约电压电流接收处理
//	处理过程 : 
//	备    注 : 电压(0.01V)/电流(0.001A)
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_VC645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wVC,wCoft=100;

	if(wNo > 2)
		wCoft	= 10;
	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{
		//将BCD转化为二进制
		wVC = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if((wNo<3)&&(wVC>0x600))//华立645电压1位小数
			wVC>>=4;
		wVC = WBcd2Bin(wVC)*wCoft;
		//保存电压或电流
		WriteYC(byNo+wNo,wVC);
		//指向下一数据块
		pBuf += 2;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PA645
//	函数功能 : 标准645规约有功功率接收处理
//	处理过程 : 
//	备    注 : 0.0001kW
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PA645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/3);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData		= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData		= DWBcd2Bin(dwData);
		//保存功率
		WriteYC(byNo+wNo+6,dwData);
		//指向下一数据块
		pBuf += 3;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PR645
//	函数功能 : 标准645规约无功功率接收处理
//	处理过程 : 
//	备    注 : 0.0001kvar
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PR645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData = WBcd2Bin((WORD)dwData)*100;
		//保存功率
		WriteYC(byNo+wNo+10,dwData);
		//指向下一数据块
		pBuf += 2;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PE645
//	函数功能 : 标准645规约功率因素接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PE645(WORD wNo)
{
T645FmRx *pRxFm=(T645FmRx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-2)/2);
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wPEVal;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		wPEVal = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		wPEVal = WBcd2Bin(wPEVal);
		//保存功率因素
		WriteYC(byNo+wNo+14,wPEVal*10);
		//指向下一数据块
		pBuf += 2;
	}
}



