///////////////////////////////////////////////////////////////
//	文 件 名 : ZbDef.h
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
// 2014.5.4 zhj 增加MSF_LAST_OPEN2、MSF_PWRLOS_TIMES、MSF_LAST_PWRLOS三个数据标识宏定义
//				将MAX_CIRCLE_TO_STUDY宏定义由250改为62*3用于安徽补62天数据的控制
///////////////////////////////////////////////////////////////
#ifndef _ZBDEF_H_
#define _ZBDEF_H_

typedef void  (*FV_DW)(DWORD,WORD);

//路由模块芯片类型
#define MCHIP_NULL			0		//未检测到
#define MCHIP_ES			1		//东软芯片
#define MCHIP_TC			2		//鼎信芯片
#define MCHIP_XC			3		//晓程芯片
#define MCHIP_RC			4		//瑞斯康芯片
#define MCHIP_MI			5		//弥亚微芯片
#define MCHIP_SS			6		//赛世特芯片
#define MCHIP_LM            7       //力合微芯片
#define MCHIP_RL            8       //锐拔无线
#define MCHIP_FC            9       //友讯达无线
#define MCHIP_SR            10      //桑锐无线
#define MCHIP_HR            11      //宏睿无线
#define MCHIP_MX            12      //麦希无线
#define MCHIP_SY            13      //沈阳无线
#define MCHIP_ZC            14      //中宸泓昌
#define MCHIP_UNKNOWN		0xFFFF	//未知芯片

//命令执行结果
#define MAT_INI		0
#define MAT_OK		1
#define MAT_NOASW	2
#define MAT_ERR		3

//抄读标志		
#define MOP_FAIL		0	//抄读失败跳过本节点
#define MOP_SUCC		1	//抄读成功跳过本节点
#define MOP_READ		2	//抄读本节点

//RuleID
#define MRULE_645_1997		1		
#define MRULE_645_2007		2

//状态
#define MST_RTCHK			0		//路由识别
#define MST_INIT			1		//初始化
#define MST_REST			2		//空闲
#define MST_WORK			3		//抄表
#define MST_STUDY			4		//学习
#define MST_ONOFF			5		//开关机

//初始化步骤
#define INISTEP_CHKMAINID		0	//校验主节点地址
#define INISTEP_CHKIDPARA		1	//查询从节点参数
#define INISTEP_SETPARA			2	//设置路由工作参数
#define INISTEP_READY			3	//就绪

//定时器ID
#define TMID_TRANSDELAY		101		//1分钟无转发命令恢复抄表
#define TMID_BROADCAST		102		//广播校时后延时恢复抄表
#define TMID_SEARCH			103		//广播启动搜表计时

//AFN
#define AFN00		0x00
#define AFN01		0x01
#define AFN02		0x02
#define AFN03		0x03
#define AFN04		0x04
#define AFN05		0x05
#define AFN06		0x06
#define AFN07		0x07
#define AFN08		0x08
#define AFN09		0x09
#define AFN10		0x10
#define AFN11		0x11
#define AFN12		0x12
#define AFN13		0x13
#define AFN14		0x14
#define AFN15		0x15
#define AFNF0		0xF0

//Fn
#define		F0		0
#define		F1		1
#define		F2		2
#define		F3		3
#define		F4		4
#define		F5		5
#define		F6		6
#define		F7		7
#define		F8		8
#define		F9		9

#define		F10		10
#define		F11		11
#define		F12		12
#define		F13		13
#define		F14		14
#define		F15		15
#define		F16		16
#define		F17		17
#define		F18		18
#define		F19		19

#define		F20		20
#define		F21		21
#define		F22		22
#define		F23		23
#define		F24		24
#define		F25		25
#define		F26		26
#define		F27		27
#define		F28		28
#define		F29		29

#define		F30		30
#define		F31		31
#define		F32		32
#define		F33		33
#define		F34		34
#define		F35		35
#define		F36		36
#define		F37		37
#define		F38		38
#define		F39		39

#define		F40		40
#define		F41		41
#define		F42		42
#define		F43		43
#define		F44		44
#define		F45		45
#define		F46		46
#define		F47		47
#define		F48		48
#define		F49		49

