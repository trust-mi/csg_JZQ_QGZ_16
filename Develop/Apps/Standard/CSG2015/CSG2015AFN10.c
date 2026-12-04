///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN10.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
extern BOOL TransparentBuf(BYTE *pTxBuf,BYTE byTxLen,DWORD dwTimeOut,BYTE **pRxBuf,BYTE *pRxLen);
void MoveNextAfn10up( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	if(dwDI == 0xE3020001)
	{
		TCSG_E3020001up *pUp=(TCSG_E3020001up *)pShBase->_pCursor;
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_E3020001up)-1+pUp->byRMessageLen); 
	}	
}

void MoveNextAfn10dwn( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	if(dwDI == 0xE3020001)
	{
		TCSG_E3020001dwn *pDwn=(TCSG_E3020001dwn *)pShBase->_pCursor;
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_E3020001dwn)-1+pDwn->byRMessageLen); 
	}	
	else
		pShBase->_pCursor = (void*)((DWORD)pShBase->_pCursor+4); 
}
 
void DealAfn10(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
TCSG_POINT   afn10Pointdwn;
TCSG_E3020001up *pUp;
TCSG_DATA_UNIT_ID tmpDUId;//存储的临时的测量点信息和数据标识
TCommCfg comConfig;
TTx JLTx;
TRx *pJLRx=NULLP;
BYTE *pRec;	
BYTE byRxLen=0;
BOOL bRes;

	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_10 ))
	{
		return;	
	}	
	if (WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_10, pAfnBaseDwn ))
	{//组上行帧
		tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);
		if(!MoveNext(&shBaseDwn,ATE_UNIT_ID,0))
		{
			AllDeny(&shBaseUp);
			return;
		}
		//最大化配置检测
		AddUnitID(pAfnBaseDwn, &shBaseUp,tmpDUId.dwDI,0,sizeof(TCSG_E3020001up)+255);				
		MoveNext(&shBaseUp,ATE_UNIT_ID,0);
		if(tmpDUId.dwDI == 0xE3020001)
		{//中继命令
			afn10Pointdwn.pDIE3020001dwn = (TCSG_E3020001dwn*)Data(&shBaseDwn);
			memset(&comConfig,0,sizeof(TCommCfg));
			comConfig.byCharSize = afn10Pointdwn.pDIE3020001dwn->byDataBits;
			comConfig.dwComBaud	= (DWORD)(afn10Pointdwn.pDIE3020001dwn->byBudNum*300);
			if(comConfig.dwComBaud == 0)
				comConfig.dwComBaud	= 2400;
			comConfig.dwMaxRxTimeOut = (DWORD)(afn10Pointdwn.pDIE3020001dwn->byTimeout*1000);
			comConfig.dwFlags |= (afn10Pointdwn.pDIE3020001dwn->byStopBits==1)?0x80:0x40;	
			if (afn10Pointdwn.pDIE3020001dwn->byCsType)
				comConfig.dwFlags |= (afn10Pointdwn.pDIE3020001dwn->byCsType==2)?0x10:0x20;

			if (afn10Pointdwn.pDIE3020001dwn->byPortNo <= 0x1E)							//485端口
			{
				comConfig.byPhyNo = (BYTE)(afn10Pointdwn.pDIE3020001dwn->byPortNo+1);	//修正为实际物理端口														
				JLTx.dwRptr = 0;
				JLTx.dwWptr = afn10Pointdwn.pDIE3020001dwn->byRMessageLen;
				JLTx.dwSize = afn10Pointdwn.pDIE3020001dwn->byRMessageLen;
				JLTx.pBuf	= &afn10Pointdwn.pDIE3020001dwn->byContent;
				if(jlWrite(&comConfig,&JLTx))
				{
					pJLRx = pGetJLRx();
					byRxLen	= (BYTE)pJLRx->dwWptr;
					pRec = pJLRx->pBuf;	
				}
				else
					byRxLen	= 0;
			}
			else if (afn10Pointdwn.pDIE3020001dwn->byPortNo <= 0x20)					//载波通道、无线通道
			{
#if(MT_MODULE == MT_DF6203_JZQ)
				bRes = TransparentBuf(&afn10Pointdwn.pDIE3020001dwn->byContent,afn10Pointdwn.pDIE3020001dwn->byRMessageLen,
					afn10Pointdwn.pDIE3020001dwn->byTimeout*1000,&pRec,&byRxLen);
				if (bRes == FALSE)
					byRxLen = 0;
#else
				byRxLen	= 0;				
#endif
			}
			else
				byRxLen	= 0;															//其他通道无法透传

			pUp	= (TCSG_E3020001up *)Data(&shBaseUp);
			pUp->byRelayType = afn10Pointdwn.pDIE3020001dwn->byRelayType;
			pUp->byRMessageLen = byRxLen;
			if(byRxLen)
				memcpy(&pUp->byContent,pRec,byRxLen);
			MoveNext(&shBaseUp,AT_AFN_10,0xE3020001);
			//加尾即可
			AddTail( pAfnBaseDwn, &shBaseUp );
		}
		else //无法识别的DI
			AllDeny(&shBaseUp);
	}
}
#endif
