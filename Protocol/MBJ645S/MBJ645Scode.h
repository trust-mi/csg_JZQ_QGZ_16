#ifndef _MBJ645SCODE_H_
#define _MBJ645SCODE_H_
#define REQ_AP0     0x9010		   //正向有功电能（总）
#define REQ_AP1     0x9011         //正向有功电能（费率1）
#define REQ_AP2     0x9012         //正向有功电能（费率2）
#define REQ_AP3     0x9013         //正向有功电能（费率3）
#define REQ_AP4     0x9014         //正向有功电能（费率4）
#define REQ_AR0     0x9020         //反向有功电能（总）
#define REQ_AR1     0x9021         //反向有功电能（费率1）
#define REQ_AR2     0x9022         //反向有功电能（费率2）
#define REQ_AR3     0x9023         //反向有功电能（费率3）
#define REQ_AR4     0x9024         //反向有功电能（费率4）
#define REQ_RP0     0x9110         //正向无功电能（总）
#define REQ_RP1     0x9111         //正向无功电能（总）
#define REQ_RP2     0x9112         //正向无功电能（总）
#define REQ_RP3     0x9113         //正向无功电能（总）
#define REQ_RP4     0x9114         //正向无功电能（总）
#define REQ_RR0     0x9120         //反向无功电能（总）
#define REQ_RR1     0x9121         //反向无功电能（总）
#define REQ_RR2     0x9122         //反向无功电能（总）
#define REQ_RR3     0x9123         //反向无功电能（总）
#define REQ_RR4     0x9124         //反向无功电能

#define REQ_VA     0xb611          //A相电压
#define REQ_VB     0xb612          //B相电压
#define REQ_VC     0xb613          //C相电压
#define REQ_CA     0xb621          //A相电流
#define REQ_CB     0xb622          //B相电流
#define REQ_CC     0xb623          //C相电流
#define REQ_PA0    0xb630          //有功功率
#define REQ_PAA    0xb631          //A相有功功率
#define REQ_PAB    0xb632          //B相有功功率
#define REQ_PAC    0xb633          //C相有功功率
#define REQ_PR0    0xb640          //无功功率
#define REQ_PRA    0xb641			//A相无功功率
#define REQ_PRB    0xb642			//B相无功功率
#define REQ_PRC    0xb643			//C相无功功率
#define REQ_PE0    0xb650			//功率因素
#define REQ_PE1    0xb651			//功率因素
#define REQ_PE2    0xb652			//功率因素
#define REQ_PE3    0xb653			//功率因素
#define    REQ_PR02		0xb660			//无功功率(Extend)
#define    REQ_PRA2		0xb661			//A相无功功率(Extend)
#define    REQ_PRB2		0xb662			//B相无功功率(Extend)
#define    REQ_PRC2		0xb663			//C相无功功率(Extend)

#define    REQ_XLAP0     0xa010          //正向有功需量                
#define    REQ_XLAP1     0xa011          //正向有功需量                
#define    REQ_XLAP2     0xa012          //正向有功需量                
#define    REQ_XLAP3     0xa013          //正向有功需量                
#define    REQ_XLAP4     0xa014          //正向有功需量                
#define    REQ_XLAPTM0   0xb010          //正向有功需量发生时间
#define    REQ_XLAPTM1   0xb011          //正向有功需量发生时间
#define    REQ_XLAPTM2   0xb012          //正向有功需量发生时间
#define    REQ_XLAPTM3   0xb013          //正向有功需量发生时间
#define    REQ_XLAPTM4   0xb014          //正向有功需量发生时间

#define    REQ_XLAR0     0xa020          //反向有功需量                
#define    REQ_XLAR1     0xa021          //反向有功需量                
#define    REQ_XLAR2     0xa022          //反向有功需量                
#define    REQ_XLAR3     0xa023          //反向有功需量                
#define    REQ_XLAR4     0xa024          //反向有功需量                
#define    REQ_XLARTM0   0xb020          //反向有功需量发生时间
#define    REQ_XLARTM1   0xb021          //反向有功需量发生时间
#define    REQ_XLARTM2   0xb022          //反向有功需量发生时间
#define    REQ_XLARTM3   0xb023          //反向有功需量发生时间
#define    REQ_XLARTM4   0xb024          //反向有功需量发生时间

