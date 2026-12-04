///////////////////////////////////////////////////////////////
//	文 件 名 :SDlt645.c
//	文件功能 :从站645规约
//	作    者 : jjy
//	创建时间 : 2009年4月8日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "meter.h"
#if(MDB_METER == YES)
#include "SDlt645.h"
#define MAX_VERSION			12
WORD Version[MAX_VERSION];
extern BOOL bLocalWriteEnable;
extern WORD Read645Event( WORD Type,BYTE *pBuf,BYTE BufLen );

extern void ClearEvent(BYTE Type);
extern BYTE ReadEventOfB2Std(BYTE Type,BYTE * pBuf);

void TK_SDLT645(void)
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
	//判断表号
	//数据域减33
	for(i=0; i<pHead->Len; i++)
	{
		pData[i] -= 0x33;
	}
	//判断编程按键
	switch(p->Control)
	{
	case 0x0a://标准规约广播方式写设备地址,必须放在首行,因后有Reply = FALSE;
	case 0x04://write meter
	case 0x0c://标准规约改波特率
	case 0x0f://change passowrd
	case 0x10://clear maxdemand
	case 0x12://calibrate meter
	case 0x16://clear energy
	case 0x1f://dongfang change baudrate
	case 0x28://precisioncorrect
		if(!bLocalWriteEnable)
		{
			if( p->Control != 0xa )
			{//对此命令编程按键没有按下，回答错误
				p->Buf[0] = 0x80;
				p->byTxLen= 1;	
				TxData((BYTE)(p->Control|0x40), 0x01);
			}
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
	case 0x01://读操作	
		Result = ReadMeter(pData);			
		break;	
	case 0x04://写操作	
		Result = WriteMeter(pData);			
		break;		
	case 0x08://广播校时,电表不需应答	
		ReviseTime0X08(pData);		
		return;	
	//广播方式写设备地址,没按键的表不应答,按键表应答
	//	D4--D0 0--写表号 1--用户号 2--设备号 3--全写表号、用户号、设备号
	case 0x0a:	
		Result = WriteMeterNo( 0, pData ); 
		break;
    //改波特率
	case 0x0c:
		//Result = ; 
		break;
	//广播读地址
	case 0x0d:
		ReadMetID(0,p->Buf);
		p->byTxLen	= 6;
		Result = SDLT645_OK;
		break;
	case 0x0f:
		//标准要求密码修改不成功情况不应答
		Result = ChangePassword0X0F(pData);
		break;
	//清除最大需量
	case 0x10://
		ClearMaxDemand();
		Result = SDLT645_PRG_OK;
		//Type D7--D0 0--编程记录 1--清需量 2--广播校时 3--清电能
		//	D15--D8 编程时保存编程信息
		SaveEvent(1);
		break;
	case 0x11://读密码(为配合批量调试)
		if((pData[0] == 0x60)&&(pData[1] == 0x10))
		{//获取密码
			p->Buf[0]	= p->Buf[1]	= 0;
			memset(&p->Buf[2],0x11,6);

			TxData((BYTE)(p->Control | 0x80), 8);
			return;
		}
		Result = ReadPrecisionCorrect0x11(pData);
		break;
		//清除电能
	case 0x16:
		Result = ClearEnergy0X16(pData);
		if (SDLT645_PRG_OK == Result)
		{
			
		}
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

//标准要求密码修改出错不应答
DWORD ChangePassword0X0F(BYTE *RData)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE i,MaxLevel,OldLevel,Size;
WORD wOffset;

	OldLevel = p->PwdLevel;//在 JudgePassword 中RData[1]保存的原密码级别
	MaxLevel = 2;
	//现在JudgePassword()没有删除密码
	Size = ( p->Len / 2 );//密码长度(含密码级别) RData[2]中也是密码长度
	i = RData[Size];//新密码密级,后面用做密码数组下标
	if( Size == 8 )
	{//是广东大用户下行命令
		MaxLevel = 1;
		//广东大用户规约比标准规约多的字节
		i *= 2;//密码下标
		//if( (OldLevel != 0) )
		{
		//	return 1;//广东大用户:只有0级可改0级和1级，1级不能改自己
		}
	}
	//JudgePassword()没有删除密码,RData[Size]为新密码密级
	if( ( (OldLevel <= RData[Size]) )&&(RData[0] <= MaxLevel ) )
	{		
		//Password[]最高字节 写 密码最高字节
		RData[ Size*2 ] = RData[ Size*2 - 1 ];
		memcpy(&pPara->Password[i],&RData[Size+1],Size);
		wOffset			= (WORD)((DWORD)pPara->Password-(DWORD)&pPara->WeekStatus);
		WritePara2(wOffset,(BYTE *)pPara->Password,sizeof(DWORD)*4);
		//SaveLastPrgTimePrgCount(EVENT_PROTOCOL_CHG_PSW);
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

//	D4--D0 0--写表号 1--用户号 2--设备号 3--全写表号、用户号、设备号
DWORD WriteMeterNo(BYTE Type,BYTE *pBuf)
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

//ReadMeter()中所调用的函数,如成功返回数据长度,
//如失败,返回 0--表示无此功能,或0x8000+Err
DWORD ReadLastPrgTimeB2(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE *pBuf=p->Buf;

	if((p->ID0<=0x14 )||(p->ID0>=0x1f))
	{//读标准规约 B210 B211 B212 B213 B214 B21f B2F0 B2FF
		p->byTxLen = ReadEventOfB2Std(p->ID0, pBuf);
	}
	else
	{
		p->byTxLen = (BYTE)Read645Event((BYTE)(p->ID0-0x15+0xf0),pBuf, MAX_RECE_DATA);
	}
	if(p->byTxLen == 0)
	{
		return SDLT645_ERR_ID;
	}
	return SDLT645_OK;
}

#if(MT_MODULE == MT_DF6204)
DWORD ReadDuanXiangB3_97(void)
{
DWORD dwNo=0,dwData=0;
TSDLT645 * p = (TSDLT645 *)GethApp();
BYTE byLen=0,byNum=1,byI=0;
TTime T;
WORD wMPNo = GetJCMPNo();

	if((p->ID0>0x4F)||(p->ID0<0x10))
		return SDLT645_ERR_ID;
	if(wMPNo==0xffff)
		wMPNo = MP_STARTNO;

	p->byTxLen = 0;
	dwNo = p->ID0&0xf;
	if(dwNo==0xF)
	{
		dwNo  = 0;
		byNum = 4;
	}
	switch(p->ID0&0xf0)
	{
	case 0x10:
		for(byI=0;byI<byNum;byI++,dwNo++)
		{
			dwData=0;
			ReadMPDx(wMPNo,dwNo,1,&dwData);
			dwData = DWBin2Bcd(DWX86(dwData));
			p->Buf[byLen++] = LLBYTE(dwData);
			p->Buf[byLen++] = LHBYTE(dwData);
			p->byTxLen	   += 2;
		}
		break;
	case 0x20:
		dwNo += 4;
		for(byI=0;byI<byNum;byI++,dwNo++)
		{
			ReadMPDx(wMPNo,dwNo,1,&dwData);
			dwData = DWBin2Bcd(DWX86(dwData));
			p->Buf[byLen++] = LLBYTE(dwData);
			p->Buf[byLen++] = LHBYTE(dwData);
			p->Buf[byLen++] = HLBYTE(dwData);
			p->byTxLen += 3;
		}
		break;
	case 0x40:
		byI = 4;
	default:
		dwNo = dwNo + byI + 8;
		for(byI=0;byI<byNum;byI++,dwNo++)
		{
			ReadMPDx(wMPNo,dwNo,1,&dwData);
			Sec2Time(dwData,&T);
			p->Buf[byLen++] = Bin2Bcd(T.Min);
			p->Buf[byLen++] = Bin2Bcd(T.Hour);
			p->Buf[byLen++] = Bin2Bcd(T.Day);
			p->Buf[byLen++] = Bin2Bcd(T.Mon);
			p->byTxLen += 4;
		}
		break;
	}
	return SDLT645_OK;
}
#endif

#if(MT_MODULE == MT_DF6204)
DWORD ReadPlusWidth(void)
{
#define PULSE_WIDTH	60
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE *pBuf=p->Buf;
WORD wData;

	if( p->ID0 == 0x12 )
	{
		return SDLT645_ERR_ID;//ReadLen = 0;
	}
	else
	{
		wData	= WBin2Bcd(PULSE_WIDTH);
		pBuf[p->byTxLen++]	= (wData & 0x0ff);
		pBuf[p->byTxLen++]	= (wData >> 8);
	}
	return SDLT645_OK;
}
#endif

//读电能、最大需量、最大需量发生时间
DWORD ReadEnergyTimeDemand(void)
{
TMeterPara *pPara=&MeterPara;
DWORD i;
TSDLT645 * p = (TSDLT645 *)GethApp();
//读数据的函数指针
BOOL (*pFunc)(WORD, WORD, WORD, BYTE *);
BYTE *pBuf=p->Buf;
BYTE Type, Mon, Ratio, Temp,DataLength;
	
	DataLength = sizeof(DWORD);
	switch( (p->ID1 & 0xf0) )
	{
	case 0x90:	pFunc = DbReadEnergyBCD;	break;	//读电能
	case 0xa0:	pFunc = DbReadDemandBCD;	DataLength = 3;		break;	//读最大需量
	case 0xb0:	pFunc = DbReadTDemandBCD;	break;	//读最大需量发生时间
	default:	return SDLT645_ERR_ID;
	}
	//得到类型
	Temp = p->ID0 >> 4;
	switch(Temp)
	{
	case 1:	//正向、反向
	case 2:	Type = (p->ID1&0x01)*2 + (Temp-1);		break;
	case 3:	Type = 4;	break;
	case 4:	Type = 7;	break;
	case 5:	Type = 5;	break;
	case 6:	Type = 6;	break;
	default:return SDLT645_ERR_ID;
	}
//	Type ++;
	//得到月份
	Mon = (p->ID1&0x0c) >> 2;
	//得到费率
	Ratio = p->ID0 & 0x0f;
	//当前费率数
	Temp = pPara->FSubPara13.RatioNumber;
	//集合
	if( Ratio == 0x0f )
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

DWORD ReadTimeDateMeterNoC0(void)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
DWORD Result;
BYTE *pBuf=p->Buf;
BYTE byType=((p->ID0>>4)&0x0f);
WORD wNo=(p->ID0&0x0f);
TTime Time;

	if(wNo!=0xF)
		wNo = 1<<wNo;
	else
		wNo = 0xFFFF;
	if( byType == 1 )//C010~C01F
	{
		GetTime(&Time);
		if(wNo&BIT0)
		{
			pBuf[p->byTxLen++]	= Bin2Bcd(GetWeek(&Time));
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Day);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Mon);
			pBuf[p->byTxLen++]	= Bin2Bcd((BYTE)(Time.wYear%100));
		}
		if(wNo&BIT1)
		{
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Sec);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Min);
			pBuf[p->byTxLen++]	= Bin2Bcd(Time.Hour);
		}
	}
	//状态字
	else if( byType == 2 )//C02F
	{
		if(wNo&BIT0)
		{
			pBuf[p->byTxLen] = RamDBase.FlagByte.MeterStatus;
			pBuf[p->byTxLen]		&= 0x36; 
			pBuf[p->byTxLen]		|= 0x80;
			if(!IsACSupply())
				pBuf[p->byTxLen]|= 0x40;
			p->byTxLen	++;
		}
		if(wNo&BIT1)
			pBuf[p->byTxLen++] = RamDBase.FlagByte.ElectricNetStatus;
		if(wNo&BIT2)
			pBuf[p->byTxLen++] = pPara->WeekStatus;
	}
	//常数等
	else if( byType == 3 )//C03F
	{
		if(wNo&BIT0)
		{
			Result	= DWBin2Bcd(pPara->ActiveConstant);
			pBuf[p->byTxLen++]	= LLBYTE(Result);
			pBuf[p->byTxLen++]	= LHBYTE(Result);
			pBuf[p->byTxLen++]	= HLBYTE(Result);
		}
		if(wNo&BIT1)
		{
			Result	= DWBin2Bcd(pPara->ReactiveConstant);
			pBuf[p->byTxLen++]	= LLBYTE(Result);
			pBuf[p->byTxLen++]	= LHBYTE(Result);
			pBuf[p->byTxLen++]	= HLBYTE(Result);
		}
		if(wNo&BIT2)
		{
			memcpy(&(pBuf[p->byTxLen]), pPara->FSubPara11.MeterNo, 6);
			p->byTxLen	+= 6;
		}
		if(wNo&BIT3)
		{
			memcpy(&(pBuf[p->byTxLen]), pPara->FSubPara11.UserNo, 6);
			p->byTxLen	+= 6;
		}
		if(wNo&BIT4)
		{
			memcpy(&(pBuf[p->byTxLen]), pPara->FSubPara11.DeviceNo, 6);
			p->byTxLen	+= 6;
		}
	}
	else
	{
		return SDLT645_ERR_ID;
	}
	return SDLT645_OK;
}

