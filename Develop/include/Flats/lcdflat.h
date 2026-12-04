#ifndef _LCDFLAT_H_
#define _LCDFLAT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define MAX_WINNUM    15   //最多同时打开的窗口个数

#define SM_PAGE_NONE	0			//不显示
#define SM_PAGE_HINT	1			//数字 页数提示模式
#define SM_ARROW_HINT	2			//上下箭头 页数提示模式
#define SM_FK_ALM		3			//负控告警显示 
#if(MT_MODULE == MT_DF6203_FK)
#define PAGE_SHOW_MODE SM_FK_ALM
#else
#define PAGE_SHOW_MODE SM_PAGE_NONE
#endif

#if(!__arm)
#pragma pack(1)
#endif

typedef struct TZkInfo
{
	WORD SNum; //特殊字库字符个数
	BYTE *pSStart; //特殊字库入口
	BYTE *pEStart; //英文字库入口
	WORD CNum; //中文字库入库
	WORD *pCIndex;//中文索引表入口
	BYTE *pCStart; //中文字库入口
}PACK TZkInfo;

typedef struct FONT_PARA
{
	BYTE High;		//字高
	BYTE CWidth;	//中文字宽
	BYTE EWidth;	//英文字宽
	TZkInfo zk;		//相应的字库
}PACK FONT_PARA;

typedef enum FONT_TYPE
{//对应的数组s_fp的下标的字体大小
	FONT16=0,
//.	FONT22,
	FONTMAX
}FONT_TYPE;

FONT_TYPE SetFont( FONT_TYPE ft );
FONT_TYPE GetFont(void);

extern FONT_PARA s_fp[];

//字高、字宽
#define CCHAR_H(h)	((h)<FONTMAX?s_fp[h].High:0)
#define CCHAR_W(h)	((h)<FONTMAX?s_fp[h].CWidth:0)
#define ECHAR_H(h)	((h)<FONTMAX?s_fp[h].High:0)
#define ECHAR_W(h)	((h)<FONTMAX?s_fp[h].EWidth:0)

#define MH_TITLE   (CCHAR_H(0)+2)		//标题栏高度
#define MH_STATUS  (CCHAR_H(0)+1)		//状态栏高度

#if(!__arm)
#pragma pack()
#endif

typedef struct
{
	int Top;
	int Left;
	int Height;
	int Width;
}TRc;

typedef struct 
{
TRc Rc; //用户信息
TRc BRc; //边框信息
TRc VRc; //虚拟用户信息
}TDC;
#define		MENU_HUSER_VALUE1(v)	((DWORD)v&0x000000FF)	//CT_POP_MENU 菜单参数 HPARA hUser 值分布
#define		MENU_HUSER_VALUE2(v)	(((DWORD)v&0x0000FF00)>>8)
#define		MENU_HUSER_VALUE3(v)	(((DWORD)v&0x00FF0000)>>16)
#define		MENU_HUSER_VALUE4(v)	(((DWORD)v&0xFF000000)>>24)
//#define		VALUE_MASK1			0xFF
//#define		VALUE_MASK2			0xFFFF
#define		VALUE_MASK3			0xFFFFFF
typedef enum
{
	CT_PAGE,				//分页符
	CT_ROW,					//画横线
	CT_COL,					//画竖线
	CT_STATIC,				//静态文本，不可刷新
	CT_TXT,					//动态文本，可刷新
	//0x100之下是可选择控件
	CT_CAN_SEL = 0x100,
	CT_LISTCTRL,			//列表控件控制
	CT_EDIT,				//编辑控件
	CT_BTN,					//按钮控件
	CT_BTN_OK,				//确认按钮,有关闭窗口操作
	CT_BTN_CANCEL,			//取消按钮,有关闭窗口操作
	CT_CURVE_CTRL,			//任意曲线 Top Left X轴起点、终点; Width Ctrl 以指针方式输入，分别代表(原点起始Y轴值数组下标LLBYTE-x轴间隔;LHBYTE-pYArray起始下标;HLBYTE-pYArray下标间隔)、Y轴值(数组pYArray)
	CT_ROW_MOVE,			//移动横线	与 CT_CURVE_CTRL 共用 Top Left Width; Ctrl:传入long型地址，记录当前X轴坐标 nSize: HIWORD-线起点 LOWORD-线长度;
	CT_COL_MOVE,			//移动竖线
	//之下是根据条件可选择控件
	CT_OPI_SEL = 0x1000,
	CT_MENU,				//定制菜单，不画外框
	CT_POP_MENU,			//弹出式菜单，画外框
	CT_FIXED_MENU,			//固定菜单，不画外框
	CT_MASK = 0x0000FFFF,	//控件掩码
	//0x0001 0000以下为附加属性
	//EDIT 属性
	CT_E_DIT = 0x00010000,	//编辑控件附加数字属性
	CT_E_HEX = 0x00020000,	//编辑控件附加16进制属性
	CT_E_PWD = 0x00040000,	//编辑控件附加密码属性
	CT_E_FIX = 0x00080000,	//编辑控件长度固定，ESC不可删除
	CT_E_IP  = 0x00100000,	//编辑控件IP属性
	CT_E_DATE  = 0x00200000,	//编辑控件日期属性
	CT_E_TIME  = 0x00400000,	//编辑控件时间属性
	CT_E_SEGTIME  = 0x00800000,	//编辑控件时段属性
	CT_E_FLT = 0x01000000,	//编辑浮点数属性
	//BTN 属性
	CT_B_NOFR =0x00010000,	//按钮无边框
	//箭头(附横线竖线属性)
	CT_ROW_LEFT=0x00010000,	//横线左箭头
	CT_ROW_RGHT=0x00020000,	//横线右箭头
	CT_COL_TOP =0x00040000,	//竖线上箭头
	CT_COL_BTM =0x00080000,	//竖线下箭头
	CT_COL_ANG =0x00100000,	//角度，低16字节为角度(0-359)

	//公共属性
	CT_DEFAULT=0x10000000,	//缺省选择当前
	CT_RDONLY =0x20000000	//控件只读属性
} CTRL_TYPE;
typedef struct
{
	CTRL_TYPE ct;
	long	Top;
	long	Left;
	long	Width;
	char	*szDesc;
	HPARA	Ctrl;	 //TList/TEdit/MenuIsShow
	FV_H	fvh;
	char	*szBuf;  //Edit Buf/Txt Buf/Menu status
	long	nSize;	 //list size/Edit size/Menu hUser
}WIN_STRUCT;

