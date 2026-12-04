///////////////////////////////////////////////////////////////
//	文 件 名 : DTasks.c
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
extern int OpenComm(BYTE byPortNo,DWORD wBaud);
extern int	CommRead (int nfd,char *pBuf ,int nLen);
extern int  CommWrite (int nfd,char *pBuf ,int nLen);
extern void CommClose(int nfd);
extern TWorkShopDebugS sgWSD ;
extern void YXInit(void);
extern void sysYXReadDaemon(void);
extern BYTE ReadKeyVal(void);
extern void SetTestLedStatus(BYTE	byS);
extern void D_module232Init(int nfd,DWORD dwBaute);
char result_line[0x1000] = {0};
BOOL bPFreshed = FALSE;
BYTE OldST = 0xff;
extern TTLEDebug sTle;
DWORD dwBT;
void _TK_Key(void)
{
	for(;;)
	{
		if(sgWSD.bRDKeyStart)
			sgWSD.keySta = ReadKeyVal();
		if(OldST != sgWSD.keySta)
		{
			OldST = sgWSD.keySta;
			bPFreshed = TRUE;
		}
		MySleep(100);
	}
}
void _TK_Net(void)
{	
char commond[50]="ping 172.20.56.1 -c 2";
FILE *fileReault=NULL;
BOOL repeat = FALSE;
DWORD dwCount = 0;	
#if(!MOS_MSVC)

		sgWSD.DRc[1].eProc = _ING_T;
		fileReault = popen(commond,"r");
		if( fileReault ==NULL )
		{
			return;
		}
		for(;;)
		{
			if(NULL!=fgets(result_line, 0x1000,fileReault))
			{
				if(SearchStr((BYTE*)result_line,strlen(result_line),"avg"))
				{
					sgWSD.DRc[1].eProc = _FINISH_T;
					pclose(fileReault);
					return;
				}
			}
			else
			{
				pclose(fileReault);
				fileReault = popen(commond,"r");
				if( fileReault ==NULL )
				{
					return;
				}
			}
			MySleep(100);
		}
		pclose(fileReault);
#endif
}
#if(MT_MODULE != MT_DF6203_JZQ)
BOOL OpenAllYK_Test(BOOL bFYFlag)
{
	
	//使能输出有效
	gpioSet(YK_CHK_1,ON);
	gpioSet(YK_CHK_2,OFF);
	//遥控预制为低电平
	gpioSet(YK_ALARM,OFF);
	gpioSet(YK_EXE_1,OFF);
	gpioSet(YK_EXE_2,OFF);
	gpioSet(YK_EXE_3,OFF);
	gpioSet(YK_EXE_4,OFF);
	//产生一个上升沿锁存输出
	gpioSet(YK_EXE,OFF);
	MySleep(10);
	gpioSet(YK_EXE,ON);
	return TRUE;
}
#define	SUCCESS			0x00
#define FAILURE			0x01
static BOOL CloseYK_Test(WORD wYkNo)
{
	BYTE Type[]={YK_EXE_1,YK_EXE_2,YK_EXE_3,YK_EXE_4,YK_ALARM};
	
	if(wYkNo >= 5)
		return FALSE;
	//打开输出  
	gpioSet(Type[wYkNo],ON);
	return TRUE;
}
static DWORD PrepYK_Test(WORD wYkNo)
{
	
	if(!CloseYK_Test(wYkNo))
		return	FAILURE;
    return SUCCESS;			
}
BOOL CloseExec_Test(WORD wYkNo)
{
	gpioSet(YK_CHK_1,ON);
	gpioSet(YK_CHK_2,OFF);
	//产生一个上升沿锁存输出
	gpioSet(YK_EXE,OFF);
	MySleep(10);
	gpioSet(YK_EXE,ON);
	if(wYkNo == 0)
		return TRUE;
	return TRUE;
}