DWORD WriteTimeDateMeterNoC0(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
BYTE byType=((p->ID0>>4)&0x0f);
WORD wOffset,wNo=(p->ID0&0x0f);
TTime Time;
int i;

	if(wNo!=0xF)
		wNo = 1<<wNo;
	else
		wNo = 0xFFFF;

	if( byType == 1 )//C010~C01F
	{
		GetTime(&Time);
		for( i=0; i<7; i++ )
			pData[i] = Bcd2Bin(pData[i]);
		i=0;
		Time.wMSec = 0;
		if(wNo&BIT0)
		{
			i++;//week
			Time.Day   = pData[i++];//1
			Time.Mon   = pData[i++];//2
			Time.wYear = (WORD)(2000 + pData[i++]);//3
		}
		if(wNo&BIT1)
		{
			Time.Sec   = pData[i++];
			Time.Min   = pData[i++];
			Time.Hour  = pData[i++];
		}
		SetTime(&Time);
	}
	//状态字
	else if( byType == 2 )//C02F
	{
		i=0;
		if(wNo&BIT0)
			i++;
		if(wNo&BIT1)
			i++;
		if(wNo&BIT2)
		{
			pPara->WeekStatus	= pData[i];
			WritePara2(0,&pPara->WeekStatus,1);
		}
	}
	//常数等
	else if( byType == 3 )//C03F
	{
		i=0;
		if(wNo&BIT0)
		{
			pPara->ActiveConstant = (WORD)DWBcd2Bin( MDW(0,pData[i+2],pData[i+1],pData[i]) );
			i += 3;
			wOffset		= (WORD)((DWORD)&pPara->ActiveConstant-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->ActiveConstant,2);
		}
		if(wNo&BIT1)
		{
			pPara->ReactiveConstant	= (WORD)DWBcd2Bin( MDW(0,pData[i+2],pData[i+1],pData[i]) );
			i += 3;
			wOffset		= (WORD)((DWORD)&pPara->ReactiveConstant-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->ReactiveConstant,2);
		}
		if(wNo&BIT2)
		{
			memcpy(pPara->FSubPara11.MeterNo, &(pData[i]), 6);
			i +=  6;
		}
		if(wNo&BIT3)
		{
			memcpy(pPara->FSubPara11.UserNo,&(pData[i]), 6);
			i +=  6;
		}
		if(wNo&BIT4)
		{
			memcpy(pPara->FSubPara11.DeviceNo, &(pData[i]), 6);
			i +=  6;
		}
		if(wNo&0x1C)//BIT234
		{
			wOffset		= (WORD)((DWORD)pPara->FSubPara11.MeterNo-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,pPara->FSubPara11.MeterNo,18);
		}
	}
	else
	{
		return SDLT645_ERR_ID;
	}
	return SDLT645_PRG_OK;
}

