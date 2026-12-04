///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008Funs.c
//	文件功能 :
//	作    者 : Administrator
//	创建时间 : 2014年6月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.12 zhj　增加GB28_DT19ToHM函数用于转换抄表时段参数为系统格式
//	2014.8.14 zhj　修改GetCurveNextPoint、GetStandTdc函数以支持曲线冻结密度设置
///////////////////////////////////////////////////////////////
#include "GB2008Funs.h"
#if(MD_GB2008==YES)
#include "GB2008Base.h"
#include "ESAMFuns.h"
#include "cgy.h"
extern DWORD AFN06_INITTTIME;
#if( GB28_PWD_NUM != 16 )
static BOOL Check128Pass( BYTE bySeq, BYTE *szPwd );
#endif
BYTE g_HaveESAM = 0;
#if((ESAM_TP == ESAM_GDW)&&!MOS_MSVC)
//检测是否有硬件加密芯片
BOOL HaveHardCheck(void)
{
	g_HaveESAM = 1;
	return TRUE;
	return g_HaveESAM;
}
BOOL HardCheckPWD( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE *rErrType, BYTE *rErrData )
{
	CHECKPTR( rErrType, FALSE );
	CHECKPTR( rErrData, FALSE );
	memset(rErrData,0xFF,16);
	if ( PW(pAfnBaseDwn)->szPW[0] == 0xdf
		&&PW(pAfnBaseDwn)->szPW[1] == 0x62
		&&PW(pAfnBaseDwn)->szPW[2] == 0x03
		&&PW(pAfnBaseDwn)->szPW[3] == 0x00
		)
	{//超级密码
		return TRUE;
	}
// 	if( !ESAM_MACVerify( pAfnBaseDwn ) )
// 	{
// 		*rErrType = 3;
// 		ESAM_GetRandom( &rErrData[8] );//按翟工说法修改
// 		ESAM_GetSerialNo( rErrData );
// 		InversionBuf( 16, rErrData );
// 		return FALSE;
// 	}
	if( !TESAM_MACVerify( pAfnBaseDwn ,NULLP) )
	{
		*rErrType = 3;
		TESAM_CardInfo(2,8,&rErrData[8]);
		InversionBuf(8,&rErrData[8]);
		return FALSE;
	}
	return TRUE;
}
#endif//#if(CUR_RULE==DLT698_BPG)
//////////////////////////////////////////////////////////////////////////
//返回值：	TRUE - rErrType, rErrData 无效；
//			FALSE:
//BYTE *rErrType -如果为硬件认证，返回验证错误类型 1-签名校验错；2-密文校验错；3-对称MAC验证失败
//				  返回0xFE，说明是软件验证密码错误
//BYTE *rErrData - 16字节数组，rErrType=1/2:全部为0xFF; 3-低8字节为当前终端随机数，高8字节模块序列号
BOOL GB28CheckPassWord(GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE *szPwd, BYTE *rErrType, BYTE *rErrData )
{
	DWORD Para[6];
	TGB2008	*p = (TGB2008*)GethApp();
	TPort *pPort=(TPort *)GethPort();
	DWORD dwValue[3]; 
	BYTE bySeq;
	WORD wCrc=0;
	DWORD CurrTime=0;//zs13.3.27
#if( GB28_PWD_NUM == 16 )
	char szPwdSys[GB28_PWD_NUM];
#endif//#if( GB28_PWD_NUM == 16 ) 
	CHECKPTR( pPort, FALSE );
#if(MUSER == MAR_ZHE_JIANG)//浙江创维主站升级包中不带密码域，该部分数据实际是数据	
	if(p->byRxAFn != AT_AFN_0F)
#endif
	InversionBuf(4,&szPwd[0]);

#ifndef WEIHU_GPRS_DEBUG
#	if(0)//FUN_ESAM==NO)//esam维护口判密码,电科院联调zs13.3.26
	if( HLBYTE(pPort->Cfg.dwID)==PORT_INFRARED || HLBYTE(pPort->Cfg.dwID) == 0 )
	{//维护口不需要密码校验
		if(pAfnBaseDwn->pFrame->dataHead.byAFN == AT_AFN_01)
		{
			return TRUE;
		}
	}
#	endif
#endif

	CHECKPTR( pAfnBaseDwn, FALSE );
	bySeq = pAfnBaseDwn->pFrame->dataHead.bySEQ;
	if(rErrType!=NULLP)
		*rErrType = 0xFE;
	
//.	if ( !sys_PwdAutoDayRead( BIT0|BIT1, dwValue ) )//BIT0--终端密码算法、BIT1--密钥
	{
#if(_DEBUG_GB2004)
		Trace("取密码错误!");
#endif
		return FALSE;
	}
#if((ESAM_TP == ESAM_GDW)&&!MOS_MSVC)
	if (dwValue[0]==255 && HaveHardCheck() && rErrType!=NULLP && rErrData!=NULLP )
	{//硬件验证,如果rErrType/rErrData任一个为NULLP，不采用硬件验证
		CurrTime = gdwRunCount;//zs13.3.28
		if ((DWORD)(CurrTime-AFN06_INITTTIME)>(24*60*60*1000) && p->byRxAddrType!= BIT1)//ZS 13.3.27
		{
			//.Trace("对时超过24h，ESAM复位");
			memset(rErrData,0xFF,8);
			TESAM_CardInfo(2,8,&rErrData[8]);
			InversionBuf(8,&rErrData[8]);
			*rErrType = 3;
			goto PWD_ERR;						
		}								
		if( !HardCheckPWD(pAfnBaseDwn, rErrType, rErrData) )
			goto PWD_ERR;
		else
			return TRUE;
	}
	if (dwValue[0]==255 && !HaveHardCheck())
	{//设置255，但没有硬件密码芯片，不判密码
		return TRUE;
	}
#else//无ESAM 用硬件印证不判密码
	if (dwValue[0]==255)
		return TRUE;
#endif//#if(CUR_RULE==DLT698_BPG)
#if( GB28_PWD_NUM == 16 )
	if ( dwValue[0] == 0 ) 
	{//不判断密码
		return TRUE;
	}
	if( (dwValue[0] == 1) ) //科路台体测试用
	{
		wCrc = EacCRC(&pAfnBaseDwn->pFrame->Ctrl.byCtrl, (WORD)dwValue[1] );
		if( wCrc == MW( szPwd[1], szPwd[0] ) )
			return TRUE;
		else
		{
			Para[0]	= indw(MREG_Y2KSECS);
			Para[1]	= MW( szPwd[1], szPwd[0] );
			Para[2] = (pAfnBaseDwn->pFrame->Addr.byMAddr)>>1;
			WriteEvent(20,ON,Para,3);
			return FALSE;
		}
	}	
	if ( sys_APNParaRead( BIT2, szPwdSys ) )
	{
		if ( 0 == memcmp( szPwdSys, szPwd, GB28_PWD_NUM ) )
		{//只判断明码
			return TRUE;
		}
	}
#else //GB2004
	switch( dwValue[0] )
	{
	case 128:	//128类型XOR密码算法
		if ( Check128Pass( bySeq, szPwd ) )
		{
			return TRUE;
		}
		break;
	case 129:	//129类型DES密码算法
	case 1://CRC算法
		//判断校验码
		wCrc = EacCRC(&pAfnBaseDwn->pFrame->Ctrl.byCtrl, (WORD)dwValue[1] );
		if( wCrc == MW( szPwd[1], szPwd[0] ) )
			return TRUE;
		break;
	case 0://不判密码
		return TRUE;
	default://无算法密码
		if ( MW( szPwd[1], szPwd[0] ) == (WORD)dwValue[1] ) 
		{
			return TRUE;
		}
		break;
	}
#endif//#if( GB28_PWD_NUM == 16 ) 
#if((ESAM_TP == ESAM_GDW)&&!MOS_MSVC)
PWD_ERR:
#endif
#if(_DEBUG_GB2004)
		Trace("AFN%02XF%d 密码错误! %02x %02x [%d]", pAfnBaseDwn->pFrame->dataHead.byAFN, 
			GetFnType(&pAfnBaseDwn->pFrame->dataUnitID),
			szPwd[0], szPwd[1], dwValue[1] );
#endif
	dwValue[0] = indw(MREG_Y2KSECS);
	dwValue[1] = (DWORD)szPwd; //传地址
	dwValue[2] = (BYTE)(pAfnBaseDwn->pFrame->Addr.byMAddr>>1);
	WriteEvent( 20, ON, dwValue, 3 );
	return FALSE;
}
#if( GB28_PWD_NUM != 16 )
///////////////////////////////////////////////////////////////
//	函 数 名 : GetPassDrawFactor
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2006年6月29日
//	返 回 值 : WORD
//	参数说明 : BYTE* pPara
///////////////////////////////////////////////////////////////
WORD GetPassDrawFactor(BYTE* pPara)
{
BYTE byPara[8],byI,byJ,byTmp;
BYTE byDrawFactor[16] = {50,42,34,26,18,10,2,52,44,36,28,20,12,4,54,46};
WORD wResult=0;

	memset((HPARA)byPara,0,8);

	for(byI=0; byI<8; byI++)
	{
		byPara[byI] = 0;
		for(byJ=0; byJ<8; byJ++)
		{
			if(pPara[byI] & (0x01<<byJ))
				byPara[byI] |= (0x01<<(7-byJ));
		}
	}

	for(byI=0; byI<16; byI++)
	{
		byTmp = byPara[byDrawFactor[byI]/8];
		if(byTmp & (BYTE)(0x01<<(8-(byDrawFactor[byI]%8))))
		{
			wResult |= (0x01<<byI);
		}
	}
	
	return wResult;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetPassTwoPara
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2006年6月29日
//	返 回 值 : BOOL
//	参数说明 : BYTE bySeq,
//				 BYTE* pPara1,
//				 BYTE* pPara2
///////////////////////////////////////////////////////////////
BOOL GetPassTwoPara(BYTE bySeq, BYTE* pPara1, BYTE* pPara2)
{
	DWORD dwPwd[2] = {0};
	WORD wValue[2]; //终端地址,区码
	
	if ( !sys_SysParaRead( BIT5|BIT6, wValue ) )
	{
		return FALSE;
	}
//.	if ( !sys_PwdAutoDayRead( BIT0|BIT1, dwPwd ) )//密钥
	{
		return FALSE;
	}

	pPara1[0] = 0xC0;
	pPara1[1] = 0xA8;
	pPara1[2] = 0x01;
	pPara1[3] = 0xD9;
	pPara1[4] = 0x33;
	pPara1[5] = 0x93;
	pPara1[6] = LHBYTE(dwPwd[1]);
	pPara1[7] = LLBYTE(dwPwd[1]);

	pPara2[0] = HIBYTE(wValue[0]);
	pPara2[1] = LOBYTE(wValue[0]);
	pPara2[2] = HIBYTE(wValue[1]);
	pPara2[3] = LOBYTE(wValue[1]);
	pPara2[4] = 0x93;
	pPara2[5] = 0x33;
	pPara2[6] = bySeq;
	pPara2[7] = (BYTE)dwPwd[0];

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Check128Pass
//	函数功能 : 128类型XOR密码算法
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2006年6月29日
//	返 回 值 : BOOL
//	参数说明 : BYTE bySeq,
//				 WORD wPass
///////////////////////////////////////////////////////////////
BOOL Check128Pass(BYTE bySeq, BYTE *szPwd )
{
	BYTE byI, byPara1[8],byPara2[8],byPara[8];
	WORD wResult;
	
	if(!GetPassTwoPara(bySeq, byPara1, byPara2))
		return FALSE;

	for(byI=0; byI<8; byI++)
	{
		byPara[byI] = byPara1[byI] ^ byPara2[byI];
	}

	wResult = GetPassDrawFactor(byPara);

	if( wResult == MW(szPwd[1], szPwd[0]) )
	{
		return TRUE;
	}

	return FALSE;
}
#endif
//////////////////////////////////////////////////////////////////////////
//格式转换, 当td=TD21时，如果转换失败，缺省将第一个指针的值全部赋予0xEE
BOOL GB28_DT01ToTime( GB28_DATA_TYPE_01 *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td )
	{
	case TD12:
		pTm->wMSec= 0;	
		pTm->Sec = Bcd2Bin( pType->bySec );
		pTm->Min = Bcd2Bin( pType->byMin );
		pTm->Hour = Bcd2Bin( pType->byHour );
		pTm->Day = Bcd2Bin( pType->byDay );
		pTm->Mon = Bcd2Bin( (BYTE)(pType->byWdandMon&0x1F) );
		pTm->wYear= Bcd2Bin( pType->byYear ) + 2000;
		break;
	case TD21:
		pType->bySec = Bin2Bcd( pTm->Sec );
		pType->byMin = Bin2Bcd( pTm->Min );
		pType->byHour = Bin2Bcd( pTm->Hour );
		pType->byDay = Bin2Bcd( pTm->Day );
		pType->byWdandMon = Bin2Bcd( pTm->Mon );
		pType->byWdandMon |= (GetWeek( pTm )==0 ? 7 : GetWeek( pTm )) <<5;
		pType->byYear = Bin2Bcd( (BYTE)(pTm->wYear-2000) );
		break;
	}
	return TRUE;
}
//
BOOL GB28_DT02ToLong( GB28_DATA_TYPE_02 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul )
{
	long lData;
	BYTE byNo = 0;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pLong, FALSE );
	switch( td )
	{
	case TD12:
		lData = WBcd2Bin( MW((BYTE)(pType->by2&0x0F), pType->by1) );
		byNo = (pType->by2&0xE0)>>5;
		
		switch(byNo)
		{
		case 0: //2147483647=0x7fff ffff
			if ( lData > 214 )
			{
				Trace("02数据越限%d0000000[2147483647]", lData );
				return FALSE;
			}
			lData *= 10000000; 
			break;
		case 1:
			if ( lData > 2147 )
			{
				Trace("02数据越限%d000000[2147483647]", lData );
				return FALSE;
			}
			lData *= 1000000; 
			break;
		case 2: 
			if ( lData > 21474 )
			{
				Trace("02数据越限%d00000[2147483647]", lData );
				return FALSE;
			}
			lData *= 100000;
			break;
		case 3: 
			if ( lData > 214748 )
			{
				Trace("02数据越限%d0000[2147483647]", lData );
				return FALSE;
			}
			lData *= 10000;	
			break;
		case 4:
			if ( lData > 2147483 )
			{
				Trace("02数据越限%d000[2147483647]", lData );
				return FALSE;
			}
			
			lData *= 1000;	
			break;
		case 5:	
			if ( lData > 21474836 )
			{
				Trace("02数据越限%d00[2147483647]", lData );
				return FALSE;
			}
			lData *= 100;	
			break;
		case 6: 
			if ( lData > 214748364 )
			{
				Trace("02数据越限%d0[2147483647]", lData );
				return FALSE;
			}
			lData *= 10;	
			break;
		default:
			break;
		}
		if (lData*mul/mul!=lData) //越限
		{
			Trace("02数据越限[%d] mul=[%d]", lData, mul );
			return FALSE;
		}
		*pLong = pType->by2&BIT4 ? -lData : lData;
		(*pLong) *= mul;
		break;
	case TD21:
		if ( (*pLong) < 0 )
		{
			pType->by2 = BIT4;
			lData = -(*pLong);
		}
		else
		{
			pType->by2 = 0;
			lData = (*pLong);
		}
		lData /= mul;
		if ( (lData%1000 == 0)
			&& (lData/1000000 == 0) )
		{//1~999,为兼容科陆台子
			byNo = 3;
			lData /= 1000;
		}
		else
		{
			while ( lData>999 )
			{
				++byNo;
				lData /= 10;
			}
		}
		switch(byNo)
		{
		case 0: pType->by2 |= (7<<5);	break;
		case 1:	pType->by2 |= (6<<5);	break;
		case 2: pType->by2 |= (5<<5);	break;
		case 3:	pType->by2 |= (4<<5);	break;
		case 4: pType->by2 |= (3<<5);	break;
		case 5:	pType->by2 |= (2<<5);	break;
		case 6:	pType->by2 |= (1<<5);	break;
		}
		lData = WBin2Bcd( (WORD)lData );
		pType->by1 = LOBYTE(lData);
		pType->by2 |= HIBYTE(lData);
		break;
	}
	return TRUE;
}
//
DT03_UNIT GB28_DT03ToLong( GB28_DATA_TYPE_03 *pType, long *pLong, DT03_UNIT du, TRANS_DIR td, MULTIPLE mul )
{
	long lData;
	CHECKPTR( pType, DU_ERR );
	CHECKPTR( pLong, DU_ERR );
	switch( td )
	{
	case TD12:
		lData = DWBcd2Bin( MDW( (BYTE)(pType->by4&0x0F), pType->by3, pType->by2, pType->by1 ) );
		lData *= mul;
		switch( du )
		{
		default:
			break;
		case DU_KWH_LI:
			if ( pType->by4&BIT6 )
			{//MWH
				if ( lData > 2147483 ) //2147483 = 0x7FFFFFFF/1000
				{//越界
					return DU_ERR;
				}
				lData *= 1000;
			}
			if ( pType->by4&BIT4 )
			{
				lData = -lData;
			}
			*pLong = lData;
			return DU_KWH_LI;
		case DU_MWH_YUAN:
			if ( 0 == (pType->by4&BIT6) )
			{//kWh
				lData /= 1000; //可能会丢失数据,丧失精度
			}
			if ( pType->by4&BIT4 )
			{
				lData = -lData;
			}
			*pLong = lData;
			return DU_MWH_YUAN;
		case DU_DEFUALT:
			if ( pType->by4&BIT4 )
			{
				lData = -lData;
			}
			*pLong = lData;
			if ( pType->by4&BIT6 )
			{//MWH
				return DU_MWH_YUAN;
			}
			return DU_KWH_LI;
		}
		break;
	case TD21://反向转换，默认为 pLong 单位为 kWh
		if ( (*pLong) < 0 )
		{
			lData = -(*pLong);
			pType->by4 = BIT4;
		}
		else
		{
			lData = (*pLong);
			pType->by4 = 0;
		}
		lData /= mul;
		switch( du )
		{
		default:
			break;
		case DU_MWH_YUAN:
			lData /= 1000; //可能会丢失数据,丧失精度
			pType->by4 |= BIT6;
			break;
		case DU_KWH_LI:
		case DU_DEFUALT:
			if( lData > 9999999 )
			{
				lData /= 1000;
				pType->by4 |= BIT6;
			}
			break;
		}
		lData = DWBin2Bcd( lData );
		pType->by1 = LLBYTE(lData);
		pType->by2 = LHBYTE(lData);
		pType->by3 = HLBYTE(lData);
		pType->by4 |= (BYTE)(HHBYTE(lData)&0x0F);
		return (pType->by4&BIT6) ? DU_MWH_YUAN : DU_KWH_LI;
	}
	return DU_ERR;
}
//
BOOL GB28_DT04ToDW( GB28_DATA_TYPE_04 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwTmp;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td )
	{
	case TD12:
		*pDW = mul*Bcd2Bin( (BYTE)(pType->by1&0x7F) );
		(*pDW) |= (DWORD)((pType->by1&BIT7)<<24);//(24=31-7)
		return TRUE;
	case TD21:
		dwTmp = LOWORD(*pDW);
		dwTmp /= mul;
		if ( dwTmp > 79 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_04) );
			return FALSE;
		}
		dwTmp = WBin2Bcd( (WORD)dwTmp );
		pType->by1 = (BYTE)(dwTmp);
		if ( (*pDW)&BIT31 )
		{
			pType->by1 |= BIT7;
		}
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT05ToLong( GB28_DATA_TYPE_05 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul )
{
	long lData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pLong, FALSE );
	switch( td )
	{
	case TD12:
		lData = WBcd2Bin( MW( (BYTE)(pType->by2&0x7F), pType->by1 ) );
		lData *= mul;
		*pLong = pType->by2&BIT7 ? -lData : lData;
		return TRUE;
	case TD21:
		if ( (*pLong) < 0 ) 
		{
			lData = -(*pLong);
			pType->by2 = BIT7;
		}
		else
		{
			lData = *pLong;
			pType->by2 = 0;
		}
		lData /= mul;
		if(lData>8000)
		{
			lData=lData-8000;
			pType->by2 = BIT7;
		}
		if ( lData > 7999 ) 
		{//越限
			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_05) );
			return FALSE;
		}
		lData = WBin2Bcd( (WORD)lData );
		pType->by1 = LOBYTE(lData);
		pType->by2 |= HIBYTE(lData);
		return TRUE;
	}
	return FALSE;
}

