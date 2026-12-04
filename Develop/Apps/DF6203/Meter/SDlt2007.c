///////////////////////////////////////////////////////////////
//	文 件 名 :SDlt645.c
//	文件功能 :从站645规约
//	作    者 : jjy
//	创建时间 : 2009年4月8日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//	2014.6.11 zhj	原程序通信地址以表号为准，改为以设备地址为准
//					增加对表号、客户编号读写的支持（湖北要求）
//	2014.6.19 zhj	控制码15修改通信地址以设备地址为准
//					修改控制码13读通信地址时帧格式错误的BUG
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "meter.h"
#if(MDB_METER == YES)
#include "SDlt2007.h"
#define MAX_VERSION			12
WORD Version[MAX_VERSION];
extern BOOL bLocalWriteEnable;
//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
//	D15--D8 编程时保存编程信息
extern void SaveEvent(WORD Type );
extern void ClearEvent(BYTE Type);
extern BYTE ReadEventOfB2Std(BYTE Type,BYTE * pBuf);
static DWORD WriteMeterNo(BYTE Type,BYTE *pBuf);
void TK_SDLT2007(void)
{
	StdTaskEntry(Init, sizeof(TSDLT645));
}

BOOL Init(void)
{//初始化
TGyCfg *pGyCfg=GetGyCfg();
	
	pGyCfg->wGyMode			= MGYM_SYS_SLAVE;		//系统类，无设备
	pGyCfg->wRxdBufSize		= MAX_RXDFM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TXDFM_SIZE;
	pGyCfg->wRxMiniChars	= 1;
	pGyCfg->wCommIdleTime	= 1000;
	if(GY_Init() !=TRUE)
		return FALSE;

	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	return TRUE;
}

DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{//检索帧
DWORD dwRc;
BYTE *pBuf=(BYTE *)hBuf;
TSDLT645Head  *pRxdFm=(TSDLT645Head *)pBuf;
BYTE byFramLen;
	
	//接收长度不够
    if (dwLen<MIN_RXDFM_SIZE)
		return FM_LESS;
	//寻找帧头，若不在位置0，则返回下次进来时所要抛弃的值
    dwRc=SearchHead2(pBuf,dwLen,0,SDLT645_SYNC,7,SDLT645_SYNC);
    if(dwRc)
		return FM_ERR	| dwRc;
	//长度
    byFramLen = pRxdFm->Len;		
	//检查
    if(byFramLen>MAX_RXDFM_SIZE)
		return FM_ERR	| 1;
	//检查长度是否够
    if((DWORD)(byFramLen+sizeof(TSDLT645Head)+2) > dwLen)
		return FM_LESS;
	//检查校验
	if( pBuf[byFramLen+sizeof(TSDLT645Head)] != CheckSum(pBuf,(byFramLen+sizeof(TSDLT645Head))) )
	{
		return FM_ERR	| 1;
	}
	//是否为下行报文
	if( pRxdFm->Control >= 0x80 )
		return FM_ERR |dwLen;
	//电表地址判断
	if(!meterNoIsOK(pRxdFm->MeterNo))
		return FM_ERR |dwLen;
    return FM_OK | dwLen; //返回本帧总长度
}
DWORD ChangeBaud(BYTE* byData)
{//复位后生效
WORD wBaud;
    
    switch(byData[1]&0xFF)
	{//BIT1-BIT6 600-19200
	case BIT1:wBaud = 600;break;
	case BIT2:wBaud = 1200;break;
	case BIT3:wBaud = 2400;break;
	case BIT4:wBaud = 4800;break;
	case BIT5:wBaud = 9600;break;
	case BIT6:wBaud = 19200;break;
	default:return SDLT645_ERR_EEPROM;
	}

//.	sys_PortCfgWrite(3,BIT0,&wBaud);
	return SDLT645_OK;
}
void RxMonitor(void)
{//接收处理
BYTE * pBuf=(BYTE *)GetRxFm();
TSDLT645Head *pHead=(TSDLT645Head *)pBuf;
BYTE *pData=(BYTE*)(&pHead[1]);
TSDLT645 *p=(TSDLT645 *)GethApp();
DWORD Result = SDLT645_NO_BACK;
BYTE i;	

	//表号
	memcpy(p->MeterNo,pHead->MeterNo,6);
	//控制字
	p->Control	= pHead->Control;
	//数据长度
	p->Len		= pHead->Len;
	p->byTxLen	= 0;
	//调用645处理数据
	p->ID0		= 0;
	p->ID1		= 0;
	p->ID2      = 0;
	p->ID3      = 0;
	//判断表号
	//数据域减33
	for(i=0; i<pHead->Len; i++)
	{
		pData[i] -= 0x33;
	}
	//判断编程按键
	switch(p->Control)
	{
//	case 0x0a://标准规约广播方式写设备地址,必须放在首行,因后有Reply = FALSE;
	case 0x14://write meter
	case 0x15://通讯地址
	case 0x17://标准规约改波特率
    case 0x18://change passowrd
	case 0x19://clear maxdemand
	case 0x1A://电表清零
	case 0x1B://clear event

		if(!bLocalWriteEnable)
		{
		//对此命令编程按键没有按下，回答错误
			p->Buf[0] = 0x80;
			p->byTxLen= 1;	
			TxData((BYTE)(p->Control|0x40), 0x01);

			return;
		}
		break;
	}
	//判断密码
	if( JudgePassword( pData ) == FALSE )
	{//标准要求修改密码出错不应答
		if( p->Control != 0x0f )
		{
			p->Buf[0] = 0x04;
			p->byTxLen= 1;	
			TxData((BYTE)(p->Control|0x40), 0x01);
		}
		return;
	}
	switch(pHead->Control)
	{//根据功能码处理
	default://非法控制字
		Result	= SDLT645_ERR_ID;
		break;
	case 0x11://读操作	
		Result = ReadMeter(pData);		
		break;	
	case 0x14://写操作	
		Result = WriteMeter(pData);			
		break;		
	case 0x08://广播校时,电表不需应答	
		ReviseTime0X08(pData);		
		return;	
	//广播方式写设备地址,没按键的表不应答,按键表应答
	//	D4--D0 0--写表号 1--用户号 2--设备号 3--全写表号、用户号、设备号
	case 0x15:	
		Result = WriteMeterNo( 2, pData );   //zhj 2014.6.19 通信以设备地址为准
		break;
    //改波特率
	case 0x17:
		Result = ChangeBaud(pData); 
		break;
	//广播读地址
	case 0x13:
		ReadMetID(2,p->Buf);  //zhj 2014.6.11 通信以设备地址为准
		p->byTxLen	= 6;
		Result = SDLT645_OK;
		break;
	case 0x18:
		//标准要求密码修改不成功情况不应答
		Result = ChangePassword0X0F(pData);
		break;
	//清除最大需量
	case 0x19://
		ClearMaxDemand();
		Result = SDLT645_PRG_OK;
		//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能
		//	D15--D8 编程时保存编程信息
		SaveEvent(1);
		break;
		//清除电能
	case 0x1A:
		Result = ClearEnergy0X16(pData);
		break;
	}
	if(Result == SDLT645_NO_BACK)
		return;
	if((Result&0x10000000))
	{//返回错误信息
		p->Buf[0]	= (BYTE)Result;
		p->byTxLen	= 1;
		p->Control	|= 0x40;
	}
	//返回正常信息
	TxData(p->Control, p->byTxLen);
}
//	D4--D0 0--写表号 1--用户号 2--设备号 3--全写表号、用户号、设备号
static DWORD WriteMeterNo(BYTE Type,BYTE *pBuf)
{
TMeterPara *pPara=&MeterPara;
BYTE Size;
WORD wOffset;

	if(Type > 3)
	{
		return SDLT645_ERR_ID;
	}
	Size		= 6;
	if( Type == 3 )
	{
		Size	= (6*3);
		Type	= 0;
	}
	memcpy(&pPara->FSubPara11.MeterNo[Type*6],pBuf,Size);
	wOffset		= (WORD)((DWORD)pPara->FSubPara11.MeterNo-(DWORD)&pPara->WeekStatus);
	WritePara2(wOffset,pPara->FSubPara11.MeterNo,18);
	SaveEvent(0);
	return SDLT645_PRG_OK;
}
//标准要求密码修改出错不应答
DWORD ChangePassword0X0F(BYTE *RData)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE i;
WORD wOffset;

    i= RData[3]-1;//几级密码
	if(  i < 5)//最大到4级
	{	
		memcpy(&pPara->Password[i],&RData[8],4);
		wOffset			= (WORD)((DWORD)pPara->Password-(DWORD)&pPara->WeekStatus);
		WritePara2(wOffset,(BYTE *)pPara->Password,sizeof(DWORD)*4);
		//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
		//	D15--D8 编程时保存编程信息
		SaveEvent(0);
		return SDLT645_PRG_OK;
	}
	else
	{
		return SDLT645_NO_BACK;
	}
}

