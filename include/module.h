#ifndef  _MODULE_H_
#define  _MODULE_H_

#define CSG_FK			0
#define CSG_JZQ			1
#define CSG_PB			2

/*********单板调试程序**********/
//目前车间分两个版本：1、集中器(使用CSG_JZQ)；2、负控和配变(使用CSG_FK)
#define __WORKSHOP_DEBUG__	NO
#if(__WORKSHOP_DEBUG__)
#define TARGET_MACHINE		CSG_JZQ		
#define TLE_TEST			NO			//4G模块
#endif

/************用户程序***********/
#ifndef TARGET_MACHINE
#define TARGET_MACHINE		CSG_JZQ		//修改此处即可
#endif
#define GUANGXI_DEBUG		NO
//送测请关心如下宏
#define _CGS_GUIZHOU_		0
#define _CGS_GUANGXI_		1
#define _CGS_GUANGDONG_		2
#define CSG_PROVINCE		_CGS_GUIZHOU_

#if(TARGET_MACHINE == CSG_FK)
#define MT_MODULE		MT_DF6203_FK
#define MT_HARDTYPE		HT_DF6203E//HT_DF6203F//
#define MTP_JC			MJC_34_220
#elif(TARGET_MACHINE == CSG_PB)
#define MT_MODULE		MT_DF6204
#define MT_HARDTYPE		HT_DF6203G//HT_DF6203F//
#define MTP_JC			MJC_34_220
#elif(TARGET_MACHINE == CSG_JZQ)
#define MT_MODULE		MT_DF6203_JZQ
#define MT_HARDTYPE		HT_DF6203F//HT_DF6203F//
#define MTP_JC			MJC_NULL
#endif
#define MT_APP			MAT_NORMAL
#define MT_CPU			MCT_ARM9260 
#define MT_OS			MOS_LINUX

#endif
