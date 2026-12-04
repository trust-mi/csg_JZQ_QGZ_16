#include "Flats.h"
#include "LcdDrv.h"

TWin Win[MAX_WINNUM]; 
TWin *pAW; //活动窗口信息

//当前活动控件
TEdit g_Edit;
TList g_List;
TMenu ActiveMenu;	//当前选中的菜单项信息
BOOL gbPwd;
BOOL bAutoRedraw;	//自动刷屏

FONT_PARA s_fp[] =
{
	{16, 16, 8},	//16, 下标0对应的字体是主字体
};

BYTE HzBits[72]; //24*24/8=72,如果支持字体大于24*24，需扩展此数组
extern void infoInit(void);
extern void UpdateScreen(void);
void SearchEMap(void);

void InitShowInitInfo(void)
{
#if(MTP_LCD)
TWin *pWin;

	pWin=WinOpen();
	if(NULL==pWin)
		return;
#if(LCD_EN)
	pWin->ipszTitle="Init Info";
#else
	pWin->ipszTitle="初始化信息";
#endif
	WinOnActive(pWin);
	TxtOutEx(8,PS_WIN_CENT, strSoftName, FONT16);
	TxtOutEx(4,PS_WIN_CENT, DESK_SHOW_NAME, FONT16);
	UpdateScreen();
#endif
}

void ShowInitInfo( char *szShow )
{
#if(MTP_LCD)
	SetStatus( 0, PS_WIN_CENT, szShow );
#endif
}

void ExInitShowInitInfo(void)
{
#if(MTP_LCD)
	ClearWin();
	WinClose();

	memset(&ActiveMenu,0,sizeof(TMenu));
	memset(Win,0,sizeof(Win));

	gbPwd	= FALSE;
	pAW		= NULL;
	bAutoRedraw	= FALSE;
#endif
}

void InitFlat_Lcd(void)
{
int i;
TGetFileLen DGFL;
TFileRead FR;
char szFileName[50];

	memset(&ActiveMenu,0,sizeof(TMenu));
	memset(Win,0,sizeof(Win));
	memset(&g_Edit,0,sizeof(TEdit));
	memset(&g_List,0,sizeof(TList));
	gbPwd	= FALSE;
	pAW		= NULL;
	bAutoRedraw = FALSE;
	for ( i=0; i<FONTMAX; ++i )
	{
		memset( &s_fp[i].zk, 0, sizeof(s_fp[i].zk) );
		//特殊字体
		DF_sprintf( szFileName, ZK_PATH"/SPZK%03d%03d", s_fp[i].High, s_fp[i].CWidth );
		DGFL.iszName = szFileName;
		if( GetFileLen(&DGFL) )
		{//获得文件长度的结构
			s_fp[i].zk.pSStart = MemAlloc(DGFL.odwLen,MMID_FONT);
			if (s_fp[i].zk.pSStart==NULL)
				continue;
			s_fp[i].zk.SNum = (WORD)(DGFL.odwLen/s_fp[i].High/((7+s_fp[i].CWidth)/8));
			FR.idwBufLen	= DGFL.odwLen;
			FR.idwOffset	= 0;
			FR.iszName		= szFileName;
			FR.ipvBuf		= s_fp[i].zk.pSStart;
			FileRead(&FR);
			if(FR.odwReadLen<FR.idwBufLen)
			{//失败
				s_fp[i].zk.SNum		= 0;
				MemFree(s_fp[i].zk.pSStart);
				s_fp[i].zk.pSStart	= 0;
			}
		}
		//英文字体
		DF_sprintf( szFileName, ZK_PATH"/ASCII%03d%03d", s_fp[i].High, s_fp[i].EWidth );
		DGFL.iszName = szFileName;
		if( GetFileLen(&DGFL) )
		{//获得文件长度的结构
			s_fp[i].zk.pEStart = MemAlloc(DGFL.odwLen,MMID_FONT);
			if (s_fp[i].zk.pEStart==NULL)
				continue;
			FR.idwBufLen	= DGFL.odwLen;
			FR.idwOffset	= 0;
			FR.iszName		= szFileName;
			FR.ipvBuf		= s_fp[i].zk.pEStart;
			FileRead(&FR);
			if(FR.odwReadLen < FR.idwBufLen)
			{//失败
				MemFree(s_fp[i].zk.pEStart);
				s_fp[i].zk.pEStart	= 0;
			}
		}
		//中文常用字体
		DF_sprintf( szFileName, ZK_PATH"/SHZK%03d%03dI", s_fp[i].High, s_fp[i].CWidth );
		DGFL.iszName		= szFileName;
		if( GetFileLen(&DGFL) )
		{//获得文件长度的结构
			s_fp[i].zk.pCIndex = MemAlloc(DGFL.odwLen,MMID_FONT);
			if (s_fp[i].zk.pCIndex == NULL)
				continue;
			s_fp[i].zk.CNum	= (WORD)(DGFL.odwLen/2);
			FR.idwBufLen	= DGFL.odwLen;
			FR.idwOffset	= 0;
			FR.iszName		= szFileName;
			FR.ipvBuf		= s_fp[i].zk.pCIndex;
			FileRead(&FR);
			if(FR.odwReadLen < FR.idwBufLen)
			{//失败
				s_fp[i].zk.CNum		= 0;
				MemFree(s_fp[i].zk.pCIndex);
				s_fp[i].zk.pCIndex	= 0;
				continue; //索引文件失败，字体文件不用再读
			}
			DF_sprintf( szFileName, ZK_PATH"/SHZK%03d%03dB", s_fp[i].High, s_fp[i].CWidth );
			DGFL.iszName = szFileName;
			if( GetFileLen(&DGFL) )
			{//获得文件长度的结构
				s_fp[i].zk.pCStart	= MemAlloc(DGFL.odwLen,MMID_FONT);
				if (s_fp[i].zk.pCStart==NULL)
					continue;
				FR.idwBufLen		= DGFL.odwLen;
				FR.idwOffset		= 0;
				FR.iszName			= szFileName;
				FR.ipvBuf			= s_fp[i].zk.pCStart;
				FileRead(&FR);
				if(FR.odwReadLen<FR.idwBufLen)
				{//失败
					s_fp[i].zk.CNum = 0;
					MemFree(s_fp[i].zk.pCStart);
					s_fp[i].zk.pCStart = 0;
				}
			}
		}
	}
#if((MD_CSG2015)&&(MT_MODULE == MT_DF6203_FK))
	infoInit();
#endif
#if(!__WORKSHOP_DEBUG__)
	InitShowInitInfo();
#endif
}