typedef struct TPOINT
{
	int nX;
	int nY;
}TPOINT;

#define MASK_LINE_SPACE 0xFFFF
#define MASK_LINE_STEP	0xFFFF0000
#define MASK_PAGE_SHOW  0x80
#define MENUS_PER_PAGE(_nMenuMax)	((_nMenuMax)>>16)		//每页显示的菜单数量,在菜单窗口下，根据此宏进行换页计算
typedef struct 
{
HPARA hObj;

BYTE bBarEnable; //状态条允许

TRc Rc;

BYTE  nTopLH; //上边框高度
BYTE  nBottomLH;//上边框高度
BYTE  byLeftLM; //左边框类型
BYTE  byRightLM; //右边框类型

const WIN_STRUCT *pWinStruct; //窗口存放的控件
BYTE byWinStructSize; //存放控件的个数
BYTE byPageMax;		//最大页数,最高位为显示页数提示标志
BYTE byCurPage;		//当前页数,
int _nCurSelect;	//当前选择的控件,内部使用
int _nMenuMax;		//低4位为可定制菜单窗口中的菜单最大个数, 高四位为每个窗口中显示的菜单个数(用于计算翻页)，内部使用
int _nLineSpace;	//当前窗口 低4位字间距, 高4位为按键Step 内部使用
int _nRowStyle;		//行风格
int _nColStyle;		//列风格	
FONT_TYPE curFont;	//此窗口字体

char *pszStatus; //选中后状态条显示的信息

FV_H  fOnCreate; //创建  只调用一次的函数
FV_H  fOnInit;  //初始化 允许调用多次
FV_HB fOnPaint; //显示处理
FV_H  fOnTimeOut; //定时处理
FV_HD fOnKey; //按键处理
FV_H  fOnDestroy; //关闭处理
FV_H  fOnActive; //激活处理
}TDCCfg;

//WinID 值
#define WIN_ID_CYCLE	0x41

typedef struct 
{
TDCCfg iCfg;

BYTE ibTitle; //有标题栏
BYTE ibStatus; //有状态栏
char *ipszTitle;//标题

BYTE ibKeepBackGround; //保留背景图

int iUnionHeight; //单元信息高度

TDC WinDC;
TDC TiTleDC;
TDC UserDC;
TDC StatusDC;
TDC DeskUsrDC;
BYTE bOpen;
HPARA hFather; //父窗口
HPARA hSon;    //子窗口
DWORD dwVKey;
BYTE IsDirty;	//控件结构是否需要重画
BYTE IsDCWin;	//是否DC窗口
BYTE WinID;		//窗口标示
}TWin;