//
BOOL GB28_DT06ToLong( GB28_DATA_TYPE_06 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul )
{
	long lData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pLong, FALSE );
	switch( td ) 
	{
	case TD12:
		lData = WBcd2Bin( MW( (BYTE)(pType->by2&0x7F), pType->by1 ) );
		lData *= mul;
		*pLong = pType->by2&BIT7 ? -lData : lData;
		return TRUE;
	case TD21:
		if ( (*pLong) < 0 ) 
		{
			lData = -(*pLong);
			pType->by2 = BIT7;
		}
		else
		{
			lData = *pLong;
			pType->by2 = 0;
		}
		lData /= mul;
		if ( lData > 8000 )
		{
			lData = lData-8000;
			pType->by2 = BIT7;
		}
		if ( lData > 7999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_06) );
			return FALSE;
		}
		lData = WBin2Bcd( (WORD)lData );
		pType->by1 = LOBYTE(lData);
		pType->by2 |= HIBYTE(lData);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT07ToW( GB28_DATA_TYPE_07 *pType, WORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwValue = *pDW;
	if( GB28_DT07ToDW( pType, &dwValue, td, mul ) )
	{
		*pDW = (WORD)dwValue;
		return TRUE;
	}
	return FALSE;
}
BOOL GB28_DT07ToDW( GB28_DATA_TYPE_07 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwTmp;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = WBcd2Bin( MW(pType->by2, pType->by1) );
		(*pDW) *= mul;
		return TRUE;
	case TD21:
		dwTmp = (*pDW)/mul;
		if ( dwTmp > 9999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_07) );
			return FALSE;
		}
		dwTmp = WBin2Bcd( (WORD)dwTmp );
		pType->by1 = LOBYTE(dwTmp);
		pType->by2 = HIBYTE(dwTmp);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT08ToDW( GB28_DATA_TYPE_08 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  )
{
	DWORD dwTmp;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = WBcd2Bin( MW(pType->by2, pType->by1) );
		(*pDW) *= mul;
		return TRUE;
	case TD21:
		dwTmp = (*pDW)/mul;
		if ( dwTmp > 9999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_08) );
			return FALSE;
		}
		dwTmp = WBin2Bcd( (WORD)dwTmp );
		pType->by1 = LOBYTE(dwTmp);
		pType->by2 = HIBYTE(dwTmp);
		return TRUE;
	}
	return FALSE;
}

