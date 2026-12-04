#include "user.h"
#if (MD_MZFB446==YES)

#include "mzfb446.h"
#define VALIDDATA		0xffffffff

#define		ZFB446_6201_1	1
static DWORD GetDataQ(char *pDataIn,BYTE byOutBufLen,char *pDataOut);
static BYTE NeedChangeBR(void); //是否需要改波特率
extern volatile DWORD gdwRunCount;//系统运行时间
extern void SetTxOkFlag(void); //

void DisRstDogOff(void);//允许复位看门狗
void DisRstDogOn(void);//允许复位看门狗
void RxAddr(TMZfb446 *p,char *pB);
void PortTxClear(void );
void PortRxClear(void );
BYTE GetRetryCnt(void);
void SetRetryCnt(BYTE RetryCnt);
void RxWatch(char *pMsg);

void Rx_GuangXi(DWORD dwFunCode,char *pData);//广西
void RxParaChangeTime(char *p);//广西
extern WORD GetBaudRate(BOOL bReal);

DWORD GetFunCode(char *pRxFm,BYTE *pbyLen);
//规约号定义
#define ZFB446_YANCHENG		15	//盐城兰吉尔规约
#define ZFB446_CUSTOMIZE	18	//定制兰吉尔规约

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrame
//	函数功能 : 判断帧合理性
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月11日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,
//				DWORD dwLen
///////////////////////////////////////////////////////////////
DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
TMZfb446 *p=(TMZfb446 *)GethApp();	
char *pB=(char *)hBuf;
DWORD i,j;

	SetTxOkFlag(); 
	i=0;
	while((*pB==0) && (i<dwLen))
	{
		pB++;
		i++;
	}
	if(i)
		return FM_ERR | i;
	if(p->WaitForACK)
	{
		if(*pB==6)
		{
			return FM_OK | 1;
		}
	}
	for(i=1;i<dwLen;i++)
	{
		if(!((pB[i-1]=='\r' && pB[i]=='\n') || pB[i-1]==3))
			continue;

		i++;

		if(*pB=='/') // /LGZ4ZMB410CT647.SsE  登陆报文
		{	
			DisableUnLock(FALSE);
			return  FM_OK | (i);//结束
		}

		if(p->FrameMode)
		{
			if(pB[i-2]!=3)
				continue;

			if( BCC( (BYTE*)&pB[1], (i-1)) )
			{
				return FM_ERR | i;
			}
			p->RetryCnt = 100;//不需要重发了
			DisRstDogOff();
			return  FM_OK | (i);//结束
		}
		switch(*pB)
		{
		case STX://开始发送报文 02
		case ETX://报文结束 
		case '!'://报文结束 
		case '*'://处于编程状态??
		case 0x01: //没有\r\n
		case 0x06: //没有\r\n
			DisableUnLock(FALSE);
		return  FM_OK | (i);//结束

		case '0'://表地址
			RxAddr(p,pB);
			if(p->bRxEnb)
			{
				p->RetryCnt = 100;//不需要重发了
				return  FM_OK | (i);//结束
			}
			return  FM_ERR | (i);//结束
		default:
			if(!p->bRxEnb)
			{
				return FM_ERR | (i);//结束
			}

			for(j=0;j<i-2;j++)
			{
				if(!(pB[j]>=' ' && pB[j] <=0x7F ))
				{
					return  FM_ERR | (i);//结束
				}
			}
			return  FM_OK | (i);//结束
		}

	}
	return FM_LESS;
}


//组合功能码
DWORD GetFunCode(char *pRxFm,BYTE *pbyLen)
{
DWORD dwFnCode;
BYTE byBuf[8],byTmp=0;
int i=0,j=0;
BYTE ch;
BOOL bOK=FALSE;

	//组合功能码
	*pbyLen	= 0;
	memset(byBuf,0,8);

	while(!bOK && j<8)
	{
		ch=pRxFm[i];
		
		switch(ch)
		{
			case 'A':		case 'B':
			case 'C':		case 'L':
				if(i!=0)
					return VALIDDATA;
				
				byBuf[0] = (ch>>4)&0x0f;
				byBuf[1] = ch&0x0f;
				j=2;
				break;
			case '.':
			case '*':
			case '&':
				if(i==0)
					return VALIDDATA;
				if((ch == '*')||(ch == '&'))
					byTmp	= 1;
				break;
			case '(':
				*pbyLen	= i;
				bOK=TRUE;
				break;
			default:
			/*	if((ch>='0')&&(ch<='9'))
				{
					byBuf[j] = ch-'0';
					j++;
				}
				else
					return VALIDDATA;*/
				if(byTmp >= 3)
					break;
				if((ch>='0')&&(ch<='9'))
				{
					if(byTmp == 1)
					{
						if(ch != '0')
							byTmp = 2;
						else
							break;

					}
					else if(byTmp > 0)
						byTmp++;
					byBuf[j] = ch-'0';
					j++;
				}
				else
					return VALIDDATA;

			break;
		}
		i++;
	}

	if(!bOK)
		return VALIDDATA;

	dwFnCode=0;
	if(byTmp == 1)
	{
		byBuf[j++]	= 0;
		byBuf[j++]	= 0;
	}
	else if(byTmp == 2)
	{
		byBuf[j]	= byBuf[j-1];
		byBuf[j-1]	= 0;
		j++;
	}
	for(i=0;i<j;i++)
	{
		dwFnCode<<=4;
		dwFnCode+=byBuf[i];
	}
	return dwFnCode;
}

//读出数据
DWORD GetData(char *pRxFm,BYTE *pbyLen)
{
DWORD dwFnCode;
BYTE byBuf[9];
int i=1,j=0, k, nDotPos=0, nDotNum;
BYTE ch;
BOOL bOK=FALSE;

	*pbyLen	= 0;
	if(pRxFm[0]!='(')
		return VALIDDATA;
	memset(byBuf,0,9);
	while(!bOK && j<9)
	{
		ch=pRxFm[i];
		
		switch(ch)
		{
			case '.':
				if(i==1)
					return VALIDDATA;
				nDotPos = i;
				break;

			case '*'://找出单位，根据单位转换到我们自己的单位
				if(i==1)
					return VALIDDATA;
				*pbyLen	= i; 
				if ( nDotPos == 0) 
				{//无小数点
					nDotNum = 0;
				}
				else
				{
					nDotNum = i-nDotPos-1; //小数个数
				}
				if( memcmp( &pRxFm[1+i], "W)", 2 ) == 0 
					|| memcmp( &pRxFm[1+i], "var)", 4 ) == 0  )
				{//0.0001kW/kvar
					if ( nDotNum > 1 ) 
					{
						for ( k=0; k<nDotNum-1; ++k )
						{
							--j;
						}
					}
					else if ( nDotNum == 0 ) 
					{
						byBuf[j++] = 0;
					}
					bOK=TRUE;
				}
				else if( memcmp( &pRxFm[1+i], "kW)", 3 ) == 0 
					|| memcmp( &pRxFm[1+i], "kvar)", 5 ) == 0  )
				{//0.0001kW/kvar
					if ( nDotNum > 4 ) 
					{
						for ( k=0; k<nDotNum-4; ++k )
						{
							--j;
						}
					}
					else
					{
						for ( k=0; k<4-nDotNum; ++k )
						{
							byBuf[j++] = 0;
						}
					}
					bOK=TRUE;
				}
				else if( memcmp( &pRxFm[1+i], "Wh)", 3 ) == 0 
					|| memcmp( &pRxFm[1+i], "varh)", 5 ) == 0  )
				{//0.001kWh
					if ( nDotNum > 0 ) 
					{
						for ( k=0; k<nDotNum; ++k )
						{
							--j;
						}
					}
					bOK=TRUE;
				}
				else if( memcmp( &pRxFm[1+i], "kWh)", 4 ) == 0 
					|| memcmp( &pRxFm[1+i], "kvarh)", 6 ) == 0  )
				{//0.001kWh 
					if ( nDotNum > 3 ) 
					{
						for ( k=0; k<nDotNum-3; ++k )
						{
							--j;
						}
					}
					else
					{
						for ( k=0; k<3-nDotNum; ++k )
						{
							byBuf[j++] = 0;
						}
					}
					bOK=TRUE;
				}
				else if ( memcmp( &pRxFm[1+i], "V)", 2 ) == 0 ) 
				{//0.01V
					if ( nDotNum > 2 ) 
					{
						for ( k=0; k<nDotNum-2; ++k )
						{
							--j;
						}
					}
					else
					{
						for ( k=0; k<2-nDotNum; ++k )
						{
							byBuf[j++] = 0;
						}
					}
					bOK=TRUE;
				}
				else if ( memcmp( &pRxFm[1+i], "A)", 2 ) == 0 ) 
				{//0.001A
					if ( nDotNum > 3 ) 
					{
						for ( k=0; k<nDotNum-3; ++k )
						{
							--j;
						}
					}
					else
					{
						for ( k=0; k<3-nDotNum; ++k )
						{
							byBuf[j++] = 0;
						}
					}
					bOK=TRUE;
				}
				break;
			case ')':
				if ( *pbyLen == 0 ) 
				{//没有"*单位"
					*pbyLen	= i;
				}
				bOK=TRUE;
				break;
			default:
				if((ch>='0')&&(ch<='9'))
				{
					byBuf[j++] = ch-'0';
				}
				else if (ch == '-') 
				{//无数据
					byBuf[j++] = 0;
				}
				else
					return VALIDDATA;

			break;
		}
		i++;
	}

	if(!bOK)
		return VALIDDATA;

	dwFnCode=0;

	for(i=0;i<j;i++)
	{

		dwFnCode<<=4;
		dwFnCode+=byBuf[i];
	}
	return dwFnCode;
}

