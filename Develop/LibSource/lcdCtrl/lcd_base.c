#include "Flats.h"

#if(MLCDMODE == MLM_NORMAL)

#include "LcdDrv.h"
#include "win.h"
#include <math.h>

extern void LcdBsp_Outb(DWORD dwRow,DWORD dwCol,BYTE bData);
extern void ShowLCD(TRc *pRc);

//显示缓冲区
BYTE LcdBuf[MLCD_HEIGHT][1+MLCD_WIDTH/8];//+1列 为行改写标志 0-为改写；1-为未改写 王福广20081127
#if(MOS_MSVC)
static BYTE OldLcdBuf[MLCD_HEIGHT][MLCD_WIDTH/8];//[9600];//320*240
#endif
void Lcd_RedrawAll(void);

#define PRECISION	100000
#define pi			3.1415926535
//返回线终点的点坐标
TPOINT DX_PPLine3(TPOINT pt1,int angle, int len,BOOL bDel)
{
double radians = (angle*pi)/180;
TPOINT pt2;
	switch (angle)
	{
	case 0:
		pt2.nX = pt1.nX+len-1;
		pt2.nY = pt1.nY;
		break;
	case 180:
		pt2.nX = pt1.nX-len+1;
		pt2.nY = pt1.nY;
		break;
	case 90:
		pt2.nX = pt1.nX;
		pt2.nY = pt1.nY-len+1;
		break;
	case 270:
		pt2.nX = pt1.nX;
		pt2.nY = pt1.nY+len-1;
		break;
	default:
		pt2.nX = (int)((pt1.nX*PRECISION + len*cos(radians)*PRECISION)/PRECISION);
		pt2.nY = (int)((pt1.nY*PRECISION - len*sin(radians)*PRECISION)/PRECISION);
	}
	DX_PPLine( pt1.nX, pt1.nY, pt2.nX, pt2.nY, (BYTE)bDel );
	return pt2;
}
//清屏

void ClearScreen(void)
{
	memset(LcdBuf,0,sizeof(LcdBuf));
}

#if(MOS_MSVC)

void DX_UpdateWin(TRc *pRc)
{
	int Row=pRc->Top ;
	int Col;
	int i,j;

int Len=(pRc->Width+7)/8;
int Left=pRc->Left;

	for(i=0;i<pRc->Height;i++,Row++)
	{
		LcdBuf[Row][0] |= 0x80;		
		LcdBuf[Row][MLCD_WIDTH/8-1] |= 0x01;
		Col=Left/8;
		for(j=0;j<Len;j++,Col++)
		{
			if(OldLcdBuf[Row][Col]!=LcdBuf[Row][Col])
			{
				OldLcdBuf[Row][Col]=LcdBuf[Row][Col];
				LcdBsp_Outb(Row,Col,OldLcdBuf[Row][Col]);
			}
		}
	}

}

void Lcd_RedrawAll(void)
{
	DWORD Row;
	DWORD Col;
	
	for(Row=0;Row<MLCD_HEIGHT;Row++)
	{
		for(Col=0;Col<MLCD_WIDTH/8;Col++)
		{
			LcdBsp_Outb(Row,Col,OldLcdBuf[Row][Col]);
		}
	}
}
#endif

#if(!MOS_MSVC)
void DX_UpdateWin(TRc *pRc)
{
	ShowLCD(pRc);
}
#endif

