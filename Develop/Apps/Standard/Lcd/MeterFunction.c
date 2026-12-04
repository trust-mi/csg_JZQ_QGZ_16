///////////////////////////////////////////////////////////////
//	文 件 名 : MeterFunction.c 
//	文件功能 : 计量点操作函数
//	作    者 : 孙宏伟
//	创建时间 : 2015年04月20日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "LCDcfg.h"
void OnValidSel(HPARA hObj);
void OnRuleSel(HPARA hObj);
void OnMPPropSel(HPARA hObj);
void OnTypeSel(HPARA hObj);
void OnPortSel(HPARA hObj);
void OnBaudSel(HPARA hObj);
void OnChkSel(HPARA hObj);
void OnDataSel(HPARA hObj);
void OnStopSel(HPARA hObj);
void OnMasterSel(HPARA hObj);
void OnVIPSel(HPARA hObj);
void OnPullSel(HPARA hObj);
void OnConnSel(HPARA hObj);
void TransMeterAddr(const char *szAddr, WORD *rAddrEx, DWORD *rAddr);
void TransCLLAddr( const char *szAddr, BYTE *rCLLAddr, DWORD dwCLLSize);
void TransCLLAddrHex(const char *szAddr, WORD *rAddrEx, DWORD *rAddr);
BOOL IsVipEnough(WORD wMPNo);
///////////////////////////////////////////////////////////////
//	函 数 名 : GetIdleMPNo
//	函数功能 : 从系统中获得一个空余的测量点号
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2011年4月27日
//	返 回 值 : WORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetIdleMPNo(void)
{
WORD wNo; 
TMP *pMP;

   for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)
   {
        pMP = pGetMP(wNo);
		if(pMP->byValid == TRUE)
			continue;
         return wNo;
   }
   return 0xFFFF;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsVipEnough
//	函数功能 : 重点表存储是否已满
//	处理过程 : 
//	备    注 : 
//	作    者 : 孙宏伟
//	时    间 : 2015年5月11日
//	返 回 值 : BOOL  TRUE：已满   FALSE：仍可存储
//	参数说明 : WORD wMPNo ：要设为重点表的计量点号
///////////////////////////////////////////////////////////////
BOOL IsVipEnough(WORD wMPNo)
{
#if(MAX_ZBMULTIMETER_NUM)
TSysCfg *pSysCfg=&gSysCfg;
WORD wI=0,wOldMPNo,wJ;
BOOL bRc=TRUE;

	for(wI=0;wI<20;wI++)
	{
		if(pSysCfg->awVipDev[wI] == wMPNo)
			return FALSE;
	}	
	for(wI=0;wI<20;wI++)
	{
		if((WORD)(pSysCfg->awVipDev[wI]-MP_STARTNO) >= MAX_MP_NUM)
			return FALSE;
	}	
	//重点用户中有无重名的
	for(wI=0;wI<19;wI++)
	{
		wOldMPNo	= pSysCfg->awVipDev[wI];	
		if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
			continue;
		for(wJ=(wI+1);wJ<20;wJ++)
		{
			if(wOldMPNo == pSysCfg->awVipDev[wJ])
			{
				bRc	= FALSE;
				pSysCfg->awVipDev[wJ]	= 0xFFFF;
			}	
		}
	}
	return bRc;
#else
	return FALSE;
#endif
}
/*---------------------------------------------------------------------*/
/* 将字符串表地址转换为WORDDWORD BCD码								   */
/*---------------------------------------------------------------------*/
void TransMeterAddr(const char *szAddr, WORD *rAddrEx, DWORD *rAddr)
{
int nLen, i;
WORD wAddrEx = 0;
DWORD dwAddr =0;
	
	CHECKPTR0(rAddrEx);
	CHECKPTR0(rAddr);
	CHECKPTR0(szAddr);
	
	nLen = strlen(szAddr);
	for(i=0;i<min(nLen,8);i++)
	{
		dwAddr += ((szAddr[nLen-i-1]-'0')<<(4*i));
	}
	for(i=8;i<nLen;i++)
	{
		wAddrEx += ((szAddr[nLen-i-1]-'0')<<(4*(i-8)));
	}
	*rAddrEx = wAddrEx;
	*rAddr = dwAddr;
}