void RxAddr(TMZfb446 *p,char *pB)
{
DWORD dwAddr;
WORD wAddrHi;
int i=2;
int AddrLen;
BYTE byPos;
DWORD dwCode;

	if(pB[1]!='(')
	{
		dwCode=GetFunCode(pB,&byPos);
		if((dwCode!=0)||(pB[byPos]!='('))//CM 20060422 江苏&江西ZMD表
			return;
		i = byPos+1;
	}

	pB+=i;
	AddrLen=0;
	while(pB[AddrLen]!=')')AddrLen++;

	if(AddrLen>8)
	{
		wAddrHi=0;
		for(i=0;i<AddrLen-8;i++)
		{
			wAddrHi<<=4;
			wAddrHi |= Bcd2Dec(pB[i]);
		}
		pB+=AddrLen-8;
	}

	dwAddr=0;
	for(i=0;i<8;i++)
	{
		if(pB[i]==')')
			break;
		dwAddr<<=4;
		dwAddr |= Bcd2Dec(pB[i]);
	}

	if(AddrLen > 8 )
	{
		p->bRxEnb = SwitchToExAddr(dwAddr,wAddrHi);
	}
	else
	{
		if(AddrLen == 0)				//..
			p->bRxEnb = TRUE;			//..
		else							//..
			p->bRxEnb = SwitchToAddr(dwAddr);
	}

}
/*
void Rx_WithPara(DWORD dwFunCode,char *pData,BYTE byOffset)
{
TMZfb446 *p=(TMZfb446 *)GethApp();
DWORD dwCI;

	if(dwFunCode==0x11)			{Rxd_Time(pData);	return;}	//当前时间
	else if(dwFunCode==0x12)	{Rxd_Date(pData);	return;}	//当前日期

	else if(dwFunCode==0x6)		{Rxd_XL(pData,0);return;}	//正向有功需量总
	else if(dwFunCode==0x36)	{Rxd_XL(pData,5);return;}	//反向有功需量总
	else if(dwFunCode==0x7 )	{Rxd_XL(pData,10);return;}	//正向无功需量总
	else if(dwFunCode==0x37)	{Rxd_XL(pData,15);return;}	//反向无功需量总
	else if(dwFunCode==0x4C1)	{Rxd_YC(pData,0);return;}	//A相电压
	else if(dwFunCode==0x4C2)	{Rxd_YC(pData,1);return;}	//B相电压
	else if(dwFunCode==0x4C3)	{Rxd_YC(pData,2);return;}	//C相电压
	else if(dwFunCode==0x41)	{Rxd_YC(pData,3);return;}//A相电流
	else if(dwFunCode==0x42)	{Rxd_YC(pData,4);return;}//B相电流
	else if(dwFunCode==0x43)	{Rxd_YC(pData,5);return;}//C相电流
	else if(dwFunCode==0x721)	{Rxd_STA(pData,4);return;} //A相失压次数
	else if(dwFunCode==0x722)	{Rxd_STA(pData,5);return;}//B相失压次数
	else if(dwFunCode==0x723)	{Rxd_STA(pData,6);return;}//C相失压次数

	else if(dwFunCode==p->m_wCode[0])//正向有功总
	{
	//..	if(byOffset != 2)
		if(GetCodeLen(p->m_wCode[0]) != byOffset)
			return;
		Rxd_DD(pData,0);
		if(1==p->m_byFeiLv)
		{
			dwCI = ReadDD(0);
			WriteDD(20,dwCI);
		}
		return;
	}
	else if(dwFunCode==p->m_wCode[1])//正向有功尖
	{
		if((GetCodeLen(p->m_wCode[1])+1) != byOffset)
		//if(byOffset != 3)
			return;
		Rxd_DD(pData,1);
		return;
	}
	else if(dwFunCode==p->m_wCode[2])//正向有功峰
	{
	//	if(byOffset != 3)
	if((GetCodeLen(p->m_wCode[2])+1) != byOffset)
			return;
		Rxd_DD(pData,2);
		return;
	}
	else if(dwFunCode==p->m_wCode[3])//正向有功平
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[3])+1) != byOffset)
			return;
		Rxd_DD(pData,3);
		return;
	}
	else if(dwFunCode==p->m_wCode[4])//正向有功谷
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[4])+1) != byOffset)
			return;
		Rxd_DD(pData,4);
		return;
	}
	else if(dwFunCode==p->m_wCode[4]+1)//正向有功谷2
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[4])+1) != byOffset)
			return;
		Rxd_DD(pData,4+20);/////
		return;
	}
	else if(dwFunCode==p->m_wCode[4]+2)//正向有功峰2
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[4])+1) != byOffset)
			return;
		Rxd_DD(pData,4+18);
		return;
	}


	else if(dwFunCode==p->m_wCode[5])//反向有功总
	{
		//if(byOffset != 2)
		if(GetCodeLen(p->m_wCode[5]) != byOffset)
			return;
		Rxd_DD(pData,5);
		if(1==p->m_byFeiLv)
		{
			dwCI = ReadDD(5);
			WriteDD(25,dwCI);
		}
		return;
	}
	else if(dwFunCode==p->m_wCode[6])//反向有功尖
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[6])+1) != byOffset)
			return;
		Rxd_DD(pData,6);
		return;
	}
	else if(dwFunCode==p->m_wCode[7])//反向有功峰
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[7])+1) != byOffset)
			return;
		Rxd_DD(pData,7);
		return;
	}
	else if(dwFunCode==p->m_wCode[8])//反向有功平
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[8])+1) != byOffset)
			return;
		Rxd_DD(pData,8);
		return;
	}
	else if(dwFunCode==p->m_wCode[9])//反向有功谷
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[9])+1) != byOffset)
			return;
		Rxd_DD(pData,9);
		return;
	}
	else if(dwFunCode==p->m_wCode[9]+1)//反向有功谷
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[9])+1) != byOffset)
			return;
		Rxd_DD(pData,29);
		return;
	}
	else if(dwFunCode==p->m_wCode[9]+2)//反向有功谷
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[9])+1) != byOffset)
			return;
		Rxd_DD(pData,27);
		return;
	}


	else if(dwFunCode==p->m_wCode[10])//正向无功总
	{
		//if(byOffset != 2)
		if(GetCodeLen(p->m_wCode[10]) != byOffset)
			return;
		Rxd_DD(pData,10);
		if(1==p->m_byFeiLv)
		{
			dwCI = ReadDD(10);
			WriteDD(30,dwCI);
		}

//			Rxd_DD(pData,30);
		return;
	}
	else if(dwFunCode==p->m_wCode[11])//正向无功尖
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[11])+1) != byOffset)
			return;
		Rxd_DD(pData,11);
		return;
	}
	else if(dwFunCode==p->m_wCode[12])//正向无功峰
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[12])+1) != byOffset)
			return;
		Rxd_DD(pData,12);
		return;
	}
	else if(dwFunCode==p->m_wCode[13])//正向无功平
	{
		//.if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[13])+1) != byOffset)
			return;
		Rxd_DD(pData,13);
		return;
	}
	else if(dwFunCode==p->m_wCode[14])//正向无功谷
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[14])+1) != byOffset)
			return;
		Rxd_DD(pData,14);
		return;
	}
	else if(dwFunCode==p->m_wCode[14]+1)//正向无功谷
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[14])+1) != byOffset)
			return;
		Rxd_DD(pData,34);
		return;
	}
	else if(dwFunCode==p->m_wCode[14]+2)//正向无功谷
	{
		//if(byOffset != 3)
		if((GetCodeLen(p->m_wCode[14])+1) != byOffset)
			return;
		Rxd_DD(pData,32);
		return;
	}


	else if(dwFunCode==p->m_wCode[15])//反向无功总
	{
		//if(byOffset != 2)
		if(GetCodeLen(p->m_wCode[15]) != byOffset)
			return;
		Rxd_DD(pData,15);
		if(1==p->m_byFeiLv)
		{
			dwCI = ReadDD(15);
			WriteDD(35,dwCI);
		}

//			Rxd_DD(pData,35);
		return;
	}
	else if(dwFunCode==p->m_wCode[16])//反向无功尖
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[16])+1) != byOffset)
			return;
		Rxd_DD(pData,16);
		return;
	}
	else if(dwFunCode==p->m_wCode[17])//反向无功峰
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[17])+1) != byOffset)
			return;
		Rxd_DD(pData,17);
		return;
	}
	else if(dwFunCode==p->m_wCode[18])//反向无功平
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[18])+1) != byOffset)
			return;
		Rxd_DD(pData,18);
		return;
	}
	else if(dwFunCode==p->m_wCode[19])//反向无功谷
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[19])+1) != byOffset)
			return;
		Rxd_DD(pData,19);
		return;
	}
	else if(dwFunCode==p->m_wCode[19]+1)//反向无功谷
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[19])+1) != byOffset)
			return;
		Rxd_DD(pData,39);
		return;
	}
	else if(dwFunCode==p->m_wCode[19]+2)//反向无功谷
	{
		//if(byOffset != 4)
		if((GetCodeLen(p->m_wCode[19])+1) != byOffset)
			return;
		Rxd_DD(pData,37);
		return;
	}

	else
	{
		Rxd_MonDDWP(p,pData,dwFunCode);
		return;
	}
}
*/

