#ifndef _SAMPLE_H_
#define _SAMPLE_H_
//校准次数

#define ADJUST_TIMES		10
#define ANGLE_CUR_H			1473//1523//
#define ANGLE_CUR_L			2000//923
#if(MJC_TYPE==MJC_TYPE_RN8302)
#define ANGLE_CUR_LL		100//
#endif
#define GAIN_CUR_H			817//267//477mA
#define GAIN_CUR_L			777//237//437mA
//7022 参数定义开始
// CS5464数据转换时间 
//#define TIME_5460_CALC		1000

//#define CS_SAMPLECHIP		0
//#define NOP					0xff

//#define ACTIVE_PULS_DIRECT	0x10
//#define RACTIVE_PULS_DIRECT	0x20

#define POW31				(DWORD)0x80000000
#define POW30				(DWORD)0x40000000
#define POW29				(DWORD)0x20000000
#define POW28				(DWORD)0x10000000
#define POW27				(DWORD)0x08000000
#define POW26				(DWORD)0x04000000
#define POW25				(DWORD)0x02000000
#define POW24				(DWORD)0x01000000
#define POW23				(DWORD)0x00800000
#define POW22				(DWORD)0x00400000
#define POW21				(DWORD)0x00200000
#define POW20				(DWORD)0x00100000
#define POW19				(DWORD)0x00080000
#define POW18				(DWORD)0x00040000
#define POW17				(DWORD)0x00020000
#define POW16				(DWORD)0x00010000
#define POW15				(DWORD)0x00008000
#define POW14				(DWORD)0x00004000
#define POW13				(DWORD)0x00002000
#define POW12				(DWORD)0x00001000
#define POW11				(DWORD)0x00000800
#define POW10				(DWORD)0x00000400
#define POW09				(DWORD)0x00000200
#define POW08				(DWORD)0x00000100
#define POW07				(DWORD)0x00000080
#define POW06				(DWORD)0x00000040
#define POW05				(DWORD)0x00000020
#define POW04				(DWORD)0x00000010
#define POW03				(DWORD)0x00000008
#define POW02				(DWORD)0x00000004
#define POW01				(DWORD)0x00000002
#define POW00				(DWORD)0x00000001



#define TEN08				(DWORD)100000000
#define TEN07				(DWORD)10000000
#define TEN06				(DWORD)1000000
#define TEN05				(DWORD)100000
#define TEN04				(DWORD)10000
#define TEN03				(DWORD)1000
#define TEN02				(DWORD)100
#define TEN01				(DWORD)10
#define TEN00				(DWORD)1

#if(MJC_TYPE==MJC_TYPE_RN8302)
//////////////////////////////////////////////////////////////////////////////////////////
//配置和状态寄存器列表
//..EMM校表寄存器I
//..高频脉冲计数寄存器1
#define HFConst1	0x0100	
#define HFConst2	0x0101	

#define IStart_PS	0x0102	//..有功视在启动电流阈值寄存器
#define IStart_Q	0x0103	//..无功启动电流阈值寄存器
#define	LostVoltT	0x0104	//..失压阈值寄存器
#define	ZXOT		0x0105	//..过零阈值寄存器

//..相位分段校正电流阈值1、2上下限，电流阈值3上下限
#define	PRTH1L		0x0106	
#define PRTH1H		0x0107
#define PRTH2L		0x0108
#define PRTH2H		0x0109
#define IRegion3L	0x010A
#define IRegion3H	0x010B
//..采样通道U相位校正寄存器,采样通道I分段相位校正寄存器 A B C N 
#define PHSUA		0x010C
#define PHSUB		0x010D
#define PHSUC		0x010E
#define PHSIA		0x010F
#define PHSIB		0x0110
#define PHSIC		0x0111
#define PHSIN		0x0112
//..采样通道U通道增益，采样通道I通道增益 A B C N
#define GSUA		0x0113
#define GSUB		0x0114
#define GSUC		0x0115
#define GSIA		0x0116
#define GSIB		0x0117
#define GSIC		0x0118
#define GSIN		0x0119
//..采样通道U直流offset校正，采样通道I直流offset校正 A B C N
#define DCOS_UA		0x011A
#define DCOS_UB		0x011B
#define DCOS_UC		0x011C
#define DCOS_IA		0x011D
#define DCOS_IB		0x011E
#define DCOS_IC		0x011F
#define DCOS_IN		0x0120
//..电压有效值offset，电流有效值offset，A B C  零线电流1有效值offset
#define UA_OS		0x0121
#define UB_OS		0x0122
#define UC_OS		0x0123
#define IA_OS		0x0124
#define IB_OS		0x0125
#define IC_OS		0x0126
#define IN_OS		0x0127
//..有功功率，无功功率，视在功率增益A B C
#define GPA			0x0128
#define GPB			0x0129
#define GPC			0x012A
#define GQA			0x012B
#define GQB			0x012C
#define GQC			0x012D
#define GSA			0x012E
#define GSB			0x012F
#define GSC			0x0130 
//..有功、无功分段相位校正寄存器低段 A B C 
#define PA_PHSL		0x0131		
#define PB_PHSL		0x0132
#define PC_PHSL		0x0133
#define QA_PHSL		0x0134
#define QB_PHSL		0x0135
#define QC_PHSL		0x0136
//..有功功率 无功功率offset A B C 
#define PA_OS		0x0137
#define PB_OS		0x0138
#define PC_OS		0x0139
#define QA_OS		0x013A
#define QB_OS		0x013B
#define QC_OS		0x013C
//..基波电压有效值offset 基波电流有效值offset A B C
#define FUA_OS		0x013D
#define FUB_OS		0x013E
#define FUC_OS		0x013F
#define FIA_OS		0x0140
#define FIB_OS		0x0141
#define FIC_OS		0x0142
//..基波有功功率增益、基波无功功率增益、基波视在功率增益 A B C 
#define GFPA		0x0143
#define GFPB		0x0144
#define GFPC		0x0145
#define GFQA		0x0146
#define GFQB		0x0147
#define GFQC		0x0148
#define GFSA		0x0149
#define GFSB		0x014A
#define GFSC		0x014B
//..基波有功相位校正寄存器、基波无功相位校正寄存器 A B C 
#define FPA_PHS		0x014C
#define FPB_PHS		0x014D
#define FPC_PHS		0x014E
#define FQA_PHS		0x014F
#define FQB_PHS		0x0150
#define FQC_PHS		0x0151
//..基波有功功率offset 基波无功功率offset A B C 
#define FPA_OS		0x0152
#define FPB_OS		0x0153
#define FPC_OS		0x0154
#define FQA_OS		0x0155
#define FQB_OS		0x0156
#define FQC_OS		0x0157

