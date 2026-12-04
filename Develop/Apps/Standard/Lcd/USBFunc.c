///////////////////////////////////////////////////////////////
//	文 件 名 : USBFunc.c
//	文件功能 : USB功能
//	作    者 : 孙宏伟
//	创建时间 : 2015年02月05日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern WORD gWPortStat;
static void OnBtnOk(HPARA hUser);

const WIN_STRUCT g_wsUSB[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "1.程序升级",	NULL,	OnBtnOk,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2.数据拷贝",	NULL,	OnBtnOk,		NULL, 1},
};

void USBFunc(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;

	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsUSB, ArraySize(g_wsUSB), 1 );
	WinOnActive(pWin);
}
void OnBtnOk(HPARA hUser)
{
#if(!MOS_MSVC)
BYTE byType=(BYTE)(DWORD)hUser;
int iResult;
	if( (gWPortStat&BIT7)!=BIT7 )  //存储设备是插上了
	{
		 MsgBox(NULL, " U 盘未插入");
		 MySleep(3000);
		 WinClose();
		return;
	}
    if(byType == 0)
		SystemReset( "硬件初始化" );
	else if(byType ==1)
	{
		iResult=system("mount -t vfat /dev/udisk /mnt/usb");
		if(iResult==0)
		{
			MsgBox(NULL, "开始拷贝...");
			MySleep(300);
		}
		else
		{
			MsgBox(NULL, " 挂接失败");
			MySleep(3000);
			WinClose();
			return;
		}
		iResult=system("cp -rf /DF6203FS/  /mnt/usb");
		if (iResult==0)
		{
			MySleep(2000);
			WinClose();
			gWPortStat &=(~BIT7);
			system("umount /mnt/usb");
			MsgBox(NULL, " 复制成功!");
			MySleep(3000);			
		}
		else
		{
			gWPortStat &=(~BIT7);
			system("umount /mnt/usb");
			MsgBox(NULL, " 复制失败");
			MySleep(1000);
			WinClose();
		}
	}
#endif
}
#endif

