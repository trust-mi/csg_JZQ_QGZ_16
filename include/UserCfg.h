#ifndef _USER_CFG_H_
#define _USER_CFG_H_
#include "_def.h"

#define MD_CSG2015		YES
//.#define MD_GB2008	YES

#ifndef MD_CSG2015
#define	MD_CSG2015		NO
#endif	

#ifndef MD_GB2008
#define	MD_GB2008		NO
#endif	

#if(MD_CSG2015)
#define VER_CSG2015		0x111		//通信协议版本号
#endif

#define MUSER			MAR_GUI_ZHOU		//.MAR_ZHE_JIANG	
#define MOEM			OEM_WISDOM  
#endif //_USER_CFG_H_