//Type 	D3--D0 0--总 1--A 2--B 3--C F--总ABC全读(U,I没有全)  向规约读瞬时量靠近
//     	D7--D4 0--电压 1--电流 2--有功功率 3--无功功率 4--功率因数 (ID:B61X--B65X)
static DWORD ReadRemote(DWORD Type,BYTE *pBuf)
{
DWORD dwTmp,dwDataLen=0;
WORD wTmp;
BYTE byI,byDataType=(BYTE)((Type>>4)&0x0f),byNo=(BYTE)(Type&0x0f);

	if(byNo!=0xF)
		byNo = 1<<byNo;
	if(byDataType == 0)
	{//电压
		for(byI=0;byI<3;byI++)
		{
			if(byNo & (1<<(byI+1)))
			{
				wTmp	= (WORD)(RamDBase.RemoteData.U[byI][0]/1000);
				wTmp	= WBin2Bcd(wTmp);
				pBuf[dwDataLen++]	= LOBYTE(wTmp);
				pBuf[dwDataLen++]	= HIBYTE(wTmp);
			}
		}
	}
	else if(byDataType == 1)
	{//电流
		for(byI=0;byI<3;byI++)
		{
			if(byNo & (1<<(byI+1)))
			{
				wTmp	= (WORD)(RamDBase.RemoteData.I[byI][0]/10);
				wTmp	= WBin2Bcd(wTmp);
				pBuf[dwDataLen++]	= LOBYTE(wTmp);
				pBuf[dwDataLen++]	= HIBYTE(wTmp);
			}
		}
	}
	else if(byDataType == 2)
	{//有功功率
		for(byI=0;byI<4;byI++)
		{
			if(byNo & (1<<byI))
			{
				dwTmp	= (DWORD)(RamDBase.RemoteData.P[byI][0]/100);
				dwTmp	= DWBin2Bcd(dwTmp);
				pBuf[dwDataLen++]	= LLBYTE(dwTmp);
				pBuf[dwDataLen++]	= LHBYTE(dwTmp);
				pBuf[dwDataLen++]	= HLBYTE(dwTmp);
			}
		}
		if(byNo & BIT4)
		{
			memset(&pBuf[dwDataLen],0,2);
			dwDataLen	+= 2;
		}
		if(byNo & BIT5)
		{
			memset(&pBuf[dwDataLen],0,2);
			dwDataLen	+= 2;
		}
	}
	else if(byDataType == 3)
	{//无功功率
		for(byI=0;byI<4;byI++)
		{
			if(byNo & (1<<byI))
			{
				wTmp	= (WORD)(RamDBase.RemoteData.Q[byI][0]/10000);
				wTmp	= WBin2Bcd(wTmp);
				pBuf[dwDataLen++]	= LOBYTE(wTmp);
				pBuf[dwDataLen++]	= HIBYTE(wTmp);
			}
		}
	}
	else if(byDataType == 4)
	{//功率因数
		for(byI=0;byI<4;byI++)
		{
			if(byNo & (1<<byI))
			{
				wTmp	= (WORD)(RamDBase.RemoteData.Cos[byI][0]);
				wTmp	= WBin2Bcd(wTmp);
				pBuf[dwDataLen++]	= LOBYTE(wTmp);
				pBuf[dwDataLen++]	= HIBYTE(wTmp);
			}
		}
	}
	return dwDataLen;
}