#define SAGCFG		0x0158  //..电压暂降阈值配置
#define OVLVL		0x0159  //..过压阈值配置
#define OILVL		0x015A  //..过流阈值配置

#define IPDT_EN		0x015F	//..使能互感器二次侧开短路检测功能  ？？？？？？？  后加

//..EMM配置和状态寄存器
#define CFCFG		0x0160	//..cf引脚配置寄存器
#define EMUCFG		0x0161	//..EMU配置寄存器
#define EMUCON		0x0162	//..EMU控制寄存器
#define WSAVECON	0x0163	//..采样数据写缓存控制寄存器
#define EMMIE		0x0164    //..EMM终端允许寄存器，写保护
#define EMMIF		0x0165	//..EMM中断标志和状态寄存器
#define PQSign		0x0166	//..有功无功功率方向寄存器	
#define Noload		0x0167	//..牵动启动状态寄存器
#define IRegionS	0x0168	//..电流分区状态寄存器
#define PHASES		0x0169	//..相电压电流状态寄存器
#define CheckSum1	0x016A	//..EMM校表和配置寄存器校验和
//..NVM1配置和状态寄存器
#define NVM1CFG		0x0170	//..NVM1配置寄存器
#define NVM1IF		0x0171	//..NVM1状态寄存器

//..NVM2配置和状态寄存器
#define NVM2CFG		0x0172	//..NVM2配置寄存器
//..NVM2 比较器控制寄存器 IA IB IC
#define NVM2CMPA	0x0173	
#define NVM2CMPB	0x0174
#define NVM2CMPC	0x0175
#define NVM2IF		0x0176	//..全失压状态寄存器
//..系统配置寄存器
#define WREN		0x0180	//..写时能寄存器
#define WMSW		0x0181	//..工作模式切换寄存器
#define SOFTRST		0x0182	//..软件复位寄存器
#define ADCCFG		0x0183	//..ADC配置寄存器
#define MODSEL		0x0186	//..三相四线/三相三线模式选择寄存器
//..系统状态寄存器
#define SYSSR		0x018A	//..系统状态寄存器
#define CheckSum2	0x018B	//..nvm1 nvm2 系统配置寄存器校验和
#define R_Data		0x018C	//..上一次SPI读取的数据
#define W_Data		0x018D	//..上一次SPI写入的数据
#define LRBufAddr	0x018E	//..最后一次读波形缓存的地址
#define DeviceID	0x018F	//..RN8302 Device ID

//..EMM校表寄存器II
#define AUOTDC_EN	0x0191	//..直流offset 自动校正使能寄存器
#define IN_WaveEN	0x0194	//..IN波形缓存使能寄存器
//..有功、无功分段相位校正寄存器 中段 高段 A B C 
#define PA_PHSM		0x01B0	
#define PA_PHSH		0x01B1
#define PB_PHSM		0x01B2
#define PB_PHSH		0x01B3
#define PC_PHSM		0x01B4
#define PC_PHSH		0x01B5
#define QA_PHSM		0x01B6
#define QA_PHSH		0x01B7
#define QB_PHSM		0x01B8
#define QB_PHSH		0x01B9
#define QC_PHSM		0x01BA
#define QC_PHSH		0x01BB

////////////////////////////////////////////////////////////////////////////////////////////////
//..参数寄存器列表
//..全波计量参数寄存器
//..A B C 相电压采样数据 电流采样数据 零线电流采样数据
#define UAWAV	0x0000
#define	UBWAV	0x0001
#define	UCWAV	0x0002
#define	IAWAV	0x0003
#define	IBWAV	0x0004
#define	ICWAV	0x0005
#define	INWAV	0x0006 
//..A B C 电压有效值 电流有效值 电压矢量和有效值 零线电流有效值 电流矢量和有效值
#define U_A		0x0007
#define	U_B		0x0008
#define	U_C		0x0009
#define	USUM	0x000A
#define	I_A		0x000B
#define	I_B		0x000C
#define	I_C		0x000D
#define	I_N		0x000E

#define I_N2	0x000F //..互感器二次侧开短路检测有效值   ?????????????????????????????  内核得修改，，，，

#define ISUM	0x0010

//..NVM1 A B C 相电流有效值
#define	IA_NVM1	0x0011
#define	IB_NVM1	0x0012
#define	IC_NVM1	0x0013
//..A B C 相有功功率 无功功率 视在功率 合相有功功率 合相无功功率 RMS合相视在功率
#define P_A		0x0014
#define	P_B		0x0015
#define	P_C		0x0016
#define P_T		0x0017
#define Q_A		0x0018
#define	Q_B		0x0019
#define	Q_C		0x001A
#define	Q_T		0x001B
#define S_A		0x001C
#define S_B		0x001D
#define S_C		0x001E
#define STA		0x001F
//..A B C 相功率因数 RMS合相功率因数
#define PfA		0x0020
#define	PfB		0x0021
#define	PfC		0x0022
#define PfTA	0x0023
//.. A B C 相有功快速脉冲计数 无功快速脉冲计数 视在快速脉冲计数 合相有功快速脉冲计数 合相无功快速脉冲计数 RMS合相视在脉冲计数
#define PAFCnt	0x0024
#define PBFCnt	0x0025
#define PCFCnt	0x0026
#define PTFCnt	0x0027
#define QAFCnt	0x0028
#define	QBFCnt	0x0029
#define QCFCnt	0x002A
#define QTFCnt	0x002B
#define	SAFCnt	0x002C
#define	SBFCnt	0x002D
#define	SCFCnt	0x002E
#define STFACnt	0x002F
//..A B C 有功能量寄存器 和相有功能量寄存器
#define	EPA		0x0030
#define	EPB		0x0031
#define	EPC		0x0032
#define EPT		0x0033
//..A B C 正向有功能量寄存器 合相正向有功能量寄存器
#define PosEPA	0x0034
#define PosEPB	0x0035
#define PosEPC	0x0036
#define PosEPT	0x0037
//..A B C 反向有功能量寄存器 合相反向有功能量寄存器
#define	NegEPA	0x0038
#define	NegEPB	0x0039
#define	NegEPC	0x003A
#define NegEPT	0x003B
//..A B C 无功能量寄存器 和相无功能量寄存器
#define EQA		0x003C
#define EQB		0x003D
#define EQC		0x003E
#define EQT		0x003F
//..A B C 正向无功能量寄存器 和相正向无功能量寄存器
#define PosEQA	0x0040
#define PosEQB	0x0041
#define PosEQC	0x0042
#define	PosEQT	0x0043
//..A B C 反向无功能量寄存器 和相反向无功能量寄存器
#define NegEQA	0x0044
#define NegEQB	0x0045
#define NegEQC	0x0046
#define NegEQT	0x0047
//..A B C 视在能量寄存器 RSM和相视在能量寄存器
#define ESA		0x0048
#define ESB		0x0049
#define ESC		0x004A
#define ESTA	0x004B