void Rx_JiuJiang(DWORD dwFunCode,char *pData)
{
		switch(dwFunCode)
		{
//		case 0x11	: return;	//当前时间
//		case 0x12	: return;	//当前日期
		
		case 0x20	: dwFunCode=0x81-2; //无Break  //正向有功总
		case 0x81	: //正向有功峰
		case 0x82	: //正向有功平
		case 0x83	: //正向有功谷
			Rxd_DD(pData,0+dwFunCode-(0x81-2));	
			return;	
		case 0x21	: dwFunCode=0x381-2; //无Break //反向有功总
		case 0x381	: //反向有功峰
		case 0x382	: //反向有功平
		case 0x383	: //反向有功谷
			Rxd_DD(pData,5+dwFunCode-(0x381-2));
			return;	
			
		case 0x23   : Rxd_DD(pData,10+0);	return;	//正向无功总
		case 0x24   : Rxd_DD(pData,15+0);	return;	//反向无功总
		
		case 0x7	: dwFunCode=(0x361-2); //无Break //正向无功总最大需量 
		case 0x361	: //反向有功需量峰
		case 0x362	: //反向有功需量平
		case 0x363	: //反向有功需量谷
			Rxd_XL(pData,5+dwFunCode-(0x361-2));return;	

		case 0x61	: //正向有功峰最大需量
		case 0x62	: //正向有功平最大需量 
		case 0x63	: //正向有功谷最大需量 
			Rxd_XL(pData,0+dwFunCode-0x60);
			return; 

		case 0x37	: Rxd_XL(pData,15+0);return;	//反向无功需量总
			
		case 0x4C1	: //A相电压
		case 0x4C2	: //B相电压
		case 0x4C3	: //C相电压
			Rxd_YC(pData,0+dwFunCode-0x4C1);	
			return;	
		}
}

void Rx_JiangSu(DWORD dwFunCode,char *pData)
{
		switch(dwFunCode)
		{
//		case 0x11	: return;	//当前时间
//		case 0x12	: return;	//当前日期

		case 0x20	: dwFunCode=(0x81-2); //无Break //正向有功总
		case 0x81	: //正向有功峰
		case 0x82	: //正向有功平
		case 0x83	: //正向有功谷
			Rxd_DD(pData,0+dwFunCode-(0x81-2));	
			return;	

		case 0x21	: dwFunCode=(0x381-2); //无Break //反向有功总
		case 0x381	: //反向有功峰
		case 0x382	: //反向有功平
		case 0x383	: //反向有功谷
			Rxd_DD(pData,5+dwFunCode-(0x381-2));	
			return;	

		case 0x25   : Rxd_DD(pData,10+0);	return;	//正向无功总
				
		case 0x36	: Rxd_XL(pData,5+0);return;	//反向有功需量总

		case 0x37	: Rxd_XL(pData,15+0);return;	//反向无功需量总
	
		case 0x4C1	: //A相电压
		case 0x4C2	: //B相电压
		case 0x4C3	: //C相电压
			Rxd_YC(pData,0+dwFunCode-0x4C1);
			return;	
		}
}