#define		F50		50
#define		F51		51
#define		F52		52
#define		F53		53
#define		F54		54
#define		F55		55
#define		F56		56
#define		F57		57
#define		F58		58
#define		F59		59

#define		F60		60
#define		F61		61
#define		F62		62
#define		F63		63
#define		F64		64
#define		F65		65
#define		F66		66
#define		F67		67
#define		F68		68
#define		F69		69

#define		F70		70
#define		F71		71
#define		F72		72
#define		F73		73
#define		F74		74
#define		F75		75
#define		F76		76
#define		F77		77
#define		F78		78
#define		F79		79

#define		F80		80
#define		F81		81
#define		F82		82
#define		F83		83
#define		F84		84
#define		F85		85
#define		F86		86
#define		F87		87
#define		F88		88
#define		F89		89

#define		F90		90
#define		F91		91
#define		F92		92
#define		F93		93
#define		F94		94
#define		F95		95
#define		F96		96
#define		F97		97
#define		F98		98
#define		F99		99

#define		F100	100
#define		F101	101
#define		F102	102
#define		F103	103
#define		F104	104
#define		F105	105
#define		F106	106
#define		F107	107
#define		F108	108
#define		F109	109

#define		F110	110
#define		F111	111
#define		F112	112
#define		F113	113
#define		F114	114
#define		F115	115
#define		F116	116
#define		F117	117
#define		F118	118
#define		F119	119

#define		F120	120
#define		F121	121
#define		F122	122
#define		F123	123
#define		F124	124
#define		F125	125
#define		F126	126
#define		F127	127
#define		F128	128
#define		F129	129

#define		F120	120
#define		F121	121
#define		F122	122
#define		F123	123
#define		F124	124
#define		F125	125
#define		F126	126
#define		F127	127
#define		F128	128
#define		F129	129

#define		F130	130
#define		F131	131
#define		F132	132
#define		F133	133
#define		F134	134
#define		F135	135
#define		F136	136
#define		F137	137
#define		F138	138
#define		F139	139

#define		F140	140
#define		F141	141
#define		F142	142
#define		F143	143
#define		F144	144
#define		F145	145
#define		F146	146
#define		F147	147
#define		F148	148
#define		F149	149

#define		F150	150
#define		F151	151
#define		F152	152
#define		F153	153
#define		F154	154
#define		F155	155
#define		F156	156
#define		F157	157
#define		F158	158
#define		F159	159

#define		F160	160
#define		F161	161
#define		F162	162
#define		F163	163
#define		F164	164
#define		F165	165
#define		F166	166
#define		F167	167
#define		F168	168
#define		F169	169

#define		F170	170
#define		F171	171
#define		F172	172
#define		F173	173
#define		F174	174
#define		F175	175
#define		F176	176
#define		F177	177
#define		F178	178
#define		F179	179

#define		F180	180
#define		F181	181
#define		F182	182
#define		F183	183
#define		F184	184
#define		F185	185
#define		F186	186
#define		F187	187
#define		F188	188
#define		F189	189

#define		F190	190
#define		F191	191
#define		F192	192
#define		F193	193
#define		F194	194
#define		F195	195
#define		F196	196
#define		F197	197
#define		F198	198
#define		F199	199

#define		F200	200
#define		F201	201
#define		F202	202
#define		F203	203
#define		F204	204
#define		F205	205
#define		F206	206
#define		F207	207
#define		F208	208
#define		F209	209

#define		F210	210
#define		F211	211
#define		F212	212
#define		F213	213
#define		F214	214
#define		F215	215
#define		F216	216
#define		F217	217
#define		F218	218
#define		F219	219

#define		F220	220
#define		F221	221
#define		F222	222
#define		F223	223
#define		F224	224
#define		F225	225
#define		F226	226
#define		F227	227
#define		F228	228
#define		F229	229

