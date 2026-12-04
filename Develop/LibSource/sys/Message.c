///////////////////////////////////////////////////////////////
//	文 件 名 : Msg.c
//	文件功能 : 消息处理函数
//	作    者 : 吴成谱
//	创建时间 : 2005年3月7日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

#if(MFUN_MSG)
///////////////////////////////////////////////////////////////
//	函 数 名 : PostMsg
//	函数功能 : 发送消息
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年3月7日
//	返 回 值 : void
//	参数说明 : 
//				TMsg *pMsg //消息实体指针
//  参数的用法：
///////////////////////////////////////////////////////////////
void PostMsg(DWORD dwDTKID,TMsg *pMsg)
{
TTask *pDTK=(TTask *)GethTaskEx(dwDTKID);
TTask *pSTK=(TTask *)GethTask();
TMsg *p;
WORD wNum;

	p	= &pDTK->Message[pDTK->dwMsgWritePtr%MAX_MESSAGE_NUM];
	memcpy(p,pMsg,sizeof(TMsg));
	p->dwSTKID	= pSTK->dwTKID;

	pDTK->dwMsgWritePtr++;
	wNum	= (WORD)(pDTK->dwMsgWritePtr-pDTK->dwMsgReadPtr);
	if(wNum >= MAX_MESSAGE_NUM)
		pDTK->dwMsgReadPtr	= pDTK->dwMsgWritePtr-MAX_MESSAGE_NUM;
	ev_send(pDTK->dwTKID,EV_MESSAGE);//唤醒任务
}

/**************************************************************
 *	函 数 名 : RecMsg
 *	函数功能 : 接收消息
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : wcp
 *	时    间 : 2007年11月29日
 *	返 回 值 : BOOL
 *	参数说明 : TMsg *pMsg
**************************************************************/
BOOL RecMsg (TMsg *pMsg)
{
TTask *pTK=(TTask *)GethTask();//自已的任务句柄
TMsg *p;

	if(pTK->dwMsgReadPtr == pTK->dwMsgWritePtr)
		return FALSE;
	p	= &pTK->Message[pTK->dwMsgReadPtr% MAX_MESSAGE_NUM];

	memcpy(pMsg,p,sizeof(TMsg));
	pTK->dwMsgReadPtr++;
	return TRUE;
}

void ClrMsgBuf(void)
{
TTask *pTK=(TTask *)GethTask();//自已的任务句柄

	pTK->dwMsgReadPtr = pTK->dwMsgWritePtr;
}
#endif

