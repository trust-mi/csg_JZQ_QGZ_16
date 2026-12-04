///////////////////////////////////////////////////////////////
//	文 件 名 : SampleFuns.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录：  
//  2014.06.06 zhj	修改JCSetPara函数，增加湖北交采测量点默认参数设置
//					修改AddDefaultJCMP函数，支持湖北交采测量点固定为MP1，并修正添加默认交采时规约号错误的BUG
//  2014.07.14 zhj	修改AddDefaultJCMP函数，解决每次启动都重新添加交采测量点的问题，写盘时加上同步
//  2014.07.24 zhj	去掉湖北用户强制添加1号测量点为交采的处理，改在主站设参数时防护
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MTP_JC != MJC_NULL)
#if(MJC_TYPE==MJC_TYPE_RN8302)
void Write8302ParaFile(RN8302Para *pPara8302);
#else
void Write7022ParaFile(T7022Para *pPara7022);
#endif
static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL AreaParaRead(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL CtrlParaRead(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL AdjustParaRead(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL GetInfo(HPARA hDH,HPARA hPara);
static BOOL AreaParaWrite(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL CtrlParaWrite(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL AdjustParaWrite(HPARA hAR,HPARA hPara,HPARA hDH);
WORD No2IdleMPNo(WORD wNo,BYTE byType);
#if(MJC_TYPE==MJC_TYPE_RN8302)
RN8302Para	Para8302,Para8302Test;
#else
T7022Para	Para7022;
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : InitSamplePara
//	函数功能 : 初始化交流采样参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年4月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void InitSamplePara(void)
{
	LoadParameter();
	AddDefaultJCMP();
}

void LoadParameter(void)
{//RAM中参数地址
DWORD dwEEPromFlag=0,dwFileFlag=0;
#if(MJC_TYPE==MJC_TYPE_RN8302)
char iszName[]="PARA8302.DAT";
RN8302Para BakFPara8302;
#else
char iszName[]="PARA7022.DAT";
T7022Para BakFPara7022;
#endif
TParaRead PR;
DWORD dwWriteParaFile=0,dwWriteParaEE=0;
#if(MJC_TYPE==MJC_TYPE_RN8302)
	if(eepromRead(EEPROM_JC8302,sizeof(RN8302Para),(BYTE*)&Para8302))
	{//从EEPROM读出8302的参数,从文件中读取参数
		dwEEPromFlag	= Check8302Para(&Para8302);
	}
//..	Trace("LoadParameter-dwEEPromFlag-%x",dwEEPromFlag);
	//读文件中参数
	PR.ipszFileName = iszName;
	PR.ifDataRead	= DataRead;
	PR.ihPara		= &BakFPara8302;
	if(ParaRead(&PR))
	{
		dwFileFlag	= Check8302Para(&BakFPara8302); 
	}
//..	Trace("LoadParameter-dwFileFlag-%x",dwFileFlag);
	if(dwEEPromFlag & BIT0)
	{//EEPROM参数OK，可以拷贝到文件

		if(dwFileFlag & BIT0)
		{//比较参数是否一致,不一致以EEPROM为准
			if(memcmp(&Para8302.AreaPara,&BakFPara8302.AreaPara,sizeof(TAreaPara)))
			{
				dwWriteParaFile	|= BIT0;
			}
		}
		else
			dwWriteParaFile	|= BIT0;

	}

	else if(dwFileFlag & BIT0)
	{//EEPROM参数错误，将文件中参数覆盖到EEPROM
		memcpy(&Para8302.AreaPara,&BakFPara8302.AreaPara,sizeof(TAreaPara));
		dwWriteParaEE	|= BIT0;
	}
	else UseDefaultPara(0,&Para8302);
	if(dwEEPromFlag & BIT1)
	{//EEPROM参数OK，可以拷贝到文件

		if(dwFileFlag & BIT1)
		{//比较参数是否一致,不一致以EEPROM为准
			if(memcmp(&Para8302.CtrlPara,&BakFPara8302.CtrlPara,sizeof(TCtrlPara)))
			{
				dwWriteParaFile	|= BIT1;
			}
		}
		else
			dwWriteParaFile	|= BIT1;

	}

	else if(dwFileFlag & BIT1)
	{
		memcpy(&Para8302.CtrlPara,&BakFPara8302.CtrlPara,sizeof(TCtrlPara));
		dwWriteParaEE	|= BIT1;
	}

	else UseDefaultPara(1,&Para8302);
	if(dwEEPromFlag & BIT2)
	{

		if(dwFileFlag & BIT2)
		{//比较参数是否一致,不一致以EEPROM为准
			if(memcmp(&Para8302.AdjustPara,&BakFPara8302.AdjustPara,sizeof(TAdjustPara)))
			{
				dwWriteParaFile	|= BIT2;
			}
		}
		else
			dwWriteParaFile	|= BIT2;

	}

	else if(dwFileFlag & BIT2)
	{
		memcpy(&Para8302.AdjustPara,&BakFPara8302.AdjustPara,sizeof(TAdjustPara));
		dwWriteParaEE	|= BIT2;
	}
	else UseDefaultPara(2,&Para8302);
#if(  MTP_JC == MJC_33  )
	if(	Para8302.CtrlPara.byMODSEL!=0x33)
	{
		Para8302.CtrlPara.byMODSEL	= 0x33;
		dwWriteParaEE	= 1;
		dwWriteParaFile	= 1;
		Para8302.CtrlPara.Sum	= MakeParaCheckSum((BYTE*)&Para8302.CtrlPara,(WORD)(sizeof(TCtrlPara)-4));
	}
#else
	if(Para8302.CtrlPara.byMODSEL!=0)
	{
		Para8302.CtrlPara.byMODSEL	= 0;
		dwWriteParaEE	= 1;
		dwWriteParaFile	= 1;
		Para8302.CtrlPara.Sum	= MakeParaCheckSum((BYTE*)&Para8302.CtrlPara,(WORD)(sizeof(TCtrlPara)-4));
	}
#endif
	if(dwWriteParaEE)
	{
		Trace("提示: EEPROM中交采参数错误!!!");
		eepromWrite(EEPROM_JC8302,(BYTE*)&Para8302,sizeof(RN8302Para));
	}
	if(dwWriteParaFile)
	{
	//..	Trace("dwWriteParaFile=%x",dwWriteParaFile);
		Trace("更新文件中交流采样参数!!!");
#if(MUSER == MAR_JI_BEI)  //..zsm 2014.05.13 利用交采参数文件作参数丢失事件ERC2
		Para[0]	= indw(MREG_Y2KSECS);
		Para[1] = BIT1;
		WriteEvent(2, ON, Para, 2 );
#endif
		Write8302ParaFile(&Para8302);
	}
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)

	if(eepromRead(EEPROM_JC7022,sizeof(T7022Para),(BYTE*)&Para7022))
	{//从EEPROM读出7022的参数,从文件中读取参数
		dwEEPromFlag	= Check7022Para(&Para7022);
	}
	
	//读文件中参数
	PR.ipszFileName = iszName;
	PR.ifDataRead	= DataRead;
	PR.ihPara		= &BakFPara7022;
	if(ParaRead(&PR))
	{
		dwFileFlag	= Check7022Para(&BakFPara7022); 
	}

	if(dwEEPromFlag & BIT0)
	{//EEPROM参数OK，可以拷贝到文件

		if(dwFileFlag & BIT0)
		{//比较参数是否一致,不一致以EEPROM为准
			if(memcmp(&Para7022.AreaPara,&BakFPara7022.AreaPara,sizeof(TAreaPara)))
			{
				dwWriteParaFile	|= BIT0;
			}
		}
		else
			dwWriteParaFile	|= BIT0;

	}

	else if(dwFileFlag & BIT0)
	{//EEPROM参数错误，将文件中参数覆盖到EEPROM
		memcpy(&Para7022.AreaPara,&BakFPara7022.AreaPara,sizeof(TAreaPara));
		dwWriteParaEE	|= BIT0;
	}
	else UseDefaultPara(0,&Para7022);
	if(dwEEPromFlag & BIT1)
	{//EEPROM参数OK，可以拷贝到文件

		if(dwFileFlag & BIT1)
		{//比较参数是否一致,不一致以EEPROM为准
			if(memcmp(&Para7022.CtrlPara,&BakFPara7022.CtrlPara,sizeof(TCtrlPara)))
			{
				dwWriteParaFile	|= BIT1;
			}
		}
		else
			dwWriteParaFile	|= BIT1;

	}

	else if(dwFileFlag & BIT1)
	{
		memcpy(&Para7022.CtrlPara,&BakFPara7022.CtrlPara,sizeof(TCtrlPara));
		dwWriteParaEE	|= BIT1;
	}

	else UseDefaultPara(1,&Para7022);
	if(dwEEPromFlag & BIT2)
	{

		if(dwFileFlag & BIT2)
		{//比较参数是否一致,不一致以EEPROM为准
			if(memcmp(&Para7022.AdjustPara,&BakFPara7022.AdjustPara,sizeof(TAdjustPara)))
			{
				dwWriteParaFile	|= BIT2;
			}
		}
		else
			dwWriteParaFile	|= BIT2;

	}

	else if(dwFileFlag & BIT2)
	{
		memcpy(&Para7022.AdjustPara,&BakFPara7022.AdjustPara,sizeof(TAdjustPara));
		dwWriteParaEE	|= BIT2;
	}

	else UseDefaultPara(2,&Para7022);
#if(  MTP_JC == MJC_33  )
	if(	(Para7022.CtrlPara.wEMUCfg&BIT6)!= 0)
	{
		Para7022.CtrlPara.wEMUCfg	&= ~BIT6;
		dwWriteParaEE	= 1;
		dwWriteParaFile	= 1;
		Para7022.CtrlPara.Sum	= MakeParaCheckSum((BYTE*)&Para7022.CtrlPara,(WORD)(sizeof(TCtrlPara)-2));
	}
#else
	if((Para7022.CtrlPara.wEMUCfg&BIT6)==0)
	{
		Para7022.CtrlPara.wEMUCfg	|= BIT6;
		dwWriteParaEE	= 1;
		dwWriteParaFile	= 1;
		Para7022.CtrlPara.Sum	= MakeParaCheckSum((BYTE*)&Para7022.CtrlPara,(WORD)(sizeof(TCtrlPara)-2));
	}
#endif
	if(dwWriteParaEE)
	{
		Trace("提示: EEPROM中交采参数错误!!!");
		eepromWrite(EEPROM_JC7022,(BYTE*)&Para7022,sizeof(T7022Para));
	}
	if(dwWriteParaFile)
	{
		Trace("更新文件中交流采样参数!!!");
		Write7022ParaFile(&Para7022);
	}
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)
}
#if(MJC_TYPE==MJC_TYPE_RN8302)
void UseDefaultPara(BYTE byType,RN8302Para *p8302Para)
{
WORD i,j;
	
	if( byType == 0 )//区域设置
	{
		memset( &p8302Para->AreaPara, 0, sizeof(TAreaPara));
#if( MJC_RegionSet )
		p8302Para->AreaPara.wPRTH1HSet = 716;//..I标准*K/2~12 K=25%   Ir = 0x00B33333  0.3A分界点
		p8302Para->AreaPara.wPRTH1LSet = 602;//..I标准*K/2~12 K=21%
		p8302Para->AreaPara.wPRTH2HSet = 3870;//..I标准*K/2~12 K=135%					2A分界点
		p8302Para->AreaPara.wPRTH2LSet = 3727;//..I标准*K/2~12 K=130%
#else
		p8302Para->AreaPara.wPRTH1HSet = 0;
		p8302Para->AreaPara.wPRTH1LSet = 0;
		p8302Para->AreaPara.wPRTH2HSet = 0;
		p8302Para->AreaPara.wPRTH2LSet = 0;

#endif
		p8302Para->AreaPara.wIRegion3HSet = 0;
		p8302Para->AreaPara.wIRegion3LSet = 0;
	}
	else if( byType == 1 )//控制设置
	{
		memset( &p8302Para->CtrlPara, 0, sizeof(TCtrlPara));
//..CFCFG
//..		BIT23 BIT22				00		保留
//..		BIT21					0		CF选择的基波合相视在脉冲为RMS型
//..		BIT20					0		CF选择的合相视在脉冲为RMS型
//..		BIT19					0		保留
//..		BIT18 BIT17 BIT16		111		保留
//..		BIT15					0		以HFCONST1为高频脉冲常数输出脉冲	
//..		BIT14 BIT13 BIT12		011		CF4输出基波有功脉冲		
//..		BIT11					0		以HFCONST1为高频脉冲常数输出脉冲
//..		BIT10 BIT9 BIT8			010		CF3输出全波视在脉冲		
//..		BIT7					0		以HFCONST1为高频脉冲常数输出脉冲
//..		BIT6 BIT5 BIT4			001		CF2输出全波无功脉冲
//..		BIT3					0		以HFCONST1为高频脉冲常数输出脉冲
//..		BIT2 BIT1 BIT0			000		CF1输出全波有功脉冲
		p8302Para->CtrlPara.dwCfCfg = 0x073210 ;

//..		BIT23 BIT22				01 保留
//..		BIT21					0  合相无功能量累加方式选择	 0代数和累加方式			
//..		BIT20					0  合相有功能量累加方式选择  0代数和累加方式
//..		BIT19					0  能量寄存器类型选择。0读后清零型
//..		BIT18					0  零线电流不参与计量
//..		BIT17					0  保留
//..		BIT16                   0  全波启动以全波电流有效值与启动阈值做比较判断
//..		BIT15~BIT7				0  保留
//..	    BIT6~BIT0				0  采样通道 IN IC IB IA UC UB UA 高通使能	
		p8302Para->CtrlPara.dwEmuCfg = 0x400000 ;

//..		BIT23					0  保留
//..		BIT22~BIT20				111C/B/A相基波视在计量使能位
//..		BIT19					0  保留
//..		BIT18~BIT16				111C/B/A相基波无功计量使能位
//..		BIT15					0  保留
//..		BIT14~BIT12				111C/B/A相基波有功计量使能位
//..		BIT11					0  保留
//..		BIT10~BIT8				111C/B/A相视在计量使能位
//..		BIT7					0  保留
//..		BIT6~BIT4				111C/B/A相无功计量使能位
//..		BIT3					0  保留
//..		BIT2~BIT0				111C/B/A相有功计量使能位
		p8302Para->CtrlPara.dwEmuCon = 0x777777 ;

//..		BIT7					0 固定采样率模式，由WFreqSEL位确定采样率为6.4KHz还是7.699KHz
//..		BIT6					0 当SWAVECFG=0，即为固定采样率模式时，该位确定固定采样率。0用于基频50HZ采样，8.129MHz晶振时，固定采样率6.4KHz。
//..		BIT5 BIT4				10按照BUFCFG[3:0]配置启动波形数据写缓冲区
//..		BIT3~BIT0				0 ADC数据缓存配置，	
#if(SEL_DEAL_HARMONY)
		p8302Para->CtrlPara.byWsaveCon = 0xA0 ;
#else
		p8302Para->CtrlPara.byWsaveCon = 0x80 ;
#endif

//..		BIT15					0 过压过流中断使能 1使能 0不允许 下同
//..		BIT14					0 电压暂降中断使能 1使能 0不允许 下同
//..		BIT13					0 电流分段状态变化中断使能 1使能 0不允许 下同
//..		BIT12					0 保留 1使能 0不允许 下同
//..		BIT11					0 CF4脉冲输出中断使能 1使能 0不允许 下同
//..		BIT10					0 CF3脉冲输出中断使能 1使能 0不允许 下同
//..		BIT9					0 CF2脉冲输出中断使能 1使能 0不允许 下同
//..		BIT8					0 CF1脉冲输出中断使能 1使能 0不允许 下同
//..		BIT7					0 通道IN正向过零中断使能 1使能 0不允许 下同
//..		BIT6					0 通道IC正向过零中断使能 1使能 0不允许 下同
//..		BIT5					0 通道IB正向过零中断使能 1使能 0不允许 下同
//..		BIT4					0 通道IA正向过零中断使能 1使能 0不允许 下同
//..		BIT3					0 通道UC正向过零中断使能 1使能 0不允许 下同
//..		BIT2					0 通道UB正向过零中断使能 1使能 0不允许 下同
//..		BIT1					0 通道UA正向过零中断使能 1使能 0不允许 下同
//..		BIT0					0 采样波形中断使能 1使能 0不允许 下同
		p8302Para->CtrlPara.wEMMIE = 0x0 ;
		
#if(  MTP_JC== MJC_33  )
		p8302Para->CtrlPara.byMODSEL = 0x33;	//..三相三线模式
#else
		p8302Para->CtrlPara.byMODSEL = 0;		//..三相四线模式
#endif
//..		BIT15 BIT14				保留
//..		BIT13 BIT12				IN通道模拟增益选择
//..		BIT11 BIT10				IC通道模拟增益选择
//..		BIT9  BIT8				IB通道模拟增益选择
//..		BIT7  BIT6				IA通道模拟增益选择
//..		BIT5  BIT4				UA通道模拟增益选择
//..		BIT3  BIT2				UB通道模拟增益选择
//..		BIT1  BIT0				UC通道模拟增益选择
//..		00 - 1倍增益 01 - 2倍增益 10 - 4倍增益 11 - 8倍增益
#if(VOL_CHANNEL_GAIN == ONE_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl = 0x0000;//电压通道缺省1倍增益
#elif(VOL_CHANNEL_GAIN == TWO_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl = 0x0015;//电压通道缺省2倍增益
#elif(VOL_CHANNEL_GAIN == FOUR_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl = 0x002A;//电压通道缺省4倍增益
#elif(VOL_CHANNEL_GAIN == EIGHT_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl = 0x003F;//电压通道缺省8倍增益
#endif
#if(CURR_CHANNEL_GAIN == ONE_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl |= 0x0000;//电流通道缺省1倍增益
#elif(CURR_CHANNEL_GAIN == TWO_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl |= 0x1540;//电流通道缺省2倍增益
#elif(CURR_CHANNEL_GAIN == FOUR_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl |= 0x2A80;//电流通道缺省4倍增益
#elif(CURR_CHANNEL_GAIN == EIGHT_TIMES_GAIN)
		p8302Para->CtrlPara.wPGACtrl |= 0x3FC0;//电流通道缺省8倍增益
#endif
		p8302Para->CtrlPara.wHFConst1 = PULSE_RATE_REG;

		p8302Para->CtrlPara.wIStart_PS = 0x0049;// 有功视在启动电流阈值寄存器,无功启动电流阈值寄存器 0.1%Ib启动 ，(Ir*0.0001)/16 
		p8302Para->CtrlPara.wZXOT = 0x0002;//..0x0073; --%10时上不来     //  过零阈值寄存器
		p8302Para->CtrlPara.wLostVoltT = 0x0400;		//暂以默认值 失压阈值寄存器
		p8302Para->CtrlPara.dwSAGCFG = 0x0000;		//暂时关闭  电压暂降阈值配置
		p8302Para->CtrlPara.wOVLVL = 0x0000;			//过压阈值配置
		p8302Para->CtrlPara.wOILVL = 0x0000;			//过流阈值配置

	}
	else
	{//校准参数
		memset( &p8302Para->AdjustPara, 0, sizeof(TAdjustPara));

			for(j=0; j<3; j++)
			{
				p8302Para->AdjustPara.PGain[j]	= 0x0000;
				p8302Para->AdjustPara.QGain[j]	= 0x0000;
				p8302Para->AdjustPara.SGain[j]	= 0x0000;
			}		
		for(j=0; j<3; j++)
		{
			for(i=0; i<3; i++)
			{
				p8302Para->AdjustPara.PhsReg[i][j]	= 0x00000000;
			}
		}		
		for(i=0; i<3; i++)
		{
			p8302Para->AdjustPara.UGain[i]	= 0x0000;
		}		
		for(i=0; i<3; i++)
		{
			p8302Para->AdjustPara.IGain[i]	= 0x0000;
		}
		for(i=0; i<3; i++)
		{
			p8302Para->AdjustPara.PSHI[i] = 0x0000000;
		}					
		for(i=0; i<3; i++)
		{
			p8302Para->AdjustPara.Poffset[i] = 0x0000;
		}
		for(i=0; i<4; i++)
		{
			p8302Para->AdjustPara.Ioffset[i] = 0x0000;
		}
// 		for(i=0; i<3; i++)
// 		{
// 			p8302Para->AdjustPara.CToffset[i] = 0x00000000;
// 		}
	}
}
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
void UseDefaultPara(BYTE byType,T7022Para *p7022Para)
{
WORD i,j;
	
	if( byType == 0 )//区域设置
	{
		memset( &p7022Para->AreaPara, 0, sizeof(TAreaPara));
		p7022Para->AreaPara.AreaSet = 0x0;//,,    60mv 大概是1.2A左右   Is*2~5 Is=Ib*N*  1.5*80%*40*2^5   
	}
	else if( byType == 1 )//控制设置
	{
		memset( &p7022Para->CtrlPara, 0, sizeof(TCtrlPara));
		
		p7022Para->CtrlPara.wModeCfg = 0xB9FE;
		p7022Para->CtrlPara.wEMUCfg = 0xF884;
		p7022Para->CtrlPara.wModuleCfg = 0x3437;				
#if(  MTP_JC== MJC_33  )
		p7022Para->CtrlPara.wFailVoltage = 0x1200;		//..可改
		p7022Para->CtrlPara.wEMUCfg &= ~BIT6;
#else
		p7022Para->CtrlPara.wFailVoltage = 0x0600;		//..可改
		p7022Para->CtrlPara.wEMUCfg |= BIT6;
#endif

#if(VOL_CHANNEL_GAIN == ONE_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl = 0x0000;//电压通道缺省1倍增益
#elif(VOL_CHANNEL_GAIN == TWO_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl = 0x0100;//电压通道缺省2倍增益
//..#elif(VOL_CHANNEL_GAIN == FOUR_TIMES_GAIN)
//..		p7022Para->CtrlPara.wPGACtrl = 0x0000;//电压通道缺省4倍增益
#elif(VOL_CHANNEL_GAIN == EIGHT_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl = 0x0200;//电压通道缺省8倍增益
#elif(VOL_CHANNEL_GAIN == SIXTEEN_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl = 0x0300;//电压通道缺省16倍增益
#endif
#if(CURR_CHANNEL_GAIN == ONE_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl |= 0x0000;//电流通道缺省1倍增益
#elif(CURR_CHANNEL_GAIN == TWO_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl |= 0x0055;//电流通道缺省2倍增益
//..#elif(CURR_CHANNEL_GAIN == FOUR_TIMES_GAIN)
//..		p7022Para->CtrlPara.wPGACtrl |= 0x0000;//电流通道缺省4倍增益
#elif(CURR_CHANNEL_GAIN == EIGHT_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl |= 0x00AA;//电流通道缺省8倍增益
#elif(CURR_CHANNEL_GAIN == SIXTEEN_TIMES_GAIN)
		p7022Para->CtrlPara.wPGACtrl |= 0x00FF;//电流通道缺省16倍增益
#endif
		p7022Para->CtrlPara.wHFConst = PULSE_RATE_REG;
		p7022Para->CtrlPara.wIStartup = 0x0160;//..0x018C;//  0.1%Ib启动//0.8*Io*2~13 Io=Ib*N*0.1%
		//..0.6*G*G*Uu*Ui*2~23*0.1%  ??
		p7022Para->CtrlPara.wPstart = 0x0030;//..0.05%Ib//..0x0060 ;  //启动功率
		p7022Para->CtrlPara.wPinCtrl =0x0001;		//sel 300k上拉电阻
		p7022Para->CtrlPara.wHFDouble = 0 ;			//不加速
	}
	else
	{//校准参数
		memset( &p7022Para->AdjustPara, 0, sizeof(TAdjustPara));

			for(j=0; j<3; j++)
			{
				p7022Para->AdjustPara.PGain[j]	= 0x0000;
				p7022Para->AdjustPara.QGain[j]	= 0x0000;
				p7022Para->AdjustPara.SGain[j]	= 0x0000;
			}		
		for(j=0; j<2; j++)
		{
			for(i=0; i<3; i++)
			{
				p7022Para->AdjustPara.PhsReg[i][j]	= 0x0000;
			}
		}		
		for(i=0; i<3; i++)
		{
			p7022Para->AdjustPara.UGain[i]	= 0x0000;
		}		
		for(i=0; i<3; i++)
		{
			p7022Para->AdjustPara.IGain[i]	= 0x0000;
		}	
		for(i=0; i<3; i++)
		{
			p7022Para->AdjustPara.Poffset[i] = 0x0000;
		}			
		p7022Para->AdjustPara.Q_Phscal	= 0;			//需要与否，还需要验证
		p7022Para->AdjustPara.wGainADC7	= 0x0000;
		p7022Para->AdjustPara.wLineGain	= 0x2C52;
		p7022Para->AdjustPara.wAllGain = 0;
	}
}
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)
BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return AreaParaRead(hAR,hPara,hDH);		//工作参数区
	case 2: return CtrlParaRead(hAR,hPara,hDH);		//控制参数区
	case 3: return AdjustParaRead(hAR,hPara,hDH);	//校表参数区
	}
	return TRUE;
}
#if(MJC_TYPE==MJC_TYPE_RN8302)
BOOL AreaParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
RN8302Para *pPara=(RN8302Para *)hPara;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 16)
		return FALSE;
	pPara->AreaPara.wPRTH1LSet	= AR_RW(hAR);
	pPara->AreaPara.wPRTH1HSet	= AR_RW(hAR);
	pPara->AreaPara.wPRTH2LSet	= AR_RW(hAR);
	pPara->AreaPara.wPRTH2HSet	= AR_RW(hAR);
	pPara->AreaPara.wIRegion3LSet	= AR_RW(hAR);
	pPara->AreaPara.wIRegion3HSet	= AR_RW(hAR);
	pPara->AreaPara.Sum		= AR_RDW(hAR);
	return TRUE;
}
BOOL CtrlParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
RN8302Para *pPara=(RN8302Para *)hPara;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 45)
		return FALSE;

	pPara->CtrlPara.dwCfCfg 	= AR_RDW(hAR);
	pPara->CtrlPara.dwEmuCfg	= AR_RDW(hAR);
	pPara->CtrlPara.dwEmuCon	= AR_RDW(hAR);

	pPara->CtrlPara.byWsaveCon	= AR_RB(hAR);
	pPara->CtrlPara.wEMMIE	    = AR_RW(hAR);
	pPara->CtrlPara.wHFConst1	= AR_RW(hAR);
	pPara->CtrlPara.wHFConst2	= AR_RW(hAR);
	pPara->CtrlPara.wIStart_PS  = AR_RW(hAR);
	pPara->CtrlPara.wZXOT   	= AR_RW(hAR);
	pPara->CtrlPara.wLostVoltT	= AR_RW(hAR);

	pPara->CtrlPara.dwSAGCFG	= AR_RDW(hAR);
	pPara->CtrlPara.wOVLVL		= AR_RW(hAR);
	pPara->CtrlPara.wOILVL		= AR_RW(hAR);
	pPara->CtrlPara.wNVM2CFG	= AR_RW(hAR);
	pPara->CtrlPara.byWMSW		= AR_RB(hAR);
	pPara->CtrlPara.wADCCFG		= AR_RW(hAR);
	pPara->CtrlPara.byMODSEL	= AR_RB(hAR);
	pPara->CtrlPara.wPGACtrl	= AR_RW(hAR);
	pPara->CtrlPara.Sum	= AR_RDW(hAR);
	
	return TRUE;
}
BOOL AdjustParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
RN8302Para *pPara=(RN8302Para *)hPara;
BYTE byI,byJ;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 110)
		return FALSE;
	for(byJ=0;byJ<3;byJ++)
		pPara->AdjustPara.PGain[byJ]	= AR_RW(hAR);
	for(byJ=0;byJ<3;byJ++)
		pPara->AdjustPara.QGain[byJ]	= AR_RW(hAR);
	for(byJ=0;byJ<3;byJ++)
		pPara->AdjustPara.SGain[byJ]	= AR_RW(hAR);
	
	for(byI=0;byI<3;byI++)
		for(byJ=0;byJ<3;byJ++)
			pPara->AdjustPara.PhsReg[byI][byJ]	= AR_RDW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.UGain[byI]	= AR_RW(hAR);
	for(byI=0;byI<4;byI++)
		pPara->AdjustPara.IGain[byI]	= AR_RW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.PSHI[byI]	= AR_RDW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.Poffset[byI]	= AR_RW(hAR);
	for(byI=0;byI<4;byI++)
		pPara->AdjustPara.Ioffset[byI]	= AR_RW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.CToffset[byI]	= AR_RDW(hAR);
	pPara->AdjustPara.Sum				= AR_RDW(hAR);
	return TRUE;
}