typedef struct 
{
TDCCfg iCfg;
FV_HB fMenuOnPaint; //菜单区显示处理
FV_HB fUserOnPaint; //用户区显示处理
}TMenuWin; //带菜单的窗口

typedef struct 
{
TDCCfg iCfg;
}TPopMenu; //弹出式菜单的窗口

typedef struct 
{
int  Top;
int  Left;
char *pszMenu;
char *pszStatus;
HPARA hUser; //用户信息
FV_H  fOnMenu; //当该菜单项选中时的处理入口
}TMenu;

typedef struct 
{
TRc   Rc;
int   nMaxNum;		//有几个选择项
char  *pszStatus;

FV_H  fOnSelect;
}TListCfg;

typedef struct 
{
	int  nSelectID; //选择的ID
	int  nMaxNum;  //有几个选择项
}TListCtrl;

typedef struct 
{
TListCfg Cfg;
TDCCfg iCfg;
TDC DC;
int  nSelectID; //选择的ID
BOOL bInitOk;
TListCtrl *pCtrl;	//列表控制.为兼容以前，保留原来nSelectID、nMaxNum，如果不为空，nSelectID、nMaxNum以Ctrl为准
}TList;

typedef struct 
{
int  nSelectID; //选择的ID
char *pszMsg;
char *pszStatus;
}TListInfo;

#define SF_IP 1
#define SF_DATE 2
#define SF_TIME 3
#define SF_SEGTIME 4
#define SF_FLOAT 5
typedef struct 
{
TRc Rc;
char *pszBuf; //缓冲区指针
int  BufSize; //缓冲区大小,外部需大一位保存\0结束符
BOOL bPassWord;//密码标志
BOOL bDigital; //是数字型
BOOL bHex;		//是十六进制
BOOL bFixed;	//是否固定长度
BYTE bySpFlag;	//1-3: IP地址、日期、时间 标志
char *pszStatus;//选中此项时状态栏显示的内容
char *pszMsg; //跟在编辑框后的信息
}TEditCfg;

typedef struct 
{
BOOL bInitOk;
TEditCfg Cfg;
TDC DC;

TDCCfg iCfg;
int nSelect; //当前指针
BOOL bFocus; //编辑焦点
}TEdit;

#if(MLCD_CURVE)

typedef struct 
{
TRc Rc;
long lXYArray;	//坐标箭头属性
FV_V UpdateStatus;//选中此项时更新状态栏显示的内容
FV_H UpdateData;	//更新显示曲线数据
//char *pszMsg; //跟在编辑框后的信息
}TCurveCfg;
typedef struct TCurveCtrl
{
	BYTE byXInv;	//x轴初始间隔
	BYTE byZoom;	//当前放大倍数
	BYTE byYIndx;	//pYArray当前下标
	BYTE byYIndMax;	//pYArray显示最大下标
	BYTE byYSize;	//pYArray大小
	long *pYArray;	//曲线Y轴值(实际值)
}TCurveCtrl;
typedef struct 
{
BOOL bInitOk;
TCurveCfg Cfg;
TDC DC;

TDCCfg iCfg;

BYTE byCurX;		//当前X轴相对坐标
BYTE byYIndS;		//原点对应pYArray下标
BYTE byYIndE;		//X轴终点对应pYArray下标
short shCurveXS;	//曲线开始X轴点	
short shCurveXE;	//曲线结束X轴点
long *pYShowArray;	//曲线Y轴显示值(根据实际值换算)
TCurveCtrl *pCtrl;	//曲线控制组件指针
}TCurve;
#endif//#if(MLCD_CURVE)

typedef struct 
{
TRc Rc;
char *pszStatus;//选中此项时状态栏显示的内容
char *pszMsg; //按钮中显示的信息
}TButtonCfg;

typedef struct 
{
TButtonCfg Cfg;
BOOL bInitOk;
TDC DC;

TDCCfg iCfg;
char *szMsg;
}TButton;

typedef struct 
{
int Top;
int Left;
char *szMsg;
BOOL bChecked;
}TCheckBox,TCheckBoxCfg;

typedef struct 
{
int Top;
int Left;
char *szMsg;
int iValue; //预期值
int *piRealValue;//目标地址
}TSelectBox,TSelectBoxCfg;

//清屏
void ClearScreen(void); 
//清当前活动窗口
void ClearWin(void); 


//打开窗口
TWin *WinOpen(void);
TWin *WinOpenOnDesk(void);