void Rx_YanCheng(DWORD dwFunCode,char *pData)
{
		switch(dwFunCode)
		{
//		case 0x11	: return;	//当前时间
//		case 0x12	: return;	//当前日期

		case 0x180	: Rxd_DD(pData,0);	return;//正向有功总
		case 0x184	: Rxd_DD(pData,1);	return;//正向有功尖峰
		case 0x181	: Rxd_DD(pData,2);	return;//正向有功峰
		case 0x182	: Rxd_DD(pData,3);	return;//正向有功平
		case 0x183	: Rxd_DD(pData,4);	return;//正向有功谷
		case 0x280	: Rxd_DD(pData,5);	return;//反向有功总
		case 0x284	: Rxd_DD(pData,6);	return;//反向有功尖峰
		case 0x281	: Rxd_DD(pData,7);	return;//反向有功峰
		case 0x282	: Rxd_DD(pData,8);	return;//反向有功平
		case 0x283	: Rxd_DD(pData,9);	return;//反向有功谷
		case 0x380  : Rxd_DD(pData,10);	return;	//正向无功总
		case 0x480  : Rxd_DD(pData,15);	return;	//反向无功总
		case 0x580	: Rxd_DD(pData,20);	return;//1象限无功总
		case 0x584	: Rxd_DD(pData,21);	return;//1象限无功尖峰
		case 0x581	: Rxd_DD(pData,22);	return;//1象限无功峰
		case 0x582	: Rxd_DD(pData,23);	return;//1象限无功平
		case 0x583	: Rxd_DD(pData,24);	return;//1象限无功谷
		case 0x680	: Rxd_DD(pData,35);	return;//4象限无功总
		case 0x684	: Rxd_DD(pData,36);	return;//4象限无功尖峰
		case 0x681	: Rxd_DD(pData,37);	return;//4象限无功峰
		case 0x682	: Rxd_DD(pData,38);	return;//4象限无功平
		case 0x683	: Rxd_DD(pData,39);	return;//4象限无功谷
		case 0x780	: Rxd_DD(pData,25);	return;//2象限无功总
		case 0x784	: Rxd_DD(pData,26);	return;//2象限无功尖峰
		case 0x781	: Rxd_DD(pData,27);	return;//2象限无功峰
		case 0x782	: Rxd_DD(pData,28);	return;//2象限无功平
		case 0x783	: Rxd_DD(pData,29);	return;//2象限无功谷
		case 0x880	: Rxd_DD(pData,30);	return;//3象限无功总
		case 0x884	: Rxd_DD(pData,31);	return;//3象限无功尖峰
		case 0x881	: Rxd_DD(pData,32);	return;//3象限无功峰
		case 0x882	: Rxd_DD(pData,33);	return;//3象限无功平		
		case 0x883	: Rxd_DD(pData,34);	return;//3象限无功谷
		case 0x160	: Rxd_XL(pData,0);	return;//正向有功需量总
		case 0x164	: Rxd_XL(pData,1);	return;
		case 0x161	: Rxd_XL(pData,2);	return;
		case 0x162	: Rxd_XL(pData,3);	return;
		case 0x163	: Rxd_XL(pData,4);	return;
			
		case 0x260	: Rxd_XL(pData,5);	return;//反向有功需量总
		case 0x264	: Rxd_XL(pData,6);	return;
		case 0x261	: Rxd_XL(pData,7);	return;
		case 0x262	: Rxd_XL(pData,8);	return;
		case 0x263	: Rxd_XL(pData,9);	return;
		case 0x360	: Rxd_XL(pData,10);return;	//正向无功需量总
		case 0x460	: Rxd_XL(pData,15);return;	//反向无功需量总
		case 0x560	: Rxd_XL(pData,20);return;	//1无功需量总
		case 0x660	: Rxd_XL(pData,35);return;	//4无功需量总
		case 0x760	: Rxd_XL(pData,25);return;	//2无功需量总
		case 0x860	: Rxd_XL(pData,30);return;	//3无功需量总
	
		case 0x327	: Rxd_YC(pData,0);	return;		//A相电压
		case 0x527	: Rxd_YC(pData,1);	return;		//B相电压
		case 0x727	: Rxd_YC(pData,2);	return;		//C相电压
		case 0x317	: Rxd_YC(pData,3);	return;		//A相电流
		case 0x517	: Rxd_YC(pData,4);	return;		//B相电流
		case 0x717	: Rxd_YC(pData,5);	return;		//C相电流
		}
}

void Rx_GuangXi(DWORD dwFunCode,char *pData)
{
		switch(dwFunCode)
		{
//		case 0x91	: return;	//当前时间
//		case 0x92	: return;	//当前日期

		case 0x180	: Rxd_DD(pData,0);   return;//正向有功总
		case 0x181	: Rxd_DD(pData,2);   return;//正向有功峰
		case 0x182	: Rxd_DD(pData,3);   return;//正向有功平
		case 0x183	: Rxd_DD(pData,4);   return;//正向有功谷

		case 0x380  : Rxd_DD(pData,10);  return;//正向无功总
		case 0x381	: Rxd_DD(pData,12);  return;//正向无功峰
		case 0x382	: Rxd_DD(pData,13);  return;//正向无功平
		case 0x383	: Rxd_DD(pData,14);  return;//正向无功谷

		case 0x280	: Rxd_DD(pData,5);  return;	//反向有功总
		case 0x281	: Rxd_DD(pData,7);  return;//反向有功峰
		case 0x282	: Rxd_DD(pData,8);  return;//反向有功平
		case 0x283	: Rxd_DD(pData,9);  return;//反向有功谷

		case 0x480  : Rxd_DD(pData,15);  return;//反向无功总
		case 0x481	: Rxd_DD(pData,17);  return;//反向无功峰
		case 0x482	: Rxd_DD(pData,18);  return;//反向无功平
		case 0x483	: Rxd_DD(pData,19);  return;//反向无功谷
	
		case 0x580  : Rxd_DD(pData,20);  return;//一象限有功总
		case 0x581	: Rxd_DD(pData,22);  return;//一象限有峰
		case 0x582	: Rxd_DD(pData,23);  return;//一象限有平
		case 0x583	: Rxd_DD(pData,24);  return;//一象限有谷

		case 0x680  : Rxd_DD(pData,25);  return;//2象限有功总
		case 0x681	: Rxd_DD(pData,27);  return;//2象限有峰
		case 0x682	: Rxd_DD(pData,28);  return;//2象限有平
		case 0x683	: Rxd_DD(pData,29);  return;//2象限有谷

		case 0x780  : Rxd_DD(pData,30);  return;//3象限有功总
		case 0x781	: Rxd_DD(pData,32);  return;//3象限有峰
		case 0x782	: Rxd_DD(pData,33);  return;//3象限有平
		case 0x783	: Rxd_DD(pData,34);  return;//3象限有谷

		case 0x880  : Rxd_DD(pData,35);  return;//4象限有功总
		case 0x881	: Rxd_DD(pData,37);  return;//4象限有峰
		case 0x882	: Rxd_DD(pData,38);  return;//4象限有平
		case 0x883	: Rxd_DD(pData,39);  return;//4象限有谷
			
		case 0x160	: Rxd_XL(pData,0);	return; //正向有功总最大需量 
		case 0x161	: Rxd_XL(pData,2);	return; //正向有功需量峰
		case 0x162	: Rxd_XL(pData,3);	return; //正向有功需量平
		case 0x163	: Rxd_XL(pData,4);	return; //正向有功需量谷

		case 0x260	: Rxd_XL(pData,5);   return;//反向有功需量总
		case 0x360	: Rxd_XL(pData,10);  return;//正向无功需量总
		case 0x460	: Rxd_XL(pData,15);  return;//反向无功需量总
		
		case 0x327	: Rxd_YC(pData,0);	return;	//A相电压
		case 0x527	: Rxd_YC(pData,1);  return; //B相电压
		case 0x727	: Rxd_YC(pData,2);   return;//C相电压
			
		case 0x317  : Rxd_YC(pData,3);return;	//A相电流
		case 0x517  : Rxd_YC(pData,4);return;	//B相电流
		case 0x717  : Rxd_YC(pData,5);return;   //C相电流

		case 0x137  : Rxd_YC(pData,14);return;  //总功率因数
		case 0x337  : Rxd_YC(pData,15);return;	//A功率因数
		case 0x537  : Rxd_YC(pData,16);return;	//B功率因数
		case 0x737  : Rxd_YC(pData,17);return;	//C功率因数

		case 0x4321:RxParaChangeTime(pData);return;//C.2.1://电表参数被修改的时间
		}
}

void Rx_GDong(DWORD dwFunCode,char *pData)
{
		switch(dwFunCode)
		{
		case 0x11	: Rxd_Time(pData);	return;	//当前时间
		case 0x12	: Rxd_Date(pData);	return;	//当前日期

		case 0x20	: dwFunCode=(0x81-2); //无Break //正向有功总
		case 0x81	: //正向有功峰
		case 0x82	: //正向有功平
		case 0x83	: //正向有功谷
			Rxd_DD(pData,0+dwFunCode-(0x81-2));	
			return;	

//		case 0x21	: dwFunCode=(0x381-2); //无Break //反向有功总
//			Rxd_DD(pData,5+dwFunCode-(0x381-2));	
//			return;	
		case 0x21	://反向有功总
			Rxd_DD(pData,5);	
			return;	

		case 0x23	://反向无功总
			Rxd_DD(pData,15);	
			return;	

		case 0x22   : dwFunCode=(0x91-2);//正向无功总
		case 0x91	: //正向无功峰
		case 0x92	: //正向无功平
		case 0x93	: //正向无功谷
			Rxd_DD(pData,10+dwFunCode-(0x91-2));	
			return;	
				
		case 0x6	: Rxd_XL(pData,0);return;	//正向有功需量总

		case 0x4C1	: //A相电压
		case 0x4C2	: //B相电压
		case 0x4C3	: //C相电压
			Rxd_YC(pData,0+dwFunCode-0x4C1);
			return;	
		case 0x41	: //A相电流
		case 0x42	: //B相电流
		case 0x43	: //C相电流
			Rxd_YC(pData,3+dwFunCode-0x41);
			return;	
		case 0x721 : //A相失压次数
		case 0x722 : //B相失压次数
		case 0x723 : //C相失压次数
//			Rxd_STA(pData,4+dwFunCode-0x721);
			return;
		}
}