//数据标志
#define	MSF_DATE			0		//电表时间
#define	MSF_TIME			1		//电表时间
#define MSF_AP				2		//正向有功电能（带费率）
#define MSF_AR				3		//反向有功电能（带费率）
#define MSF_RP				4		//正向无功电能（带费率）
#define MSF_RR				5		//反向无功电能（带费率）
#define MSF_R1				6		//一象限无功电能（带费率）
#define MSF_R2				7		//二象限无功电能（带费率）
#define MSF_R3				8		//三象限无功电能（带费率）
#define MSF_R4				9		//四象限无功电能（带费率）

#define MSF_DAPTM			10		//日冻结时间
#define MSF_DAP				11		//日冻结正向有功电能（带费率）
#define MSF_DAR				12		//日冻结反向有功电能（带费率）
#define MSF_DRP				13		//日冻结正向无功电能（带费率）
#define MSF_DRR				14		//日冻结反向无功电能（带费率）
#define MSF_DR1				15		//日冻结一象限无功电能（带费率）
#define MSF_DR2				16		//日冻结二象限无功电能（带费率）
#define MSF_DR3				17		//日冻结三象限无功电能（带费率）
#define MSF_DR4				18		//日冻结四象限无功电能（带费率）
#define MSF_MAP				19		//上月正向有功电能（带费率）
#define MSF_MAR				20		//上月反向有功电能（带费率）
#define MSF_MRP				21		//上月正向无功电能（带费率）
#define MSF_MRR				22		//上月反向无功电能（带费率）
#define MSF_MR1				23		//上月一象限无功电能（带费率）
#define MSF_MR2				24		//上月二象限无功电能（带费率）
#define MSF_MR3				25		//上月三象限无功电能（带费率）
#define MSF_MR4				26		//上月四象限无功电能（带费率）
#define MSF_HAP				27		//小时冻结正向有功电能
#define MSF_XLAP			28		//正向有功需量（带费率）
#define MSF_XLAPTM			29		//正向有功需量时间
#define MSF_XLAR			30		//反向有功需量
#define MSF_XLARTM			31		//反向有功需量时间
#define MSF_XLRP			32		//正向无功需量
#define MSF_XLRPTM			33		//正向无功需量时间
#define MSF_XLRR			34		//反向无功需量
#define MSF_XLRRTM			35		//反向无功需量时间
#define MSF_DXLAP			36		//日冻结正向有功需量及发生时间
#define MSF_DXLAR			37		//日冻结反向有功需量及发生时间
#define MSF_DXLRP			38		//日冻结正向无功需量及发生时间
#define MSF_DXLRR			39		//日冻结反向无功需量及发生时间
#define MSF_MXLAP			40		//上月正向有功需量及发生时间
#define MSF_MXLAPTM			41		//上月正向有功需量及发生时间
#define MSF_MXLAR			42		//上月反向有功需量及发生时间
#define MSF_MXLARTM			43		//上月反向有功需量及发生时间
#define MSF_MXLRP			44		//上月正向无功需量及发生时间
#define MSF_MXLRPTM			45		//上月正向无功需量及发生时间
#define MSF_MXLRR			46		//上月反向无功需量及发生时间
#define MSF_MXLRRTM			47		//上月反向无功需量及发生时间
#define MSF_V				48		//三相电压数据块
#define MSF_VA				49		//A相电压
#define MSF_VB				50		//B相电压
#define MSF_VC				51		//C相电压
#define MSF_I				52		//三相电流数据块
#define MSF_IA				53		//A相电流数据块
#define MSF_IB				54		//B相电流数据块
#define MSF_IC				55		//C相电流数据块
#define MSF_P				56		//有功功率数据块
#define MSF_P0				57		//总有功功率
#define MSF_PA				58		//A相有功功率
#define MSF_PB				59		//B相有功功率
#define MSF_PC				60		//C相有功功率
#define MSF_Q				61		//无功功率数据块
#define MSF_Q0				62		//总无功功率
#define MSF_QA				63		//A相无功功率
#define MSF_QB				64		//B相无功功率
#define MSF_QC				65		//C相无功功率
#define MSF_PE				66		//功率因素数据块
#define MSF_PE0				67		//总功率因数
#define MSF_PEA				68		//A相功率因数
#define MSF_PEB				69		//B相功率因数
#define MSF_PEC				70		//C相功率因数
#define MSF_METSTS			71		//电表状态字
#define MSF_LAST_PWRON		72		//最近一次远程控制通电时间
#define MSF_LAST_PWROFF		73		//最近一次远程控制断电时间
#define MSF_PRGM_TIMES		74		//编程操作次数
#define MSF_LAST_PRGM		75		//最近一次编程时间
#define MSF_OPEN_TIMES		76		//开盖次数
#define MSF_LAST_OPEN		77		//最近一次开盖时间
#define MSF_CLOCK_TIMES		78		//校时次数
#define MSF_LAST_CLOCK		79		//最近一次校时时间
#define MSF_SEGPRGM_TIMES	80		//时段编程次数
#define MSF_LAST_SEGPRGM	81		//最近一次时段编程时间
#define MSF_BUYTIMES		82		//累计购电次数
#define MSF_BUYMONEY		83		//累计购电金额
#define MSF_LEFTMONEY		84		//剩余金额
#define MSF_OVERMONEY		85 		//透支金额
#define MSF_SPALL           86      //视在功率
#define MSF_I0              87      //零序电流
#define MSF_BATTIME         88      //电池工作时间
#define MSF_DX_CNT			89      //断相总次数
#define MSF_DXA_CNT			90      //A断相次数
#define MSF_DXB_CNT			91      //B断相次数
#define MSF_DXC_CNT			92      //C断相次数
#define MSF_DX_TIME			93      //断相总累计时间
#define MSF_DXA_TIME		94      //A断相总累计时间
#define MSF_DXB_TIME		95      //B断相总累计时间
#define MSF_DXC_TIME		96      //C断相总累计时间
#define MSF_DX_STIME		97      //最近一次断相起始时间
#define MSF_DXA_STIME		98      //A最近一次断相起始时间
#define MSF_DXB_STIME		99      //B最近一次断相起始时间
#define MSF_DXC_STIME		100     //C最近一次断相起始时间
#define MSF_DX_ETIME		101     //最近一次断相结束时间
#define MSF_DXA_ETIME		102     //A最近一次断相结束时间
#define MSF_DXB_ETIME		103     //B最近一次断相结束时间
#define MSF_DXC_ETIME		104     //C最近一次断相结束时间
#define MSF_AP0             105     //正有总
#define MSF_AP1             106     //正有1
#define MSF_AP2             107     //正有2
#define MSF_AP3             108     //正有3
#define MSF_AP4             109     //正有4
#define MSF_AR0             110     //反有总
#define MSF_AR1             111     //反有1
#define MSF_AR2             112     //反有2
#define MSF_AR3             113     //反有3
#define MSF_AR4             114     //反有4
#define MSF_RP0             115     //正无总
#define MSF_RP1             116     //正无1
#define MSF_RP2             117     //正无2
#define MSF_RP3             118     //正无3
#define MSF_RP4             119     //正无4
#define MSF_RR0             120     //反无总
#define MSF_RR1             121     //反无1
#define MSF_RR2             122     //反无2
#define MSF_RR3             123     //反无3
#define MSF_RR4				124     //反无4
#define MSF_OPEN_TIMES2		125		//开端钮盒次数
#define MSF_LAST_OPEN2		126		//最近一次开端钮盒时间
#define MSF_PWRLOS_TIMES	127		//掉电次数
#define MSF_LAST_PWRLOS		128		//最近一次掉电时间
#define MSF_PWRLOS_TIMES2	129		//掉电次数
#define MSF_LAST_PWRLOS2	130		//最近一次掉电时间
#define MSF_STS_ZDSB		131		//主动上报状态字
#define MSF_SY_TIME			132      //失压总累计时间（二次备案）
#define MSF_SYA_TIME		133      //A失压总累计时间（二次备案）
#define MSF_SYB_TIME		134      //B失压总累计时间（二次备案）
#define MSF_SYC_TIME		135      //C失压总累计时间（二次备案）
#define MSF_SYA_TIME2		136      //A失压总累计时间（备案前）
#define MSF_SYB_TIME2		137      //B失压总累计时间（备案前）
#define MSF_SYC_TIME2		138      //C失压总累计时间（备案前）
#define MSF_LOAD_PROFILE	139      //负荷记录
#define MSF_GL_A			140      //A相过流次数
#define MSF_GL_B			141      //B相过流次数
#define MSF_GL_C			142      //C相过流次数
#define MSF_LASTGL_A		143      //A相过流记录
#define MSF_LASTGL_B		144      //B相过流记录
#define MSF_LASTGL_C		145      //C相过流记录
#define MSF_CLR_TIMES		146      //电表清零次数
#define MSF_LAST_CLR		147      //电表清零记录
#define MSF_XLCLR_TIMES		148      //需量清零次数
#define MSF_LAST_CLRXL		149      //需量清零记录
#define MSF_CLR_EVFLAG		150      //浙江扩展：清除电表事件状态字（标识C4H）