void ReviseTime0X08(BYTE * pData)
{//广播校时电表不应答
static DWORD dwDays=0;
DWORD dwTmp;
WORD i;
TTime t, Time;

	//得到当前时间
	GetTime( &t );
	dwTmp	= Time2Min(&t)/1440;
	if(dwTmp == dwDays)
	{
		Trace("广播校时次数超过1次!");
		return;
	}
	for( i=0; i<6; i++ )
	{
		pData[i] = Bcd2Bin(pData[i]);
	}
	//取出时间
	Time.wMSec = 0;
	Time.Sec   = pData[0];
	Time.Min   = pData[1];
	Time.Hour  = pData[2];
	Time.Day   = pData[3];
	Time.Mon   = pData[4];
	Time.wYear = 2000 + pData[5];
	if( Abs( Time2Min(&t) - Time2Min(&Time ) ) > 5 )
	{
		Trace("广播校时时差超过5分钟!");
		return;
	}
	SetTime(&Time);
	dwDays	= dwTmp;
	//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
	//	D15--D8 编程时保存编程信息
	SaveEvent(2);
}

DWORD ReadDuanXiangB3(void)
{
DWORD dwNo=0,dwData=0;
TSDLT645 * p = (TSDLT645 *)GethApp();
BYTE byLen=0,byNum=1,byI=0;
WORD wMPNo = GetJCMPNo();

	if(wMPNo==0xffff)
		wMPNo = MP_STARTNO;

	p->byTxLen = 0;
    switch(p->ID2)
	{
	case 1:
		if(p->ID0 == 1)
			dwNo = 1;
		else
			dwNo = 5;
		break;
	case 2:
		if(p->ID0 == 1)
			dwNo = 2;
		else
			dwNo = 6;
		break;
	case 3:
		if(p->ID0 == 1)
			dwNo = 3;
		else
			dwNo = 7;
	default:return SDLT645_ERR_ID;
    }
	mpReadDx(wMPNo,dwNo,&dwData);
	dwData = DWBin2Bcd(DWX86(dwData));
	p->Buf[byLen++] = LLBYTE(dwData);
	p->Buf[byLen++] = LHBYTE(dwData);
	p->Buf[byLen++] = HLBYTE(dwData);
	p->byTxLen = byLen;

	return SDLT645_OK;
}