void Write8302ParaFile(RN8302Para *p8302Para)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/PARA8302.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= p8302Para;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/PARA8302.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= p8302Para;
	ParaWrite(&PW);
}
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
BOOL AreaParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
T7022Para *pPara=(T7022Para *)hPara;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 4)
		return FALSE;
	pPara->AreaPara.AreaSet	= AR_RW(hAR);
	pPara->AreaPara.Sum		= AR_RW(hAR);
	return TRUE;
}

BOOL CtrlParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
T7022Para *pPara=(T7022Para *)hPara;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 22)
		return FALSE;

	pPara->CtrlPara.wModeCfg	= AR_RW(hAR);
	pPara->CtrlPara.wEMUCfg		= AR_RW(hAR);
	pPara->CtrlPara.wModuleCfg	= AR_RW(hAR);
	pPara->CtrlPara.wPGACtrl	= AR_RW(hAR);
	pPara->CtrlPara.wHFConst	= AR_RW(hAR);
	pPara->CtrlPara.wIStartup	= AR_RW(hAR);
	pPara->CtrlPara.wPstart		= AR_RW(hAR);
	pPara->CtrlPara.wFailVoltage= AR_RW(hAR);
	pPara->CtrlPara.wPinCtrl	= AR_RW(hAR);
	pPara->CtrlPara.wHFDouble	= AR_RW(hAR);
	pPara->CtrlPara.Sum	= AR_RW(hAR);
	
	return TRUE;
}

