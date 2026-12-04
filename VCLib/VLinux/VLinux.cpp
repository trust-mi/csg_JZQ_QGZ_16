// VLinuxC.cpp: implementation of the VLinuxC class.
//
//////////////////////////////////////////////////////////////////////
#include <stdafx.h>
#include "VLinux.h"
#include "Flats.h"
#include <wtypes.h>

extern "C" 
{
	unsigned  char HZK[];
	void Lcd_RedrawAll(void);
	BYTE RstDogFlag;  //¸´Î»¹·×´Ì¬
	void MSVCTrace(char *Msg);
	BOOL VOS_SetTimer(DWORD dwTimerID,DWORD dwMSTime);
	void VOS_KillTimer(HPARA hTask,ULONG tmid);
	BOOL Win_GetTime(HPARA hTime);
}

void FreeTasksRC(void);

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

VLinux::VLinux()
{

}

VLinux::~VLinux()
{

}

void FreeTasksRC(void)
{
//CVSerial *pVS;
TPort *pPort=gpPort;
/*
	for(i=0;i<Var.wTaskNum;i++)
	{
		if (!gpTask[i].bValid)
		{
			continue;
		}
		pthread_cancel( gpTask[i].tht );
		pthread_join( gpTask[i].tht, NULLP );
	}
*/
/*	for(i=0;i<Var.wPortNum;i++,pPort++ )
	{
		if(pPort->pDrvInfo==NULLP)
			continue;
		if(pPort->pDrvInfo->hUser == NULLP)
			continue;
		pVS=(CVSerial *)pPort->pDrvInfo->hUser;
		//pVS->OnReset();
		::SendMessage( pVS->m_hWnd, WM_QUIT, 0, 0 );
		delete pVS;
		pPort->pDrvInfo->hUser =NULLP;
	}
*/	
}

void MSVCTrace(char *Msg)
{
	TRACE(Msg);
}

BOOL Win_GetTime(HPARA hTime)
{
SYSTEMTIME Systime;
TTime *pTM=(TTime *)hTime;
CTime Time;
	Time = CTime::GetCurrentTime();

	DWORD rc=	Time.GetAsSystemTime(Systime);
	
	pTM->wYear=Systime.wYear;
	pTM->Mon=(BYTE)Systime.wMonth;
	pTM->Day=(BYTE)Systime.wDay;
	pTM->Hour=(BYTE)Systime.wHour;
	pTM->Min=(BYTE)Systime.wMinute;
	pTM->Sec=(BYTE)Systime.wSecond;
	pTM->wMSec=Systime.wMilliseconds;

	return TRUE;
}

void Window_OnKey(DWORD dwKey)
{
	outdw(KEY_CS, dwKey);
}


F_pthread_create pthread_create;
F_pthread_self	pthread_self;
F_pthread_attr_getstackaddr pthread_attr_getstackaddr;
F_pthread_attr_setstackaddr pthread_attr_setstackaddr;
F_pthread_attr_getstacksize pthread_attr_getstacksize;
F_pthread_attr_setstacksize pthread_attr_setstacksize;
//F_sleep sleep;
F_pthread_exit pthread_exit;
F_pthread_join pthread_join;
F_sched_yield sched_yield;
F_pthread_getspecific pthread_getspecific;
F_pthread_setspecific pthread_setspecific;
F_pthread_key_create pthread_key_create;
F_pthread_key_delete pthread_key_delete;
F_pthread_once pthread_once;
F_nanosleep nanosleep;
F_usleep usleep;
F_pthread_mutex_destroy pthread_mutex_destroy;
F_pthread_mutex_init pthread_mutex_init;
F_pthread_mutex_lock pthread_mutex_lock;
F_pthread_mutex_trylock pthread_mutex_trylock;
F_pthread_mutex_unlock pthread_mutex_unlock;
F_pthread_mutexattr_destroy pthread_mutexattr_destroy;
F_pthread_mutexattr_init pthread_mutexattr_init;
F_pthread_attr_setdetachstate pthread_attr_setdetachstate;