DWORD DExecYK_Test(WORD wYkNo)
{
	MySleep(500);
	PrepYK_Test(wYkNo);
    if(!CloseExec_Test(wYkNo))
	{
		return FAILURE;
	}
	return  SUCCESS;		
}
static void YKWork(void)
{
	OpenAllYK_Test(0);
	DExecYK_Test(0);
	SetTestLedStatus(BIT0);
	DExecYK_Test(1);
	SetTestLedStatus(BIT1);
	DExecYK_Test(2);
	SetTestLedStatus(BIT2);
	DExecYK_Test(3);
	SetTestLedStatus(BIT3);
	DExecYK_Test(4);
	SetTestLedStatus(BIT4);
	SetTestLedStatus(BIT5);
	SetTestLedStatus(BIT6);
	SetTestLedStatus(BIT7);
	
}
#endif
const BYTE YXMaskPb[]={BIT2,BIT6,BIT1,BIT4,BIT5,BIT7};
const BYTE YXMaskFk[]={BIT0,BIT1,BIT2,BIT3,(1<<(YX_DOOR-1))};
void _TK_YKYX(void)
{
static WORD	old_byStatus = 0;
BYTE	byStatus = 0;
BYTE	byCmpRes	= 0,byRes = 0;
BYTE	byI;	
	for(;;)
	{
		byStatus = 0;
		switch(sgWSD.terType)
		{
#if(MT_MODULE != MT_DF6203_JZQ)
		case _FK_T:
			{
				sysYXReadDaemon();
				if(!(Var.bySysInit&BIT2))
				{
					MySleep(100);
					continue;
				}
				byStatus = sysYXReadFromModule();
			}
			break;
		case _PB_T:
			{
				byStatus = ioReadb(0x2);
			}
			break;
#endif
		default:
			{
				return;
			}
			break;
		}
		if(!(old_byStatus &BIT8))
		{

			old_byStatus |= byStatus;
			old_byStatus |= BIT8;

		}
		else
		{
#if(MT_MODULE != MT_DF6203_JZQ)
			if(sgWSD.terType == _FK_T)	
				YKWork();
#endif
			byCmpRes = (BYTE)((BYTE)(old_byStatus&0xff) ^ byStatus);
			for(byI = 0; byI < 6; byI++)
			{
				if((byCmpRes & YXMaskPb[byI])
					&&(sgWSD.terType==_PB_T))
				{
					byRes |= (1<<byI);
				}
				if((byCmpRes & YXMaskFk[byI])
					&&(sgWSD.terType==_FK_T))
				{
					if(byI >= 5)
					break;	
					byRes |= (1<<byI);
				}
			}
			if (((0x1f == byRes)
				&&(sgWSD.terType==_FK_T))
				||((0x3f == byRes)
				&&(sgWSD.terType==_PB_T)))
			{
				sgWSD.DRc[INDYKYX].eProc = _FINISH_T;
				return;
			}
			else
			{
				sgWSD.DRc[INDYKYX].dwRc = byRes;
				sgWSD.DRc[INDYKYX].eProc = _FAIL_T;
			}
		}
		MySleep(200);
	}
}
extern void GPRSON (void);
#define ZB_RESET					PC(20)				//遥控模块复位(低电平有效)
void PlcReset(void)
{
	gpioSet(ZB_RESET,OFF);
	MySleep(1000);
	gpioSet(ZB_RESET,ON);
}
#define MAX_485SERAIL_BUFFER					128
void _TK_485(void)
{
#define THE485DEBUGSTR				"ABCDEFGHIJKLMNOPQRST"
#define THEINFDEBUGSTR0				"1234456"
#define THEINFDEBUGSTR1				"abcdefh"
#define GPRS_SEND					"AT\r\n"
#define GPRS_RECIVE					"AT"
	
#define WIFI_SEND					"+++"
#define WIFI_NAME					"TEST_WIFI"
#define WIFI_PWD					"12345678"
#define MODULE_NUM					2//上行模块的种数：GPRS/CDMA、WIFI
					
char DBuf_A[MAX_485SERAIL_BUFFER] = {0};
char DBuf_B[MAX_485SERAIL_BUFFER] = {0};
char Plc_Send_13[] =	{0x68,0x0F,0x00,0x41,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x01,0x00,0x45,0x16};
char Plc_Send_16[] =	{0x68,0x0C,0x00,0x40,0x03,0x00,0x02,0x03,0x00,0xE8,0x30,0x16};
BYTE byI,byBaudIndex;
int nRet,nRc;
BOOL ZB_OK = FALSE;
DWORD Baud[]={115200,57600,38400,19200,9600};
DWORD dwFlag = 0;
TSysCfg *pSysCfg=&gSysCfg;
	
	for (byI = 0; byI < 5; byI++)
	{
		sgWSD.b485RX[byI] = FALSE;
		sgWSD.b485TX[byI] = FALSE;
	}
	GPRSON();
	if(sgWSD.terType == _CON_T)
		PlcReset();
	for(;;)
	{
	BYTE byRxInf = 0,byRxSer = 0;
//4851读写测试
		CommWrite(sgWSD.nfds[0],
			THE485DEBUGSTR,
			sizeof(THE485DEBUGSTR));
		MySleep(200);
		nRet = CommRead(sgWSD.nfds[1],
			DBuf_A,
			sizeof(THE485DEBUGSTR));
		if(0 == memcmp(DBuf_A,THE485DEBUGSTR,sizeof(THE485DEBUGSTR)))
		{
			sgWSD.b485TX[0] = TRUE;
			sgWSD.b485RX[1] = TRUE;
		}
		MySleep(200);
		CommRead(sgWSD.nfds[2],
			DBuf_B,
			sizeof(THE485DEBUGSTR));
			if (0 == memcmp(DBuf_B,THE485DEBUGSTR,sizeof(THE485DEBUGSTR)))
			{
				sgWSD.b485TX[0] = TRUE;
				sgWSD.b485RX[2] = TRUE;
			}

//4852读写测试
		memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
		memset(DBuf_B,0,MAX_485SERAIL_BUFFER);
		CommWrite(sgWSD.nfds[1],
			THE485DEBUGSTR,
			sizeof(THE485DEBUGSTR));
		MySleep(200);
		nRet =CommRead(sgWSD.nfds[0],
			DBuf_A,
			sizeof(THE485DEBUGSTR));

		if(0 == memcmp(DBuf_A,THE485DEBUGSTR,sizeof(THE485DEBUGSTR)))
		{
			sgWSD.b485TX[1] = TRUE;
			sgWSD.b485RX[0] = TRUE;
		}
		CommRead(sgWSD.nfds[2],
			DBuf_B,
			sizeof(THE485DEBUGSTR));
		if (0 == memcmp(DBuf_B,THE485DEBUGSTR,sizeof(THE485DEBUGSTR)))
		{
			sgWSD.b485TX[1] = TRUE;	
			sgWSD.b485RX[2] = TRUE;
		}
		MySleep(200);


//4853读写测试			
		memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
		memset(DBuf_B,0,MAX_485SERAIL_BUFFER);
		CommWrite(sgWSD.nfds[2],
			THE485DEBUGSTR,
			sizeof(THE485DEBUGSTR));
		CommRead(sgWSD.nfds[0],
			DBuf_A,
			sizeof(THE485DEBUGSTR));
		CommRead(sgWSD.nfds[1],
			DBuf_B,
			sizeof(THE485DEBUGSTR));
		if(0 == memcmp(DBuf_A,THE485DEBUGSTR,sizeof(THE485DEBUGSTR)))
		{
			sgWSD.b485TX[2] = TRUE;
			sgWSD.b485RX[0] = TRUE;
		}
		if (0 == memcmp(DBuf_B,THE485DEBUGSTR,sizeof(THE485DEBUGSTR)))
		{
			sgWSD.b485TX[2] = TRUE;
			sgWSD.b485RX[1] = TRUE;
		}
		MySleep(200);
		if(sgWSD.terType == _CON_T 
			&& !ZB_OK)
		{
			if (sgWSD.ModuleTyple == Module_Typle_13)
				CommWrite(sgWSD.nfds[6],Plc_Send_13,sizeof(Plc_Send_13));
			else if (sgWSD.ModuleTyple == Module_Typle_16)
				CommWrite(sgWSD.nfds[6],Plc_Send_16,sizeof(Plc_Send_16));
			
			MySleep(1000);
			memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
			CommRead(sgWSD.nfds[6],DBuf_A,MAX_485SERAIL_BUFFER);
			if(DBuf_A[0] != 0x68)
			{
				dwFlag |= BIT7;
			}
			else
			{
				dwFlag &= (DWORD)~BIT7;
				ZB_OK = TRUE;
			}
		}
//串口红外
		memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
		memset(DBuf_B,0,MAX_485SERAIL_BUFFER);
		CommWrite(sgWSD.nfds[3],THEINFDEBUGSTR0,sizeof(THEINFDEBUGSTR0));
		MySleep(100);
		CommRead(sgWSD.nfds[4],DBuf_A,sizeof(THEINFDEBUGSTR0));
		if(DBuf_A[0] > 0)
		{
			sgWSD.b485TX[3] = TRUE;
			sgWSD.b485RX[4] = TRUE;
		}
		MySleep(100);
		memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
		memset(DBuf_B,0,MAX_485SERAIL_BUFFER);
		CommWrite(sgWSD.nfds[4],THEINFDEBUGSTR1,sizeof(THEINFDEBUGSTR1));
		MySleep(100);
		CommRead(sgWSD.nfds[3],DBuf_B,sizeof(THEINFDEBUGSTR1));
		if(DBuf_B[0] > 0)
		{
			sgWSD.b485TX[4] = TRUE;
			sgWSD.b485RX[3] = TRUE;
		}
		if(	sgWSD.DRc[INDGPRS].eProc != _FINISH_T)
		{
			CommWrite(sgWSD.nfds[5],GPRS_SEND,sizeof(GPRS_SEND));
			MySleep(2000);
			memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
			CommRead(sgWSD.nfds[5],DBuf_A,MAX_485SERAIL_BUFFER);
			if((NULL != strstr(DBuf_A,"AT"))||
				(NULL!= strstr(DBuf_A,"OK")))
			{
				sgWSD.DRc[INDGPRS].eProc = _FINISH_T;
			}
			else
			{
				CommWrite(sgWSD.nfds[5],"+",1);
				CommWrite(sgWSD.nfds[5],"+",1);
				CommWrite(sgWSD.nfds[5],"+",1);
				MySleep(500);
				memset(DBuf_A,0,MAX_485SERAIL_BUFFER);
				nRc=CommRead(sgWSD.nfds[5],DBuf_A,MAX_485SERAIL_BUFFER);
				if(strstr(DBuf_A,"a"))
				{
					sgWSD.DRc[INDGPRS].eProc = _FINISH_T;
					memcpy(pSysCfg->LogUser,WIFI_NAME,32);
					memcpy(pSysCfg->LogPswd,WIFI_PWD,32);
					pSysCfg->dwIP = MDW(192,168,1,10);
					FreshPara(FLAG_SYS);
					WriteCSGSystem();
					WriteBaseCfg();
				}
			}
			if(	sgWSD.DRc[INDGPRS].eProc != _FINISH_T)
			{
				D_module232Init(sgWSD.nfds[5],Baud[(byBaudIndex++)%5]);
			}
		}
		for (byI = 0; byI < 5; byI++)
		{
			if (!sgWSD.b485RX[byI])
			{//接收
				dwFlag |= (1<<byI);
			}
			else
				dwFlag &= (DWORD)~(1<<byI);
			
			if (!sgWSD.b485TX[byI])
			{//发送
				dwFlag |= (1<<(byI+16));
			}
			else
				dwFlag &= (DWORD)~(1<<(byI+16));
			
			sgWSD.DRc[IND485].eProc = _FAIL_T;
			sgWSD.DRc[IND485].dwRc = dwFlag;
		}
		if (dwFlag == 0)
		{
			sgWSD.DRc[IND485].eProc = _FINISH_T;
			sgWSD.DRc[IND485].dwRc  = 0;
			if(	sgWSD.DRc[INDGPRS].eProc == _FINISH_T)  //..gprs完成  zsm160108
				return;
		}
	}
}
extern void TK_Sample(void);
void Net_Task_Init(void)
{
	system("ifconfig eth0 172.20.56.101");
	MySleep(1000);
}

