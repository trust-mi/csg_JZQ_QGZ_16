///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ViewMeterPara_wMno160x160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.19  zhj  修改查询测量点时用户类号的显示方式，兼容河南定义
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);
void OnCycleKey(HPARA hPara,DWORD dwkey);

extern BYTE JCAddr[6];	//交采测量点地址缓存
extern WORD g_LCDMPNo;
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
extern BYTE GetShowByDrive(WORD byDrive, BYTE byType);
extern char* GetShowDesc( WORD byShow, BYTE byType );

void ViewMeterPara(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnKey = OnCycleKey;

	SetWinStruct(p,g_wsTxt, ArraySize(g_wsTxt),1);
	SetLineInfoEx(FONT16, 3, p );
	WinOnActive(pWin);
}

void OnCycleKey(HPARA hPara,DWORD dwKey)
{
WORD wInd=0;
TMP *pMP;

	switch(dwKey)
	{
	case KEY_LEFT:
		for(wInd=0; wInd<MAX_MP_NUM; ++wInd)
		{
			--g_LCDMPNo;
			if (g_LCDMPNo==0) 
			{
				g_LCDMPNo = MAX_MP_NUM;
			}
			pMP = pGetMP(g_LCDMPNo);
			if(pMP==NULLP)
				continue;
			if( (pMP->byType != MP_METER) && (pMP->byType != MP_SAMPLE) )
				continue;
			if(pMP->byValid)
				break;
		}
		WinOnPaint();
		return;
	case KEY_RIGHT:
		for(wInd=0; wInd<MAX_MP_NUM; ++wInd)
		{
			++g_LCDMPNo;
			if (g_LCDMPNo>MAX_MP_NUM) 
			{
				g_LCDMPNo = 1;
			}
			pMP = pGetMP(g_LCDMPNo);
			if(pMP==NULLP)
				continue;
			if( (pMP->byType != MP_METER) && (pMP->byType != MP_SAMPLE) )
				continue;
			if(pMP->byValid)
				break;
		}
		WinOnPaint();
		return;
	}
	DefaultOnKey(hPara, dwKey, FALSE);
}

void OnPaint(HPARA hPara,int nPage)
{
long nInd=0;
TMP *pMP = pGetMP(g_LCDMPNo);

	if (pMP == NULLP)
	{//不应该到此，如果到此说明前面g_LCDMPNo赋值有问题
		DF_sprintf(g_wsTxt[3].szBuf, "未找到测量点");
		return;
	}
	SetTxtStyle( 0, PS_WIN_LEFT );
    //测量点号
    SetPageMax(2);
    if(nPage == 0)
	{
 		DF_sprintf(g_wsTxt[nInd++].szBuf, "     电能表参数"); 
 		DF_sprintf(g_wsTxt[nInd++].szBuf, "测量点号 %d", g_LCDMPNo);   		
		DF_sprintf(g_wsTxt[nInd++].szBuf, "电表地址%04x%08x",pMP->Cfg.Met.wAddrEx,pMP->Cfg.Met.dwAddr);
 		DF_sprintf(g_wsTxt[nInd++].szBuf, "通讯速率 %d", pMP->Cfg.Met.dwBaud); 
 		DF_sprintf( g_wsTxt[nInd++].szBuf, "通讯端口 %s", GetShowDesc( GetShowByDrive((BYTE)(pMP->Cfg.Met.byPortNo),1),1 ) );
		DF_sprintf(g_wsTxt[nInd++].szBuf, "通讯规约 %s", GetShowDesc(GetShowByDrive((BYTE)pMP->Cfg.Met.wDrvID,0),0) );
	}
    if(nPage ==1)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf, "采 集 器%04x%08x",
				MW(pMP->Cfg.Met.byCHLAddr[5],pMP->Cfg.Met.byCHLAddr[4]),
				MDW(pMP->Cfg.Met.byCHLAddr[3],pMP->Cfg.Met.byCHLAddr[2],pMP->Cfg.Met.byCHLAddr[1],pMP->Cfg.Met.byCHLAddr[0]) );

#if(MUSER == MAR_HE_NAN)	//zhj 2014.6.19
		if(pMP->byType == MP_SAMPLE)
			DF_sprintf( g_wsTxt[nInd++].szBuf, "用户大类 公变考核");
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "用户大类 %s", GetShowDesc( GetShowByDrive((BYTE)(pMP->Cfg.Met.byUserType&0xF0),2),2 ));
		switch(pMP->Cfg.Met.byUserType>>4)
		{
		case 0:
		case 1:
		case 2:
		case 6:	DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "多功能表" );	break;
		case 3:	
			if((pMP->Cfg.Met.byUserType&0x0F) == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "三相单费率" );
			else if((pMP->Cfg.Met.byUserType&0x0F) == 2)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "三相复费率" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "多功能表" );
			break;
		case 4:	
			if((pMP->Cfg.Met.byUserType&0x0F) == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "单相单费率" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "单相复费率" );
			break;
		case 5:	
			if((pMP->Cfg.Met.byUserType&0x0F) == 1)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "单相单费率" );
			else if((pMP->Cfg.Met.byUserType&0x0F) == 2)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "单相复费率" );
			else if((pMP->Cfg.Met.byUserType&0x0F) == 3)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "三相复费率" );
			else if((pMP->Cfg.Met.byUserType&0x0F) == 4)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "电压表" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "多功能表" );
			break;
		}
#else
	    DF_sprintf( g_wsTxt[nInd++].szBuf, "用户大类 %s", GetShowDesc( GetShowByDrive((BYTE)(pMP->Cfg.Met.byUserType&0xF0),2),2 ));
        //0为现场默认采集数据项；1为单相表用户采集项；2为三相表用户采集项；3为扩展项。	    
		switch(pMP->Cfg.Met.byUserType&0x0F)
		{
		case 0:DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "默认项" );break;
		case 1:DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "单相电能表" );break;
		case 2:DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "三相电能表" );break;
		case 3:DF_sprintf( g_wsTxt[nInd++].szBuf, "用户小类 %s", "扩展项" );break;
		}
#endif
		DF_sprintf( g_wsTxt[nInd++].szBuf, "是否投抄 %s", pMP->Cfg.Met.byRunOrStop?"停抄":"投抄" );        
	}
}
#endif