#define MSF_SY_ATIME		151		 //失压时间
#define MSF_SY_BTIME		152
#define MSF_SY_CTIME		153	
#define MSF_SY_ACOUNT		154
#define MSF_SY_BCOUNT		155
#define MSF_SY_CCOUNT		156	
#define MSF_SL_ATIME		157		 //失流时间
#define MSF_SL_BTIME		158
#define MSF_SL_CTIME		159
#define MSF_SL_ACOUNT		160
#define MSF_SL_BCOUNT		161
#define MSF_SL_CCOUNT		162
#define MSF_CL_ATIME		163
#define MSF_CL_BTIME		164
#define MSF_CL_CTIME		165
#define MSF_CL_ACOUNT		166		 //潮流反向次数
#define MSF_CL_BCOUNT		167
#define MSF_CL_CCOUNT		168
#define	MSF_TIMESEG			169		 //时段编程次数

#define MSF_SL_A_BTM		170		 //失流
#define	MSF_SL_A_ETM		171
#define	MSF_SL_B_BTM		172			//B相失流发生时间
#define	MSF_SL_B_ETM		173			//B相失流结束时间
#define	MSF_SL_C_BTM		174			//C相失流发生时间
#define	MSF_SL_C_ETM		175

//失压发生、结束时间
#define		MSF_SY_BTIME_A		176			//失压开始时间
#define		MSF_SY_ETIME_A		177			//失压结束时间		
#define		MSF_SY_BTIME_B		178			//失压开始时间
#define		MSF_SY_ETIME_B		179			//失压结束时间	
#define		MSF_SY_BTIME_C		180			//失压开始时间
#define		MSF_SY_ETIME_C		181			//失压结束时间	
	