BOOL AdjustParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
T7022Para *pPara=(T7022Para *)hPara;
BYTE byI,byJ;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 58)
		return FALSE;
	for(byJ=0;byJ<3;byJ++)
		pPara->AdjustPara.PGain[byJ]	= AR_RW(hAR);
	for(byJ=0;byJ<3;byJ++)
		pPara->AdjustPara.QGain[byJ]	= AR_RW(hAR);
	for(byJ=0;byJ<3;byJ++)
		pPara->AdjustPara.SGain[byJ]	= AR_RW(hAR);
	
	for(byI=0;byI<3;byI++)
		for(byJ=0;byJ<2;byJ++)
			pPara->AdjustPara.PhsReg[byI][byJ]	= AR_RW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.UGain[byI]	= AR_RW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.IGain[byI]	= AR_RW(hAR);
	for(byI=0;byI<3;byI++)
		pPara->AdjustPara.Poffset[byI]	= AR_RW(hAR);
	pPara->AdjustPara.Q_Phscal			= AR_RW(hAR);
	pPara->AdjustPara.wGainADC7			= AR_RW(hAR);
	pPara->AdjustPara.wLineGain			= AR_RW(hAR);
	pPara->AdjustPara.wAllGain			= AR_RW(hAR);
	pPara->AdjustPara.Sum				= AR_RW(hAR);
	return TRUE;
}