//读远动值
DWORD ReadRemoteDataB6(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE *pBuf=p->Buf;//规约数据域中标识码后数据开始缓冲
DWORD Type;

	//读远动量
	if((p->ID0 >= 0x11 )&&(p->ID0 <= 0x6f))
	{
		//如果是读标准规约B611--B65F
		if( p->ID0 <= 0x5f)
		{
			//0x1f:// A B C U  	0x2f:// A B C I	0x3f:// 总 A B C P
			//0x4f:// 总 A B C Q	0x5f:// 总 A B C Cos
			//所有其余的U:B611--13,I:21--23 P:30--33 Q:40--43 Cos:50--53
			//如不在标准规约内如B614则ReadRemote()返回数据长度0
			Type		= p->ID0-0x10;
			p->byTxLen	= (BYTE)ReadRemote( Type,pBuf);
		}
	}
	if(p->byTxLen)
		return SDLT645_OK;
	return SDLT645_ERR_ID;
}

DWORD ReadDemandCycleC1(void)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
BYTE *pBuf=p->Buf;
DWORD dwData;

	switch(p->ID0)
	{
	default	:	return SDLT645_ERR_ID;
	case 0x1F:
	case 0x11:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.DemandPeriod);	if(p->ID0!=0x1F)break;
	case 0x12:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.DemandControl);	if(p->ID0!=0x1F)break;
	case 0x13:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.LcdSwitchTime);	if(p->ID0!=0x1F)break;
	case 0x14:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.LcdStopTime);	if(p->ID0!=0x1F)break;
	case 0x15:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.EnergyFloat);	if(p->ID0!=0x1F)break;
	case 0x16:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.DemandFloat);	if(p->ID0!=0x1F)break;
	case 0x17:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.MeterSwitchHour);
	        	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.MeterSwitchDay);	if(p->ID0!=0x1F)break;
	case 0x18:	pBuf[p->byTxLen++] = Bin2Bcd(pPara->FSubPara12.TypicalLoadDay);	if(p->ID0!=0x1F)break;
	case 0x19:	dwData	= DWBin2Bcd(pPara->Active);
				pBuf[p->byTxLen++] = LLBYTE(dwData);
				pBuf[p->byTxLen++] = LHBYTE(dwData);
				pBuf[p->byTxLen++] = HLBYTE(dwData);
				pBuf[p->byTxLen++] = HHBYTE(dwData);				
				if(p->ID0!=0x1F)
					break;
	case 0x1A:	dwData	= DWBin2Bcd(pPara->RActive);
				pBuf[p->byTxLen++] = LLBYTE(dwData);
				pBuf[p->byTxLen++] = LHBYTE(dwData);
				pBuf[p->byTxLen++] = HLBYTE(dwData);
				pBuf[p->byTxLen++] = HHBYTE(dwData);				
				if(p->ID0!=0x1F)
					break;
		break;//case 0x1F:
	}
	
	return SDLT645_OK;
}