//读电能
static DWORD ReadEnergy(void)
{
TMeterPara *pPara=&MeterPara;
DWORD i;
TSDLT645 * p = (TSDLT645 *)GethApp();
//读数据的函数指针
BOOL (*pFunc)(WORD, WORD, WORD, BYTE *);
BYTE *pBuf=p->Buf;
BYTE  Mon, Ratio, Temp,DataLength;
WORD Type;
	DataLength = sizeof(DWORD);
	switch( p->ID3 )
	{
	case 0x00:	pFunc = DbReadEnergyBCD;	break;	//读电能
	default:	return SDLT645_ERR_ID;
	}
	//得到类型
	switch(p->ID2)
	{
	case 2:	Type = 1;	break;//反有
	case 3:	Type = 2;	break;//组合1
	case 1:
	case 4:	
	case 5:	
	case 6:	
	case 7:
	case 8: Type = p->ID2-1;break;//一到四象限
	case 0x15:Type = 0x100;break;
	case 0x29:Type = 0x200;break;
	case 0x3D:Type = 0x300;break;
	default:return SDLT645_ERR_ID;
	}
	//得到月份
	if(p->ID0 > 2)
		return SDLT645_ERR_ID;
	Mon = p->ID0;
	//得到费率
	Ratio = p->ID1 ;
	//当前费率数
	Temp = pPara->FSubPara13.RatioNumber;
	//集合
	if( Ratio == 0xff )
	{
		for(i=0; i<=Temp; i++)
		{
			(*pFunc)(Type, (WORD)i, Mon, &(pBuf[i*DataLength]));
		}
	}
	else if( Ratio <= Temp )
	{
		(*pFunc)(Type, Ratio, Mon, pBuf);
		i = 1;
	}
	else
	{
		return SDLT645_ERR_OVER_RATIO;
	}
	p->byTxLen	= (BYTE)(i*DataLength);
	return SDLT645_OK;
}
static DWORD ReadDemand(void)
{
TMeterPara *pPara=&MeterPara;
DWORD i;
TSDLT645 * p = (TSDLT645 *)GethApp();
//读数据的函数指针
BYTE *pBuf=p->Buf;
BYTE Type, Mon, Ratio, Temp;
	
	//得到类型
	switch(p->ID2)
	{
	case 2:	Type = 1;	break;//反有
	case 3:	Type = 2;	break;//组合1
	case 1:
	case 4:	
	case 5:	
	case 6:	
	case 7:
	case 8: Type = p->ID2-1;break;//一到四象限
	default:return SDLT645_ERR_ID;
	}
	//得到月份
	Mon = min(p->ID0,2);
	//得到费率
	Ratio = p->ID1 ;
	//当前费率数
	Temp = pPara->FSubPara13.RatioNumber;
	//集合
	if( Ratio == 0x0f )
	{
		for(i=0; i<=Temp; i++)
		{
			if(DbReadDemandBCD((WORD)(Type),(WORD)(i),(WORD)(Mon),&(pBuf[i*8])))
			{
				DbReadTDemandBCD((WORD)(Type),(WORD)(i),(WORD)(Mon),&(pBuf[i*8+3]));
			}
		}
	}
	else if( Ratio <= Temp )
	{
		if(DbReadDemandBCD((WORD)(Type),(WORD)(Ratio),(WORD)(Mon),pBuf))
		{
			DbReadTDemandBCD((WORD)(Type),(WORD)(Ratio),(WORD)(Mon),&pBuf[3]);
		}
		i = 1;
	}
	else
	{
		return SDLT645_ERR_OVER_RATIO;
	}
	p->byTxLen	= (BYTE)(i*8);
	return SDLT645_OK;
}
static DWORD ReadTimeXLSD(void)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
BYTE *pBuf=p->Buf;
TTime Time;
BYTE byI,byJ;

	if( p->ID1 == 1 && p->ID2 == 0)
	{
		switch(p->ID0)
		{
		case 1:
			GetTime(&Time);
			pBuf[p->byTxLen++]	= Bin2Bcd(GetWeek(&Time));
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Day);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Mon);
			pBuf[p->byTxLen++]	= Bin2Bcd((BYTE)(Time.wYear%100));
			break;
		case 2:
			GetTime(&Time);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Sec);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Min);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Hour);
			break;
		case 3:
           	pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara12.DemandPeriod);
			break;
		case 4:
           	pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara12.DemandControl);
			break;
		default:return SDLT645_ERR_ID;
		}
	}
	else if(p->ID1 == 2&& p->ID2 == 0)
	{
		switch(p->ID0)
		{
		case 1:
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.TimeZoneNum);
			break;
		case 2:
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.TimePeriodTableNum);
			break;
		case 3:
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.TimePeriodNum);
			break;
		case 4:
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.RatioNumber);
			break;
		case 5:
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.HolidayNum);	
			break;
		default:return SDLT645_ERR_ID;
		}
	}
	else if(p->ID1 ==0 && p->ID2 == 1)
	{
        switch(p->ID0)
		{
		case 0:
			for(byI=0;byI<MAX_TIME_AREA;byI++)
			{
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeArea[byI][0]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeArea[byI][1]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeArea[byI][2]);
			}
			break;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
			byJ = p->ID0-1;
			for(byI=0;byI<MAX_TIME_SEG;byI++)
			{
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][0]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][1]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][2]);
			}
			break;
		default: return SDLT645_ERR_ID;
		}
	}
	else if(p->ID1 ==4 && p->ID2 == 0)
	{
        if(p->ID0 == 1)
		{
		    ReadMetID(2,pBuf);
			p->byTxLen += 6;
		}
		else if(p->ID0 == 2) //zhj 2014.6.11
		{
		    ReadMetID(0,pBuf);
			p->byTxLen += 6;
		}
		else if(p->ID0 == 0x0E) //zhj 2014.6.11
		{
		    ReadMetID(1,pBuf);
			p->byTxLen += 6;
		}
		else
			return SDLT645_ERR_ID;
	}
	//状态字
	else
	{
		return SDLT645_ERR_ID;
	}
	return SDLT645_OK;
}

