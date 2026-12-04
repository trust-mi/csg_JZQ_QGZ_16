 ///////////////////////////////////////////////////////////////
//	文 件 名 :YXAndAnalog.c
//	文件功能 :广西：遥信，直流模拟量采集板通讯 1-5路遥信(遥信共8路，其他3路在主CPU板子上)，两路模拟量采集-0~5v 4~20mA
//			  南网：遥信，1-5路遥信 一些运行灯。
//	作    者 : zsm
//	创建时间 : 2014年9月26日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "YXDaemon.h"
#if(MT_MODULE == MT_DF6203_FK)
//..#if(MD_YXANDANALOG)
static int gnfd=-1;
static WORD ledStatus_GX;

void sys_WriteAnalog(BYTE byAnalogNo,WORD wVal) {}
void YXInit(void)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	memset(pYxTmp,0,sizeof(TYxTmp));
	Trace("YXInit is start");
	ResetYXCJ();
	YX232Init();
	pYxTmp->dwLastTxTime = gdwRunCount; 
	pYxTmp->dwRxOKTime   = gdwRunCount;
	pYxTmp->byOffset=0;
	ledStatus_GX = 0;	
}
void sysYXReadDaemon(void)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	//接收处理
	RxFromeYX();
	if((DWORD)(gdwRunCount-pYxTmp->dwLastTxTime) > 1000)
	{//1秒定时到
//..		almAlarmDaemon();  ?????????????????????
//..		LedDaemon();       ????????????????????????
		LedBDDaemon();     
		if((DWORD)(gdwRunCount-pYxTmp->dwRxOKTime) > 6000)
		{//6秒内没有收到回应，则复位遥控模块
			ResetYXCJ();
			YX232Init();
			pYxTmp->dwRxOKTime	= gdwRunCount;
			pYxTmp->byOffset = 0;
		}
		pYxTmp->dwLastTxTime	= gdwRunCount;
		Tx2YX();
	}
}
void ResetYXCJ(void)
{
#if(!MOS_MSVC)
	//..ST105_RESET  == ZB_RESET
	gpioSet(ST105_RESET,0);
	MySleep(1000);
	gpioSet(ST105_RESET,1);
	MySleep(10);
#endif
}
void YX232Init(void)
{
struct termios new_cfg,old_cfg;
int speed;
TDrvCfg  *pDC=&SerDrvCfg[PORT_YX];

	if(gnfd < 0)
//..		gnfd= open("/dev/ttyS4",O_RDWR|O_NOCTTY|O_NDELAY);
		gnfd = open(pDC->szDevName,O_RDWR|O_NOCTTY|O_NDELAY);
	if(gnfd < 0)
	{
#if(!MOS_MSVC)
		Trace("打开YX端口错误!");
#endif
		return;
	}
	fcntl(gnfd, F_SETFL, FNDELAY);
	if(tcgetattr(gnfd,&old_cfg) != 0)
		return;
	new_cfg		= old_cfg;
	cfmakeraw(&new_cfg);
	new_cfg.c_cflag	&= ~CSIZE;
	switch(4800)
	{
	default:		speed	= B4800;	break;
	case 9600	:	speed	= B9600;	break;
	case 1200	:	speed	= B1200;	break;
	}
	cfsetispeed(&new_cfg,speed);
	cfsetospeed(&new_cfg,speed);//CDMA-B115200
	new_cfg.c_cflag		|= CS8;
	switch('E')
	{
	default:
	case 'E':
		new_cfg.c_cflag		|= PARENB;
		new_cfg.c_cflag		&= ~PARODD;
		new_cfg.c_cflag		|= INPCK;
		break;
	case 'O':
		new_cfg.c_cflag		|= (PARENB | PARODD);
		new_cfg.c_cflag		|= INPCK;
		break;
	case 'N':
		new_cfg.c_cflag		&= ~PARENB;
		new_cfg.c_cflag		&= ~PARODD;
	//	new_cfg.c_cflag		&= ~INPCK;
		break;
	}
	new_cfg.c_cflag			&= ~CSTOPB;
	new_cfg.c_cc[VTIME]		= 0;
	new_cfg.c_cc[VMIN]		= 0;
	tcflush(gnfd, TCIFLUSH);
	tcsetattr(gnfd, TCSANOW, &new_cfg);
}