#define STV		0x004C	//..PQS合相视在功率
#define PfTV	0x004D	//..PQS合相功率因数
#define STFVCnt	0x004E	//..PQS合相视在快速脉冲计数
#define ESTV	0x004F	//..PQS合相视在能量寄存器
//..基波谐波计量参数寄存器
#define YUA		0x0050
#define	YUB		0x0051
#define YUC		0x0052
#define YIA		0x0053
#define	YIB		0x0054
#define	YIC		0x0055
#define YIN		0x0056	
#define UFreq	0x0057
#define	FUA		0x0058
#define FUB		0x0059
#define FUC		0x005A
#define FIA		0x005B
#define FIB		0x005C
#define FIC		0x005D
#define FPA		0x005E
#define FPB		0x005F
#define FPC		0x0060
#define FPT		0x0061
#define FQA		0x0062
#define FQB		0x0063
#define FQC		0x0064
#define FQT		0x0065
#define FSA		0x0066
#define FSB		0x0067
#define FSC		0x0068
#define FSTA	0x0069
#define FPfA	0x006A
#define FPfB	0x006B
#define FPfC	0x006C
#define FPfTA	0x006D
#define FPAFCnt	0x006E
#define FPBFCnt	0x006F
#define FPCFCnt	0x0070
#define FPTFCnt	0x0071
#define FQAFCnt	0x0072
#define FQBFCnt	0x0073
#define FQCFCnt	0x0074
#define FQTFCnt	0x0075
#define FSAFCnt	0x0076
#define FSBFCnt	0x0077
#define FSCFCnt	0x0078
#define FSTAFCnt	0x0079
#define FEPA	0x007A
#define FEPB	0x007B
#define FEPC	0x007C
#define FEPT	0x007D
#define PosFEPA	0x007E
#define PosFEPB	0x007F
#define PosFEPC	0x0080
#define PosFEPT	0x0081
#define NegFEPA	0x0082
#define NegFEPB	0x0083
#define NegFEPC	0x0084
#define NegFEPT	0x0085
#define FEQA	0x0086
#define FEQB	0x0087
#define FEQC	0x0088
#define FEQT	0x0089
#define PosFEQA	0x008A
#define PosFEQB	0x008B
#define PosFEQC	0x008C
#define PosFEQT	0x008D
#define NegFEQA	0x008E
#define NegFEQB	0x008F
#define NegFEQC	0x0090
#define NegFEQT	0x0091
#define FESA	0x0092
#define FESB	0x0093
#define FESC	0x0094
#define FESTA	0x0095
#define HUA		0x0096
#define HUB		0x0097
#define HUC		0x0098
#define HIA		0x0099
#define HIB		0x009A
#define HIC		0x009B
#define FSTV	0x009C
#define FPfTV	0x009D
#define FSTVFCnt	0x009E
#define FESTV	0x009F
//..
#define CT_CHECK 0x00EF        //..???????????????????????????????????????????????? 后加，内核得修改

#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
//..7022E
//校表参数寄存器起始标志
#define	AdjustStarFlag		0x00
//模式相关控制
#define ModeCfg				0x01
//ADC增益配置
#define PGACtrl				0x02
//EMU单元配置
#define EMUCfg				0x03
//有功功率增益
#define PGainA				0x04
#define PGainB				0x05
#define PGainC				0x06
//无功功率增益
#define QGainA				0x07
#define QGainB				0x08
#define QGainC				0x09
//视在功率增益
#define SGainA				0x0A
#define SGainB				0x0B
#define SGainC				0x0C
//相位校正
#define PhSregApq0			0x0D
#define PhSregBpq0			0x0E
#define PhSregCpq0			0x0F
#define PhSregApq1			0x10
#define PhSregBpq1			0x11
#define PhSregCpq1			0x12
//有功功率offset校正
#define PoffsetA			0x13
#define PoffsetB			0x14
#define PoffsetC			0x15
//无功相位校正
#define QPhscal				0x16
//电压电流增益
#define UGainA				0x17
#define UGainB				0x18
#define UGainC				0x19
#define IGainA				0x1A
#define IGainB				0x1B
#define IGainC				0x1C
//启动电流阀值设置
#define IStartup			0x1D
//高频脉冲输出设置
#define HFConst				0x1E
//失压阀值设置
#define FailVoltage			0x1F
//第七路ADC输入信号增益
#define GainADC7			0x20
//无功功率offset校正
#define QoffsetA			0x21
#define QoffsetB			0x22
#define QoffsetC			0x23
//电压电流有效值offset校正
#define UaRmsoffse			0x24
#define UbRmsoffse			0x25
#define UcRmsoffse			0x26
#define IaRmsoffse			0x27
#define IbRmsoffse			0x28
#define IcRmsoffse			0x29
//电压电流通道ADC offset校正
#define UoffsetA			0x2A
#define UoffsetB			0x2B
#define UoffsetC			0x2C
#define IoffsetA			0x2D
#define IoffsetB			0x2E
#define IoffsetC			0x2F

//中断使能
#define EMUIE				0x30

//电路模块配置寄存器
#define ModuleCFG			0x31

//全通道增益，用于Vref的温度校正
#define AllGain				0x32

//脉冲常数加倍选择
#define HFDouble			0x33

//基波增益校正
#define LineGain			0x34

//数字pin上下拉电阻选择控制
#define PinCtrl				0x35

//启动功率设置寄存器
#define Pstart				0x36

//相位补偿区域设置寄存器
#define Iregion				0x37
//保留
#define Reserved1			0x38
#define Reserved2			0x39