static DWORD WriteTimeXLSD(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
TTime Time;
int i=0,nNum=0,j=0;
WORD wOffset;

    if(p->ID1 == 1 && p->ID2 == 0)
	{
		switch(p->ID0)
		{
		case 01:
			GetTime(&Time);
			for( i=0; i<4; i++ )
				pData[i] = Bcd2Bin(pData[i]);
			i=0;
			i++;//week
			Time.Day   = pData[i++];//1
			Time.Mon   = pData[i++];//2
			Time.wYear = (WORD)(2000 + pData[i++]);//3
			SetTime(&Time);
			break;
		case 02:
			GetTime(&Time);
			for( i=0; i<3; i++ )
				pData[i] = Bcd2Bin(pData[i]);
			i=0;
			Time.Sec   = pData[i++];
			Time.Min   = pData[i++];
			Time.Hour  = pData[i++];
			SetTime(&Time);
			break;
		case 03:
            pPara->FSubPara12.DemandPeriod		= Bcd2Bin(pData[0]);
			wOffset		= (WORD)((DWORD)&pPara->FSubPara12-(DWORD)&pPara->WeekStatus);
	        WritePara2(wOffset,&pPara->FSubPara12,sizeof(TFSubPara12));
			break;
		case 04:
            pPara->FSubPara12.DemandControl		= Bcd2Bin(pData[0]);
			wOffset		= (WORD)((DWORD)&pPara->FSubPara12-(DWORD)&pPara->WeekStatus);
	        WritePara2(wOffset,&pPara->FSubPara12,sizeof(TFSubPara12));
			break;
		default:return SDLT645_ERR_ID;
		}
	}
	else if(p->ID1 ==2 && p->ID2 == 0)
	{
		switch(p->ID0)
		{
		case 1:	pPara->FSubPara13.TimeZoneNum			= Bcd2Bin(pData[0]);break;
		case 2: pPara->FSubPara13.TimePeriodTableNum	= Bcd2Bin(pData[0]);break;
		case 3: pPara->FSubPara13.TimePeriodNum			= Bcd2Bin(pData[0]);break;
		case 4: pPara->FSubPara13.RatioNumber			= Bcd2Bin(pData[0]);break;
		case 5: pPara->FSubPara13.HolidayNum			= Bcd2Bin(pData[0]);break;
		default:return SDLT645_ERR_ID;
		}
		wOffset		= (WORD)((DWORD)&pPara->FSubPara13-(DWORD)&pPara->WeekStatus);
		WritePara2(wOffset,&pPara->FSubPara13,sizeof(TFSubPara13));		
	}
	else if(p->ID1 == 0 && p->ID2 == 1)
	{
		nNum = (p->Len-12)/3;
        switch(p->ID0)
		{
		case 0://时区数据       
			if(nNum)
				memset(pPara->TimeTable.TimeArea,0,sizeof(BYTE)*36);
			for(i=0;((i<nNum) && (i<MAX_TIME_AREA));i++)
			{
				pPara->TimeTable.TimeArea[i][0]	= Bcd2Bin(pData[i*3]);
				pPara->TimeTable.TimeArea[i][1]	= Bcd2Bin(pData[i*3+1]);
				pPara->TimeTable.TimeArea[i][2]	= Bcd2Bin(pData[i*3+2]);
			}
			wOffset		= (WORD)((DWORD)&pPara->TimeTable-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->TimeTable,sizeof(TTimeTable));
			break;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
			j = p->ID0-1;
			if(nNum)
				memset(&pPara->TimeTable.TimeSeg[j].TimeSeg,0,sizeof(TTimeSeg));
			for(i=0;((i<nNum)&&(i<MAX_TIME_SEG));i++)
			{
				pPara->TimeTable.TimeSeg[j].TimeSeg[i][0]	= Bcd2Bin(pData[i*3]);
				pPara->TimeTable.TimeSeg[j].TimeSeg[i][1]	= Bcd2Bin(pData[i*3+1]);
				pPara->TimeTable.TimeSeg[j].TimeSeg[i][2]	= Bcd2Bin(pData[i*3+2]);
			}
			wOffset		= (WORD)((DWORD)&pPara->TimeTable-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->TimeTable,sizeof(TTimeTable));
			break;
		default: return SDLT645_ERR_ID;
		}
	}
	else if(p->ID1 == 4 && p->ID2 == 0)
	{
		if(p->ID0 == 1)
		{
            WriteMeterNo( 2, pData ); 
		}
		else if(p->ID0 == 2) //zhj 2014.6.11
		{
            WriteMeterNo( 0, pData ); 
		}
		else if(p->ID0 == 0x0E) //zhj 2014.6.11
		{
            WriteMeterNo( 1, pData ); 
		}
		else 
			return SDLT645_ERR_ID;
	}
	else
	{
		return SDLT645_ERR_ID;
	}
	return SDLT645_PRG_OK;
}