DWORD WriteDemandCycleC1(BYTE * pData)
{
TSDLT645 *p=(TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
DWORD dwTmp;
WORD wOffset;
BYTE byI=0;
WORD wMPNo;

	switch(p->ID0)
	{
	default	:	return SDLT645_ERR_ID;
	case 0x1F:
	case 0x11:	pPara->FSubPara12.DemandPeriod		= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x12:	pPara->FSubPara12.DemandControl		= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x13:	pPara->FSubPara12.LcdSwitchTime		= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x14:	pPara->FSubPara12.LcdStopTime		= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x15:	pPara->FSubPara12.EnergyFloat		= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x16:	pPara->FSubPara12.DemandFloat		= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x17:	pPara->FSubPara12.MeterSwitchHour	= Bcd2Bin(pData[byI]);
	        	pPara->FSubPara12.MeterSwitchDay	= Bcd2Bin(pData[byI+1]);
				
				dwTmp = MDW(0,0,Bcd2Bin(pData[byI+1]),Bcd2Bin(pData[byI]));
				byI += 2;
				wMPNo	= GetJCMPNo();
				if(wMPNo != 0xFFFF)
					mpWriteMetCfg(wMPNo,0,dwTmp);
				if(p->ID0!=0x1F)
					break;
	case 0x18:	pPara->FSubPara12.TypicalLoadDay	= Bcd2Bin(pData[byI++]);	if(p->ID0!=0x1F)break;
	case 0x19:					if(p->ID0!=0x1F)break;
	case 0x1A:					if(p->ID0!=0x1F)break;
		break;
	}
	wOffset		= (WORD)((DWORD)&pPara->FSubPara12-(DWORD)&pPara->WeekStatus);
	WritePara2(wOffset,&pPara->FSubPara12,sizeof(TFSubPara12));

	return SDLT645_PRG_OK;
}

DWORD WriteReadAllTimeSegmentParaC3(DWORD Type, BYTE * pData)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE *pBuf=p->Buf;
BYTE byI,byJ,byNum,pOld[4]={99,99,99,99};
WORD wOffset;

	if((p->ID0 & 0x0f) != 0x0f)
	{
		return SDLT645_ERR_ID;
	}
	//年时区数等
	if( p->ID0 == 0x1f )
	{
		if( Type == 0 )
		{
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.TimeZoneNum);
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.TimePeriodTableNum);
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.TimePeriodNum);
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.RatioNumber);
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->FSubPara13.HolidayNum);
		}
		else
		{
			pPara->FSubPara13.TimeZoneNum			= Bcd2Bin(pData[0]);
			pPara->FSubPara13.TimePeriodTableNum	= Bcd2Bin(pData[1]);
			pPara->FSubPara13.TimePeriodNum			= Bcd2Bin(pData[2]);
			pPara->FSubPara13.RatioNumber			= Bcd2Bin(pData[3]);
			pPara->FSubPara13.HolidayNum			= Bcd2Bin(pData[4]);
			wOffset		= (WORD)((DWORD)&pPara->FSubPara13-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->FSubPara13,sizeof(TFSubPara13));
		}
	}
	//时区表
	else if( p->ID0 == 0x2f )
	{
		if(Type == 0)
		{//读
			for(byI=0;byI<MAX_TIME_AREA;byI++)
			{
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeArea[byI][0]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeArea[byI][1]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeArea[byI][2]);
			}
		}
		else
		{//写
			for(byI=0;byI<MAX_TIME_AREA;byI++)
			{
				pPara->TimeTable.TimeArea[byI][0]	= Bcd2Bin(pData[byI*3]);
				pPara->TimeTable.TimeArea[byI][1]	= Bcd2Bin(pData[byI*3+1]);
				pPara->TimeTable.TimeArea[byI][2]	= Bcd2Bin(pData[byI*3+2]);
			}
			wOffset		= (WORD)((DWORD)&pPara->TimeTable-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->TimeTable,sizeof(TTimeTable));
		}
	}
	//时段表
	else if( p->ID0 != 0xff )
	{
		byJ		= (BYTE)((p->ID0-0x3f)>>4);
		if(Type == 0)
		{//读
			for(byI=0;byI<MAX_TIME_SEG;byI++)
			{
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][0]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][1]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][2]);
//				if((pBuf[p->byTxLen-3]+pBuf[p->byTxLen-2]+pBuf[p->byTxLen-1])==0)
//				{
//					p->byTxLen -= 3;
//					break;
//				}
			}
		}
		else
		{
			byNum = (p->Len-6)/3;
			if(byNum)
				memset(&pPara->TimeTable.TimeSeg[byJ].TimeSeg,0,sizeof(TTimeSeg));
			for(byI=0;((byI<byNum)&&(byI<MAX_TIME_SEG));byI++)
			{
				pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][0]	= Bcd2Bin(pData[byI*3]);
				pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][1]	= Bcd2Bin(pData[byI*3+1]);
				pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI][2]	= Bcd2Bin(pData[byI*3+2]);
//				if(memcmp(pOld,pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI],3)==0)
//				{
//					memset(pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI],0,3);
//					break;
//				}
				memcpy(pOld,pPara->TimeTable.TimeSeg[byJ].TimeSeg[byI],3);
			}
			wOffset		= (WORD)((DWORD)&pPara->TimeTable-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->TimeTable,sizeof(TTimeTable));
		}
	}
	else
	{
		return SDLT645_ERR_ID;
	}
	if(Type == 0)
	{
		return SDLT645_OK;
	}
	else
	{
		return SDLT645_PRG_OK;
	}
}

DWORD WriteReadHolidayDateTimeSegmentTableNoC4(DWORD Type, BYTE * pData)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 *p=(TSDLT645 *)GethApp();
BYTE *pBuf=p->Buf;
WORD wOffset;
BYTE byI;

	if( p->ID0 == 0x1f )
	{
		if(Type == 0)
		{//读
			for(byI=0;byI<MAX_HOLIDAY;byI++)
			{
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.Holiday[byI][0]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.Holiday[byI][1]);
				pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.Holiday[byI][2]);
			}
			pBuf[p->byTxLen++]	= Bin2Bcd(pPara->TimeTable.WeekSeg);
		}
		else
		{//写
			for(byI=0;byI<MAX_HOLIDAY;byI++)
			{
				pPara->TimeTable.Holiday[byI][0]	= Bcd2Bin(pData[byI*3]);
				pPara->TimeTable.Holiday[byI][1]	= Bcd2Bin(pData[byI*3+1]);
				pPara->TimeTable.Holiday[byI][2]	= Bcd2Bin(pData[byI*3+2]);
			}
			pPara->TimeTable.WeekSeg	= Bcd2Bin(pData[byI*3]);			
			wOffset		= (WORD)((DWORD)&pPara->TimeTable-(DWORD)&pPara->WeekStatus);
			WritePara2(wOffset,&pPara->TimeTable,sizeof(TTimeTable));
		}
	}
	else
	{
		return SDLT645_ERR_ID;
	}
	if( Type == 0 )
	{
		return SDLT645_OK;
	}
	else
	{
		return SDLT645_PRG_OK;
	}
}