void Write7022ParaFile(T7022Para *p7022Para)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/PARA7022.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= p7022Para;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/PARA7022.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= p7022Para;
	ParaWrite(&PW);
}
#endif//..#if(MJC_TYPE==MJC_TYPE_RN8302)

BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType) {
	case 1:		return AreaParaWrite(hAR,hPara,hDH);
	case 2:		return CtrlParaWrite(hAR,hPara,hDH);
	case 3:		return AdjustParaWrite(hAR,hPara,hDH);
	default:	break;
	}
	return TRUE;
}


BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1:case 2:case 3:	pDH->wNum = 1;	break;
	default:	pDH->wNum = 0;				break;
	}
	return TRUE;
}

#if(MJC_TYPE==MJC_TYPE_RN8302)
BOOL AreaParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
RN8302Para *pPara=(RN8302Para *)hPara;

	AR_WW(hAR,16);
	AR_WW(hAR,pPara->AreaPara.wPRTH1LSet); 
	AR_WW(hAR,pPara->AreaPara.wPRTH1HSet); 
	AR_WW(hAR,pPara->AreaPara.wPRTH2LSet); 
	AR_WW(hAR,pPara->AreaPara.wPRTH2HSet); 
	AR_WW(hAR,pPara->AreaPara.wIRegion3LSet); 
	AR_WW(hAR,pPara->AreaPara.wIRegion3HSet); 
	AR_WDW(hAR,pPara->AreaPara.Sum);
	return TRUE;
}