void RxFromeYX(void)
{
//从模块处接收数据
TYxTmp *pYxTmp =pRI->YxTmp;
DWORD dwRc,dwNo;
BYTE byCRC,byRxCRC;
int nRc = -1;
//..test

#if(MOS_MSVC)
	if((Var.bySysInit & BIT2) == 0)	//第一次正确接收到数据后初始化遥信。
		YxHWInit();
#endif
	if(pYxTmp->byRxWptr >= 64)
		pYxTmp->byRxWptr	= 0;
	if(gnfd>=0)
		nRc	= read(gnfd,&pYxTmp->RxBuf[pYxTmp->byRxWptr],64-pYxTmp->byRxWptr);
	else
		return;
	if(nRc > 0)
	{
		pYxTmp->byRxWptr	+= nRc;
		while(pYxTmp->byRxWptr >= 19)
		{//检索有效帧
			dwRc	= SearchHead2(pYxTmp->RxBuf,pYxTmp->byRxWptr,0,0xEB,1,0x90);
			if(dwRc>47) //..64-17
			{
				memset(pYxTmp->RxBuf,0,64);
				pYxTmp->byRxWptr	= 0;
				pYxTmp->byRxWptr = 0;
				return;
			}
			if((pYxTmp->RxBuf[dwRc] == 0xEB)&&(pYxTmp->RxBuf[dwRc+1] == 0x90)&&(pYxTmp->RxBuf[dwRc+2]==0x82))
			{
				byCRC = CheckSum(&pYxTmp->RxBuf[dwRc],pYxTmp->RxBuf[dwRc+4]);
				byRxCRC =  pYxTmp->RxBuf[dwRc+18];
				if(byCRC==byRxCRC)
				{
					if(pYxTmp->RxBuf[dwRc+3]==pYxTmp->byOffset)	
					{//帧序列号正确，处理此帧
						pYxTmp->dwRxOKTime	= gdwRunCount;
						pYxTmp->byOffset++;
						//接收数据处理
					//..	Trace("%x,%x,%x,%x,%x,%x",pYxTmp->RxBuf[dwRc],pYxTmp->RxBuf[dwRc+1],pYxTmp->RxBuf[dwRc+2],pYxTmp->RxBuf[dwRc+3],pYxTmp->RxBuf[dwRc+4],pYxTmp->RxBuf[dwRc+5]);
					//..	Trace("%x,%x,%x,%x,%x,%x",pYxTmp->RxBuf[dwRc+6],pYxTmp->RxBuf[dwRc+7],pYxTmp->RxBuf[dwRc+8],pYxTmp->RxBuf[dwRc+9],pYxTmp->RxBuf[dwRc+10],pYxTmp->RxBuf[dwRc+11]);
					//..	Trace("%x,%x,%x,%x,%x,%x,%x",pYxTmp->RxBuf[dwRc+12],pYxTmp->RxBuf[dwRc+13],pYxTmp->RxBuf[dwRc+14],pYxTmp->RxBuf[dwRc+15],pYxTmp->RxBuf[dwRc+16],pYxTmp->RxBuf[dwRc+17],pYxTmp->RxBuf[dwRc+18]);	
						sys_WriteYX(dwRc);	
						if((Var.bySysInit & BIT2) == 0)	//第一次正确接收到数据后初始化遥信,以前遥信，脉冲不可用。
						{
							YxHWInit();
						}
					}
					else
					{//帧序列号不正确，则帧序列号不增加，继续要这帧的
						pYxTmp->dwRxOKTime	= gdwRunCount;
						//继续要这帧数据，不做处理这里
					}
				}
				dwRc	+= 19;
			}
			else if(dwRc == 0)
				dwRc++;
			for(dwNo=dwRc;dwNo<pYxTmp->byRxWptr;dwNo++)
				pYxTmp->RxBuf[dwNo-dwRc]	= pYxTmp->RxBuf[dwNo];
			pYxTmp->byRxWptr	= (BYTE)(pYxTmp->byRxWptr-dwRc);
		}
	}
}
void Tx2YX(void)
{
TYxTmp *pYxTmp =pRI->YxTmp;
BYTE TxBuf[8];
BYTE byCRC;	
BYTE byYKLedStu;

	TxBuf[0]	= 0xEB;
	TxBuf[1]	= 0x90;
	TxBuf[2]	= 0x02;			//..读数据
	TxBuf[3]	= pYxTmp->byOffset;
	TxBuf[4]	= 7;
	byYKLedStu =	ReadYKLed();  
	TxBuf[5]	= byYKLedStu;
	TxBuf[6]	= 0;
	byCRC		= CheckSum(TxBuf,7);
	TxBuf[7]	= byCRC;

	if(gnfd >= 0)
		write(gnfd,TxBuf,8);

}