BOOL autoDayWrite(WORD wAutoDay)
{
TMeterPara *pPara=&MeterPara;
BYTE Buf[12];
BYTE byNum=0,byTmp;

	Buf[byNum++]	= pPara->FSubPara12.DemandPeriod;
	Buf[byNum++]	= pPara->FSubPara12.DemandControl;
	Buf[byNum++]	= pPara->FSubPara12.LcdSwitchTime;
	Buf[byNum++]	= pPara->FSubPara12.LcdStopTime;
	Buf[byNum++]	= pPara->FSubPara12.EnergyFloat;
	Buf[byNum++]	= pPara->FSubPara12.DemandFloat;

	//其它参数
	//自动抄表日期，时，BCD，当前月与上月的界线
	byTmp	= LOBYTE(wAutoDay);
	byTmp	= Bin2Bcd(byTmp);
	Buf[byNum++]	= byTmp;
	//日
	byTmp	= HIBYTE(wAutoDay);
	byTmp	= Bin2Bcd(byTmp);
	Buf[byNum++]	= byTmp;
	//负荷代表日，BCD码，需要保存当前负荷
	Buf[byNum++]	= pPara->FSubPara12.TypicalLoadDay;
//.	WritePara(0, (DWORD)&(FPara1->FSubPara12), sizeof(TFSubPara12), Buf);
	return TRUE;
}

DWORD ReadPrecisionCorrect0x11(BYTE * pData)
{
TMeterPara *pPara=&MeterPara;
TSDLT645 * p=(TSDLT645 *)GethApp();
	
	p->ID0 = pData[0];
	p->ID1 = pData[1];
	if((pData[0]== 0xb8)&&(pData[1]== 0xf7))	
	{//读精度修正值
	
		p->Buf[0]	= pPara->ModifyActive;
		p->Buf[1]	= pPara->ModifyRActive;
		p->byTxLen	= 2;
		return SDLT645_OK;
	}
	return SDLT645_ERR_ID;
}