BOOL CtrlParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
RN8302Para *pPara=(RN8302Para *)hPara;

	AR_WW(hAR,45);

	AR_WDW(hAR,pPara->CtrlPara.dwCfCfg);
	AR_WDW(hAR,pPara->CtrlPara.dwEmuCfg);
	AR_WDW(hAR,pPara->CtrlPara.dwEmuCon);
	AR_WB(hAR,pPara->CtrlPara.byWsaveCon);
	AR_WW(hAR,pPara->CtrlPara.wEMMIE);
	AR_WW(hAR,pPara->CtrlPara.wHFConst1);
	AR_WW(hAR,pPara->CtrlPara.wHFConst2);
	AR_WW(hAR,pPara->CtrlPara.wIStart_PS);
	AR_WW(hAR,pPara->CtrlPara.wZXOT);
	AR_WW(hAR,pPara->CtrlPara.wLostVoltT);
	AR_WDW(hAR,pPara->CtrlPara.dwSAGCFG);

	AR_WW(hAR,pPara->CtrlPara.wOVLVL);
	AR_WW(hAR,pPara->CtrlPara.wOILVL);
	AR_WW(hAR,pPara->CtrlPara.wNVM2CFG);
	AR_WB(hAR,pPara->CtrlPara.byWMSW);
	AR_WW(hAR,pPara->CtrlPara.wADCCFG);
	AR_WB(hAR,pPara->CtrlPara.byMODSEL);
	AR_WW(hAR,pPara->CtrlPara.wPGACtrl);
	AR_WDW(hAR,pPara->CtrlPara.Sum);
	return TRUE;
}
BOOL AdjustParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
RN8302Para *pPara=(RN8302Para *)hPara;
BYTE byI,byJ;

	AR_WW(hAR,110);
	for(byJ=0;byJ<3;byJ++)
		AR_WW(hAR,pPara->AdjustPara.PGain[byJ]);
	for(byJ=0;byJ<3;byJ++)
		AR_WW(hAR,pPara->AdjustPara.QGain[byJ]);
	for(byJ=0;byJ<3;byJ++)
		AR_WW(hAR,pPara->AdjustPara.SGain[byJ]);
	for(byI=0;byI<3;byI++)
		for(byJ=0;byJ<3;byJ++)
			AR_WDW(hAR,pPara->AdjustPara.PhsReg[byI][byJ]);
	for(byI=0;byI<3;byI++)
		AR_WW(hAR,pPara->AdjustPara.UGain[byI]);
	for(byI=0;byI<4;byI++)
		AR_WW(hAR,pPara->AdjustPara.IGain[byI]);
	for(byI=0;byI<3;byI++)
		AR_WDW(hAR,pPara->AdjustPara.PSHI[byI]);
	for(byI=0;byI<3;byI++)
		AR_WW(hAR,pPara->AdjustPara.Poffset[byI]);	
	for(byI=0;byI<4;byI++)
		AR_WW(hAR,pPara->AdjustPara.Ioffset[byI]);	
	for(byI=0;byI<3;byI++)
		AR_WDW(hAR,pPara->AdjustPara.CToffset[byI]);	
	AR_WDW(hAR,pPara->AdjustPara.Sum);
	return TRUE;
}

