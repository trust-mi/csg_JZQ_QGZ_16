///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ViewRouter160X160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年8月25日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.8.25  zhj  增加一页实时显示路由模块工作状态，便于现场诊断
///////////////////////////////////////////////////////////////
#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);

extern BYTE gbyChip;
extern HPARA GetRouterInfo(void);

extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
void LcdRouterInfo(HPARA hPara)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	SetCanAutoClose(FALSE);  //zhj 2014.8.25
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnTimeOut	= StdTimeOut;  //zhj 2014.8.25
	SetWinStruct( p,g_wsTxt, ArraySize(g_wsTxt), 3 );  //zhj 2014.8.25
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
TRouterInfo *pRout = (TRouterInfo*)GetRouterInfo();
int nInd=0;
static BYTE byCnt;

    CHECKPTR0(pRout);
	SetLineInfo(FONT16,4);
	SetTxtStyle(0,1|PS_WIN_LEFT);  //zhj 2014.8.25
#if(LCD_EN)
	if (nPage==0)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf,"ModuleType:%s",pRout->szFactory);
		if(pRout != NULL)
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, "RT Ver:%s", pRout->szVer);

			DF_sprintf(g_wsTxt[nInd++].szBuf, "Ver time:%s", pRout->szPrgTime);

			DF_sprintf(g_wsTxt[nInd++].szBuf, "Nodes number:%d", pRout->wIDNum);

			DF_sprintf(g_wsTxt[nInd++].szBuf, "Main Node Address:");

			DF_sprintf(g_wsTxt[nInd++].szBuf, "      %02x%02x%02x%02x%02x%02x", pRout->szMainNet[0],pRout->szMainNet[1],
				pRout->szMainNet[2],pRout->szMainNet[3],pRout->szMainNet[4],pRout->szMainNet[5]);
		}
	}
