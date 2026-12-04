///////////////////////////////////////////////////////////////
//	文 件 名 :memdrv.c
//	文件功能 :有关内存的操作
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

DWORD gdwNvNeed;  
DWORD gdwRealNvAlloced;				//实际分配的NvRam大小  
DWORD gdwMemNeedHT;
BOOL bNoMem;
extern void *malloc(size_t );
extern void free( void *memblock );
extern DWORD GetNvRamBase(void);
extern DWORD GetNvRamSize(void);

#define MEMBEGIN   0x3C3C3C3C		//<<<<
#define MEMEND     0x3E3E3E3E		//>>>>

typedef struct _TMallocCtrl
{
	DWORD  dwBeginID;//开始标志
	DWORD  dwSize; //分配的大小
	WORD   wCheckID;//内存区标志，用于检错时的ID
	WORD   wNvID;   //NVRam分配区的ID
	struct _TMallocCtrl *pNext;
	struct _TMallocCtrl *pPre;
}TMallocCtrl;

typedef struct
{
	DWORD dwEndID;
}TMemEndCtrl;

#define MEM_PACKAGE_SIZE  (sizeof(TMallocCtrl)+sizeof(TMemEndCtrl))
#define MINI_FRAGMENT_SIZE 40   /*最小内存碎片大小*/

#define MCF_BEGIN     (1<<0)
#define MCF_END       (1<<1)
#define MCF_NVID      (1<<2)
#define MCF_CHECKID   (1<<3)
#define MCF_SIZE      (1<<4)

static DWORD ErrID; /*内存出错检测*/

/*内存相关*/
#if(MOS_MSVC)
void *pVirtualRam;
	#define MAX_LITTLEMEM_BUF   	512*1024  //可动态分配小片内存总空间 512k
	#define MAX_LITTLEMEM_SIZE  	(512*1024-1024*50)   //动态分配小片内存最大值 512k
#else
	#define MAX_LITTLEMEM_BUF   	1024*10  //可动态分配小片内存总空间
	#define MAX_LITTLEMEM_SIZE  	1024*5   //动态分配小片内存最大值
#endif

#if(MAX_LITTLEMEM_BUF<100)
	#error "MAX_LITTLEMEM_BUF数值太小，系统未曾测试，不支持"
#endif

#if(MAX_LITTLEMEM_BUF < MAX_LITTLEMEM_SIZE + 100)
	#error "MAX_LITTLEMEM_BUF 比　MAX_LITTLEMEM_SIZE小，无效配置"
#endif

TMallocCtrl *LittleMalloc(TMallocCtrl *pFree,DWORD dwMemSize,DWORD dwCheckID);

void AddToAlloc(TMallocCtrl *pMem); /*加到已分配队列中*/
void DelFromAlloc(TMallocCtrl *pMem);/* 从已分配队列中删除*/
void AddToFree(TMallocCtrl *pMem); /*加到空闲队列中*/
void DelFromFree(TMallocCtrl *pMem);/* 从空闲列中删除*/
DWORD MemChecker(void);

TMallocCtrl gFree;			/*可分配内存队列指针头*/
TMallocCtrl gAlloced;		/*已分配内存队列指针头*/
TMallocCtrl *pAllocedTail;  /*已分配内存队列指针尾*/

static WORD gwNvID;
static DWORD gdwNvErrID;
static DWORD dwNVRamBase;	/*不掉电RAM区基址---绝对地址*/
static DWORD dwNvRamID;		/*不掉电RAM分配序号*/
DWORD dwNVRamSize;			/*不掉电RAM区大小*/
BOOL bNvRamEmpty;			/*NVRam空间不够告警标志*/

extern void *pNvRam;

DWORD MemProcessor(TMallocCtrl *pMem,DWORD dwSize,WORD wNvID,DWORD dwCheckID);

DWORD GetNvRamBase(void)
{
DWORD dwAddr=(DWORD)pNvRam;

	return dwAddr+NVRAM_USER_SIZE;
}

