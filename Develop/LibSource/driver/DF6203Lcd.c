///////////////////////////////////////////////////////////////
//	文 件 名 :DF6203Lcd.c
//	文件功能 :
//	作    者 : 张勇
//	创建时间 : 2006年7月31日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :将本文件中液晶自动识别去除.060731--蒋
//	历史记录 : 
//	2015.03.16 zhj 因液晶面板升级，默认对比度参数调整为185(修改前190)
///////////////////////////////////////////////////////////////
#include "Flats.h"
extern BYTE LcdBuf[MLCD_HEIGHT][1+MLCD_WIDTH/8];
static int lcd_fd;
static BOOL	LCDBackLightOpen;
static WORD wLcdBright;
WORD   BackLightOpenCnt;
#define LCD_CTRL_CMD		1
#define LCD_CTRL_DATA		2
#define LCD_CTRL_BACKLIGHT	3
static void SendLCD_Ctrl(BYTE command);
static void SendLCD_Data(BYTE data);
extern int eeprom_fd;

void InitLCD(void)
{
#if(LCD_DRV	== LCD_DRV_160X160_7529)	
BYTE byBright[2];
#endif

	lcd_fd = open("/dev/at91_lcd", O_RDWR);
	if ( lcd_fd< 0 )
	{
		Trace("打开液晶模块错误!!!");
		return;
	}
#if(LCD_DRV	== LCD_DRV_160X160_7529)
 //安得力   7529驱动 160X160 
	SendLCD_Ctrl(0x30);	//30// EXT=0
	SendLCD_Ctrl(0x94);	// SLEEP OUT
	SendLCD_Ctrl(0xd1);// INTERNAL OSCILLATION ON
	SendLCD_Ctrl(0x20);// POWER CONTROL SET
	SendLCD_Data(0x08);		// TURN ON BOOSTER first;
//  msDelay(10);
	SendLCD_Ctrl(0x20);// POWER CONTROL SET
	SendLCD_Data(0x0b);		// TURN ON BOOSTER AND REFERENCE VOLTAGE GENERATION CIRCUIT ;0bh

	byBright[0] = (BYTE)(0x138>>6);
	byBright[1] = (BYTE)(0x138&0X3F);
	SendLCD_Ctrl(0x81);//0x81 //THREE COMMANDSET REFERENCE VOLTAGE SELECT MODE 
	SendLCD_Data(byBright[1]);// REFERENCE VOLTAGE PARAMETER ;16
	SendLCD_Data(byBright[0]);// SET REFERENCE VOLTAGE PARAMETER ;04

	SendLCD_Ctrl(0xca); // 0Xca DISPLAY CONTROL 
	SendLCD_Data(0x00);// CL DIVIDING RATIO ,F1 AND F2 DRIVE PATTERN
	SendLCD_Data(0x27);// DRIVER DUTY 1/160
	SendLCD_Data(0x1c);// FR INVERSE-SET VALUE 16

	SendLCD_Ctrl(0xa7);// DISPLAY NORMAL

	SendLCD_Ctrl(0xbb); //bb  //C0M0-->COM79,C0M159-->COM81
	SendLCD_Data(0x02); 

	SendLCD_Ctrl(0xbc); //bc // data scan direction
//	SendLCD_Data(0x00);     //normal mode
//	SendLCD_Data(0x00);     //p1p2p3p1p2p3...

	SendLCD_Data(0x02);     //inverse mode
	SendLCD_Data(0x01);     //p3p2p1...
	SendLCD_Data(0x02);     //3B3P

	SendLCD_Ctrl(0x75); // line address set
	SendLCD_Data(0x00); 
	SendLCD_Data(0x9f); 

	SendLCD_Ctrl(0x15);// THIRDCOMMAND SET COLUMN ADDRESS 
//	SendLCD_Data(0x00);// START COLUMN
//	SendLCD_Data(0x50);// ENDCOLUMN
	SendLCD_Data(0x1f);// START COLUMN
	SendLCD_Data(0x54);// ENDCOLUMN

	SendLCD_Ctrl(0x31); // EXT=1

	//==================================================== 
	SendLCD_Ctrl(0x20);// SET GRAY VALUE

	SendLCD_Data(0X00);// START PARA00
	SendLCD_Data(0X03);// START PARA03 
	SendLCD_Data(0X06);// START PARA06
	SendLCD_Data(0X09);// START PARA09

	SendLCD_Data(0X0B);// START PARA
	SendLCD_Data(0X0D);// START PARA
	SendLCD_Data(0X0E);// START PARA 
	SendLCD_Data(0X0F);// START PARA
	 
	SendLCD_Data(0X10);// START PARA
	SendLCD_Data(0X11);// START PARA
	SendLCD_Data(0X12);// START PARA 
	SendLCD_Data(0X14);// START PARA

	SendLCD_Data(0X16);// START PARA
	SendLCD_Data(0X18);// START PARA
	SendLCD_Data(0X1B);// START PARA 
	SendLCD_Data(0X1F);// START PARA

	SendLCD_Ctrl(0x21);// SET GRAY VALUE

	SendLCD_Data(0X00);// START PARA00
	SendLCD_Data(0X03);// START PARA03 
	SendLCD_Data(0X06);// START PARA06
	SendLCD_Data(0X09);// START PARA09

	SendLCD_Data(0X0B);// START PARA
	SendLCD_Data(0X0D);// START PARA
	SendLCD_Data(0X0E);// START PARA 
	SendLCD_Data(0X0F);// START PARA
	 
	SendLCD_Data(0X10);// START PARA
	SendLCD_Data(0X11);// START PARA
	SendLCD_Data(0X12);// START PARA 
	SendLCD_Data(0X14);// START PARA

	SendLCD_Data(0X16);// START PARA
	SendLCD_Data(0X18);// START PARA
	SendLCD_Data(0X1B);// START PARA 
	SendLCD_Data(0X1F);// START PARA

	SendLCD_Ctrl(0x32);// ANALOG CIRCUIT SET 
	SendLCD_Data(0x00);// OSC FREQUENCEY ADJUSTMENT 0~3 -> 12.7Khz ~ 25Khz
	SendLCD_Data(0x03);// BOOSTER EFFICIENCY SET	0~3 -> 3,6,12,24Khz
	SendLCD_Data(0x01);// BIAS SETTING 0~7 -> 1/14,1/13,1/12,1/11,1/10,1/9,1/7,1/5

	SendLCD_Ctrl(0x34);// DITHERER OFF

	SendLCD_Ctrl(0x30); // EXT=0
	SendLCD_Ctrl(0xaf); // display on;
	 	
	MySleep(10);  
#elif(LCD_DRV	== LCD_DRV_160X160_1698)
	SendLCD_Ctrl(0xe2);   //reset by command
	MySleep(5);
	SendLCD_Ctrl(0xe9);   //Bias Ratio:1/10 bias   1110 10 BR1 BR0
	SendLCD_Ctrl(0x2b);   //power control set as internal power
	SendLCD_Ctrl(0x24);   //set temperate compensation as 0%
	SendLCD_Ctrl(0x81);   //electronic potentionmeter
	SendLCD_Ctrl(202); 
	SendLCD_Ctrl(0xa4);   //all pixel off 
	SendLCD_Ctrl(0xa6);   //inverse display off
	SendLCD_Ctrl(0xc0);   //19:partial display and MX disable,MY enable
	SendLCD_Ctrl(0xa3);   //line rate 15.2klps
	SendLCD_Ctrl(0xd1);   //rgb-rgb
	SendLCD_Ctrl(0xd5);   //4k color mode
	SendLCD_Ctrl(0x84);   //12:partial display control disable
	SendLCD_Ctrl(0xc8);
	SendLCD_Ctrl(0x10);   //enable NIV
	SendLCD_Ctrl(0xda);   //enable FRC,PWM,LRM sequence

	SendLCD_Ctrl(0xf4);   //wpc0:column
	SendLCD_Ctrl(0x25);   //start from 130
	SendLCD_Ctrl(0xf6);   //wpc1
	SendLCD_Ctrl(0x5A);   //end:272
	
	SendLCD_Ctrl(0xf5);   //wpp0:row
	SendLCD_Ctrl(0x00);   //start from 0
	SendLCD_Ctrl(0xf7);   //wpp1
	SendLCD_Ctrl(0x9F);   //end 160
	
	SendLCD_Ctrl(0xf8);   //inside mode 
	
	SendLCD_Ctrl(0x89);   //RAM Address control 1000 1 AC2 AC1 AC0  
	
	SendLCD_Ctrl(0xad);   //display on,select on/off mode.Green Enhance mode disable
	
	
	SendLCD_Ctrl(0x40);   //low bit of scroll line
	SendLCD_Ctrl(0x50);   //high bit of scroll line
	SendLCD_Ctrl(0xc4);   //19,enable FLT and FLB
	SendLCD_Ctrl(0x90);   //14:FLT,FLB set
	SendLCD_Ctrl(0x00);
	
	
	SendLCD_Ctrl(0x84);   //12,set partial display control:off  1000 010LC8
	SendLCD_Ctrl(0xf1);   //com end
	SendLCD_Ctrl(0x9f);   //160
	SendLCD_Ctrl(0xf2);   //display start 
	SendLCD_Ctrl(0);	//0
	SendLCD_Ctrl(0xf3);   //display end
	SendLCD_Ctrl(159);   //160  
	
	//初始化液晶对比度 //. add 2011.12.1
	if(eeprom_fd >= 0)
	{
		lseek(eeprom_fd, EEPROM_LCD160, SEEK_SET);
		read(eeprom_fd,(BYTE*)(&wLcdBright),2);
	}

	if((wLcdBright<130)||(wLcdBright>230))
	{
		wLcdBright = 185;	//zhj 2015.3.16 默认对比度调整为185
	}
	//	影响对比度因素有以下两点：
	//1，对比度设置
	//2，温补设置
	//对比度设置指令：
	//#define UC1698_SetBR        0xe8   //set lcd bias ratio
	//#define UC1698_SetPM        0x81   //set v-bias potentiometer
	SendLCD_Ctrl(0xe8+1);		//取值范围：0，1，2，3
	SendLCD_Ctrl(0x81);
    SendLCD_Ctrl((BYTE)wLcdBright);         //取值范围：0~255
	//温补设置(建议设置为2)：
	//#define UC1698_SetTC        0x24    //set temp. compensation
	//#define UC1698_TC00    0    //v-bias temp compensation coefficient -0.00%/co
	//#define UC1698_TC05    1    //v-bias temp compensation coefficient -0.05%/co
	//#define UC1698_TC15    2    //v-bias temp compensation coefficient -0.15%/co
	//#define UC1698_TC25    3    //v-bias temp compensation coefficient -0.25%/co
	SendLCD_Ctrl(0x26);
#endif
	OpenBackLight();
}