//..7022C
/*
//相位补偿区域设置寄存器
#define	IRegion1			0x02
#define	IRegion2			0x03
#define	IRegion3			0x04
#define	IRegion4			0x05

//功率增益寄存器
#define	PGainA0				0x06
#define	PGainB0				0x07
#define	PGainC0				0x08
#define	PGainA1				0x09
#define	PGainB1				0x0a
#define	PGainC1				0x0b

//相角校准寄存器
#define	PhsRegA0			0x0c
#define	PhsRegA1			0x0d
#define	PhsRegA2			0x0e
#define	PhsRegA3			0x0f
#define	PhsRegA4			0x10

#define	PhsRegB0			0x11
#define	PhsRegB1			0x12
#define	PhsRegB2			0x13
#define	PhsRegB3			0x14
#define	PhsRegB4			0x15

#define	PhsRegC0			0x16
#define	PhsRegC1			0x17
#define	PhsRegC2			0x18
#define	PhsRegC3			0x19
#define	PhsRegC4			0x1a
//电压校准
#define	UGainA				0x1b
#define	UGainB				0x1c
#define	UGainC				0x1d
//比差补偿区域设置
#define	IReChg				0x1e
//启动电流
#define	IStartup			0x1f
//高频脉冲输出
#define	HFConst				0x20
//电流校准
#define	IGainA				0x26
#define	IGainB				0x27
#define	IGainC				0x28
//失压设置寄存器
#define	FailVoltage			0x29
//合相能量累加模式
#define	EAddMode			0x2a
//第7路ADC有效值校准
#define	GainADC7			0x2b
//温度/第7路ADC选择控制
#define	GCtrlT7ADC			0x2c
//基波测量使能
#define	EnLineFreq			0x2d
//电压夹角测量使能
#define	EnUAngle			0x2e
//基波电压功率输出选择
#define	SelectPQSU			0x2f
//电流相序检测使能
#define	EnDtIOrder			0x30
//基波功率校准
#define	LineFreqPG			0x31
//基波测量与谐波测量切换选择
#define	EnHarmonic			0x3c
//脉冲常数加倍选择
#define	HFDouble			0x3e
//电压通道ADC增益选择
#define	UADCPGA				0x3f
*/





//功率寄存器
#define	P_A					0x01
#define	P_B					0x02
#define	P_C					0x03
#define	PT					0x04
#define	QA					0x05
#define	QB					0x06
#define	QC					0x07
#define	QT					0x08
#define	SA					0x09
#define	SB					0x0a
#define	SC					0x0b
#define	ST					0x0c
//电压电流
#define	URMSA				0x0d
#define	URMSB				0x0e
#define	URMSC				0x0f
#define	IRMSA				0x10
#define	IRMSB				0x11
#define	IRMSC				0x12
//电流矢量和有效值
#define	IRMST				0x13
//功率因数
#define	PFA					0x14
#define	PFB					0x15
#define	PFC					0x16
#define	PFT					0x17
//电压和电流的夹角
#define	PGA					0x18
#define	PGB					0x19
#define	PGC					0x1a
#define	PGT					0x1b
//频率
#define	FREQ				0x1c
//电能寄存器的工作状态
#define	EFlag				0x1D
//有功 无功电能
#define EPA					0x1E
#define EPB					0x1F
#define EPC					0x20
#define EPT					0x21
#define EQA					0x22
#define EQB					0x23
#define EQC					0x24
#define EQT					0x25

//..电压之间夹角
#define	YUAUB				0x26
#define	YUAUC				0x27
#define	YUBUC				0x28
	
//第7路ADC的有效值
#define	RMSADC7				0x29
	
//温度
#define	TempD				0x2a
	
//电压矢量和有效值
#define	URMST				0x2b
	
//断相 相序 SIG等标志寄存器
#define	SFlag				0x2c

//通讯数据备份寄存器
#define	BckReg				0x2d
//通讯校验和寄存器
#define	ComChksum			0x2e

//..电压电流通道ADC采样数据
#define Sample_IA			0x2f
#define Sample_IB			0x30
#define Sample_IC			0x31
#define Sample_UA			0x32
#define Sample_UB			0x33
#define Sample_UC			0x34

//..视在电能
#define ESA					0x35
#define ESB					0x36
#define ESC					0x37
#define EST					0x38

//..快速脉冲计数
#define FstCntA				0x39
#define FstCntB				0x3A
#define FstCntC				0x3B
#define FstCntT				0x3C
	
	
//有功和无功功率方向
#define	PFlag				0x3d
	
//校表校验寄存器
#define	ChkSum1				0x3e
	
//第7路ADC采样输出
#define	InstADC7			0x3f

//..基波有功功率
#define LinePA			0x40
#define LinePB			0x41
#define LinePC			0x42
#define LinePT			0x43

//..基波有功电能
#define	LineEPA			0x44
#define	LineEPB			0x45
#define	LineEPC			0x46
#define	LineEPT			0x47
//..基波电压电流有效值
#define LineUaRrms		0x48
#define LineUbRrms		0x49
#define LineUcRrms		0x4A
#define LineIaRrms		0x4B
#define LineIbRrms		0x4C
#define LineIcRrms		0x4D

//基波电能寄存器工作状态
//..7022E
#define	LEFlag				0x4E
//谐波寄存器
#define	WaveCommand			0xc0
#define	WaveAddress			0xc1
#define WaveDataCommand		0xC5
#define	WriteProtect		0xC9

#define	WaveFormRd			0x7e//测量数据
#define	WaveDatatmp			0x7f
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)

//电压通道增益倍数
#define ONE_TIMES_GAIN		1
#define TWO_TIMES_GAIN		2
#define FOUR_TIMES_GAIN		4
#define	EIGHT_TIMES_GAIN	8
#define SIXTEEN_TIMES_GAIN	16


//是否计算电压电流
#define PHASE_U_I  YES

#if(MJC_TYPE==MJC_TYPE_RN8302)
#define Fosc 8192000
//是否需要分段
#define MJC_RegionSet NO
//------------------------------------------------------------------------------
//														脉冲常数计算																		//
//------------------------------------------------------------------------------

