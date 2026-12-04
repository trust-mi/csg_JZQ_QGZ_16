  #ifndef _GY_H_
#define _GY_H_

#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif
//系统级规约编号---不需要参数设置的规约
#define MSYSGY_WEIHU		1		//维护规约
#define	MSYSGY_GB2008		2		//国标负控规约
#define	MSYSGY_CSG2015		3		//南网负控规约
#define	MSYSGY_64597		4		//645 97规约
#define	MSYSGY_64507		5		//645 97规约		
#define	MSYSGY_376_2		6		//路由376.2规约	
#define MSYSGY_SKMETER485	7		//485搜表规约
#define MSYSGY_LPK_101		6		//南网负控左模块规约	


#define MSYSGY				1000	//系统规约（DF6201专用）
#define MSYSGY_LCD			1000	//LCD规约（DF6201专用）
#define MSYSGY_DAEMON		1001	//双机交互规约（DF6201专用）
#define MSYSGY_MODEM		1002	//调制解调器监控
#define MSYSGY_NETDRV		1003	//Z型集中器网卡驱动
#define MSYSGY_ETHDRV		1004	//Z型集中器网卡驱动
#define MSYSGY_GPRSDRV		1005	//GPRS驱动
#define MSYSGY_CDMADRV		1006	//CDMA驱动
#define MSYSGY_ETHDRV2		1007	//3j集中器网卡驱动
#define MSYSGY_SMSDRV		1008  


#define MAX_GY_CALLBACKFUNS  10		//最大回调函数个数
#define MGYF_SEARCHONFRAME   1		//查找一个校验正确的报文
#define MGYF_RXMONITOR		 2		//接收处理			
#define MGYF_TXMONITOR		 3		//发送处理			
#define MGYF_ONTIMEOUT		 4		//定时处理
#define MGYF_ONMESSAGE		 5		//消息处理

//运行模式
#define MGYM_MASTER			1		//问答式(主)
#define MGYM_SLAVE			2		//问答式(从)
#define MGYM_CDT_MASTER		3		//循环式(主)	
#define MGYM_CDT_SALVE		4		//循环式(从)	
#define MGYM_CALC			5		//算法类
#define MGYM_SYS_MASTER		6		//系统类（从属于MGYM_MASTER，但无设备,如DF6201 LCD）
#define MGYM_SYS_SLAVE		7		//系统类（从属于MGYM_SLAVE，但无设备，如WeiHu）

//信息类型标示(用GPRS或CDMA)
#define MSGR_LINK_RESET		0		//复位设备并初始化后连接
#define MSGR_LINK_HOST		1		//连接主站
#define MSGR_LINK_NEW		2		//用新的IP和端口连接主站
#define MSGR_CSD_HOST		3		//用CSD方式连接主站
#define MSGR_CSD_NEW		4		//用CSD方式连接到新的主站
#define MSGR_SMS			5		//发送短信
#define MSGR_SMS_ACT		6		//激活连接
#define MSGR_LINK_CLOSE		7		//挂断连接
#define MSGR_SMS_TEXT		8		//发送Text短信
#define MSGR_DIAL_HOST		9		//主动拨号到主站
#define MSGR_CLOSE_MODULE	10		//关闭GPRS模块

#define MSG_TO_DRV			300     //从规约发往驱动程序的消息标志
#define MSG_TO_RULE         200     //从驱动发往规约的消息标志
#define MSG_TO_LCD	        100     //从驱动发往LCD的消息标志

#define MSGL_USB_ENTER		1		//USB插入
#define MSGL_USB_LEAVE		2		//USB拔出
#define MSGL_VER_SAME		3		//版本一致
#define MSGL_UP_FAIL		4		//升级失败
#define MSGL_UP_SUCC		5		//升级成功

typedef struct{
	WORD wFrameLen;					//有效报文长度
	DWORD dwBusy;					//最后一次操作的时间
	DWORD dwSize;
	DWORD dwRptr;
	DWORD dwWptr;
	DWORD dwChipBufRptr;			//硬件接收缓冲区读指针
	BYTE  *pBuf;
}TTx,TRx;

