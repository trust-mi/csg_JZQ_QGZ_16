#include "Flats.h"

static WORD Crc16Tab[256];
static const char Crc8Tab[] =
{
	0X0 ,  0X4d,  0X13,  0X5e,  0X26,  0X6b,  0X35,  0X78,
	0X4c,  0X1 ,  0X5f,  0X12,  0X6a,  0X27,  0X79,  0X34,
	0X11,  0X5c,  0X2 ,  0X4f,  0X37,  0X7a,  0X24,  0X69,
	0X5d,  0X10,  0X4e,  0X3 ,  0X7b,  0X36,  0X68,  0X25,
	0X22,  0X6f,  0X31,  0X7c,  0X4 ,  0X49,  0X17,  0X5a,
	0X6e,  0X23,  0X7d,  0X30,  0X48,  0X5 ,  0X5b,  0X16,
	0X33,  0X7e,  0X20,  0X6d,  0X15,  0X58,  0X6 ,  0X4b,
	0X7f,  0X32,  0X6c,  0X21,  0X59,  0X14,  0X4a,  0X7 ,
	0X44,  0X9 ,  0X57,  0X1a,  0X62,  0X2f,  0X71,  0X3c,
	0X8 ,  0X45,  0X1b,  0X56,  0X2e,  0X63,  0X3d,  0X70,
	0X55,  0X18,  0X46,  0Xb ,  0X73,  0X3e,  0X60,  0X2d,
	0X19,  0X54,  0Xa ,  0X47,  0X3f,  0X72,  0X2c,  0X61,
	0X66,  0X2b,  0X75,  0X38,  0X40,  0Xd ,  0X53,  0X1e,
	0X2a,  0X67,  0X39,  0X74,  0Xc ,  0X41,  0X1f,  0X52,
	0X77,  0X3a,  0X64,  0X29,  0X51,  0X1c,  0X42,  0Xf ,
	0X3b,  0X76,  0X28,  0X65,  0X1d,  0X50,  0Xe ,  0X43,
};

void MakeCrc16Tab(void)
{
WORD wRc;
WORD i,j;

	for(i=0;i<256;i++)
	{
		wRc = (WORD)(i<<8);
		for(j=0;j<8;j++)
		{
			if(wRc&0x8000)
			{
				wRc <<= 1;
				wRc ^= 0x1021;
			}
			else
				wRc <<= 1;
		}
		Crc16Tab[i]=wRc;
	}
}

/*
*********************************************************************************************************
*                                    CRC校验
*
* 功能	: CRC校验	
*
* 参数  :	
*
* 返回  :	
*
* 说明	:	
*********************************************************************************************************
*/
WORD Crc16(WORD crc,void *pvBuf,DWORD count)
{
BYTE *p = (BYTE *)pvBuf;
	while (count--)
	{	
		crc = (crc << 8)^Crc16Tab[(crc>>8)^*p];
		p++;
	}
	return (crc);
}

BYTE  Crc8(BYTE byCrcCode,void *pvBuf,DWORD dwLen)
{
BYTE *pBuf=(BYTE *)pvBuf;
BYTE byTmp=0;
WORD wNo;

	for(wNo=0; wNo<dwLen; wNo++)
	 {
		byTmp ^= pBuf[wNo];
		byCrcCode ^= (pBuf[wNo]&0x7f);
		byCrcCode = Crc8Tab[byCrcCode];
	 }
    byCrcCode |= (byTmp&0x80);
	return byCrcCode;
}

//-----------------------------------------------------------------------------
//  函数名称: BCC
//  函数功能: 求缓冲区内指定的字节数的异或值
//  输入参数: 缓冲区的开始地址，计算的长度
//  返回值：  异或值
//-----------------------------------------------------------------------------
BYTE BCC(BYTE *pBuf,DWORD dwLen)
{
BYTE x;
DWORD i;

	x = pBuf[0];
	for(i=1;i<dwLen;i++)
	{
		x ^= pBuf[i];
	}
	return x;
}

/*
*********************************************************************************************************
*                          累加和校验
*
* 功能	:	
*
* 参数  :	HPARA pBuf     BYTE cLen
*
* 返回  :	BYTE型数据     校验结果数据
*
* 说明	:	
*********************************************************************************************************
*/
BYTE CheckSum(HPARA pBuf,DWORD dwLen)
{
BYTE	*p=(BYTE *)pBuf;
BYTE	cSum=0;	
DWORD	i;

	for(i=0;i<dwLen;i++)
	{
		cSum += p[i];
	}
	return cSum;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ModBusCRC16
//	函数功能 : CRC计算
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月26日
//	返 回 值 : WORD
//	参数说明 : BYTE * pBuf,
//				BYTE byLen
///////////////////////////////////////////////////////////////
WORD ModBusCRC16(BYTE * pBuf,BYTE byLen)
{
WORD wRc=0xffff;
BYTE byNo,byNo1;

	for(byNo=0;byNo<byLen;byNo++)
	{
		wRc ^= pBuf[byNo];
		for(byNo1=0;byNo1<8;byNo1++)
		{
			if(wRc & 1)
				wRc = (wRc>>1)^0xa001;
			else
				wRc >>= 1;
		}
	}
	return wRc;
}