DWORD ClearEnergy0X16(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
	
	if( (p->Len==6) && (pData[0]==0x12) && (pData[1]==0x34) )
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
	//判断是否为电能、最大需量、最大需量发生时间
	switch(p->ID1)
	{
	case 0x0c0:	Result = WriteTimeDateMeterNoC0(&(pData[6]));		break;
	case 0x0c1:	Result = WriteDemandCycleC1(&(pData[6]));	break;
	case 0x0c3:	Result = WriteReadAllTimeSegmentParaC3(1, &(pData[6]));	break;
	case 0x0c4:	Result = WriteReadHolidayDateTimeSegmentTableNoC4(1, &(pData[6]));	break;
	case 0x0c8:	Result = DealC8(1, &(pData[6]));					break;
	case 0xe3:	Result = WriteExtE3( &(pData[6]) );					break;
	case 0xb7:
		if(p->ID0==0xFF)
		{
			ClearEvent(0xf);
			return SDLT645_PRG_OK;
		}
		else
			return SDLT645_ERR_ID;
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

DWORD WriteExtE3( BYTE * pData )
{
TMeterPara *pPara=&MeterPara;	
TSDLT645 * p = (TSDLT645 *)GethApp();
BYTE byTmp=0,byI,byTmp2;
WORD wOffset=2;

	switch(p->ID0)
	{
	case 0x8C://写无功方式
		for(byI=0;byI<4;byI++)
		{
			byTmp2	= (0x03<<(3-byI)*2);
			byTmp2	= (pData[0]	& byTmp2)>>(3-byI)*2;
			if(byTmp2 == 1)
				byTmp	|= 1<<byI;
			else if(byTmp2 == 3)
				byTmp	|= (0x11<<byI);
		}
		pPara->QControl[0]	= byTmp;
		byTmp		= 0;
		for(byI=0;byI<4;byI++)
		{
			byTmp2	= (0x03<<(3-byI)*2);
			byTmp2	= (pData[1]	& byTmp2)>>(3-byI)*2;
			if(byTmp2 == 1)
				byTmp	|= 1<<byI;
			else if(byTmp2 == 3)
				byTmp	|= (0x11<<byI);
		}
		pPara->QControl[1]	= byTmp;
		wOffset		= (WORD)((DWORD)pPara->QControl-(DWORD)&pPara->WeekStatus);
		WritePara2(wOffset,pPara->QControl,2);
		break;
	case 0x66:
		UseDefaultMeterPara();
		WritePara2(0,&pPara->WeekStatus,sizeof(TMeterPara)-4);
		break;
	default:
		return SDLT645_ERR_ID;
	}
	return SDLT645_PRG_OK;
}

//得到当前版本号
BYTE GetSysVersion(BYTE * pBuf)
{
	memcpy((void*)pBuf, (void*)&(Version[0]), ( MAX_VERSION*sizeof(WORD) ));

	return ( MAX_VERSION*sizeof(WORD) );
}

DWORD DealPhaseEnergy(TSDLT645 * p)
{
WORD Type, Mon, Phase;
	
	//取月
	if( p->ID0 >= 0xa0 )
	{
		Mon = 2;
		Type = p->ID0 - 0xa0;
	}
	else if( p->ID0 >= 0x90 )
	{
		Mon = 1;
		Type = p->ID0 - 0x90;
	}
	else
	{
		Mon = 0;
		Type = p->ID0 - 0x80;
	}
	//取相
	Phase = (Type % 3) + 1;
	Phase <<= 8;
	//取类型
	Type = (Type / 3) + 1;
	//读出数据，仅仅处理总电能
	if( DbReadEnergyBCD( (WORD)(Type+Phase), 0, Mon, p->Buf) != TRUE )
	{
		return SDLT645_ERR_ID;
	}
	p->byTxLen	= 4;
	return SDLT645_OK;
}

DWORD ReadExtE6(void)
{
TSDLT645 * p=(TSDLT645 *)GethApp();
	
	if( (p->ID0>=0x80) && (p->ID0<=0xab) )
	{//处理分相电能
		return DealPhaseEnergy(p);
	}
	return SDLT645_ERR_ID;
}

DWORD ReadExtE3(void)
{
TMeterPara *pPara=&MeterPara;
BYTE *pBuf=(BYTE *)GetRxFm();
TSDLT645 *p=(TSDLT645 *)GethApp();
DWORD dwAddr,dwTmp;
BYTE DataLen=0,byTmp=0;

	switch(p->ID0)
	{
	case 0x8c://读无功方式
		DataLen = 2;
		if(pPara->QControl[0] & BIT0)
		{//1相限
			if(pPara->QControl[0] & 0x10)
				byTmp	|= 0xC0;
			else
				byTmp	|= 0x40;
		}
		if(pPara->QControl[0] & BIT1)
		{
			if(pPara->QControl[0] & 0x20)
				byTmp	|= 0x30;
			else
				byTmp	|= 0x10;
		}
		if(pPara->QControl[0] & BIT2)
		{
			if(pPara->QControl[0] & 0x40)
				byTmp	|= 0x0C;
			else
				byTmp	|= 0x04;
		}
		if(pPara->QControl[0] & BIT3)
		{
			if(pPara->QControl[0] & 0x40)
				byTmp	|= 0x03;
			else
				byTmp	|= 0x01;
		}
		p->Buf[0] = byTmp;//正向无功
		byTmp	= 0;
		if(pPara->QControl[1] & BIT0)
		{//1相限
			if(pPara->QControl[1] & 0x10)
				byTmp	|= 0xC0;
			else
				byTmp	|= 0x40;
		}
		if(pPara->QControl[1] & BIT1)
		{
			if(pPara->QControl[1] & 0x20)
				byTmp	|= 0x30;
			else
				byTmp	|= 0x10;
		}
		if(pPara->QControl[1] & BIT2)
		{
			if(pPara->QControl[1] & 0x40)
				byTmp	|= 0x0C;
			else
				byTmp	|= 0x04;
		}
		if(pPara->QControl[1] & BIT3)
		{
			if(pPara->QControl[1] & 0x40)
				byTmp	|= 0x03;
			else
				byTmp	|= 0x01;
		}
		p->Buf[1] = byTmp;//反向无功
		break;
	case 0x0a: //读精度
		dwAddr	= MDW(pBuf[16],pBuf[15],pBuf[14],pBuf[13]);
		
		p->Buf[0]	= pBuf[12];
		p->Buf[1]	= pBuf[13];
		p->Buf[2]	= pBuf[14];
		p->Buf[3]	= pBuf[15];
		p->Buf[4]	= pBuf[16];
		DataLen	= 5;
		if(dwAddr == 0x40c)
		{//无功
			dwTmp	= RamDBase.RemoteData.Q[0][0]/10;
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
			
			dwTmp	= RamDBase.RemoteData.Q[1][0]/10;
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
			
			dwTmp	= RamDBase.RemoteData.Q[2][0]/10;
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
			
			dwTmp	= RamDBase.RemoteData.Q[3][0]/10;
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
		}	
		else
		{//有功
			
			dwTmp	= RamDBase.RemoteData.P[0][0];
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
			
			dwTmp	= RamDBase.RemoteData.P[1][0];
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
			
			dwTmp	= RamDBase.RemoteData.P[2][0];
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
			
			dwTmp	= RamDBase.RemoteData.P[3][0];
			p->Buf[DataLen++]	= LLBYTE(dwTmp);
			p->Buf[DataLen++]	= LHBYTE(dwTmp);
			p->Buf[DataLen++]	= HLBYTE(dwTmp);
			p->Buf[DataLen++]	= HHBYTE(dwTmp);
		}
		break;
	default:
		return SDLT645_ERR_ID;
	}
	p->byTxLen	= DataLen;
	return SDLT645_OK;
}

DWORD ReadExtE0(void)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
	
	if( p->ID0 == 0x0b )
	{
		p->byTxLen = (BYTE)GetSysVersion(p->Buf);
	}
	else
	{
		return SDLT645_ERR_ID;
	}
	return SDLT645_OK;
}

#if(MUSER==MAR_HU_BEI)//分相电能读取
DWORD ReadExtE4(void)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
BYTE byI = 1;

	switch(p->ID0)
	{
	case 0x00:	DbReadEnergyBCD(0x000, 0, 0,p->Buf);break;
	case 0x01:	DbReadEnergyBCD(0x100, 0, 0,p->Buf);break;
	case 0x02:	DbReadEnergyBCD(0x200, 0, 0,p->Buf);break;
	case 0x03:	DbReadEnergyBCD(0x300, 0, 0,p->Buf);break;
	case 0x0f:
		for(byI=0;byI<=3;byI++)
		{
			DbReadEnergyBCD( ((byI<<8)+1), 0, 0, (BYTE *)&p->Buf[4*byI]);
		}
		break;
	case 0x10:	DbReadEnergyBCD(0x002, 0, 0,p->Buf);break;//正无
	case 0x20:	DbReadEnergyBCD(0x000, 0, 1,p->Buf);break;//上月正有
	case 0x30:	DbReadEnergyBCD(0x002, 0, 1,p->Buf);break;//上月正无
	default:return SDLT645_ERR_ID;		
	}
	
	p->byTxLen	= 4*byI;	
	return SDLT645_OK;
}