DWORD MakeParaCheckSum(BYTE *pBuf,WORD wSize)
{
WORD wI;
DWORD dwSum=0xDF6203;

	for(wI=0;wI<wSize;wI++)
	{
		dwSum	+= pBuf[wI];
	}
	return dwSum;
}

WORD Check8302Para(RN8302Para *pPara)
{
WORD dwRc=0;
DWORD dwSum;

	dwSum	= MakeParaCheckSum((BYTE*)&pPara->AreaPara,(WORD)(sizeof(TAreaPara)-4));
//..	Trace("1dwSum=%x,Sum=%x",dwSum,pPara->AreaPara.Sum);
	if(dwSum == pPara->AreaPara.Sum)
		dwRc	|= BIT0;
	dwSum	= MakeParaCheckSum((BYTE*)&pPara->CtrlPara,(WORD)(sizeof(TCtrlPara)-4));
//..	Trace("2dwSum=%x,Sum=%x",dwSum,pPara->CtrlPara.Sum);
	if(dwSum == pPara->CtrlPara.Sum)
		dwRc	|= BIT1;
	dwSum	= MakeParaCheckSum((BYTE*)&pPara->AdjustPara,(WORD)(sizeof(TAdjustPara)-4));
//..	Trace("3dwSum=%x,Sum=%x",dwSum,pPara->AdjustPara.Sum);
	if(dwSum == pPara->AdjustPara.Sum)
		dwRc	|= BIT2;
	return dwRc;
}
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
BOOL AreaParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
T7022Para *pPara=(T7022Para *)hPara;

	AR_WW(hAR,4);
	AR_WW(hAR,pPara->AreaPara.AreaSet);
	AR_WW(hAR,pPara->AreaPara.Sum);
	return TRUE;
}


