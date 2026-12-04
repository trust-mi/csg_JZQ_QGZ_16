#include "Flats.h"

#if(MLCD_MSGBOX)

#include "win.h"

static char gpszMsg[20];
static void OnKey(HPARA hObj,DWORD dwKey);
static void OnPaint(HPARA hObj,BOOL bActive);

static FV_H fFun[2];
static void* Para[2];

static int iSelect;
#if(LSM_7 == LCD_SHOW_MODE|| LCD_SHOW_MODE==LSM_STD)
BOOL gbAskBtn=FALSE;
#endif
void AckMsgBox(char* pszTitle,char* pszMsg,FV_H fAck,void* AckPara, FV_H fNak, void* NakPara)
{
TWin *pWin;
TDCCfg *p; 
//DWORD Len1,Len2;
DWORD Len;

	pWin=WinOpen();
	if(NULLP==pWin)
		return;

	iSelect=1;
	
	memcpy(gpszMsg,pszMsg,sizeof(gpszMsg));

	p=&pWin->iCfg;
	
	#if(MTP_LCD == MLCD_320X240)

	p->Rc.Height = 90;//高度
	Len=strlen(pszTitle);
//	Len1=strlen(pszTitle);
//	Len2=strlen(pszMsg);

	#else

	p->Rc.Height = (MLCD_HEIGHT>90)?90:MLCD_HEIGHT;//90;//高度
	Len=strlen(pszTitle)*2;
//	Len1=strlen(pszTitle)*2;
//	Len2=strlen(pszMsg)*2;

	#endif
	
//	Len2=10;

/*	if(Len1>Len2)
		Len=Len1;
	else
		Len=Len2;
*/
	if(Len<20)
		Len=20;
	
	p->Rc.Width = MLCD_WIDTH;//宽度
	
//	p->nTopLH =3;//上框高度
//	p->nBottomLH =3;//底框高度
//	p->byLeftLM = 0XF6;//左框样式
//	p->byRightLM = 0x6F; //右框样式
	
//	p->bBarEnable = TRUE;//.FALSE; 
	
//	p->fOnActive	= NULLP;
	//	p->fOnCreate	= OnCreate;
	//	p->fOnDestroy	= OnDestroy;
//	p->fOnInit		= OnInit;
	p->fOnKey		= OnKey;
	p->fOnPaint		= OnPaint;
//	p->fOnTimeOut	= NULLP;
//	p->pszStatus= "\1a\1b\1c\1d选择 \1f确认 \1e取消";
	
//ClearWin();
//	pWin->ibTitle  = TRUE;
	pWin->ibStatus = FALSE;
	
	
	pWin->ipszTitle = pszTitle;
	pWin->ibKeepBackGround = TRUE;
	WinOnActive(pWin);



	
	fFun[0]=fAck;
	fFun[1]=fNak;
	Para[0]=AckPara;
	Para[1]=NakPara;


}

void OnKey(HPARA hObj,DWORD dwKey)
{
	switch(dwKey)
	{
	case KEY_UP:	//WinPageUp();	return;
	case KEY_DOWN://	WinPageDown();	return;
	case KEY_LEFT:	//WinPageLeft();	break;
	case KEY_RIGHT:	//WinPageRight();	break;
		StandarSelectKey(dwKey,&iSelect,2,1);
		WinOnPaint();
		break;
//	case KEY_ESC:
	case KEY_ENT:
#if(LSM_7 == LCD_SHOW_MODE|| LCD_SHOW_MODE==LSM_STD)
        gbAskBtn =TRUE;
#endif
		WinClose();
		if(fFun[iSelect])
			fFun[iSelect](Para[iSelect]);
		return;
	}
}

void OnPaint(HPARA hObj,BOOL bActive)
{
int Len;
int Left;
int Top;
TButton BOk;
TButtonCfg Bc;
TButton BCancel;
//TButtonCfg Bc;

	Len=strlen(gpszMsg);
	Left=(pAD->Rc.Width-Len*8)/2;

	if(Left<0)
		Left=0;
	Top=pAD->Rc.Height/2-8-8;
	if(Top<0)
		Top=0;
	TxtOut(Top,Left,gpszMsg, FONT16 );

	Button_StdCfg(&Bc);
	Bc.Rc.Top = 41;
	Bc.Rc.Left = pAD->Rc.Width /2 - 8 -50;
	Bc.Rc.Width = 50;
#if(LCD_EN)
	Bc.pszMsg = "SURE";
#else
	Bc.pszMsg = "确定";
#endif
	Button_OnCreate(&Bc,&BOk);
	Button_OnInit(&BOk);
	Button_OnPaint(&BOk,iSelect==0);

//	Button_StdCfg(&Bc);
//	Bc.Rc.Top = 21;
	Bc.Rc.Left = pAD->Rc.Width /2 + 8;
	Bc.Rc.Width = 50;
#if(LCD_EN)
	Bc.pszMsg = "CANCEL";
#else
	Bc.pszMsg = "取消";
#endif
	Button_OnCreate(&Bc,&BCancel);
	Button_OnInit(&BCancel);
	Button_OnPaint(&BCancel,iSelect==1);

}

#endif