void DX_DrawPoint(long nX,long nY,BYTE byDel)
{
	if (byDel)
	{//擦除某点
		if( LcdBuf[nY][nX/8]&(1<<(7-nX%8)) )
		{//本来有点
			LcdBuf[nY][nX/8] &= ~(1<<(7-nX%8));
			LcdBuf[nY][MLCD_WIDTH/8]=0;
		}
	}
	else
	{//画某点
		if( 0==(LcdBuf[nY][nX/8]&(1<<(7-nX%8))) )
		{
			LcdBuf[nY][nX/8] |= (1<<(7-nX%8));
			LcdBuf[nY][MLCD_WIDTH/8]=0;
		}
	}
}
//画曲线, dwInvl LLBYTE-x轴间隔；LHBYTE-pYArray起始下标；HLBYTE-pYArray显示最大下标
void DX_DrawCurve(long nXStart,long nXEnd, long nInvl,long *pYArray )
{
long nX;
BYTE byYIndS=LHBYTE(nInvl);
BYTE byXIndNext = max(1,LLBYTE(nInvl));
	for( nX=0; nX<nXEnd-nXStart-byXIndNext; nX += byXIndNext  )
	{
		if (byYIndS+1>=HLBYTE(nInvl))
		{//数组显示边界
			break;
		}
		DX_PPLine(nX+nXStart,pYArray[byYIndS],nX+nXStart+byXIndNext,pYArray[byYIndS+1],0);
		++byYIndS;
	}
}
//两点间划线
void DX_PPLine(long x1,long y1,long x2,long y2,BYTE byDel)
{//Bresenham画斜线算法
long dx,dy,e;
    dx=x2-x1;
    dy=y2-y1;

    if(dx>=0)
    {
        if(dy >= 0)
        {// dy>=0
            if(dx>=dy)
            {// 1/8 octant
                e=dy-dx/2;
                while(x1<=x2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){y1+=1;e-=dx;}
                    x1+=1;
                    e+=dy;
                }
            }
            else
            {// 2/8 octant
                e=dx-dy/2;
                while(y1<=y2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){x1+=1;e-=dy;}
                    y1+=1;
                    e+=dx;
                }
            }
        }
        else
        {// dy<0
            dy=-dy;   // dy=abs(dy)
            if(dx>=dy)
            {// 8/8 octant
                e=dy-dx/2;
                while(x1<=x2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){y1-=1;e-=dx;}
                    x1+=1;
                    e+=dy;
                }
            }
            else
            {// 7/8 octant
                e=dx-dy/2;
                while(y1>=y2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){x1+=1;e-=dy;}
                    y1-=1;
                    e+=dx;
                }
            }
        }
    }
    else
    {//dx<0
        dx=-dx;//dx=abs(dx)
        if(dy >= 0)
        {// dy>=0
            if(dx>=dy)
            {// 4/8 octant
                e=dy-dx/2;
                while(x1>=x2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){y1+=1;e-=dx;}
                    x1-=1;
                    e+=dy;
                }
            }
            else
            {// 3/8 octant
                e=dx-dy/2;
                while(y1<=y2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){x1-=1;e-=dy;}
                    y1+=1;
                    e+=dx;
                }
            }
        }
        else
        {// dy<0
            dy=-dy;   // dy=abs(dy)
            if(dx>=dy) 
            {// 5/8 octant
                e=dy-dx/2;
                while(x1>=x2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){y1-=1;e-=dx;}
                    x1-=1;
                    e+=dy;
                }
            }
            else
            {// 6/8 octant
                e=dx-dy/2;
                while(y1>=y2)
                {
                    DX_DrawPoint(x1,y1,byDel);
                    if(e>0){x1-=1;e-=dy;}
                    y1-=1;
                    e+=dx;
                }
            }
        }
    }
}
void DX_PPLine2(TPOINT pt1,TPOINT pt2,BYTE byDel)
{
	DX_PPLine( pt1.nX, pt1.nY, pt2.nX, pt2.nY, byDel );
}

/*#define PRECISION	100000
#define pi			3.1415926535
void DX_PPLine3(TPOINT pt1,int angle, int len,BYTE byDel)
{
double radians = (angle*pi)/180;
TPOINT pt2;
	pt2.nX = (int)((pt1.nX*PRECISION + len*cos(radians)*PRECISION)/PRECISION);
	pt2.nY = (int)((pt1.nY*PRECISION - len*sin(radians)*PRECISION)/PRECISION);
	DX_PPLine( pt1.nX, pt1.nY, pt2.nX, pt2.nY, byDel );
}*/
//任意角度箭头线
void DX_PPLine3A(TPOINT pt1,int angle, int len,BYTE byDel)
{
double radians = (angle*pi)/180;
TPOINT pt2;
	pt2.nX = (int)((pt1.nX*PRECISION + len*cos(radians)*PRECISION)/PRECISION);
	pt2.nY = (int)((pt1.nY*PRECISION - len*sin(radians)*PRECISION)/PRECISION);
	DX_PPLine( pt1.nX, pt1.nY, pt2.nX, pt2.nY, byDel );
	DX_Arrow(pt2.nX, pt2.nY, CT_COL_ANG|angle, byDel);
}