//Type 	D3--D0 0--总 1--A 2--B 3--C F--总ABC全读(U,I没有全)  向规约读瞬时量靠近
//     	D7--D4 0--电压 1--电流 2--有功功率 3--无功功率 4--功率因数 (ID:B61X--B65X)
static DWORD ReadRemote(DWORD Type,DWORD dwNo,BYTE *pBuf)
{
DWORD dwDataLen=0;
WORD wTmp;
BYTE byI,byFlag;
long dwTmp;

	if(dwNo!=0xFF)
		dwNo = 1<<dwNo;
	if(Type == 0)
	{//电压
		for(byI=0;byI<3;byI++)
		{
			if(dwNo & (1<<(byI+1)))
			{
				wTmp	= (WORD)(RamDBase.RemoteData.U[byI][0]/100);
				wTmp	= WBin2Bcd(wTmp);
				pBuf[dwDataLen++]	= LOBYTE(wTmp);
				pBuf[dwDataLen++]	= HIBYTE(wTmp);
			}
		}
	}
	else if(Type == 1)
	{//电流
		for(byI=0;byI<3;byI++)
		{
			if(dwNo & (1<<(byI+1)))
			{
				dwTmp	= RamDBase.RemoteData.I[byI][0];
				dwTmp	= DWBin2Bcd(dwTmp);
				pBuf[dwDataLen++]	= LLBYTE(dwTmp);
				pBuf[dwDataLen++]	= LHBYTE(dwTmp);
				if(RamDBase.FlagByte.ExtSysStatus1 & (BIT0<<byI))
					byFlag = HLBYTE(dwTmp)|BIT7;
				else
					byFlag = HLBYTE(dwTmp);
				pBuf[dwDataLen++]	= byFlag;
			}
		}
	}
	else if(Type == 2)
	{//有功功率
		for(byI=0;byI<4;byI++)
		{
			if(dwNo & (1<<byI))
			{
				dwTmp	= RamDBase.RemoteData.P[byI][0]/100;
				dwTmp	= DWBin2Bcd(dwTmp);
				pBuf[dwDataLen++]	= LLBYTE(dwTmp);
				pBuf[dwDataLen++]	= LHBYTE(dwTmp);
				if(byI == 0)
				{
					if(RamDBase.FlagByte.MeterStatus & 0x10)
						byFlag = HLBYTE(dwTmp)|BIT7;
					else
						byFlag = HLBYTE(dwTmp);
				}
                else
				{
					if(RamDBase.FlagByte.ExtSysStatus1 & (BIT0<<(byI-1)))
						byFlag = HLBYTE(dwTmp)|BIT7;
					else
						byFlag = HLBYTE(dwTmp);					
				}
				pBuf[dwDataLen++]	= byFlag;
			}
		}
		if(dwNo & BIT4)
		{
			memset(&pBuf[dwDataLen],0,2);
			dwDataLen	+= 2;
		}
		if(dwNo & BIT5)
		{
			memset(&pBuf[dwDataLen],0,2);
			dwDataLen	+= 2;
		}
	}
	else if(Type == 3)
	{//无功功率
		for(byI=0;byI<4;byI++)
		{
			if(dwNo & (1<<byI))
			{
				dwTmp	= RamDBase.RemoteData.Q[byI][0]/100;
				dwTmp	= DWBin2Bcd(dwTmp);
				pBuf[dwDataLen++]	= LLBYTE(dwTmp);
				pBuf[dwDataLen++]	= LHBYTE(dwTmp);
				if(byI == 0)
				{
					if(RamDBase.FlagByte.MeterStatus & 0x20)
						byFlag = HLBYTE(dwTmp)|BIT7;
					else
						byFlag = HLBYTE(dwTmp);
				}
                else
				{
					if(RamDBase.FlagByte.ExtSysStatus1 & (BIT3<<(byI-1)))
						byFlag = HLBYTE(dwTmp)|BIT7;
					else
						byFlag = HLBYTE(dwTmp);					
				}
				pBuf[dwDataLen++]	= byFlag;
			}
		}
	}
	else if(Type == 4)
	{
		for(byI=0;byI<4;byI++)
		{
			if(dwNo & (1<<byI))
			{
				dwTmp	= RamDBase.RemoteData.S[byI][0]/100;
				dwTmp	= DWBin2Bcd(dwTmp);
				pBuf[dwDataLen++]	= LLBYTE(dwTmp);
				pBuf[dwDataLen++]	= LHBYTE(dwTmp);
				pBuf[dwDataLen++]	= HLBYTE(dwTmp);
			}
		}
	}
	else if(Type == 5)
	{//功率因数
		for(byI=0;byI<4;byI++)
		{
			if(dwNo & (1<<byI))
			{
				wTmp	= (WORD)(RamDBase.RemoteData.Cos[byI][0]);
				wTmp	= WBin2Bcd(wTmp);
				pBuf[dwDataLen++]	= LOBYTE(wTmp);
				if(RamDBase.FlagByte.MeterStatus & 0x10)
				{
					byFlag = HIBYTE(wTmp)|BIT7;
				}
				else
					byFlag = HIBYTE(wTmp);
				pBuf[dwDataLen++]	= byFlag;
			}
		}
	}
	return dwDataLen;
}

//读远动值
static DWORD ReadRemoteDataB6(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE *pBuf=p->Buf,byLen=0;//规约数据域中标识码后数据开始缓冲
DWORD Type,wNo;
long dwTmp;

	//读远动量
	if((p->ID2 >= 0x01 )&&(p->ID2 <= 0x06))
	{
			//0x1f:// A B C U  	0x2f:// A B C I	0x3f:// 总 A B C P
			//0x4f:// 总 A B C Q	0x5f:// 总 A B C Cos
			//所有其余的U:B611--13,I:21--23 P:30--33 Q:40--43 Cos:50--53
			//如不在标准规约内如B614则ReadRemote()返回数据长度0
		Type		= p->ID2-0x01;
        wNo         = p->ID1;
		p->byTxLen	= (BYTE)ReadRemote( Type,wNo,pBuf);
		
	}
	else if(p->ID2 == 0x80)
	{
		dwTmp	= RamDBase.RemoteData.ZSequence[0];
		dwTmp	= DWBin2Bcd(dwTmp);
		pBuf[byLen++]	= LLBYTE(dwTmp);
		pBuf[byLen++]	= LHBYTE(dwTmp);
		pBuf[byLen++]	= HLBYTE(dwTmp);
		p->byTxLen = byLen;
	}
	if(p->byTxLen)
		return SDLT645_OK;
	return SDLT645_ERR_ID;
}
static DWORD ReadEventSY(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
DWORD dwValue;//=p->Buf;//规约数据域中标识码后数据开始缓冲
DWORD dwFlag=0;
BYTE byLen = 3;
TTime Time;

//失压事件
     if(p->ID1 == 0)
	 {
		 if(p->ID0 == 1)
		 {
			 dwFlag =BIT0;
		 }
		 else if(p->ID0 == 2)
		 {
			 dwFlag =BIT1;
		 }
		 else
			 return SDLT645_ERR_ID;
	 }
	 else if(p->ID2 ==0 && p->ID1 == 1)
	 {
		 byLen = 6;
		 dwFlag = BIT2;
	 }
	 else if(p->ID2 ==0 && p->ID1 == 2)
	 {
		 byLen = 6;
		 dwFlag = BIT3;
	 }
	 else
		 return SDLT645_ERR_ID;
     ReadSyEvent(p->ID2,dwFlag,&dwValue);
	 if((dwFlag&BIT2) == BIT2 || (dwFlag&BIT3) == BIT3)
	 {
		 Sec2Time(dwValue,&Time);
		 p->Buf[0] = Bin2Bcd(Time.Sec);
		 p->Buf[1] = Bin2Bcd(Time.Min);
		 p->Buf[2] = Bin2Bcd(Time.Hour);
		 p->Buf[3] = Bin2Bcd(Time.Day);
		 p->Buf[4] = Bin2Bcd(Time.Mon);
		 p->Buf[5] = Bin2Bcd((BYTE)(Time.wYear%100));
	 }
	 else
	 {
		 dwValue = DWBin2Bcd(dwValue);
		 p->Buf[0] = LLBYTE(dwValue);
		 p->Buf[1] = LHBYTE(dwValue);
		 p->Buf[2] = HLBYTE(dwValue);
	 }

	p->byTxLen = byLen;
	return SDLT645_OK;
}
static DWORD ReadEventSl(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
DWORD dwValue;//=p->Buf;//规约数据域中标识码后数据开始缓冲
DWORD dwFlag=0;
BYTE byLen = 3;

//失流事件

	 if(p->ID0 == 1)
	 {
		 dwFlag =BIT0;
	 }
	 else if(p->ID0 == 2)
	 {
		 dwFlag =BIT1;
	 }
	 else
		 return SDLT645_ERR_ID;
	 
     ReadSlEvent(p->ID2,dwFlag,&dwValue);
     dwValue = DWBin2Bcd(dwValue);
	 p->Buf[0] = LLBYTE(dwValue);
	 p->Buf[1] = LHBYTE(dwValue);
	 p->Buf[2] = HLBYTE(dwValue);
	 
	
	p->byTxLen = byLen;
	return SDLT645_OK;
}