//电表参数被改变的时间，用于生成事项
void RxParaChangeTime(char *p)
{
TTime Tm;
DWORD dwTime1,dwTime2;

//	if(GetDDNum()<41)
		return;

	p++;
	Tm.wYear = a2i(p,2)+2000;	p+=3;

	Tm.Mon = a2i(p,2); p+=3;
	Tm.Day = a2i(p,2); p+=3;
	Tm.Hour = a2i(p,2); p+=3;
	Tm.Min = a2i(p,2); 
	Tm.Sec =0;

	dwTime1=Time2Sec(&Tm);
//	dwTime2=ReadDD(40);
	if(dwTime1!=dwTime2)
	{
//		WriteDD(40,dwTime1);
	}
}

void Rx_FuJian(DWORD dwFunCode,char *pData)
{
	switch(dwFunCode)
	{
	//		case 0x3	: return;	//当前时间
	//		case 0x4	: return;	//当前日期

		case 0x5	: dwFunCode=4;	//正向有功总
		case 0x6	: //正向有功峰
		case 0x7	: //正向有功平
		case 0x8	: //正向有功谷
			Rxd_DD(pData,0+dwFunCode-4);	return;	

		case 0x13   : Rxd_DD(pData,10+0);	return;	//正向无功总

		case 0x9 	: dwFunCode=8;//反向有功总
		case 0x10	: //反向有功峰
		case 0x11	: //反向有功平
		case 0x12	: //反向有功谷
			Rxd_DD(pData,5+dwFunCode-8);	return;	

		case 0x16   : Rxd_DD(pData,15+0);	return;	//反向无功总
	
		
		case 0x17	: Rxd_XL(pData,0+0);return; //正向有功总最大需量

		case 0x18	: Rxd_XL(pData,5+2);return;	//反向有功需量总
	}		
}

void Rx_Default(DWORD dwFunCode,char *pData)
{
		switch(dwFunCode)
		{
		case 0x11	: Rxd_Time(pData);	return;	//当前时间
		case 0x12	: Rxd_Date(pData);	return;	//当前日期

		case 0x20	: dwFunCode=(0x81-2);	//正向有功总
		case 0x81	: //正向有功峰
		case 0x82	: //正向有功平
		case 0x83	: //正向有功谷
		
			Rxd_DD(pData,0+dwFunCode-(0x81-2));
			return;	

		case 0x21   : dwFunCode=(0x91-2);//正向无功总
		case 0x91	: //正向无功峰
		case 0x92	: //正向无功平
		case 0x93	: //正向无功谷
			Rxd_DD(pData,10+dwFunCode-(0x91-2));	
			return;	

		case 0x22	: dwFunCode=(0x381-2);	//反向有功总
		case 0x381	: //反向有功峰
		case 0x382	: //反向有功平
		case 0x383	: //反向有功谷
			Rxd_DD(pData,5+dwFunCode-(0x381-2));
			return;	


		case 0x23   : dwFunCode=(0x391-2);	//反向无功总
		case 0x391	: //反向无功峰
		case 0x392	: //反向无功平
		case 0x393	: //反向无功谷
			Rxd_DD(pData,15+dwFunCode-(0x391-2));	
			return;	
			
			
		case 0x36	: Rxd_XL(pData,5+0);return;	//反向有功需量总
		case 0x37	: Rxd_XL(pData,15+0);return;	//反向无功需量总
			
		case 0x4C1	: //A相电压
		case 0x4C2	: //B相电压
		case 0x4C3	: 
			Rxd_YC(pData,0+dwFunCode-0x4C1);	
			return;	//C相电压
			
		case 'A'	: //A相电流
		case 'B'	: //B相电流
		case 'C'	: //C相电流
			Rxd_YC(pData,3+dwFunCode-'A');	
			return;	
		}
}
void Rx_Customize( TMZfb446 *p, char *pB )
{
char szCode[CODE_SIZE];
BYTE byI, byJ;
int nIndex;
char *pData;
	for ( byI=0; byI<CODE_SIZE && pB[byI] != '('; ++byI )
	{
		szCode[byI] = pB[byI];
	}
	if ( byI == CODE_SIZE ) 
	{
//		Trace( "兰吉尔功能码过长" );
		return;
	}
	pData = &pB[byI];
	for ( byJ=0; byJ<255; ++byJ )
	{
		if ( 0 == memcmp( p->stLMMap[byJ].szLCode, szCode, byI ) )
		{
			break;
		}
	}
	if ( byJ == 255 ) 
	{
//		Trace( "兰吉尔功能码未映射" );
		return;
	}
	nIndex = p->stLMMap[byJ].dwMCode%10000; //序列号
	switch( p->stLMMap[byJ].dwMCode/10000 ) 
	{
	case 0://0-电度
		Rxd_DD( pData, nIndex );
		break;
	case 1://1-需量
		Rxd_XL( pData, nIndex );
		break;
	case 2://2-遥测
		Rxd_YC( pData, nIndex );	
		break;
	case 3://3-时间
		Rxd_Time(pData);
		break;
	case 4://4-日期
		Rxd_Date(pData);
		break;
	case 5://5-电表参数被修改的时间
		RxParaChangeTime(pData);
		break;
	default:
		Trace( "未知映射码[%d]", p->stLMMap[byJ].dwMCode );
		break;
	}
}

void RxData(TMZfb446 *p,char *pB)
{
BYTE byOffset;
WORD wID = GetDriveID();	

DWORD dwFunCode=GetFunCode(pB,&byOffset);
	if ( wID == 18 ) 
	{//定制
		Rx_Customize( p, pB );
		return;
	}
	
	if(dwFunCode == VALIDDATA)
		return;
	
	pB+=byOffset;


//	Trace("FCode %x",dwFunCode);
	switch(wID)
	{
	case 12://江西九江兰吉尔表43
		Rx_JiuJiang(dwFunCode,pB);
		return ;

	case 13://江苏兰吉尔规约44
		Rx_JiangSu(dwFunCode,pB);
		return ;
	case 14://福建永安兰吉尔表规约45
		Rx_FuJian(dwFunCode,pB);
		return ;

	case 15: //江苏盐城兰吉尔规约67
		Rx_YanCheng(dwFunCode,pB);
		return;

	case 16://广西兰吉尔表规约69
		Rx_GuangXi(dwFunCode,pB);
		return ;
	case 17: //广东兰吉尔规约73
		if((dwFunCode == 0x91)&&(byOffset == 2))
			return;
		Rx_GDong(dwFunCode,pB);
		return;
	case 19:
	default:
//		if(p->m_byCodeDef==1)
//			Rx_WithPara(dwFunCode,pB,byOffset);
//		else
			Rx_Default(dwFunCode,pB);
		return;
	}
}