/*---------------------------------------------------------------------*/
/* 将字符串表地址转换为WORDDWORD HEX码								   */
/*---------------------------------------------------------------------*/
void TransCLLAddrHex(const char *szAddr, WORD *rAddrEx, DWORD *rAddr)
{
char Hex[16]={'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
int nLen, i ,iHex;
WORD wAddrEx = 0;
DWORD dwAddr =0;
char Ch;
	
	CHECKPTR0(rAddrEx);
	CHECKPTR0(rAddr);
	CHECKPTR0(szAddr);

	nLen = strlen(szAddr);
	for(i=0;i<min(nLen,8);i++)
	{
		Ch = szAddr[nLen-i-1];
		for(iHex = 0;iHex<16;iHex++)
		{
			if (Hex[iHex] == Ch)
			{
				dwAddr += (iHex<<(4*i));
				break;
			}
		}
		if (iHex>16)
		{
			dwAddr = 0;
		}
	}

	for(i=8;i<nLen;i++)
	{
		Ch = szAddr[nLen-i-1];
		for(iHex = 0;iHex<16;iHex++)
		{
			if (Hex[iHex] == Ch)
			{
				wAddrEx += (iHex<<(4*(i-8)));
				break;
			}
		}
		if (iHex>16)
		{
			wAddrEx = 0;
		}
	}
	*rAddrEx = wAddrEx;
	*rAddr = dwAddr;
}


/*---------------------------------------------------------------------*/
/* 将字符串表地址转换集中器 BCD码									   */
/*---------------------------------------------------------------------*/
void TransCLLAddr( const char *szAddr, BYTE *rCLLAddr, DWORD dwCLLSize )
{
int nLen, i;
	
	CHECKPTR0(szAddr);
	CHECKPTR0(rCLLAddr);
	memset( rCLLAddr, 0, dwCLLSize );
	nLen=strlen(szAddr);
	for(i=0;i<nLen;i++)
	{
		if (i%2)
		{
			rCLLAddr[i/2] |= (szAddr[nLen-i-1]-'0')<<4;
		}
		else
			rCLLAddr[i/2] = szAddr[nLen-i-1]-'0';
	}
}


/*---------------------------------------------------------------------*/
/* 计量点有效属性													   */
/*---------------------------------------------------------------------*/
void OnValidSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;

	if (p->nSelectID)
	{
		p->pszMsg = "有效";
	}
	else
	{
		p->pszMsg = "无效";
	}
}


/*---------------------------------------------------------------------*/
/* 规约																   */
/*---------------------------------------------------------------------*/
void OnRuleSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "DLT645-97";	break;
	case 1: p->pszMsg = "DLT645-07";	break;
	case 2: p->pszMsg = "广东97";	break;
	case 3: p->pszMsg = "广东07";	break;
	case 4: p->pszMsg = "威胜";		break;
	case 5: p->pszMsg = "兰吉尔B";	break;
	case 6: p->pszMsg = "兰吉尔D";	break;
	case 7: p->pszMsg = "EDMI";		break;
	case 8: p->pszMsg = "ABB";		break;
	case 9: p->pszMsg = "埃托利";	break;
	case 10: p->pszMsg = "EMAIL";	break;
	case 11: 
	default: p->pszMsg = "其他";	break;
	}
}

/*---------------------------------------------------------------------*/
/* 测量点性质规约													   */
/*---------------------------------------------------------------------*/
void OnMPPropSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "485表";	break;
	case 1: p->pszMsg = "模拟量";	break;
	case 2: p->pszMsg = "脉冲量";	break;
	case 3: p->pszMsg = "计算值";	break;
	case 4: p->pszMsg = "交流采样";	break;
#if(MD_LPK101 == YES)
	case 5: p->pszMsg = "故障指示器";	break;
#endif
	}
}

/*---------------------------------------------------------------------*/
/* 电能表类型														   */
/*---------------------------------------------------------------------*/
void OnTypeSel(HPARA hObj)
{//电能表类型：	01，单相电子表；02，多功能表；03，其他类型
//4-6:故障指示器

TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "单相表";	break;
	case 1: p->pszMsg = "多功能表";		break;
	case 2: p->pszMsg = "其他类型";		break;
#if(MD_LPK101 == YES)
	case 3: p->pszMsg = "A相指示器";		break;
	case 4: p->pszMsg = "B相指示器";		break;
	case 5: p->pszMsg = "C相指示器";		break;
	case 6: p->pszMsg = "E相指示器";		break;
#endif
	}
}

