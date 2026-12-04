#include "Flats.h"
#include <string.h>
const BYTE BIT8_R1[]={
	0x1,		0x2,		0x4,		0x8,
	0x10,		0x20,		0x40,		0x80};

const BYTE BIT8_L1[]={
	0x80,		0x40,		0x20,		0x10,
	0x8,		0x4,		0x2,		0x1};

const DWORD BIT32_R1[]={
	0x1,		0x2,		0x4,		0x8,
	0x10,		0x20,		0x40,		0x80,
	0x100,		0x200,		0x400,		0x800,
	0x1000,		0x2000,		0x4000,		0x8000,
	0x10000,	0x20000,	0x40000,	0x80000,
	0x100000,	0x200000,	0x400000,	0x800000,
	0x1000000,	0x2000000,	0x4000000,	0x8000000,
	0x10000000,	0x20000000,	0x40000000,	0x80000000};

WORD MW(BYTE Hi,BYTE Lo)
{
WORD x;
BYTE *p=(BYTE *)&x;
#if(MDATATYPE==MFF_68K)
	p[0]=Hi;
	p[1]=Lo;
#else
	p[1]=Hi;
	p[0]=Lo;
#endif
	return x;
}
DWORD MDW(BYTE HH,BYTE HL,BYTE LH,BYTE LL)
{
DWORD x;
BYTE *p=(BYTE *)&x;
#if(MDATATYPE==MFF_68K)
	p[0]=HH;
	p[1]=HL;
	p[2]=LH;
	p[3]=LL;
#else
	p[3]=HH;
	p[2]=HL;
	p[1]=LH;
	p[0]=LL;
#endif
	return x;
}

DWORD MDW2(WORD H,WORD L)
{
	return MDW( HIBYTE(H), LOBYTE(H), HIBYTE(L), LOBYTE(L) );
}

WORD SwapWord(WORD iw)
{
WORD w;
BYTE *sp=(BYTE *)&iw;
BYTE *dp=(BYTE *)&w;

	dp[0]=sp[1];
	dp[1]=sp[0];
	return w;
}

DWORD SwapDWord(DWORD idw)
{
DWORD dw;
BYTE *sp=(BYTE *)&idw;
BYTE *dp=(BYTE *)&dw;
	dp[0]=sp[3];
	dp[1]=sp[2];
	dp[2]=sp[1];
	dp[3]=sp[0];
	return dw;
}

void MySleep(DWORD dwMSecond)
{
	if(dwMSecond == 0)
		return;	
	dwMSecond--;
	usleep(dwMSecond*1000);
}

DWORD SearchHead1(HPARA hBuf, DWORD Len,DWORD Offset1,BYTE Key1)
{
BYTE *Buf = (BYTE *)hBuf;
DWORD i;
	for(i=0;i<(DWORD)(Len-Offset1);i++)
	{
		if(Buf[Offset1+i]==Key1)
			return i;
	}
	return i;
}

DWORD SearchHead2(HPARA hBuf, DWORD Len,DWORD Offset1,BYTE Key1,DWORD Offset2,BYTE Key2)
{
BYTE *Buf = (BYTE *)hBuf;
DWORD i;
DWORD MLen;
	if(Offset1<Offset2)
		MLen=Offset2;
	else
		MLen=Offset1;

	for(i=0;i<(DWORD)(Len-MLen);i++)
	{
		if(Buf[Offset1+i]==Key1&&Buf[Offset2+i]==Key2)
			return i;
	}
	return i;
}

//Bcd转换为Bin
//*******************************************************************************************//
//  函数名称：BCDTOBIN                                  
//  函数功能：将一个字节的BCD码转化为BIN码              
//  输入参数：BYTE byIn,输入的一个字节            
//  返回值：  BYTE byOut,输出的一个字节                
//*******************************************************************************************//
BYTE   Bcd2Bin(BYTE byIn)
{//OK
	BYTE byOut;
	byOut=((byIn>>4)&0xf)*10+(byIn&0xf);
	return byOut;
}

//*******************************************************************************************//
//  函数名称：BCDTOBIN                                
//  函数功能：将一个字的BCD码转化为BIN码                 
//  输入参数：WORD wIn,输入的一个字                      
//  返回值：  WORD wOut,输出的一个字                       
//*******************************************************************************************//
WORD WBcd2Bin(WORD wIn)
{//OK
BYTE byHigh,byLow;
WORD wOut;
	byHigh=HIBYTE(wIn);
	byLow=LOBYTE(wIn);
	wOut=((byHigh>>4)&0xf)*1000+(byHigh&0xf)*100+((byLow>>4)&0xf)*10+(byLow&0xf);
	return wOut;
}

