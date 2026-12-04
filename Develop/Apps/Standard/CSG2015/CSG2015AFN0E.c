
///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0E.c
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
#include "CSG2015AFN0E.h"
const TDI2Size afn0EDI2Size[] = {										//对于变长部分，需要减去多余的作为存储头的部分
	{0xE2010001,VAR_PARA(sizeof(TCSG_E2010001)-1)},
	{0xE2010002,sizeof(TCSG_E2010002)},
	{0xE2010003,sizeof(TCSG_E2010003)},
	{0xE2010004,sizeof(TCSG_E2010004)},
	{0xE2010005,sizeof(TCSG_E2010005)},
	{0xE2010006,sizeof(TCSG_E2010006)},
	{0xE2010007,sizeof(TCSG_E2010007)},
	{0xE2010008,sizeof(TCSG_E2010008)},
	{0xE2010009,sizeof(TCSG_E2010009)},
	{0xE201000A,sizeof(TCSG_E201000A)},
	{0xE201000B,sizeof(TCSG_E201000B)},
	{0xE201000C,sizeof(TCSG_E201000C)},
	{0xE201000D,sizeof(TCSG_E201000D)},
	{0xE201000E,sizeof(TCSG_E201000E)},
	{0xE201000F,sizeof(TCSG_E201000F)},
	{0xE2010010,sizeof(TCSG_E2010010)},
	{0xE2010011,sizeof(TCSG_E2010011)},
	{0xE2010012,sizeof(TCSG_E2010012)},
	{0xE2010013,sizeof(TCSG_E2010013)},
	{0xE2010014,VAR_PARA(sizeof(TCSG_E2010014)-4)},	
	{0xE2010015,sizeof(TCSG_E2010015)},
	{0xE20100FF,DI_SETS(0,0x01,0x15)},
	{UNLIGAL_DI,0}
};

DWORD GetAfn0EDISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR( pShBase, 0);

	if(dwDI!=0xE2010001&&
		dwDI!=0XE2010014)
	{
		return GetDISize(afn0EDI2Size,dwDI);
	}
	if(NULL == pShBase)
	{//获取最大空间作为判定
		return	(GetDISize(afn0EDI2Size,dwDI)+256);
	}
	else
	{//作为偏移这个值必须准确
		return (GetDISize(afn0EDI2Size,dwDI)+GetAttachSize()) ;
	}
}

void MoveNextAfn0EUp( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn0EDISize( pShBase, dwDI) );
}