void UnLockPass(TMZfb446 *p,char *pRxFm)
{
DWORD i;
TTx *pTx=GetTx();
char *pBuf=(char *)pTx->pBuf;
BYTE byLen;
BYTE byNo;
BYTE m_byP0Pass[8];			//电表密码
BYTE m_byP2Pass[8];			//电表密码

	pRxFm+=5;

	memset(m_byP0Pass,0,8);
	memset(m_byP2Pass,0,8);

	for(i=0;i<8;i++)
	{
		m_byP0Pass[i] = Bcd2Dec(pRxFm[i]);
		m_byP2Pass[i] = (BYTE)(i+1);
	}

	m_byP2Pass[7] = m_byP0Pass[7];
	switch(m_byP2Pass[7])
	{
	case 0:
	case 5:
		m_byP2Pass[0] = (m_byP2Pass[0]+m_byP0Pass[0])%16;
		m_byP2Pass[1] = (m_byP2Pass[1]+m_byP0Pass[1])%16;
		m_byP2Pass[2] = (m_byP2Pass[2]+m_byP0Pass[2])%16;
		m_byP2Pass[3] = (m_byP2Pass[3]+m_byP0Pass[3])%16;
        break;
    case 1:
		m_byP2Pass[0] = m_byP2Pass[0] | m_byP0Pass[0];
		m_byP2Pass[1] = m_byP2Pass[1] | m_byP0Pass[1];
		m_byP2Pass[2] = m_byP2Pass[2] | m_byP0Pass[2];
		m_byP2Pass[3] = m_byP2Pass[3] | m_byP0Pass[3];
		break;
	case 2:
		m_byP2Pass[0] = m_byP2Pass[0] ^ m_byP0Pass[0];
		m_byP2Pass[1] = m_byP2Pass[1] ^ m_byP0Pass[1];
		m_byP2Pass[2] = m_byP2Pass[2] ^ m_byP0Pass[2];
		m_byP2Pass[3] = m_byP2Pass[3] ^ m_byP0Pass[3];
		break;
	case 3:
		m_byP2Pass[0] = (m_byP2Pass[0]+m_byP0Pass[0])%16;
		m_byP2Pass[1] = (m_byP2Pass[1]+m_byP0Pass[1])%16;
		m_byP2Pass[2] = (m_byP2Pass[2]+m_byP0Pass[2])%16;
		m_byP2Pass[3] = m_byP2Pass[3] | m_byP0Pass[3];
		break;
	case 4:
		m_byP2Pass[0] = (m_byP2Pass[0]+m_byP0Pass[0])%16;
		m_byP2Pass[1] = (m_byP2Pass[1]+m_byP0Pass[1])%16;
		m_byP2Pass[2] = (m_byP2Pass[2]+m_byP0Pass[2])%16;
		m_byP2Pass[3] = m_byP2Pass[3] ^ m_byP0Pass[3];
	}

	

//	m_byP2Pass[0] =1;
	
	pTx->dwRptr = pTx->dwWptr = 0;


	strcpy(pBuf,"\1P2\2(");

	byLen=5;
	for(byNo=0;byNo<8;byNo++)
		pBuf[byLen++] = Dec2Bcd(m_byP2Pass[byNo]);

	pBuf[13]=')';
	pBuf[14]=ETX;
	pBuf[15]=BCC((BYTE*)&pBuf[1],14);
	pTx->dwWptr = 16;
/*

	byLen=0;
	pBuf[byLen++] = SOH;
	pBuf[byLen++] = 'P';
	pBuf[byLen++] = '2';
	pBuf[byLen++] = STX;
	pBuf[byLen++] = '(';
	for(byNo=0;byNo<8;byNo++)
		pBuf[byLen++] = Dec2Bcd((BYTE)m_byP2Pass[byNo]);
	pBuf[byLen++] = ')';
	pBuf[byLen++] = ETX;
	pBuf[byLen++] = BCC((BYTE*)&pBuf[1],14);
	pTx->dwWptr = byLen;
*/

	PortTxClear();

	p->WaitForACK = TRUE;
	SetSFlag(MSF_WTM,0);
}

void RxCmd(TMZfb446 *p,char *pB)
{
	switch(pB[1])
	{
	case 'P':
		if(pB[2]=='0')
		{
			UnLockPass(p,pB);
			
		}
		break;
	case 'B':
		break;
	}
}

void TxCmd(TMZfb446 *p)
{
	if(CheckClearSFlag(MSF_WTM,0))
	{
		Txd_WTM(p);
		return;
	}

	//发送退出指令
	Txd_B0(p);
	return;
}
BOOL SwitchToRReqFlag(DWORD dwFlag)
{
//TMZfb446*pGy=(TMZfb446 *)GethGy();
TMZfb446 *p = (TMZfb446 *)GethApp();	
//WORD wDevNum=pGy->wDevNum;
//TDevInfo *pDI=(TDevInfo *)pGy->apDI;
//TDev *pDev;
//WORD wDevNo;
	
//	for(wDevNo=0;wDevNo<wDevNum;wDevNo++,pDI++)
	{
//		pDev	= &Dev[nDevChk(pDI->nDev)];
		if(p->dwTxFlag & 0xFFFFFF)
		{
//			pGy->wDevNo	= wDevNo;
//			pGy->pDI	= pDI;
			return TRUE;
		}
	}
	return FALSE;
}

void ClrRealRxFlag(DWORD dwFlag)
{
TMZfb446 *p = (TMZfb446 *)GethApp();	
		
	if(HHBYTE(p->dwRxFlag) == HHBYTE(dwFlag))
		p->dwRxFlag	&= ~(dwFlag&0xFFFFFF);
}

static BOOL RxMonitor2(TMZfb446 *p,char *pB)
{

	switch(*pB)
	{
	case '/':  // /LGZ4ZMB410CT647.SsE  登陆报文
		Txd_Ack(p);
		return TRUE;
	case STX://开始发送报文 02
		pB++;//跳过02解析后面的报文
		RxMonitor2(p,pB);
		return TRUE;

	case 6://开始发送报文 02
		if(p->WaitForACK)
		{
			TxCmd(p);
		}
		return TRUE;

	case '!'://报文结束 
		DisRstDogOff();
		//清除发送结束标志
		return FALSE;
	case '0'://表地址
		RxAddr(p,pB);
		if(p->bRxEnb)
		{
//static WORD nRxOK=0;
//		nRxOK++;
//		DB_WriteAI(1,4,nRxOK);


			return  TRUE;//结束
		}

		return  FALSE;//结束

	case ETX://报文结束 
		p->bRxEnb = FALSE;
		return FALSE;

	case '('://对方发负荷曲线
		return FALSE;

	case 01://编程
		RxCmd(p,pB);
		return TRUE;

	default:

		RxData(p,pB);
		
	return TRUE;
	}
}