void DX_Arrow(int nX, int nY, int at, BYTE byDel)
{
TPOINT point, ptDes;
double radians = pi+(at&CT_MASK)*pi/180;
double dbVal=1;
int Len = 3;	//箭头大小

	point.nX = nX;
	point.nY = nY;
	switch(at&~CT_MASK)
	{
 	case CT_ROW_LEFT:
 		ptDes.nX = point.nX + 3*Len;
		ptDes.nY = point.nY - Len;
		DX_PPLine2( point, ptDes, 0 );
		ptDes.nY = point.nY + Len;
		DX_PPLine2( point, ptDes, 0 );
		break;
	case CT_ROW_RGHT:
		ptDes.nX = point.nX - 3*Len;
		ptDes.nY = point.nY - Len;
		DX_PPLine2( point, ptDes, 0 );
		ptDes.nY = point.nY + Len;
		DX_PPLine2( point, ptDes, 0 );
		break;
	case CT_COL_TOP:
		ptDes.nY = point.nY + 3*Len;
		ptDes.nX = point.nX + Len;
		DX_PPLine2( point, ptDes, 0 );
		ptDes.nX = point.nX - Len;
		DX_PPLine2( point, ptDes, 0 );
		break;
	case CT_COL_BTM:
		ptDes.nY = point.nY - 3*Len;
		ptDes.nX = point.nX + Len;
		DX_PPLine2( point, ptDes, 0 );
		ptDes.nX = point.nX - Len;
		DX_PPLine2( point, ptDes, 0 );
		break;
	case CT_COL_ANG:
		dbVal = sin(radians-0.3)*PRECISION;
		ptDes.nY = (int)((point.nY*PRECISION - 3*Len*dbVal)/PRECISION);
		dbVal = cos(radians-0.3)*PRECISION;
		ptDes.nX = (int)((point.nX*PRECISION + 3*Len*dbVal)/PRECISION);
		DX_PPLine2( point, ptDes, 0 );
		dbVal = sin(radians+0.3)*PRECISION;
		ptDes.nY = (int)((point.nY*PRECISION - 3*Len*dbVal)/PRECISION);
		dbVal = cos(radians+0.3)*PRECISION;
		ptDes.nX = (int)((point.nX*PRECISION + 3*Len*dbVal)/PRECISION);
		DX_PPLine2( point, ptDes, 0 );
		break;
	}
}
//画横线
void DX_RowLine(int Top,int Left,int Len,int Width,BYTE byData)
{
int Row=Top;
int Col;
int i,j;

	for(i=0;i<Width;i++,Row++)
	{
		Col=Left;
		for(j=0; j<Len/8; ++j)
		{
			Col = DX_Outb(Row,Col,byData, byData);
		}
		if (Len%8)
		{
			Col = DX_Outb(Row,Col,byData, (BYTE)(byData<<(8-(Len%8))) );
		}
	}
}

//画竖线
void DX_ColLine(int Top,int Left,int Len,BYTE byData)
{
int Row=Top;
int i;

	for(i=0;i<Len;i++,Row++)
	{
		DX_Orb(Row, Left, byData, 0xFF);
	}
}

//====================================================================
void DX_FillRc(TRc *pRc,BYTE byData)
{
int Row,Col;
int i,j;
int Len=pRc->Width;

	Row=pRc->Top;
	for(i=0;i<pRc->Height;i++,Row++)
	{
		Col = pRc->Left;  
		for(j=0; j<Len/8; ++j)
		{
			Col = DX_Outb(Row,Col,byData, 0xFF);
		}
		if(Len%8)
		{
			Col = DX_Outb(Row,Col,byData, (BYTE)(0xFF<<(8-(Len%8))) );
		}
	}
}

void DX_XorRc(TRc *pRc, int n5A)
{
int Row,Col;
int i,j;
int Len=pRc->Width;
BYTE byData[2] = {0xFF,0xFF};

	if (n5A)
	{
		byData[0] = 0x55;
		byData[1] = 0xAA;
	}
	Row=pRc->Top;
	for(i=0;i<pRc->Height;i++,Row++)
	{
		Col=pRc->Left;  
		for(j=0;j<Len/8;++j)
		{
			Col = DX_Xorb(Row,Col,byData[i%2], 0xFF);
		}
		if(Len%8)
		{
			Col = DX_Xorb(Row,Col,byData[i%2], (BYTE)(0xFF<<(8-(Len%8))) );
		}
	}
}

//背景区域填充
void DX_XFillRc(TRc *pRc)
{
int Row,Col;
int i,j;
BYTE byData;
int Len=pRc->Width;

	Row=pRc->Top;
	for(i=0;i<pRc->Height;i++,Row++)
	{
		Col=pRc->Left;  

		if(Row%2)
			byData=0x55;
		else
			byData=0xAA;
		
		for(j=0; j<Len/8; ++j)
		{
			Col = DX_Outb(Row,Col,byData, 0xFF);
		}
		if(Len%8)
		{
			Col = DX_Outb(Row,Col,byData, (BYTE)(0xFF<<(8-(Len%8))) );
		}
	}
}

//区域或填充
void DX_OrRc(TRc *pRc,BYTE byData)
{
int Row,Col;
int i,j;
int Len=pRc->Width;

	Row=pRc->Top;
	for(i=0;i<pRc->Height;i++,Row++)
	{
		Col=pRc->Left;  
		for(j=0; j<Len/8; ++j)
		{
			Col = DX_Orb(Row,Col,byData, 0xFF);
		}
		if(Len%8)
		{
			Col = DX_Orb(Row,Col,byData, (BYTE)(0xFF<<(8-(Len%8))) );
		}
	}
}

#endif