void DealAfn0E(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
TCsgEvent	tmpEvent;					//事件暂时存储
TCSG_DateTimeYYMDHM *pDTStart,*pDTEnd;	//开始、结束时间
TTime		   tStart,tEnd;				//开始、结束系统时间
DWORD		   dwStartSec,dwEndSec;
BYTE byI,byDISetsCnt;
WORD wMPCnt,wPn,wDIInc;			
TCSG_DATA_UNIT_ID tmpDUId;				//存储的临时的测量点信息和数据标识
TDI2Size		  *pFirstTD2Size;
DWORD			  dwCurDI;				//加上数据集子项后的DI
BYTE			  byEventCnt = 0,byE;	//时间记录个数，时间循环变量
BYTE			  byCalDCnt = 0,byErrCnt = 0;//招测的数据项个数和无对应数据项数据项个数
	 
	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0E ))
	{
		return;	
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0E, pAfnBaseDwn ) )
	{
		do 
		{		
			tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);						
			//获取实际的DI和当前数据标识集合中的DI个数用于循环解析		
			if( GetRealDIandCnt(afn0EDI2Size, tmpDUId.dwDI,&pFirstTD2Size,&byDISetsCnt,&wDIInc )
				&&(0!=(wMPCnt=(WORD)GetCurpns(&shBaseDwn,p->pnArray))))//获取测量点个数
			{	
				byCalDCnt++;
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					goto ENDWHILE;
				} 
				pDTStart= (TCSG_DateTimeYYMDHM*)Data(&shBaseDwn);
				CSG_DTToTimeYYMDHm(pDTStart,&tStart,TD12);
				MoveNext(&shBaseDwn,ATE_DTIME,0);
				dwStartSec = Time2Sec(&tStart);
				pDTEnd	= (TCSG_DateTimeYYMDHM*)Data(&shBaseDwn);
				CSG_DTToTimeYYMDHm(pDTEnd,&tEnd,TD12);
				MoveNext(&shBaseDwn,ATE_DTIME,0);
				dwEndSec = Time2Sec(&tEnd);
				if(dwStartSec >= dwEndSec)
				{//两个时间相同
					if(!EventAlmErrProc(&shBaseUp,&shBaseDwn,&byCalDCnt,&byErrCnt))
					{
						return;
					}
					continue;
				}
				if (0 == (byEventCnt = (BYTE)csgGetEventNum((BYTE)(tmpDUId.dwDI&0xff),&tStart,&tEnd)))
				{
					if(!EventAlmErrProc(&shBaseUp,&shBaseDwn,&byCalDCnt,&byErrCnt))
					{
						return;
					}
					continue;
				}
				for(wPn = 0 ; wPn < wMPCnt; wPn++)
				{
					for (byI = 0 ; byI < byDISetsCnt; byI++)
					{

						for (byE = 0; byE < byEventCnt; byE++)
						{//获取实际的DI值
							dwCurDI = pFirstTD2Size[byI].dwDI;
							AddUnitID( pAfnBaseDwn, &shBaseUp,dwCurDI, p->pnArray[wPn],  GetAfn13DISize(NULL,dwCurDI));
							MoveNext( &shBaseUp, ATE_UNIT_ID, 0 );
							if(csgReadEvent(p->pnArray[wPn],(BYTE)(tmpDUId.dwDI&0xff),&tStart,byE,&tmpEvent))
							{
								switch(dwCurDI)
								{
								case 0xE2010001:
									{
										Event2Buf(&tmpEvent,(BYTE*)Data(&shBaseUp));
										SetAttachSize(tmpEvent.ERD.ERD1.byBufLen);								//设置变长部分长度
									}
									break;
								case 0xE2010014:
									{
										Event2Buf(&tmpEvent,(BYTE*)Data(&shBaseUp));
										SetAttachSize(tmpEvent.ERD.ERD8.byDINum*sizeof(DWORD));
									}
									break;
								case 0xE2010002:
								case 0xE2010003:
								case 0xE2010004:
								case 0xE2010005:
								case 0xE2010006:
								case 0xE2010007:
								case 0xE2010008:
								case 0xE2010009:
								case 0xE201000A:
								case 0xE201000B:
								case 0xE201000C:
								case 0xE201000D:
								case 0xE201000E:
								case 0xE201000F:
								case 0xE2010010:
								case 0xE2010011:
								case 0xE2010012:
								case 0xE2010013:
								case 0xE2010015:
									{//都是一样的操作
										Event2Buf(&tmpEvent,(BYTE*)Data(&shBaseUp));
									}
								default:
									break;
								}//switch
								MoveNext( &shBaseUp, AT_AFN_0E, dwCurDI );//上行帧滚动
							}
							else
							{
								MovePrev(&shBaseUp,ATE_UNIT_ID,UNLIGAL_DI);
							}
						}//for(byE)
						
					}//for(byI)
				}//for(wPn);
				
			}//if(GetRealDIandCnt)
			else
			{//如果数据标识不存在
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					goto ENDWHILE;
				}
				continue;
			}

		} while (HaveData(&shBaseDwn));	
		//加尾即可
ENDWHILE:
		if (NoData(&shBaseUp))
		{
			AllDeny(&shBaseUp);
			return;
		}
		AddTail( pAfnBaseDwn, &shBaseUp );
		return;
ERROR_PROC:
		AllDeny(&shBaseUp);
	}//if(SmockWriteAFNup)
	
}

//返回真代表仍然有数据需要处理
//返回假则无数处理直接返回即可
BOOL EventAlmErrProc(TCSG_DATA_SHELL_BASE*pShBaseUp,
					   TCSG_DATA_SHELL_BASE*pShBaseDwn,
					   BYTE * pCalDCnt,
					   BYTE * pErrCnt
					   )
{
	(*pErrCnt)++;
	if(!HaveData(pShBaseDwn))
	{//无数据了
		if(*pCalDCnt == *pErrCnt)
		{//招测数据项和无数据项相等
			AllDeny(pShBaseUp);
			return FALSE;
		}
		//直接加尾
		AddTail(pShBaseDwn->_pFullFrame,pShBaseUp);
	}
	return TRUE;
}
#endif
