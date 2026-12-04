/*===============================================
//
//有关MEM的内部应用接口
//
===============================================*/
#ifndef _MEMID_H_
#define _MEMID_H_

#define MMID_TMP			0


#define MMID_ALLOC 			1    //遥测内存区
#define MMID_AI  			2    //遥测内存区
#define MMID_BI  			3    //遥信内存区
#define MMID_CI  			4    //电度内存区
#define MMID_XL  			5    //需量内存区
#define MMID_SOEWRAP  		6    //SOE内存区

#define MMID_CONFIG 		8    //CONFIG.INI
#define MMID_RUNINFO 		9    //
#define MMID_FILETEMP 		10   //

#define MMID_DEVICE   		11   //
#define MMID_PORT     		12   //
#define MMID_SOE     		13   //
#define MMID_LOGICBASE		14
#define MMID_REALDBASE		15
#define MMID_LOGICAI		16
#define MMID_LOGICBI		17
#define MMID_LOGICCI		18
#define MMID_LOGINFO 		29    

#define MEM_DBAI			30
#define MEM_DBBI			31
#define MEM_DBCI			32
#define MMID_REFLEX         33
#define MMID_HIS			37
#define MMID_HXL  			38    //历史需量内存区
#define MMID_SY				39	
#define MMID_DX				40	
#define MMID_HG				41	
#define MMID_OTHER			42	
#define MMID_SPI			43	
#define MMID_YX				44		
#define MMID_MM				45
#define MMID_BWWRAP			46  


#define MMID_SCC1_TX		60
#define MMID_SCC1_RX		61
#define MMID_PDI			62
#define MMID_V485			63
#define MMID_NDEV			64

#define	MMID_FKDATA			65
#define	MMID_GRPDATA		66
#define	MMID_EVENT			67
#define	MMID_MPAI			68
#define	MMID_MPCI			69
#define	MMID_MPXL			70
#define MMID_MPHG			71
#define	MMID_EVENT_JX		72
#define	MMID_CTQ_JX			73
#if(MUSER==MAR_ZHE_JIANG)
#define MMID_MP_SYSNTIME	74
#endif

#define MMID_WATCHTX        100
#define MMID_WATCHRX        101

#define MMID_STADATA		102
#define MMID_VIP			103
#define MMID_ALARM			104
#define MMID_CTQ			105

#define MMID_TKSTACK		201			//任务堆栈

#define MMID_REAL			500
#define MMID_DFI			501
#define MMID_DIR			502
#define MMID_TBDD			503
#define MMID_TBSLL			504
#define	MMID_TBXL			505
#define MMID_TBHG			506
#define	MMID_TBMM			507
#define	MMID_TBD			508
#define	MMID_TBSSL			509
#define	MMID_FF				510
#define	MMID_TSAVE			511
#define	MMID_PDIANIN		512
#define	MMID_PDIANOUT		513
#define	MMID_PDATB			514
#define	MMID_HISF1			515
#define	MMID_MEMBLOCK		516
#define	MMID_TXD			517
#define	MMID_RXD			518
#define MMID_CONFIG2		519
#define MMID_DB1			520
#define MMID_DB2			521
#define MMID_DB3			522
#define MMID_DB4			523
#define MMID_DB5			524
#define MMID_DB6			525
#define MMID_DB7			526
#define MMID_DB8			527
#define MMID_DB9			528
#define MMID_DB10			529
#define MMID_DB11			530
#define MMID_DB12			531
#define MMID_DB13			532
#define MMID_DB14			533
#define MMID_DB15			534
#define MMID_DB16			535
#define MMID_DB17			536
#define MMID_DB18			537
#define MMID_DB19			538
#define MMID_DB20			539
#define MMID_DB21			540
#define MMID_DB22			541
#define MMID_DB23			542
#define MMID_DB24			543
#define MMID_DB25			544
#define MMID_DB26			545
#define MMID_DB27			546
#define MMID_DB28			547
#define MMID_DB29			548
#define MMID_DB30			549
#define MMID_DB31			550
#define MMID_DB32			551
#define MMID_DB33			552
#define MMID_DB34			553
#define MMID_DB35			554
#define MMID_DB36			555
#define MMID_DB37			556
#define MMID_DB38			557
#define MMID_DB39			558
#define MMID_DB40			559
#define MMID_DB41			560

#define MMID_FC1			561
#define MMID_FC2			562
#define MMID_FC3			563
#define MMID_FC4			564

#define MMID_MBR1			565
#define MMID_MBR2			566

#define MMID_FAT1			567
#define MMID_FAT2			568
#define MMID_FAT3			569
#define MMID_FAT4			570
#define MMID_FAT5			571

#define MMID_DOS1			580
#define MMID_DOS2			581
#define MMID_DOS3			582
#define MMID_DOS4			583

#define MMID_FDT1			590
#define MMID_FDT2			591
#define MMID_MODULEDRV		592	

#define MMID_SYNCCTRL      600

#define MMID_FKDAEMON		700
#define MMID_YKTASK			701
#define MMID_CCOMM			702
#define MMID_CCOMM_TX		703
#define MMID_CCOMM_RX		704
#define MMID_CREAL			705
#define MMID_REALINFO		706
#define MMID_CSCDT			707
#define MMID_CLOGIC			708
#define MMID_LOGICINFO		709
#define MMID_SDSOE          710
#define	MMID_I2CNET			720

#define MMID_OSFUNC			800
#define MEM_TASKS			801
#define MEM_PORTS			802
#define MEM_DEVS			803

