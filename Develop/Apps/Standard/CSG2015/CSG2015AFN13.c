///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN13.c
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
#include "CSG2015AFN13.h"
const TDI2Size afn13DI2Size[] = {												
	{0xE2000001,sizeof(TCSG_E2000001)},
	{0xE2000002,sizeof(TCSG_E2000002)},
	{0xE2000003,sizeof(TCSG_E2000003)},
	{0xE2000004,sizeof(TCSG_E2000004)},
	{0xE2000005,sizeof(TCSG_E2000005)},
	{0xE2000006,sizeof(TCSG_E2000006)},
	{0xE2000007,sizeof(TCSG_E2000007)},
	{0xE2000008,sizeof(TCSG_E2000008)},
	{0xE2000009,sizeof(TCSG_E2000009)},
	{0xE200000A,sizeof(TCSG_E200000A)},
	{0xE200000B,sizeof(TCSG_E200000B)},
	{0xE200000C,sizeof(TCSG_E200000C)},
	{0xE200000D,sizeof(TCSG_E200000D)},
	{0xE200000E,sizeof(TCSG_E200000E)},
	{0xE200000F,sizeof(TCSG_E200000F)},
	{0xE2000010,sizeof(TCSG_E2000010)},
	{0xE2000011,sizeof(TCSG_E2000011)},
	{0xE2000012,sizeof(TCSG_E2000012)},
	{0xE2000013,sizeof(TCSG_E2000013)},
	{0xE2000014,sizeof(TCSG_E2000014)},
	{0xE2000015,sizeof(TCSG_E2000015)},
	{0xE2000016,sizeof(TCSG_E2000016)},
	{0xE2000017,sizeof(TCSG_E2000017)},
	{0xE2000018,sizeof(TCSG_E2000018)},
	{0xE2000019,sizeof(TCSG_E2000019)},
	{0xE200001A,sizeof(TCSG_E200001A)},
	{0xE200001B,sizeof(TCSG_E200001B)},
	{0xE200001C,sizeof(TCSG_E200001C)},
	{0xE200001D,sizeof(TCSG_E200001D)},
	{0xE200001E,sizeof(TCSG_E200001E)},
	{0xE200001F,sizeof(TCSG_E200001F)},
	{0xE2000020,sizeof(TCSG_E2000020)},
	{0xE2000021,sizeof(TCSG_E2000021)},
	{0xE2000022,sizeof(TCSG_E2000022)},
	{0xE2000023,sizeof(TCSG_E2000023)},
	{0xE2000024,sizeof(TCSG_E2000024)},
	{0xE2000025,sizeof(TCSG_E2000025)},
	{0xE2000026,sizeof(TCSG_E2000026)},
	{0xE2000027,sizeof(TCSG_E2000027)},
	{0xE2000028,sizeof(TCSG_E2000028)},
	{0xE2000029,sizeof(TCSG_E2000029)},
	{0xE200002A,sizeof(TCSG_E200002A)},
	{0xE200002B,sizeof(TCSG_E200002B)},
	{0xE200002C,sizeof(TCSG_E200002C)},
	{0xE200002D,sizeof(TCSG_E200002D)},
	{0xE200002E,sizeof(TCSG_E200002E)},
	{0xE200002F,sizeof(TCSG_E200002F)},
	{0xE2000030,sizeof(TCSG_E2000030)},
	{0xE2000031,sizeof(TCSG_E2000031)},
	{0xE2000032,sizeof(TCSG_E2000032)},
	{0xE2000033,sizeof(TCSG_E2000033)},
	{0xE2000034,sizeof(TCSG_E2000034)},
	{0xE2000035,sizeof(TCSG_E2000035)},
	{0xE2000036,sizeof(TCSG_E2000036)},
	{0xE2000037,sizeof(TCSG_E2000037)},
	{0xE2000038,sizeof(TCSG_E2000038)},
	{0xE2000039,sizeof(TCSG_E2000039)},
	{0xE200003A,sizeof(TCSG_E200003A)},
	{0xE200003B,sizeof(TCSG_E200003B)},
	{0xE200003C,sizeof(TCSG_E200003C)},
	{0xE200003D,sizeof(TCSG_E200003D)},
	{0xE200003E,sizeof(TCSG_E200003E)},
	{0xE200003F,sizeof(TCSG_E200003F)},
	{0xE2000040,sizeof(TCSG_E2000040)},
	{0xE2000041,sizeof(TCSG_E2000041)},
	{0xE2000042,sizeof(TCSG_E2000042)},
	{0xE2000043,sizeof(TCSG_E2000043)},
	{0xE2000044,sizeof(TCSG_E2000044)},
	{0xE2000045,sizeof(TCSG_E2000045)},
	{0xE2000046,sizeof(TCSG_E2000046)},
	{0xE2000047,sizeof(TCSG_E2000047)},
	{0xE2000048,sizeof(TCSG_E2000048)},
	{0xE2000049,sizeof(TCSG_E2000049)},
	{0xE200004A,sizeof(TCSG_E200004A)},
	{0xE200004B,sizeof(TCSG_E200004B)},
	{0xE200004C,VAR_PARA(sizeof(TCSG_E200004C)-1)},
	{0xE200004D,sizeof(TCSG_E200004D)},
	{0xE200004E,sizeof(TCSG_E200004E)},
#if(MD_LPK101)

	{0xE2000050,sizeof(TCSG_E2000050)},
	{0xE20010FF,DI_SETS(0,0x1,0x4F)},
	{0xE200FFFF,DI_SETS(1,0x1,0x4F)},					//前面有个数据集所以跳跃1.
#else
	{0xE20010FF,DI_SETS(0,0x1,0x4E)},
	{0xE200FFFF,DI_SETS(1,0x1,0x4E)},					//前面有个数据集所以跳跃1.
#endif
	{UNLIGAL_DI,0}
};
DWORD GetAfn13DISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	if (NULL == pShBase)
	{
		return (DWORD)(GetDISize(afn13DI2Size,dwDI)+((dwDI == 0xE200004C)?20*sizeof(TSMeter):0));		//最大化需求
	}
	 return (DWORD)(GetDISize(afn13DI2Size,dwDI)+((dwDI == 0xE200004C)?GetAttachSize():0));		//获得变长部分长度
}