DWORD DWBcd2Bin(DWORD dwIn)
{//NO TEST
BYTE HH,HL,LH,LL;
DWORD dwOut;
	HH=HHBYTE(dwIn);
	HL=HLBYTE(dwIn);
	LH=LHBYTE(dwIn);
	LL=LLBYTE(dwIn);
//12345678
	dwOut=
		 ((HH>>4)&0x0F)*10000000 +
		 (HH&0x0F)*1000000 +
		 ((HL>>4)&0x0F)*100000 +
		 (HL&0x0F)*10000 +
		 ((LH>>4)&0x0F)*1000 +
		 (LH&0x0F)*100 +
		 ((LL>>4)&0x0F)*10 +
		 (LL&0x0F);
			
	return dwOut;
}

//Bin转换为Bcd
BYTE   Bin2Bcd(BYTE byIn)
{
BYTE byOut;
BYTE d1,d2;
	d1=byIn/10;
	d2=byIn%10;
	byOut=d1;
	byOut<<=4;
	byOut+=d2;
	return byOut;
}

WORD  WBin2Bcd(WORD wIn)
{
WORD wOut;
WORD d[4];
int i;
	for(i=3;i>=0;i--)
	{
		d[i]=wIn%10;
		wIn/=10;
	}
	wOut=0;
	for(i=0;i<4;i++)
	{
		wOut<<=4;
		wOut+=d[i];
	}
	return wOut;
}

DWORD DWBin2Bcd(DWORD dwIn)
{
DWORD dwOut;
DWORD d[8];
int i;
	for(i=7;i>=0;i--)
	{
		d[i]=dwIn%10;
		dwIn/=10;
	}
	dwOut=0;
	for(i=0;i<8;i++)
	{
		dwOut<<=4;
		dwOut+=d[i];
	}
	return dwOut;
}

//BCD到十进制数
BYTE Bcd2Dec(BYTE byBcd)
{
	if((byBcd>='0')&&(byBcd<='9'))
	{
		return byBcd-'0';
	}
	
	if((byBcd>='A')&&(byBcd<='F'))
	{
		return byBcd-'A'+10;
	}

	if((byBcd>='a')&&(byBcd<='f'))
	{
		return byBcd-'a'+10;
	}
	return 0;
}

//十进制数到BCD
BYTE Dec2Bcd(BYTE byDec)
{
	if(byDec<=9)
	{
		return byDec+'0';
	}
	
	if((byDec>=0xa)&&(byDec<=0x0f))
	{
		return byDec+'A'-10;
	}
	return '0';
}

//在pBuf的DotNo处设置标记点
void SetDot  (BYTE *pBuf,  DWORD DotNo,DWORD dwMax)
{
DWORD ByteNo; //DotNo所处的字节号
DWORD BitNo;  //DotNo在字节内所处的位号
	
	if(INVALIDB(pBuf))
		return;

	if(DotNo>= dwMax )//越界
      	return ;

    ByteNo = DotNo>>3;
	BitNo  = DotNo&0x7;

	pBuf[ByteNo] |= BIT8_L1[BitNo];
}

//在pBuf的DotNo处清除标记点
void ClearDot(BYTE *pBuf,DWORD DotNo,DWORD dwMax)
{
	DWORD ByteNo; //DotNo所处的字节号
	DWORD BitNo;  //DotNo在字节内所处的位号
 	
	if(INVALIDB(pBuf))
		return;

	if(DotNo>= dwMax )//越界
      	return ;
	
    ByteNo = DotNo>>3;
	BitNo  = DotNo&0x7;

	pBuf[ByteNo] &= ~BIT8_L1[BitNo];
}

//获取pBuf的DotNo处标记点
BYTE GetDot  (BYTE *pBuf, DWORD DotNo,DWORD dwMax)
{
	DWORD ByteNo; //DotNo所处的字节号
	DWORD BitNo;  //DotNo在字节内所处的位号

	if(INVALIDB(pBuf))
		return 0;
	if(DotNo>= dwMax )//越界
      	return 0;

    ByteNo = DotNo>>3;
	BitNo  = DotNo&7;

	return pBuf[ByteNo] & BIT8_L1[BitNo];
}

int a2i(char *p,int MaxLen)
{//MaxLen:最大长度
int iRc=0;

    if(MaxLen==0)
		MaxLen=10000;
	while((*p) && (MaxLen--))
	{
		if ((*p<'0')||(*p>'9'))
		{//非数字停止
			return iRc;
		}
		iRc	*= 10;
		iRc	+= *p-'0';
		p++;
	}
	return iRc;
}

