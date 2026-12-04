#include "Flats.h"
#if(MOS_MSVC)
#include <time.h>
#endif

#define APPINFO		"/etc/df6203info"	//本定义不要更改

typedef struct{
	char *pExt; //扩展名
	char *pDir; //目录名
}TDirName;

typedef struct{
	char szName[20];
	BYTE cAttrib;
	BYTE FileLenHH;
	BYTE FileLenHL;
	BYTE FileLenLH;
	BYTE FileLenLL;
	BYTE DateHi;
	BYTE DateLo;
	BYTE TimeHi;
	BYTE TimeLo;
	BYTE MSec;
}PACK TDirList;

const TDirName pDN[]={
	{".NVM",DATA_PATH"/NVRAM/"},
	{".CI",DATA_PATH"/CURV/"},
	{".AI",DATA_PATH"/CURV/"},
	{".DAY",DATA_PATH"/DAYS/"},
	{".MON",DATA_PATH"/MONS/"},
	{".DAI",DATA_PATH"/DAYS/"},
	{".DCI",DATA_PATH"/DAYS/"},
	{".MAI",DATA_PATH"/MONS/"},
	{".MCI",DATA_PATH"/MONS/"},
	{".MXL",DATA_PATH"/MONS/"},
	{".DAT",DATA_PATH"/PARA/"},
	{".CFG",DATA_PATH"/PARA/"},
	{".INI",DATA_PATH"/PARA/"},	
	{".FWD",DATA_PATH"/FWD/"},
	{".gz",DATA_PATH"/UPDATE/"},
	{".bin",DATA_PATH"/UPDATE/"},
	{".dat",DATA_PATH"/UPDATE/"},
	{".txt",DATA_PATH"/UPDATE/"},
	{0,0},
};

const char *pSysDir[]={
	DATA_PATH"/NVRAM",
	DATA_PATH"/INFO",
	DATA_PATH"/UPDATE",
	DATA_PATH"/CURV",
	DATA_PATH"/DAYS",
	DATA_PATH"/MONS",
	DATA_PATH"/PARA",
	DATA_PATH"/PARABAK",
	DATA_PATH"/FWD",
	NULLP,
};
//删除计量相关文件用于清除参数
void DeleteMeterFile(void)
{
#if(MOS_LINUX)
	system("rm -f "DATA_PATH"/CURV/*");
	system("rm -f "DATA_PATH"/MONS/*");
	system("rm -f "DATA_PATH"/DAYS/*");
#endif
	return;
}
static void UpFileCheck(void)
{
TFileRead FR;
BYTE i;

	//初始化程序信息
	for(i=0;i<6;i++)
		Var.AppInfo[i] = 0;	
	FR.iszName	= APPINFO;
	FR.idwOffset= 4;
	FR.idwBufLen= 6;
	FR.ipvBuf	= Var.AppInfo;
	FileRead(&FR);
}

void MakeSystemDir(void)
{
int i=0;
DIR *dir;

	UpFileCheck();
	dir	= opendir(DATA_PATH);
	if(NULLP == dir)						
		mkdir(DATA_PATH,0755);
	else
		closedir(dir);
	while(pSysDir[i])
	{
		dir	= opendir(pSysDir[i]);	
		if(dir == NULLP)
			mkdir((char *)pSysDir[i],0755);
		else
			closedir(dir);
		i++;
	}
}

DWORD ReadDir(TReadDir *pRD)
{
char filename[100]=DATA_PATH;//.=pRD->iszName;
char filetmp[100];//.=pRD->iszName;
DWORD offset=pRD->idwOffset;
DWORD length=pRD->idwBufLen;
TDirList *pDL=(TDirList *)pRD->ipvBuf;
DWORD *len=&pRD->odwReadLen;
DIR *dir;
struct dirent *ptr;
int i=0,nReallen=0,nstrlen;
struct stat buf;
struct tm *p;
WORD wDate,wTime;

	pRD->odwReadLen=0;
	if((pRD->iszName[0] != '\\')||(pRD->iszName[1] != 0))
		strcat(filename,pRD->iszName);
	while(filename[i]!=0)
	{
		if(filename[i] == '\\')
			filename[i] = '/';
		i++;
	}
	i	= 0;
	dir	= opendir(filename);
	if(NULLP == dir)
	{
		*len	= 0;
		return 0;
	}
	nstrlen	= strlen(filename);
	if(filename[nstrlen-1] != '/')
		strcat(filename,"/");
	while((ptr=readdir(dir))!=NULL)
	{
		i++;
		if(i <= (int)offset)
			continue;
		strcpy(pDL->szName,ptr->d_name);
		strcpy(filetmp,filename);
		strcat(filetmp,ptr->d_name);
		stat(filetmp,&buf);
		if(S_ISDIR(buf.st_mode))
			pDL->cAttrib	= 0x10;//pFDT->cAttributes;
		else
			pDL->cAttrib	= 0x20;//pFDT->cAttributes;

		pDL->FileLenHH	= HHBYTE(buf.st_size); 
		pDL->FileLenHL	= HLBYTE(buf.st_size); 
		pDL->FileLenLH	= LHBYTE(buf.st_size); 
		pDL->FileLenLL	= LLBYTE(buf.st_size); 

		p	= localtime(&buf.st_mtime);
		wDate	= (p->tm_year%100+20)<<9;
		wDate	+= (p->tm_mon+1)<<5;
		wDate	+= p->tm_mday;	
		pDL->DateHi = HIBYTE(wDate);
		pDL->DateLo = LOBYTE(wDate);
		
		wTime		= p->tm_hour<<11;
		wTime		+= p->tm_min<<5;
		wTime		+= p->tm_sec/2;
		pDL->TimeHi=HIBYTE(wTime);
		pDL->TimeLo=LOBYTE(wTime);
		if(p->tm_sec%2)
			pDL->MSec = 100; 
		pDL++;
		nReallen	+= sizeof(TDirList);
		if((nReallen+sizeof(TDirList)) > length)
			break;
	}
	closedir(dir);
	*len	= nReallen;
	return 0;
}

