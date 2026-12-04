#ifndef _GYENTRY_H_
#define _GYENTRY_H_

//上行规约
#if MD_GB2008
	void TK_GB2008(void);
#else
	#define TK_GB2008 NULLP
#endif

#if MD_CSG2015
	void TK_CSG2015(void);
#else
	#define TK_CSG2015  NULLP
#endif

#if(MD_SDLT645)
	void TK_SDLT645(void);
	void TK_SDLT2007(void);
#else
	#define	TK_SDLT645 NULLP
	#define	TK_SDLT2007 NULLP
#endif

#if(MD_SK645)
	void TK_SK645(void);
#else
    #define TK_SK645   NULLP
#endif

//下行规约
#if MD_MZFB446
	void TK_MZFB446(void);
#else
	#define TK_MZFB446  NULLP
#endif

#if MD_MWS30
	void TK_WS30(void);
#else
	#define TK_WS30  NULLP
#endif

#if MD_LPK101
	void TK_LPK101(void);
#else 
#define TK_LPK101 NULLP
#endif

#if MD_MWS645
	void TK_MWs645(void);
#else
	#define TK_MWs645  NULLP
#endif

#if MD_MHB645
	void TK_HBM645(void);
#else
	#define	TK_HBM645	NULLP
#endif

#if MD_MDEMI
	void TK_MDemi(void);
#else
	#define TK_MDemi  NULLP
#endif
	
#if MD_MABB_A1R
	void TK_MABB_A1R(void);
#else
	#define TK_MABB_A1R  NULLP
#endif

#if MD_MABB
	void TK_MAbb(void);
#else
	#define TK_MAbb   NULLP
#endif

#if MD_MYD645
	void TK_MYD645(void);
#else
	#define TK_MYD645  NULLP
#endif

#if(MD_XDLT645)
	void TK_XDlt645(void);
#else
	#define TK_XDlt645	NULLP
#endif

#if(MD_MODBUS)
	void TK_MMODBUS(void);
#else
	#define TK_MMODBUS	NULLP
#endif	

#endif