void sys_WriteYX(DWORD dwRc)
{
TYxTmp *pYxTmp =pRI->YxTmp;
	BYTE byI;
//..	DWORD dwData;
	DWORD dwPulsNumTmp=0;

	pYxTmp->byYXStatusFromModule		= pYxTmp->RxBuf[dwRc+5];
	pYxTmp->byYXBWStatusFromModule	= pYxTmp->RxBuf[dwRc+6];
	for(byI=0;byI<5;byI++)
	{
		dwPulsNumTmp = (DWORD)pYxTmp->RxBuf[dwRc+7+byI];
		if(dwPulsNumTmp>=255)
			dwPulsNumTmp = 0;
		pYxTmp->dwPulsNum[byI]+=dwPulsNumTmp&0x000000FF;
		pYxTmp->RxBuf[dwRc+7+byI] = 0;
		dwPulsNumTmp = 0;
	}
	pYxTmp->wAnalogI =	MW(pYxTmp->RxBuf[dwRc+13],pYxTmp->RxBuf[dwRc+12]);
	pYxTmp->wAnalogU =	MW(pYxTmp->RxBuf[dwRc+15],pYxTmp->RxBuf[dwRc+14]);
	/*
	dwData = (p->wAnalogI*5*100)/0x3FF;
	p->wAnalogI = (short)(dwData/200);
	*/
	sys_WriteAnalog(2,pYxTmp->wAnalogI);
	/*
	dwData = (p->wAnalogU*5*100)/0x3FF;
	p->wAnalogU = (short)(dwData/200);
	*/
	sys_WriteAnalog(1,pYxTmp->wAnalogU);
//..	Trace("dwPuls=%d,%d,%d,%d,%d,%d",p->dwPulsNum[0],dwPulsNumTmp,p->byYXStatusFromModule,p->byYXBWStatusFromModule,p->wAnalogI,p->wAnalogU);
//..	Trace("uI=%d,%d,%d,%d,%d,%d",p->RxBuf[dwRc+12],p->RxBuf[dwRc+13],p->RxBuf[dwRc+14],p->RxBuf[dwRc+15],p->wAnalogI,p->wAnalogU);
	pYxTmp->wYXModuleVer = MW(pYxTmp->RxBuf[dwRc+17],pYxTmp->RxBuf[dwRc+16]);
//..	YXModuleVer = pYxTmp->wYXModuleVer;
}
BYTE ReadYKLed(void)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	BYTE byYKledData;
	byYKledData = pYxTmp->byLedStatusToModule;
	return byYKledData;
}
void LedOff_GX(BYTE byLedType)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	ledStatus_GX	&= ~(byLedType);
	pYxTmp->byLedStatusToModule &= ~(byLedType);	
}
void LedOn_GX(BYTE byLedType)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	ledStatus_GX	|= (byLedType);
	pYxTmp->byLedStatusToModule	|= (byLedType);
}
void LedFlicker_GX(BYTE byLedType)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	if(ledStatus_GX & (byLedType))
	{
		ledStatus_GX	&= ~(byLedType);
		pYxTmp->byLedStatusToModule &= ~(byLedType);	

	}
	else
	{
		ledStatus_GX	|= (byLedType);
		pYxTmp->byLedStatusToModule	|= (byLedType);
	}
}
static BYTE byLedStatus2T = 0x00;
void SetTestLedStatus(BYTE	byS)
{
	byLedStatus2T |= byS;
}
void ClrLed(void)
{
	byLedStatus2T = 0x00;
}
void LedBDDaemon(void)
{
#if(__WORKSHOP_DEBUG__)
	LedOn_GX(byLedStatus2T);	
#else
	TSysCfg *pCfg=&gSysCfg;
	if((pCfg->wFlag_Ctrl&BIT0) == 0)
		LedOff_GX(LED_BD);
	else
		LedOn_GX(LED_BD);
#endif

}
//..BIT0-YX1 BIT1-YX2 BIT2-YX3 BIT3-YX4 BIT7-YX5-门节点
BYTE sysYXReadFromModule(void)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	BYTE byYXStatus,byYXStatus1;

//..	byYXStatus = (pYxTmp->byYXStatusFromModule)&0x1F;
	byYXStatus = (pYxTmp->byYXStatusFromModule)&0x0F;
	byYXStatus1 = (((pYxTmp->byYXStatusFromModule)&0x10)<<3)&0x80;
	return (byYXStatus|byYXStatus1);
}

WORD sysYXReadVer(BYTE byFlag)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
	if(0 == pYxTmp->wYXModuleVer)
		return 0;
	if(byFlag)
		return HIBYTE(pYxTmp->wYXModuleVer);
	return LOBYTE(pYxTmp->wYXModuleVer);
}

DWORD sysPulsReadFromModule(BYTE byNo)
{
	TYxTmp *pYxTmp =pRI->YxTmp;
#if(MOS_MSVC)
	static DWORD dwPulsNum = 0;
#else
	DWORD dwPulsNum = 0;
#endif
	
	if(byNo>=5)
		byNo =4;
#if(MOS_MSVC)
	if(byNo==0)
		dwPulsNum++;
		pYxTmp->wAnalogI = 4;
		sys_WriteAnalog(2,pYxTmp->wAnalogI);
		pYxTmp->wAnalogU = 498;
 		sys_WriteAnalog(1,pYxTmp->wAnalogU);
#else
	dwPulsNum =  (DWORD)pYxTmp->dwPulsNum[byNo];
#endif
	return dwPulsNum;
}
#endif