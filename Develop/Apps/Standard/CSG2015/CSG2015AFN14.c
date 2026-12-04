///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN14.c
//	文件功能 :级联控制
//	作    者 : jiangjy
//	创建时间 : 2015年5月27日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)

static void MakeJLAckFram(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn,DWORD dwDI,BYTE *pBuf,BYTE byLen)
{
TTx *pTx=(TTx *)GetTx();
TCSG_EXCEPT_TAIL *pFram=(TCSG_EXCEPT_TAIL *)pTx->pBuf;
BYTE byFmLen=16;
BYTE *pBuf2=&pFram->_byDataStartAddr;

	pFram->Head.byStart_1	= 0x68;
	pFram->Head.byStart_2	= 0x68;
	pFram->Ctrl.byCtrl		= (8|CTRL_DIR);
	memcpy(&pFram->Addr,&pAfnBaseDwn->pFrame->Addr,sizeof(TCSG_AddrField));	
	pFram->dataUnitID.byDA1	= 0;
	pFram->dataUnitID.byDA2	= 0;
	pFram->dataUnitID.dwDI	= dwDI;

	pFram->dataHead.byAFN	= AT_AFN_14;
	pFram->dataHead.bySeq	= (BYTE)((pAfnBaseDwn->pFrame->dataHead.bySeq&0x0F) | 0x60);
	
	if(byLen)
	{
		memcpy(&pFram->_byDataStartAddr,pBuf,byLen);
		byFmLen	+= byLen;
		pBuf2	+= byLen;
	}
	pFram->Head.wFmLen_1	= byFmLen;
	pFram->Head.wFmLen_2	= byFmLen;
	pBuf2[0]				= CheckSum(&pFram->Ctrl.byCtrl,byFmLen);
	pBuf2[1]				= 0x16;
	pTx->dwRptr				= 0;
	pTx->dwWptr				= byFmLen+8;
}

void DealAfn14(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG2015	*p = (TCSG2015*)GethApp();
TAckFMInfo	*pAckInfo;
TCSGTxCtrl	*pTxAckCtrl;
TCSG_DATA_UNIT_ID tmpDUId;	//存储的临时的测量点信息和数据标识
BYTE byTmp=0xFF;
DWORD dwDD,dwTmp;
BYTE *pBuf;
TTime theTime;
BYTE buf[8];


	CHECKPTR0( p );	
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_13 ))
	{
		return;	
	}
	tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);
	if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
	{//下行帧滚动
		return;
	}
	switch(tmpDUId.dwDI)
	{
	case 0xE0000A30: //轮询 55H有主动上报 ，FFH无主动上报
		if(IsUpComm(pAfnBaseDwn))
		{//上行(主终端收到的报文)
			byTmp	= *(BYTE*)Data(&shBaseDwn);
			if(byTmp == 0xFF)//从终端没有后续上报了，召唤电量数据
				CSGJL_SetMStep(CSG_JL_DDCALL);
			else//下一步继续发传输控制
				CSGJL_SetMStep(CSG_JL_NEED_SEND_CTRL
								|CSG_JL_AREADY_UP);
		}
		else
		{//从终端（判断有无主动上报）
			if(HaveAutoUp(p))
			{
				byTmp	= 0x55;
				p->byJLFramType	= 1;				
				MakeJLAckFram(pAfnBaseDwn,0xE0000A30,&byTmp,1);	
			}
			else
			{	
				p->byJLFramType	= 0;
				MakeJLAckFram(pAfnBaseDwn,0xE0000A30,&byTmp,1);	
			}				
		}
		break;
	case 0xE0000A31: //传输控制(只有从终端能接收)
		if(IsDwnComm(pAfnBaseDwn))		
		{//从终端收到来自主终端的问询			
			if(p->byJLFramType == 0)
			{
				pAckInfo	= &p->AckInfo;
				pTxAckCtrl	= pAckInfo->pTxCtrl;
				if(pTxAckCtrl->byRIndex == pTxAckCtrl->byWIndex)
					MakeJLAckFram(pAfnBaseDwn,0xE0000A32,&byTmp,1);	
			}
			else
			{//主动上报
				if (TR_CAN_SEND == csgCheckTxUpFM())
				{
					if(!CheckAlmAndTask(p))
					{
						MakeJLAckFram(pAfnBaseDwn,0xE0000A32,&byTmp,1);	
						p->byJLFramType	= 0;
					}
					else
					{//立即填充缓冲区。
						csgCheckTxUpFM();
					}
				}				
			}			
		}
		break;
	case 0xE0000A32: //回复传输控制命令（无后续数据帧(只有主终端能收到)）
		if(IsUpComm(pAfnBaseDwn))
		{//主终端来自从终端的应答（级联口收到的）,根据应答中有无后续数据，确定是否切到下一终端
			if(CSGJL_GetTxNext())//主站直接召唤
			{
				CSGJL_SetMTxNext(0);
			}
			else if((CSGJL_GetMStep()&0x3F)== CSG_JL_NEED_SEND_CTRL)//从终端主动上报
			{
				CSGJL_SetMStep(CSG_JL_DDCALL);
			}
		}
		break;
	case 0xE0000A33: //抄读终端台区总电量
		if(IsUpComm(pAfnBaseDwn))
		{
			pBuf	= (BYTE *)Data(&shBaseDwn);
			dwTmp	= MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
			pBuf	+= 4;
			if(dwTmp == 0x05060100)
				dwTmp	= 0;
			else
				dwTmp	= 0xFF;
			dwDD	= MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
			dwDD	= DWBcd2Bin(dwDD)*10;
			mpWriteDayCI(1,0,dwTmp,dwDD);
		}
		else
		{
			GetTime(&theTime);
			if(!mpReadDData(0,MTP_CI,&theTime,0,&dwDD))
			{
				dwDD = 0xFFFFFFFF;
			}
			dwTmp = 0x05060100;
			memcpy(buf,&dwTmp,sizeof(DWORD));
			memcpy(buf+4,&dwDD,sizeof(DWORD));
			MakeJLAckFram(pAfnBaseDwn,0xE0000A33,buf,8);
		}
		break;
	}
}
#endif
