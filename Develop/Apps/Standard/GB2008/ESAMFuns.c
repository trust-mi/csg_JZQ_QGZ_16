#include "Flats.h"
#if((ESAM_TP == ESAM_GDW))
#include "ESAMFuns.h"
//#include "../GB2008/GB2008Base.h"
//.#include "../GB2008/GB2008Funs.h"
#define MAX_BUF_NUM 2048
#define ESAM_V1 0x11
#define ESAM_V2 0x22
#define ESAM_V ESAM_V2
#define SPI_RESUME				0
#define SPI_SHUTDOWN			1
#define SPI_CS_0				2
#define SPI_CS_1				3

extern BYTE g_HaveESAM;
extern DWORD GetMacCalcLength(GB28_FULL_FRAME_AFN_BASE *pAfnBase );
extern BOOL IsGroupAddr(WORD wAddr );
extern AFN_TYPE GetAFNType(GB28_FULL_FRAME_AFN_BASE *pAfnBase );
extern void InversionBuf(DWORD BufLen, BYTE *pBuf);
static BYTE ESAMBuf[MAX_BUF_NUM],bySend[MAX_BUF_NUM];
static BYTE calc_lrc(BYTE* buf, DWORD dwlen);
static int nfd_esam=-1;
static int nfd_esam_c=-1;
extern BOOL TSend_Data( BYTE *buf, DWORD dwSize );
extern DWORD TRecv_Data( BYTE *rBuf, DWORD dwSize,DWORD dwRxTimeOut ,BYTE byType);
#if(ESAM_V==ESAM_V2)
/*
#define SPI_RESUME				0
#define SPI_SHUTDOWN			1
#define SPI_CS_0				2
#define SPI_CS_1				3
#define IMAGE_NUM_SPI           'i'
#define SPI_CTL                 _IOW(IMAGE_NUM_SPI,0x7f,unsigned int)
*/
static BOOL ESAMModeCtl(BYTE ByFlag)
{
	int ll;
	DWORD Flag  = (DWORD)ByFlag ;
	if(nfd_esam_c>=0)
	{
		ll = ioctl(nfd_esam_c, _IOW('i',0x7f,DWORD),&Flag);
		return TRUE;
	}
	else
		return FALSE;		
}
#endif


static void InitESAM2(void)
{
#if !MOS_LINUX
    nfd_esam = 1;
	nfd_esam_c = 1;
#endif
	if(nfd_esam < 0)
		nfd_esam		= open("/dev/esam",O_RDWR|O_NOCTTY|O_NDELAY);
	if(nfd_esam < 0)
	{
		Trace("打开ESAM 端口错误!");
		return;
	}
#if(ESAM_V==ESAM_V2)	
	if(nfd_esam_c < 0)
		nfd_esam_c		= open("/dev/spi_c",O_RDWR|O_NOCTTY|O_NDELAY);
	if(nfd_esam_c < 0)
	{
		Trace("打开ESAM 字符端口错误!");
		return;
	}
#endif
#if(ESAM_V==ESAM_V1)
	//复位ESAM芯片(硬件复位)
	SM_P(MPV_EEPROM);
	gpioSet(ESAM_DATA_EN,1);
	gpioSet(ESAM_PW_EN2,1);
	MySleep( 200 );
	gpioSet(ESAM_PW_EN2,0);
	gpioSet(ESAM_DATA_EN,0);
	MySleep(50);
	SM_V(MPV_EEPROM);
#else
	//复位ESAM芯片(硬件复位)
	Trace("Esam reset 2");
	SM_P(MPV_EEPROM);
	ESAMModeCtl(SPI_SHUTDOWN);		//..SPI in out clk置成io口方式 且置低
	ESAMModeCtl(SPI_CS_0);			//cs置低
	gpioSet(ESAM_PW_EN2,1);			//关电源
	MySleep( 900 );					//..波形上看需要800ms
	gpioSet(ESAM_PW_EN2,0);			//..开电源
	ESAMModeCtl(SPI_CS_1);			//..cs拉高	
	ESAMModeCtl(SPI_RESUME);		//SPI in out clk置成spi模式
	MySleep(50);
	SM_V(MPV_EEPROM);	
#endif
	//终端共享文件写操作
	//TESAM_WriteShareFile();
}

