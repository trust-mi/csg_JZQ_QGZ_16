#include "Flats.h"

TDrvInfo SerDrvInfo[MNUM_SERIAL];
extern BYTE YXMask[];
#if(MT_HARDTYPE == HT_DF6203G)
void YxHWInit(void);
#endif

void HWDev_Create(void)
{
#if(MT_HARDTYPE == HT_DF6203G)
	YxHWInit();
#endif
	//串口驱动信息初始化
	memset(SerDrvInfo,0,sizeof(SerDrvInfo));
}

void YxHWInit(void)
{
#if(MAX_YX_INPUT)	
	TYx *pYx=pRI->Yx;
	TYxTmp *pYxTmp =pRI->YxTmp;
	BYTE byNo,byStatus = 0;
	//遥信硬件读当前状态  
#if(MT_HARDTYPE == HT_DF6203G)
	byStatus	= ioReadb(OFFT_YX);	  
#else 
	byStatus = sysYXReadFromModule();
#endif
	for(byNo=0;byNo<MAX_YX_INPUT;byNo++,pYx++)
	{
		if(byStatus & YXMask[byNo])
		{
			pYx->byOldStatus	= YXMask[byNo];
#if(MT_HARDTYPE == HT_DF6203G)
			pRI->byYXStatus		&= ~(1<<byNo);
#else
			pRI->byYXStatus		&= ~YXMask[byNo];
#endif
		}
		else
		{
			pYx->byOldStatus	= 0;
#if(MT_HARDTYPE == HT_DF6203G)
			pRI->byYXStatus		|= (1<<byNo);
#else
			pRI->byYXStatus		|= YXMask[byNo];
#endif
		}
	}
#endif
	Var.bySysInit	|= BIT2;
}