#if(LCD_DRV	== LCD_DRV_160X160_7529)
static void SetWindow(unsigned char x,unsigned char y,unsigned char x1,unsigned char y1)
{
	unsigned char z = 0;
	if(y>y1)
	{
	   z = y;
           y = y1;
	   y1 = z;
	}
	if(x>x1)
	{
	   z = x;
	   x = x1;
	   x1 = z;
	}
	SendLCD_Ctrl(0x75);	//line address set
	SendLCD_Data(y);
	SendLCD_Data(y1);
	SendLCD_Ctrl(0x15);	//THIRDCOMMAND SET COLUMN
	SendLCD_Data((95+x)/3);   //START COLUMN
	SendLCD_Data((95+x1)/3);  //ENDCOLUMN
}
#endif

void ShowLCD(TRc *pRc)
{
#if(LCD_DRV	== LCD_DRV_160X160_7529)
BYTE i,j;
BYTE n;
BYTE Y_START=0,Y_END=MLCD_HEIGHT;

	if (pRc != NULL )
	{
		Y_START = (BYTE)pRc->Top;
		Y_END	= min(MLCD_HEIGHT,(BYTE)pRc->Height+pRc->Top);
	}
	for(j=Y_START;j<Y_END;++j)
	{//行
		if (0==LcdBuf[j][MLCD_WIDTH/8])
		{//被改写过
			//左边界右边界画一条竖线
			LcdBuf[j][0] |= 0x80;		
			LcdBuf[j][MLCD_WIDTH/8-1] |= 0x01;

			LcdBuf[j][MLCD_WIDTH/8] = 1;
			SetWindow(0,j,MLCD_WIDTH-1,j);
			SendLCD_Ctrl(0x5c);//DATA WRITE
			SendLCD_Data(0x00);
			SendLCD_Data(0x00);
			for(i=0;i<MLCD_WIDTH/8;++i) 
			{//列
				for(n=0;n<8;++n)
				{
					if(LcdBuf[j][i] & (0x80>>n))
					{
						SendLCD_Data(0xff);					
					}					
					else
					{	
						SendLCD_Data(0x00);
					}				
				}
			}
		}
	}
#elif((LCD_DRV	== LCD_DRV_160X160_1698))
int n,i,j;
BYTE byTmp;

	SendLCD_Ctrl(0xf4); //set  column start address
	SendLCD_Ctrl(0x25); //  start address
	SendLCD_Ctrl(0xf6); //  set column end address
	SendLCD_Ctrl(0x5a);	//(0x4f+1)*3=240  5a   //90

	SendLCD_Ctrl(0xf5); //set row start address
	SendLCD_Ctrl(0x00); //start address=0x00
	SendLCD_Ctrl(0xf7); //set row end address
	SendLCD_Ctrl(0x9f); //row end address=9f
	
	SendLCD_Ctrl(0x70); //set row MSB address  0111 RA7 RA6 RA5 RA4
	SendLCD_Ctrl(0x60); //set row LSB address  0110 RA3 RA2 RA1 RA0
	SendLCD_Ctrl(0x12); //set column MSB address  //    12  0001 0 CA6 CA5 CA4
	SendLCD_Ctrl(0x05); //set column LSB address  //37  05  0000 CA3 CA2 CA1 CA0
	SendLCD_Ctrl(0xf8); //inside mode  1111 100AC3 set Windows program mode*/
	for(j=0;j<160;++j)
	{
		LcdBuf[j][0] |= 0x80;		
		LcdBuf[j][MLCD_WIDTH/8-1] |= 0x01;
		for(i=0;i<20;++i) 
		{	
	#if(MLCDMODE == MLM_EXPAND)		
			LcdBuf[16-1][i] = 0xFF;
			if(pAW->ibStatus)						//画状态条线
				LcdBuf[MLCD_HEIGHT-16-1][i] = 0xFF;
			LcdBuf[0][i]		= 0xFF;
			LcdBuf[MLCD_HEIGHT-1][i] = 0xFF;
	#endif
			for(n=0;n<4;++n)
			{
				if(LcdBuf[j][i] & (0x80>>2*n))
					byTmp	= 0xF0;
				else
					byTmp	= 0x00;
				if(LcdBuf[j][i] & (0x80>>(2*n+1)))
					byTmp	|= 0x0F;
				SendLCD_Data(byTmp);
			}
		}
		SendLCD_Data(0x00);
	}
#endif
}