F_pthread_attr_getschedpolicy pthread_attr_getschedpolicy;
F_pthread_attr_setschedpolicy pthread_attr_setschedpolicy;
F_pthread_attr_getschedparam pthread_attr_getschedparam;
F_pthread_attr_setschedparam pthread_attr_setschedparam;
F_sched_get_priority_max sched_get_priority_max;
F_sched_get_priority_min sched_get_priority_min;
F_pthread_attr_init pthread_attr_init;
F_pthread_attr_destroy pthread_attr_destroy;

F_sem_init sem_init;
F_sem_wait sem_wait;
F_sem_post sem_post;
F_sem_destroy sem_destroy;

F_open open;
F_close close;
F_lseek lseek;
F_read read;
F_write write;
F_fcntl fcntl;
F_stat stat;
//F_pread pread;
//F_pwrite pwrite;

//F_remove remove;
F_mkdir mkdir;
F_rmdir rmdir;
//F_localtime localtime;
F_ioctl ioctl;

//termio
F_tcgetattr tcgetattr;
F_tcsetattr tcsetattr;
F_tcsendbreak tcsendbreak;
F_tcdrain tcdrain;
F_tcflush tcflush;
F_tcflow tcflow;
F_cfsetispeed cfsetispeed;
F_cfsetospeed cfsetospeed;
F_cfmakeraw	cfmakeraw;
//socket
F_select select;
F_accept accept;
F_bind bind;
F_connect connect;
F_getpeername getpeername;
F_getsockname getsockname;
F_listen listen;
F_recv recv;
F_recvfrom recvfrom;
F_recvmsg recvmsg;
F_send send;
F_sendmsg sendmsg;
F_sendto sendto;
F_setsockopt setsockopt;
F_getsockopt getsockopt;
F_shutdown shutdown;
F_socket socket;
F_socketpair socketpair;
F_ntohl ntohl;
F_ntohs ntohs;
F_htonl htonl;
F_htons htons;
F_inet_aton inet_aton;
F_inet_ntoa inet_ntoa;
F_opendir opendir;
F_readdir readdir;
F_closedir closedir;

/* Non posix calls */
F_pthread_suspend pthread_suspend;
F_pthread_continue pthread_continue;

HMODULE g_hcygWinDll=NULLP;
typedef void (*F_cygwin_dll_init)(void);
F_cygwin_dll_init cygwin_dll_init;

#define GET_PROC_ADDR(proc) (proc=(F_##proc)GetProcAddress( g_hcygWinDll, #proc ))

