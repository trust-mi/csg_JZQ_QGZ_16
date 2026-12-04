#ifndef _LCDDRV_H_
#define _LCDDRV_H_

//刷新屏幕
void DX_UpdateWin(TRc *pRc);
//设置告警延时,读状态信息
void LCD_AlarmChk(WORD wDelay);
//画横线
void DX_RowLine(int Top,int Left,int Len,int width,BYTE bData);
//画竖线
void DX_ColLine(int Top,int Left,int Len,BYTE bData);
//两点间画线
void DX_PPLine(long x1,long y1,long x2,long y2,BYTE byDel);
void DX_PPLine2(TPOINT pt1,TPOINT pt2,BYTE byDel);
void DX_DrawCurve(long nXStart,long nXEnd, long nInvl,long *pYArray );
void DX_DrawPoint(long nX,long nY,BYTE byDel);
void DX_Arrow(int nX, int nY, int at, BYTE byDel);


void DX_ClearScr(void);

//写一英文字符
void EOut(int row,int col,char ch, FONT_TYPE ft);
void SOut(int row,int col,char *pSC, BOOL bOrFlag, FONT_TYPE ft);

//显示一个汉字
int COut(int row,int col,char *pHz, DWORD Font);
BYTE GetBitMask( BYTE byVal, BOOL bLeft );

int GetBitNum( BYTE byVal, BOOL bLeft );

extern BYTE LcdBuf[MLCD_HEIGHT][1+MLCD_WIDTH/8];

int DX_Outb(int Row,int Col,BYTE Data, BYTE Mask);
int DX_Xorb(int Row,int Col,BYTE Data, BYTE Mask);
int DX_Orb(int Row,int Col,BYTE Data, BYTE Mask);

void    DX_FillRc(TRc *ipRc,BYTE byData);
void    DX_XFillRc(TRc *ipRc);
#define DX_ClearRc(x) DX_FillRc(x,0);
void DX_XorRc(TRc *ipRc, int n5A);
void DX_OrRc(TRc *ipRc,BYTE byData);



#endif //_LCDDRV_H_