DWORD ClearEnergy0X16(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
	
	if( p->Len == 8 )
	{
		ClearEnergy();
		//SaveLastPrgTimePrgCount(EVENT_PROTOCOL_CLR_ENG);
		//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能
		//	D15--D8 编程时保存编程信息
		SaveEvent(3);
		return SDLT645_PRG_OK;
	}
	return SDLT645_ERR_DATA;
}

//写操作
DWORD WriteMeter(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
DWORD Result;
	
	p->ID0 = pData[0];
	p->ID1 = pData[1];
	p->ID2 = pData[2];
	p->ID3 = pData[3];
	//判断是否为电能、最大需量、最大需量发生时间
	switch(p->ID3)
	{
	case 0x04:Result = WriteTimeXLSD(&pData[12]);break;
	default:
		return SDLT645_ERR_ID;
	}
	if( Result == SDLT645_PRG_OK )
	{
		//SaveLastPrgTimePrgCount(EVENT_PROTOCOL_STD_WRITE);
		//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正
		//	D15--D8 编程时保存编程信息
		SaveEvent(0);
	}
	return Result;
}

static void PQControl(BYTE *pbyPRMode)
{//pbyPRMode[0]	正向无功，pbyPRMode[1]	反向无功
TMeterPara *pPara=&MeterPara;
WORD wOffset;

	memcpy(pPara->QControl,pbyPRMode,2);
	wOffset		= (WORD)((DWORD)pPara->QControl-(DWORD)&pPara->WeekStatus);
	WritePara2(wOffset,pPara->QControl,2);
}