#define WIN_ID_POP 0x99
#define WIN_ID_USB 0x98

TWin *WinOpenEx(BYTE byWinID);
BOOL WinIsOpen(BYTE byWinID);

void WinOnActive(HPARA hWin);
TWin* GetActiveWin(void);

//关闭窗口
void WinClose(void);


//刷新窗口
void WinOnPaint(void);
//缺省刷新窗口处理
void DefaultOnPaint(HPARA hPara,int nPage);
//处理按键
void WinOnKey(DWORD dwKey);
//缺省按键处理
void DefaultOnKey(HPARA hPara,DWORD dwKey, BOOL bRedraw);
void DefaultOnCreate(HPARA hPara);

int GetMaxSelect( const WIN_STRUCT *pWS, int nSize );
int GetMaxSelectEx(TDCCfg *pc);
void SetMenuMax( int nCnt ,int nNumPerPage);
TPOINT DX_PPLine3(TPOINT pt1,int angle, int len,BOOL bDel);
//处理定时消息
void WinOnTimeOut(void);
void SetCanAutoClose(BOOL bCanClose);
//画横线
int RowLine(int Top,int Left,int Len,int width,BYTE bData);
int RowLineEx(int Top,int Left,int Len,int width,BYTE bData);
//两点间画线
int PPLineEx(int Top,int Left,int Len,int width,BYTE bData);

//画竖线
void ColLine(int Top,int Left,int Len,BYTE bData);
void ColLineEx(int Row,int Col,int Len, BYTE byData);



//取反区域
void FillRc(TRc *ipRc,BYTE bData);

//取反区域
void XorRc(TRc *ipRc, int n5A);

//清除区域
#define ClearRc(x) FillRc(x,0);

//文字扩展输出
#define PS_STY_MASK	0xFFFF0000 //文字格式掩码
//.#define PS_VAL_MASK	0xFFFF //文字值掩码
#define PS_VAL_MASK	0x7FFF //文字值掩码
#define PS_FORWAD	0x8000 //文字偏移方向  1-负，x轴前移、y轴上移；0- x轴后移、y轴下移
//带符号偏移值 1-负，x轴前移、y轴上移；0- x轴后移、y轴下移
#define PS_SIGN_VAL(offset) (((offset)&PS_FORWAD)?-((offset)&PS_VAL_MASK):((offset)&PS_VAL_MASK)) 

#define PS_WIN_CENT BIT16 //屏幕中
#define PS_WIN_LEFT BIT17 //屏幕左
#define PS_WIN_RIGT BIT18 //屏幕右
#define PS_WIN_TOP	BIT19 //屏幕顶
#define PS_WIN_BTM	BIT20 //屏幕底
#define PS_ROW_CENT BIT21 //行中
#define PS_ROW_TOP	BIT22 //行顶
#define PS_ROW_BTM	BIT23 //行底
#define PS_CYC_SHOW BIT24 //循环提示信息
#define PS_WIN_PRENT BIT25 //菜单自动根据父窗口位置计算位置，在能显示开的情况下，对其父窗口光标位置，否则以显示窗底为基准向上移

//根据带格式的坐标获取窗口坐标
int GetRowEx(int Row, int nSingleHigh, int nStartRow);
//nStepNum - 字符串长度占步长的个数
int GetColEx(int Col, int nStepNum );
//
int GetStrPixelLen( const char *);
//
int ToPixelLen( int nLen );
/*
单位：
Row - 半行
Col - 半列
*/
int TxtOutEx(int Top,int Left, char *szStr, DWORD Font );
//文字输出
int TxtOut(int Top,int Left,char *szStr, DWORD Font );
//反向文字输出
int XorTxtOut(int Top,int Left,char *szStr, int n5A);

//设置标题栏
void SetTitle(int Top,int Left,char *pMsg);
void SetTitleEx(int Top,int Left,char *pMsg, TWin *pWin);

//设置状态栏
void SetStatus(int Top,int Left,char *pMsg);
char* GetStatus(int *rnTop,int *rnLeft);

BOOL WinMoveLeft(int Step); //左移窗口
BOOL WinMoveRight(int Step);//右移窗口
BOOL WinMoveUp(int Step);//上移窗口
BOOL WinMoveDown(int Step);//下移窗口
BOOL WinPageUp(void);//向上翻页
BOOL WinPageDown(void);//向下翻页
BOOL WinPageRight(void);//向右翻页
BOOL WinPageLeft(void);//向左翻页

