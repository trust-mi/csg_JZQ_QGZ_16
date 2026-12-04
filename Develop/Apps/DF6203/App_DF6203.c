#include "Flats.h"
#if(MTP_JC != MJC_NULL)
extern void TK_Sample(void);
#endif
void InstallUserTask(void)
{//安装非端口任务
TTKI TKI;

	TKI.idwStackSize = 1024*10;  //兼ScanDisk功能
	TKI.ifTaskEntry = TK_Save;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "Save";
	InstallTask(&TKI);
#if(MTP_LCD)
	TKI.idwStackSize = 1024*8;
	TKI.ifTaskEntry = TK_LCD;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "LCD";
	InstallTask(&TKI);
#endif
#if(MTP_JC != MJC_NULL)
	TKI.idwStackSize= 1024*6;  
	TKI.ifTaskEntry	= TK_Sample;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_SAMPLE;
	TKI.iszName = "Sample";
	InstallTask(&TKI);
#endif
}
