 #include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN01.h"
#include "GB2008.h"
#include "GB2008Funs.h"
//处理AFN01请求
void DealAfn01( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
TGB2008	*p = (TGB2008*)GethApp();
BYTE num=0;
//上行报文组装使用的变量
GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
GB28_DATA_SHELL_BASE shBaseUp; 

DATA_TYPE_AFN00_UNION dtUnionUp;
BOOL bDealResult = FALSE;
Fn_TYPE ft;
BYTE byErrType, byErrData[16];
	CHECKPTR0( p );
	CHECKPTR0( pAfnBaseDwn );
	if ( GB28CheckPassWord( pAfnBaseDwn, PW(pAfnBaseDwn)->szPW, &byErrType, byErrData ) ) 
	{//密码正确
		ft = GetFnType(&pAfnBaseDwn->pFrame->dataUnitID);
		switch( ft )
		{
		case FT_F1://硬件初始化	
			while(num<5)
			{
				MySleep(1000);
				num++;
			}
			bDealResult = TRUE;
			p->bResetSystem = BIT0;
			break;
		case FT_F2: //数据区初始化
			InitFKData();
			sys_AddSta(1,1);			
			while(num<5)
			{
				MySleep(1000);
				num++;
			}
			p->bResetSystem = BIT0;
			bDealResult = TRUE;
			break;
		case FT_F3://参数（除与系统主站通信有关的）及全体数据区初始化
			InitFKData();
			InitPara(FT_F3);
			sys_AddSta(1,1);
			WriteMPCfgs();
			while(num<5)
			{
				MySleep(1000);
				num++;
			}
			p->bResetSystem = BIT0;
			bDealResult = TRUE;
			break;
		case FT_F4: //参数及全体数据区初始化
			InitFKData();
			InitPara(FT_F4);
			sys_AddSta(1,1);			
			WriteMPCfgs();
			while(num<5)
			{
				MySleep(1000);
				num++;
			}
			p->bResetSystem = BIT0;
			bDealResult = TRUE;
			break;
		case FT_F246:  //140722 wbw 车间调试专用 add
			InitFKData();
			bDealResult = TRUE;
			break;
		case FT_F247: //140722 wbw 车间调试专用 add
			InitFKData();			
			InitPara(FT_F4);
			InitPara(FT_F3);  //140809 wbw 参数初始化F4可能改掉F3
			bDealResult = TRUE;
			break;
		case FT_F248: ////140722 wbw 车间清电量和需量 add 
			if (!ClearEnergy())
				break;
			if (!ClearMaxDemand())
				break;
			while(num<2)
			{
				MySleep(500);
				num++;
			}
			bDealResult = TRUE;
			break;
		default: //F4~F248 备用
			Trace( "未知Fn处理，AFN01 F%d", GetFnType(&pAfnBaseDwn->pFrame->dataUnitID) );
			break;
		}
		
	}
	if ( (pAfnBaseDwn->pFrame->dataHead.bySEQ&CON) == 0 ) 
	{//无需确认
		p->bResetSystem |= BIT1|BIT2;
		return;
	}
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) ) 
	{
		if ( bDealResult ) 
		{//全部确认
			p->bResetSystem |= BIT1;			
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else
		{//全部否认
			if( byErrType==1 || byErrType==2 || byErrType==3 )
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_00, FT_F4 );
				dtUnionUp.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
				dtUnionUp.pAfn00F4->byErrType = byErrType;
				memcpy( dtUnionUp.pAfn00F4->byErrData,  byErrData, sizeof(byErrData) );
				MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
			}
			else
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			}
		}

		AddEC( pAfnBaseDwn, &shBaseUp );
		AddTp( pAfnBaseDwn, &shBaseUp );
		AddTail( pAfnBaseDwn, &shBaseUp );
		p->bResetSystem |= BIT2;
	#if(MOS_LINUX)
		if( p->bResetSystem == 0x07 )
			sync(); 
	#endif
	}
}
#endif //#if(MD_GB2008==YES)
