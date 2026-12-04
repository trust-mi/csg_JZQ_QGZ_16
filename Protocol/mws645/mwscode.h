#ifndef _MWSCODE_H_
#define	_MWSCODE_H_

#define    REQ_DATE		0xc010			//电表日期
#define    REQ_TIME		0xc011			//电表时间
#define    REQ_AUTODAY	0xc117			//自动抄表日

#define    REQ_MON_AP	0x941f			//上月正向有功
#define    REQ_MON_AR	0x942f			//上月反向有功
#define    REQ_MON_RP	0x951f			//上月正向无功
#define    REQ_MON_RR	0x952f			//上月反向无功

#define    REQ_MON_R1	0x953f			//一象限无功
#define    REQ_MON_R2	0x955f			//二象限无功
#define    REQ_MON_R3	0x956f			//三象限无功
#define    REQ_MON_R4	0x954f			//四象限无功

#define    REQ_MON_APXL		0xa41f      //上月正向有功需量          	
#define    REQ_MON_APXLTM	0xb41f      //上月正向有功需量发生时间
#define    REQ_MON_ARXL		0xa42f      //上月反向有功需量          
#define    REQ_MON_ARXLTM	0xb42f      //上月反向有功需量发生时间
#define    REQ_MON_RPXL 	0xa51f      //上月正向无功需量          
#define    REQ_MON_RPXLTM	0xb51f      //上月正向无功需量发生时间
#define    REQ_MON_RRXL 	0xa52f      //上月反向无功需量          
#define    REQ_MON_RRXLTM	0xb52f      //上月反向无功需量发生时间
#define    REQ_MON_R1XL		0xa53f      //上月一象限无功需量        
#define    REQ_MON_R1XLTM	0xb53f      //上月一象限无功需量发生时间
#define    REQ_MON_R2XL	    0xa55f      //上月二象限无功需量        
#define    REQ_MON_R2XLTM	0xb55f      //上月二象限无功需量发生时间
#define    REQ_MON_R3XL		0xa56f      //上月三象限无功需量        
#define    REQ_MON_R3XLTM	0xb56f      //上月三象限无功需量发生时间
#define    REQ_MON_R4XL		0xa54f      //上月四象限无功需量        
#define    REQ_MON_R4XLTM	0xb54f      //上月四象限无功需量发生时间

#define    REQ_AP		0x901f			//正向有功
#define    REQ_AR		0x902f			//反向有功
#define    REQ_RP		0x911f			//正向无功
#define    REQ_RR		0x912f			//反向无功
#define    REQ_R1		0x913f			//一象限无功
#define    REQ_R2		0x915f			//二象限无功
#define    REQ_R3		0x916f			//三象限无功
#define    REQ_R4		0x914f			//四象限无功

#define    REQ_AP_0		0x9010			//正向有功
#define    REQ_AR_0		0x9020			//反向有功
#define    REQ_RP_0		0x9110			//正向无功
#define    REQ_RR_0		0x9120			//反向无功
#define    REQ_VA		0xb611			//A相电压
#define    REQ_VB		0xb612			//B相电压
#define    REQ_VC		0xb613			//C相电压
#define	   REQ_VALL		0xb61f          //电压
#define    REQ_CA		0xb621			//A相电流
#define    REQ_CB		0xb622			//B相电流
#define    REQ_CC		0xb623			//C相电流
#define	   REQ_CALL		0xb62f          //电流
#define    REQ_PA0		0xb630			//有功功率
#define    REQ_PAA		0xb631			//A相有功功率
#define    REQ_PAB		0xb632			//B相有功功率
#define    REQ_PAC		0xb633			//C相有功功率
#define    REQ_PAALL	0xb63f			//有功功率
#define    REQ_PR0		0xb640			//无功功率
#define    REQ_PRA		0xb641			//A相无功功率
#define    REQ_PRB		0xb642			//B相无功功率
#define    REQ_PRC		0xb643			//C相无功功率
#define    REQ_PRALL	0xb64f			//无功功率
#define    REQ_PE0		0xb650			//功率因素
#define    REQ_PEA		0xb651			//A相功率因素
#define    REQ_PEB		0xb652			//B相功率因素
#define    REQ_PEC		0xb653			//C相功率因素
#define    REQ_PEALL	0xb65f			//功率因素
#define    REQ_METSTS	0xc020			//电表状态字
#define    REQ_RESTSTS	0xc022			//周休日状态字
#define    REQ_STS		0xc02f			//状态字

#define    REQ_XLAP     0xa01f          //正向有功需量                
#define    REQ_XLAPTM   0xb01f          //正向有功需量发生时间
#define    REQ_XLAR     0xa02f          //反向有功需量                
#define    REQ_XLARTM   0xb02f          //反向有功需量发生时间
#define    REQ_XLRP     0xa11f          //正向无功需量                
#define    REQ_XLRPTM   0xb11f          //正向无功需量发生时间
#define    REQ_XLRR     0xa12f          //反向无功需量                
#define    REQ_XLRRTM   0xb12f          //反向无功需量发生时间
#define    REQ_XLR1     0xa13f          //一象限无功需量   //?             
#define    REQ_XLR1TM   0xb13f          //一象限无功需量发生时间
#define    REQ_XLR2     0xa15f          //二象限无功需量   //?             
#define    REQ_XLR2TM   0xb15f          //二象限无功需量发生时间
#define    REQ_XLR3     0xa16f          //三象限无功需量   //?             
#define    REQ_XLR3TM   0xb16f          //三象限无功需量发生时间
#define    REQ_XLR4     0xa14f          //四象限无功需量   //?             
#define    REQ_XLR4TM   0xb14f          //四象限无功需量发生时间

