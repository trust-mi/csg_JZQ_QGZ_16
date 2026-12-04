#include "Flats.h"
#if((LCD_SHOW_MODE==LSM_STD)&&MD_GB2008 )
#include "../../GB2008/GB2008DataDef.h"

static void OnPaint(HPARA hPara,int nPage);
static void OnCreate(HPARA hPara);
//extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
#define MAX_ALAM_PAGE 20
static BYTE bySelType = 0xFF;
typedef struct TERCTYPE
{
    BYTE byErcNo;
	char szErcName[30];
}TERCTYPE; 
static TERCTYPE  ErcType[]=
{
	{ERC1,   "数据初始化"},
	{ERC2,   "参数丢失"},
	{ERC3,   "参数变更"},
	{ERC4,   "状态量变位"},
	{ERC5,   "遥控跳闸"},
	{ERC6,   "功控跳闸"},
	{ERC7,   "电控跳闸"},
	{ERC8,   "电能表参数变更"},
	{ERC9,   "电流回路异常"},
	{ERC10,  "电压回路异常"},
	{ERC11,  "相序异常事件"},
	{ERC12,  "电能表时间超差"},
	{ERC13,  "电表故障事件"},
	{ERC14,  "终端停/上电"},
	{ERC15,  "谐波越限事件"},
	{ERC16,  "直流模拟量越限"},
	{ERC17,  "不平衡度越限"},
	{ERC18,  "电容器投切自锁"},
	{ERC19,  "购电参数设置"},
	{ERC20,  "消息认证错误"},
	{ERC21,  "终端故障"},
	{ERC22,  "电能量差动越限"},
	{ERC23,  "电控告警"},
	{ERC24,  "电压越限"},
	{ERC25,  "电流越限"},
	{ERC26,  "视在功率越限"},
	{ERC27,  "电表示度下降"},
	{ERC28,  "电能量超差"},
	{ERC29,  "电能表飞走"},
	{ERC30,  "电能表停走"},
	{ERC31,  "485抄表失败"},
	{ERC32,  "流量超门限"},
	{ERC33,  "电表状态字变位"},
};
char szCycTxt[5][31];
const WIN_STRUCT g_cycTxt[] = //因此结构共用，故修改时注意TXT结构大小
{
	{CT_TXT, 1|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szCycTxt[0], 31},
	{CT_TXT, 3|PS_ROW_CENT, PS_WIN_LEFT,0, NULL, NULL, NULL, szCycTxt[1], 31},
	{CT_TXT, 5|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szCycTxt[2], 31},
	{CT_TXT, 7|PS_ROW_CENT, PS_WIN_LEFT,0, NULL, NULL, NULL, szCycTxt[3], 31},
	{CT_TXT, 9|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szCycTxt[4], 31},
};
void ViewAlamInfo(HPARA hPara)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
    bySelType = (BYTE)(DWORD)hPara;
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnCreate = OnCreate;

	SetWinStruct( p,g_cycTxt, ArraySize(g_cycTxt), 1 );
	WinOnActive(pWin);
}
HPARA TurnErc(BYTE byErcNo)
{
BYTE byNo;

	for(byNo=0;byNo<ArraySize(ErcType);byNo++)
	{
		if(ErcType[byNo].byErcNo == byErcNo)
			return &ErcType[byNo];
	}
	return NULLP;
}
void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
TTime time={0};
BYTE byERC;
TSysCfg *pSys=&gSysCfg;
TERCTYPE *p=NULLP;

	SetLineInfo(FONT16,4);
	ReadLastEventInfo(bySelType,(BYTE)(nPage+1),&byERC,&time);

	p = TurnErc((BYTE)ERC_VALUE(byERC));//nPage
    
	if(p == NULLP)
	{
	    DF_sprintf( g_cycTxt[nInd++].szBuf, "事件信息");
	    DF_sprintf( g_cycTxt[nInd++].szBuf, "无最近第%02d条事件",nPage+1);
	}
	else
	{
	    DF_sprintf( g_cycTxt[nInd++].szBuf, "事件信息");
        DF_sprintf( g_cycTxt[nInd++].szBuf,"事件类型:");
	    DF_sprintf( g_cycTxt[nInd++].szBuf,"%s",p->szErcName);

        DF_sprintf( g_cycTxt[nInd++].szBuf,"发生时间:");
	    DF_sprintf( g_cycTxt[nInd++].szBuf,"%02d-%02d-%02d %02d:%02d",time.wYear%100,time.Mon,time.Day,time.Hour,time.Min);
	}
}

void OnCreate(HPARA hPara)
{
BYTE nCnt = 0;
	
//.    nCnt = GetEventEC(bySelType);
	if (nCnt > MAX_ALAM_PAGE)
	{
		SetPageMax( MAX_ALAM_PAGE );
	}
	else
	{
		SetPageMax( nCnt);
	}
}
#endif