typedef struct{
	BYTE	byPhyNo;				//实际物理端口
	BYTE	byCharSize;				//字符个数
	DWORD	dwFlags;				//奇、偶校验标识
	DWORD	dwComBaud;				//串口的波特率
	DWORD	dwMaxRxTimeOut;			//最大接收超时时间
	DWORD   dwMaxCharTimeOut;		//最大字节超时
}TCommCfg;

typedef struct{
    DWORD dwValue;					//需量值
	TTime Time;						//需量发生时间（年、月、日、时、分、秒、毫秒）
	BYTE  byAttr;					//属性字
}TXL;

typedef struct{
    DWORD dwValue;					//极值
	TTime Time;						//极值发生时间（年、月、日、时、分、秒、毫秒）
	BYTE  byAttr;					//属性字
}TMM;

typedef struct{						//用于维护软件设置设备地址
	DWORD  dwID;					//设备所在的连接号
	DWORD  dwAddr;					//设备地址
	WORD   wAddrEx;					//设备地址扩展
	BYTE   byCount;					//设置重复次数
	BYTE   byResult;				//设置结果
}TSetAdd;

typedef struct{
	WORD wGyMode; //规约模式 －－MGYM_MASTER/SLAVE/CDT/CALC
	//以下各项为非算法类规约配置使用
	//通讯控制
    WORD  wTxdBufSize;				//发送缓冲区大小
	WORD  wRxdBufSize;				//接收缓冲区大小

	//发送管理策略
	WORD  wTxdIdleTime;				//发送空闲时间
	WORD  wCommIdleTime;			//通道空闲时间
	WORD  wTxdLeftBytes;			//发送通道剩余字节数，用于CDT类规约

	//接收管理策略

	WORD  wRxDelayMax;				//接收到第一个字符的最长等待时间
	WORD  wRxMiniChars;				//调用RxMonitor的最少字符个数

	//数据库个数控制
	WORD  wMinDevNum;				//最小设备个数
}TGyCfg;


extern TSetAdd  tSetAdd;

BOOL GY_Create(void);
BOOL GY_Init(void);
BOOL PortIsIdle(void);

//切换到下一设备
BOOL SwitchToNext(void);
//切换到指定地址的模块
BOOL SwitchToAddr(DWORD dwAddress);
//切换到指定地址的模块(扩展)
BOOL SwitchToExAddr(DWORD dwAddress,WORD wExAddr);
//切换到指定目的地址模块
BOOL SwitchToMAddr(DWORD dwAddress);
//切换到首个设备
BOOL SwitchToFirst(void);
//注册CALL BACK Funs
void Register(DWORD dwFUNID,HPARA hFun);
BOOL GY_SetTimer(DWORD dwTimerID,DWORD dwMSTime);
void GY_Delete(void);
TGyCfg *GetGyCfg(void);
BYTE GetGyMode(void); //获取规约运行模式
#define DU_MAN_MASK	BIT7
void DisableUnLock(BOOL bMan);//禁止释放控制权, bMan=FALSE:自动解除；=TRUE手动解除
void EnableUnLock(void);//手动释放控制权

BOOL IsMutiMeter(WORD wMPNo);
//=============== OK=======================
//任务
DWORD GetFlag(DWORD dwFlagNo); 
void  SetFlag(DWORD dwFlagNo);
void  ClearFlag(DWORD dwFlagNo);
BOOL  CheckClearFlag(DWORD dwFlagNo);
void  SetSFlag(DWORD dwFlagNo,DWORD dwTypeID);
DWORD GetSFlag(DWORD dwFlagNo,DWORD dwTypeID);
void  ClearSFlag(DWORD dwFlagNo,DWORD dwTypeID);
void  SetAllSFlag(DWORD dwFlagNo,DWORD dwTypeID);	
//切换到指定标志的设备
BOOL SwitchToSFlag(DWORD dwFlagNo,DWORD dwTypeID);
BOOL  CheckClearSFlag(DWORD dwFlagNo,DWORD dwFlagType);	