/*---------------------------------------------------------------------*/
/* 端口选择															   */
/*---------------------------------------------------------------------*/
void OnPortSel(HPARA hObj)
{//00H~1EH表示485端口1~31；1FH表示载波通道；20H表示无线；30H表示其他。
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "RS485I";	break;
	case 1: p->pszMsg = "RS485II";	break;
	case 2: p->pszMsg = "RS485III";	break;
	case 3: p->pszMsg = "载波";		break;
	case 4: p->pszMsg = "无线";		break;
	case 5: p->pszMsg = "其他";		break;
	}
}

/*---------------------------------------------------------------------*/
/* 波特率选择														   */
/*---------------------------------------------------------------------*/
void OnBaudSel(HPARA hObj)
{//缺省为4即1200bps; 300/600/1200/2400/4800/9600/19200
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "300";	break;
	case 1: p->pszMsg = "600";	break;
	case 2: p->pszMsg = "1200";	break;
	case 3: p->pszMsg = "2400";	break;
	case 4: p->pszMsg = "4800";	break;
	case 5: p->pszMsg = "9600";	break;
	case 6: p->pszMsg = "19200";break;
	}
}

/*---------------------------------------------------------------------*/
/* 校验位选择														   */
/*---------------------------------------------------------------------*/
void OnChkSel(HPARA hObj)
{//0：无校验；1：偶校验；2：奇校验；缺省为偶校验;
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "无校验";	break;
	case 1: p->pszMsg = "偶校验";	break;
	case 2: p->pszMsg = "奇校验";	break;
	}
}

/*---------------------------------------------------------------------*/
/* 数据位选择														   */
/*---------------------------------------------------------------------*/
void OnDataSel(HPARA hObj)
{//5,6,7,8；缺省8位；
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID+5)
	{
	case 5: p->pszMsg = "5";	break;
	case 6: p->pszMsg = "6";	break;
	case 7: p->pszMsg = "7";	break;
	case 8: p->pszMsg = "8";	break;
	}
}

/*---------------------------------------------------------------------*/
/* 停止位选择														   */
/*---------------------------------------------------------------------*/
void OnStopSel(HPARA hObj)
{//0：1位；1：1.5位；2：2位；缺省1
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "1位";	break;
	case 1: p->pszMsg = "1.5位";	break;
	case 2: p->pszMsg = "2位";	break;
	}

}

/*---------------------------------------------------------------------*/
/* 是否总表															   */
/*---------------------------------------------------------------------*/
void OnMasterSel(HPARA hObj)
{///总分类型：0，用户表；1，总表
TListInfo *p=(TListInfo *)hObj;

	if (p->nSelectID)
	{
		p->pszMsg = "总表";
	}
	else
	{
		p->pszMsg = "用户表";
	}
}

/*---------------------------------------------------------------------*/
/* 是否重点用户														   */
/*---------------------------------------------------------------------*/
void OnVIPSel(HPARA hObj)
{//重点用户属性：0，普通用户；1，重点用户
TListInfo *p=(TListInfo *)hObj;

	if (p->nSelectID)
	{
		p->pszMsg = "重点用户";
	}
	else
	{
		p->pszMsg = "普通用户";
	}
}

/*---------------------------------------------------------------------*/
/* 是否具备拉闸功能													   */
/*---------------------------------------------------------------------*/
void OnPullSel(HPARA hObj)
{//拉闸功能：0，不带拉闸；1，带拉闸；
TListInfo *p=(TListInfo *)hObj;

	if (p->nSelectID)
	{
		p->pszMsg = "带拉闸";
	}
	else
	{
		p->pszMsg = "不带拉闸";
	}
}

/*---------------------------------------------------------------------*/
/* 连接方式															   */
/*---------------------------------------------------------------------*/
void OnConnSel(HPARA hObj)
{//测量点接线方式：01单相，03:三相三线；04:三相四线
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "单相";	break;
	case 1: p->pszMsg = "三相三线";	break;
	case 2: p->pszMsg = "三相四线";	break;
	}
}
#endif