//----------------------	--------------------------------------------------------
//	1.此处计算脉冲常数与硬件电路设计息息相关必须配合硬件电路配合
//------------------------------------------------------------------------------
//电压采样通道采样后所得的电压
#define SIMPLE_VOL			102		//..test
//..#define SIMPLE_VOL			220 //单位mv  220mv是在220V电压输入时测出来的，所以如果三相三线在未改变硬件前提下输入是100V时相应的SIMPLE_VOL也是要变化的，成线性正比关系。
//电流通道取样电压	
#if(MUSER == MAR_YI_TI_HUA)
#define SIMPLE_CURR			30//单位mv 额定电流1.5A时的取样，没变。
#else
#define SIMPLE_CURR			35.2//单位mv 额定电流1.5A时的取样，没变。
#endif

//..Un=220V Ib=1.5A 时电压寄存器标准值 Ur = INT[(Vu/800)*POW27],则如果从寄存器里读到Urr值反推有效值Unn 为 Unn/Un =Urr/Ur
//..因此 Unn = Urr*Un/Ur = Urr*Un/(INT[(Vu/800)*POW27])  = Urr *((800*220)/(POW27*SIMPLE_VOL))  =Urr *Krmsxu
//..同理 Inn =Irr * Krmsxi
//..注意这里的 220与SIMPLE_VOL  1.5与SIMPLE_CURR 的关系 即使换成110v  57v 也是从这个关系反推过去的。
#define Ur (DWORD)(((double)SIMPLE_VOL/800)*POW27)	//..  即220V时  17112760  0x01051EB8
#define Ir (DWORD)(((double)SIMPLE_CURR/800)*POW27)  //..  即1.5A时  11744051  0x00B33333
//.. Pr =Ur*Ir /POW23
#define Pr     (DWORD)((((float)SIMPLE_VOL/800)*POW27)*(((float)SIMPLE_CURR/800)*POW27)/POW23)
//..Pr 23957864  0x016D9168
#define Krmsxu ((float)(800*220)/((float)POW27*SIMPLE_VOL))
//..Krmsxu 0.00001285590377508425
#define Krmsxi ((float)(800*1.5)/((float)POW27*SIMPLE_CURR))
//..Krmsxi 0.0000001277242388044085
//..根据Un=220 Ib =1.5A 功率Pn =220*1.5 Pr =Ur*Ir   Pnn/Pn = Prr/Pr ----> Pnn = Prr *Pn/Pr Kpx = Pn/Pr  
#define Kpx (float)(220*1.5)/((((float)SIMPLE_VOL/800)*POW27)*(((float)SIMPLE_CURR/800)*POW27)/POW23)
//..Kpx 0.0000137741826161617
#define PULSE_RATE_REG    (DWORD)((float)((Pr)*3.6*TEN06*Fosc)/(float)(32*PULSE_CONST*220*1.5*POW31))
//..
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
//------------------------------------------------------------------------------
//														脉冲常数计算																		//
//------------------------------------------------------------------------------

//----------------------	--------------------------------------------------------
//	1.此处计算脉冲常数与硬件电路设计息息相关必须配合硬件电路配合
//------------------------------------------------------------------------------
//电压采样通道采样后所得的电压
#define SIMPLE_VOL			103.333		//..test

//..#define SIMPLE_VOL			220 //单位mv  220mv是在220V电压输入时测出来的，所以如果三相三线在未改变硬件前提下输入是100V时相应的SIMPLE_VOL也是要变化的，成线性正比关系。
//电流通道取样电压		
#define SIMPLE_CURR			50.7//单位mv 额定电流1.5A时的取样，没变。

#define N_RATE	((SIMPLE_CURR*60)/(STD_CURR*50))      //？？？？？？..额定电流Ib取样为50mv时 N=60/Ib  25mv时 N=30/Ib


//#define PULSE_RATE_REG		(DWORD)(((float)2418.647*VOL_CHANNEL_GAIN*SIMPLE_VOL*SIMPLE_CURR)/((float)STD_VOL*STD_CURR*PULSE_CONST))
//..#define PULSE_RATE_REG		(DWORD)(((float)2418.647*VOL_CHANNEL_GAIN*SIMPLE_VOL*SIMPLE_CURR)/((float)220*STD_CURR*PULSE_CONST))
//注意这里的220和STD_VOL的关系 当输入电压为220V(三相四线)时STD_VOL=220，当输入为100V(三相三线)时STD_VOL=100，此时SIMPLE_VOL为100*(100/200),即正比关系
//end 7022参数结束
//区域参数

//..2.592*10^10*G*G*Vu*Vi/(EC*Un*Ib)	
//..#define PULSE_RATE_REG		(DWORD)(((float)(2.592*TEN06*TEN04*1.163*1.163*CURR_CHANNEL_GAIN*VOL_CHANNEL_GAIN*SIMPLE_VOL*SIMPLE_CURR))/((float)(PULSE_CONST*220*STD_CURR*1000*1000)))

#define PULSE_RATE_REG		(DWORD)(((float)(35058.58848*CURR_CHANNEL_GAIN*VOL_CHANNEL_GAIN*SIMPLE_VOL*SIMPLE_CURR))/((float)(PULSE_CONST*STD_CURR*220)))
//..2.592*10^10/(HFconst*EC*2^23)   2^23 = 0x800000 = 8388608
//..#define K_RATE	(DWORD)(((float)(2.592*TEN06*TEN04))/((float)(PULSE_RATE_REG*PULSE_CONST)))	
//..#define K_RATE			((double)(19.389801*STD_CURR)/(double)(CURR_CHANNEL_GAIN*VOL_CHANNEL_GAIN*SIMPLE_VOL*SIMPLE_CURR))
#define K_RATE		((float)3089.904785/(float)((PULSE_RATE_REG)*PULSE_CONST))
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)

#if(MJC_TYPE==MJC_TYPE_RN8302)
//电压通道增益选择
//..#if(  MTP_JC== MJC_33  )	//根据测试，应该没必要选择8倍增益	
//..#define VOL_CHANNEL_GAIN	EIGHT_TIMES_GAIN
//..#else
//..测试时电压增益为1 电流增益为1
#define VOL_CHANNEL_GAIN	ONE_TIMES_GAIN
#define CURR_CHANNEL_GAIN	ONE_TIMES_GAIN
//..#endif
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
//电压通道增益选择
//..#if(  MTP_JC== MJC_33  )	//根据测试，应该没必要选择8倍增益	
//..#define VOL_CHANNEL_GAIN	EIGHT_TIMES_GAIN
//..#else
//..测试时电压增益为2 电流增益为2
#define VOL_CHANNEL_GAIN	TWO_TIMES_GAIN
#define CURR_CHANNEL_GAIN	ONE_TIMES_GAIN
//..#endif
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)