BOOL CtrlParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
T7022Para *pPara=(T7022Para *)hPara;

	AR_WW(hAR,22);
	
	AR_WW(hAR,pPara->CtrlPara.wModeCfg);
	AR_WW(hAR,pPara->CtrlPara.wEMUCfg);
	AR_WW(hAR,pPara->CtrlPara.wModuleCfg);
	AR_WW(hAR,pPara->CtrlPara.wPGACtrl);
	AR_WW(hAR,pPara->CtrlPara.wHFConst);
	AR_WW(hAR,pPara->CtrlPara.wIStartup);
	AR_WW(hAR,pPara->CtrlPara.wPstart);
	AR_WW(hAR,pPara->CtrlPara.wFailVoltage);
	AR_WW(hAR,pPara->CtrlPara.wPinCtrl);
	AR_WW(hAR,pPara->CtrlPara.wHFDouble);
	AR_WW(hAR,pPara->CtrlPara.Sum);

	return TRUE;
}

BOOL AdjustParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
T7022Para *pPara=(T7022Para *)hPara;
BYTE byI,byJ;

	AR_WW(hAR,58);
	for(byJ=0;byJ<3;byJ++)
		AR_WW(hAR,pPara->AdjustPara.PGain[byJ]);
	for(byJ=0;byJ<3;byJ++)
		AR_WW(hAR,pPara->AdjustPara.QGain[byJ]);
	for(byJ=0;byJ<3;byJ++)
		AR_WW(hAR,pPara->AdjustPara.SGain[byJ]);
	
	for(byI=0;byI<3;byI++)
		for(byJ=0;byJ<2;byJ++)
			AR_WW(hAR,pPara->AdjustPara.PhsReg[byI][byJ]);
	for(byI=0;byI<3;byI++)
		AR_WW(hAR,pPara->AdjustPara.UGain[byI]);
	for(byI=0;byI<3;byI++)
		AR_WW(hAR,pPara->AdjustPara.IGain[byI]);
	for(byI=0;byI<3;byI++)
		AR_WW(hAR,pPara->AdjustPara.Poffset[byI]);	
	AR_WW(hAR,pPara->AdjustPara.Q_Phscal);
	AR_WW(hAR,pPara->AdjustPara.wGainADC7);
	AR_WW(hAR,pPara->AdjustPara.wLineGain);
	AR_WW(hAR,pPara->AdjustPara.wAllGain);
	AR_WW(hAR,pPara->AdjustPara.Sum);
	return TRUE;
}

WORD MakeParaCheckSum(BYTE *pBuf,WORD wSize)
{
WORD wI;
WORD wSum=0x6203;

	for(wI=0;wI<wSize;wI++)
	{
		wSum	+= pBuf[wI];
	}
	return wSum;
}

WORD Check7022Para(T7022Para *pPara)
{
WORD dwRc=0,dwSum;

	dwSum	= MakeParaCheckSum((BYTE*)&pPara->AreaPara,(WORD)(sizeof(TAreaPara)-2));
	if(dwSum == pPara->AreaPara.Sum)
		dwRc	|= BIT0;
	dwSum	= MakeParaCheckSum((BYTE*)&pPara->CtrlPara,(WORD)(sizeof(TCtrlPara)-2));
	if(dwSum == pPara->CtrlPara.Sum)
		dwRc	|= BIT1;
	dwSum	= MakeParaCheckSum((BYTE*)&pPara->AdjustPara,(WORD)(sizeof(TAdjustPara)-2));
	if(dwSum == pPara->AdjustPara.Sum)
		dwRc	|= BIT2;
	return dwRc;
}
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)
void JCSetPara(WORD wMPNo)
{
	TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
	CHECKPTR0(pCfgEx);
#if(MUSER == MAR_SHAN_DONG)
	pCfgEx->wV_Rated = 22000;//额定电压
	pCfgEx->wV_MaxHg = (WORD)(pCfgEx->wV_Rated*(1+0.07));//电压合格上限
	pCfgEx->wV_MinHg = (WORD)(pCfgEx->wV_Rated*(1-0.1));//电压合格下限
	pCfgEx->wV_DXOn  = (WORD)(pCfgEx->wV_Rated*(1-0.4));//断相门限电压
#elif(MUSER == MAR_HU_BEI) //zhj 2014.6.6
	pCfgEx->wPT = 1;//电压变比
	pCfgEx->wCT = 1;//电流变比
	pCfgEx->wV_Rated = 22000;//额定电压
	pCfgEx->dwI_Rated_CON = 1500;//额定电流
	pCfgEx->dwW_Rated =(DWORD)((pCfgEx->wV_Rated * pCfgEx->dwI_Rated_CON)/10000);
	pCfgEx->byConnectMode = 0x02;//接线方式三相四线
	pCfgEx->wV_MaxHg = (WORD)(pCfgEx->wV_Rated*(1+0.07));//电压合格上限
	pCfgEx->wV_MinHg = (WORD)(pCfgEx->wV_Rated*(1-0.1));//电压合格下限
	pCfgEx->wV_DXOn  = (WORD)(pCfgEx->wV_Rated*(1-0.4));//断相门限电压
	pCfgEx->wV_Over  = (WORD)(pCfgEx->wV_Rated*(1+0.2));//过压门限值
	pCfgEx->byVOver_Min = 1;//电压越限持续时间
	pCfgEx->wVOver_ResPer = 300;//越限回复系数
	pCfgEx->wV_Lack =(WORD)(pCfgEx->wV_Rated*(1-0.2));//欠压门限
	pCfgEx->byVLack_Min = 1;//欠压持续时间
	pCfgEx->wVLack_ResPer = 300;//欠压恢复系数
	pCfgEx->wI_Over = 6000;
	pCfgEx->byIOver2_Min = 1;
	pCfgEx->wIOver2_ResPer = 300;
	pCfgEx->wI_Rated = 5000;//额定电流门限
	pCfgEx->byIOver_Min = 5;//额定电流门限越限持续时间
	pCfgEx->wIOver_ResPer=300;//额定电流恢复系数
	pCfgEx->nPowerApparent_Max = (int)((pCfgEx->dwW_Rated*(1+0.2)));//视在功率上上限
	pCfgEx->byPAppOver2_Min = 5;//视在功率越上上限持续时间
	pCfgEx->wPAppOver2_ResPer = 500;//视在功率越上上限恢复系数
	pCfgEx->nPowerApparent_Rated = (int)((pCfgEx->dwW_Rated *(1+0.2)));//视在功率上限
	pCfgEx->byPAppOver_Min = 5;//视在功率越上限持续时间
	pCfgEx->wPAppOver_ResPer = 500;//视在功率越上限恢复系数
	pCfgEx->wPer_VUnbalOn = 1000;//三项电压不平衡限值10%
	pCfgEx->byVUnbal_Min = 5;//三项电压不平衡限值越限持续时间
	pCfgEx->wVUnbal_ResPer = 500;//三项电压不平衡限值越限恢复系数
	pCfgEx->wPer_IUnbalOn = 2000;//三项电流不平衡限值20%
	pCfgEx->byIUnbal_Min  = 5;//三项电流不平衡限值越限持续时间
	pCfgEx->wIUnbal_ResPer = 500;//三项电流不平衡限值越限恢复系数
	pCfgEx->byMin_Sy = 5;//连续失压时间限值	
#elif(MUSER == MAR_HE_NAN) //zhj 2014.6.12
	pCfgEx->wPer_Factor1 = 8500;
	pCfgEx->wPer_Factor2 = 9500;
#endif
}