#define    REQ_DWSTS	0xc021			//电网状态字
#define    REQ_DXNUM	0xb310			//总断相次数
#define    REQ_DXANUM	0xb311			//A 断相次数
#define    REQ_DXBNUM	0xb312			//B 断相次数
#define    REQ_DXCNUM	0xb313			//C 断相次数
#define    REQ_DXNUMALL	0xb31f			//断相次数
#define    REQ_DXTMSUM  0xb320			//断相时间累计值
#define    REQ_DXATMSUM	0xb321			//A 断相时间累计值
#define    REQ_DXBTMSUM	0xb322			//B 断相时间累计值
#define    REQ_DXCTMSUM	0xb323			//C 断相时间累计值
#define    REQ_DXTMSUMALL  0xb32f		//断相时间累计值
#define    REQ_DXSTM    0xb330          //断相起始时间
#define    REQ_DXSTMALL 0xb33f          //断相起始时间
#define    REQ_DXETM    0xb340          //断相结束时间   
#define    REQ_DXETMALL 0xb34f          //断相结束时间   
#define    REQ_DXASTM   0xb331          //A相断相起始时间
#define    REQ_DXAETM   0xb341          //A相断相结束时间   
#define    REQ_DXBSTM   0xb332          //B相断相起始时间
#define    REQ_DXBETM   0xb342          //B相断相结束时间   
#define    REQ_DXCSTM   0xb333          //C相断相起始时间
#define    REQ_DXCETM   0xb343          //C相断相结束时间   

#define		REQ_XLPROALL	0xb21f		//其他
#define		REQ_XLCLRTIME	0xb211		//最大需量量清零时间
#define		REQ_CLRXLNUM	0xB213		//最大需量量清零次数

#define		REQ_STARTA		0xc119		//有功电能起始读数
#define		REQ_STARTR		0xc11a		//无功电能起始读数

#define		REQ_CONSTANT	0xc03f		//脉冲常数
#define		REQ_CONSTANTA	0xc030		//有功常数
#define		REQ_CONSTANTR	0xc031		//无功常数

#define     REQ_TIMESEG		0xC33f		//时段参数
#define     REQ_TIMESEG_1	0xC331 
#define     REQ_TIMESEG_2   0xC332 
#define     REQ_TIMESEG_3   0xC333 
#define     REQ_TIMESEG_4   0xC334 
#define     REQ_TIMESEG_5   0xC335 
#define     REQ_TIMESEG_6   0xC336 
#define     REQ_TIMESEG_7   0xC337 
#define     REQ_TIMESEG_8   0xC338 

#define		REQ_PROTIME		0xB210		//最近一次编程时间
#define		REQ_PRONUM		0xB212		//最近一次编程次数


#define		REQ_BATTIME		0xB214		//电池工作时间

//天津表
#define    REQ_TJSYNUM	0xb350			//总失压次数
#define    REQ_TJSLNUM	0xb390			//总失流次数
#define    REQ_OPENNUM	0xb710			//开盖次数
#define    REQ_ERRSTAT	0xc024			//错误信息状态字
//蓬莱电表
#define    REQ_LEFTDD	0xB215			//剩余电度
#define	   REQ_HG		0xC71F			//请求合格率数据(蓬莱电表特有)	
#define	   REQ_MM			0xE120		//请求合格率数据(蓬莱电表特有)	
#define	   REQ_MMLASTMON	0xE121		//请求合格率数据(蓬莱电表特有)	
#define	   REQ_MMLLMON		0xE122		//请求合格率数据(蓬莱电表特有)	
#define	   REQ_MMLASTDAY	0xE111		//请求合格率数据(蓬莱电表特有)	

//内蒙2008.8.8
#define    REQ_AA		0x90FF			//内蒙有功块
#define    REQ_RA		0x91FF			//内蒙无功块
#define    REQ_YC		0xb6FF			//内蒙瞬时量块
#define    REQ_XBHVA	0xE8D1			//内蒙谐波
#define    REQ_XBHVB	0xE8D2			//内蒙谐波
#define    REQ_XBHVC	0xE8D3			//内蒙谐波
#define    REQ_XBHIA	0xE8D4			//内蒙谐波
#define    REQ_XBHIB	0xE8D5			//内蒙谐波
#define    REQ_XBHIC	0xE8D6			//内蒙谐波
#define    REQ_XBIA		0xE8D7			//内蒙谐波
#define    REQ_XBIB		0xE8D8			//内蒙谐波
#define    REQ_XBIC		0xE8D9			//内蒙谐波
#define    REQ_XBVA		0xE8DA			//内蒙谐波
#define    REQ_XBVB		0xE8DB			//内蒙谐波
#define    REQ_XBVC		0xE8DC			//内蒙谐波
#define	   REQ_VANGLE	0xb69f          //电压相位角
#define	   REQ_CANGLE	0xb6af          //电流相位角
#define	   REQ_CO		0xb6b0          //零序电流

#endif
