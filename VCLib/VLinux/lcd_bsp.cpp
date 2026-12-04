#include "stdafx.h"
#include "Flats.h"
//#include "lcd_sdk.h"

#if((MLCD_WIDTH == 128)||(MLCD_WIDTH == 160))
	#define MULT     2     //放大倍数
#else
	#define MULT     1    //放大倍数
#endif


CDC *pLcdDC;//记录LCD所处的CWnd
RECT LcdRect; //记录LCD所处的位置

static int XCal;
static int YCal;

static COLORREF CrON =RGB(0,0,0);
static COLORREF CrOFF=RGB(255,255,255);

extern "C" void LcdBsp_Init(void);
extern "C" void LcdBsp_Outb(DWORD dwRow,DWORD dwCol,BYTE bData);
extern "C" void OpenLCD(void);
extern "C" void CloseLCD(void);
extern "C" void OpenBackLight(void);
extern "C" void CloseBackLight(void);
extern "C" void ContrastBright(WORD wStep);
extern "C" extern void ReadKey(void);

void LcdBsp_Init(void)
{
	XCal=(LcdRect.right - LcdRect.left - MLCD_WIDTH*MULT )/(2*MULT);
	YCal=(LcdRect.bottom - LcdRect.top - MLCD_HEIGHT*MULT )/(2*MULT);
}

void LcdBsp_Outb(DWORD dwRow,DWORD dwCol,BYTE bData)
{
int i,j,k;
int x,y;
	dwCol*=8;
	for(i=0;i<8;i++)
	{
//			pLcdDC->SetPixel(dwCol+XCal,dwRow+YCal,CrON);
		x=dwCol+XCal;
		y=dwRow+YCal;
		
		x*=MULT;
		y*=MULT;

		if(bData&(0x80>>i))
		{
			for(j=0;j<MULT;j++)
			{
				for(k=0;k<MULT;k++)
				{
					pLcdDC->SetPixel(x+j,y+k,CrON);
				}
			}
		}
		else
		{
			for(j=0;j<MULT;j++)
			{
				for(k=0;k<MULT;k++)
				{
					pLcdDC->SetPixel(x+j,y+k,CrOFF);
				}
			}
		}
		dwCol++;
	}
}