#if(!__arm)
#pragma pack(1)
#endif
#if(MJC_TYPE==MJC_TYPE_RN8302)
#define MAX_BUF 20  //..与内核交换数据最大值
typedef struct RN8302_data_t{
	WORD wReg; 
	DWORD  dwData;
}PACK pRN8302_data;
#endif
#if(MJC_TYPE==MJC_TYPE_RN8302)
//..8302结构体
typedef struct TAreaPara_t{
		WORD wPRTH1LSet;
		WORD wPRTH1HSet;
		WORD wPRTH2LSet;
		WORD wPRTH2HSet;
		WORD wIRegion3LSet;
		WORD wIRegion3HSet;
		DWORD Sum;
}PACK TAreaPara;

//芯片控制参数
typedef struct TCtrlPara_t{
		DWORD dwCfCfg;		//..cf引脚配置寄存器
		DWORD dwEmuCfg;		//..EMU配置寄存器
		DWORD dwEmuCon;		//..EMU控制寄存器
		BYTE  byWsaveCon;	//..采样数据写缓存控制寄存器
		WORD wEMMIE;	    //..EMM终端允许寄存器，写保护
		WORD wHFConst1;		//..高频脉冲计数器
		WORD wHFConst2;		//..高频脉冲计数器2

		WORD wIStart_PS;   //..有功视在启动电流阈值寄存器
		WORD wZXOT;			//..过零阈值寄存器
		WORD wLostVoltT;	//..失压阈值寄存器
		DWORD dwSAGCFG;     //..电压暂降阈值配置
		WORD wOVLVL;		//..过压阈值配置
		WORD wOILVL;		//..过流阈值配置

		WORD wNVM2CFG;		//..NVM2配置寄存器

		BYTE byWMSW;		//..工作模式切换寄存器
		WORD wADCCFG;		//..ADC配置寄存器
		BYTE byMODSEL;		//..三相四线、三相三相模式选择寄存器
		WORD wPGACtrl;
		DWORD Sum;
}PACK TCtrlPara;

typedef struct TAdjustPara_t{
	WORD PGain[3];	//分段的有功功率增益系数
	WORD QGain[3];	//分段的无功功率增益系数
	WORD SGain[3];	//分段的视在功率增益系数
	DWORD PhsReg[3][3];	//有功分段相位校正寄存器系数   高，中，低
	WORD UGain[3];		//电压增益系数   
	WORD IGain[4];		//电流增益系数  ，第七路ad有效值校准
	DWORD PSHI[3];		//采样通道I分段相位校正寄存器
	WORD Poffset[3];	//有功功率offset校正
	WORD Ioffset[4];	//电流offset校正
	DWORD CToffset[3];  //CToffset校正
	DWORD Sum;
}PACK TAdjustPara;

typedef struct RN8302Para_t{
	TAreaPara AreaPara;
	TCtrlPara CtrlPara;
	TAdjustPara AdjustPara;
}PACK RN8302Para;

typedef struct RN8302ParaEx_t{
	DWORD	dwPulseConst;//脉冲常数	
	DWORD	dwWireType;	//接线类型
	DWORD	dwStartPower;//启动功率
	DWORD	dwStdVolt;	//标准电压
	DWORD	dwRatingI;	//额定电流
	DWORD	dwSum;
}PACK RN8302ParaEx;
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
//..7022E
//一个相位区域设置（分为2段） 一个增益区域设置
typedef struct TAreaPara_t{
	WORD AreaSet;
	WORD Sum;
}PACK TAreaPara;

//芯片控制参数
typedef struct TCtrlPara_t{
	WORD wModeCfg;
	WORD wEMUCfg;
	WORD wModuleCfg;
	WORD wPGACtrl;
	WORD wHFConst;
	WORD wIStartup;
	WORD wPstart;
	WORD wFailVoltage;
	WORD wPinCtrl;
	WORD wHFDouble;	//脉冲常数加倍
	WORD Sum;
}PACK TCtrlPara;

typedef struct TAdjustPara_t{
	WORD PGain[3];	//分段的有功功率增益系数
	WORD QGain[3];	//分段的无功功率增益系数
	WORD SGain[3];	//分段的视在功率增益系数
	WORD PhsReg[3][2];	//分段的角度修正系数
	WORD UGain[3];		//电压增益系数
	WORD IGain[3];		//电流增益系数
	WORD Poffset[3];	//有功功率offset校正
	WORD Q_Phscal;		//无功相位校正
	WORD wGainADC7;		//第七路ad有效值校准
	WORD wLineGain;	//基波功率增益系数
	WORD wAllGain;	//全通道
	WORD Sum;
}PACK TAdjustPara;

typedef struct T7022Para_t{
	TAreaPara AreaPara;
	TCtrlPara CtrlPara;
	TAdjustPara AdjustPara;
}PACK T7022Para;
//7022c
/*
//四个相位区域设置（分为5段） 一个增益区域设置
typedef struct TAreaPara_t{
	DWORD AreaSet[5];
	DWORD Sum;
}PACK TAreaPara;

//芯片控制参数
typedef struct TCtrlPara_t{
	DWORD dwIStartup;
	DWORD dwHFConst;
	DWORD dwFailVoltage;
	DWORD dwEAddMode;
	DWORD dwGCtrlT7ADC;
	DWORD dwEnLineFreq;
	DWORD dwEnUAngle;
	DWORD dwSelecPQSU;
	DWORD dwEnDtIOrder;
	DWORD dwEnHarmonic;
	DWORD dwHFDouble;	//脉冲常数加倍
	DWORD dwUADCPGA;	//电压通道增益选择
	DWORD Sum;
}PACK TCtrlPara;

typedef struct TAdjustPara_t{
	DWORD PGain[2][3];	//分段的功率增益系数
	DWORD PhsReg[3][5];	//分段的角度修正系数
	DWORD UGain[3];		//电压增益系数
	DWORD IGain[3];		//电流增益系数
	DWORD dwGainADC7;	//第七路ad有效值校准
	DWORD dwLineFreqPG;	//基本功率增益系数
	DWORD Sum;
}PACK TAdjustPara;

typedef struct T7022Para_t{
	TAreaPara AreaPara;
	TCtrlPara CtrlPara;
	TAdjustPara AdjustPara;
}PACK T7022Para;
*/
typedef struct T7022ParaEx_t{
	DWORD	dwPulseConst;//脉冲常数	
	DWORD	dwWireType;	//接线类型
	DWORD	dwStartPower;//启动功率
	DWORD	dwStdVolt;	//标准电压
	DWORD	dwRatingI;	//额定电流
	DWORD	dwSum;
}PACK T7022ParaEx;
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)

