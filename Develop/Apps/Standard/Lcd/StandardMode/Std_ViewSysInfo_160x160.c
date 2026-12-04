///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ViewSysInfo_160x160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年6月19日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.06.19 zhj 显示集中器被抄时的电表号（通信地址），以设备地址为准
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MOS_MSVC)
#include <time.h>
#endif
#if(!MOS_MSVC)
#include <sys/mount.h>  
#include <sys/sysinfo.h>
#include <sys/vfs.h>
#endif
#if(LCD_SHOW_MODE==LSM_STD)
void ViewSoftInfo(HPARA);
static void DispSoftInfo(DWORD dwNo,int nPage);

extern void start(void);
extern WIN_STRUCT g_wsTxt[];

static void OnPaint(HPARA hPara,int nPage);

void LcdSysInfo(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;

	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return ;

	p=&pWin->iCfg;
	p->fOnPaint	= OnPaint;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 4);
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
	DispSoftInfo(0,nPage);
}
#if(!MOS_MSVC)
void GetHardInfo(unsigned long long  *dwValue)
{
struct statfs diskInfo;
unsigned long long blocksize;
unsigned long long size[2];

	statfs("/",&diskInfo);
	blocksize = diskInfo.f_bsize;//每个block里面包含的字节数
	size[0] = blocksize * diskInfo.f_blocks;//总的字节数
    size[1] = diskInfo.f_bfree*blocksize;
	memcpy(dwValue,size,sizeof(size));
    return;	
}
#endif

void DispSysInfo(void)
{
DWORD nInd = 0;
DLONG dwData[10] = {0};
#if(!MOS_MSVC)
WORD wVol;
struct sysinfo info;

	GetHardInfo(dwData);
	sysinfo(&info);
#endif
	DF_sprintf(g_wsTxt[nInd++].szBuf,"硬盘容量:%d.%dM",dwData[0]>>20,dwData[0]%1048576);
#if(SETTIME_FROM_METER)
	{//电能表对终端对时开关
		TSysCfg *pSysCfg=&gSysCfg;
		if(pSysCfg->dwSwitchCtrl == 0x12345678)
			DF_sprintf(g_wsTxt[nInd++].szBuf,"辅助对时:有效");
		else
			DF_sprintf(g_wsTxt[nInd++].szBuf,"辅助对时:无效");
	}	
#else
	DF_sprintf(g_wsTxt[nInd++].szBuf,"剩余容量:%d.%dM",dwData[1]>>20,dwData[1]%1048576);
#endif	
#if(!MOS_MSVC)		
	DF_sprintf(g_wsTxt[nInd++].szBuf,"内存容量:%dKB",info.totalram/1024);
	DF_sprintf(g_wsTxt[nInd++].szBuf,"内存使用:%dKB",(info.totalram-info.freeram)/1024);
	DF_sprintf(g_wsTxt[nInd++].szBuf,"内存剩余:%dKB",info.freeram/1024);
	if(Var.wVolt_Bat<180) 
		wVol=0;
	else
		wVol=Var.wVolt_Bat;
	DF_sprintf(g_wsTxt[nInd++].szBuf,"电池电压:%d.%02dV",wVol/100,wVol%100);
#endif	
}

void DispSoftInfo(DWORD dwNo,int nPage)
{
int nInd=0;
TSysCfg *pSys = &gSysCfg;
TTime Time;
TMeterPara *pPara=&MeterPara;
BYTE Addr[6];

	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	SetLineInfo( FONT16, 3 );
    if(nPage == 0)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf,"    终端信息");   
		DF_sprintf(g_wsTxt[nInd++].szBuf,"软件版本 V%02X,%02X",(MVER_SOFTWARE>>8)&0xFF,(MVER_SOFTWARE)&0xFF);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"发布日期 %02x/%02x/%02x",Var.AppInfo[3],Var.AppInfo[2],Var.AppInfo[1]);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"发布时间    %02x:%02x",Var.AppInfo[4],Var.AppInfo[5]);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"硬件版本 1.0(01/05)");
		DF_sprintf(g_wsTxt[nInd++].szBuf,"内核版本 %02d.%02d.%02d",KernelVerRead(2),KernelVerRead(1),KernelVerRead(0));
	}
	else if(nPage == 1)
	{
		DF_sprintf(g_wsTxt[nInd++].szBuf,"    终端信息");  
		DF_sprintf(g_wsTxt[nInd++].szBuf,"MAC地址");
		DF_sprintf(g_wsTxt[nInd++].szBuf,"  %02x.%02x.%02x.%02x.%02x.%02x",
			LHBYTE(pSys->dwIP),LLBYTE(pSys->dwIP),
			HHBYTE(pSys->dwNetLIP),HLBYTE(pSys->dwNetLIP),
			LHBYTE(pSys->dwNetLIP),LLBYTE(pSys->dwNetLIP));
		memcpy(&Addr[0], &pPara->FSubPara11.DeviceNo[0], 6); //zhj 2014.6.19
		Sec2Time(Var.dwStartUpTime, &Time);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"启动时间");
		DF_sprintf(g_wsTxt[nInd++].szBuf,"   %04d-%02d-%02d %02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"电表号:%02x%02x%02x%02x%02x%02x",Addr[5],Addr[4],Addr[3],Addr[2],Addr[1],Addr[0]);
	}
	else
		DispSysInfo();
}

#endif//#if(LCD_SHOW_MODE==LSM_5)