//	字节1 － 正向无功描述，从高位到低位
//	4象限算法（0加1减） 3象限算法（0加1减） 2象限算法（0加1减） 1象限算法（0加1减） 4象限（0没有1有） 3象限（0没有1有） 2象限（0没有1有） 1象限（0没有1有）
//	字节2 － 反向无功描述，从高位到低位
//	4象限算法（0加1减） 3象限算法（0加1减） 2象限算法（0加1减） 1象限算法（0加1减） 4象限（0没有1有） 3象限（0没有1有） 2象限（0没有1有） 1象限（0没有1有）
DWORD DealC8(DWORD Type, BYTE * pData)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 *p=(TSDLT645 *)GethApp();
DWORD Len=0;
BYTE byQTmp[2];
WORD wOffset,wTmp;

	if( p->ID0 == 0x2f )
	{
		if( Type == 0 )
		{
			memset(p->Buf, 0, 6);
			if((pPara->QControl[0] == 0x03)&&(pPara->QControl[1] == 0x0C))
				p->Buf[Len++] = 0;
			else if((pPara->QControl[0] == 0x05)&&(pPara->QControl[1] == 0x0A))
				p->Buf[Len++] = 1;
			else if((pPara->QControl[0] == 0x09)&&(pPara->QControl[1] == 0x06))
				p->Buf[Len++] = 2;
			else if((pPara->QControl[0] == 0x09)&&(pPara->QControl[1] == 0x26))
				p->Buf[Len++] = 4;
			else
				p->Buf[Len++] = 0;
			wTmp = WBin2Bcd(pPara->VolOver);
			p->Buf[Len++] = LOBYTE(wTmp);
			p->Buf[Len++] = HIBYTE(wTmp);
			wTmp = WBin2Bcd(pPara->VolZero);
			p->Buf[Len++] = LOBYTE(wTmp);
			p->Buf[Len++] = HIBYTE(wTmp);
		}
		else
		{	//D0 -- 1 正向无功=1+3象限、反向=2+4象限
			//D1 -- 1 正向无功=1+4象限、反向=2+3象限
			//D2 -- 1 正向无功=1+4象限、反向=3-2象限
			//D3 -- 1 屏蔽手动需量复位
			if(pData[0] == 0)
			{//正向无功1+2,反向无功,3+4
				byQTmp[0]	= 0x03;	
				byQTmp[1]	= 0x0C;
			}
			else if(pData[0] == 1)
			{//正向无功1+3,反向无功,2+4
				byQTmp[0]	= 0x05;	
				byQTmp[1]	= 0x0A;
			}
			else if(pData[0] == 2)
			{//正向无功1+4,反向无功,3+2
				byQTmp[0]	= 0x09;	
				byQTmp[1]	= 0x06;
			}
			else if(pData[0] == 4)
			{//正向无功1+4,反向无功,3-2
				byQTmp[0]	= 0x09;	
				byQTmp[1]	= 0x26;
			}
			memcpy(pPara->QControl,byQTmp,2);
			pPara->VolOver = WBcd2Bin(MW(pData[2],pData[1]));
			pPara->VolZero = WBcd2Bin(MW(pData[4],pData[3]));
			wOffset		= (WORD)((DWORD)pPara->QControl-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,pPara->QControl,6);
		}
	}
	else
		return SDLT645_ERR_ID;
	if(Type == 0)
	{
		p->byTxLen	= (BYTE)Len;
		return SDLT645_OK;
	}
	return SDLT645_PRG_OK;
}
static DWORD ReadEventOther(void)
{
TMeterData *pData=pMeterData;
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE byLen=0;
WORD TempWord;

	if(p->ID2 == 0x30)
	{
		if(p->ID1 == 01 && p->ID0 == 00)
		{//电量清零次数
           	TempWord		= WBin2Bcd(pData->MeterEvent.PrgMsg[3].PrgCount);
			p->Buf[byLen++]	= LOBYTE(TempWord);
			p->Buf[byLen++]	= HIBYTE(TempWord);
			p->Buf[byLen++]	= 0;
		}
		else if(p->ID1 == 02 && p->ID0 == 00)
		{//需量清零
           	TempWord		= WBin2Bcd(pData->MeterEvent.PrgMsg[1].PrgCount);
			p->Buf[byLen++]	= LOBYTE(TempWord);
			p->Buf[byLen++]	= HIBYTE(TempWord);
			p->Buf[byLen++]	= 0;
		}
		else if(p->ID1 == 4 && p->ID0 == 0)
		{//校时次数
           	TempWord		= WBin2Bcd(pData->MeterEvent.PrgMsg[2].PrgCount);
			p->Buf[byLen++]	= LOBYTE(TempWord);
			p->Buf[byLen++]	= HIBYTE(TempWord);
			p->Buf[byLen++]	= 0;
		}
		else
	    	return SDLT645_ERR_ID;
	}
	else
		return SDLT645_ERR_ID;
	p->byTxLen = byLen;
	return SDLT645_OK;
}
static DWORD ReadFrozeDate(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE i,j;
WORD wInd=0,wMPNo = GetJCMPNo(),wLen=0;
DWORD dwTmp=0,dwTime;
TTime Time,Time1,Time2;
TXL pXL;

	if(0xFFFF == wMPNo)	//zhj 2014.12.28
		return SDLT645_ERR_ID;
    if(p->ID2 == 0x06)
	{
        switch(p->ID1)
		{
		case 0x00: 
		case 0x01: 
		case 0x02: 
		case 0x03: 
		case 0x04: 
		case 0x05: 
		case 0x06:
		case 0x07:
		case 0x08: 
		case 0x09: 
		case 0x0A: 
			wInd |= 1<<p->ID1;
			break;
		case 0x10: 
			wInd |= 1<<11;
			break;
//		case 0xFF: wInd = 0xFFF;break;//测试数据包太大发不出来
		default:return SDLT645_ERR_ID;
		}
		GetTime(&Time);
        dwTime = Time2Min(&Time)/1440*1440 ;
		Min2Time((DWORD)(dwTime- p->ID0*1440),&Time);
		//转换为抄读的日期
		for(i=0;i<=11;i++)
		{
			if(wInd & (1<<i))
			{
				if(i == 0)
				{
					mpReadDData( wMPNo,MTP_CJTIME,&Time,0, &dwTmp);
					Sec2Time(dwTmp,&Time1);
					p->Buf[wLen++] = Bin2Bcd(Time1.Min);
					p->Buf[wLen++] = Bin2Bcd(Time1.Hour);
					p->Buf[wLen++] = Bin2Bcd(Time1.Day);
					p->Buf[wLen++] = Bin2Bcd(Time1.Mon);
					p->Buf[wLen++] = Bin2Bcd((BYTE)(Time1.wYear%100));
				}
				else if(i>0 && i<9)
				{
					for(j=0;j<5;j++)
					{
						mpReadDData(wMPNo,MTP_CI,&Time,(DWORD)((i-1)*5+j),&dwTmp);
						dwTmp /= 10;
						p->Buf[wLen++] = LLBYTE(DWBin2Bcd(dwTmp));
						p->Buf[wLen++] = LHBYTE(DWBin2Bcd(dwTmp));
						p->Buf[wLen++] = HLBYTE(DWBin2Bcd(dwTmp));
						p->Buf[wLen++] = HHBYTE(DWBin2Bcd(dwTmp));
					}
				}
				else if(i>=9 && i<=10)
				{
					for(j=0;j<5;j++)
					{
						mpReadDData(wMPNo,MTP_XL,&Time,(DWORD)((i-9)*5+j),(DWORD *)&pXL);
						p->Buf[wLen++] = LLBYTE(DWBin2Bcd(pXL.dwValue));
						p->Buf[wLen++] = LHBYTE(DWBin2Bcd(pXL.dwValue));
						p->Buf[wLen++] = HLBYTE(DWBin2Bcd(pXL.dwValue));
						p->Buf[wLen++] = Bin2Bcd(pXL.Time.Min);
						p->Buf[wLen++] = Bin2Bcd(pXL.Time.Hour);
						p->Buf[wLen++] = Bin2Bcd(pXL.Time.Day);
						p->Buf[wLen++] = Bin2Bcd(pXL.Time.Mon);
						p->Buf[wLen++] = Bin2Bcd((BYTE)(pXL.Time.wYear%100));	
					}
				}
				else
				{
					Min2Time(dwTime,&Time2);//读今日零点曲线
					for(j=0;j<8;j++)
					{
					    mpReadHData(wMPNo,MTP_AI,&Time2,(DWORD)(6+j),&dwTmp);
						p->Buf[wLen++] = LLBYTE(DWBin2Bcd(dwTmp));
						p->Buf[wLen++] = LHBYTE(DWBin2Bcd(dwTmp));
						p->Buf[wLen++] = HLBYTE(DWBin2Bcd(dwTmp));
					}
				}
			}
		}
	}
	else
	    return SDLT645_ERR_ID;
	p->byTxLen = (BYTE)(wLen);
	return SDLT645_OK;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ReadMeter
//	函数功能 : 读电表数据
//	处理过程 : 
//	备    注 : 
//	作    者 : lzj
//	时    间 : 2009年4月8日
//	返 回 值 : DWORD
//	参数说明 : BYTE * pData
///////////////////////////////////////////////////////////////
DWORD ReadMeter(BYTE * pData)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
DWORD dwDI=0;
 
    dwDI = MDW(pData[3],pData[2],pData[1],pData[0]);
    p->ID0 = pData[0];
	p->ID1 = pData[1];
	p->ID2 = pData[2];
	p->ID3 = pData[3];
	switch(p->ID3)
	{
	case 0x01:return ReadDemand();
    case 0x00:return ReadEnergy();
	case 0x04:return ReadTimeXLSD();
	case 0x02:return ReadRemoteDataB6();
	case 0x10:return ReadEventSY();
	case 0x18:return ReadEventSl();
	case 0x13:return ReadDuanXiangB3();
	case 0x03:return ReadEventOther();
    case 0x05:return ReadFrozeDate();
	}
	return SDLT645_ERR_ID;
}

