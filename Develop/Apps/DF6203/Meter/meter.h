#ifndef __METER__
#define __METER__

#define MAX_MONTH				3
#define MAX_TIME_AREA			12
//最大时段表数
#define MAX_TIME_SEG_TABLE		10
//每个时段表最大时段数
#define MAX_TIME_SEG			12
//最大公共假日数
#define MAX_HOLIDAY				12
//最大分费率个数
#define MAX_RATIO				5
#include "../Sample/Sample.h"
#include "meterEvent.h"
#include "meterPara.h"
#include "meterFuns.h"

void meterInit(void);
void meterDaemon(void);
extern TRamDBase RamDBase;
extern TMeterPara MeterPara;
extern TMeterData *pMeterData;
#endif