DWORD FileRead(TFileRead *pR)
{
int fb;

	if ((fb = open(pR->iszName, O_RDONLY)) < 0) 
	{
		Trace("FileRead 打开 %s 文件失败", pR->iszName);
		return -1;
	}
	lseek(fb, pR->idwOffset, SEEK_SET);
	pR->odwReadLen = read(fb, pR->ipvBuf, pR->idwBufLen );
	close(fb);
	return 0;	
}

int FileLock( int fd )
{
struct flock lock = {0};

	lock.l_whence	= SEEK_SET;
	lock.l_type		= F_WRLCK;
	return fcntl( fd, F_SETLKW, &lock );	
}

int FileUnlock( int fd )
{
struct flock lock = {0};

	lock.l_whence	= SEEK_SET;
	lock.l_type		= F_UNLCK;
	return fcntl( fd, F_SETLKW, &lock );
}

DWORD FileWrite(TFileWrite *pW)
{
int fb, nRet;
int nWRLen=0;

	if ((fb = open(pW->iszName, O_CREAT|O_WRONLY,0666 )) < 0) 
	{
		Trace("FileWrite 打开 %s 文件失败", pW->iszName);
		return -1;
	}
	if(FileLock(fb) < 0)
	{
		close(fb);
		return -1;
	}
	if( (nRet=lseek(fb, pW->idwOffset, SEEK_SET)) < 0 )
	{
		FileUnlock(fb);
		Trace("FileWrite %s 文件偏移%d失败", pW->iszName, pW->idwOffset);
		nRet = close(fb);
		return -1;
	}
	nWRLen = write( fb, pW->ipvBuf, pW->idwBufLen );
	FileUnlock(fb);
	if (nWRLen!=(int)pW->idwBufLen) 
	{
		Trace("FileWrite %s 文件失败", pW->iszName);
	}
	nRet = close(fb);
	return 0;
}

BOOL GetFileLen(TGetFileLen *pGFL)
{
char *pFileName=pGFL->iszName;
DWORD *pfilesize=&pGFL->odwLen; 
int fd;

	*pfilesize	= 0;
	if( (fd=open(pFileName, O_RDONLY,0600))<0 )
	{
		return FALSE;
	}
	*pfilesize = lseek(fd, 0, SEEK_END);
	close(fd);
	return TRUE;
}

BOOL GetFileFullName(char *szfileName,char *szFullName)
{
int i=0;

	while(pDN[i].pExt )
	{
		if(strstr( szfileName, pDN[i].pExt ) != 0)
		{
			strcpy(szFullName,pDN[i].pDir);
			strcat(szFullName,szfileName);
			return TRUE;
		}
		i++;
	}
	strcpy(szFullName,DATA_PATH"/INFO/");
	strcat(szFullName,szfileName);
	return TRUE;
}

DWORD FileDelete(char * pFileName)
{
//..加入路径支持(禁止删除其他路径文件)

	remove( pFileName );
	return 0;
}

DWORD FileSetLen(char *pFileName,DWORD dwFileSize,BOOL bFill)
{
int fd;
char *byFill;
DWORD dwSegLen=4096;

	if ( (fd=open(pFileName, O_CREAT|O_WRONLY|O_TRUNC,0600))<0 )
	{
		return MF_DOSERR;
	}
	byFill = (char*)MemAlloc(dwSegLen, MMID_DOS1);
	lseek(fd, 0, SEEK_SET);
	while(dwFileSize)
	{
		if(dwFileSize < dwSegLen)
			dwSegLen = dwFileSize;
		if(write(fd, byFill, dwSegLen) < 0)
		{
			close(fd);
			MemFree(byFill);
			return MF_NOSPACE;
		}
		dwFileSize -= dwSegLen;
	}
	close(fd);
	MemFree(byFill);
	return 0;
}