BOOL Tle_cmdTx(char* szCmd, char* szResult, DWORD dwDelay,BYTE byReTimes)
{
int nRc;
BOOL bRc=FALSE;

	if(sgWSD.nfds[5] < 0)
		return FALSE;
	if(NULLP != szCmd)
	{
		write(sgWSD.nfds[5],szCmd,strlen(szCmd));
	}
	MySleep(dwDelay);
	nRc	= read(sgWSD.nfds[5],&sTle.CmdRxBuf[sTle.wRxCmdWPtr],MAX_TLESERAIL_BUFFER);
	if(nRc > 0)
	{
		if(strstr((char *)&sTle.CmdRxBuf[0],szResult))
		{
			bRc	= TRUE;
		}
	}
	return bRc;
}

BYTE TleGetSingnal(void)
{
BYTE byInfo=99;

	if(Tle_cmdTx("AT+CSQ\r","OK\r",1000,0))
	{
		byInfo = (BYTE)SearchValue(sTle.CmdRxBuf,"+CSQ: ", ",");
	}
	return byInfo;
}

void _TK_TLE(void)
{
BYTE byI,byGprs,bySignal,byNum =0 ;
DWORD Baud[]={115200,19200,57600,38400,9600};

	sgWSD.byCardStatus	= CHECK_SIM;
	sgWSD.byGPRSMode	= 0;
	GPRSON();//模块开机
	for(;;)
	{
		switch(sgWSD.byCardStatus) 
		{
		case CHECK_SIM:
			{
				if(Tle_cmdTx("AT$MYCCID\r","OK\r",1000,0))
				{
					sgWSD.byCardStatus = CHECK_SIGAL;
					break;
				}
				else
				{
					D_module232Init(sgWSD.nfds[5],Baud[(byNum++)%5]);
				}
			}
			break;
		case CHECK_SIGAL:
			bySignal = TleGetSingnal();
			if((bySignal >= 5)&&(bySignal <= 31))
			{
				byGprs++;
				if(byGprs > 2)
				{
					sgWSD.bySignal = bySignal;
					sgWSD.byCardStatus = CHECK_CREG;
					byGprs = 0;
					break;
				}
			}
			else
				byGprs	= 0;
			break;
		case CHECK_CREG:
			if(Tle_cmdTx("AT+CREG?\r","+CREG: 0,1",1000,0))
				sgWSD.byCardStatus = CHECK_CPSI;
			if(strstr(&sTle.CmdRxBuf[0],"+CREG: 0,5"))
				sgWSD.byCardStatus = CHECK_CPSI;
			if(sgWSD.byCardStatus == CHECK_CPSI)
			{//注册成功之后再次检测信号强度，防止欺骗
				sgWSD.bySignal = TleGetSingnal();
			}
			break;
		case CHECK_CPSI:
			if(Tle_cmdTx("AT+CPSI?\r","OK",1000,1))
			{
				if(strstr(&sTle.CmdRxBuf[0],"+CPSI: LTE,"))//4G网络
					sgWSD.byGPRSMode = 4;
				else if(strstr(&sTle.CmdRxBuf[0],"+CPSI: WCDMA,"))//联通3G网络
					sgWSD.byGPRSMode = 3;
				else if(strstr(&sTle.CmdRxBuf[0],"+CPSI: GSM,"))//2G网络
					sgWSD.byGPRSMode = 2;
				else
					sgWSD.byGPRSMode = 1;
				sgWSD.byCardStatus = CHECK_CPSI+1;
			}
			byGprs++;
			if(byGprs>=5)
			{
				sgWSD.byGPRSMode = 5;
				sgWSD.byCardStatus = CHECK_CPSI+1;
			}
			break;
		}
		MySleep(1000);
		if(sgWSD.byCardStatus == (CHECK_CPSI+1))
			return;
	}
}


