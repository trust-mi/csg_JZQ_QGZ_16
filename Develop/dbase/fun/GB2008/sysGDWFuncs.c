///////////////////////////////////////////////////////////////
//	文 件 名 :sysGDWFuncs.c
//	文件功能 :国网遥信处理
//	作    者 : jiangjy
//	创建时间 : 2015年4月7日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
TSysData *gpSysData;
const BYTE YXMask[MAX_YX_INPUT]={BIT6,BIT1,BIT5,BIT0,BIT3};

static void YX_Collect(BYTE byStatus)
{
TYx *pYx=pRI->Yx;
BYTE byNo,byTmp;
TSysCfg *pSysCfg=&gSysCfg; 
BYTE YXOffset[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,(1<<(YX_DOOR-1))};

	for(byNo=0;byNo<MAX_YX_INPUT;byNo++,pYx++)
	{
		if((pSysCfg->byFlag_YXValid & YXOffset[byNo]) == 0)
			continue;
		byTmp	= byStatus&YXMask[byNo];
		if(pYx->byOldStatus != byTmp)
		{
			if(pYx->dwTM >= 300)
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

void sysYXDaemon(void)
{//调用的频率决定事件识别高低(100ms)
TSysData *p=gpSysData;					//标志	
TSysCfg *pSysCfg=&gSysCfg;				//配置
BYTE byStatus,byBWStatus,byNo,byMask=0xff;   
BYTE YXOffset2[MAX_YX_INPUT]={BIT0,BIT1,BIT2,BIT3,(1<<(YX_DOOR-1))};

#if(MD_GB2008)
	byMask		= pSysCfg->byFlag_YXValid;
#endif
	byStatus	= ioReadb(OFFT_YX);	

	YX_Collect(byStatus);
	p->byYXStatus= (pRI->byYXStatus^0xFF)^pSysCfg->byFlag_YXType;	//byYXStatus 遥信当前状态 
	byStatus		= pRI->byYXBWStatus&byMask;						//byYXBWStatus 遥信变位状态
	if( byMask == 0 )
		p->byYXStatus = 0;
	if( byStatus == 0 )
		return;
	//发生了状态改变
	pRI->byYXBWStatus	= 0;
	byBWStatus	= byStatus;
	for(byNo=0;byNo<MAX_YX_INPUT;byNo++)			
	{
		if(byBWStatus & YXOffset2[byNo])
		{//写遥信变位事件
		#if(MD_GB2008)	
			DWORD Para[3];
			Para[0]	= indw(MREG_Y2KSECS);
			Para[1]	= YXOffset2[byNo];
			Para[2]	= (p->byYXStatus & pSysCfg->byFlag_YXValid);
			if(p->byYXStatus & YXOffset2[byNo])
				WriteEvent(4,ON,Para,3);
			else
				WriteEvent(4,OFF,Para,3);
		#endif
		}
	}
}

/**************************************************************
 *	函 数 名 : sys_GetStatusInfo
 *	函数功能 : 获取终端一些状态信息
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月4日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD dwNo,
 //				0--遥控跳闸输出状态
//				3--遥信当前状态
//				4--遥信变位状态
**************************************************************/
DWORD sys_GetStatusInfo(DWORD dwNo) 	
{
BYTE byStatus=0;
BYTE byMask=0xFF;

	byMask		= gSysCfg.byFlag_YXValid;
	if(dwNo == 0)
	{
		return 0;
	}
	else if(dwNo == 1)
	{
		return 0;//.(DWORD)ykJumpStatus(1);
	}
	else if(dwNo == 2)
	{
		return 0;//.(DWORD)ykJumpStatus(2);
	}
	else if(dwNo == 3)
	{
		return (DWORD)(gpSysData->byYXStatus & byMask);
	}	
	else if(dwNo == 4)
	{
		byStatus	= pRI->byYXBWStatus2;
		pRI->byYXBWStatus2	= 0;
		return (DWORD)(byStatus&byMask);
	}
	return 0;
}
#endif