DWORD GetNvRamSize(void)
{
	return NVRAM_USER_SIZE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : InitMem
//	函数功能 : 内存驱动的初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void InitMem(void)
{
	gdwNvNeed=gdwRealNvAlloced=0;
	gdwMemNeedHT =0;

	dwNVRamBase	= (DWORD)GetNvRamBase();
	dwNVRamSize	= GetNvRamSize();

	bNoMem = FALSE;

	dwNvRamID=0;

	bNvRamEmpty=FALSE;
	
	gFree.dwSize=0;
	gFree.pNext=NULLP;
	gFree.pPre=NULLP;
	
	gAlloced.dwSize=0;
	gAlloced.pNext=NULLP;
	gAlloced.pPre=NULLP;

	pAllocedTail=&gAlloced;
	gwNvID=0xDF00;

	ErrID=0;

#if(MOS_MSVC)
	pVirtualRam=NULLP;
#endif	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MemAlloc
//	函数功能 : 内存分配
//	处理过程 : 
//	备    注 : 接口函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void* 实际分配的地址，如果失败，则返回NULLP
//	参数说明 : DWORD dwMemSize,要分配的内存大小
//				DWORD dwCheckID，该内存的ID，用于查错。
///////////////////////////////////////////////////////////////
void* MemAlloc(DWORD dwMemSize,DWORD dwCheckID)
{
DWORD dwSize; /*实际上分配的大小*/
DWORD *pdwBuf;
TMallocCtrl *pMem;

DWORD i;
	if(dwMemSize==0||dwMemSize>10240*1024) //0 or 10M
		return NULLP;

	//规整dwMemSize数值为4的倍数
	dwMemSize=((dwMemSize+3)/4)*4;
	
	gdwMemNeedHT += dwMemSize+MEM_PACKAGE_SIZE;
	SM_P(MPV_MEM);
	if(dwMemSize<MAX_LITTLEMEM_SIZE)
	{
		pMem=LittleMalloc(&gFree,dwMemSize,dwCheckID);
	}	
	else
	{
		dwSize=dwMemSize+MEM_PACKAGE_SIZE;	
		pMem=(TMallocCtrl *)malloc(dwSize);
		
		if((DWORD)pMem != NULLP)
			MemProcessor(pMem,dwSize,0,dwCheckID);
	}	
	if((DWORD)pMem == NULLP)
	{
		SM_V(MPV_MEM);
		if(gdwRunCount>(60*60*1000))
		{
			SystemReset("无足够内存");
		}
		bNoMem = TRUE;
		return (void*)0;
	}	
	AddToAlloc(pMem);
	
	SM_V(MPV_MEM);
	pdwBuf=(DWORD *)( ((BYTE*)pMem) + sizeof(TMallocCtrl) );
	for(i=0;i<dwMemSize/4;i++)
		pdwBuf[i]=0;
	return (void*)pdwBuf;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : LittleMalloc
//	函数功能 : 小内存分配
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : TMallocCtrl* 分配成功的带控制头的内存地址
//	参数说明 : TMallocCtrl *pFree,要分配的带控制头的内存地址
//				DWORD dwMemSize, 内存大小
//				DWORD dwCheckID，内存ID
///////////////////////////////////////////////////////////////
TMallocCtrl* LittleMalloc(TMallocCtrl *pFree,DWORD dwMemSize,DWORD dwCheckID)
{
DWORD dwBest=0xFFFFFFFF;
BYTE *pbPtr;	
TMallocCtrl *pMem,*pBest=NULL;
TMallocCtrl *pNext=pFree;
//重新分配	

	while(pNext != NULL)
	{
		if(pNext->dwSize == dwMemSize)
		{
			DelFromFree(pNext);
			pNext->wCheckID = (WORD)dwCheckID;
			return (pNext);
		}
		if(pNext->dwSize > dwMemSize)
		{
			if(pNext->dwSize < dwBest)
			{
				dwBest	= pNext->dwSize;
				pBest	= pNext;
			}
		}
		pNext	= pNext->pNext;
	}
	/* pFree->pNext == NULLP*/
	if(pBest)
	{/*有最佳小碎片*/
		DelFromFree(pBest);
		if( dwBest - dwMemSize > MINI_FRAGMENT_SIZE)
		{/*剩余空间大于最小碎片，保留剩余部分*/
			/*调整pBest大小为dwMemSize*/
			MemProcessor(pBest,
				dwMemSize+MEM_PACKAGE_SIZE,
				0,dwCheckID);

			/*剩余空间等待下次分配*/
			pbPtr=(BYTE*)pBest;
			pbPtr+=dwMemSize+MEM_PACKAGE_SIZE;
			
			MemProcessor((TMallocCtrl*)pbPtr,
				(dwBest+MEM_PACKAGE_SIZE)-(MEM_PACKAGE_SIZE+dwMemSize),
				0,MMID_ALLOC);
			AddToFree((TMallocCtrl*)pbPtr);
		}
		
		return (pBest);
	}
	/*完全没有合适的空闲队列*/
	pMem=(TMallocCtrl *)malloc(MAX_LITTLEMEM_BUF);
#if(MOS_MSVC)
	pVirtualRam=pMem;
#endif		
	if(pMem == NULLP)
	{
		return (TMallocCtrl *)0;
	}	
	MemProcessor(pMem,MAX_LITTLEMEM_BUF,0,MMID_ALLOC);
	AddToFree(pMem);
	return LittleMalloc(pMem,dwMemSize,dwCheckID);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MemFree
//	函数功能 : 内存释放
//	处理过程 : 
//	备    注 : 接口函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : void *pMem 要释放的内存空间
///////////////////////////////////////////////////////////////
void MemFree(void *pMem)
{
TMallocCtrl *pMCtrl;

	if((DWORD)(pMem) == NULLP)
		return;

	if((DWORD)pMem%4)
		return;

	pMCtrl=(TMallocCtrl*)((DWORD)pMem-sizeof(TMallocCtrl));
	
	if(pMCtrl->dwBeginID != MEMBEGIN)
	{/*通过系统malloc分配的内存*/
		free(pMem);
		pMem	= NULLP;
		return;
	}
//	gdwMemNeed-= pMCtrl->dwSize;
	gdwMemNeedHT -= pMCtrl->dwSize+MEM_PACKAGE_SIZE;
	
	SM_P(MPV_MEMFREE);

	if(pMCtrl->wNvID == 0 )
	{//NOT NVRAM
		if(pMCtrl->dwSize >=MAX_LITTLEMEM_SIZE )
		{
			DelFromAlloc(pMCtrl);
			//*通过系统malloc分配的内存*/
			free(pMCtrl);
			SM_V(MPV_MEMFREE);
			pMem	= NULLP;
			return;
		}
	}
	
	DelFromAlloc(pMCtrl);
	AddToFree(pMCtrl);
	SM_V(MPV_MEMFREE);
	pMem	= NULLP;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : MemProcessor
//	函数功能 : 为一段内存加识别标记
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD
//	参数说明 : TMallocCtrl *pMem,
//				DWORD dwAllSize,
//				WORD  wNvID,
//				DWORD dwCheckID
///////////////////////////////////////////////////////////////
DWORD MemProcessor(TMallocCtrl *pMem,DWORD dwAllSize,WORD wNvID,DWORD dwCheckID)
{
DWORD ChangeFlag=0;
TMallocCtrl *pMemCtrl=(TMallocCtrl *)pMem;	
TMemEndCtrl *pEndCtrl;
BYTE *pbBuf=(BYTE*)pMem;
DWORD dwUsefulSize;
DWORD *pUseful;

	pUseful=(DWORD*)(pbBuf+sizeof(TMallocCtrl));
	dwUsefulSize=dwAllSize-MEM_PACKAGE_SIZE;

	pbBuf+=dwAllSize-sizeof(TMemEndCtrl);
	pEndCtrl=(TMemEndCtrl*)pbBuf;

	if(pMemCtrl->dwBeginID != MEMBEGIN)
	{
		pMemCtrl->dwBeginID = MEMBEGIN;
		ChangeFlag|=MCF_BEGIN;
	}
	if(pMemCtrl->wCheckID != dwCheckID)
	{
		pMemCtrl->wCheckID = (WORD)dwCheckID;
		ChangeFlag|=MCF_CHECKID;
	}
	if(pMemCtrl->dwSize != dwUsefulSize)
	{
		pMemCtrl->dwSize = dwUsefulSize;
		ChangeFlag|=MCF_SIZE;
	}
	if(pMemCtrl->wNvID != wNvID)
	{
		pMemCtrl->wNvID = wNvID;
		ChangeFlag|=MCF_NVID;
	}
	if(pEndCtrl->dwEndID != MEMEND)
	{
		pEndCtrl->dwEndID = MEMEND;
		ChangeFlag|=MCF_END;
	}
	
	pMemCtrl->pNext=NULLP; //后续队列为空
	pMemCtrl->pPre=NULLP;
	return 	ChangeFlag;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AddToAlloc
//	函数功能 : 添加到已分配内存链表中
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : TMallocCtrl*pMem
///////////////////////////////////////////////////////////////
void AddToAlloc(TMallocCtrl*pMem)
{
	pAllocedTail->pNext=pMem;
	pMem->pPre=pAllocedTail;
	pMem->pNext=NULLP;
	pAllocedTail=pMem;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DelFromAlloc
//	函数功能 : 从已分配内存链表中删除
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : TMallocCtrl *pMem
///////////////////////////////////////////////////////////////
void DelFromAlloc(TMallocCtrl *pMem)
{
TMallocCtrl *pNext;
TMallocCtrl *pPre;
	
	pNext=pMem->pNext;
	pPre=pMem->pPre;
	
	/*防止在其它地方出错*/
	pMem->pNext=NULLP;
	pMem->pPre=NULLP; 

	pPre->pNext=pNext;
	
	if(pNext==NULLP) /*最后一个队列*/
	{
		pAllocedTail=pPre; 
	}
	else
	{
		pNext->pPre=pPre;
	}
}


///////////////////////////////////////////////////////////////
//	函 数 名 : AddToFree
//	函数功能 : 加入到空闲队列
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : TMallocCtrl *pMem
///////////////////////////////////////////////////////////////
void AddToFree(TMallocCtrl *pMem)
{
TMallocCtrl *pNext;
	
	
	pNext=gFree.pNext;
	if(pNext)
		pNext->pPre=pMem;
	
	pMem->pNext=pNext;
	pMem->pPre=&gFree;
	gFree.pNext=pMem;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DelFromFree
//	函数功能 : 从空闲队列中删除
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : TMallocCtrl *pMem
///////////////////////////////////////////////////////////////
void DelFromFree(TMallocCtrl *pMem)
{
TMallocCtrl *pNext;
TMallocCtrl *pPre;
	
	pNext=pMem->pNext;
	pPre=pMem->pPre;
	
	/*防止在其它地方出错*/
	pMem->pNext=NULLP;
	pMem->pPre=NULLP; 

	if(pPre)
		pPre->pNext=pNext;
	
	if(pNext) /*最后一个队列*/
		pNext->pPre=pPre;
}

#if(NVRAM_USER_SIZE )
///////////////////////////////////////////////////////////////
//	函 数 名 : NvAlloc
//	函数功能 : 从不掉电RAM中分配内存
//	处理过程 : 
//	备    注 : 接口函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void* 
//	参数说明 : DWORD dwMemSize,要分配的内存大小
//				DWORD dwCheckID，该内存的ID，用于查错。
///////////////////////////////////////////////////////////////
void* NvAlloc(DWORD dwMemSize,DWORD dwCheckID)
{
DWORD dwRealMemSize; //实际内存大小（能被4整除）	
DWORD dwErrFlag;
DWORD dwErrMap;
TMallocCtrl *pMc;
void *RetPtr;

	dwMemSize=((dwMemSize+3)/4)*4; /*转换成4的倍数*/
	dwRealMemSize=dwMemSize+MEM_PACKAGE_SIZE;

	gdwNvNeed+=dwRealMemSize;

	if(dwMemSize==0)
		return NULLP;
	
	if(dwNVRamBase==0)
		return MemAlloc(dwMemSize,dwCheckID);


	
	SM_P(MPV_NVMEM);	

	if(dwNVRamSize < dwRealMemSize )	
	{//NVRAM不够用
		if(!bNvRamEmpty)
		{
			bNvRamEmpty=TRUE;
			Trace("分配ID=%d Size=%d的NVRAM失败",dwCheckID,dwRealMemSize);
		}
		SM_V(MPV_NVMEM);
		return MemAlloc(dwMemSize,dwCheckID);
	}

	gdwRealNvAlloced += dwRealMemSize;

	pMc=(TMallocCtrl *)(dwNVRamBase-gdwRealNvAlloced);

	RetPtr=(void*)(&pMc[1]);
	dwNVRamSize -= dwRealMemSize;

	dwErrFlag=MemProcessor(pMc,dwRealMemSize,gwNvID,dwCheckID);
	AddToAlloc(pMc);
	gwNvID++;
	
	SM_V(MPV_NVMEM);

	if(dwErrFlag==0)
	{
		return RetPtr;
	}

	memset(RetPtr,0,dwMemSize);
	
	if(gdwNvErrID&MCF_SIZE)
		return RetPtr;

	dwErrMap=gdwNvErrID^dwErrFlag;

	if(dwErrMap)
	{
		gdwNvErrID|=dwErrMap;
		if(dwErrMap&MCF_SIZE)
		{
//.			Trace("ID=%d的NVRAM重新分配大小，可能有参数变化",dwCheckID);
			return RetPtr;
		}
		if(dwErrMap&MCF_END)
		{
			Trace("ID=%d的NVRAM冲内存",dwCheckID);
		}
	}

	return RetPtr;
}

#else

void *NvAlloc(DWORD dwMemSize,DWORD dwCheckID)
{
	return MemAlloc(dwMemSize,dwCheckID);
}

#endif

#if(MFUN_MEMWATCH)	
///////////////////////////////////////////////////////////////
//	函 数 名 : MemChecker
//	函数功能 : 内存检测，用于检查有无内存溢出现象
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD 如果无异常，则返加0，否则返回非0值
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD MemChecker(void)
{
TMallocCtrl *pMem;
TMemEndCtrl *pEnd;
DWORD *pdwPtr;
#if(!MOS_MSVC)
//加速运行速度
	if(ErrID & MCF_BEGIN )
		return ErrID;
#endif	
	pMem=gAlloced.pNext;
	while(pMem)
	{
		if(pMem->dwBeginID!=MEMBEGIN)
		{
			if(!(ErrID & MCF_BEGIN))
			{
				ErrID |= MCF_BEGIN;
				Trace("%X处有冲内存现象",(DWORD)pMem);
			}
			return ErrID;
		}

		pdwPtr=(DWORD*)&pMem[1];
		pEnd=(TMemEndCtrl*)&pdwPtr[ pMem->dwSize/4];
		if(pEnd->dwEndID!=MEMEND)
		{
			if(!(ErrID & MCF_END))
			{
				ErrID |= MCF_END;
				Trace("ID=%d的内存有冲内存现象",pMem->wCheckID);
			}
			return ErrID;
		}
		pMem=pMem->pNext;	
	}//while(pMem)
	return 0;
}
#endif