void TaskInit(void)
{
TTKI TKI;	
BYTE byI;
	Var.bySysInit |= BIT0;
	for (byI = 0; byI < 5; byI++)
	{
		sgWSD.nfds[byI] = -1;
	}
	sgWSD.nfds[0] = OpenComm(0,2400);			//485 1
	sgWSD.nfds[1] = OpenComm(1,2400);			//485 2
	sgWSD.nfds[2] = OpenComm(2,2400);			//485 3
	if(sgWSD.terType == _CON_T)
		sgWSD.nfds[6] = OpenComm(6,9600);		//载波
	sgWSD.nfds[3] = OpenComm(3,1200);			//串口
	sgWSD.nfds[4] = OpenComm(4,1200);			//红外
	sgWSD.nfds[5] = OpenComm(5,115200);			//GPRS
	
	TKI.idwStackSize = 4096;
	TKI.ifTaskEntry = _TK_485;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "485测试";
	InstallTask(&TKI);

	TKI.idwStackSize = 4096;
	TKI.ifTaskEntry = _TK_Net;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "网络测试";
	InstallTask(&TKI);
	//交流采样
#if(MT_MODULE != MT_DF6203_JZQ)
	if(sgWSD.terType != _CON_T)
	{
		//遥信遥控
		if(sgWSD.terType == _FK_T)
			YXInit();
		TKI.idwStackSize = 4096;
		TKI.ifTaskEntry = _TK_YKYX;
		TKI.ihPort	= NULLP;
		TKI.iPri	= MTPRI_USER;
		TKI.iszName = "YX测试";
		InstallTask(&TKI);		
		TKI.idwStackSize= 1024*6;  
		TKI.ifTaskEntry	= (	FV_V )TK_Sample;
		TKI.ihPort	= NULLP;
		TKI.iPri	= MTPRI_SAMPLE;
		TKI.iszName = "Sample";
		InstallTask(&TKI);
	}
#else
	{
		sgWSD.DRc[INDYKYX].eProc = _FINISH_T;
		sgWSD.DRc[INDJC].eProc = _FINISH_T;
	}
#endif
}

void TLEInit(void)
{	
TTKI TKI;
BYTE byI;

	Var.bySysInit |= BIT0;
	for (byI = 0; byI < 5; byI++)
	{
		sgWSD.nfds[byI] = -1;
	}
	sgWSD.nfds[5] = OpenComm(5,115200);			//GPRS	
	TKI.idwStackSize = 4096;
	TKI.ifTaskEntry = _TK_TLE;//;_TK_485
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "TLE测试";
 	InstallTask(&TKI);

	sgWSD.bRDKeyStart = TRUE;
	TKI.idwStackSize = 4096;
	TKI.ifTaskEntry = _TK_Key;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "按键";
	InstallTask(&TKI);
}
#endif