#if(!__arm)
#pragma pack()
#endif
#define MAX_PARTIAL		21
#define MAX_ERROR		64

//系统标志字节，存放在Ram中
typedef struct TFlagByte_t{
	//电表运行状态字
	BYTE MeterStatus;
	//D0	抄表
	//		0 -- 自动
	//		1 -- 手动
	//D1	最大需量计算方式
	//		0 -- 滑差
	//		1 -- 区间
	//D2	电池电压
	//		0 -- 正常
	//		1 -- 反向
	//D4	有功电能方向 （功率）
	//		0 -- 正向
	//		1 -- 反向
	//D5	无功电能方向 （功率）
	//		0 -- 正向
	//		1 -- 反向
	//D7	相序
	//		0 -- 正常
	//		1 -- 逆相序
	//电网运行状态字
	BYTE ExtMeterStatus;
	//D0	电压逆相序
	//D1	电流逆相序
	//
	//
	//
	//
	//
	//
	BYTE ElectricNetStatus;
	//D0	0 -- 正常
	//		1 -- A相断相
	//D1	0 -- 正常
	//		1 -- B相断相
	//D2	0 -- 正常
	//		1 -- C相断相
	//D4	0 -- 正常
	//		1 -- A相过压，由OverVolValue控制
	//D5	0 -- 正常
	//		1 -- B相过压
	//D6	0 -- 正常
	//		1 -- C相过压
	//错误信息字（1-相应错误发生，0-无相应错误）
    BYTE ErrorStatus;
    //D0	非法数据
    //D1	数据标识错
    //D2	密码错误
    //D4	年时段数据
    //D5	日时段数据
    //D6	费率数据
    /////////////////////////////////
    //系统运行状态
    BYTE SysStatus;
    //D0	编程按钮状态
    //		0 -- 分
    //		1 -- 合
    //D1	负荷开关状态
    //		0 -- 分
    //		1 -- 合
    //D3-D2	时钟电池状态
    //		00 -- 状态1（满）
    //		01 -- 状态2（半满）(没有了)
    //		10 -- 状态3（半空）
    //		11 -- 状态4（空）
    //D5-D4	停电抄表电池状态
    //		00 -- 状态1（满）
    //		01 -- 状态2（半满）
    //		10 -- 状态3（半空）
    //		11 -- 状态4（空）
	BYTE NewFlagBits;
	//D0 -- 通讯状态	1：正在通讯
   	//D1 -- 功能显示1	1：有效	-- 需量周期结束标志
   	//D2 -- 功能显示2	1：有效
   	//D3 -- 功能显示3	1：有效
	//扩展状态
	WORD ExternStatus;
	//D0	1 -- A相失流
	//D1	1 -- B相失流
	//D2	1 -- C相失流
	//D3	1 -- A相电流不平衡
	//D4	1 -- B相电流不平衡
	//D5	1 -- C相电流不平衡
	//********************
	//D6 - 1 功率因数超过上限
	//D7 - 1 功率因数超过下限
    //*******************
	//电压合格率指示
	//当异常时，对应VolLow
	//D8 - 1  A相欠压
	//D9 - 1  B相欠压
	//D10- 1  C相欠压
	//当异常时，对应VolHigh
	//D11- 1  A相超压
	//D12- 1  B相超压
	//D13- 1  C相超压
    //扩展的系统状态
    WORD ExtSysStatus;
    //D0 -- 1 开始频率计算
    //D1 -- 1 等待频率计算结束
    //D2 -- 1
    //D3 -- 1
    //D4 -- 1 SPI已经初始化
    //D5 -- 1 有更改波特率且初始化的操作
    //D6 -- 1 负荷控制测试输出
    //D7 -- 1 A相失压	//VolZero
    //D8 -- 1 B相失压
    //D9 -- 1 C相失压
    //D10 - 1 告警输出
    //D11 - 1 切负荷输出
    //D12 - 1
    //D13 - 1 已经进行过广播校时
    //D14 - 1
    //D15 - 1
	WORD ExtSysStatus1;
	//D0 -- 1 有功A相负相
	//D1 -- 1 有功B相负相
	//D2 -- 1 有功C相负相
	//D3 -- 1 无功A相负相
	//D4 -- 1 无功B相负相
	//D5 -- 1 无功C相负相
    //D6 -- 1 5V电源电压正常（若不正常，则为低功耗状态）
    //D7 -- 1 采集芯片已经初始化
    //D8 -- 1 抄表唤醒（0-上电唤醒）
    //D9 -- 1 是否正在秒同步
    //D10 - 1 转存标志
    //D11 - 1
    //D12 - 1 为补偿时钟而唤醒
    //D13 - 1 红外唤醒
    //D14 - 1 开始正常采集数据（包括滤波时间）
    //D15 - 1 按键唤醒

    WORD ExtSysStatus2;
    //D0 -- 1 直流电压偏移整定
    //D1 -- 1 直流电流偏移整定
    //D2 -- 1 交流电压偏移整定
    //D3 -- 1 交流电流偏移整定
    //D4 -- 1 电压增益整定
    //D5 -- 1 电流增益整定
    //D6 -- 1 电压增益微调
    //D7 -- 1 相角整定
    //D8 -- 1 直流电压偏移整定过程中
    //D9 -- 1 直流电流偏移整定过程中
    //D10-- 1 交流电压偏移整定过程中
    //D11-- 1 交流电流偏移整定过程中
    //D12-- 1 电压增益整定过程中
    //D13-- 1 电流增益整定过程中
    //D14-- 1 电压增益微调过程中
    //D15-- 1 相角整定过程中

    WORD ExtSysStatus3;
    //D0 -- 1 有整定操作
    //D1 -- 1 A相相角整定过程中
    //D2 -- 1 B相相角整定过程中
    //D3 -- 1 C相相角整定过程中
    //D4 -- 1 RAM中负向无功电能（不是功率）方向为负（四象限无功计算，有相减操作）
    //D5 -- 1 单向表检测到负向有功（认为接线错误）
    //D6 -- 1 A相过流
    //D7 -- 1 B相过流
    //D8 -- 1 C相过流
    //D9 -- 1 当前无功电能方向（不是瞬时功率方向，受四象限影响）为负，（为脉冲输出准备）
    //D10 - 1 当前无功符号已经计算完成，可以发送脉冲。
    //D11 - 1 当天已经进行过广播校时
    //D12 - 1 A相电压在考核范围内 TestVolLow---TestVolHigh 2004-9-4 11:27
    //D13 - 1 B相电压在考核范围内 TestVolLow---TestVolHigh
    //D14 - 1 C相电压在考核范围内 TestVolLow---TestVolHigh

	//错误标识码
	BYTE ErrByte[(MAX_ERROR/8)];
    //以下以各个位为标识，例如标识0为ErrByte[0]的D0，标识9为ErrByte[1]的D1，注意，标识从0开始。
    //详细错误见Errmes.h

    WORD CurStatus;
    //D0 phase A 电流状态 1：低于失压电流门限
    //D1 phase B 电流状态 1：低于失压电流门限
    //D2 phase C 电流状态 1：低于失压电流门限

}TFlagByte;