DWORD FileRename(char *szOldFileName,char *szNewFileName)
{
int n = rename( szOldFileName, szNewFileName );

	return n;
}

DWORD Format(BYTE mode)
{
	return 0;
}

BOOL FileGetInfo(char *FileName,TFileInfo *pFI)
{
int fd;
struct stat st;
struct tm *pTime;

	if ( (fd=open(FileName, O_RDONLY,0777))<0 )
	{//文件不存在
		return FALSE;
	}
	close(fd);
	stat( FileName, &st);
	pTime = localtime( &st.st_mtime);
	pFI->FileLen	= st.st_size;
	pFI->Time.wYear = pTime->tm_year+1900; //1900基准
	pFI->Time.Mon	= pTime->tm_mon+1;//0-11
	pFI->Time.Day	= pTime->tm_mday;
	pFI->Time.Hour	= pTime->tm_hour;
	pFI->Time.Min	= pTime->tm_min;
	pFI->Time.Sec	= pTime->tm_sec;
	pFI->Time.wMSec	= 0;
	return TRUE;
}

void GetCFInfo(TCFInfo *pCFI)
{
	pCFI->FatType = 16;
	pCFI->dwFreeBytes =0x2000000;
	pCFI->dwUsedBytes =0x4000000;
	pCFI->dwBadBytes =0;
}

BOOL FileCopy(char *pSFileName,char *pDFileName)
{
int fd,fb;
#define _MAX_BUF_ 4096
BYTE *pFileBuf;
int real_read_len;
struct utimbuf utimetmp;
struct stat st;

	pFileBuf	= MemAlloc(_MAX_BUF_,MMID_DOS1);
	if(NULLP == pFileBuf)
		return FALSE;
	stat( pSFileName, &st);
	if( (fd=open(pSFileName, O_RDONLY,0600))<0 )
	{
		MemFree(pFileBuf);
		return FALSE;
	}
	//删除目标文件
	remove( pDFileName );
	if ((fb = open(pDFileName, O_CREAT|O_WRONLY,0644)) < 0) 
	{
		close(fd);
		MemFree(pFileBuf);
		return FALSE;
	}
	lseek(fd, 0, SEEK_SET);
	lseek(fb, 0, SEEK_SET);
	FileLock(fb);
	while((real_read_len=read(fd,pFileBuf,_MAX_BUF_)) > 0)
	{
		write(fb,pFileBuf,real_read_len);
	}
	FileUnlock(fb);
	MemFree(pFileBuf);
	close(fb);
	close(fd);
	utimetmp.actime	= st.st_atime;
	utimetmp.modtime= st.st_mtime;
	#if(!MOS_MSVC)
	utime(pDFileName,&utimetmp);
	#endif
	return TRUE;
}

BOOL CompFile(char *szSoure,char *szTarget)
{
TFileInfo SoureFile,TargetFile;

	if(!FileGetInfo(szSoure,&SoureFile))
		return FALSE;
	if(!FileGetInfo(szTarget,&TargetFile))
		return FALSE;

	if(TimeComp(&SoureFile.Time,&TargetFile.Time)>5 || TimeComp(&SoureFile.Time,&TargetFile.Time)<-5)
	{
		return FALSE;
	}
	return (SoureFile.FileLen == TargetFile.FileLen);
}
//DWORD num=0;
DWORD FileAppend(TFileAppend *pA,DWORD dwMaxSize)
{//OK
TGetFileLen DGL;
TFileWrite	DW;
char pDFileName[50];
	DGL.iszName=pA->iszName;
	GetFileLen(&DGL);

	if(dwMaxSize)
	{
		if(DGL.odwLen >= dwMaxSize)
		{
			sprintf(pDFileName,"%s%s",DGL.iszName,".bak");
			remove( pDFileName );			

			MySleep(20);

			FileRename(DGL.iszName,pDFileName);

			DW.idwOffset = 0;
		}
		else
		{
			sysSaveSysInfo(); //同时保存当前trace
			DW.idwOffset = DGL.odwLen;
		}
	}

	DW.iszName = pA->iszName;
	DW.ipvBuf = pA->ipvBuf ;
	DW.idwBufLen = pA->idwBufLen; 
	return FileWrite(&DW);
}

DWORD FileUpDate(TFileAppend *pA)
{
TGetFileLen DGL;
TFileWrite	DW;

	DGL.iszName=pA->iszName;
	GetFileLen(&DGL);
	DW.idwOffset = DGL.odwLen;
	DW.iszName = pA->iszName;
	DW.ipvBuf = pA->ipvBuf ;
	DW.idwBufLen = pA->idwBufLen; 
	return FileWrite(&DW);
}
