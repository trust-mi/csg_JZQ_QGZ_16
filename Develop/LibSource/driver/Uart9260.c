#include "Flats.h"

static void ChipReset(HPARA hPort);
static void ChipClose(HPARA hPort);
static int	ChipRead (HPARA hPort,char *pBuf ,int nLen);
static int	ChipWrite (HPARA hPort ,char *pBuf ,int nLen);

void ChipReset(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;
BYTE byPhyNo=pPort->byPhyNo;
TDrvInfo *pDI=pPort->pDrvInfo;  
TDrvCfg  *pDC=&SerDrvCfg[byPhyNo];
struct termios new_cfg,old_cfg;
DWORD dwBaud=pDI->dwBaud;
int speed,data_bits=8,parity='E',stop_bits=1;

	if(pDI->nfd < 0)
		pDI->nfd		= open(pDC->szDevName,O_RDWR|O_NOCTTY|O_NDELAY);
	if(pDI->nfd < 0)
	{
		return;
	}
	fcntl(pDI->nfd, F_SETFL, FNDELAY);
	if(tcgetattr(pDI->nfd,&old_cfg) != 0)
	{
		Trace("获取%d #端口属性错误!",byPhyNo);
		return;
	}
	new_cfg	= old_cfg;
	cfmakeraw(&new_cfg);
	new_cfg.c_cflag	&= ~CSIZE;
	data_bits	= pDI->byCharSize;
	switch(pDI->dwFlags&0x30)
	{
	default:	parity	= 'N';	break;
	case 0x20:	parity	= 'E';	break;	//偶检验 
	case 0x10:	parity	= 'O';  break;	//奇校验 
	}
	if(pDI->dwFlags&BIT7)
		stop_bits	= 2;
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
	switch(parity)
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
		new_cfg.c_cflag		&= ~PARODD;
		break;
	}
	if(stop_bits == 2)
		new_cfg.c_cflag		|= CSTOPB;
	else
		new_cfg.c_cflag		&= ~CSTOPB;
	new_cfg.c_cc[VTIME]		= 0;
	new_cfg.c_cc[VMIN]		= 0;

	tcflush(pDI->nfd, TCIFLUSH);
	tcsetattr(pDI->nfd, TCSANOW, &new_cfg);
}

int	ChipRead (HPARA hPort,char *pBuf ,int nLen)
{
TPort *pPort=(TPort*)hPort;
int fd=pPort->pDrvInfo->nfd;

	if(fd < 0)
		return 0;
	return read(fd,pBuf,nLen);
}

int ChipWrite (HPARA hPort,char *pBuf ,int nLen)
{
TPort *pPort=(TPort*)hPort;
int fd=pPort->pDrvInfo->nfd;

	if(fd < 0)
		return 0;
	return write(fd,pBuf,nLen);
}

void ChipClose(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;
WORD wNo=pPort->byPhyNo;
TDrvInfo *pDI=&SerDrvInfo[wNo];

	if(pDI->nfd < 0)
		return;
	close(pDI->nfd);
	pDI->nfd	= -1;
}

BOOL RS485Drv(HPARA hPort)
{
TPort *p=(TPort *)hPort;

	if((DWORD)hPort<MNUM_SERIAL)	
		return TRUE;
	p->fChipReset	= ChipReset;	
	p->fChipClose	= ChipClose;
	p->fChipRead	= ChipRead;
	p->fChipWrite	= ChipWrite;
	return TRUE;
}