//断相
#define		MSF_DX_BTIME_A		182			//断相开始时间
#define		MSF_DX_ETIME_A		183			//断相结束时间		
#define		MSF_DX_BTIME_B		184			//断相开始时间
#define		MSF_DX_ETIME_B		185			//断相结束时间	
#define		MSF_DX_BTIME_C		186			//断相开始时间
#define		MSF_DX_ETIME_C		187			//断相结束时间


#define		MSF_APR				188			//组合有功数据块
#define		MSF_APR0			189			//组合有功总
#define		MSF_APR1			190			//组合有功尖
#define		MSF_APR2			191			//组合有功峰
#define		MSF_APR3			192			//组合有功平
#define		MSF_APR4			193			//组合有功谷

#define MSF_METSTS3				194			//电表状态字3
#define MSF_METSTS4				195			//电表状态字4
#define MSF_METSTS5				196			//电表状态字5
#define MSF_METSTS6				197			//电表状态字6
//不能大于170

//ErrID
#define MERR_TIMEOUT		0		 //通信超时
#define MERR_INVDATA		1		 //无效数据单元
#define MERR_ERRLEN			2		 //长度错
#define MERR_ERRCHK			3		 //校验错误
#define MERR_ERRFN			4		 //信息类不存在
#define MERR_ERRFOMAT		5		 //格式错误
#define MERR_METREPEAT		6		 //表号重复
#define MERR_NOTEXIST		7		 //表号不存在
#define MERR_METNOANS		8		 //电表应用层无应答

//other
#define MAX_TRANS_BUF_SIZE		256
#define MAX_CIRCLE_TO_STUDY		62*3 //考虑安徽62天日数据补抄重试3次
#define MAX_IDEL_TIME           600

#endif