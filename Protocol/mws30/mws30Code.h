#ifndef _MWS30CODE_H_
#define _MWS30CODE_H_

#define		REQ_AP		0x100114			//正向有功
#define		REQ_AP0		0x100104			//正向有功总
#define		REQ_AP1		0x100504			//正向有功尖峰
#define		REQ_AP2		0x100204			//正向有功峰
#define		REQ_AP3		0x100304			//正向有功平
#define		REQ_AP4		0x100404			//正向有功谷

#define		REQ_AR		0x101014			//反向有功
#define		REQ_AR0		0x101004		    //反向有功总
#define		REQ_AR1		0x101404			//反向有功尖峰
#define		REQ_AR2		0x101104		    //反向有功峰
#define		REQ_AR3		0x101204			//反向有功平
#define		REQ_AR4		0x101304			//反向有功谷

#define		REQ_RP		0x100614			//正向无功
#define		REQ_RP0		0x100604			//正向无功总
#define		REQ_RP1		0x100a04			//正向无功尖峰
#define		REQ_RP2		0x100704			//正向无功峰
#define		REQ_RP3		0x100804			//正向无功平
#define		REQ_RP4		0x100904			//正向无功谷

#define		REQ_RR		0x100b14			//反向无功
#define		REQ_RR0		0x100b04			//反向无功总
#define		REQ_RR1		0x100f04	    	//反向无功尖峰
#define		REQ_RR2		0x100c04			//反向无功峰
#define		REQ_RR3		0x100d04			//反向无功平
#define		REQ_RR4		0x100e04			//反向无功谷

#define		REQ_VT		0x10b306			//三相电压
#define		REQ_CT		0x10b606			//三相电流
#define		REQ_PA		0x10b103			//三相有功功率
#define		REQ_PR		0x10b203			//三相无功功率

#define		REQ_XLAP     0x10610a			//正向有功需量                
#define		REQ_XLAPTM   0x106614			//正向有功需量发生时间
#define		REQ_XLAR     0x106b0a			//反向有功需量                
#define		REQ_XLARTM   0x107014			//反向有功需量发生时间
#define		REQ_MON_XLAP     0x10810a		//上月正向有功需量                
#define		REQ_MON_XLAPTM   0x108614		//上月正向有功需量发生时间
#define		REQ_MON_XLAR     0x108b0a		//上月反向有功需量                
#define		REQ_MON_XLARTM   0x109014		//上月反向有功需量发生时间
#define		REQ_TIME     0x200105			// 电表时间 	
//#define	REQ_ADD      0x8A				//设置表地址应答
#define		REQ_LEFTDD	0x10D104			//剩余电费

#define		REQ_HG		0x10E912			//电压合格率
#define		REQ_SY		0x10B901			//失压状态
#define		REQ_R1      0x405114			//1象限无功
#define		REQ_R11     0x405504			//1象限无功峰
#define 	REQ_R12     0x405204			//1象限无功平
#define 	REQ_R13     0x405304			//1象限无功谷
#define     REQ_R14     0x405404			//1象限无功尖
    
#define		REQ_R2      0x405614			//2象限无功
#define		REQ_R21     0x405A04			//2象限无功尖
#define     REQ_R22     0x405704			//2象限无功峰
#define     REQ_R23     0x405804			//2象限无功平
#define 	REQ_R24     0x405904			//2象限无功谷
	   
#define     REQ_R4      0x405B14			//4象限无功
#define     REQ_R41     0x405F04			//4象限无功尖
#define 	REQ_R42     0x405C04			//4象限无功峰
#define 	REQ_R43     0x405D04			//4象限无功平
#define     REQ_R44     0x405E04			//4象限无功谷
    
#define 	REQ_R3      0x406014			//3象限无功
#define 	REQ_R31     0x406404			//3象限无功尖
#define     REQ_R32     0x406104			//3象限无功峰
#define     REQ_R33     0x406204			//3象限无功平
#define 	REQ_R34     0x406304			//3象限无功谷
	   
//上月    
#define     REQ_MON_AP		0x104114		//正向有功
#define		REQ_MON_AP1		0x104504		//正向有功尖峰
#define		REQ_MON_AP2		0x104204		//正向有功峰
#define		REQ_MON_AP3		0x104304		//正向有功平
#define		REQ_MON_AP4		0x104404		//正向有功谷

#define		REQ_MON_AR		0x105014		//反向有功
#define		REQ_MON_AR1		0x105404		//反向有功尖峰
#define		REQ_MON_AR2		0x105104		//反向有功峰
#define		REQ_MON_AR3		0x105204		//反向有功平
#define		REQ_MON_AR4		0x105304		//反向有功谷

#define		REQ_MON_RP		0x104614		//正向无功
#define		REQ_MON_RP1		0x104A04		//正向无功尖峰
#define		REQ_MON_RP2		0x104704		//正向无功峰
#define		REQ_MON_RP3		0x104804		//正向无功平
#define		REQ_MON_RP4		0x104904		//正向无功谷

#define		REQ_MON_RR		0x104b14		//反向无功总
#define		REQ_MON_RR1		0x104f04	    //反向无功尖峰
#define		REQ_MON_RR2		0x104c04		//反向无功峰
#define		REQ_MON_RR3		0x104d04		//反向无功平
#define		REQ_MON_RR4		0x104e04		//反向无功谷

#endif