//////////////////////////////////////////////////////////////
//	函 数 名 : InitESAM
//	函数功能 : 初始化ESAM芯片
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2011年1月7日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL InitESAM(void)
{//初始化
	nfd_esam	= -1;
	return ResetYff();
}

BOOL ResetYff(void)
{//复位
	InitESAM2();
	return TRUE;
}

BOOL TSend_Data( BYTE *buf, DWORD dwSize )
{
DWORD dwTimeCount=0,dwMaxTime=3000;
int nRc;

	if(nfd_esam < 0)
		return FALSE;
	if(dwSize >= MAX_BUF_NUM)
		return FALSE;
	memcpy(ESAMBuf,buf,dwSize);
	ESAMBuf[dwSize]	= calc_lrc(&buf[1],dwSize-1)^0xff;
	//发送
	while(1)
	{
		nRc	= write(nfd_esam,ESAMBuf,dwSize+1);
		if( nRc == (dwSize+1))		
		{
			return TRUE;						
		}		
		else
		{
			dwTimeCount	+= 100;
			MySleep(100);
			if(dwTimeCount > dwMaxTime)
			{
				InitESAM2();
				return FALSE;
			}		
		}		
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////
//	函 数 名 : TRecv_Data
//	函数功能 : 接收ESAM芯片
//	处理过程 : 
//	备    注 : 加入接收数据校验(jjy)
//	作    者 : 
//	时    间 : 2011年1月7日
//	返 回 值 : DWORD
//	参数说明 : 
//			BYTE *rBuf  返回数据指针
//			DWORD dwSize 返回长度
//			DWORD dwRxTimeOut 接收超时时间
//			byType 0 响应状态码 1 数据域
///////////////////////////////////////////////////////////////
DWORD TRecv_Data( BYTE *rBuf, DWORD dwSize,DWORD dwRxTimeOut,BYTE byType )
{
DWORD dwTimeOut2=0;
int nRc;
BYTE byStatus[10]={0},byTmp;
WORD wlen=0;//数据长度
	
	if(dwRxTimeOut < 3000)
		dwRxTimeOut	= 3000;
	CHECKPTR(rBuf, 0);
	while(dwTimeOut2 < dwRxTimeOut)
	{
		MySleep(10);
		dwTimeOut2	+= 10;
		nRc	= read(nfd_esam,&byStatus[0],8);
		if (nRc < 8)
		{
			continue;
		}
		nRc	= SearchHead1(byStatus,8,0,0x55);
		if (nRc >= 4)
		{
			continue;
		}
		if (byType == 0)
		{			
			memcpy( rBuf, &byStatus[nRc+1], 2 );
			return 2;
		}
		nRc	= read( nfd_esam,ESAMBuf,min(MAX_BUF_NUM,dwSize+11));
		if(nRc > 0)
		{
			//需要检验数据合法性
			nRc = SearchHead1(ESAMBuf,8,0,0x55);
			if (nRc >= 4)
			{
				continue;
			}
			wlen	= MW(ESAMBuf[nRc+3],ESAMBuf[nRc+4]);
			byTmp	= calc_lrc(&ESAMBuf[nRc+1],wlen+4)^0xff;
			if(byTmp != ESAMBuf[nRc+5+wlen])
				continue;
			if(wlen > dwSize)
				wlen = dwSize;
			memcpy( rBuf, &ESAMBuf[nRc+5], wlen );
			return wlen;
		}			
	}
	return wlen;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 取随机数
//	处理过程 : 
//	备    注 : 
//	作    者 : wbw
//	时    间 : 2010年04月08日
//	返 回 值 : TRUE-成功
//	参数说明 :	prRand - 返回随机数，不可为空
///////////////////////////////////////////////////////////////
BOOL TESAM_GetRandom( BYTE *prRand )
{//ok
TESAM_CMD esamCmd={0};  

	esamCmd.Guide =0x55;
	esamCmd.Cla = 0x80;
	esamCmd.Ins = 0x1A;
	esamCmd.P1  = 0x10;
	if( TSend_Data( (BYTE*)&esamCmd,sizeof(TESAM_CMD) ) )
	{
		if(TRecv_Data( prRand, 16, 300, 1 ) == 16)
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 获取卡片信息 F11
//	处理过程 : ByTYPE 1 厂商编码 2 termId 3离线计数器 4 生命周期 0xFF 全部信息
///////////////////////////////////////////////////////////////
DWORD TESAM_CardInfo(  BYTE ByTYPE,BYTE byLen,BYTE *pData )
{
TESAM_CMD esamCmd={0};  

	esamCmd.Guide =0x55;
	esamCmd.Cla = 0x80;
	esamCmd.Ins = 0x0E;
	esamCmd.P1  = 0;
	esamCmd.P2  = ByTYPE;
	if( TSend_Data((BYTE*)&esamCmd,sizeof(TESAM_CMD) ) )
	{
		if(TRecv_Data( pData, byLen, 500, 1 ) == byLen)
			return TRUE;
	}
	return FALSE;
}

//P1：00正式证书；01测试证书
//证书序列号：16字节根证书序列号+ 16字节CRL证书序列号+16字节终端证书序列号
DWORD TESAM_CardNo(  BYTE ByTYPE,BYTE byLen,BYTE *pData )
{
TESAM_CMD esamCmd={0};  

	esamCmd.Guide =0x55;
	esamCmd.Cla = 0x80;
	esamCmd.Ins = 0x32;
	esamCmd.P1  = ByTYPE;
	esamCmd.P2  = 0x02;
	if( TSend_Data((BYTE*)&esamCmd,sizeof(TESAM_CMD) ) )
	{
		if(TRecv_Data( pData, byLen, 500,1 ) == byLen)
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 会话建立/恢复流程 F12
//	处理过程 : 
///////////////////////////////////////////////////////////////
DWORD TESAM_SesionSetUpOrRecovery(WORD wLen, BYTE* pSendData, BYTE* pRevData )
{
DWORD dwLen = 0;
TESAM_CMD esamCmd={0}; 
 
	esamCmd.Guide =0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x10;
	esamCmd.P1  = 0x00;
	esamCmd.P2  = 0x00;
	esamCmd.wLen = W68K(wLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pSendData,wLen);

	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wLen) )
	{
		dwLen = TRecv_Data( pRevData, 1900, 5000, 1 );
			return dwLen;
	}
	return 0;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 会话协商 F13
//	处理过程 : 
///////////////////////////////////////////////////////////////
DWORD TESAM_SesionAuth(WORD wLen, BYTE* pSendData, BYTE* pRevData )
{
DWORD dwLen = 0;
TESAM_CMD esamCmd={0};
  
	esamCmd.Guide =0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x12;
	esamCmd.P1  = 0x00;
	esamCmd.P2  = 0x00;
	esamCmd.wLen = W68K(wLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pSendData,wLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wLen) )
	{
		 dwLen = TRecv_Data( pRevData, 512, 3000,1 );
			return dwLen;
	}
	return 0;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 更新密钥 F14
//	处理过程 : 
///////////////////////////////////////////////////////////////
BOOL TESAM_PrivateKeyUpdate(WORD wLen, BYTE* pSendData)
{
	TESAM_CMD esamCmd={0};
	
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x24;
	esamCmd.P1 = 0x01;
	esamCmd.P2 = 0x00;
	esamCmd.wLen = W68K(wLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pSendData,wLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wLen) )
	{
		if(TRecv_Data( bySend, 2, 5000, 0 )== 2)
		{
			if (MW(bySend[0],bySend[1])==0x9000)
			{
				return TRUE;
			}			
		}
		return FALSE;
	}
	return FALSE;
}
//////////////////////////////////////////////////////////////
//	函数功能 : 产生密钥对F15
//	处理过程 : 
///////////////////////////////////////////////////////////////
BOOL TESAM_PrivateKeyGen( BYTE *pDataSign )
{
	BYTE bySW[2]={0};
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x80;
	esamCmd.Ins = 0x2C;
	esamCmd.P1 = 0x00;
	esamCmd.P2 = 0x01;
	if( !TSend_Data((BYTE*)&esamCmd,sizeof(TESAM_CMD)) )
		return FALSE;
	if(TRecv_Data( pDataSign, 64, 1000, 1 )== 64)
		return TRUE;
	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函数功能 : 更新卡内证书数据F16
//	处理过程 : byP2Key 0 正式根证书 1正式CRL证书 2正式终端证书 3 正式终端证书私钥
//			   4 测试根证书 5测试CRL证书 6测试终端证书 7 测试终端证书私钥 8芯片ID
//			   byP2Key  00 未发行 01 已发行
///////////////////////////////////////////////////////////////
BOOL TESAM_CardUpdate(  BYTE byP1Key, BYTE byP2Key, WORD wDataLen, BYTE *pData)
{
	BYTE bySW[2]={0};
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x30;
	memcpy(bySend,&esamCmd,3);
	memcpy(&bySend[3],pData,wDataLen);
	if( TSend_Data( bySend,3+wDataLen) )
	{
		if(TRecv_Data( bySend, 2, 5000, 0 )== 2)
		{
			if (MW(bySend[0],bySend[1])==0x9000)
			{
				return TRUE;
			}			
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 内部认证
//	处理过程 : F17
///////////////////////////////////////////////////////////////
BOOL TESAM_IntelAuth(WORD wDataLen, BYTE *pData)
{
BYTE *pRecv = bySend;//发送完毕后再次使用缓冲区做接收
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x26;
	esamCmd.P1 = 0x00;
	esamCmd.P2 = 0x00;
	esamCmd.wLen = W68K(wDataLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pData,wDataLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wDataLen) )
	{
		if(TRecv_Data( pData, wDataLen, 5000, 1 )== wDataLen)
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 外部认证
//	处理过程 : F18
///////////////////////////////////////////////////////////////
BOOL TESAM_OutAuth(WORD wDataLen, BYTE *pData)
{
BYTE *pRecv = bySend;//发送完毕后再次使用缓冲区做接收
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x28;
	esamCmd.P1 = 0x00;
	esamCmd.P2 = 0x00;
	esamCmd.wLen = W68K(wDataLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pData,wDataLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wDataLen) )
	{
		if(TRecv_Data( pData, 2, 1000, 0 )== 2)
		{
			if (MW(pData[0],pData[1])==0x9000)
			    return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 证书状态切换流程
//	处理过程 : F19
///////////////////////////////////////////////////////////////
BOOL TESAM_KeyStatusChange(BYTE byP1, WORD wDataLen, BYTE *pData )
{
BYTE *pRecv = bySend;//发送完毕后再次使用缓冲区做接收
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x2A;
	esamCmd.P1 = byP1;
	esamCmd.P2 = 0x00;
	esamCmd.wLen = W68K(wDataLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pData,wDataLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wDataLen) )
	{
		if(TRecv_Data( bySend, 2, 1000, 0 )== 2)
		{
			if (MW(bySend[0],bySend[1])==0x9000)
			{
				return TRUE;
			}			
		}
	}
	return FALSE;
}

//F20重置离线计数器
BOOL TESAM_NumReset( WORD wDataLen, BYTE *pData)
{
	BYTE *pRecv = bySend;//发送完毕后再次使用缓冲区做接收
	BYTE bySW[2]={0};
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x20;
	esamCmd.P1 = 0;
	esamCmd.P2 = 0;
	esamCmd.wLen = W68K(wDataLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pData,wDataLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wDataLen) )
	{
		if(TRecv_Data( bySend, 2, 1000, 0 )== 2)
		{
			if (MW(bySend[0],bySend[1])==0x9000)
			{
				return TRUE;
			}			
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 转加密初始化
//	处理过程 : 
///////////////////////////////////////////////////////////////
BOOL TESAM_TranMeterInit(WORD wLen,BYTE *byData)
{

	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x80;
	esamCmd.Ins = 0x16;
	esamCmd.P1 = 0x00;
	esamCmd.P2 = 0x00;
	esamCmd.wLen = W68K(wLen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],byData,wLen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wLen ))
	{
		if(TRecv_Data( bySend, 2, 1000, 0 )== 2)
		{
			if (MW(bySend[0],bySend[1])==0x9000)
			{
				return TRUE;
			}			
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 电表内部认证
//	处理过程 : pData [电表密钥密文(32)+密钥分散因子(8)+初始向量(4)]
//             pRData 返回值16个字节
///////////////////////////////////////////////////////////////
BOOL TESAM_TranInterMeter(BYTE byP2,WORD wlen,BYTE *pSData,BYTE *pRData)
{
	TESAM_CMD esamCmd={0};
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x1C;
	esamCmd.P1 = 0x00;
	esamCmd.P2 = byP2;
	esamCmd.wLen = W68K(wlen);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	memcpy(&bySend[sizeof(TESAM_CMD)],pSData,wlen);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+wlen) )
	{
		if(TRecv_Data( pRData, 16, 5000, 1 )== 16)
		{
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函数功能 : 转加密
//	处理过程 : pData [任务中的命令头(5.6)+具体任务 LV(2.)
//					+电表密钥密文(32)+密钥分散因子(8)+初始向量(4)]
///////////////////////////////////////////////////////////////
BOOL TESAM_TranMeterDriect(BYTE byP1,BYTE byP2,BYTE byType,WORD wlen,BYTE *pData,BYTE *pMeterData,BYTE *pDisperData,BYTE *pInitData,BYTE *pRevData)
{
//.BYTE bySend[MAX_BUF_NUM]={0};
TTime Time;
TESAM_CMD esamCmd={0};    

    GetTime(&Time);
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x84;
	esamCmd.Ins = 0x18;
	esamCmd.P1 = byP1;
	esamCmd.P2 = byP2;
	
	esamCmd.wLen = W68K(0x5A);
	memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
	bySend[sizeof(TESAM_CMD)] = byType;
	bySend[sizeof(TESAM_CMD)+1] = 0x05;
	bySend[sizeof(TESAM_CMD)+2] = 0x00;
	bySend[sizeof(TESAM_CMD)+3] = 0x32;
	bySend[sizeof(TESAM_CMD)+4] = 0x00;
	bySend[sizeof(TESAM_CMD)+5] = 0x05;	
	bySend[sizeof(TESAM_CMD)+6] = 0x07;	

	bySend[sizeof(TESAM_CMD)+7] = Bin2Bcd((BYTE)(Time.wYear%100));
	bySend[sizeof(TESAM_CMD)+8] = Bin2Bcd(Time.Mon);
	bySend[sizeof(TESAM_CMD)+9] = Bin2Bcd(Time.Day);
	bySend[sizeof(TESAM_CMD)+10]  = Bin2Bcd((GetWeek(&Time)==7)?0:GetWeek(&Time));
	bySend[sizeof(TESAM_CMD)+11] = Bin2Bcd(Time.Hour);
	bySend[sizeof(TESAM_CMD)+12] = Bin2Bcd(Time.Min);
	bySend[sizeof(TESAM_CMD)+13] = Bin2Bcd(Time.Sec);
	memcpy(&bySend[sizeof(TESAM_CMD)+14],pData,wlen);

	memcpy(&bySend[sizeof(TESAM_CMD)+14+wlen],pMeterData,32);
	memcpy(&bySend[sizeof(TESAM_CMD)+14+wlen+32],pInitData,4);
	if( TSend_Data( bySend,sizeof(TESAM_CMD)+0x5A) )
	{
		if(TRecv_Data( pRevData, 24, 5000, 1 )== 24)
		{
			return TRUE;
		}
	}
	return FALSE;
}

/*
//////////////////////////////////////////////////////////////
//	函数功能 : 终端共享文件写操作
//	处理过程 : 	//行政区划（2字节BCD）+终端地址（2字节BIN）+
	//组地址1（2字节BIN）+组地址2（2字节BIN）+组地址3（2字节BIN）+组地址4（2字节BIN）+组地址5（2字节BIN）
	//+组地址6（2字节BIN）+组地址7（2字节BIN）+组地址8（2字节BIN）+
	//主站IP（4字节BIN）+主站端口号（2字节BIN）+终端IP（4字节BIN）。
///////////////////////////////////////////////////////////////
BOOL TESAM_WriteShareFile()
{
BYTE bySend[256]={0};
TESAM_CMD esamCmd={0};
TSysCfg *pSysCfg=&gSysCfg;
WORD wFmLen=0;
int i=0;
	esamCmd.Guide = 0x55;
	esamCmd.Cla = 0x80;
	esamCmd.Ins = 0x34;
	esamCmd.P1 = 0x01;
	esamCmd.P2 = 0x00;
	esamCmd.wLen = W68K(32);//zs 13.4.11
	wFmLen = sizeof(TESAM_CMD);
	memcpy(bySend,&esamCmd,wFmLen);

	bySend[wFmLen++]  = 0; //偏移
	bySend[wFmLen++]  = 30; //长度

	bySend[wFmLen++]  = LHBYTE(pSysCfg->dwCityCode);
	bySend[wFmLen++]  = LLBYTE(pSysCfg->dwCityCode);
	bySend[wFmLen++]  = LHBYTE(pSysCfg->dwFKAddr);
	bySend[wFmLen++]  = LLBYTE(pSysCfg->dwFKAddr);

	for(i=0;i<8;i++)
	{
		bySend[wFmLen++]  = HIBYTE(pSysCfg->Addr_Group[i]);		
		bySend[wFmLen++]  = LOBYTE(pSysCfg->Addr_Group[i]);
	}

	bySend[wFmLen++]  = HHBYTE(pSysCfg->dwIP);
	bySend[wFmLen++]  = HLBYTE(pSysCfg->dwIP);
	bySend[wFmLen++]  = LHBYTE(pSysCfg->dwIP);
	bySend[wFmLen++]  = LLBYTE(pSysCfg->dwIP);

	bySend[wFmLen++]  = HIBYTE(pSysCfg->wPortNo);	
	bySend[wFmLen++]  = LOBYTE(pSysCfg->wPortNo);

	bySend[wFmLen++]  = HHBYTE(pSysCfg->dwNetLIP);
	bySend[wFmLen++]  = HLBYTE(pSysCfg->dwNetLIP);
	bySend[wFmLen++]  = LHBYTE(pSysCfg->dwNetLIP);
	bySend[wFmLen++]  = LLBYTE(pSysCfg->dwNetLIP);

	if( TSend_Data( bySend,wFmLen ))
	{
		if(TRecv_Data( bySend, 2, 1000, 0 ) == 2)
		{
			if (MW(bySend[0],bySend[1])==0x9000)
			{
				return TRUE;
			}			
		}
	}
	return FALSE;
}*/

///////////////////////////////////////////////////////////////
//	函数功能 : 验证MAC
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2010年04月08日
//	返 回 值 : 
//	参数说明 :	pAfnBase - 下行报文指针，不可为空
///////////////////////////////////////////////////////////////
BOOL TESAM_MACVerify( GB28_FULL_FRAME_AFN_BASE *pAfnBase ,GB28_DATA_PW *pPW)
{
	DWORD dwLen = 0;// GetMacCalcLength(pAfnBase);
	DWORD dwInd,dwGrpInd;
	TESAM_CMD esamCmd={0};
	BYTE byCalcMAC[4],bySend1[7]={0x20,0x13,0x02,0x02,0x22,0x46,0x22};
	BYTE *pSend = &pAfnBase->pFrame->dataHead.byAFN;

	dwGrpInd = IsGroupAddr(WX86(pAfnBase->pFrame->Addr.wSAddr));	
 	if ( (pAfnBase->pFrame->Addr.byMAddr&BIT0) && dwGrpInd)
	{
		dwLen = GetMacCalcLength(pAfnBase)+4;
		if(dwGrpInd == 9)
		{//广播地址
			switch(GetAFNType(pAfnBase))
			{
			case AT_AFN_01:
				esamCmd.P1 = 0x10;
				esamCmd.P2 = 0x1A;
				break;
			case AT_AFN_04:
				esamCmd.P1 = 0x11;
				esamCmd.P2 = 0x1B;
				break;
			case AT_AFN_05:
				esamCmd.P1 = 0x12;
				esamCmd.P2 = 0x1C;
				break;
			case AT_AFN_10:
				esamCmd.P1 = 0x13;
				esamCmd.P2 = 0x1D;
				break;
			default:  return FALSE;
			}
		}
		else
		{//组地址
			switch(GetAFNType(pAfnBase))
			{
			case AT_AFN_01:
				esamCmd.P1 = 0x0C;
				esamCmd.P2 = 0x16;
				break;
			case AT_AFN_04:
				esamCmd.P1 = 0x0D;
				esamCmd.P2 = 0x17;
				break;
			case AT_AFN_05:
				esamCmd.P1 = 0x0E;
				esamCmd.P2 = 0x18;
				break;
			case AT_AFN_10:
				esamCmd.P1 = 0x0F;
				esamCmd.P2 = 0x19;
				break;
			default:  return FALSE;
			}
		}
		esamCmd.Guide = 0x55;
		esamCmd.Cla = 0x80;
		esamCmd.Ins = 0x22;	
   	    esamCmd.wLen = W68K((WORD)(dwLen+17));
		memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
		bySend[sizeof(TESAM_CMD)] = 0x00;
    	bySend[sizeof(TESAM_CMD)+1] = (BYTE)(HIBYTE(pAfnBase->pFrame->Addr.wSAddr)); //word低1
    	bySend[sizeof(TESAM_CMD)+2] = (BYTE)(LOBYTE(pAfnBase->pFrame->Addr.wSAddr));  //word高0
        memcpy(&bySend[sizeof(TESAM_CMD)+3],&bySend1[1],6);
		memcpy(&bySend[sizeof(TESAM_CMD)+9],pSend,dwLen);
        memcpy(&bySend[sizeof(TESAM_CMD)+9+dwLen],bySend1,7);
		bySend[sizeof(TESAM_CMD)+9+dwLen+7] = 0x05;
		dwInd = sizeof(TESAM_CMD)+dwLen+17;
		if( TSend_Data( bySend,dwInd))
		{
			if(TRecv_Data( byCalcMAC, 2, 1000, 0 )== 2)
			{
                if(MW(byCalcMAC[0],byCalcMAC[1]) == 0x9000)
                    return TRUE;			
			}
			return FALSE;
		}
 	}
 	else
	{
		dwLen = 0;
		esamCmd.Guide = 0x55;
		esamCmd.Cla = 0x80;
		esamCmd.Ins = 0xFA;
		esamCmd.P1 = 0x03;
		switch(GetAFNType(pAfnBase))
		{
		case AT_AFN_01:
			esamCmd.P2 = 0x20;
			break;
		case AT_AFN_04:
			esamCmd.P2 = 0x21;
			break;
		case AT_AFN_05:
			esamCmd.P2 = 0x22;
			break;
		case AT_AFN_10:
			esamCmd.P2 = 0x23;
			break;
		default:  return FALSE;
		}
		esamCmd.wLen= W68K((WORD)dwLen);
		memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));	

		if( TSend_Data( (BYTE*)&esamCmd,sizeof(TESAM_CMD)+dwLen) )
		{
			if(TRecv_Data( bySend, 2, 1000, 0 ) != 2)
				return FALSE;
			
			if (MW(bySend[0],bySend[1])!=0x9000)
			{
				return FALSE;
			}					
		}
		
		dwLen = GetMacCalcLength(pAfnBase);

 		if (dwLen==0)
 		{
 			return FALSE;
 		}

		esamCmd.Guide = 0x55;
		esamCmd.Cla = 0x80;
		esamCmd.Ins = 0xFA;
		esamCmd.P1 = 0x02;
		esamCmd.P2 = 0x00;
   	    esamCmd.wLen = W68K((WORD)dwLen);

		memcpy(bySend,&esamCmd,sizeof(TESAM_CMD));
		memcpy(&bySend[sizeof(TESAM_CMD)],pSend,dwLen);
		dwInd = sizeof(TESAM_CMD)+dwLen;
		if( TSend_Data( bySend,dwInd))
		{
			if(TRecv_Data( byCalcMAC, 4, 1000, 1 ) == 4)
			{
				pSend += dwLen;
				return 0==memcmp( byCalcMAC, pSend, sizeof(byCalcMAC) );			
			}
			return FALSE;
		}
 	}
	return FALSE;
}

BYTE calc_lrc(BYTE* buf, DWORD len)
{
BYTE *pBuf=buf;
BYTE lrc = 0;

	for(; len>0; len--, pBuf++)
	{
		lrc ^= *pBuf;
	}
	return lrc;
}
#endif