//
BOOL GB28_DT09ToLong( GB28_DATA_TYPE_09 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul  )
{
	long lData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pLong, FALSE );
	switch( td ) 
	{
	case TD12:
		lData = DWBcd2Bin( MDW( 0, (BYTE)(pType->by3&0x7F), pType->by2, pType->by1 ) );
		lData *= mul;
		*pLong = pType->by3&BIT7 ? -lData : lData;
		return TRUE;
	case TD21:
		if ( (*pLong) < 0 ) 
		{
			lData = -(*pLong);
			pType->by3 = BIT7;
		}
		else
		{
			lData = *pLong;
			pType->by3 = 0;
		}
		lData /= mul;
		if(lData>800000)
		{
			lData=lData-800000;
			pType->by3 = BIT7;
		}
		if ( lData > 799999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_09) );
			return FALSE;
		}
		lData = DWBin2Bcd( lData );
		pType->by1 = LLBYTE(lData);
		pType->by2 = LHBYTE(lData);
		pType->by3 |= HLBYTE(lData);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT10ToDW( GB28_DATA_TYPE_10 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  )
{
	DWORD dwData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		dwData = DWBcd2Bin( MDW( 0, pType->by3, pType->by2, pType->by1 ) );
		dwData *= mul;
		*pDW = dwData;
		return TRUE;
	case TD21:
		dwData = *pDW;
		dwData /= mul;
		if ( dwData > 999999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_10) );
			return FALSE;
		}
		dwData = DWBin2Bcd( dwData );
		pType->by1 = LLBYTE(dwData);
		pType->by2 = LHBYTE(dwData);
		pType->by3 = HLBYTE(dwData);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT11ToDW( GB28_DATA_TYPE_11 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  )
{
	DWORD dwData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		dwData = DWBcd2Bin( MDW( pType->by4, pType->by3, pType->by2, pType->by1 ) );
		dwData *= mul;
		*pDW = dwData;
		return TRUE;
	case TD21:
		dwData = *pDW;
		dwData /= mul;
		if ( dwData > 99999999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_11) );
			return FALSE;
		}
		dwData = DWBin2Bcd( dwData );
		pType->by1 = LLBYTE(dwData);
		pType->by2 = LHBYTE(dwData);
		pType->by3 = HLBYTE(dwData);
		pType->by4 = HHBYTE(dwData);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT12ToDWW( GB28_DATA_TYPE_12 *pType, DWORD *pDW, WORD *pW, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	CHECKPTR( pW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = MDW( pType->by4, pType->by3, pType->by2, pType->by1 );
		*pW = MW( pType->by6, pType->by5 );
		return TRUE;
	case TD21:
//		if ( (*pDW) > 99999999 || (*pW) > 9999 ) 
//		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_12) );
//			return FALSE;
//		}
		pType->by1 = LLBYTE(*pDW);
		pType->by2 = LHBYTE(*pDW);
		pType->by3 = HLBYTE(*pDW);
		pType->by4 = HHBYTE(*pDW);
		pType->by5 = LOBYTE(*pW);
		pType->by6 = HIBYTE(*pW);
		return TRUE;
	}
	return FALSE;
}
//
//mul 为反向
BOOL GB28_DT13ToDW( GB28_DATA_TYPE_13 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul  )
{
	DWORD dwData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		dwData = DWBcd2Bin( MDW( pType->by4, pType->by3, pType->by2, pType->by1 ) )/mul;
		*pDW = dwData;
		return TRUE;
	case TD21:
		dwData = (*pDW)*mul;
		if ( dwData > 99999999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_13) );
			return FALSE;
		}
		dwData = DWBin2Bcd( dwData );
		pType->by1 = LLBYTE(dwData);
		pType->by2 = LHBYTE(dwData);
		pType->by3 = HLBYTE(dwData);
		pType->by4 = HHBYTE(dwData);
		return TRUE;
	}
	return FALSE;
}
//强制扩大1000倍，丢失0.0001kWh精度
BOOL GB28_DT14ToDW( GB28_DATA_TYPE_14 *pType, DWORD *pDW, TRANS_DIR td )
{
	DWORD dw1, dw2;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = DWBcd2Bin( MDW( pType->by4, pType->by3, pType->by2, pType->by1 ) )/10
			+ Bcd2Bin(pType->by5)*10000000;
		break;
	case TD21:
		if ( *pDW == 0xEEEEEEEE )
		{
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_14) );
			break;
		}
		dw1 = (*pDW)%10000000;
		dw1	= DWBin2Bcd(dw1*10);
		pType->by1 = LLBYTE(dw1);
		pType->by2 = LHBYTE(dw1);
		pType->by3 = HLBYTE(dw1);
		pType->by4 = HHBYTE(dw1);
		dw2 = (*pDW)/10000000;
		pType->by5 = LLBYTE( DWBin2Bcd(dw2) );
		break;
	}
	return TRUE;	
}
//
BOOL GB28_DT15ToDW( GB28_DATA_TYPE_15 *pType, DWORD *pDW, TRANS_DIR td )
{
	TTime time;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td )
	{
	case TD12:
		if ( !GB28_DT15ToTime( pType, &time, td ) )
		{
			return FALSE;
		}
		*pDW = Time2Sec( &time );
		return TRUE;
	case TD21:
		Sec2Time( *pDW, &time );
		return GB28_DT15ToTime( pType, &time, td );
	}
	return FALSE;
}