#define MMID_CGY			900
#define MMID_CSLAVE			901
#define MMID_CMASTER		902
#define MMID_DRVINFO		909
#define MMID_ETHTX			910
#define MMID_ETHRX			911
#define MMID_AR				912
#define MMID_ARBUF			913
#define MMID_RAICFG			914
#define MMID_RBICFG			915
#define MMID_RCICFG			916
#define MMID_LAICFG			917
#define MMID_LBICFG			918
#define MMID_LCICFG			919
#define MMID_SOECFG			920
#define MMID_SOELOGICTAB	921
#define MMID_RXLCFG			922
#define MMID_LXLCFG			923
#define MMID_USERINFO		924
#define MMID_LHGCFG			925	
#define MMID_LSDCFG			926	
#define MMID_RYKCFG         927
#define MMID_TERMINALINFO   928
#define MMID_PKINFO			929
#define MMID_EKINFO			930
#define MMID_PKTM			931
#define MMID_PULSEINFO		932
#define MMID_ANALOGS		933
#define MMID_MPCFG			934
#define MMID_YXCFG			935
#define MMID_GRPCFG			936
#define MMID_GRPPCICFG		937
#define MMID_GRPPAICFG		938
#define MMID_RSTACFG		939
#define MMID_RMMCFG			940
#define MMID_STA			941
#define MMID_LSTACFG		942
#define MMID_LMMCFG			943
#define MMID_GRPSD          945

#define MMID_FKSD			946     //负控时段内存
#define MMID_EKSD           947     //电控时段内存
#define MMID_EKTM           948     //电控时段
#define MMID_FKSOE			949     //负控事件管理
#define MMID_FKCHD          950     //负控差动事件管理
#define MMID_FKTASK         951     //负控定时任务管理
#define MMID_FKMETER        952     //负控电表配置表
#define MMID_GRPQCICFG		953
#define MMID_GRPQAICFG		954
#define MMID_FKSTATUS       955     //负控状态表
#define MMID_FKEVENT        956
#define MMID_FKDCCFG        957
#define MMID_FKXBCFG        958
#define MMID_PULSE	        959
#define MMID_PULSECOUNT	    960
#define MMID_TMPYC		    961

#define MMID_FKTASKGN       962    //负控普通任务
#define MMID_FKTASKFW		963	   //负控中继任务
#define MMID_FKTASKEX		964    //负控异常任务
#define	MMID_SWSTATUS		965		//开关状态
#define MMID_FKCALC         966     //计算量配置

#define MMID_METERDD        967		
#define	MMID_FKCFG			968		//负控配置
#define	MMID_FKMSGCTRL		969		//负控消息显示
#define	MMID_FKSW			970		//负控开关信息
#define	MMID_YKCTRL			971		//负控遥控命令
#define	MMID_FKSAVE			972
#define	MMID_VIPEVENT		973
#define	MMID_COMEVENT		974
#define	MMID_ACKTX			975
#define	MMID_UPTX			976
#define	MMID_PKJUMPINFO		977
#define	MMID_GRPINFO		978
#define	MMID_FKREG			979
#define	MMID_MP_ALM			980
#define	MMID_MP_PARA		981
#define MMID_SMS			982

#define MMID_TDEVTX			983
#define MMID_TDRVRX         984
#define MMID_TDRVPARA		985
#define MMID_NWTASK			986
#define MMID_NWPROG			987
#define MMID_JILIAN			988


#define MMID_SERTX			21000   //21000-21999
#define MMID_SERRX			22000   //22000-22999
#define MMID_CANTX			23000   //23000-23999
#define MMID_CANRX			24000   //24000-24999
#define MMID_TXDBUF			25000
#define MMID_RXDBUF			26000
#define	MMID_LCDMSG			27000
#define	MMID_DEVREG			28000
#define	MMID_MPREG			29000
#define	MMID_NO719CFG		30000
#define MMID_MODULEAPP		31000	

#define MMID_CWEIHU			10100
#define MMID_CMDF102		10200
#define MMID_CMDDLT645      10300
#define MMID_CSDDLT645      10400
#define MMID_CSDF102        10500
#define MMID_CMPULSE        10600
#define MMID_CSCDT92        10700
#define MMID_CSCDT92EX      10800
#define MMID_CMZFB446       10900
#define MMID_CMODEM		    11000
#define MMID_CMWS30			11100
#define MMID_CMHOLLEY       11200
#define MMID_CMWS645        11300
#define MMID_CMDEMI         11400
#define MMID_CSEAC5000      11500
#define MMID_CSBJNR102	    11600
#define MMID_CSGZNR102	    11700
#define MMID_CSSTD102		11800
#define MMID_CMABB_A1R		11900
#define MMID_CMDDLT645OLD	12000
#define MMID_CSWF102		12100
#define MMID_CSCTM			12200
#define MMID_CMABB			12300
#define MMID_CMHT3A         12400
#define MMID_CMZMU			12500
#define MMID_CMTLF          12600
#define MMID_CMIEC102		12700
#define MMID_CMMODBUS		12800
#define MMID_CSMODBUS       12900
#define MMID_CP102          13000
#define MMID_CMDHB645       13100
#define MMID_CMDSHUDA       13200
#define MMID_CMDNANJIN      13300
#define MMID_CMHLNEW        13400
#define MMID_CMDHND_Y       13500
#define MMID_CSCHW102       13600
#define MMID_CZHH102        13700
#define	MMID_NWVAR			13800
#define	MMID_ALMVAR			13900
#define MMID_CSDFGPRS		14000
#define MMID_TASKDAEMON		15000	
#define MMID_FONT			16000

#endif