#else
	if (nPage==0)
	{
		SetTxtStyle(0,1|PS_WIN_LEFT);  //zhj 2014.8.25
		DF_sprintf(g_wsTxt[nInd++].szBuf,"厂商代码:%s",pRout->szFactory);
		if(pRout != NULL)
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, "版 本 号:%s", pRout->szVer);

			DF_sprintf(g_wsTxt[nInd++].szBuf, "版本时间:%s", pRout->szPrgTime);

			DF_sprintf(g_wsTxt[nInd++].szBuf, "从节点数量:%d", pRout->wIDNum);

			DF_sprintf(g_wsTxt[nInd++].szBuf, "主节点地址:");

			DF_sprintf(g_wsTxt[nInd++].szBuf, "      %02x%02x%02x%02x%02x%02x", pRout->szMainNet[0],pRout->szMainNet[1],
				pRout->szMainNet[2],pRout->szMainNet[3],pRout->szMainNet[4],pRout->szMainNet[5]);
		}
	}
	if (nPage==1)
	{

		SetTxtStyle(0,1|PS_WIN_LEFT);  //zhj 2014.8.25
		if(pRout != NULL)
		{
			//通信方式
			switch(pRout->byCommMode)
			{
			case 1: DF_sprintf(g_wsTxt[nInd++].szBuf, "通信方式:窄带载波");	break;
			case 2: DF_sprintf(g_wsTxt[nInd++].szBuf, "通信方式:宽带载波");	break;
			case 3: DF_sprintf(g_wsTxt[nInd++].szBuf, "通信方式:微功率无线");	break;
			default: DF_sprintf(g_wsTxt[nInd++].szBuf, "通信方式:未知");		break;
			}
			//路由管理
			if(pRout->byRTManMode)
				DF_sprintf(g_wsTxt[nInd++].szBuf, "路由管理:带路由功能");
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf, "路由管理:无路由功能");
			//下发节点
			if(pRout->bySubMode)
				DF_sprintf(g_wsTxt[nInd++].szBuf, "下发节点:需要");
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf, "下发节点:不需要");
			//周期抄表模式
			switch(pRout->byCBMode)
			{
			case 1: DF_sprintf(g_wsTxt[nInd++].szBuf, "抄表模式:集中器主导");	break;
			case 2: DF_sprintf(g_wsTxt[nInd++].szBuf, "抄表模式:路由主导");	break;
			case 3: DF_sprintf(g_wsTxt[nInd++].szBuf, "抄表模式:支持双模式");	break;
			default: DF_sprintf(g_wsTxt[nInd++].szBuf, "抄表模式:未知");		break;
			}
			//失败节点切换模式
			if(pRout->bySwitchMode&BIT0)
				DF_sprintf(g_wsTxt[nInd++].szBuf, "切换模式:模块切换");
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf, "切换模式:集中器切换");
			//从节点监控超时时间
			DF_sprintf(g_wsTxt[nInd++].szBuf, "最大监控时长:%d秒",pRout->wMaxTimeout);
		}
	}
	else if (nPage==2)  //zhj 2014.8.25
	{
		byCnt ++;
		SetTxtStyle(0,0|PS_WIN_LEFT);
		DF_sprintf( g_wsTxt[nInd++].szBuf,"路由状态:");
		switch(pRout->tRTRunSta.byRTSta)
		{
		case RTST_ORIGIN:		DF_sprintf( g_wsTxt[nInd++].szBuf,"  等待路由上报身份..");		break;
		case RTST_IDENTIFYOK:	DF_sprintf( g_wsTxt[nInd++].szBuf,"  路由模块识别成功!");		break;
		case RTST_CHKROUTER: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询路由身份信息.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询路由身份成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询路由身份失败!"); 
			break;
		case RTST_CHKMAINID: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询主节点.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询主节点成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询主节点失败!"); 
			break;
		case RTST_CHKIDNUM: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询从节点数量.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询从节点数量成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询从节点数量失败!"); 
			break;
		case RTST_CHKIDINFO: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询从节点信息.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询从节点信息成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  查询从节点信息失败!"); 
			break;
		case RTST_START: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动路由.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动路由成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动路由失败!"); 
			break;
		case RTST_STOP: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  暂停路由.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  暂停路由成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  暂停路由失败!"); 
			break;
		case RTST_RESUME: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  恢复路由.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  恢复路由成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  恢复路由失败!"); 
			break;
		case RTST_TRANS: 
			if(pRout->tRTRunSta.CHSta[0].byChSta == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  透传%08X..",pRout->tRTRunSta.CHSta[0].dwChPara); 
			else if(pRout->tRTRunSta.CHSta[0].byChSta == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  透传%08X成功!",pRout->tRTRunSta.CHSta[0].dwChPara); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  透传%08X失败!",pRout->tRTRunSta.CHSta[0].dwChPara); 
			break;
		case RTST_WORK: 
			if(pRout->tRTRunSta.CHSta[0].byChSta == 7)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  抄表任务结束!");
			else
			{
				switch(byCnt%4)
				{
				case 0: DF_sprintf( g_wsTxt[nInd++].szBuf,"  正在抄表   ",pRout->tRTRunSta.CHSta[0].dwChPara); break;
				case 1: DF_sprintf( g_wsTxt[nInd++].szBuf,"  正在抄表.  ",pRout->tRTRunSta.CHSta[0].dwChPara); break;
				case 2: DF_sprintf( g_wsTxt[nInd++].szBuf,"  正在抄表.. ",pRout->tRTRunSta.CHSta[0].dwChPara); break;
				case 3: DF_sprintf( g_wsTxt[nInd++].szBuf,"  正在抄表...",pRout->tRTRunSta.CHSta[0].dwChPara); break;
				}
			}
			break;
		case RTST_BROAD: 
			if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动广播.."); 
			else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  广播成功!"); 
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  广播失败!"); 
			break;
		case RTST_SEARCH: 
			if(pRout->tRTRunSta.CHSta[0].byChSta == 0)
			{
				if(pRout->tRTRunSta.CHSta[0].dwChPara == 0)
					DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动注册.."); 
				else if(pRout->tRTRunSta.CHSta[0].dwChPara == 1)
					DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动注册成功!"); 
				else if(pRout->tRTRunSta.CHSta[0].dwChPara == 2)
					DF_sprintf( g_wsTxt[nInd++].szBuf,"  启动注册失败!"); 
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"  注册..."); 
			break;
		}
		//DF_sprintf( g_wsTxt[nInd++].szBuf,"信道状态:");
		RowLine(40,10,140,1,0xFF);
		if(pRout->tRTRunSta.byRTSta == RTST_WORK) //抄表
		{
			switch(pRout->tRTRunSta.CHSta[0].byChSta)
			{
			case 0:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-空闲");			break;
			case 1:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-表号%08X申请",	pRout->tRTRunSta.CHSta[0].dwChPara);	break;
			case 2:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-抄读%08X....",	pRout->tRTRunSta.CHSta[0].dwChPara);	break;
			case 3:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-抄读%08X成功",	pRout->tRTRunSta.CHSta[0].dwChPara);	break;
			case 4:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-跳过表号%08X!",	pRout->tRTRunSta.CHSta[0].dwChPara);	break;
			case 5:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-切换表号%08X!",	pRout->tRTRunSta.CHSta[0].dwChPara);	break;
			case 6:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-异常应答%02X!",	pRout->tRTRunSta.CHSta[0].dwChPara);	break;
			}
			switch(pRout->tRTRunSta.CHSta[1].byChSta)
			{
			case 0:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-空闲");			break;
			case 1:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-表号%08X申请",	pRout->tRTRunSta.CHSta[1].dwChPara);	break;
			case 2:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-抄读%08X....",	pRout->tRTRunSta.CHSta[1].dwChPara);	break;
			case 3:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-抄读%08X成功",	pRout->tRTRunSta.CHSta[1].dwChPara);	break;
			case 4:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-跳过表号%08X!",	pRout->tRTRunSta.CHSta[1].dwChPara);	break;
			case 5:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-切换表号%08X!",	pRout->tRTRunSta.CHSta[1].dwChPara);	break;
			case 6:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-异常应答%02X!",	pRout->tRTRunSta.CHSta[1].dwChPara);	break;
			}
			switch(pRout->tRTRunSta.CHSta[2].byChSta)
			{
			case 0:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-空闲");	break;
			case 1:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-表号%08X申请",	pRout->tRTRunSta.CHSta[2].dwChPara);	break;
			case 2:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-抄读%08X....",	pRout->tRTRunSta.CHSta[2].dwChPara);	break;
			case 3:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-抄读%08X成功",	pRout->tRTRunSta.CHSta[2].dwChPara);	break;
			case 4:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-跳过表号%08X!",	pRout->tRTRunSta.CHSta[2].dwChPara);	break;
			case 5:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-切换表号%08X!",	pRout->tRTRunSta.CHSta[2].dwChPara);	break;
			case 6:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-异常应答%02X!",	pRout->tRTRunSta.CHSta[2].dwChPara);	break;
			}
			switch(pRout->tRTRunSta.CHSta[3].byChSta)
			{
			case 0:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-空闲");			break;
			case 1:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-表号%08X申请",	pRout->tRTRunSta.CHSta[3].dwChPara);	break;
			case 2:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-抄读%08X....",	pRout->tRTRunSta.CHSta[3].dwChPara);	break;
			case 3:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-抄读%08X成功",	pRout->tRTRunSta.CHSta[3].dwChPara);	break;
			case 4:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-跳过表号%08X!",	pRout->tRTRunSta.CHSta[3].dwChPara);	break;
			case 5:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-切换表号%08X!",	pRout->tRTRunSta.CHSta[3].dwChPara);	break;
			case 6:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-异常应答%02X!",	pRout->tRTRunSta.CHSta[3].dwChPara);	break;
			}
		}
		else if(pRout->tRTRunSta.byRTSta == RTST_SEARCH) //搜表
		{
			switch(pRout->tRTRunSta.CHSta[0].byChSta)
			{
			case 7:	
				if(pRout->tRTRunSta.CHSta[0].dwChPara ==2)
					DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-上报搜表任务结束!");	
				break;
			case 8:	
				if(pRout->tRTRunSta.CHSta[0].dwChPara ==1)
					DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-上报从节点信息!");	
				else if(pRout->tRTRunSta.CHSta[0].dwChPara ==2)
					DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-上报从设备信息!");	
				break;
			default:	DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-空闲");
				break;
			}
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf,"CH0-空闲");
			DF_sprintf( g_wsTxt[nInd++].szBuf,"CH1-空闲");
			DF_sprintf( g_wsTxt[nInd++].szBuf,"CH2-空闲");
			DF_sprintf( g_wsTxt[nInd++].szBuf,"CH3-空闲");
		}
	}
#endif
}
#endif