//
BOOL GB28_DT15ToTime( GB28_DATA_TYPE_15 *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td )
	{
	case TD12:
		pTm->wMSec= 0;	
		pTm->Sec = 0;
		pTm->Min = Bcd2Bin( pType->byMin );
		pTm->Hour = Bcd2Bin( pType->byHour );
		pTm->Day = Bcd2Bin( pType->byDay );
		pTm->Mon = Bcd2Bin( pType->byMon );
		pTm->wYear= Bcd2Bin( pType->byYear ) + 2000;
		break;
	case TD21:
		pType->byMin = Bin2Bcd( pTm->Min );
		pType->byHour = Bin2Bcd( pTm->Hour );
		pType->byDay = Bin2Bcd( pTm->Day );
		pType->byMon = Bin2Bcd( pTm->Mon );
		pType->byYear = Bin2Bcd( (BYTE)(pTm->wYear-2000) );
		break;
	}
	return TRUE;
}
//
BOOL GB28_DT16ToTime( GB28_DATA_TYPE_16 *pType, TTime *pTm, TRANS_DIR td )
{
	TTime time;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td )
	{
	case TD12:
		GetTime( &time );//年月使用当前值
		pTm->wMSec= 0;	
		pTm->Sec = Bcd2Bin( pType->bySec );;
		pTm->Min = Bcd2Bin( pType->byMin );
		pTm->Hour = Bcd2Bin( pType->byHour );
		pTm->Day = Bcd2Bin( pType->byDay );
		break;
	case TD21:
		pType->bySec = Bin2Bcd( pTm->Sec );
		pType->byMin = Bin2Bcd( pTm->Min );
		pType->byHour = Bin2Bcd( pTm->Hour );
		pType->byDay = Bin2Bcd( pTm->Day );
		break;
	}
	return TRUE;
}

