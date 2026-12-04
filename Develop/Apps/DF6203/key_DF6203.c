#if(0)
/*
YBJ 2015-09-29 增加调试程序按键
 */
#endif
#include "Flats.h"
extern WORD BackLightOpenCnt;
static void ProgramKey(BYTE byNewKey);
BOOL  bLocalWriteEnable=FALSE;
DWORD dwLastKeyTime;
BOOL bHaveKey;
BYTE ReadKeyVal(void)
{
	//	return ioReadb(OFFT_KEYBOARD);
	BYTE KeySta1;
	KeySta1=KEY_NULL;
#if(MOS_MSVC)
	KeySta1	= inb(KEY_CS);
#else
	KeySta1	= ioReadb(OFFT_KEYBOARD)&KEY_MASK;
#endif
	return KeySta1;
}
void ReadKey(void)
{
BYTE KeySta=KEY_NULL;
static	BYTE KeyOldSta = KEY_NULL;
static DWORD dwDCIdleCount=0,dwCloseCount=0;
static  long s_nCnt = 0;
static  BYTE bConEnt=FALSE;
char Info[50];

	//加入按键驱动
#if(MOS_MSVC)
	KeySta	= inb(KEY_CS);
#else
	KeySta	= ioReadb(OFFT_KEYBOARD)&KEY_MASK;
#endif
	if(!IsACSupply())
	{
		if(dwDCIdleCount == 0)
		{
			dwCloseCount	= 0;
			dwDCIdleCount	= gdwRunCount;
		}
		else if((DWORD)(gdwRunCount-dwDCIdleCount) > 5000)
		{
			if(KeySta == KEY_LEFT_RIGHT)
				dwCloseCount++;
			else
				dwCloseCount	= 0;
			if((dwCloseCount> 10) 
					||(
#if(MUSER == MAR_YI_TI_HUA)//广州一体化终端关机时不做按键判断
					(1)
#else
					((DWORD)(gdwRunCount-dwLastKeyTime) > 30000)
#endif
#if(CSG_PROVINCE != _CGS_GUANGXI_)
 				&&((DWORD)(gdwRunCount-dwDCIdleCount) > 180000)))
#else
 				&&((DWORD)(gdwRunCount-dwDCIdleCount) > 2*60*1000+30*1000)))			//2分30秒
#endif
			{
				if(dwCloseCount <= 10)
				{
					DF_sprintf(Info,"!!!30秒后关机!!!");
					MsgBox("提示",Info);
					for(KeySta=0;KeySta<30;KeySta++)
					{
						if(IsACSupply())
						{
							WinClose();
							break;
						}
						MySleep(1000);
						DF_sprintf(Info,"!!!%02d秒后关机!!!",30-KeySta);
						WinOnPaint();
					}
				}
				if((KeySta >= 30)||(dwCloseCount> 10))
				{
					SystemReset("关机");
					while(1);
				}
			}
		}
	}
	else
		dwDCIdleCount	= 0;
	ProgramKey(KeySta);		
#if(!MOS_MSVC)
	if(KeySta)
		BackLightOpenCnt	= 0;
#endif
	if (KEY_NULL == KeySta)
	{
		s_nCnt		= 0;
		bConEnt		= FALSE;
		KeyOldSta	= KEY_NULL;
		return;
	}
	if (KeyOldSta == KeySta)
	{//连续两次相同，以为是常按，开始记录按键时间
		if( ++s_nCnt >8 ) 
		{//常按0.5秒
			bConEnt = TRUE;
		}
	}
	else
	{//取消常按
		bConEnt = FALSE;
	}
	if( bConEnt || (KeyOldSta != KeySta) )
	{//常按或单按
		if (bConEnt && (s_nCnt%2) )
		{//常按频率
			return;
		}
		s_nCnt = 0;
		KeyOldSta = KeySta;
		if(!BackLightIsOn())
		{
			OpenBackLight();
			return;
		}
		bHaveKey		= TRUE;
		dwLastKeyTime	= gdwRunCount;
		switch(KeySta)
		{
		case KEY_NULL:
		case KEY_UP_DOWN:		
		case KEY_LEFT_RIGHT:return;	
		case KEY_RIGHT_UP:	ContrastBright(0);	return;
		case KEY_RIGHT_DOWN:ContrastBright(1);	return;
		case KEY_LEFT_UP:	ContrastBright(10);	return;	
		case KEY_LEFT_DOWN:	ContrastBright(11);	return;
		default:		
			WinOnKey(KeySta);  
#if(MOS_MSVC)
			outw(KEY_CS, KEY_NULL);
#endif
			return;
		}
	}
}

void ProgramKey(BYTE byNewKey)
{
static DWORD dwLocalTime=0;
static  BYTE byOldProgramKey=0xFF;
BYTE byProgramKey=0xFF;

	byProgramKey	= (BYTE)(byNewKey&KEY_PROGRAM);
	if(byOldProgramKey != byProgramKey)
	{
		byOldProgramKey = byProgramKey;
		if(byProgramKey == KEY_PROGRAM)
		{
			bLocalWriteEnable = !bLocalWriteEnable;
		}
		if(bLocalWriteEnable)
			dwLocalTime = 0;	
	}
	if(bLocalWriteEnable)
	{//15分钟后自动取消
		if(dwLocalTime++ > 9000) 
		{
			bLocalWriteEnable = FALSE;
			dwLocalTime	= 0;
		}
	}
}
