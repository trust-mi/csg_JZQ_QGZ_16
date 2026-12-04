///////////////////////////////////////////////////////////////
//	文 件 名 : SerialConfer.c
//	文件功能 : 车间调试程序
//	作    者 : 游博杰
//	创建时间 : 2015年8月17日
//	项目名称 ：南网项目
//	操作系统 : 
//	备    注 :
//	历史记录 : 版本1.0.0
///////////////////////////////////////////////////////////////
#include "WDebug.h"
#if(__WORKSHOP_DEBUG__)
extern TWorkShopDebugS sgWSD;
int OpenComm(BYTE byPortNo,DWORD wBaud)
{
BYTE byPhyNo=byPortNo;
struct termios new_cfg,old_cfg;
DWORD dwBaud=wBaud;
int speed,data_bits=8,parity='E',stop_bits=1;
int nfd;
char szDevName[30];
#if(MOS_MSVC)
BYTE PortNo[]={2,1,6,0,5,4,3};
#else
BYTE PortNo[]={2,3,6,0,5,1,4};
#endif
	
	sprintf(szDevName,"/dev/ttyS%d",PortNo[byPortNo]);
	nfd		= open(szDevName,O_RDWR|O_NOCTTY|O_NDELAY);
	if(nfd < 0)
	{
		Trace("打开%d #端口错误!",byPhyNo);
		return -1;
	}
	fcntl(nfd, F_SETFL, FNDELAY);
	if(tcgetattr(nfd,&old_cfg) != 0)
	{
		Trace("获取%d #端口属性错误!",byPhyNo);
		return -1;
	}
	new_cfg	= old_cfg;
	cfmakeraw(&new_cfg);
	new_cfg.c_cflag	&= ~CSIZE;
	data_bits	= 8;
	switch(0xff)
	{
	default:	parity	= 'N';	break;
	case 0x20:	parity	= 'E';	break;	//偶检验 
	case 0x10:	parity	= 'O';  break;	//奇校验 
	}
	
	switch(dwBaud)
	{
	case 300	:	speed	= B300;		break;
	case 600	:	speed	= B600;		break;
	default		:	
	case 1200	:	speed	= B1200;	break;
	case 2400	:	speed	= B2400;	break;
	case 4800	:	speed	= B4800;	break;
	case 9600	:	speed	= B9600;	break;
	case 19200	:	speed	= B19200;	break;
	case 38400	:	speed	= B38400;	break;
	case 115200	:	speed	= B115200;	break;
	}
	cfsetispeed(&new_cfg,speed);
	cfsetospeed(&new_cfg,speed);
	if(data_bits == 7)
		new_cfg.c_cflag		|= CS7;
	else
		new_cfg.c_cflag		|= CS8;
	if((sgWSD.terType == _CON_T)
		&&(byPhyNo == 6))
	{//载波偶校验
		parity = 'E';
	}
	switch(parity)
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
	//	new_cfg.c_cflag		&= ~PARODD;
	//	new_cfg.c_cflag		&= ~INPCK;
		break;
	}
	if(stop_bits == 2)
		new_cfg.c_cflag		|= CSTOPB;
	else
		new_cfg.c_cflag		&= ~CSTOPB;
	new_cfg.c_cc[VTIME]		= 0;
	new_cfg.c_cc[VMIN]		= 0;

	tcflush(nfd, TCIFLUSH);
	if(tcsetattr(nfd, TCSANOW, &new_cfg) != 0)
	{
		Trace("激活%d #端口属性错误!",byPhyNo);
	}
	return nfd;
}
void D_module232Init(int nfd,DWORD dwBaute)
{
	struct termios new_cfg,old_cfg;
	int speed;
	
	if(dwBaute == 0)
	{
		dwBaute	= 115200;
	}
	fcntl(nfd, F_SETFL, FNDELAY);
	if(tcgetattr(nfd,&old_cfg) != 0)
		return;
	new_cfg		= old_cfg;
	cfmakeraw(&new_cfg);
	new_cfg.c_cflag	&= ~CSIZE;
	switch(dwBaute)
	{
	default:		speed	= B9600;	break;
	case 19200	:	speed	= B19200;	break;
	case 38400	:	speed	= B38400;	break;
	case 57600	:	speed	= B57600;	break;
	case 115200	:	speed	= B115200;	break;
	}
	cfsetispeed(&new_cfg,speed);//GPRSB9600
	cfsetospeed(&new_cfg,speed);//CDMA-B115200
	new_cfg.c_cflag		|= CS8;
	switch('N')
	{
	default:
	case 'E':
		new_cfg.c_cflag		|= PARENB;
		new_cfg.c_cflag		&= ~PARODD;
		new_cfg.c_iflag		|= INPCK;
		break;
	case 'O':
		new_cfg.c_cflag		|= (PARENB | PARODD);
		new_cfg.c_iflag		|= INPCK;
		break;
	case 'N':
		new_cfg.c_cflag		&= ~PARENB;
		//	new_cfg.c_cflag		&= ~INPCK;
		break;
	}
	new_cfg.c_cflag			&= ~CSTOPB;
	new_cfg.c_cc[VTIME]		= 0;
	new_cfg.c_cc[VMIN]		= 0;
	tcflush(nfd, TCIFLUSH);
	tcsetattr(nfd, TCSANOW, &new_cfg);
}


int	CommRead (int nfd,char *pBuf ,int nLen)
{

	if(nfd < 0)
		return 0;
	return read(nfd,pBuf,nLen);
}

int CommWrite (int nfd,char *pBuf ,int nLen)
{
	if(nfd < 0)
		return 0;
	return write(nfd,pBuf,nLen);
}

void CommClose(int nfd)
{
	if(nfd < 0)
		return;
	close(nfd);
		nfd	= -1;
}

#endif