//存储处理结果的结构，单相分析结果
typedef struct TCalcPartialInfo_t{
	//谐波含量，电压，伏特保留3位小数；电流，安培保留3位小数
	WORD PartialContent;
	//总谐波畸变率(THD)（千分之）
	WORD PartialAberrance;
	//谐波含有率（千分之）
	WORD PartialRate[MAX_PARTIAL];
	//谐波幅值，电压，伏特保留3位小数；电流，安培保留3位小数
	DWORD PartialExtent[MAX_PARTIAL];
	//谐波相角，单位：度，保留1位小数
	short PartialAngle[MAX_PARTIAL];
	
}TCalcPartialInfo;

//远动数据，存放在RAM中
typedef struct TRemoteData_t{
	DWORD U[3][MAX_PARTIAL];		//电压有效值，单位伏特，保留3位小数
	DWORD I[3][MAX_PARTIAL];		//电流有效值，单位安培，保留3位小数
	DWORD P[4][MAX_PARTIAL];		//有功功率值，包含各次谐波
	DWORD PP[4][MAX_PARTIAL];		//有功功率值，包含各次谐波,用于校表
	DWORD Q[4][MAX_PARTIAL];		//无功功率值，包含各次谐波
	DWORD QQ[4][MAX_PARTIAL];		//无功功率值，包含各次谐波,用于校表，未用
	DWORD S[4][MAX_PARTIAL];		//视在功率
	WORD  Cos[4][MAX_PARTIAL];		//功率因数
	WORD  PhaseU[3][MAX_PARTIAL];	//绝对相角，三个电压相角
	WORD  PhaseI[3][MAX_PARTIAL];	//绝对相角，三个电流，相角
	WORD  Freq;						//频率，单位赫兹，保留2位小数
	WORD  AverageCos;				//平均功率因数
	short Temperature;				//温度
	WORD VolNow;					//当前5V电压状态

	//6个通道的分析数据
	TCalcPartialInfo CalcPartialInfo[6];
	
	//基波
	//零序分量－电流、电压
	long ZSequence[2];
	//正序分量－电流、电压
	long PSequence[2];
	//负序分量－电流、电压
	long RSequence[2];
	long UAverage[3][3];
	long IAverage[3][3];
#if(MJC_TYPE==MJC_TYPE_RN8302)
	//..以下为ct检测用临时变量
	DWORD dwCTCheckCount;

	BYTE	CTCheckCh;				// 开短路检测通道选择
	BYTE	CTCheckStatus;			// 当前检测状态
	BYTE	CTAdjustOffset;			// OFFSET校正标志
	BYTE	CTStatus[3];			//..={0x55,0x55,0x55};  //..A B C 相
	BYTE	CTStatusCounts[3][5];	//..= {0};
//..WORD	TimeOutStamp;
	BYTE	nReadData;
	DWORD	XDataAverage;			// X值的平均值
	DWORD	YDataAverage;			// Y值的平均值
	DWORD	IDataAverage;			// 电流值平均值
	DWORD   CToffsetTmp[3];			// CT整定结果
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)
}TRemoteData;
#if(MJC_TYPE==MJC_TYPE_RN8302)
typedef enum _CTCheck_Flag_TypeDef{
	CTCheck_FLAG_IDLE			= 0x00,
	CTCheck_FLAG_YINIT			= 0x01,	
	CTCheck_FLAG_ReadYData		= 0x02,
	CTCheck_FLAG_Check			= 0x03
} CTCheck_Flag_TypeDef;   //CT开短路检测状态

typedef enum _CTCTAdjust_TypeDef{
	CTAdjust_FLAG_IDLE			= 0x00,	
	CTAdjust_FLAG_Star			= 0x01,	
	CTAdjust_FLAG_YINIT			= 0x02,	
	CTAdjust_FLAG_ReadYData		= 0x03,
	CTAdjust_FLAG_SaveData		= 0x04
} CTCTAdjust_TypeDef;   //CT自动校正OFFSET
#endif
//掉电丢失存储器中的公共数据库
typedef struct TRamDBase_t{
	TRemoteData RemoteData;			//远动数据
	TFlagByte FlagByte;				//标志字节
}TRamDBase;

#include "Harmonytask.h"

extern TRamDBase RamDBase;
//初始化交流采样芯片
void SavePara(BYTE byType);
void InitHarmony(void);
void InitSample(void);
void WriteRemoteData(void);
void Adjust(void);
#if(MJC_TYPE==MJC_TYPE_RN8302)
void UseDefaultPara(BYTE byType,RN8302Para *p8302Para);
void InitJCCfg(void);
BOOL AddDefaultJCMP( void );
WORD Check8302Para(RN8302Para *pPara);
void LoadParameter(void);
DWORD MakeParaCheckSum(BYTE *pBuf,WORD wSize);
#else //..#if(MJC_TYPE==MJC_TYPE_RN8302)
void UseDefaultPara(BYTE byType,T7022Para *p7022Para);
void InitJCCfg(void);
BOOL AddDefaultJCMP( void );
WORD Check7022Para(T7022Para *pPara);
void LoadParameter(void);
WORD MakeParaCheckSum(BYTE *pBuf,WORD wSize);
#endif//..#if(MJC_TYPE==MJC_TYPE_RN8302)
#endif