BOOL VLinux_Init(void)
{
	g_hcygWinDll = LoadLibrary( "cygwin1.dll" );
	if (g_hcygWinDll==NULLP)
	{
		return FALSE;
	}
	GET_PROC_ADDR(cygwin_dll_init);
	cygwin_dll_init();

	GET_PROC_ADDR(pthread_create);
	GET_PROC_ADDR(pthread_self);
//	GET_PROC_ADDR(sleep);
	GET_PROC_ADDR(pthread_exit);
	GET_PROC_ADDR(pthread_join);
	GET_PROC_ADDR(pthread_mutex_destroy);
	GET_PROC_ADDR(pthread_mutex_unlock);
	GET_PROC_ADDR(pthread_mutex_lock);
	GET_PROC_ADDR(pthread_mutex_init);
	GET_PROC_ADDR(sched_yield);
	GET_PROC_ADDR(pthread_getspecific);
	GET_PROC_ADDR(pthread_setspecific);
	GET_PROC_ADDR(pthread_key_create);
	GET_PROC_ADDR(pthread_key_delete);
	GET_PROC_ADDR(pthread_once);
	GET_PROC_ADDR(nanosleep);
	GET_PROC_ADDR(usleep);
	GET_PROC_ADDR(pthread_suspend);
	GET_PROC_ADDR(pthread_continue);
	GET_PROC_ADDR(pthread_mutex_destroy);
	GET_PROC_ADDR(pthread_mutex_init);
	GET_PROC_ADDR(pthread_mutex_lock);
	GET_PROC_ADDR(pthread_mutex_unlock);
	GET_PROC_ADDR(pthread_mutexattr_destroy);
	GET_PROC_ADDR(pthread_mutexattr_init);
	GET_PROC_ADDR(pthread_attr_getschedpolicy);
	GET_PROC_ADDR(pthread_attr_setschedpolicy);
	GET_PROC_ADDR(pthread_attr_setdetachstate);
	GET_PROC_ADDR(pthread_attr_getschedparam);
	GET_PROC_ADDR(pthread_attr_setschedparam);
	GET_PROC_ADDR(sched_get_priority_max);
	GET_PROC_ADDR(sched_get_priority_min);
	GET_PROC_ADDR(pthread_attr_init);
	GET_PROC_ADDR(pthread_attr_destroy);
	GET_PROC_ADDR(pthread_attr_getstackaddr);
	GET_PROC_ADDR(pthread_attr_setstackaddr);
	GET_PROC_ADDR(pthread_attr_getstacksize);
	GET_PROC_ADDR(pthread_attr_setstacksize);

	GET_PROC_ADDR(sem_init);
	GET_PROC_ADDR(sem_wait);
	GET_PROC_ADDR(sem_post);
	GET_PROC_ADDR(sem_destroy);
	
	GET_PROC_ADDR(open);
	GET_PROC_ADDR(close);
	GET_PROC_ADDR(lseek);
	GET_PROC_ADDR(read);
	GET_PROC_ADDR(write);
//	GET_PROC_ADDR(pread);
//	GET_PROC_ADDR(pwrite);
	GET_PROC_ADDR(fcntl);
	GET_PROC_ADDR(stat);
//	GET_PROC_ADDR(remove);
	GET_PROC_ADDR(mkdir);
	GET_PROC_ADDR(rmdir);
//	GET_PROC_ADDR(localtime);
	GET_PROC_ADDR(ioctl);
	//termio
	GET_PROC_ADDR(tcgetattr);
	GET_PROC_ADDR(tcsetattr);
	GET_PROC_ADDR(tcsendbreak);
	GET_PROC_ADDR(tcdrain);
	GET_PROC_ADDR(tcflush);
	GET_PROC_ADDR(tcflow);
	GET_PROC_ADDR(cfsetispeed);
	GET_PROC_ADDR(cfsetospeed);
	GET_PROC_ADDR(cfmakeraw);
	GET_PROC_ADDR(select);
	GET_PROC_ADDR(accept);
	GET_PROC_ADDR(bind);
	GET_PROC_ADDR(connect);
	GET_PROC_ADDR(getpeername);
	GET_PROC_ADDR(getsockname);
	GET_PROC_ADDR(listen);
	GET_PROC_ADDR(recv);
	GET_PROC_ADDR(recvfrom);
	GET_PROC_ADDR(recvmsg);
	GET_PROC_ADDR(send);
	GET_PROC_ADDR(sendmsg);
	GET_PROC_ADDR(sendto);
	GET_PROC_ADDR(setsockopt);
	GET_PROC_ADDR(getsockopt);
	GET_PROC_ADDR(shutdown);
	GET_PROC_ADDR(socket);
	GET_PROC_ADDR(socketpair);
	GET_PROC_ADDR(ntohl);
	GET_PROC_ADDR(ntohs);
	GET_PROC_ADDR(htonl);
	GET_PROC_ADDR(htons);
	GET_PROC_ADDR(inet_aton);
	GET_PROC_ADDR(inet_ntoa);
	
	GET_PROC_ADDR(opendir);
	GET_PROC_ADDR(readdir);
	GET_PROC_ADDR(closedir);
	return TRUE;
}

void VLinux_Exit(void)
{
	if (g_hcygWinDll!=NULLP)
	{
		FreeLibrary(g_hcygWinDll);
		g_hcygWinDll = NULLP;
	}
}