BYTE AscII2Bin(BYTE byData)
{
	if ( byData<'0'||byData>'9' )
	{
		return 0;
	}
	return byData-'0';
}
//X的Y次方
DWORD XY( BYTE byX, BYTE byY )
{
DWORD dwVal=1;
BYTE byInd;
	for ( byInd=0; byInd<byY; ++byInd )
	{
		dwVal *= byX;
	}
	return dwVal;
}
//从左至右遇到第一个非数字停止
//如 123bcd455 返回123
DWORD Asc2Bin(BYTE * pbyBuf,BYTE byLen)
{
BYTE byInd, byStop=0;
DWORD dwVal=0;

	for ( byInd=0; byInd<byLen; ++byInd )
	{
		if ( (pbyBuf[byInd]>='0'&&pbyBuf[byInd]<='9')) 
		{
			++byStop;
			continue;
		}
		if ( pbyBuf[byInd]=='.')
		{
			continue;
		}
		break;
	}
	for ( byInd=0; byInd<byStop; ++byInd )
	{
		dwVal += ( ( AscII2Bin(pbyBuf[byInd]) ) * ( XY(10,(BYTE)(byStop-byInd-1)) ) );
	}
	return dwVal;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetNetInfo
//	函数功能 : 读取网络配置信息
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年11月12日
//	返 回 值 : int
//	参数说明 : DWORD *pdwIP,
//				DWORD *pdwMask,
//				BYTE *pHWAddr
///////////////////////////////////////////////////////////////
int GetNetInfo(DWORD *pdwIP,DWORD *pdwMask,BYTE *pHWAddr)   
{   
int sock_get_ip;   
struct   sockaddr_in *sin;   
struct   ifreq ifr_ip;      
BYTE byI;
  
    if ((sock_get_ip=socket(AF_INET, SOCK_STREAM, 0)) == -1)   
         return -1;   
    memset(&ifr_ip, 0, sizeof(ifr_ip));      
    strncpy(ifr_ip.ifr_ifrn.ifrn_name, "eth0", sizeof(ifr_ip.ifr_ifrn.ifrn_name) - 1);      
	if( (ioctl( sock_get_ip, SIOCGIFHWADDR, &ifr_ip)) < 0)   
	{
		close( sock_get_ip );   
		return 3;
	}
	for(byI=0;byI<6;byI++)
		pHWAddr[byI]	= ifr_ip.ifr_ifru.ifru_hwaddr.sa_data[byI];
    if( ioctl( sock_get_ip, SIOCGIFADDR, &ifr_ip) < 0 )      
    {      
		close( sock_get_ip );   
		*pdwIP = 0;
		*pdwMask= 0;
        return -1;      
    }        
    sin = (struct sockaddr_in *)&ifr_ip.ifr_ifru.ifru_addr;      
	*pdwIP	= SwapDWord(sin->sin_addr.s_addr);
	if( (ioctl( sock_get_ip, SIOCGIFNETMASK, &ifr_ip)) < 0)   
    {   
		close( sock_get_ip ); 
		*pdwMask = 0;
        return 1;   
    }   
	sin = (struct sockaddr_in *)&ifr_ip.ifr_ifru.ifru_netmask;      
	*pdwMask= SwapDWord(sin->sin_addr.s_addr);
    close( sock_get_ip );   
    return 7;   
}  

static void handle_pipe(int sig)   
{   
}

void reSetSIGPIPE(void)
{
#if(!MOS_MSVC)
struct sigaction action;   

	action.sa_handler = handle_pipe;   
	sigemptyset(&action.sa_mask);   
	action.sa_flags = 0;   
	sigaction(SIGPIPE, &action, NULL);  
	sigaction(SIGIO, &action, NULL);  
#endif
}


int SetIfAddr(DWORD dwIP, DWORD dwMask,DWORD dwGateway,BYTE byChangeBit)
{
#if(!MOS_MSVC)
int fd;
int rc=0,ret;
struct ifreq ifr; 
struct sockaddr_in *sin;
struct rtentry  rt;
BYTE HWAddr[6]; 
char cmd[128],szGateWay[30];
DWORD dwSAddrSelf;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if(fd < 0)
    {
		return -1;     
    }
    memset(&ifr,0,sizeof(ifr)); 
    strncpy(ifr.ifr_ifrn.ifrn_name, "eth0", sizeof(ifr.ifr_ifrn.ifrn_name) - 1); 
	ifr.ifr_ifru.ifru_flags &= ~IFF_UP ;   
    //get the status of the device   
    if( ioctl( fd, SIOCSIFFLAGS, &ifr ) < 0 )   
	{
        rc	|= BIT0;     
	}
	ifr.ifr_addr.sa_family = ARPHRD_ETHER;
	sleep(4);
	sys_SysParaRead(BIT6, &dwSAddrSelf );
	HWAddr[0]	= 0x00;
	HWAddr[1]	= 0xDF;
	HWAddr[2]	= HHBYTE(dwSAddrSelf);
	HWAddr[3]	= HLBYTE(dwSAddrSelf);
	HWAddr[4]	= LHBYTE(dwSAddrSelf);
	HWAddr[5]	= LLBYTE(dwSAddrSelf);
	memcpy((unsigned char *)ifr.ifr_ifru.ifru_hwaddr.sa_data, HWAddr, 6);
	if( (ioctl( fd, SIOCSIFHWADDR, &ifr)) < 0)   
	{
        rc	|= BIT1;     
	}
	sin = (struct sockaddr_in*)&ifr.ifr_ifru.ifru_addr;   
	sin->sin_family = AF_INET;     
	sin->sin_addr.s_addr	= SwapDWord(dwIP);
    //ipaddr
	if ((byChangeBit&BIT0)&&(dwIP != 0))
	{//IP改动
		if(ioctl(fd,SIOCSIFADDR,&ifr) < 0)   
		{     
			rc	|= BIT2;     
		}
	}
    //netmask
	sin->sin_addr.s_addr	= SwapDWord(dwMask);
 	if ((byChangeBit&BIT1)&&(dwMask!= 0))
	{//掩码改动
	   if(ioctl(fd, SIOCSIFNETMASK, &ifr) < 0)
		{
			rc	|= BIT3;     
		}
	}
    //gateway
	if(dwGateway == 0)
		dwGateway	= (dwIP&0xFFFFFF00)+1;
/*	if(dwGateway)
    {
		memset(&rt, 0, sizeof(struct rtentry));
		sin = (struct sockaddr_in *) &rt.rt_gateway;
        sin->sin_family = AF_INET;
        sin->sin_addr.s_addr = SwapDWord(dwGateway);
		//.memcpy ( &rt.rt_gateway, sin, sizeof(struct sockaddr_in));

		((struct sockaddr_in *)&rt.rt_dst)->sin_family		= AF_INET;
		((struct sockaddr_in *)&rt.rt_genmask)->sin_family	= AF_INET;

		rt.rt_dev = "eth0";
		rt.rt_flags = RTF_GATEWAY|RTF_UP;
		if (ioctl(fd, SIOCADDRT, &rt)<0)
		{
			rc	|= BIT4;     
		}
	}*/
	ifr.ifr_ifru.ifru_flags |= IFF_UP |IFF_RUNNING;   
    //get the status of the device   
    if( ioctl( fd, SIOCSIFFLAGS, &ifr ) < 0 )   
    {   
		rc	|= BIT5;     
    }   
    close(fd);
 	if (byChangeBit&BIT2)
	{//网关改动
		if(dwGateway == 0)
			dwGateway	= (dwIP&0xFFFFFF00)+1;
		if(dwGateway == 0)
			return rc;
		sprintf(szGateWay,"%d.%d.%d.%d",HHBYTE(dwGateway),HLBYTE(dwGateway),LHBYTE(dwGateway),LLBYTE(dwGateway));
		strcpy(cmd, "route del default gw ");   
		strcat(cmd, szGateWay); 
	//.	Trace("%s",cmd);	
		ret = system(cmd);   
		if(ret < 0)   
		{   
			Trace("route error 1");   
			return -1;   
		}   
		strcpy(cmd, "route add default gw ");   
		strcat(cmd, szGateWay);   
		ret = system(cmd);   
		if(ret < 0)   
		{   
			Trace("route error 2");   
			return -1;   
		}  
	}
    return rc;
#else
	return 0;
#endif
}

BOOL IsNullBuf(BYTE *pBuf, DWORD dwLen)
{
DWORD dwNo;

	if(NULLP == pBuf)
		return TRUE;
	for(dwNo=0;dwNo<dwLen;dwNo++)
	{
		if(pBuf[dwNo] != 0)
			return FALSE;
	}
	return TRUE;
}

/*****************************************
*	将缓冲区中数据反序处理
******************************************/
void InvertBuf(WORD wBufLen, BYTE *pBuf)
{
WORD i,L;
BYTE b;

	L = wBufLen / 2;
	for(i=0; i<L; i++)
	{
		b = pBuf[i];
		pBuf[i] = pBuf[wBufLen-i-1];
		pBuf[wBufLen-i-1] = b;
	}
}

