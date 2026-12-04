#ifndef __HARMONYTASK_H
#define __HARMONYTASK_H

//-------------------------------------
// 常数定义 
//-------------------------------------
#define PI				3.1415926

// 几个大循环处理一次谐波分析任务 
#define MAX_H_TASK_COUNT		2
// 从一个芯片中，每次最多读出的点数 
//..#define MAX_REMOTE_POINT		74
#if(MJC_TYPE==MJC_TYPE_ATT7022)
#define MAX_REMOTE_POINT		146
#define MAX_REMOTE_POINT_ALL	1022 //..146*7
// 标准50赫兹情况下，每个周波多少数据点 
#define POINT_PER_PERIOD		64
#else
#define MAX_REMOTE_POINT		128
#define MAX_REMOTE_POINT_ALL	768   //..128*6
// 标准50赫兹情况下，每个周波多少数据点 
#define POINT_PER_PERIOD		128
#endif 

// 分析的最大谐波次数 
#define MAX_HARMONIC			21

// 常数表描述 
#define DEGREE90		3000
#define DEGREE180		6000
#define DEGREE270		9000
#define DEGREE360		12000
#define MAGNIFY			30000

//初始化
BOOL InitHarmonyTask(void);
//毫秒任务执行入口
void HarmonyTask(void);
//存储一个数据点
//RPoint -- 此点公共缓冲指针
void HarmonySaveOnePoint(WORD Point);
#endif