#define    REQ_XLRP0     0xa110          //正向无功需量                
#define    REQ_XLRPTM0   0xb110          //正向无功需量发生时间
#define    REQ_XLRP1     0xa111          //正向无功需量                
#define    REQ_XLRPTM1   0xb111          //正向无功需量发生时间
#define    REQ_XLRP2     0xa112          //正向无功需量                
#define    REQ_XLRPTM2   0xb112          //正向无功需量发生时间
#define    REQ_XLRP3     0xa113          //正向无功需量                
#define    REQ_XLRPTM3   0xb113          //正向无功需量发生时间
#define    REQ_XLRP4     0xa114          //正向无功需量                
#define    REQ_XLRPTM4   0xb114          //正向无功需量发生时间

#define    REQ_XLRR0     0xa120          //反向无功需量                
#define    REQ_XLRRTM0   0xb120          //反向无功需量发生时间
#define    REQ_XLRR1     0xa121          //反向无功需量                
#define    REQ_XLRRTM1   0xb121          //反向无功需量发生时间
#define    REQ_XLRR2     0xa122          //反向无功需量                
#define    REQ_XLRRTM2   0xb122          //反向无功需量发生时间
#define    REQ_XLRR3     0xa123          //反向无功需量                
#define    REQ_XLRRTM3   0xb123          //反向无功需量发生时间
#define    REQ_XLRR4     0xa124          //反向无功需量                
#define    REQ_XLRRTM4   0xb124          //反向无功需量发生时间

#define    REQ_DXNUM	0xb310			//总断相次数
#define    REQ_DXANUM	0xb311			//A 断相次数
#define    REQ_DXBNUM	0xb312			//B 断相次数
#define    REQ_DXCNUM	0xb313			//C 断相次数
#define    REQ_DXTMSUM  0xb320			//断相时间累计值
#define    REQ_DXATMSUM	0xb321			//A 断相时间累计值
#define    REQ_DXBTMSUM	0xb322			//B 断相时间累计值
#define    REQ_DXCTMSUM	0xb323			//C 断相时间累计值
#define    REQ_DXSTM    0xb330          //断相起始时间
#define    REQ_DXETM    0xb340          //断相结束时间   
#define    REQ_DXASTM   0xb331          //A相断相起始时间
#define    REQ_DXAETM   0xb341          //A相断相结束时间   
#define    REQ_DXBSTM   0xb332          //B相断相起始时间
#define    REQ_DXBETM   0xb342          //B相断相结束时间   
#define    REQ_DXCSTM   0xb333          //C相断相起始时间
#define    REQ_DXCETM   0xb343          //C相断相结束时间   

#define    REQ_SYNUM	0xb710			//总失压次数
#define    REQ_SYANUM	0xb711			//A 失压次数
#define    REQ_SYBNUM	0xb712			//B 失压次数
#define    REQ_SYCNUM	0xb713			//C 失压次数
#define    REQ_SYSTM1   0xb720          //最近1次失压起始数据项
#define    REQ_SYETM1   0xb730          //最近1次失压结束数据项   
#define    REQ_SYSTM2   0xb721          //最近2次失压起始数据项
#define    REQ_SYETM2   0xb731          //最近2次失压结束数据项      
#define    REQ_SYSTM3   0xb722          //最近3次失压起始数据项
#define    REQ_SYETM3   0xb732          //最近3次失压结束数据项      
#define    REQ_SYSTM4   0xb723          //最近4次失压起始数据项
#define    REQ_SYETM4   0xb733          //最近4次失压结束数据项      
#define    REQ_SYSTM5   0xb724          //最近5次失压起始数据项
#define    REQ_SYETM5   0xb734          //最近5次失压结束数据项      
#define    REQ_SYSTM6   0xb725          //最近6次失压起始数据项
#define    REQ_SYETM6   0xb735          //最近6次失压结束数据项      
#define    REQ_SYSTM7   0xb726          //最近7次失压起始数据项
#define    REQ_SYETM7   0xb736          //最近7次失压结束数据项      
#define    REQ_SYSTM8   0xb727          //最近8次失压起始数据项
#define    REQ_SYETM8   0xb737          //最近8次失压结束数据项      
#define    REQ_SYSTM9   0xb728          //最近9次失压起始数据项
#define    REQ_SYETM9   0xb738          //最近9次失压结束数据项
#define    REQ_SYSTM10  0xb729          //最近10次失压起始数据项   
#define    REQ_SYETM10  0xb739			//最近10次失压结束数据项   

#define    REQ_MSTATUS	0xc020			//电表状态字
#define    REQ_DWSTATUS	0xc021			//电网状态字

#define    REQ_TIME1	0xc010			//电表日期
#define    REQ_TIME2	0xc011			//电表时间

#endif