//判断密码
BYTE JudgePassword(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
BYTE *pByte;
BYTE Result,i,PasswordPosition=4;
BYTE UseLevel;
BYTE PermitPasswordLevel;

	Result			= TRUE;//先默认为密码对

	//暂存密码级别,如为0xff则后面不判密码
	PermitPasswordLevel = 0xff;
	if( p->Control == 0x18 )
	{//改密码
		PermitPasswordLevel = pData[4];
	}
    else if(p->Control == 0x1A|| p->Control == 0x1B)
	{
		//清电量及事件
		PermitPasswordLevel = 2;
		PasswordPosition = 0;
	}
	else if( ( p->Control == 0x14 )||( p->Control == 0x19 ))
	{//设置参数，清需量
		PermitPasswordLevel = 4;
		if(p->Control == 0x19 )
			PasswordPosition = 0;
		else
		    PasswordPosition = 4;
	}
	//不用判断密码，
	if(PermitPasswordLevel == 0xff)
	{
		return TRUE;
	}

	UseLevel = pData[PasswordPosition];
	if( UseLevel > PermitPasswordLevel )
	{
		Result = FALSE;
	}
	else
	{
		pByte = (BYTE *)&(pPara->Password[UseLevel]);
		for( i=1; i<4; i++ )
		{
			if( pData[PasswordPosition+i] != pByte[i] )
			{
				Result = FALSE;
				break;
			}
			else
			{
				Result = TRUE;
			}
		}
		//保存密码级别,在 ChangePassword0X0F()中用
		p->PwdLevel = UseLevel;
	}
	return Result;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxData
//	函数功能 : 组包发送数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月8日
//	返 回 值 : void
//	参数说明 : BYTE Control,
//				 BYTE Len
///////////////////////////////////////////////////////////////
void TxData(BYTE Control, BYTE Len)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 * p = (TSDLT645 *)GethApp();
TTx *pTx=GetTx();
BYTE *pBuf=pTx->pBuf;
BYTE byFramLen=0;
BYTE i;
	
	//发送长度
	if( Len > (MAX_RXDFM_SIZE-16) )
		return;
	//前导字符
	pBuf[byFramLen++]	= 0x0fe;
	pBuf[byFramLen++]	= 0x0fe;
	pBuf[byFramLen++]	= 0x0fe;
	pBuf[byFramLen++]	= 0x0fe;
	//表号
	pBuf[byFramLen++]	= 0x68;
	memcpy(&pBuf[byFramLen],pPara->FSubPara11.DeviceNo,6); //zhj 2014.6.11 通信以设备地址为准
	byFramLen	+= 6;
	pBuf[byFramLen++]	= 0x68;
	//控制码
   	pBuf[byFramLen++]	= Control | 0x80;
	//加入索引码
	if( (p->Control & 0x40) == 0x40 || (p->Control&0x1F) < 0x11 || (p->Control&0x1F) >= 0x13) //zhj 2014.6.19
	{
        pBuf[byFramLen++]= Len;	
	}
	else
	{
		pBuf[byFramLen++]= (BYTE)(Len+4);	
		pBuf[byFramLen++]= (BYTE)(p->ID0 + 0x33);
		pBuf[byFramLen++]= (BYTE)(p->ID1 + 0x33);
		pBuf[byFramLen++]= (BYTE)(p->ID2 + 0x33);
		pBuf[byFramLen++]= (BYTE)(p->ID3 + 0x33);
	}
//	Trace("ID3=%x byLen=%d byframe=%d",p->ID3,Len,byFramLen);
	//拷贝数据，加33
	for(i=0; i<Len; i++)
	{
		pBuf[byFramLen++] = (BYTE)(p->Buf[i] + 0x33);
	}
	//计算校验
	pBuf[byFramLen]	= CheckSum(&(pTx->pBuf[4]),byFramLen-4);
	byFramLen++;
	//包尾
	pBuf[byFramLen++]	= 0x16;
	pTx->dwRptr	= 0;
	//要发送的长度
	pTx->dwWptr			= byFramLen;
}

void ReadMetID(BYTE byNo,BYTE *pBuf)
{
TMeterPara *pPara=&MeterPara;

	switch(byNo)
	{
	case 0:	memcpy(pBuf,pPara->FSubPara11.MeterNo,6);	break;
	case 1:	memcpy(pBuf,pPara->FSubPara11.UserNo,6);	break;
	case 2:	memcpy(pBuf,pPara->FSubPara11.DeviceNo,6);	break;
	default:memset(pBuf,0,6);	return;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : meterNoIsOK
//	函数功能 : 接收电表地址是否正确
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月8日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL meterNoIsOK(BYTE *pBuf)
{
TMeterPara *pPara=&MeterPara;
BYTE i,k;
BYTE MetNo[6];

	for(i=0; i<6; i++)
	{
		if(pBuf[i] != 0x99 )
			break;
	}
	if(i>=6)
		return TRUE;
	for(i=0; i<6; i++)
	{
		if(pBuf[i] != 0x88)
			break;
	}
	if(i>=6)
		return TRUE;
	memcpy(MetNo,pPara->FSubPara11.DeviceNo,6); //zhj 2014.6.11 通信以设备地址为准
	for(i=0; i<6; i++)
	{
		k = (pBuf[i]&0x0f);
		if(( k != 0xa )&&(k != (MetNo[i]&0xf)))
			return FALSE;
		k = (pBuf[i]&0xf0);
		if((k != 0xa0)&&(k != (MetNo[i]&0xf0)))
			return FALSE;
	}
	return TRUE;
}
#endif