//
BOOL GB28_DT17ToDW( GB28_DATA_TYPE_17 *pType, DWORD *pDW, TRANS_DIR td )
{
	TTime time;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		if ( !GB28_DT17ToTime( pType, &time, td ) )
		{
			return FALSE;
		}
		*pDW = Time2Sec( &time );
		return TRUE;
	case TD21:
		Sec2Time( *pDW, &time );
		return GB28_DT17ToTime( pType, &time, td );
	}
	return FALSE;
}
//
BOOL GB28_DT17ToTime( GB28_DATA_TYPE_17 *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		if ( !GetTime( pTm ) )
		{
			return FALSE;
		}
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		return TRUE;
	case TD21:
		pType->byMin = Bin2Bcd(pTm->Min);
		pType->byHour = Bin2Bcd(pTm->Hour);
		pType->byDay = Bin2Bcd(pTm->Day);
		pType->byMon = Bin2Bcd(pTm->Mon);
		return TRUE;
	}
	return FALSE;
}

BOOL GB28_DT18ToTime( GB28_DATA_TYPE_18 *pType, TTime *pTm, TRANS_DIR td )
{
	TTime time;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	if ( !GetTime( &time ) )
	{
		return FALSE;
	}
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = Bcd2Bin(pType->byMin);
		pTm->Hour = Bcd2Bin(pType->byHour);
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = time.Mon;
		pTm->wYear = time.wYear;
		return TRUE;
	case TD21:
		pType->byMin = Bin2Bcd( pTm->Min );
		pType->byHour = Bin2Bcd( pTm->Hour );
		pType->byDay = Bin2Bcd( pTm->Day );
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT19ToDW( GB28_DATA_TYPE_19 *pType, DWORD *pDW, TRANS_DIR td )
{
	DWORD dwTmp;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = Bcd2Bin(pType->byMin) + Bcd2Bin(pType->byHour)*60;
		return TRUE;
	case TD21:
		dwTmp = *pDW;
		if ( (dwTmp/60) > 99 )
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_19) );
			return FALSE;
		}
		pType->byMin = Bin2Bcd((BYTE)(dwTmp%60));
		pType->byHour = Bin2Bcd((BYTE)(dwTmp/60));
		return TRUE;
	}
	return FALSE;
}
// zhj 2014.6.12
BOOL GB28_DT19ToHM( GB28_DATA_TYPE_19 *pType, WORD *pwHM, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pwHM, FALSE );
	switch( td ) 
	{
	case TD12:
		*pwHM = MW(Bcd2Bin(pType->byHour), Bcd2Bin(pType->byMin));
		return TRUE;
	case TD21:
		if ( (HIBYTE(*pwHM) > 23) || (LOBYTE(*pwHM) > 60) )
		{//越限
			return FALSE;
		}
		pType->byMin = Bin2Bcd(LOBYTE(*pwHM));
		pType->byHour = Bin2Bcd(HIBYTE(*pwHM));
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT20ToTime( GB28_DATA_TYPE_20 *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = 0;
		pTm->Hour = 0;
		pTm->Day = Bcd2Bin(pType->byDay);
		pTm->Mon = Bcd2Bin(pType->byMon);
		pTm->wYear = 2000 + Bcd2Bin(pType->byYear);
		return TRUE;
	case TD21:
		pType->byDay = Bin2Bcd( pTm->Day );
		pType->byMon = Bin2Bcd( pTm->Mon );
		pType->byYear = Bin2Bcd( (BYTE)(pTm->wYear-2000) );
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT21ToTime( GB28_DATA_TYPE_21 *pType, TTime *pTm, TRANS_DIR td )
{
	CHECKPTR( pType, FALSE );
	CHECKPTR( pTm, FALSE );
	switch( td ) 
	{
	case TD12:
		pTm->wMSec = 0;
		pTm->Sec = 0;
		pTm->Min = 0;
		pTm->Hour = 0;
		pTm->Day = 1;
		pTm->Mon = Bcd2Bin(pType->byMon);
		pTm->wYear = 2000 + Bcd2Bin(pType->byYear);
		return TRUE;
	case TD21:
		pType->byMon = Bin2Bcd( pTm->Mon );
		pType->byYear = Bin2Bcd( (BYTE)(pTm->wYear-2000) );
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT20ToDW( GB28_DATA_TYPE_20 *pType, DWORD *pDW, TRANS_DIR td )
{
	TTime time;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		if ( !GB28_DT20ToTime( pType, &time, td ) )
		{
			return FALSE;
		}
		*pDW = Time2Sec( &time );
		return TRUE;
	case TD21:
		Sec2Time( *pDW, &time );
		if ( !GB28_DT20ToTime( pType, &time, td ) )
		{
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

//
BOOL GB28_DT22ToW( GB28_DATA_TYPE_22 *pType, WORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwValue = *pDW;
	if( GB28_DT22ToDW( pType, &dwValue, td, mul ) )
	{
		*pDW = (WORD)dwValue;
		return TRUE;
	}
	return FALSE;
}
BOOL GB28_DT22ToDW( GB28_DATA_TYPE_22 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwTmp;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = Bcd2Bin( pType->by1 );
		(*pDW) *= mul;
		return TRUE;
	case TD21:
		dwTmp = (*pDW)/mul;
		if ( dwTmp > 99 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_22) );
			return FALSE;
		}
		dwTmp = WBin2Bcd( (WORD)dwTmp );
		pType->by1 = LOBYTE(dwTmp);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT23ToDW( GB28_DATA_TYPE_23 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwTmp;
	CHECKPTR( pType, 0 );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = DWBcd2Bin( MDW(0, pType->by3, pType->by2, pType->by1) );
		(*pDW) *= mul;
		return TRUE;
	case TD21:
		dwTmp = (*pDW)/mul;
		if ( dwTmp > 999999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_23) );
			return FALSE;
		}
		dwTmp = DWBin2Bcd( dwTmp );
		pType->by1 = LLBYTE(dwTmp);
		pType->by2 = LHBYTE(dwTmp);
		pType->by3 = HLBYTE(dwTmp);
		return TRUE;
	}
	return FALSE;
}
//
BOOL GB28_DT25ToLong( GB28_DATA_TYPE_25 *pType, long *pLong, TRANS_DIR td, MULTIPLE mul )
{
	long lData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pLong, FALSE );
	switch( td ) 
	{
	case TD12:
		lData = DWBcd2Bin( MDW( 0, (BYTE)(pType->by3&0x7F), pType->by2, pType->by1 ) );
		lData *= mul;
		*pLong = pType->by3&BIT7 ? -lData : lData;
		return TRUE;
	case TD21:
		if ( (*pLong) < 0 ) 
		{
			lData = -(*pLong);
			pType->by3 = BIT7;
		}
		else
		{
			lData = *pLong;
			pType->by3 = 0;
		}
		lData /= mul;
		if ( lData > 800000 )
		{
			lData=lData-800000;
			pType->by3 = BIT7;
		}
		if ( lData > 799999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_09) );
			return FALSE;
		}
		lData = DWBin2Bcd( lData );
		pType->by1 = LLBYTE(lData);
		pType->by2 = LHBYTE(lData);
		pType->by3 |= HLBYTE(lData);
		return TRUE;
	}
	return FALSE;
}//
BOOL GB28_DT26ToDW( GB28_DATA_TYPE_26 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwTmp;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		*pDW = WBcd2Bin( MW(pType->by2, pType->by1) );
		(*pDW) *= mul;
		return TRUE;
	case TD21:
		dwTmp = (*pDW)/mul;
		if ( dwTmp > 9999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_07) );
			return FALSE;
		}
		dwTmp = WBin2Bcd( (WORD)dwTmp );
		pType->by1 = LOBYTE(dwTmp);
		pType->by2 = HIBYTE(dwTmp);
		return TRUE;
	}
	return FALSE;
}//
BOOL GB28_DT27ToDW( GB28_DATA_TYPE_27 *pType, DWORD *pDW, TRANS_DIR td, MULTIPLE mul )
{
	DWORD dwData;
	CHECKPTR( pType, FALSE );
	CHECKPTR( pDW, FALSE );
	switch( td ) 
	{
	case TD12:
		dwData = DWBcd2Bin( MDW( pType->by4, pType->by3, pType->by2, pType->by1 ) );
		dwData *= mul;
		*pDW = dwData;
		return TRUE;
	case TD21:
		dwData = *pDW;
		dwData /= mul;
		if ( dwData > 99999999 ) 
		{//越限
//			memset( pType, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_11) );
			return FALSE;
		}
		dwData = DWBin2Bcd( dwData );
		pType->by1 = LLBYTE(dwData);
		pType->by2 = LHBYTE(dwData);
		pType->by3 = HLBYTE(dwData);
		pType->by4 = HHBYTE(dwData);
		return TRUE;
	}
	return FALSE;
}
//////////////////////////////////////////////////////////////////////////
//
void MakeDataType14Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_14 **ppType, DWORD *pdwValue )
{
	DWORD byInd;
	CHECKPTR0( *ppType );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT14ToDW( *ppType, pdwValue++, TD21 );
		}
		++(*ppType);
	}
}
//////////////////////////////////////////////////////////////////////////
//
void MakeDataType03Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_03 **ppType, long *pnValue )
{
	DWORD byInd;
	CHECKPTR0( *ppType );
	CHECKPTR0( pnValue );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT03ToLong( *ppType, (long*)pnValue++, DU_KWH_LI, TD21, M_1 );
		}
		++(*ppType);
	}
}
//////////////////////////////////////////////////////////////////////////
//
void MakeDataType11Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_11 **ppType, DWORD *pdwValue )
{
	DWORD byInd;
	CHECKPTR0( *ppType );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT11ToDW( *ppType, pdwValue++, TD21, M_10 );
		}
		++(*ppType);
	}
}
//////////////////////////////////////////////////////////////////////////
void MakeDataType13Up( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_13 **ppType, DWORD *pdwValue )
{
	DWORD byInd;
	CHECKPTR0( *ppType );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT13ToDW( *ppType, pdwValue++, TD21, M_10 );
		}
		++(*ppType);
	}
}
void MakeDT23XLUp( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_23 **ppType, TXL *xlArry )
{
	DWORD byInd;
	CHECKPTR0( *ppType );
	CHECKPTR0( xlArry );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT23ToDW( *ppType, &xlArry->dwValue, TD21, M_1 );
			xlArry++;
		}
		++(*ppType);
	}
}
void MakeDT17XLUp( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_17 **ppType, TXL *xlArry )
{
	DWORD byInd;
	CHECKPTR0( *ppType );
	CHECKPTR0( xlArry );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT17ToTime( *ppType, &xlArry->Time, TD21 );
			xlArry++;
		}
		++(*ppType);
	}
}
void MakeDT2317XLUp( DWORD dwFlag, BYTE byCnt, GB28_DATA_TYPE_23 **ppType23, TXL *xlArry )
{
	DWORD byInd;
	GB28_DATA_TYPE_17 **ppType17 = (GB28_DATA_TYPE_17 **)ppType23;
	CHECKPTR0( *ppType23 );
	CHECKPTR0( xlArry );
	for ( byInd=0; byInd<byCnt; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT23ToDW( *ppType23, &xlArry->dwValue, TD21, M_1 );
			++(*ppType23);
			GB28_DT17ToTime( *ppType17, &xlArry->Time, TD21 );
			++(*ppType17);
			xlArry++;
		}
		else
		{
			(*ppType23)->by1	= 0xEE;
			(*ppType23)->by2	= 0xEE;
			(*ppType23)->by3	= 0xEE;
			++(*ppType23);
			(*ppType17)->byDay	= 0xEE;
			(*ppType17)->byHour	= 0xEE;
			(*ppType17)->byMin	= 0xEE;
			(*ppType17)->byMon	= 0xEE;
			++(*ppType17);
		}
	}
}
//////////////////////////////////////////////////////////////////////////
//
DWORD IsGroupAddr( WORD wAddr )
{
	WORD wParaArry[8];
	BYTE byInd;
	if (wAddr == 0xFFFF)
	{//广播
		return 9;
	}
	if ( !sys_GDWGAddrRead(wParaArry ) )
	{
		return 0L;
	}
	for ( byInd=0; byInd<8; ++byInd )
	{
		if ( wParaArry[byInd] == wAddr ) 
		{
			return byInd+1;
		}
	}
	return 0L;
}
//////////////////////////////////////////////////////////////////////////
//
void CalcuTimeOfLate( TTime *pTM, TIME_LATE tl )
{
DWORD dwTime;
	CHECKPTR0( pTM );
	switch(tl)
	{
	case TL_MON:
		if ( pTM->Mon == 1 )
		{
			pTM->Mon = 12;
			--pTM->wYear;
		}
		else
		{
			--pTM->Mon;
		}
		pTM->Day = 1;
		pTM->Hour = 0;
		pTM->Min = 0;
		pTM->Sec = 0;
		pTM->wMSec = 0;
		break;
	case TL_DAY:
		dwTime = Time2Min(pTM);
		dwTime -= 1440;
		Min2Time( dwTime, pTM );
		pTM->Hour = 0;
		pTM->Min = 0;
		pTM->Sec = 0;
		pTM->wMSec = 0;
		break;
	case TL_HOUR:
		dwTime = Time2Min(pTM);
		dwTime -= 60;
		Min2Time( dwTime, pTM );
		pTM->Min = 0;
		pTM->Sec = 0;
		pTM->wMSec = 0;
		break;
	}
}
///////////////////////////////////////////////////////////////
//获取曲线数据的下一个时间点
BOOL GetCurveNextPoint( TTime *pTm, DWORD dwStep, DWORD dwR )
{
	DWORD dwMins;
	CHECKPTR( pTm, FALSE );
/* zhj 2014.8.14
	if ( 0 != dwStep%15 ) 
	{
		return FALSE;
	}
*/
	dwMins = (DWORD)dwStep*dwR;
	dwMins += Time2Min( pTm );
	Min2Time( dwMins, pTm );
	return TRUE;
}
//////////////////////////////////////////////////////////////////////////
//获取标准的曲线时间，比如：不是15分钟整数的规整为15分钟整数倍 1-15分钟归到15分钟
GB28_Td_c GetStandTdc( const GB28_Td_c *pTdc )
{
	GB28_Td_c tdc={0};
	BYTE byMin;
	DWORD dwTime;
	TTime time;
	CHECKPTR( pTdc, tdc );
	tdc = *pTdc;
	byMin = Bcd2Bin(tdc.dtTime.byMin);

	switch(tdc.byDensity)
	{
	default:
		break;
	case 254://5分钟 zhj 2014.8.14
		GB28_DT15ToTime (&tdc.dtTime,&time,TD12);
		dwTime = Time2Min (&time);
		dwTime =(DWORD) (((dwTime+4)/5)*5);
		Min2Time (dwTime,&time);
		GB28_DT15ToTime (&tdc.dtTime,&time,TD21);
		break;
	case 1://15分钟
		GB28_DT15ToTime (&tdc.dtTime,&time,TD12);
		dwTime = Time2Min (&time);
		dwTime =(DWORD) (((dwTime+14)/15)*15);
		Min2Time (dwTime,&time);
		GB28_DT15ToTime (&tdc.dtTime,&time,TD21);
		//.tdc.dtTime.byMin = Bin2Bcd((BYTE)(((byMin+14)/15)*15));
		break;
	case 2://30分钟
		GB28_DT15ToTime (&tdc.dtTime,&time,TD12);
		dwTime = Time2Min (&time);
		dwTime =(DWORD) (((dwTime+29)/30)*30);
		Min2Time (dwTime,&time);
		GB28_DT15ToTime (&tdc.dtTime,&time,TD21);
		//.tdc.dtTime.byMin = Bin2Bcd((BYTE)(((byMin+29)/30)*30));
		break;
	case 3://60分钟
		if (byMin>0)
		{
			tdc.dtTime.byMin = 0;
			GB28_DT15ToTime( &tdc.dtTime, &time, TD12 );
			dwTime = Time2Min( &time );
			dwTime += 60;
			Min2Time( dwTime, &time );
			GB28_DT15ToTime( &tdc.dtTime, &time, TD21 );
		}
		break;
	}
	return tdc;
}
//////////////////////////////////////////////////////////////////////////
//建CRC表
//////////////////////////////////////////////////////////////////////////
//求CRC
WORD EacCRC( BYTE *pBuf, WORD wCRC16 )
{
	WORD crc=0;
	DWORD i,j;
	for( j=0; j<12; ++j )
	{
		crc = crc ^ pBuf[j];
		for(i = 0; i < 8; ++i)
			if(crc & 0x1)
				crc = ((crc >> 1) ^ wCRC16);
			else
				crc = crc >> 1;
	}
	return ( crc );
}
//AFN0BF1读取 最近一次1类任务上传报文
TASK_1_LAST g_tl1Buf[TASK_1_LAST_SIZE] = {0};
BOOL Task1LastWrite( BYTE byTaskNo, BYTE *byData, DWORD dwLen )
{
int i, nNewIdle = -1;
	for ( i=0; i<TASK_1_LAST_SIZE; ++i )
	{
		if (g_tl1Buf[i].byTaskNo==byTaskNo)
		{
			break;
		}
		if ( nNewIdle==-1 && g_tl1Buf[i].byTaskNo==0 )
		{
			nNewIdle = i;
		}
	}
	if ( i>=TASK_1_LAST_SIZE )
	{//没有此任务号
		if ( nNewIdle != -1 )
		{//有空闲
			i = nNewIdle;
		}
		else
		{
			Trace( "1类任务缓存已满" );
			return FALSE;
		}
	}
	g_tl1Buf[i].byTaskNo = byTaskNo;
	g_tl1Buf[i].txData.wLen = (WORD)dwLen;
	memcpy( g_tl1Buf[i].txData.Buf, byData, dwLen );
	return TRUE;
}
BOOL Task1LastRead( BYTE byTaskNo, BYTE **rbyData, DWORD *rdwLen )
{
int i;
	for ( i=0; i<TASK_1_LAST_SIZE; ++i )
	{
		if (g_tl1Buf[i].byTaskNo==byTaskNo)
		{
			break;
		}
	}
	if (i>=TASK_1_LAST_SIZE)
	{//无1类任务最近上报报文
		return FALSE;
	}
	*rdwLen = g_tl1Buf[i].txData.wLen;
	*rbyData = g_tl1Buf[i].txData.Buf;
	return TRUE;
}
//清除此任务（任务删除）
void Task1LastClear( BYTE byTaskNo )
{
int i;
	for ( i=0; i<TASK_1_LAST_SIZE; ++i )
	{
		if (g_tl1Buf[i].byTaskNo==byTaskNo)
		{
			g_tl1Buf[i].byTaskNo = 0;
			break;
		}
	}
}