DWORD ReadExtD3(void)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
BYTE byI;

	//----------------------------------
	//处理分相电能
	if(p->ID0!=0x10)
		return SDLT645_ERR_ID;

	ReadRemote(0x802F,p->Buf);
	ReadRemote(0x803F,&p->Buf[12]);
	ReadRemote(0x8001,&p->Buf[20]);
	ReadRemote(0x8002,&p->Buf[22]);
	ReadRemote(0x8003,&p->Buf[24]);
	ReadRemote(0x11,&p->Buf[26]);
	ReadRemote(0x12,&p->Buf[28]);
	ReadRemote(0x13,&p->Buf[30]);
	ReadRemote(0x4f,&p->Buf[32]);

	memset(&p->Buf[40],0,4);
	byI = RamDBase.FlagByte.MeterStatus;
	if(byI&BIT5)
		p->Buf[40] = 1;
	byI = RamDBase.FlagByte.ExtMeterStatus;
	if(byI&BIT2)
		p->Buf[41] = 1;
	if(byI&BIT3)
		p->Buf[42] = 1;
	if(byI&BIT4)
		p->Buf[43] = 1;

	p->byTxLen	= 44;	
	
	return SDLT645_OK;
}
#endif

void PQControl(BYTE *pbyPRMode)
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
	
	p->ID0	= pData[0];
	p->ID1	= pData[1];
	switch(p->ID1)
	{
	case 0x0b2:	return ReadLastPrgTimeB2();	
	case 0x0b6:	return ReadRemoteDataB6();	
	case 0x0c0:	return ReadTimeDateMeterNoC0();	
	case 0x0c1:	return ReadDemandCycleC1();	
#if(MT_MODULE == MT_DF6204)
	case 0x0c2:	return ReadPlusWidth();		
	case 0x0b3:	return ReadDuanXiangB3_97();	
#endif
	case 0x0c3:	return WriteReadAllTimeSegmentParaC3(0, NULL);
	case 0x0c4:	return WriteReadHolidayDateTimeSegmentTableNoC4(0, NULL);	
	case 0xc8:	return DealC8(0, NULL);		
	case 0xe0:	return ReadExtE0();			
	case 0xe3:	return ReadExtE3();			
	//分相电能读取
	case 0xe6:	return ReadExtE6();
#if(MUSER==MAR_HU_BEI)
//0x9A:冻结数据
	case 0xd3:	return ReadExtD3();
	case 0xe4:	return ReadExtE4();//分相电能读取
#endif
	//默认为读电能、需量、需量时间,但函数中按标识码进行判断
	default:	return ReadEnergyTimeDemand();
	}
	return SDLT645_ERR_ID;
}

//判断密码,选按广东大用户判断,再按标准方式判断
BYTE JudgePassword(BYTE * pData)
{
TSDLT645 * p = (TSDLT645 *)GethApp();
TMeterPara *pPara=&MeterPara;
BYTE *pByte;
BYTE Result,Size,PasswordPosition,i;
BYTE UseLevel;
BYTE PermitPasswordLevel;

	Result			= TRUE;//先默认为密码对
	//只有清需量,改密码是这个位置: 10, 别的情况后面会赋值
	PasswordPosition= 0;
	//暂存密码级别,如为0xff则后面不判密码
	PermitPasswordLevel = 0xff;
	if( p->Control == 0x0f )
	{//改密码
		//改密码所用密码的密级,改密码命令中密码位置在10
		PermitPasswordLevel = pData[0];
	}
	else if(p->Control == 0x10)
	{
		//清需量要1级密码,清需量命令中密码位置在10
		PermitPasswordLevel = 1;
	}
	else if( ( p->Control == 0x12 )||( p->Control == 0x16 )||( p->Control == 0x28 ) )
	{//校表,清电能,精度修正,
		PermitPasswordLevel = 0;
	}
	else if( p->Control == 4 )
	{//广播冻结电能以外的写操作,清需量 这些操作要1级密码
		if( pData[1] == 0xc0 )
		{//这些操作要2级密码
			PermitPasswordLevel	= 2;
		}
		else
		{
			PermitPasswordLevel	= 1;
		}
	}
	//不用判断密码，冻结电能在JudgePassword()调用后处理 68 04 1f c6
	if(PermitPasswordLevel == 0xff)
	{
		return TRUE;
	}
	//得到广东大用户方式最小数据域数据长度(放在Size里)
	if( p->Control == 0x0f )//ProBuf[8]--ControlByte 修改密码的情况
	{//修改密码时，数据长度广东大用户为1+4+3+1+4+3 共16个字节，
		Size	= 16;
	}
	else if( p->Control == 0x10 )
	{//改密码、清需量广东大用户方式ProBuf[9] = 8
		Size	= 8;
	}
	else//其它命令广东大用户方式 ProBuf[9]至少10--ID:2 Password:8
	{
		Size	= 10;
		PasswordPosition = 2;//密码位置
	}
	UseLevel = pData[PasswordPosition];
	if( UseLevel > PermitPasswordLevel )
	{
		Result = FALSE;
	}
	else// if(Dlti<=PermitPasswordLevel)
	{
		Size = 3;
		pByte = (BYTE *)&(pPara->Password[UseLevel]);
		//用户名和密码一起判断 Size -- 标准:3,广东大用户:7
		for( i=0; i<Size; i++ )
		{
			if( pData[PasswordPosition+1+i] != pByte[i] )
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
	memcpy(&pBuf[byFramLen],pPara->FSubPara11.MeterNo,6);
	byFramLen	+= 6;
	pBuf[byFramLen++]	= 0x68;
	//控制码
   	pBuf[byFramLen++]	= Control | 0x80;
	//加入索引码
	if( (p->ID0!=0) || (p->ID1!=0) )
	{
		pBuf[byFramLen++]= (BYTE)(Len+2);	
		pBuf[byFramLen++]= (BYTE)(p->ID0 + 0x33);
		pBuf[byFramLen++]= (BYTE)(p->ID1 + 0x33);
	}
	else
	{
		pBuf[byFramLen++]= Len;	
	}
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
	memcpy(MetNo,pPara->FSubPara11.MeterNo,6);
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