BOOL AddDefaultJCMP( void )
{
TMetCfg Cfg;
TMP *pMP;
WORD wMPNo=MP_STARTNO;

	if (0xFFFF!=GetJCMPNo())
	{//已有交采
		return FALSE;
	}
	memset(&Cfg,0,sizeof(TMetCfg));
#if(MD_GB2008)	
	wMPNo = No2IdleMPNo(0,MP_SAMPLE);
	if (wMPNo==0xFFFF)
	{//无空余测量点
		return FALSE;
	}
#endif
	Cfg.wNo		=	GetMetIdleNo(wMPNo);	
	Cfg.wDrvID	= 0; //zhj 2014.6.6
	Cfg.byDrvInd = 10; //zhj 2014.6.6
	Cfg.byUserType = 0x60;//sj 2011.8.16
	Cfg.byBits_Int = 6;
	Cfg.byBits_Dec = 2;
	Cfg.byFvNum = 4;
	Cfg.dwBaud = 2400;
	Cfg.byDrvInd = 0x0B;//其他规约
	Cfg.byBits_Int = 0x30;//其他
	pMP	= pGetMP(wMPNo);
	pMP->Cfg.Met.wNo	= Cfg.wNo;	
	pMP->byValid	= 1;

	sys_AddMP(wMPNo,MP_SAMPLE,&Cfg);
	JCSetPara (wMPNo);
	return TRUE;
}

#if(MJC_TYPE==MJC_TYPE_RN8302)
static void InitJCCfg2(void)
{
RN8302ParaEx Para8302Ex;
DWORD dwSum=0x6203;
BYTE byFlag=0;

	memset(&Para8302Ex,0,sizeof(RN8302ParaEx));
	eepromRead(EEPROM_JC8302EX,sizeof(RN8302ParaEx),(BYTE*)&Para8302Ex);
	if(Para8302Ex.dwPulseConst != PULSE_CONST)
	{
		byFlag	|= BIT0;
		Para8302Ex.dwPulseConst = PULSE_CONST;
	}
	else
		dwSum	+= Para8302Ex.dwPulseConst;
	if(Para8302Ex.dwRatingI != RATING_I)
	{
		byFlag	|= BIT1;
		Para8302Ex.dwRatingI	= RATING_I;
	}
	else
		dwSum	+= Para8302Ex.dwRatingI;
	if(Para8302Ex.dwStartPower != START_POWER)
	{
		byFlag	|= BIT2;
		Para8302Ex.dwStartPower = START_POWER;
	}
	else
		dwSum	+= Para8302Ex.dwStartPower;
	if(Para8302Ex.dwStdVolt != STD_VOL)
	{
		byFlag	|= BIT3;
		Para8302Ex.dwStdVolt	= STD_VOL;
	}
	else
		dwSum	+= Para8302Ex.dwStdVolt;
	if(Para8302Ex.dwWireType != MTP_JC)
	{
		byFlag	|= BIT4;
		Para8302Ex.dwWireType	= MTP_JC;
	}
	else
		dwSum	+= Para8302Ex.dwWireType;
	if(dwSum != Para8302Ex.dwSum)
	{
		byFlag	|= BIT5;
	}
	if(byFlag)
	{
		Para8302Ex.dwSum	= MTP_JC+STD_VOL+START_POWER+PULSE_CONST+RATING_I+0x6203;
		eepromWrite(EEPROM_JC8302EX,(BYTE*)&Para8302Ex,sizeof(RN8302ParaEx));
	}
}
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
static void InitJCCfg2(void)
{
T7022ParaEx Para7022Ex;
DWORD dwSum=0x6203;
BYTE byFlag=0;

	memset(&Para7022Ex,0,sizeof(T7022ParaEx));
	eepromRead(EEPROM_JC7022EX,sizeof(T7022ParaEx),(BYTE*)&Para7022Ex);
	if(Para7022Ex.dwPulseConst != PULSE_CONST)
	{
		byFlag	|= BIT0;
		Para7022Ex.dwPulseConst = PULSE_CONST;
	}
	else
		dwSum	+= Para7022Ex.dwPulseConst;
	if(Para7022Ex.dwRatingI != RATING_I)
	{
		byFlag	|= BIT1;
		Para7022Ex.dwRatingI	= RATING_I;
	}
	else
		dwSum	+= Para7022Ex.dwRatingI;
	if(Para7022Ex.dwStartPower != START_POWER)
	{
		byFlag	|= BIT2;
		Para7022Ex.dwStartPower = START_POWER;
	}
	else
		dwSum	+= Para7022Ex.dwStartPower;
	if(Para7022Ex.dwStdVolt != STD_VOL)
	{
		byFlag	|= BIT3;
		Para7022Ex.dwStdVolt	= STD_VOL;
	}
	else
		dwSum	+= Para7022Ex.dwStdVolt;
	if(Para7022Ex.dwWireType != MTP_JC)
	{
		byFlag	|= BIT4;
		Para7022Ex.dwWireType	= MTP_JC;
	}
	else
		dwSum	+= Para7022Ex.dwWireType;
	if(dwSum != Para7022Ex.dwSum)
	{
		byFlag	|= BIT5;
	}
	if(byFlag)
	{
		Para7022Ex.dwSum	= MTP_JC+STD_VOL+START_POWER+PULSE_CONST+RATING_I+0x6203;
		eepromWrite(EEPROM_JC7022EX,(BYTE*)&Para7022Ex,sizeof(T7022ParaEx));
	}
}
#endif//..#if(MJC_TYPE==MJC_TYPE_RN8302)
void InitJCCfg(void)
{
	InitJCCfg2();
	InitSamplePara();
	meterInit();
}
#endif