///////////////////////////////////////////////////////////////
//	文 件 名 : MenuCTSet.c 
//	文件功能 : CT设置
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月4日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
static char CycleSec[4];
extern DWORD Ascii2Hex(char *str, int nLen);
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
static void OnDataFormat(HPARA hObj);
static void OnCommFlag(HPARA hObj);
static TListCtrl lsDataFormat={0,4},lsCommFlag={0,2};

const WIN_STRUCT g_wsDataFormat[] = 
{
	{CT_STATIC, 1|PS_ROW_CENT,0,0, "数据存储格式:", NULLP, NULLP, NULLP, 0},
	{CT_STATIC, 3|PS_ROW_CENT,2,0, "格式:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,3,7,12, NULLP,	&lsDataFormat, OnDataFormat, NULLP, 0},

/*	{CT_STATIC, 5|PS_ROW_CENT,0,0, "CT检测间隔:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	5,12,4, NULLP,	NULLP, NULLP, CycleSec, 3},
	{CT_STATIC, 5|PS_ROW_CENT,17,0, "秒", NULLP, NULLP, NULLP, 0},*/

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "通信加密标志:", NULLP, NULLP, NULLP, 0},
	{CT_STATIC, 8|PS_ROW_CENT,2,0, "加密:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,8,7,12, NULLP,	&lsCommFlag, OnCommFlag, NULLP, 0},
	
	{CT_BTN_OK,	12,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	12,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetDataFormat(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;
	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsDataFormat, ArraySize(g_wsDataFormat), 3 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;
int nNum = 0;
DWORD dwFlag=0xFFFF,dwPara[16]={0};
	DF_sprintf(CycleSec,"001");
	
	
}

void OnBtnOk(HPARA hObj)
{
TSysCfg *pSys=&gSysCfg;
int i=0,j=0;
DWORD dwFlag=0xFFFF,dwPara[16]={0};


}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

/**********************************************************/
/*压缩方式				  					  	          */
/*0：不压缩												  */
/*1：压缩							  					  */	
/*2：加密								  				  */
/*3：压缩及加密								  	          */
/**********************************************************/
void OnDataFormat(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "不压缩";		break;
	case 1: p->pszMsg = "压缩";			break;
	case 2: p->pszMsg = "加密";			break;
	case 3: p->pszMsg = "压缩及加密";	break;
	}
}

/**********************************************************/
/*加密标志					                       	      */
/*0：加密							        			  */
/*1：不加密							  					  */
/**********************************************************/
void OnCommFlag(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "加密";		break;
	case 1: p->pszMsg = "不加密";	break;
	
	}
}
#endif//#if(LCD_SHOW_MODE==LSM_CSG)