void  RxMonitor(void)
{
TMZfb446 *p=(TMZfb446 *)GethApp();
TRx *pRx=GetRx();
char *pB=(char *)GetRxFm();
WORD wLen=pRx->wFrameLen;
WORD i=0;

//	p->RetryCnt = 100;
	//第一次进入

	if(!RxMonitor2(p,pB))
		return;

	while(i++<wLen)
	{
		if(*pB++!='\n')
			continue;
		if(i>=wLen)
			return;
		if(!RxMonitor2(p,pB))
			return;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TK_MZFB446
//	函数功能 : 创建并运行从站兰吉尔ZFB446规约
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_MZFB446(void)
{
	StdTaskEntry(Init, sizeof(TMZfb446));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 兰吉尔ZFB446规约初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月11日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init  (void)
{
TGyCfg *pGyCfg=GetGyCfg();
TMZfb446 *p=(TMZfb446 *)GethApp();
HPARA hCfg;
char szFile[20];
WORD wID = GetDriveID();
BYTE byCodeNum, byI;
char szKDesc[4];
	pGyCfg->wGyMode			= MGYM_MASTER;
	pGyCfg->wMinDevNum		= 1;

	pGyCfg->wRxdBufSize		= MAX_RXDFM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TXDFM_SIZE;

	pGyCfg->wTxdIdleTime	= 2000; //接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 6000; //字符最大间隔 
	pGyCfg->wRxDelayMax		= 5000; //对方最长等待时间
	pGyCfg->wRxMiniChars	= 1;	

	if(GY_Init() !=TRUE)
		return FALSE;
	p->wBaudRate	= GetBaudRate(FALSE);
	p->wCurBaudRate = p->wBaudRate;
	//获取规约配制表
	if ( wID == 18 ) 
	{//定制
		/*
		DF_sprintf( szFile, "MZF%02d.INI", GetMP() );
				hCfg = Cfg_Open(szFile);
				byCodeNum = Cfg_GetInt( hCfg, "CODENUM", 0 );
				for ( byI=1; byI<=byCodeNum; ++byI )
				{
					DF_sprintf( szKDesc, "L%02d", byI );
					Cfg_GetString( hCfg, szKDesc, p->stLMMap[byI].szLCode, "", CODE_SIZE );
					DF_sprintf( szKDesc, "M%02d", byI );
					p->stLMMap[byI].dwMCode = (DWORD)Cfg_GetInt( hCfg, szKDesc, 99999999 );
				}
				p->FrameMode = Cfg_GetInt(hCfg,"FrameMode",0);
				p->wAckDelay = Cfg_GetInt(hCfg,"AckDelay",200);
				p->byNeedChBD = Cfg_GetInt(hCfg,"NeedChangeBD",1);
				Cfg_Close(hCfg);*/
		
	}
	p->RetryMax = GetRetryCnt();
	SetRetryCnt(0);
	if(p->RetryMax<2)
		p->RetryMax=2;
	p->RetryCnt =100;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);

	SetAllSFlag(MSF_LOGON,MTP_CI);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 发送控制
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
TMZfb446 *p=(TMZfb446 *)GethApp();	

	if(p->RetryCnt <= p->RetryMax  )
	{
		Txd_LogOn(p,p->Program);
		return;
	}
	p->wBaudRate	= GetBaudRate(FALSE);
	//检查有无召唤实时数据标识
	if( TimeEnable() )
	{
		if(CheckClearSFlag(MSF_B0,0))
		{
			if( NeedChangeBR() && (p->wCurBaudRate != p->wBaudRate))
			{
				ModifyBaudRate(p->wBaudRate);
				p->wCurBaudRate = p->wBaudRate;
			}
			Txd_B0(p);
			return;
		}
	}
	if(TimeEnable())
	{
		SetAllSFlag(MSF_SYSTM,0);
	}
	if(CheckClearSFlag(MSF_SYSTM,0))
	{
		p->RetryCnt=0;
		Txd_LogOn(p,1);
		return;
	}
	//登陆电表
	if(GetSFlag(MSF_LOGON,MTP_CI))
	{
		p->RetryCnt=0;
		Txd_LogOn(p,0);
		return;
	}
	SetAllSFlag(MSF_LOGON,MTP_CI);
	//切换到下一块电表
	SwitchToNext();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Txd_Ack
//	函数功能 : 发送登陆成功应答
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : TMZfb446 *p
///////////////////////////////////////////////////////////////
void Txd_Ack(TMZfb446 *p)
{
TTx *pTx=GetTx();
char *pBuf=(char*)pTx->pBuf;
BYTE bTmp;

	if( TimeEnable() )
	{
		ClearSFlag(MSF_B0,0);
	}
	switch(p->wBaudRate)
	{
	case 300:
		bTmp=0;
		break;
	case 600:
		bTmp=1;
		break;
	default: //1200
		bTmp=2;
		break;
	case 2400:
		bTmp=3;
		break;
	case 4800:
		bTmp=4;
		break;
	case 9600:
		bTmp=5;
		break;
	case 19200:
		bTmp=6;
		break;
	}


	//发送前延时
//	MySleep(200);
/*	if(p->wAckDelay)
	{//发送前延时
		MySleep(p->wAckDelay);
	}
*/
	DF_sprintf(pBuf,"%c0%d%d\r\n\n",6,bTmp,p->Program);

	pTx->dwRptr = 0;
	pTx->dwWptr	= 6 ;


	
/*	Tm2=gdwRunCount;

	Tm3=Tm2-Tm1-1432;
	Tm3*=9;
	Tm3/=10;
	if(Tm3>MaxTime)
	{
		if(Tm3>65536)
			MaxTime=0x8000;
		else
			MaxTime=Tm3;

		DB_WriteAI(1,5,(WORD)MaxTime);
	}
*/
/*	if(Tm3>=800)
	{
static WORD AL=0;
		AL++;
		DB_WriteAI(1,6,AL);
	}

	if(Tm3>=1500)
	{
static WORD ER=0;
		ER++;
		DB_WriteAI(1,6,ER);
	}
*/
	
	PortTxClear();
//	Zffb446_Tx();
#if(!MOS_MSVC)
	if( NeedChangeBR() )
		MySleep(230);
	else
		MySleep(160);
#else
	MySleep(50);
#endif	
	
	if( NeedChangeBR() && p->wCurBaudRate!=p->wBaudRate )
	{
		ModifyBaudRate(p->wBaudRate);
		p->wCurBaudRate = p->wBaudRate;
	}


	DisableUnLock(FALSE);


	DisRstDogOff();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Txd_LogOn
//	函数功能 : 发送登陆电表命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : TMZfb446 *p
//				Program 编程标志 0/1			
///////////////////////////////////////////////////////////////
void Txd_LogOn(TMZfb446 *p,BYTE Program)
{
TTx *pTx=GetTx();
//TRx *pRx=GetRx();	
char *pBuf=(char *)pTx->pBuf;
DWORD dwAddr=GetAddr();
WORD  wAddrHi = GetAddrEx();

	DisableUnLock(FALSE);
	
	pTx->dwRptr = pTx->dwWptr = 0;
	p->RetryCnt ++;
	p->Program = Program;
	p->wCurBaudRate	= GetBaudRate(TRUE);
	if( NeedChangeBR() )
	{
		if(p->wCurBaudRate != 300)
		{
			ModifyBaudRate(300);
			p->wCurBaudRate = 300;
		}
	}
	else if(p->wCurBaudRate != p->wBaudRate)
	{
		ModifyBaudRate(p->wBaudRate);
		p->wCurBaudRate	= p->wBaudRate;
	}
	ClearSFlag(MSF_LOGON,MTP_CI);

	//发送登陆命令
//	if(p->NoAddr)
//	{
//		strcpy(pBuf,"/?!\r\n");
//		pTx->dwWptr = 5;
//	}
//	else
	{

		if(wAddrHi)
		{
			DF_sprintf(pBuf,"/?%x%08x!\r\n",wAddrHi,dwAddr);
		}
		else
		{
			if ( dwAddr == 0 ) 
			{
				DF_sprintf( pBuf, "/?!\r\n" );
			}
			else
			{
				DF_sprintf(pBuf,"/?%x!\r\n",dwAddr);
			}
		}
		pTx->dwWptr = strlen(pBuf);
	}
	p->bRxEnb = TRUE;
/*
	Tm1=gdwRunCount;
	TxCnt1++;
	DB_WriteAI(1,1,(WORD)TxCnt1);
*/
	PortRxClear();
	PortTxClear();
	DisRstDogOn();
	pTx->dwWptr=0;
	if( TimeEnable() )
	{
		SetSFlag(MSF_B0,0);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Txd_WTM
//	函数功能 : 发送对钟命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : TMZfb446 *p
///////////////////////////////////////////////////////////////

void Txd_WTM(TMZfb446 *p)
{
TTx *pTx=GetTx();
char *pBuf=(char *)pTx->pBuf;
BYTE byLen=0;
TTime tTime;	

	GetTime(&tTime);
	tTime.wYear %= 100;
	pTx->dwRptr = pTx->dwWptr = 0;

	DF_sprintf((char*)pBuf,"%cW2%cC003(%02d%02d%02d%02d%02d%02d0120)%c",1,2,tTime.wYear,tTime.Mon,tTime.Day,tTime.Hour,tTime.Min,tTime.Sec,3);
	byLen=27;
	pBuf[byLen] = BCC((BYTE*)&pBuf[1],(BYTE)(byLen-1));
	byLen++;
//	pBuf[byLen++] = 0x0D;
//	pBuf[byLen++] = 0x0A;
	pTx->dwWptr = byLen;

	PortTxClear();

#if(0)
	pBuf[byLen++] = SOH;
	pBuf[byLen++] = 'W';
	pBuf[byLen++] = '2';
	pBuf[byLen++] = STX;
	pBuf[byLen++] = 'C';
	pBuf[byLen++] = '0';
	pBuf[byLen++] = '0';
	pBuf[byLen++] = '3';
	pBuf[byLen++] = '(';
	pBuf[byLen++] = '0'+tTime.wYear/10;
	pBuf[byLen++] = '0'+tTime.wYear%10;
	pBuf[byLen++] = '0'+tTime.Mon/10;
	pBuf[byLen++] = '0'+tTime.Mon%10;
	pBuf[byLen++] = '0'+tTime.Day/10;
	pBuf[byLen++] = '0'+tTime.Day%10;
	pBuf[byLen++] = '0'+tTime.Hour/10;
	pBuf[byLen++] = '0'+tTime.Hour%10;
	pBuf[byLen++] = '0'+tTime.Min/10;
	pBuf[byLen++] = '0'+tTime.Min%10;
	pBuf[byLen++] = '0'+tTime.Sec/10;
	pBuf[byLen++] = '0'+tTime.Sec%10;
	pBuf[byLen++] = '0';
	pBuf[byLen++] = '1';
	pBuf[byLen++] = '2';
	pBuf[byLen++] = '0';
	pBuf[byLen++] = ')';
	pBuf[byLen++] = ETX;
	pBuf[byLen] = BCC(&pBuf[1],(BYTE)(byLen-1));
	byLen++;
	pBuf[byLen++] = 0x0D;
	pBuf[byLen++] = 0x0A;
	
	pTx->dwWptr = byLen;
#endif
}



///////////////////////////////////////////////////////////////
//	函 数 名 : Txd_B0
//	函数功能 : 发送中止通信命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : TMZfb446 *p
///////////////////////////////////////////////////////////////

void Txd_B0(TMZfb446 *p)
{
TTx *pTx=GetTx();
char *pBuf=(char *)pTx->pBuf;
BYTE byLen=0;
	
	pTx->dwRptr = pTx->dwWptr = 0;

	pBuf[byLen++] = SOH;
	pBuf[byLen++] = 'B';
	pBuf[byLen++] = '0';
	pBuf[byLen++] = ETX;
	pBuf[byLen++] = BCC((BYTE *)&pBuf[1],3);
	pTx->dwWptr = byLen;

	PortTxClear();
}



//读出数据
DWORD GetDataQ(char *pDataIn,BYTE byOutBufLen,char *pDataOut)
{
char *p=pDataIn;
DWORD i,j=0;

//..	if(p[0] != '(')
//..		return VALIDDATA;	
	for(i=0;j<byOutBufLen;i++)
		if(p[i] == '(')
			break;
	i++;
	for(;j<byOutBufLen;i++)
	//..for(i=1;j<byOutBufLen;i++)
	{
		if(p[i]==')')
			break;
		if((p[i]>='0')&&(p[i]<='9'))
			pDataOut[j++] = p[i] - '0';
	}
	return j;
}

//正向有功
void Rxd_DD(char *pData,int byNo)
{
BYTE byOffset;
DWORD dwDDValue=GetData(pData,&byOffset);

	if(dwDDValue == VALIDDATA)
		return;

	dwDDValue = DWBcd2Bin(dwDDValue);
	WriteDD((DWORD)byNo,dwDDValue);
}


void Rxd_YC(char *pData,int byNo)
{
BYTE byOffset;
DWORD dwDDValue=GetData(pData,&byOffset);
short nValue;//=(short)DWBcd2Bin();

	if(dwDDValue == VALIDDATA)
		return;
	nValue = (short)DWBcd2Bin(dwDDValue);
	WriteYC((DWORD)byNo,nValue);
}

//void Rxd_STA(char *pData,int byNo)
//{
//BYTE byOffset;
//DWORD dwValue=GetData(pData,&byOffset);
//
//	if(dwValue == VALIDDATA)
//		return;
//	dwValue = DWBcd2Bin(dwValue);
//	WriteSta((DWORD)byNo,dwValue);
//}

void Rxd_Time(char *pData)
{
TMZfb446 *p=(TMZfb446 *)GethApp();	

//	if(!TimeEnable2())
//		return;
	if((pData[0] != '(')||(pData[9] != ')'))
	{
		p->Time.wMSec	= 0x0;
		return;
	}
	p->Time.Hour	= (pData[1]-'0')*10+pData[2]-'0';
	p->Time.Min	= (pData[4]-'0')*10+pData[5]-'0';
	p->Time.Sec	= (pData[7]-'0')*10+pData[8]-'0';
	p->Time.wMSec	= 0xffff;
}

void Rxd_Date(char *pData)
{
/*
TMZfb446 *p=(TMZfb446 *)GethApp();	
TTime Time;
DWORD dwTmp1,dwTmp2;	
WORD SMin,EMin;

	if(!TimeEnable2())
		return;
	if((pData[0] != '(')||(pData[9] != ')'))
	{
		p->Time.wMSec	= 0x0;
		return;
	}
	if(p->Time.wMSec != 0xffff)
		return;
	p->Time.wMSec	= 0x0;
	p->Time.wYear	= (pData[1]-'0')*10+pData[2]-'0'+2000;
	p->Time.Mon	= (pData[4]-'0')*10+pData[5]-'0';
	p->Time.Day	= (pData[7]-'0')*10+pData[8]-'0';
	
	dwTmp1	= Time2Sec(&p->Time);
	//比较时间
	GetTime(&Time);
	dwTmp2	= Time2Sec(&Time);
	if(dwTmp2 > dwTmp1)
		dwTmp2	-= dwTmp1;
	else
		dwTmp2	= dwTmp1-dwTmp2;
	GetMetTimeSetScope(&SMin,&EMin);
	dwTmp2			/= 60;
	if((WORD)dwTmp2 < SMin)
		return;//小于误差范围以内
	if(EMin)
	{
		if(dwTmp2 > EMin)
			return;//超过采集器最大时间范围，认为采集器
	}
	if(p->m_byTimeSpiFlag == 0)
	{
		p->m_byRetryNo++;
		if(p->m_byRetryNo >= 3)
			p->m_byTimeSpiFlag	= 1;
	}
*/
}

//需量存贮
void Rxd_XL(char *pbyData,int wStartNo)
{
BYTE byOffset=0;
TXL XL;
char pbyXLTM[20];
WORD wData;
DWORD dwDDValue=GetData(pbyData,&byOffset);
DWORD dwDataLen;

	if(dwDDValue == VALIDDATA)
		return;
	memset(pbyXLTM,0,20);
	XL.dwValue = DWBcd2Bin(dwDDValue); 
	dwDataLen = GetDataQ(&pbyData[byOffset],20,pbyXLTM);
	if((dwDataLen==VALIDDATA)||(dwDataLen!=10))
		return;

	//获取需量发生年
	wData = pbyXLTM[0]*10+pbyXLTM[1];//..MW(pbyXLTM[0],pbyXLTM[1]);
	//..wData = WBcd2Bin(wData);
	XL.Time.wYear = (WORD)(2000+wData);
	wData = pbyXLTM[2]*10+pbyXLTM[3];//..MW(pbyXLTM[2],pbyXLTM[3]);
	//..wData = WBcd2Bin(wData);
	XL.Time.Mon = (BYTE)wData;
	wData = pbyXLTM[4]*10+pbyXLTM[5];//..MW(pbyXLTM[4],pbyXLTM[5]);
	//..wData = WBcd2Bin(wData);
	XL.Time.Day = (BYTE)wData;
	wData = pbyXLTM[6]*10+pbyXLTM[7];//..MW(pbyXLTM[6],pbyXLTM[7]);
	//..wData = WBcd2Bin(wData);
	XL.Time.Hour = (BYTE)wData;
	wData = pbyXLTM[8]*10+pbyXLTM[9];//..MW(pbyXLTM[8],pbyXLTM[9]);
	//..wData = WBcd2Bin(wData);
	XL.Time.Min = (BYTE)wData;
	XL.Time.Sec = 0;
	XL.Time.wMSec = 0;
	WriteXL((DWORD)wStartNo,&XL);
}

BYTE NeedChangeBR(void)
{//是否需要改波特率
WORD wID = GetDriveID();
TMZfb446 *p=(TMZfb446 *)GethApp();	

	if( wID == ZFB446_YANCHENG )
	{//盐城，不需要更改波特率
		return FALSE;
	}
	if( wID == ZFB446_CUSTOMIZE)
	{//定制
		if ( !p->byNeedChBD ) 
		{
			return FALSE;
		}
	}
	return TRUE;
}

#endif