TTx *GetTx(void);
TRx *GetRx(void);
BOOL CSGCtrlIsValid(WORD *pwMPNo,BYTE *pbyCtrlType);
void  ModifyBaudRate(DWORD dwBaudVal);
WORD  GetMP(void);
DWORD GetAddr(void);
WORD  GetAddrEx(void);
BOOL GetAddrSetInfo(DWORD *pdwAddr,WORD *pwExAddr);
//日冻结电度是否召唤结束
BOOL mpDayFrzReqOver(BYTE byPortNo,WORD wMPNo,DWORD *pdwDays,DWORD *pdwCount);
BYTE GetBCFrzDays(void);
BOOL ResetHisDayCJ(void);
//有关电度的操作
//表计下行规约接口
void WriteDD(DWORD dwNo,DWORD dwValue);
void WriteMonDD(DWORD dwNo,DWORD dwValue);	//写上月电度
void WriteSumDD(DWORD dwNo,DWORD dwValue);	//写上一结算日组合电度
void WriteMonDDInfo(DWORD dwTime);			
BOOL GetMonDDInfo(TTime *pTime,DWORD *pdwFlag,DWORD *pdwFlagEx);
void WriteYC(DWORD dwNo,long nValue);
void WriteMPXB(DWORD dwNo,WORD wXB);
void mpWriteXB2(WORD wMPNo,DWORD dwNo,WORD nAI);
void WriteXL(DWORD dwNo,TXL *pXL);
void WriteMonXL(DWORD dwNo,TXL *pXL);
void WriteMonXLInfo(DWORD dwTime);
BOOL GetMonXLInfo(TTime *pTime,DWORD *pdwFlag,DWORD *pdwFlagEx);
void WriteDX(DWORD dwNo,DWORD dwVal);
void ReadDX(DWORD dwNo,DWORD dwVal);
void WriteSYL(DWORD dwNo,DWORD dwVal);
void WriteSy(DWORD dwNo,DWORD *pdwVal);
void WriteMetPowOFFCount_SD(DWORD dwNo,DWORD dwVal);
void WriteSY_SD(DWORD dwNo,DWORD dwVal);
void WriteHGQBB(DWORD dwNo,DWORD dwVal);
void WriteMetMonInfo(DWORD dwTime);
BOOL GetMetMonInfo(TTime *pTime,DWORD *pdwFlag);
void WriteOther(DWORD dwNo,DWORD dwVal);
void WriteMeterCfg(DWORD dwNo,DWORD dwVal);
void  WriteDayDD(BYTE byLastDays,DWORD dwNo,DWORD dwValue);	//写上日电度
void WriteDayXL(DWORD dwNo,TXL *pXL);
void  WritePre(DWORD dwNo,DWORD dwValue);
void  WriteOpen(DWORD dwNo,BYTE byNo,DWORD *pdwData,DWORD *pPara);
void  WriteZBEvent(DWORD dwNo,DWORD *pdwData,DWORD *pPara);
void WriteDL(WORD wNo,DWORD dwData);
void WriteStopPower(DWORD *pdwVal);
void WriteAIEx(DWORD dwNo,DWORD dwAI);
//和负控规约上行接口
DWORD ReadMPDD(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPSumDD(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPDayDD(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPHLMCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPStepCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,WORD wStep,DWORD *pDD);
DWORD ReadMPDStepCI(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPDHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
BOOL ReadPreDaysDD(WORD wMPNo,BYTE byLastDays,BYTE byNo,DWORD *pDD);
void WritePreDaysDD(BYTE byLastDays,BYTE byNo,DWORD dwDD);
DWORD ReadMPDStepHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPMStepCI(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPMHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPMStepHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPMonHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPXL(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,TXL *pXL);
DWORD ReadMPMonXL(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,TXL *pXL);
DWORD ReadMPDHXL(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TXL *pXL);
DWORD ReadMPAuotoDayHXL(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TXL *pXL);
DWORD ReadMPMHXL(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TXL *pXL);
DWORD ReadMPMonHXL(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TXL *pXL);
DWORD ReadMPStopPower(WORD wMPNo,DWORD dwNo,DWORD *dwVal);
#define TxRetry(x)	x->dwRptr=0
#if(MUSER==MAR_SHAN_DONG)
BOOL ReadValidMP(WORD *wCnt,WORD *wLen, WORD *pData);
#endif

typedef struct _TProCfg{
    char    *szName2;				//[8+1];//规约名称
    FV_V    fTask;					//该规约对应的任务入口
    WORD    dwStackSize;			//创建该规约时需要的系统堆栈大小
	BYTE    WithWeiHu;				//绑定维护
}TProCfg;

BOOL AppCreate(DWORD dwAppMemSize,DWORD dwMemID);
void AppDelete(void);
void StdTaskEntry(FB_V fInit, DWORD dwAppMemSize);

///////////////////////////////////////////////////////////////
//	函 数 名 : GetRxFm
//	函数功能 : 获取接收报文缓冲区首址
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
//	返 回 值 : HPARA
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GetRxFm(void);
WORD GetDriveID(void);//获取规约号
void ClearRxBuffer(void);//清接收缓冲区
void TxDirect(void);//直接发送
void MySleep(DWORD dwMSecond);

//*********************************************************************************//
//    控制函数 dwCommand参数宏定义
//*********************************************************************************//
#define TP_YKSELECT    1    //遥控预置
#define TP_YKOPERATE   2    //遥控执行
#define TP_YKCANCEL    3    //遥控撤消
#define TP_YKDIRECT    4    //遥控直接执行

#define TP_OPEN        2   //遥控、同期开关属性为分
#define TP_CLOSE       1   //遥控、同期开关属性为合
#define TP_NULL        0   //不区分开关属性

BOOL jlWrite(TCommCfg *pComCfg,TTx *pTx);
TRx* pGetJLRx(void);

void GetNameByPort(char *pExt,char *pszName);
void DisRetry(void);
BYTE GetMetProNum(void);
BYTE MetProID2No(BYTE byMetProID);
BYTE No2MetProID(BYTE bySelNo,char *szName);
//测量点接口
DWORD ReadMPDD(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPMonDD(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPStepCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,WORD wStep,DWORD *pDD);
DWORD ReadMPDStepCI(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
/**************************************************************
 *	函 数 名 : ReadMPDHCI
 *	函数功能 : 读测量点日冻结数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月6日
 *	返 回 值 : DWORD
 *	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwStartNo,
//				DWORD dwFlag,
//				DWORD *pDD
**************************************************************/
DWORD ReadMPDHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
/**************************************************************
 *	函 数 名 : ReadMPDStepHCI
 *	函数功能 : 测量点历史日用电数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月6日
 *	返 回 值 : DWORD
 *	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwStartNo,
//				DWORD dwFlag,
//				DWORD *pDD
**************************************************************/
DWORD ReadMPDStepHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
/**************************************************************
 *	函 数 名 : ReadMPMStepCI
 *	函数功能 : 读测量点当月用电数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月6日
 *	返 回 值 : DWORD
 *	参数说明 : WORD wMPNo,
//				DWORD dwStartNo,
//				DWORD dwFlag,
//				DWORD *pDD
**************************************************************/
DWORD ReadMPMStepCI(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
/**************************************************************
 *	函 数 名 : ReadMPMonHCI
 *	函数功能 : 读表记上月冻结数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月6日
 *	返 回 值 : DWORD
 *	参数说明 : WORD wMPNo,
//				TTime *pTime,
//				DWORD dwStartNo,
//				DWORD dwFlag,
//				DWORD *pDD
**************************************************************/
DWORD ReadMPMonHCI(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
DWORD ReadMPYC(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadSysDaySta(TTime *pTime,DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadSysMonSta(TTime *pTime,DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadSysRouteDaySta(TTime *pTime,DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadMPXBDayMM(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TMM *pMM);
DWORD ReadMPXBDaySta(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPXBDay95Prob(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPXB(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,WORD *pData);
DWORD ReadMPOther(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMetCfg(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMetPrepaid(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPDx(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
BOOL  GetMonDDInfo(TTime *pTime,DWORD *pdwFlag,DWORD *pdwFlagEx);
DWORD ReadSysXLClrTime(DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadSysSy(DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadSysSl(DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadSysProgTime(DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadMPDSy(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPMSy(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPSy(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPYC_1(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadMPPower15_1(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadMPPower15(WORD wMPNo,BYTE byType ,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadMPDMM(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TMM *pMM);
DWORD ReadMPDHg(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPMHg(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPXBPer(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,WORD *pData);
DWORD ReadMPHXBPer(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,WORD *pData);
DWORD ReadMPHYC(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadMPHisPower15(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadMPHYC_1(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadMPHOther(WORD wMPNo, TTime *pTime, DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPDayDx(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD GetMPCapData(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
BOOL  ReadAnalogData(BYTE byAnalogNo,WORD *pData);
BOOL  ReadAnalogHData(BYTE byAnalogNo,TTime *pTime,WORD *pData);
DWORD ReadMPMMM(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TMM *pMM);
DWORD ReadMPMDx(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPDMM_JX(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TMM *pMM);
DWORD ReadMPDAver(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPMDx(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPMCtq(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
BOOL  ReadMPDCtq(WORD wMPNo,DWORD dwNo,WORD *pData1,WORD *pData2);

DWORD ReadGRPYC(BYTE byGRPNo,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadGRPDayMM(BYTE byGRPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TMM *pMM);
DWORD ReadGRPDaySta(BYTE byGRPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadGRPMonMM(BYTE byGRPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,TMM *pMM);
DWORD ReadGRPMonSta(BYTE byGRPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadGRPStepDD(BYTE byGRPNo,DWORD dwStartNo,DWORD dwFlag,TTime *pTime,WORD wStep,long *pDD);
DWORD ReadGRPHYC(BYTE byGRPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag,long *pYC);
DWORD ReadGRPMonDD(BYTE byGRPNo,DWORD dwStartNo,DWORD dwFlag,long *pDD);
DWORD ReadGRPDayDD(BYTE byGRPNo,DWORD dwStartNo,DWORD dwFlag,long *pDD);
DWORD ReadGRPStepDayDD(BYTE byGRPNo,DWORD dwStartNo,DWORD dwFlag,TTime *pTime,long *pDD);
DWORD ReadGRPStepMonDD(BYTE byGRPNo,DWORD dwStartNo,DWORD dwFlag,TTime *pTime,long *pDD);

DWORD ReadMPCapData(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadMPDCapData(WORD wMPNo,TTime *pTime,DWORD dwStartNo,DWORD dwFlag, DWORD *pData);
DWORD ReadMPMonSumDD(WORD wMPNo,DWORD dwStartNo,DWORD dwFlag,DWORD *pDD);
BOOL  IsMaster(void);	//本机是主机
DWORD ReadMPDMHg(WORD wMPNo,BYTE byIsDayFrz,BYTE byType,DWORD dwStartNo,DWORD dwFlag,DWORD *pData);
DWORD ReadMPDMMM(WORD wMPNo,BYTE byIsDayFrz,BYTE byType,DWORD dwStartNo,DWORD dwFlag,TMM *pData);

BYTE  KernelVerRead(BYTE byFlag);//读内核时间年月日
void  WriteHisLoadCurve(DWORD dwTime,DWORD dwFlag,DWORD *pdwValue);

void SetRxFrzFlag(WORD wMPNo);
#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif
#endif