void StandarSelectKey(DWORD dwKey,int *pSelect,int nMax,int nUpDownStep)
{
	if (nUpDownStep==0)
		nUpDownStep = 1;
	if(NULL==pSelect)
		return;
	if(nMax<1)
	{
		pSelect[0]=0;
		return;
	}
	switch(dwKey)
	{
	case KEY_LEFT:	
		if(--pSelect[0]>=nMax)
			pSelect[0] = nMax-1;
		break;
	case KEY_RIGHT:	
		if(++pSelect[0]>=nMax)
			pSelect[0] = 0;
		break;
	case KEY_UP:    
		pSelect[0] -= nUpDownStep;
		if (pSelect[0]>=nMax)
			pSelect[0] = nMax-1;
		break;
	case KEY_DOWN:
		pSelect[0] += nUpDownStep;
		if (pSelect[0]>=nMax)
			pSelect[0] = 0;
		break;
	}
	pSelect[0] += nMax;
	pSelect[0] %= nMax;
}

int GetStrPixelLen( const char *sz )
{//获取字符串长度的象素长度
	if (sz==NULL)
		return 0;
	return strlen(sz)*ECHAR_W(GetFont()); //返回像素数

}

int ToPixelLen( int nLen )
{//nLen-半个字节数，根据字节数返回象素个数
	nLen = (nLen&PS_VAL_MASK);
	return nLen*ECHAR_W(GetFont());
}

//获取特殊字符点阵
BYTE *GetSMap(char *pSC, FONT_TYPE Font)
{
int Row=pSC[0]-1;
int Col=pSC[1]-'a';
int OffSet = Row*26+Col; //a-z 26个字符

	if( OffSet > s_fp[Font].zk.SNum || s_fp[Font].zk.pSStart==0 )
	{
		memset(HzBits,0x00,ECHAR_H(Font)*((CCHAR_W(Font)+7)/8));
		return HzBits;
	}
	OffSet = OffSet*(CCHAR_H(Font)*((CCHAR_W(Font)+7)/8));
	return &s_fp[Font].zk.pSStart[OffSet];
}

BYTE *GetEMap(char ch, FONT_TYPE Font)
{
int OffSet = ch*(ECHAR_H(Font)*((ECHAR_W(Font)+7)/8));

	if( s_fp[Font].zk.pEStart==0 )
	{
		memset(HzBits,0x00,ECHAR_H(Font)*((ECHAR_W(Font)+7)/8));
		return HzBits;
	}
	return &s_fp[Font].zk.pEStart[OffSet];
}

BOOL SearhHz(WORD *pStart,WORD wHz, FONT_TYPE Font )
{
WORD wTmp;

	if( *pStart>s_fp[Font].zk.CNum 
		|| s_fp[Font].zk.pCStart==0 
		|| s_fp[Font].zk.pCIndex==0 )
		return FALSE;

	if(s_fp[Font].zk.pCIndex[*pStart] == wHz)
		return TRUE;
	for( wTmp=0; wTmp<s_fp[Font].zk.CNum; ++ wTmp )
	{
		if (s_fp[Font].zk.pCIndex[wTmp] == wHz)
		{
			*pStart = wTmp;
			return TRUE;
		}
	}
	return FALSE;
}

BYTE *GetCMap(char *p, DWORD Font)
{
DWORD MOFFSET = (CCHAR_H(Font)*((CCHAR_W(Font)+7)/8));
BYTE bRow=p[0];
BYTE bCol=p[1];
int offset;
TFileRead FR;
WORD wHz=MW(p[1],p[0]);
WORD Start=0;
char szName[40];

	if(SearhHz(&Start,wHz,Font))
	{//从全集字库中找
		return &s_fp[Font].zk.pCStart[Start*MOFFSET];
	}	
	bRow	-= 0xA1;
	bCol	-= 0xA1;
	offset	= bRow*94 + bCol;
	offset	*= MOFFSET;

	FR.idwBufLen= MOFFSET;
	FR.idwOffset= offset;
	DF_sprintf(szName, ZK_PATH"/SHZK%03d%03dB_2312", CCHAR_H(Font), CCHAR_W(Font) );
	FR.iszName	= szName;
	FR.ipvBuf	= HzBits;
	FileRead(&FR);
	if( FR.odwReadLen < MOFFSET )
		memset( HzBits,0x00,MOFFSET );
	return HzBits;
}