void SendLCD_Ctrl(BYTE command)
{
unsigned int cmd=LCD_CTRL_CMD;

	cmd		= _IOW('L',cmd,BYTE);
	if(lcd_fd >= 0)
		ioctl(lcd_fd, cmd, command);
}

void SendLCD_Data(BYTE data)
{
unsigned int cmd=LCD_CTRL_DATA;

	cmd		= _IOW('L',cmd,BYTE);
	if(lcd_fd >= 0)
		ioctl(lcd_fd, cmd, data);
}

BOOL BackLightIsOn(void)
{
#if(MOS_MSVC)
	return TRUE;
#endif
	return LCDBackLightOpen;
}

void OpenBackLight(void)
{
unsigned int cmd=LCD_CTRL_BACKLIGHT;

	BackLightOpenCnt	= 0;
	cmd		= _IOW('L',cmd,BYTE);
	LCDBackLightOpen	= TRUE;
	if(lcd_fd >= 0)
		ioctl(lcd_fd, cmd,1);
}

void CloseBackLight(void)
{
unsigned int cmd=LCD_CTRL_BACKLIGHT;

	cmd		= _IOW('L',cmd,BYTE);
	LCDBackLightOpen	= FALSE;
	if(lcd_fd >= 0)
		ioctl(lcd_fd, cmd,0);
}