void MoveNextAfn13( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn13DISize( pShBase, dwDI) );
}

void DealAfn13(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
TCsgAlm	tmpAlm;												//事件暂时存储
TCSG_DateTimeYYMDHM *pDTStart,*pDTEnd;						//开始、结束时间
TTime		   tStart,tEnd;								//开始、结束系统时间
DWORD		   dwStartSec,dwEndSec;
BYTE byI,byDISetsCnt;
WORD wMPCnt,wPn,wDIInc;			
TCSG_DATA_UNIT_ID tmpDUId;									//存储的临时的测量点信息和数据标识
TDI2Size		  *pFirstTD2Size;								//用于判断的DI
DWORD			  dwCurDI;									//加上数据集子项后的DI
BYTE			  byAlmCnt = 0,byA;							//告警记录个数，告警循环变变量
BYTE			  byCalDCnt = 0,byErrCnt = 0;						//招测的数据项个数和无对应数据项数据项个数
		 
	//CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_13 ))
	{
		return;	
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_13, pAfnBaseDwn ) )
	{
		
		do 
		{		
			tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);						
			if( GetRealDIandCnt(afn13DI2Size, tmpDUId.dwDI,&pFirstTD2Size,&byDISetsCnt,&wDIInc )&&		//获取实际的DI和当前数据标识集合中的DI个数用于循环解析		
				(0!=(wMPCnt=(WORD)GetCurpns(&shBaseDwn,p->pnArray))))								//获取测量点个数
			{	
				byCalDCnt++;
				if(!MoveNext( &shBaseDwn, ATE_UNIT_ID, 0 ))
				{//下行帧滚动
					goto ENDWHILE;
				}
				pDTStart = (TCSG_DateTimeYYMDHM*)Data(&shBaseDwn);
				CSG_DTToTimeYYMDHm(pDTStart,&tStart,TD12);
				MoveNext(&shBaseDwn,ATE_DTIME,0);
				dwStartSec = Time2Sec(&tStart);
				pDTEnd = (TCSG_DateTimeYYMDHM*)Data(&shBaseDwn);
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
				byAlmCnt = (BYTE)csgGetAlmNum((WORD)(tmpDUId.dwDI&0xFFFF),&tStart,&tEnd);
				if (byAlmCnt == 0)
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
						dwCurDI = pFirstTD2Size[byI].dwDI;

						for (byA = 0; byA < byAlmCnt; byA++)
						{
							if (csgReadAlm(p->pnArray[wPn],(WORD)(dwCurDI&0xFFFF),&tStart,byA,&tmpAlm))

							{//有数据就填充
								AddUnitID( pAfnBaseDwn, &shBaseUp,dwCurDI, p->pnArray[wPn],  GetAfn13DISize(NULL,dwCurDI));
								MoveNext( &shBaseUp, ATE_UNIT_ID, 0 );
								switch(dwCurDI)
								{
								case 0xE200004C:			//变长部分
									Alm2Buf(&tmpAlm,(BYTE*)Data(&shBaseUp));
									//.GetAttachSize(tmpAlm.Ard.Ard22.wNum*sizeof(TSMeter));
									break;
								default:
									Alm2Buf(&tmpAlm,(BYTE*)Data(&shBaseUp));
									break;
								}//switch
								MoveNext( &shBaseUp, AT_AFN_13, dwCurDI );//上行帧滚动
								AlmACDSet(0x00);
							}
						}//for(byA)
						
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
	}//if(SmockWriteAFNup)	
}
#endif