//设置字符高度
void SetTxtStyle( int nRStyle, int nCStyle );
void SetLineInfo(FONT_TYPE ft,int nLineSpace);
void SetLineInfoEx(FONT_TYPE ft,int LineSpace, TDCCfg *pc );
//设置按键step
void SetKeyStep( WORD wLineStep, TDCCfg *pc );

void SetPageMax( int nPageMax );

void AddMenu(TMenu *pMenu,BOOL bActive);
//可带行列格式
void AddMenuEx(TMenu *pMenu,BOOL bActive);
void ShowMenu( const WIN_STRUCT *pWS, char* pDesc, int nMPNo );
void ShowMenuEx( const WIN_STRUCT *pWS, char* pDesc, int nMPNo, WORD wAddrEx, DWORD dwAddr );

void List_StdCfg(TListCfg *p);
void List_OnCreate(TListCfg *pCfg,TList *pList);
void List_OnInit(TList *pList);
void List_OnPaint(HPARA hObj,BOOL bActive);
void List_OnActive(TList *pList);

void Edit_StdCfg(TEditCfg *p);
void Edit_OnCreate(TEditCfg *pCfg,TEdit *p);
void Edit_OnInit(TEdit *p);
void Edit_OnPaint(TEdit *p,BOOL bActive);
void Edit_OnActive(TEdit *p);

void Button_StdCfg(TButtonCfg *p);
void Button_OnCreate(TButtonCfg *pCfg,TButton *p);
void Button_OnInit(TButton *p);
void Button_OnPaint(TButton *p,BOOL bActive);

void CheckBox_OnCreate(TCheckBox *ip,TCheckBox *op);
void CheckBox_OnPaint(TCheckBox *p,BOOL bActive);
void CheckBox_OnActive(TCheckBox *p);

void SelectBox_OnCreate(TSelectBoxCfg *pc,TSelectBox *p);
void SelectBox_OnPaint(TSelectBox *p,BOOL bActive);
void SelectBox_OnActive(TSelectBox *p);

void MsgBox(char *pszTille,char *Msg);
void AckMsgBox(char* szTitle,char* pszMsg,FV_H fAck,void* AckPara, FV_H fNak, void* NakPara);

void PopMenu_OnCreate(TPopMenu *pMW);
void PopMenu_OnActiveEx(TPopMenu *pMW, WIN_STRUCT *pWS, int nWSSize );
void PopMenu_OnActive(TPopMenu *p);

#if(MLCD_CURVE)
void Curve_StdCfg(TCurveCfg *p);
void Curve_OnCreate(TCurveCfg *pCfg,TCurve *pCurve);
void Curve_OnInit(TCurve *pCurve);
void Curve_OnPaint(TCurve *pCurve,BOOL bActive);
void Curve_OnActive(TCurve *pCurve);
#endif//#if(MLCD_CURVE)


void KeyBoard_OnActive(TEdit *pParent);
void StandarSelectKey(DWORD dwKey,int *pSelect,int nMax,int nUpDownStep);
void MenuOnActive(void);

//全局控制变量
extern BOOL gbPwd; //密码模式
extern TWin *pAW; //当前活动窗口信息
void RedrawAll(void); //全部刷新
void SetWinDirty(void); //窗口需要重画
extern TMenu     ActiveMenu;//当前选中的菜单项信息

void StdTimeOut(HPARA hPara);
void StdTimeOutWithTime(HPARA hPara);
void StdTimeAndPaint(HPARA hPara);
int RowInvalid(int iTop,WORD Height);

void SetScreenInfo(int UnionNum);
DWORD GetStartUnion(void);

typedef struct 
{
char  Name[9];	
DWORD dwKey;
}TVirKey;


void SetDefaultVKey(DWORD dwKeyID);

void OnFunKey(TVirKey *pVK,BYTE byVKNum);

void GotoCursor(int Row,int Col);
int Display(char *p);
//TXT 文字属性
#define TC_FRAME		BIT0	//加外框
#define TC_XOR			BIT1	//反显
#define TC_UNDERLINE	BIT2	//下划线
#define LINES_OF_PAGE	6		//每页显示的行数,在菜单窗口下，根据此宏进行换页计算
#define WS_TXT_SIZE		8		//共用TXT结构大小
void SetWinStruct( TDCCfg *pCfg, const WIN_STRUCT *pWS, BYTE byWSSize, BYTE byPageMax );
int GetMenuHeigh( int nLineSpace, int nLineCnt );
void SetTitleInfo(void);
extern BYTE byLcdMPNo,byLcdGRPNo;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