void ContrastBright(WORD wStep)
{
#if(LCD_DRV	== LCD_DRV_160X160_7529)
BYTE byBright[2];
#endif

	switch(wStep)
	{
	case 0://VOLUP 变黑
		wLcdBright+=2;//0.08V
		break;
	case 10:
		wLcdBright+=7;//0.28V
		break;
	case 1://VOLDOWN 变亮
		wLcdBright-=2;//0.08V
		break;
	case 11:
		wLcdBright-=7;
		break;
	}
#if(LCD_DRV	== LCD_DRV_160X160_7529)
	if((wLcdBright<0x114)||(wLcdBright>0x188))
	{
		wLcdBright = 0x138;
	}
	byBright[0] = (BYTE)(wLcdBright>>6);
	byBright[1] = (BYTE)(wLcdBright&0X3F);
	SendLCD_Ctrl(0x30);
	SendLCD_Ctrl(0x81);//0x81 //THREE COMMANDSET REFERENCE VOLTAGE SELECT MODE 
	SendLCD_Data(byBright[1]);// REFERENCE VOLTAGE PARAMETER ;16
	SendLCD_Data(byBright[0]);// SET REFERENCE VOLTAGE PARAMETER ;04
#elif(LCD_DRV	== LCD_DRV_160X160_1698)
	if((wLcdBright<130)||(wLcdBright>230))
	{
		wLcdBright = 185;	//zhj 2015.3.16 默认对比度调整为185
	}
	//	影响对比度因素有以下两点：
	//1，对比度设置
	//2，温补设置
	//对比度设置指令：
	//#define UC1698_SetBR        0xe8   //set lcd bias ratio
	//#define UC1698_SetPM        0x81   //set v-bias potentiometer
	SendLCD_Ctrl(0xe8+1);		//取值范围：0，1，2，3
	SendLCD_Ctrl(0x81);
    SendLCD_Ctrl((BYTE)wLcdBright);         //取值范围：0~255
	//温补设置(建议设置为2)：
	//#define UC1698_SetTC        0x24    //set temp. compensation
	//#define UC1698_TC00    0    //v-bias temp compensation coefficient -0.00%/co
	//#define UC1698_TC05    1    //v-bias temp compensation coefficient -0.05%/co
	//#define UC1698_TC15    2    //v-bias temp compensation coefficient -0.15%/co
	//#define UC1698_TC25    3    //v-bias temp compensation coefficient -0.25%/co
	SendLCD_Ctrl(0x26);
#endif
	eepromWrite(EEPROM_LCD160,(BYTE*)(&wLcdBright),2);
}