//将测量点号转换为376.1中DA
WORD AddPn(WORD wPn)
{
BYTE byTmp1=0,byTmp2=0;

	if(wPn)
	{
		wPn--;
		byTmp1	= wPn/8;
		byTmp2	= wPn%8;
	}
	return MW((BYTE)(byTmp1+1),(BYTE)(1<<byTmp2));
}

//是否需同步电表时间(1分钟调用1次)
void BroadCastDaemon(DWORD dwMins)
{//广播校时监控
#if 0  //.......	
TSysCfg *pSysCfg=&gSysCfg;
TTime Time;
BYTE byI,byK,byNum=0;
WORD wJ=0,wNo;
TPort *pPort;
TMPSData *p=gMPSData;
DWORD dwTime;
TGy *pGy;
TMPData1 *pMPData1;
	if((pSysCfg->wFlag_Ctrl & BIT6) == 0)			
		return;
	for(byI=0;byI<3;byI++)
	{
		byNum = 0;
		if((pSysCfg->CJCfg[byI].wCBRunFlag & BIT3) == 0)
			continue;
		//要求终端对电表广播对时
		if(pSysCfg->CJCfg[byI].wGBSetTime  != (WORD)(dwMins%1440))
			continue;		
		Min2Time(dwMins,&Time);
		if((pSysCfg->CJCfg[byI].bySetTimeDay == 0)
			||(Time.Day	== pSysCfg->CJCfg[byI].bySetTimeDay))
		{
			//判断校时阀值超否
			for(wJ=MP_STARTNO;wJ<(MAX_MP_NUM+MP_STARTNO);wJ++)
			{
				if(gMP[wJ].byValid==0 || gMP[wJ].byType!=MP_METER || gMP[wJ].Cfg.Met.byPortNo==PORT_ZB )
					continue;
				if(gMP[wJ].Cfg.Met.byPortNo != (BYTE)(byI+1))
					continue;
				wNo	= MP2PubDev(wJ);
				if(wNo>MAX_MULTIMETER_NUM)
					continue;
				pMPData1=&p->mpData1[wNo];
				if( pMPData1->MPPara[19] > pMPData1->RCIXL.dwCIFreshTM[0] )
					dwTime	= (pMPData1->MPPara[19] )  -  pMPData1->RCIXL.dwCIFreshTM[0];
				else
					dwTime	=  pMPData1->RCIXL.dwCIFreshTM[0] - pMPData1->MPPara[19];
				if(dwTime < pSysCfg->wSec_SetTimeMax)
					continue;
				pPort= gpPort;
				for(byK=0;byK<Var.wPortNum;byK++,pPort++)
				{
					if(!pPort->bOpenFlag)
						continue;
					if(pPort->byType!=MPT_SERIAL)
						continue;
					if(pPort->byPhyNo==gMP[wJ].Cfg.Met.byPortNo)
					{
						if(pPort->hGy)
						{
							pGy = (TGy *)pPort->hGy;							
							if(pPort->Cfg.wDriverID==gMP[wJ].Cfg.Met.wDrvID)
							{
								pGy->byEnSetTime = 1;
								byNum ++;
								break;
							}
						
						}
					}
				}
				if( (byK<Var.wPortNum) && (pPort->pDrvInfo->bySharedNum<2) )
					break;
				if( byNum == pPort->pDrvInfo->bySharedNum )
					break;
			}					
		}				
	}
#endif
}
#endif //#if(MD_GB2008==YES)
