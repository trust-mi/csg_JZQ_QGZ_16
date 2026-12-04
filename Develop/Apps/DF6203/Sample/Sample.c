///////////////////////////////////////////////////////////////
//	文 件 名 :Sample.c
//	文件功能 :交流采样处理
//	作    者 : 蒋剑跃
//	创建时间 : 2005年4月7日
//	项目名称 : 版本管理
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
zhj	2014.4.24  移植专变的整定精度（为适应世泽生产而修改）相关代码，包括CalibrateUI、CalibratePhaseAndPower、CommAdjust、StartAdjust函数
zsm 2014.10.11 修改bug读r_bckreg寄存器不能用ReadMeasureData函数，因为这个函数内判断了一下芯片当前是处于校表还是测量模式。
				 这是通过读地址0的值来判断的。读r_bckreg寄存器只能用UReadATT7022函数。通讯校验和寄存器也会有这样的问题。
..			 tdw = ReadMeasureData( BckReg );
..	改为：   tdw = UReadATT7022( BckReg );
zsm 2014.10.11	完善因取电压，电流平均值而导致直流掉电后再上电电压电流值从220/3 ,220/2 220的过程。改后直接升到220
zsm 2014.10.11	已去掉，不准，在reset函数内增加读取校验值来判断硬件接线时三相三线还是三相四线的判断。(未增加)
zd  2015.7.29	增加电压电流正序、负序、零序计算功能
zd  2016-01-25	配变和集中器相角BC相呼唤，计算电压电流分序时也要调换
*///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MTP_JC != MJC_NULL)
#include <math.h>
#include <stdlib.h>
#if(MJC_TYPE==MJC_TYPE_RN8302)
static void RN8302Reset(void);
static void AdjustMeterDaemon(void);
extern void Write8302ParaFile(RN8302Para *pPara8302);
static DWORD CalSeqData(BYTE byType, BYTE byStyle);
static float cos2pi (float x);
static float sin2pi (float x);
#else
static void ad7022Reset(void);
static void AdjustMeterDaemon(void);
extern void Write7022ParaFile(T7022Para *pPara7022);
#endif
extern DWORD GetQuadrantNowABC(BYTE byPhaseType);
extern DWORD GetQuadrantNow(void);
extern void InitHarmonic(void);
extern void HarmonicTask(void);
//平均无功功率，单位乏，保留2位小数
DWORD AdjustU[3],AdjustI[3],AdjustP[3],AdjustZeroI,AdjustQ[3];
BYTE TaskStep,byAspect[2];
static BYTE VolFlag;
// 0x55  --  可以矫正
// 0x00  --  没有矫正请求
static BYTE IsAdjust5460,byFirstRead,bIsResetStatus;
static BYTE AdjustCount;
static BYTE UAverageFlag[3] = {3,3,3},IAverageFlag[3] = {3,3,3};
TRamDBase RamDBase;
#if(MJC_TYPE==MJC_TYPE_RN8302)
static BYTE RN8302ResetCount;
DWORD CheckSum8302;
extern RN8302Para	Para8302,Para8302Test;
extern int RN8302_fd;
#else
static BYTE Att7022ResetCount;
DWORD CheckSum7022;
extern T7022Para	Para7022;
extern int att7022b_fd;
#endif
static void AdjustCs5460(void);
static void OnTimeOut(DWORD dwTimeID);
extern WORD gCalibrate;
DWORD stdU[3],stdI[3],stdP[3],stdQ[3];	//标准电压、电流（均为3位小数点）
#if(MJC_TYPE==MJC_TYPE_RN8302)
BYTE gbyCTAjustOK = 0;
BYTE CTStatus[3] = {0x55,0x55,0x55};  //..A B C 相
DWORD CTStatusLcd[3];
/////////////////////////////////////////////////////////////////////////////////
pRN8302_data RN8302_data;
const BYTE RN8302DatLen_Table[] = {
3,3,3,3,3,3,3,4,//..0x00
4,4,4,4,4,4,4,0,//..0x08
4,3,3,3,4,4,4,4,//..0x10
4,4,4,4,4,4,4,4,//..0x18
3,3,3,3,3,3,3,3,//..0x20
3,3,3,3,3,3,3,3,//..0x28
3,3,3,3,3,3,3,3,//..0x30
3,3,3,3,3,3,3,3,//..0x38
3,3,3,3,3,3,3,3,//..0x40
3,3,3,3,3,3,3,3,//..0x48
3,3,3,3,3,3,3,3,//..0x50
4,4,4,4,4,4,4,4,//..0x58
4,4,4,4,4,4,4,4,//..0x60
4,4,3,3,3,3,3,3,//..0x68
3,3,3,3,3,3,3,3,//..0x70
3,3,3,3,3,3,3,3,//..0x78
3,3,3,3,3,3,3,3,//..0x80
3,3,3,3,3,3,3,3,//..0x88
3,3,3,3,3,3,4,4,//..0x90
4,4,4,4,4,3,3,3,//..0x98
0,0,0,0,0,0,0,0,//..0xa0
0,0,0,0,0,0,0,0,//..0xA8
0,0,0,0,0,0,0,0,//..0xB0
0,0,0,0,0,0,0,0,//..0xB8
0,0,0,0,0,0,0,0,//..0xC0
0,0,0,0,0,0,0,0,//..0xC8
0,0,0,0,0,0,0,0,//..0xD0
0,0,0,0,0,0,0,0,//..0xD8
0,0,0,0,0,0,0,0,//..0xE0
0,0,0,0,0,0,0,0,//..0xE8
0,0,0,0,0,0,0,0,//..0xF0
0,0,0,0,0,0,0,0,//..0xF8
};
const BYTE Rn8302CfgLen_Table[] = {
2,2,2,2,2,2,2,2,//..0x00
2,2,2,2,1,1,1,3,//..0x08
3,3,1,2,2,2,2,2,//..0x10
2,2,2,2,2,2,2,2,//..0x18
2,2,2,2,2,2,2,2,//..0x20
2,2,2,2,2,2,2,2,//..0x28
2,2,2,2,2,2,2,2,//..0x30
2,2,2,2,2,2,2,2,//..0x38
2,2,2,2,2,2,2,2,//..0x40
2,2,2,2,2,2,2,2,//..0x48
2,2,2,2,2,2,2,2,//..0x50
3,2,2,0,0,0,0,0,//..0x58
3,3,3,1,2,2,2,2,//..0x60
1,2,3,0,0,0,0,0,//..0x68
1,1,2,2,2,2,1,0,//..0x70
0,0,0,0,0,0,0,0,//..0x78
1,1,1,2,0,0,1,0,//..0x80
0,0,2,2,4,3,2,3,//..0x88
0,2,0,0,2,0,0,0,//..0x90
0,0,0,0,0,0,0,0,//..0x98
0,0,0,0,0,0,0,0,//..0xa0
0,0,0,0,0,0,0,0,//..0xA8
3,3,3,3,3,3,3,3,//..0xB0
3,3,3,3,0,0,0,0,//..0xB8
0,0,0,0,0,0,0,0,//..0xC0
0,0,0,0,0,0,0,0,//..0xC8
0,0,0,0,0,0,0,0,//..0xD0
0,0,0,0,0,0,0,0,//..0xD8
0,0,0,0,0,0,0,0,//..0xE0
0,0,0,0,0,0,0,0,//..0xE8
0,0,0,0,0,0,0,0,//..0xF0
0,0,0,0,0,0,0,0,//..0xF8
};
/*
const BYTE ATT7022BCmd[] = {
P_A, P_B, P_C, PT, QA, QB, QC, QT,SA,SB,SC,ST,				//..功率
URMSA, URMSB, URMSC, IRMSA, IRMSB, IRMSC,IRMST, RMSADC7,	//..电压有效值 电流有效值 零序电流有效值 电流矢量和有效值 
SFlag, PFlag,												//..断相 相序 SIG等标志寄存器  //有功和无功功率方向 
PFA,PFB,PFC,PFT,											//..功率因数
FREQ,														//..频率
PGA,PGB,PGC,PGT,											//..电压和电流之间的相位角 
YUAUB,YUAUC,YUBUC,											//..电压间相角
EPA,EPB,EPC,EPT,EQA,EQB,EQC,EQT,							//..分相有功电能，分相无功电能，合相有功电能，合相无功电能
TempD};														//..温度
*/
const WORD RN8302Cmd[] = {							///..SFlag, PFlag,??????????
P_A, P_B, P_C, P_T, Q_A, Q_B, Q_C, Q_T,S_A,S_B,S_C,STA,
U_A,U_B,U_C,I_A,I_B,I_C,I_N,		///..ISUM,USUM,
PfA,PfB,PfC,PfTA,		
YUA,YUB,YUC,YIA,YIB,YIC,								//..采样通道，基波时的相角？？？？
UFreq,PQSign,
EPA,EPB,EPC,EPT,EQA,EQB,EQC,EQT,
DeviceID,										//..有功无功功率方向寄存器
CT_CHECK												//..CT开路短路检测，扩展命令，在原来手册上没有。		
}; 
#endif

#if(MT_MODULE == MT_DF6203_FK||MT_MODULE==MT_DF6204)
static void FreshYCData(void)
{
TRemoteData *p=&RamDBase.RemoteData;
BYTE byNo;
WORD wMPNo=GetJCMPNo();

	if(wMPNo >= MAX_MP_NUM)
		return;
	for(byNo=0;byNo<3;byNo++)
	{
		mpWriteAI(wMPNo,byNo,(long)(p->U[byNo][0]/10));		//电压
		if(RamDBase.FlagByte.ExtSysStatus1 & (BIT0<<byNo))
			mpWriteAI(wMPNo,byNo+3,(long)(0-p->I[byNo][0]));			//电流
		else
			mpWriteAI(wMPNo,byNo+3,(long)(p->I[byNo][0]));
	}
	if(RamDBase.FlagByte.MeterStatus & 0x10)
		mpWriteAI(wMPNo,6,(long)(0-p->P[0][0]/100));					//总有功功率
	else
		mpWriteAI(wMPNo,6,(long)(p->P[0][0]/100));					//总有功功率
	if(RamDBase.FlagByte.MeterStatus & 0x20)
		mpWriteAI(wMPNo,10,(long)(0-p->Q[0][0]/100));					//总无功功率
	else
		mpWriteAI(wMPNo,10,(long)(p->Q[0][0]/100));					//总无功功率

	for(byNo=1;byNo<4;byNo++)
	{
		if(RamDBase.FlagByte.ExtSysStatus1 & (BIT0<<(byNo-1)))
			mpWriteAI(wMPNo,byNo+6,(long)(0-p->P[byNo][0]/100));	//分相有功功率
		else
			mpWriteAI(wMPNo,byNo+6,(long)(p->P[byNo][0]/100));	//分相有功功率
		if(RamDBase.FlagByte.ExtSysStatus1 & (BIT3<<(byNo-1)))
			mpWriteAI(wMPNo,byNo+10,(long)(0-p->Q[byNo][0]/100));	//分相无功功率
		else
			mpWriteAI(wMPNo,byNo+10,(long)(p->Q[byNo][0]/100));	//分相无功功率
	}
	//总功率因数
	if(RamDBase.FlagByte.MeterStatus & 0x10)
		mpWriteAI(wMPNo,14,(long)(0-p->Cos[0][0]*10));	//功率因数 负
	else
		mpWriteAI(wMPNo,14,(long)(p->Cos[0][0]*10));	//功率因数 正
	//分相功率因数
	for(byNo=1;byNo<4;byNo++)
	{
		if(RamDBase.FlagByte.ExtSysStatus1 & (BIT0<<(byNo-1)))
			mpWriteAI(wMPNo,byNo+14,(long)(0-p->Cos[byNo][0]*10));	//功率因数
		else
			mpWriteAI(wMPNo,byNo+14,(long)(p->Cos[byNo][0]*10));	//功率因数
	}
//19~21A~C电压相位角、22~24A~C电流相位角
	for(byNo=0;byNo<3;byNo++)
	{
		mpWriteAI(wMPNo,byNo+19,(long)(p->PhaseU[byNo][0]*10));			//电压相位角
		mpWriteAI(wMPNo,byNo+22,(long)(p->PhaseI[byNo][0]*10));			//电压电流之间相位角
	}

	 for(byNo=0;byNo<4;byNo++)
	 {
		mpWriteAI(wMPNo,byNo+25,(long)p->S[byNo][0]/100); //视在功率
	 }

	//电表状态字
	mpWriteOther(wMPNo,4,RamDBase.FlagByte.MeterStatus);				//
	mpWriteOther(wMPNo,5,RamDBase.FlagByte.ElectricNetStatus);		//
#if( MTP_JC == MJC_33 )
	mpWriteAI(wMPNo,18,0);
#else
	mpWriteAI(wMPNo,18,(long)(p->ZSequence[0]));
#endif
	 mpWriteAI(wMPNo,29,RamDBase.RemoteData.Freq*10);//..写频率
	//写扩展电表状态字用于判断电压电流逆相序
	byNo	= RamDBase.FlagByte.ExtSysStatus1&0x07;
	byNo	+= (RamDBase.FlagByte.ExtSysStatus1&0x38)<<1;
	mpWriteOther(wMPNo,11,byNo);
//..	//电压逆相序、电流逆相序标识
//..	mpWriteOther(wMPNo,16,RamDBase.FlagByte.ExtMeterStatus&0x03);
	//..23~28 电流 正序 负序零序  电压 正序 负序零序
	sys_WriteSeq(0,(long)(p->ZSequence[0]/10));
	sys_WriteSeq(1,(long)(p->PSequence[0]/10));
	sys_WriteSeq(2,(long)(p->RSequence[0]/10));
	sys_WriteSeq(3,(long)(p->ZSequence[1]));   ///..???是否需要正负处理？？？
	sys_WriteSeq(4,(long)(p->PSequence[1]));
	sys_WriteSeq(5,(long)(p->RSequence[1]));
}
#if(MJC_TYPE==MJC_TYPE_RN8302)
DWORD UReadRN8302(WORD wReg)
{
DWORD cmd,dwDataTmp=0;	

	RN8302_data.wReg = wReg;
	RN8302_data.dwData = 0;
	cmd = _IOR('A',0,BYTE);
	if(RN8302_fd >= 0)
		dwDataTmp = ioctl(RN8302_fd,cmd,(DWORD)&RN8302_data);
	if(dwDataTmp!=0xFFFFFFFF)
		return dwDataTmp;
	else
		return 0;
}
BOOL UWriteRN8302( WORD wReg,DWORD dwData)
{
BOOL bRc=TRUE;
DWORD cmd;
	RN8302_data.wReg = wReg;
	RN8302_data.dwData = dwData;
	cmd = _IOW('A',0,BYTE);
	if(RN8302_fd >= 0)
		ioctl(RN8302_fd,cmd,(DWORD)&RN8302_data);
	else
		bRc	= FALSE;
	return bRc;	
}

//#define COMPLEXABS(a) (DWORD)sqrt(a[0]*a[0]+a[1]*a[1])
///////////////////////////////////////////////////////////////
//	函 数 名 : ReadSeqData
//	函数功能 : 分序计算
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015-07-14
//	返 回 值 : DWORD 返回分序计算结果
//	参数说明 :byType 0 电压分序计算，1 电流分相计算
//			 byStyle 0 零序， 1 正序，2 负序 
//零序分量：原来三相向量图的矢量和
//正序分量：原来三相向量图先作下面的处理：A相的不动，B相逆时针转120度，C相顺时针转120度，因此得到新的向量图的矢量和
//负序分量：原来三相向量图先作下面的处理。A相的不动，B相顺时针转120度，C相逆时针转120度，因此得到新的向量图的矢量和
///////////////////////////////////////////////////////////////
/*DWORD ReadSeqData(BYTE byType, BYTE byStyle)
{//byType 0 电流分序计算，1 电压分相计算
//byStyle 0 零序， 1 正序，2 负序 
float R,I;
float tf,Radian=(((PI*2)/3)*((byStyle)?0:(byStyle==1?1:(-1))));

	if(byType == 0)
	{
		tf = RamDBase.RemoteData.PhaseI[0][0]*PI/1800;
		tf = 0-tf;//A
		R = RamDBase.RemoteData.I[0][0]*cos( tf );
		I = RamDBase.RemoteData.I[0][0]*sin( tf );
 
		tf = (RamDBase.RemoteData.PhaseI[1][0]-1200)*PI/1800;
		tf = -2.094395102-tf+Radian;//B
		R += (RamDBase.RemoteData.I[1][0]*cos( tf ));
		I += (RamDBase.RemoteData.I[1][0]*sin( tf ));
 
		tf = (RamDBase.RemoteData.PhaseI[2][0]-2400)*PI/1800;
		tf = +2.094395102-tf-Radian;//C
		R += (RamDBase.RemoteData.I[2][0]*cos( tf ));
		I += (RamDBase.RemoteData.I[2][0]*sin( tf ));
	}
	else
	{
		tf = RamDBase.RemoteData.PhaseU[0][0]*PI/1800;
		tf = 0-tf;//A
		R = RamDBase.RemoteData.U[0][0]*cos( tf );
		I = RamDBase.RemoteData.U[0][0]*sin( tf );
 
		tf = (RamDBase.RemoteData.PhaseU[1][0]-1200)*PI/1800;
		tf = -2.094395102-tf+Radian;//B
		R += (RamDBase.RemoteData.U[1][0]*cos( tf ));
		I += (RamDBase.RemoteData.U[1][0]*sin( tf ));
 
		tf = (RamDBase.RemoteData.PhaseU[2][0]-2400)*PI/1800;
		tf = +2.094395102-tf-Radian;//C
		R += (RamDBase.RemoteData.U[2][0]*cos( tf ));
		I += (RamDBase.RemoteData.U[2][0]*sin( tf ));
	}
 
	 R = (DWORD)sqrt( R*R + I*I );
	 return R;
}*/

///////////////////////////////////
//张东修改
#define COMPLEXABS(a) (DWORD)sqrt(a[0]*a[0]+a[1]*a[1])
/************************************************************
*        CalSeqData        
*        功能：  对称向量法计算公式
*        输入:   byType 0 电流分序计算，1 电压分相计算
				 byStyle 0 正序，1 负序 , 2 零序 
*        输出：  分解后的结果                     
***********************************************************/
DWORD CalSeqData(BYTE byType, BYTE byStyle)
{
BYTE i;
float sita;
float vtemp[2],udec[3],angle_in[3];
float phase[3][2],tempval[2];//A,B,C相位向量
float angle[3],fdata;
float a[3][3]={0,4.1888,2.0944,0,2.0944,4.1888,0,0,0};

	if(byType == 0)
	{
		udec[0] = RamDBase.RemoteData.I[0][0];
		udec[1] = RamDBase.RemoteData.I[1][0];
		udec[2] = RamDBase.RemoteData.I[2][0];
	
		angle_in[0] = RamDBase.RemoteData.PhaseI[0][0];
		angle_in[1] = (RamDBase.RemoteData.PhaseI[1][0]);
		angle_in[2] = (RamDBase.RemoteData.PhaseI[2][0]);
	}
	else
	{
		udec[0] = RamDBase.RemoteData.U[0][0];
		udec[1] = RamDBase.RemoteData.U[1][0];
		udec[2] = RamDBase.RemoteData.U[2][0];

		angle_in[0] = RamDBase.RemoteData.PhaseU[0][0];
#if((CSG_PROVINCE == _CGS_GUANGXI_)||(CSG_PROVINCE == _CGS_GUANGDONG_))
		angle_in[2] = (RamDBase.RemoteData.PhaseU[1][0]);
		angle_in[1] = (RamDBase.RemoteData.PhaseU[2][0]);
#else
		angle_in[1] = (RamDBase.RemoteData.PhaseU[1][0]);
		angle_in[2] = (RamDBase.RemoteData.PhaseU[2][0]);
#endif
	}
	//保证输入旋转后的相角在2pi之内
	for(i=0; i<3; i++)
	{
		angle[i] = angle_in[i]*PI/1800 + a[byStyle][i];
		fdata = (angle[i] / (2*PI));
		if(fdata >=1)
			angle[i] = ( angle[i] - (2*PI) );
	}	
	sita = angle[0];	
	phase[0][0] = cos(sita);	
	phase[0][1] = sin(sita);	
	sita = angle[1];	
	phase[1][0] = cos(sita);	
	phase[1][1] = sin(sita);		
	sita = angle[2];	
	phase[2][0] = cos(sita);	
	phase[2][1] = sin(sita);	
	//零序分量 va0=(va+vb+vc)/3
	vtemp[0] = udec[0]*phase[0][0]+udec[1]*phase[1][0]+udec[2]*phase[2][0];
	vtemp[1] = udec[0]*phase[0][1]+udec[1]*phase[1][1]+udec[2]*phase[2][1];
	if((byType == 0)&&(byStyle == 2))
		return COMPLEXABS(vtemp);//零序电流不除3
	else
		return COMPLEXABS(vtemp)/3;
}

/****************************************************************
*        函数名：cos2pi       
*        功能：  进行cos计算 
*	     在调用时，输入x的绝对值必须小于2pi，并且归一化到3.2767内
*		 归一化方法为：x=x*3.2767/2pi                            
****************************************************************/ 
float cos2pi (float x) 
{ 	
   //处理符号位
   if(x<0)
   {
   		x=-x;
   }
   if (x < (0.5*PI)) {                   // <0.25  

      return cos(x * 4); 
   
   } else if (x < (1.5*PI)) {           // < 0.75  

      return -cos((1.5*PI + x) * 4); 

   } else { 
   	
      return cos((PI + x) * 4); 
   } 
} 

/****************************************************************
*        函数名：sin2pi       
*        功能：  进行sin计算 
*	     在调用时，输入x的绝对值必须小于2pi，并且归一化到3.2767内
*		 归一化方法为：x=x*3.2767/2pi 
****************************************************************/ 
//section("sdram0_bank2")
float sin2pi (float x) 
{ 
BYTE sign; 
float res;
   
   sign=0;
   //处理符号位
   if(x<0)
   {
   		x=-x;
   		sign=1;
   }	
   if (x < 0.5*PI) 
   {//x < 0.25*2pi	
      res=sin(x * 4); //sin_fr16
   } 
   else if (x == 0.5*PI) 
   {//x = 0.25*2pi  
      res=0x7fff; 
   } 
   else if (x < 1.5*PI) 
   {//x < 0.75*2pi 
      res=-sin((3*PI + x) * 4); 
   } else 
   {
      res=sin((2*PI + x) * 4); 
   } 
   if(sign)
   {
   	  return -(float)res;
   }
   else
   {
  	  return (float)res; 
   }

} 

BYTE ReadCTCheckStatus(BYTE byABCNo)
{
	BYTE byCTStatus;
//..	BYTE byNo,byMPNo=GetJCMPNo();
	if(byABCNo>=3)
		byABCNo = 0;
	byCTStatus = RamDBase.RemoteData.CTStatus[byABCNo];
	return byCTStatus;
}
//////////////////////////////////

#elif(MJC_TYPE==MJC_TYPE_ATT7022)
static DWORD UReadATT7022( BYTE Addr )
{//读7022寄存器
DWORD dwData=0,cmd;
		
	cmd = _IOR('A',Addr,BYTE);
	if(att7022b_fd >= 0)
		dwData = ioctl(att7022b_fd,cmd,0);
	return dwData;
}

static void UWriteATT7022B( BYTE Addr, DWORD Data )
{//Addr 命令＋地址  data 数据
DWORD cmd;

	cmd = _IOW('A',Addr,BYTE);
	if(att7022b_fd >= 0)
		ioctl(att7022b_fd,cmd,Data);
}

WORD WriteATT7022B( BYTE Addr, DWORD Data )
{
DWORD tdw;
BYTE RepeatTime;
	
	for(RepeatTime=0;RepeatTime<3;RepeatTime++)
	{
		UWriteATT7022B( Addr, Data );
		tdw = UReadATT7022(BckReg);
		if( (tdw&0xffffff) == (Data&0xffffff) )
			return TRUE;
	}
	return FALSE;
}

//判断当前芯片处于的状态 是可以读测量数据还是校表数据
//返回true 表明处于读测量数据  返回false表明处于读校表数据
static BOOL JudgeReadStatus( void )
{
DWORD dwData;
	
	dwData = UReadATT7022(0);
//..	return ( dwData != 0xaaaaaa );
	return ( dwData != 0xaaaa );
}

static void SwitchToReadMeasureData(void)
{//切换到读计量数据
DWORD dwCount;
	
	for(dwCount=0;dwCount<100;dwCount++)
	{
		if(JudgeReadStatus())
			return;
		WriteATT7022B( 0xc6-0x80, 0xa5a5a5 );			//..注意，写7022，在内核驱动里加了0x80，所以如果用C6命令，先减去0x80		
	}
	//判断是否正常
	ad7022Reset();
	InitSample();
	for(dwCount=0;dwCount<10;dwCount++)
	{
		if(JudgeReadStatus())
			return;
		WriteATT7022B( 0xc6-0x80, 0xa5a5a5 );		
	}
}

static void SwitchToReadCalibrateData( void )
{//切换到读校表数据
DWORD dwCount;

	for(dwCount=0;dwCount<100;dwCount++)
	{
		if(!JudgeReadStatus())
		{
			return;
		}		
		WriteATT7022B( 0xc6-0x80, 0x00005a );		
	}
	//判断是否正常
	ad7022Reset();
	InitSample();
	for(dwCount=0;dwCount<10;dwCount++)
	{
		if(!JudgeReadStatus())
		{
			return;
		}		
		WriteATT7022B( 0xc6-0x80, 0x00005a );		
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadMeasureData
//	函数功能 : 读计量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年12月22日
//	返 回 值 : DWORD 返回读取的内容
//	参数说明 :  BYTE Addr 寄存器地址
///////////////////////////////////////////////////////////////
DWORD ReadMeasureData( BYTE Addr )
{
DWORD tdw;

	SwitchToReadMeasureData();
	tdw = UReadATT7022( Addr );
	return tdw;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadCalibrateData
//	函数功能 : 读校表数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年12月22日
//	返 回 值 : DWORD 返回读取的内容
//	参数说明 :  BYTE Addr 寄存器地址
///////////////////////////////////////////////////////////////
DWORD ReadCalibrateData( BYTE Addr )
{
DWORD tdw;

	//切换到读校表数据
	SwitchToReadCalibrateData();
	tdw = UReadATT7022( Addr );
	return tdw;
}

#if(MTP_JC== MJC_34_220||MTP_JC== MJC_34_57)
DWORD ReadILData(void)
{
	float R,I;
	 float tf;

	 tf = RamDBase.RemoteData.PhaseI[0][0]*PI/1800;
	 tf = 0-tf;//A
	 R = RamDBase.RemoteData.I[0][0]*cos( tf );
	 I = RamDBase.RemoteData.I[0][0]*sin( tf );
 

	 tf = (RamDBase.RemoteData.PhaseI[1][0]-1200)*PI/1800;
	 tf = -2.094395102-tf;//B
	 R += (RamDBase.RemoteData.I[1][0]*cos( tf ));
	 I += (RamDBase.RemoteData.I[1][0]*sin( tf ));
 
	 tf = (RamDBase.RemoteData.PhaseI[2][0]-2400)*PI/1800;
	 tf = +2.094395102-tf;//C
	 R += (RamDBase.RemoteData.I[2][0]*cos( tf ));
	 I += (RamDBase.RemoteData.I[2][0]*sin( tf ));
 
	 R = (DWORD)sqrt( R*R + I*I );
	 return R;
}
#endif
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)

///////////////////////////////////////////////////////////////
//	函 数 名 : WriteRemote
//	函数功能 : 远动数据，存放在RAM中
//	处理过程 : 
//	备    注 : //希望在此处计算总功率  暂时按基波处理，PARTIAL = 0
//	作    者 : zsm
//	时    间 : 2010年12月92日
//	返 回 值 : void
//	参数说明 :	WORD Type		类型
//				BYTE PARTIAL	谐波次数
//				long Value		值
///////////////////////////////////////////////////////////////
static void WriteRemote(WORD Type,BYTE PARTIAL, long Value)
{
WORD TempValue;
long l;
BYTE i,j;

	
	switch(Type)
	{	
	case 0://Ua  电压
	case 1:
	case 2:
		//异常情况Cmd
		//..if( ((Value>20000)&&(Value<40000)) ||(Value>425000)) //zsm 2014.4.26 100v三相不平衡时，A相电设置为30v被过滤了
		if(Value>425000)
		{
			if((RamDBase.FlagByte.ExtSysStatus2 & 0x1010) == 0)
			{//非增益校准状态
				Value	= 0;
				VolFlag = 0x5a;
			}
		}	
		else
		{
			VolFlag = 0;
		}
		RamDBase.RemoteData.UAverage[Type][2]=RamDBase.RemoteData.UAverage[Type][1];
		RamDBase.RemoteData.UAverage[Type][1] =RamDBase.RemoteData.UAverage[Type][0];
		RamDBase.RemoteData.UAverage[Type][0] =Value;
		

		if(UAverageFlag[Type]==0)
			Value=(RamDBase.RemoteData.UAverage[Type][2]+RamDBase.RemoteData.UAverage[Type][1]+RamDBase.RemoteData.UAverage[Type][0])/3;	
		else
			UAverageFlag[Type]--;
		RamDBase.RemoteData.U[Type][PARTIAL]	= Value;
		break;
	case 3://Ia  电流
	case 4:
	case 5:
		if((VolFlag == 0x5a)||(Value<2))
		{
			Value = 0;
		}	
		RamDBase.RemoteData.IAverage[Type-3][2]=RamDBase.RemoteData.IAverage[Type-3][1];
		RamDBase.RemoteData.IAverage[Type-3][1] =RamDBase.RemoteData.IAverage[Type-3][0];
		RamDBase.RemoteData.IAverage[Type-3][0] =Value;
		

		if(IAverageFlag[Type-3]==0)
			Value=(RamDBase.RemoteData.IAverage[Type-3][2]+RamDBase.RemoteData.IAverage[Type-3][1]+RamDBase.RemoteData.IAverage[Type-3][0])/3;	
		else
			IAverageFlag[Type-3]--;
		RamDBase.RemoteData.I[Type-3][PARTIAL]	= Value;
		break;
	case 6://TP  合相有功功率
		//--------------------------------
		// 判断启动（瓦，保留3位小数）  
		l = Value;
		if( l < 0 )
		{
			l *= (-1);
		}
		if( l < (long)(START_POWER*Nb_ABC) )
		{// 认为功率为0 
			Value = 0;
			// 方向为正 
			RamDBase.FlagByte.MeterStatus &= ~BIT4;
		}

		RamDBase.RemoteData.PP[0][PARTIAL] = Value;
		//处理符号
		// 假设是正的 
		if( Value < 0 )
		{
			Value *= (-1);
			// 大于启动门限（为额定值的千分之一）			
			if( Value > (DWORD)(START_POWER*Nb_ABC) )
			{
				RamDBase.FlagByte.MeterStatus |= BIT4;
			}
		}
		else
		{
			// 大于启动门限（为额定值的千分之一） 
			if( Value > (DWORD)(START_POWER*Nb_ABC) )
			{
				RamDBase.FlagByte.MeterStatus &= ~BIT4;
			}
		}	
	
		//--------------------------------
		RamDBase.RemoteData.P[0][PARTIAL] = (DWORD)Value;
		//--------------------------------

		break;
	case 7://Pa  分相有功功率
	case 8:
	case 9:
		//----------------------------------------
		// 判断启动功率 
		l = Value;
		if( l < 0 )
		{
			l *= (-1);
		}
		if( l < (long)START_POWER )      //START_POWER = 220*1%Ib*1000 ??
		{
			// 功率为0 
			Value = 0;
			// 方向为正 
			RamDBase.FlagByte.ExtSysStatus1 &= ~(1<<(Type-7));    //第 A B C 相对应位清0，
		}
	RamDBase.RemoteData.PP[Type-6][PARTIAL] = Value;
		//----------------------------------------

		//处理符号
		if( Value < 0 )
		{
			Value *= (-1);
			if( Value > (DWORD)(START_POWER) )
			{
				RamDBase.FlagByte.ExtSysStatus1 |= 1<<(Type-7);
			}
		}
		else
		{
			if( Value > (DWORD)(START_POWER) )
			{
				RamDBase.FlagByte.ExtSysStatus1 &= ~(1<<(Type-7)); 
			}
		}

		RamDBase.RemoteData.P[Type-6][PARTIAL] = (DWORD)Value;
		break;
	case 10://TQ 合相无功功率
		RamDBase.RemoteData.QQ[0][PARTIAL] = Value;
		l = Value;
		if( l < 0 )
		{
			l *= (-1);
		}
		if( l < (long)(START_POWER*Nb_ABC) )      //START_POWER = 220*1%Ib*1000 ??
		{
			// 功率为0 
			Value = 0;
		}
		//总无功功率的符号
		if( Value < 0 )
		{
			RamDBase.FlagByte.MeterStatus |= BIT5;
			Value *= (-1);
		}
		else
		{
			RamDBase.FlagByte.MeterStatus &= ~BIT5;
		}
		RamDBase.RemoteData.Q[0][PARTIAL] = (DWORD)Value;
		break;
	case 11://Qa,  分相无功功率   无功符号不在此处处理
	case 12:
	case 13:
	RamDBase.RemoteData.QQ[Type-10][PARTIAL] = Value;//5463送过来就是2位小数
		l = Value;
		if( l < 0 )
		{
			l *= (-1);
		}
		if( l < (long)START_POWER )      //START_POWER = 220*1%Ib*1000 ??
		{
			// 功率为0 
			Value = 0;
		}
		if( Value < 0 )
		{
			Value *= (-1);
			RamDBase.FlagByte.ExtSysStatus1 |= (0x0008<<(Type-11));

		}
		else
		{
			RamDBase.FlagByte.ExtSysStatus1 &= ~(0x8<<(Type-11));
		}
		RamDBase.RemoteData.Q[Type-10][PARTIAL] = (DWORD)Value;//5463送过来就是2位小数
		break;
	//TCos   总，分功率因数
		//由于总功率因数不在这计算，所以总功率因数对应的相角在这是计算不了
	case 14:
	case 15:
	case 16:
	case 17:
		if( (Value&0x7FFF) > 0x1000 )
		{
			Value = 1000;
		}
		if(Type==14)
		{
			if(RamDBase.RemoteData.P[Type-14][PARTIAL] < (DWORD)(START_POWER*Nb_ABC))
				Value = 0;
		}
		else
		{
			if(RamDBase.RemoteData.P[Type-14][PARTIAL] < (DWORD)(START_POWER))
				Value = 0;
		}

		RamDBase.RemoteData.Cos[Type-14][PARTIAL] = (WORD)Value;
		break;
	case 18://频率
		RamDBase.RemoteData.Freq = (WORD)Value;
		break;
	case 23:	  //零序电流
#if(MJC_TYPE==MJC_TYPE_RN8302)
		for(i=0;i<2;i++)
		{
			RamDBase.RemoteData.PSequence[i] = (long)CalSeqData(i,0);
			RamDBase.RemoteData.RSequence[i] = (long)CalSeqData(i,1);
			RamDBase.RemoteData.ZSequence[i] = (long)CalSeqData(i,2);
		}
#else
		RamDBase.RemoteData.Freq = (WORD)CalSeqData(0,2);
#endif
		break;		
		//视在功率
	case 24:
	case 25:
	case 26:
	case 27:
		RamDBase.RemoteData.S[Type-24][PARTIAL] = Value;
		break;
	case 28://电压之间的相角   转换成相对A相电压的相角 ，那么a相电压相位角始终为0
	case 29:
	case 30:
		TempValue = (WORD)Value;
		if(TempValue>3600)
			TempValue=TempValue-3600;
		if(Type == 30)
			RamDBase.RemoteData.PhaseU[Type-30][PARTIAL] =0;
		else
		{
			//..7022E,,UA--0  UB--240 UC--120
		//..	RamDBase.RemoteData.PhaseU[Type-27][PARTIAL] = 3600-TempValue;
			//..7022E,,UA--0  UB--120 UC--240
#if(MTP_JC==MJC_33)
			if (Type==28)
			{
				TempValue = 0;
			}
#endif
			RamDBase.RemoteData.PhaseU[Type-27][PARTIAL] = TempValue;
			/*7022c
			if(TempValue < RamDBase.RemoteData.PhaseU[Type-27][PARTIAL])
				RamDBase.RemoteData.PhaseU[Type-27][PARTIAL] = TempValue;	
			else if((TempValue - RamDBase.RemoteData.PhaseU[Type-27][PARTIAL]) > 70)
				RamDBase.RemoteData.PhaseU[Type-27][PARTIAL] = TempValue;
			*/
		}
		break;
	//状态字赋值
	case 31:
		RamDBase.FlagByte.ExtMeterStatus = (BYTE)Value;
		break;
	case 32:
		//电表运行状态字 有功无功方向
		//设置系统状态字 ,应该是分相功率方向
		default:
			break;
	}
}

#if (MUSER == MAR_ZHE_JIANG)
///////////////////////////////////////////////////////////////
//	函 数 名 : FreshUJCtoDD
//	函数功能 : //浙江默认无交采但有计量芯片可以调此函数取三相电压
//	处理过程 : 
//	备    注 :
//	作    者 : 
//	时    间 : 2014年10月20日
//	返 回 值 : BOOL
//	参数说明 : long *nAI
///////////////////////////////////////////////////////////////
BOOL FreshUJCtoDD(long *nAI)
{
TRemoteData *p=&RamDBase.RemoteData;

	if(!IsACSupply())
	{
		return FALSE;
	}
	nAI[0] = (long)(p->U[0][0]/10);
	nAI[1] = (long)(p->U[1][0]/10);
	nAI[2] = (long)(p->U[2][0]/10);
	return TRUE;
}
#endif

#if(MJC_TYPE==MJC_TYPE_RN8302)
static void CtAdJustInit(void)
{
	BYTE i;
//..	if(RamDBase.RemoteData.CTAdjustOffset == CTAdjust_FLAG_IDLE)	//..可以整定 ，是否需要？
//..	{
		RamDBase.RemoteData.CTAdjustOffset = CTAdjust_FLAG_Star;
//..		#if(CT_Check == 1)
		RamDBase.RemoteData.CTCheckStatus = CTCheck_FLAG_IDLE;
		for(i=0;i<3;i++)
		{
			CTStatus[i] = 0x55;
			RamDBase.RemoteData.CTStatus[i] = 0x55;
		}
		// cf引脚配置寄存器			
		UWriteRN8302( CFCFG,0x073210);
//..		#endif
//..	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : CtCheckDaemon
//	函数功能 : CT开路检测函数
//	处理过程 : 
//	备    注 : 看RN8302Cmd的长度 现在是41 则调用周期是41*20ms  大概820ms一次，按照检验周期为一分钟，而实际用24s检测一次，而实际周期大概30s一次(加判断过程中延时)
//	作    者 : zsm
//	时    间 : 2015年03月31日
//	返 回 值 : void
//	参数说明 : void                  A  B  C
//				RN8302_CHANNEL_CTL0  0  0  1
//				RN8302_CHANNEL_CTL1  0  1  0
///////////////////////////////////////////////////////////////
#if(MT_MODULE == MT_DF6203_FK || MT_MODULE == MT_DF6204)
static void CtCheckDaemon(void)
{
WORD  wCTStatus;
DWORD dwRdata,dwZdata,dwTmp,dwTmp2,dwOldCount2;
TAdjustPara AdjustPara;
BYTE i,j,k;
DWORD dwCT[3]={0};

//..		RamDBase.RemoteData.dwCTCheckCount;  //..每加一次，理论时间为820ms进入一次
		if(gbyCTAjustOK == 1)
		{
			gbyCTAjustOK = 0;
			CtAdJustInit();
			return;
		}
		if(RamDBase.RemoteData.CTAdjustOffset != CTAdjust_FLAG_IDLE)
		{
			if(RamDBase.RemoteData.CTAdjustOffset == CTAdjust_FLAG_Star)  // 开启CT开短路检测
			{
//..				Trace("Ajust%d-%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTAdjustOffset);
				// 写使能位
				UWriteRN8302( WREN,0xe5);

				dwRdata = UReadRN8302( EMUCFG);
				dwRdata = dwRdata&0x3FFFFF;     //..23 22为零

				UWriteRN8302( EMUCFG,dwRdata);

				dwRdata = UReadRN8302( ADCCFG);
				dwRdata = dwRdata|0x003000;		//..?????????????????????????IN通道为8倍增益

				UWriteRN8302( ADCCFG,dwRdata);
				
				dwRdata = UReadRN8302( CFCFG);
				dwRdata = (dwRdata&0xFF00FFFF)|0x00060000;
				 //..重新配置CFCFG ,打开
				UWriteRN8302( CFCFG,dwRdata);


				// 使能互感器二次侧开短路检测功能
				UWriteRN8302( IPDT_EN,0x19);

				// 写保护
				UWriteRN8302( WREN,0xDC);
				dwOldCount2	= gdwRunCount;
				for(;;)
				{
					dwTmp = UReadRN8302( CheckSum1);
					dwTmp2	= UReadRN8302( CheckSum1);
					if( dwTmp2 == dwTmp )
						break;
					if((DWORD)(gdwRunCount-dwOldCount2) > 60000)
						break;
				}
				CheckSum8302	= dwTmp;
				//..Trace("ctcheck1-Sum8302=%x",CheckSum8302);

				RamDBase.RemoteData.CTAdjustOffset = CTAdjust_FLAG_YINIT;
				RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
				RamDBase.RemoteData.CTCheckCh = 0;
				//..管脚切换，切换到A相
				gpioSet(RN8302_CHANNEL_CTL0,OFF);
				gpioSet(RN8302_CHANNEL_CTL1,OFF);
				return;
			}
			if(RamDBase.RemoteData.CTAdjustOffset == CTAdjust_FLAG_YINIT)  //..理论是380ms的延时，实际上每次都820ms进入的话，此延时不需要
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<500)  
					return;
			//..	Trace("Ajust%d-%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTAdjustOffset);
				RamDBase.RemoteData.YDataAverage = 0;
				RamDBase.RemoteData.nReadData = 0;					//..平均次数
				RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
				RamDBase.RemoteData.CTAdjustOffset = CTAdjust_FLAG_ReadYData;
					return;

			}
			if(RamDBase.RemoteData.CTAdjustOffset == CTAdjust_FLAG_ReadYData)//..读开路情况下的有效值
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<500)  
					return;
			//..	Trace("Ajust%d-%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTAdjustOffset);
//..				RamDBase.RemoteData.nReadData++;
				RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
				dwRdata = UReadRN8302( I_N2);
//..				RamDBase.RemoteData.YDataAverage = RamDBase.RemoteData.YDataAverage+dwRdata;
//..				if(RamDBase.RemoteData.nReadData >= 3)
//..				{
//..					RamDBase.RemoteData.YDataAverage = RamDBase.RemoteData.YDataAverage/RamDBase.RemoteData.nReadData;
				RamDBase.RemoteData.CTAdjustOffset = CTAdjust_FLAG_SaveData;
//..				}
				RamDBase.RemoteData.YDataAverage = dwRdata;
				return;
			}
			if(RamDBase.RemoteData.CTAdjustOffset == CTAdjust_FLAG_SaveData) //..进行CT开短路检测
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<500)  
					return;
				memcpy(&AdjustPara,&Para8302.AdjustPara,sizeof(TAdjustPara));
				AdjustPara.CToffset[RamDBase.RemoteData.CTCheckCh]	= RamDBase.RemoteData.YDataAverage;
				RamDBase.RemoteData.CToffsetTmp[RamDBase.RemoteData.CTCheckCh] = RamDBase.RemoteData.YDataAverage;
				AdjustPara.Sum	=  MakeParaCheckSum((BYTE*)&AdjustPara,(WORD)(sizeof(TAdjustPara)-4));
				memcpy(&Para8302.AdjustPara,&AdjustPara,sizeof(TAdjustPara));
				eepromWrite(EEPROM_JC8302,(BYTE*)&Para8302,sizeof(RN8302Para));
				Write8302ParaFile(&Para8302);
			//..	Trace("Ajust%d-%d,%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTAdjustOffset,AdjustPara.CToffset[RamDBase.RemoteData.CTCheckCh]);
					RamDBase.RemoteData.CTCheckCh++;
				if(RamDBase.RemoteData.CTCheckCh >= 3)   //..结束
				{
					RamDBase.RemoteData.CTAdjustOffset = CTCheck_FLAG_IDLE;//..其实是CTAdjust_FLAG_IDLE 
					RamDBase.RemoteData.CTCheckCh = 0;
					RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
					// 写使能位
					UWriteRN8302( WREN,0xe5);

					dwRdata = UReadRN8302( CFCFG);
					dwRdata = (dwRdata&0xFF00FFFF)|0x00070000;
					// 重新配置CFCFG ,打开
					UWriteRN8302( CFCFG,dwRdata);
					UWriteRN8302( IPDT_EN,0x00);
					// 写保护
					UWriteRN8302( WREN,0xDC);
					dwOldCount2	= gdwRunCount;
					for(;;)
					{
						dwTmp = UReadRN8302( CheckSum1);
						dwTmp2	= UReadRN8302( CheckSum1);
						if( dwTmp2 == dwTmp )
							break;
						if((DWORD)(gdwRunCount-dwOldCount2) > 60000)
							break;
					}
					CheckSum8302	= dwTmp;
				//..	Trace("ctcheck2-Sum8302=%x",CheckSum8302);
				}
				else
				{
					if(RamDBase.RemoteData.CTCheckCh == 1)
					{		//..切B相
							gpioSet(RN8302_CHANNEL_CTL0,OFF);
							gpioSet(RN8302_CHANNEL_CTL1,ON);
					}
					else if(RamDBase.RemoteData.CTCheckCh == 2)
					{		//..切C相
							gpioSet(RN8302_CHANNEL_CTL0,ON);
							gpioSet(RN8302_CHANNEL_CTL1,OFF);
					}
					RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
					RamDBase.RemoteData.CTAdjustOffset = CTAdjust_FLAG_YINIT;
				}
				return;
			}
		}
		else
		{
			if(RamDBase.RemoteData.CTCheckStatus == CTCheck_FLAG_IDLE)
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<1000)  
					return;
		//..		Trace("Check%d-%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTCheckStatus);
				RamDBase.RemoteData.CTCheckStatus = CTCheck_FLAG_YINIT;
				RamDBase.RemoteData.CTCheckCh = 0;
				RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
				// 写使能位
				UWriteRN8302( WREN,0xe5);
			    
				dwRdata = UReadRN8302( EMUCFG);
				dwRdata = dwRdata&0x3FFFFF;     //..23 22为零
				UWriteRN8302( EMUCFG,dwRdata);
     
				dwRdata = UReadRN8302( ADCCFG);
				dwRdata = dwRdata|0x003000;		//..IN通道为8倍增益
				UWriteRN8302( ADCCFG,dwRdata);
				
				dwRdata = UReadRN8302( CFCFG);
				dwRdata = (dwRdata&0xFF00FFFF)|0x00060000;
				// 重新配置CFCFG ,打开
				UWriteRN8302( CFCFG,dwRdata);


				// 使能互感器二次侧开短路检测功能
				UWriteRN8302( IPDT_EN,0x19);

				// 写保护
				UWriteRN8302( WREN,0xDC);
				dwOldCount2	= gdwRunCount;
				for(;;)
				{
					dwTmp = UReadRN8302( CheckSum1);
					dwTmp2	= UReadRN8302( CheckSum1);
					if( dwTmp2 == dwTmp )
						break;
					if((DWORD)(gdwRunCount-dwOldCount2) > 60000)
						break;
				}
				CheckSum8302	= dwTmp;
				//..Trace("ctcheck3-Sum8302=%x",CheckSum8302);
				gpioSet(RN8302_CHANNEL_CTL0,OFF);
				gpioSet(RN8302_CHANNEL_CTL1,OFF);
				return;


			}
			if(RamDBase.RemoteData.CTCheckStatus == CTCheck_FLAG_YINIT)
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<500)  
					return;
		//..		Trace("Check%d-%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTCheckStatus);
				RamDBase.RemoteData.YDataAverage = 0;
				RamDBase.RemoteData.nReadData = 0;					//..平均次数
				RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
				RamDBase.RemoteData.CTCheckStatus = CTCheck_FLAG_ReadYData;

			}
			if(RamDBase.RemoteData.CTCheckStatus == CTCheck_FLAG_ReadYData)
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<500)  
					return;

//..				RamDBase.RemoteData.nReadData++;
				RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
				dwRdata = UReadRN8302( I_N2);
//..				RamDBase.RemoteData.YDataAverage = RamDBase.RemoteData.YDataAverage+dwRdata;
//..				Trace("Check%d-%d,%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTCheckStatus,RamDBase.RemoteData.YDataAverage);
//..				if(RamDBase.RemoteData.nReadData >= 3)
//..				{
//..					RamDBase.RemoteData.YDataAverage = RamDBase.RemoteData.YDataAverage/RamDBase.RemoteData.nReadData;
				RamDBase.RemoteData.CTCheckStatus = CTCheck_FLAG_Check;
//..				}
				RamDBase.RemoteData.YDataAverage = dwRdata;
				return;
			}
			if(RamDBase.RemoteData.CTCheckStatus == CTCheck_FLAG_Check)
			{
				if((gdwRunCount - RamDBase.RemoteData.dwCTCheckCount)<500)  
					return;
				RamDBase.RemoteData.XDataAverage = RamDBase.RemoteData.CToffsetTmp[RamDBase.RemoteData.CTCheckCh];

		//..		Trace("%d,%d,y=%d,x=%d",RamDBase.RemoteData.CTCheckCh,RamDBase.RemoteData.CTCheckStatus,RamDBase.RemoteData.YDataAverage,RamDBase.RemoteData.XDataAverage);
				if(RamDBase.RemoteData.YDataAverage>=RamDBase.RemoteData.XDataAverage)
					dwZdata = RamDBase.RemoteData.YDataAverage-RamDBase.RemoteData.XDataAverage;
				else
					//.dwZdata = RamDBase.RemoteData.XDataAverage-RamDBase.RemoteData.YDataAverage;
					dwZdata	= 0;

				dwRdata = UReadRN8302( (WORD)(FIA+RamDBase.RemoteData.CTCheckCh));
				dwRdata = (DWORD)((float)dwRdata*1000*(Krmsxi));
				//..wCTStatus 0--空载正常  1--开路 2--短路
		//..		Trace("1:%d->%d,%d",RamDBase.RemoteData.CTCheckCh,dwRdata,dwZdata);
				sys_CSGCTParaRead(0x07,dwCT);
				if((dwRdata&0x7FFFFFFF)<0x1)// I<0.001Ib
				{
					if(dwZdata >= 15000000) 
						wCTStatus = 2;   //..完全短路
					else if(dwZdata <= 300) 
						wCTStatus = 1;  //..开路
					else 
						wCTStatus = 0;						//..空载正常
				}
				else if((dwRdata&0x7FFFFFFF)<0x4500)   //..小于4.5A
				{
					if(dwCT[RamDBase.RemoteData.CTCheckCh] == 0)
						dwCT[RamDBase.RemoteData.CTCheckCh] = 10000000;
					if(dwZdata >= dwCT[RamDBase.RemoteData.CTCheckCh] ) //10000000
						wCTStatus = 4;				//..部分短路
					else 
						wCTStatus = 3;				//..带载正常
				}
				else		// I>=0.001Ib
				{
					if(dwZdata > 6000000 ) 
						wCTStatus = 4;             //..部分短路
					else 
						wCTStatus = 3;				//..带载正常
				}
				//..wCTStatus = wCTStatus<<14;
				//..Trace("2:%d->%d",RamDBase.RemoteData.CTCheckCh,wCTStatus);
				//CTStatusCountTestLcd++;
				CTStatusLcd[RamDBase.RemoteData.CTCheckCh] = dwZdata;
#if(  MTP_JC == MJC_33  )
			if(RamDBase.RemoteData.CTCheckCh == 1)
				wCTStatus = 0xaa;
#endif
				switch( wCTStatus )
				{
				case 0://..空载正常
				case 1://..开路
				case 2://..短路
				case 3://..带载正常
				case 4://..部分短路
					for(k=0;k<5;k++)
						{
							if(k==wCTStatus)
								RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][k]++;
							else
								RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][k] = 0;
						}
					if(RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][wCTStatus]>1)
					{
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][wCTStatus] = 0;
						CTStatus[RamDBase.RemoteData.CTCheckCh] = wCTStatus;
						RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = wCTStatus;
					}
					break;
#if(  MTP_JC == MJC_33  )
				case 0xaa:
					for(i=0;i<5;i++)
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][i] = 0;
					CTStatus[RamDBase.RemoteData.CTCheckCh] = 0xaa;
					RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 0xaa;
					break;
#endif
				default:
					for(i=0;i<5;i++)
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][i] = 0;
					CTStatus[RamDBase.RemoteData.CTCheckCh] = 0x55;
					RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 0x55;
					break;
				}
/*
				if(wCTStatus==0)  //..空载正常
				{
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0]++;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4] = 0;
					if(RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0]>1)
					{
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0] = 0;
						CTStatus[RamDBase.RemoteData.CTCheckCh] = 0;
						RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 0;
					}

				}else if(wCTStatus==1) //..开路
				{
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1]++;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4] = 0;
					if(RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1]>1)
					{
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1] = 0;
						CTStatus[RamDBase.RemoteData.CTCheckCh] = 1;
						RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 1;
					}
				} else if(wCTStatus==2)//..短路
				{
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2]++;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4] = 0;
					if(RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2]>1)
					{
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2] = 0;
						CTStatus[RamDBase.RemoteData.CTCheckCh] = 2;
						RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 2;
					}
				}else if(wCTStatus==3) //..带载正常
				{
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3]++;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4] = 0;
					if(RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3]>1)
					{
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3] = 0;
						CTStatus[RamDBase.RemoteData.CTCheckCh] = 3;
						RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 3;
					}
				}else if(wCTStatus==4)//..部分短路
				{
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4]++;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][1] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][2] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][3] = 0;
					RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][0] = 0;
					if(RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4]>1)
					{
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][4] = 0;
						CTStatus[RamDBase.RemoteData.CTCheckCh] = 4;
						RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 4;
					}

				}
				else
				{
					for(i=0;i<5;i++)
						RamDBase.RemoteData.CTStatusCounts[RamDBase.RemoteData.CTCheckCh][i] = 0;
					CTStatus[RamDBase.RemoteData.CTCheckCh] = 0x55;
					RamDBase.RemoteData.CTStatus[RamDBase.RemoteData.CTCheckCh] = 0x55;
				}
*/
				RamDBase.RemoteData.CTCheckCh++;
				if(RamDBase.RemoteData.CTCheckCh>=3)
				{
					// 写使能位
					UWriteRN8302( WREN,0xe5);

					dwRdata = UReadRN8302( CFCFG);
					dwRdata = (dwRdata&0xFF00FFFF)|0x00070000;
					// 重新配置CFCFG ,打开
					UWriteRN8302( CFCFG,dwRdata);
					UWriteRN8302( IPDT_EN,0x00);
					// 写保护
					UWriteRN8302( WREN,0xDC);
					dwOldCount2	= gdwRunCount;
					for(;;)
					{
						dwTmp = UReadRN8302( CheckSum1);
						dwTmp2	= UReadRN8302( CheckSum1);
						if( dwTmp2 == dwTmp )
							break;
						if((DWORD)(gdwRunCount-dwOldCount2) > 60000)
							break;
					}
					CheckSum8302	= dwTmp;
					//..Trace("ctcheck4-Sum8302=%x",CheckSum8302);
					RamDBase.RemoteData.CTCheckCh = 0;
					RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
					RamDBase.RemoteData.CTCheckStatus = CTCheck_FLAG_IDLE;

				}
				else
				{
					if(RamDBase.RemoteData.CTCheckCh == 1)
					{		//..切B相
							gpioSet(RN8302_CHANNEL_CTL0,OFF);
							gpioSet(RN8302_CHANNEL_CTL1,ON);
						
					}
					else if(RamDBase.RemoteData.CTCheckCh == 2)
					{		//..切C相
							gpioSet(RN8302_CHANNEL_CTL0,ON);
							gpioSet(RN8302_CHANNEL_CTL1,OFF);
					}
					RamDBase.RemoteData.dwCTCheckCount = gdwRunCount;
					RamDBase.RemoteData.CTCheckStatus = CTCheck_FLAG_YINIT;
				}
				return;
			}
		}
}
#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : SampleMsTask
//	函数功能 : 采样任务
//	处理过程 : 
//	备    注 : 10ms
//	作    者 : 电表
//	时    间 : 2010年12月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void SampleMsTask(void)
{
BYTE DataSign;//..,DataPg;
WORD Cmd;//..,byTmp;//..,byTPSD;
DWORD tdw;//..,TP;
static DWORD d;
long tl;
float t2;
TMeterData *pData=pMeterData;
DWORD ll;
//..float Pg,Yg;
	if( TaskStep == 0xff )
    	return;
	if( TaskStep >= sizeof(RN8302Cmd) )
	{
		TaskStep	= 0xff;
		byFirstRead	= FALSE;
		AdjustCs5460();
		// 特殊用户处理 
		//更新用户数据
		FreshYCData();
		return;
	}
 	// 命令 
	Cmd = RN8302Cmd[TaskStep];
	switch( Cmd )
	{
	case P_A://读有功功率   //..ok
	case P_B:
	case P_C:
	case P_T:
	case Q_A://读无功功率
	case Q_B:
	case Q_C:
	case Q_T:
	case S_A://读视在功率
	case S_B:
	case S_C:
	case STA:	
#if( MTP_JC	== MJC_33 )
		if((Cmd == P_B) || (Cmd == Q_B) || (Cmd == S_B))	
			tdw =0;
		else
		{
			tdw = UReadRN8302( Cmd);
		}

#else
		tdw = UReadRN8302( Cmd);
#endif	
		if( tdw > POW31 )
		{
			DataSign = 1;
			tdw = ~tdw+1;
		}
		else
		{
			DataSign = 0;
		}
		t2 = (float)((float)tdw*(Kpx)*1000);

		if((Cmd == P_T) || (Cmd == Q_T) || (Cmd == STA) )
		{
			tl = (long)t2;       
			
			if( DataSign == 1 )
			{
				tl = (long)tl * (-1);
			}
			if(Cmd == P_T)
			{
				WriteRemote(6,0, (long)tl);
			}	
			else if(Cmd == Q_T)
			{
				WriteRemote(10,0, (long)tl);
			}	
			else if(Cmd == STA)
			{
				WriteRemote(24,0, (long)tl);
			}					
		}
		else
		{
			tl = (long)t2;			
			if( DataSign == 1 )
			{
				tl = (long)tl*(-1);
			}
			if((Cmd == P_A) || (Cmd == P_B) || (Cmd == P_C))
			{
				WriteRemote((WORD)(7+(Cmd-P_A)),0, (long)tl);
			}
			else if((Cmd == Q_A) || (Cmd == Q_B) || (Cmd == Q_C))
			{	
				WriteRemote((WORD)(11+(Cmd-Q_A)),0, (long)tl);
			}
			else if((Cmd == S_A) || (Cmd == S_B) || (Cmd == S_C))
			{	
				WriteRemote((WORD)(25+(Cmd-S_A)),0, (long)tl);
			}			
		}

		break;
	case PQSign:
			d = UReadRN8302( Cmd);
		break;
#if(MAX_ENERGY_PHASE == 4) //..ok
		//分相电能数据
	case EPA:
	case EPB:
	case EPC:
	case EQA:
	case EQB:
	case EQC:
			tdw = UReadRN8302( Cmd);
		//对读出的数据判断是否在合理的范围以内
		//对分相来说，1.5(6)的表，一秒钟内读出的数据最大为6*220*脉冲常数/(3600*1000)=2.34
		//这样给校时准备的时间为70/2.34=29.9秒，超过29.9秒（6a电流下）还没有给交采校时，电能可能丢失
		//对应到总，各数值都要放大
		if(!byFirstRead)
		{//1秒内	
			if( tdw > 50 )//对电能进行限制
			{
				tdw = UReadRN8302( Cmd);
				if( tdw > 50 )
				{
					tdw = 0;
				}
			}
		}
		else
		{//系统启动这段时间
			if( tdw > 350 )//对电能进行限制
			{
				tdw = UReadRN8302( Cmd);
				if( tdw > 350 )
				{
					tdw = 0;
				}
			}
		}
//..		Trace("%x=%d",Cmd,tdw);
		if(Cmd==EPA)
		{		
			if((d&BIT0)==BIT0)			//A相反向有功
			{
				pData->RemainDBase[1].Data[1]	+= tdw;
			}
			else						//A相正向有功
			{
				pData->RemainDBase[1].Data[0]	+= tdw;
			}
		}
		else if(Cmd==EPB)
		{
			if((d&BIT1)==BIT1)			//B相反向有功	
			{
				pData->RemainDBase[2].Data[1]	+= tdw;
			}
			else						//B相正向有功
			{
				pData->RemainDBase[2].Data[0]	+= tdw;
			}
		}
		else if(Cmd==EPC)
		{
			if((d&BIT2)==BIT2)			//C相反向有功
			{
				pData->RemainDBase[3].Data[1]	+= tdw;
			}
			else						//C相正向有功
			{
				pData->RemainDBase[3].Data[0]	+= tdw;
			}	
		}
		else if(Cmd==EQA)
		{
			if((d&BIT4)==BIT4)			//A相反向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==3)
					pData->RemainDBase[1].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[1].Data[7]	+= tdw;
			}
			else						//A相正向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==1)
					pData->RemainDBase[1].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[1].Data[5]	+= tdw;
			}
		}
		else if(Cmd==EQB)
		{
			if((d&BIT5)==BIT5)			//B相反向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==3)
					pData->RemainDBase[2].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[2].Data[7]	+= tdw;
			}
			else						//B相正向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==1)
					pData->RemainDBase[2].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[2].Data[5]	+= tdw;
			}	
		}
		else if(Cmd==EQC)
		{
			if((d&BIT6)==BIT6)			//C相反向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==3)
					pData->RemainDBase[3].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[3].Data[7]	+= tdw;
			}
			else						//C相正向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==1)
					pData->RemainDBase[3].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[3].Data[5]	+= tdw;
			}
		}

		break;
#endif

	case EPT:           //..ok
	case EQT:
			tdw = UReadRN8302( Cmd);
		if(!byFirstRead)
		{
			if( tdw > 150 )//对电能进行限制
			{
				tdw = UReadRN8302( Cmd);
				if( tdw > 150 )
				{
					tdw = 0;
				}
			}
		}
		else
		{
			if( tdw > 1050 )//对电能进行限制
			{
				tdw = UReadRN8302( Cmd);
					if( tdw > 1050 )
				{
					tdw = 0;
				}
			}
		}
		if(Cmd==EPT)
		{
			if((d&BIT3)==BIT3)			//合相反向有功
			{
				pData->RemainDBase[0].Data[1]	+= tdw;
			}
			else						//..合相正向有功
			{
				pData->RemainDBase[0].Data[0]	+= tdw;
			}
		}
		else if(Cmd==EQT)
		{
			if((d&BIT7)==BIT7)			//合相反向无功
			{
				ll =GetQuadrantNow();
				if(ll==3)
					pData->RemainDBase[0].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[0].Data[7]	+= tdw;
			}
			else						//..合相正向无功
			{
				ll= GetQuadrantNow();
				if(ll==1)
					pData->RemainDBase[0].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[0].Data[5]	+= tdw;			
			}
		}
		break;
	//..电压电流寄存器里的值计算没有直接给出，根据校正计算公式反推， 
	//.. 额定电压 Un ==220V  额定电流Ib = 1.5A 脉冲常数 EC = 3200 电压采样 Vu = 220mV Vi = 50mv
	//.. 电压有效值寄存器值 Ur = INT[(Vu/800)*POW27] , 而Vu = 220mv时Un = 220v   而当寄存器值Ur减半，则推算Vi减半，Un减半
	//.. 读电压寄存器值后计算对应的真实电压值为：Vu = (Ur*800)/POW27  求出有效值寄存器所对应的电压采样值，再根据 Ux/220v = Vu/220mv 算出此时对应的电压值
	//..  V = (Ur*800)/POW27*(220/SIMPLE_VOL)
	case U_A://读电压值  
	case U_B:
	case U_C:
	case I_A://读电流值
	case I_B:
	case I_C:
	case I_N:
	case USUM:					//暂时未处理
	case ISUM:					//暂时未处理
#if( MTP_JC	== MJC_33 )
		if((Cmd == U_B) || (Cmd == I_B) )	
			tdw =0;
		else
		{
			tdw = UReadRN8302( Cmd);
		}
#else
		tdw = UReadRN8302( Cmd);
#endif
		if((Cmd>=U_A)&&(Cmd<=U_C))
		{
//..			Trace("U%d = %x",Cmd,tdw);
			tdw = (DWORD)((float)tdw*1000*(Krmsxu));
		}
		else
			tdw = (DWORD)((float)tdw*1000*(Krmsxi));
		if(Cmd == I_N)
		{
			WriteRemote(23,0, (long)tdw);
		}
		else
		{
			if((Cmd == U_A) || (Cmd == U_B) || (Cmd == U_C) )
			{					
				WriteRemote((WORD)(Cmd-U_A),0, (long)tdw);
			}
			else if((Cmd == I_A) || (Cmd == I_B) || (Cmd == I_C) )
			{
				WriteRemote((WORD)((Cmd-I_A)+3),0, (long)tdw);
			}	
		}
		break;
	case PfA://读功率因数值  //..ok
	case PfB:
	case PfC:
	case PfTA:
#if( MTP_JC	== MJC_33 )
		if(Cmd == PfB) 	
			tdw =0;
		else
		{
			tdw = UReadRN8302( Cmd);
		}
#else
	tdw = UReadRN8302( Cmd);
#endif
		if( tdw > POW23 )
		{
			tdw = POW24 - tdw;
		}

		tdw = tdw * 125 / POW20;           //..tdw*1000/POW23;
		if( Cmd == PfTA )
		{
			WriteRemote(14,0, (long)tdw);
		}
		else
		{
			WriteRemote((WORD)(15+(Cmd - PfA)),0, (long)tdw);
		}
		break;
	case UFreq:  //..ok
		tdw = UReadRN8302( Cmd);
//..		tdw = tdw * 100 / POW13;//保留2位小数
		tdw = (DWORD)(((float)Fosc*8/(float)tdw)*100);
		Var.wFreq	= (WORD)tdw;
		WriteRemote(18,0, (long)tdw);
		break;
	case YUA:	//电压和电流之间的相位角
	case YUB:
	case YUC:
	case YIA:
	case YIB:
	case YIC:
// #if( MTP_JC	== MJC_33 )
// 		if(Cmd == YUB||YIB) 	
// 			tdw =0;
// 		else
// 		{
// 			tdw = UReadRN8302( Cmd);
// 		}
// #else
		tdw = UReadRN8302( Cmd);
//#endif

		tdw = (DWORD)(((float)tdw/POW24)*3600);
#if(((CSG_PROVINCE == _CGS_GUANGXI_)||(CSG_PROVINCE == _CGS_GUANGDONG_))&&(MTP_JC	!= MJC_33))
		if(Cmd ==YUA)
		{
			RamDBase.RemoteData.PhaseU[0][0] = (WORD)tdw;
		}
		else if(Cmd ==YUB)
		{
			RamDBase.RemoteData.PhaseU[2][0] = (WORD)tdw;
		}
		else if(Cmd ==YUC)
		{
			RamDBase.RemoteData.PhaseU[1][0] = (WORD)tdw;			
		}
		else if(Cmd ==YIA)
		{
			RamDBase.RemoteData.PhaseI[0][0] = (WORD)tdw;			
		}
		else if(Cmd ==YIB)
		{
			RamDBase.RemoteData.PhaseI[2][0] = (WORD)tdw;			
		}
		else if(Cmd ==YIC)
		{
			RamDBase.RemoteData.PhaseI[1][0] = (WORD)tdw;			
		}
#else
		if(Cmd ==YUA||Cmd ==YUB||Cmd ==YUC)
		{
			RamDBase.RemoteData.PhaseU[Cmd-YUA][0] = (WORD)tdw;
		}
		else
		{
			RamDBase.RemoteData.PhaseI[Cmd-YIA][0] = (WORD)tdw;
		}
#endif
		break;
	case DeviceID:
		tdw = UReadRN8302( Cmd);;
//..		Trace("DeviceID=%x",tdw);
		break;
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE==MT_DF6204)
	case CT_CHECK:
		CtCheckDaemon();
		break;
#endif
	default:
		break;

	}
	TaskStep++;
}
//para8302Read 函数为读参数函数，在调试时需要可以加上
static void para8302Read(void)
{
	BYTE i;
	DWORD tdw;
	// 写使能位
	tdw = UReadRN8302( WREN);
	Trace("WREN=%x",tdw);
	MySleep(100);
	// 切换到EMM模式
	tdw = UReadRN8302( WMSW);
	Trace("WMSW=%x",tdw);
	MySleep(100);
	// 软件复位
	tdw = UReadRN8302( SOFTRST);
	Trace("SOFTRST=%x",tdw);
	MySleep(100);
	// 计量控制位
	tdw = UReadRN8302( EMUCON);
	Trace("EMUCON=%x",tdw);
	MySleep(100);
	// 高频脉冲计数寄存器1
	tdw = UReadRN8302( HFConst1);
	Trace("HFConst1=%x",tdw);
	MySleep(100);
	for(i=0;i<3;i++)
	{
		// 电压增益初始化
		tdw = UReadRN8302( GSUA+i);
		Trace("GSUA%d=%x",i,tdw);
		MySleep(100);
	}
	for(i=0;i<4;i++)
	{
		// 电流增益初始化
		tdw = UReadRN8302( GSIA+i);
		Trace("GSIA%d=%x",i,tdw);
		MySleep(100);
	}
	// 相位补偿区域设置寄存器 
	tdw = UReadRN8302( PRTH1L);
	Trace("PRTH1L=%x",tdw);
	MySleep(100);
	tdw = UReadRN8302( PRTH1H);
	Trace("PRTH1H=%x",tdw);
	MySleep(100);
	tdw = UReadRN8302(PRTH2L);
	Trace("PRTH2L=%x",tdw);
	MySleep(100);
	tdw = UReadRN8302( PRTH2H);
	Trace("PRTH2H=%x",tdw);
	MySleep(100);

	//..采样通道I分段相位校正寄存器 A B C 
	for(i=0;i<3;i++)
	{
	tdw = UReadRN8302( PHSIA+i);
	Trace("PHSIA%d=%x",i,tdw);
	MySleep(100);
	}
	//..有功功率增益	
	for(i=0;i<3;i++)
	{
		tdw = UReadRN8302( GPA+i);
		Trace("GPA%d=%x",i,tdw);
		MySleep(100);
	}
	//..无功功率增益
	for(i=0;i<3;i++)
	{
		tdw = UReadRN8302( GQA+i);
		Trace("GQA%d=%x",i,tdw);
		MySleep(100);
	}
	//..视在功率增益
	for(i=0;i<3;i++)
	{
		tdw = UReadRN8302( GSA+i);
		Trace("GSA%d=%x",i,tdw);
		MySleep(100);
	}
	//..有功分段相位校正寄存器 低段
	for(i=0;i<3;i++)
	{
		tdw = UReadRN8302(PA_PHSL+i);
		Trace("PA_PHSL%d=%x",i,tdw);
		MySleep(100);
	}
	//..有功功率Offset
	for(i=0;i<3;i++)
	{
		tdw = UReadRN8302( PA_OS+i);
		Trace("PA_OS%d=%x",i,tdw);
		MySleep(100);
	}
	//..电流有效值Offset
	for(i=0;i<3;i++)
	{
		tdw = UReadRN8302( IA_OS+i);
		Trace("IA_OS%d=%x",i,tdw);
		MySleep(100);
	}

	// 有功视在启动电流阈值寄存器
	tdw = UReadRN8302( IStart_PS);
	Trace("IStart_PS=%x",tdw);
	MySleep(100);	
	
	// 过零阈值寄存器
	tdw = UReadRN8302( ZXOT);
	Trace("ZXOT=%x",tdw);
	MySleep(100);	
	// cf引脚配置寄存器
	tdw = UReadRN8302( CFCFG);
	Trace("CFCFG=%x",tdw);
	MySleep(100);	
	// EMU配置寄存器
	tdw = UReadRN8302( EMUCFG);
	Trace("EMUCFG=%x",tdw);
	MySleep(100);	
	// 采样数据写缓存控制寄存器
	tdw = UReadRN8302(WSAVECON);
	Trace("WSAVECON=%x",tdw);
	MySleep(100);
}
static void para8302Set(RN8302Para *pPara)
{
BYTE i;
	// 写使能位
	UWriteRN8302( WREN,0xe5);
	// 切换到EMM模式
	UWriteRN8302( WMSW,0xA2);
	// 软件复位
	UWriteRN8302( SOFTRST,0xfa);
	MySleep(10);
	// 写使能位
	UWriteRN8302( WREN,0xe5);
	// 切换到EMM模式
	UWriteRN8302( WMSW,0xA2);
	// 计量控制位
	UWriteRN8302( EMUCON,0x777777);			
	// 高频脉冲计数寄存器1
	UWriteRN8302( HFConst1,pPara->CtrlPara.wHFConst1);
	for(i=0;i<3;i++)
	{
		// 电压增益初始化
		UWriteRN8302( (WORD)(GSUA+i),pPara->AdjustPara.UGain[i]);
	}
	for(i=0;i<4;i++)
	{
		// 电流增益初始化
		UWriteRN8302( (WORD)(GSIA+i),(DWORD)(pPara->AdjustPara.IGain[i]));
	}
	// 相位补偿区域设置寄存器
	UWriteRN8302( PRTH1L,pPara->AreaPara.wPRTH1LSet);
	UWriteRN8302( PRTH1H,pPara->AreaPara.wPRTH1HSet);
	UWriteRN8302( PRTH2L,pPara->AreaPara.wPRTH2LSet);
	UWriteRN8302( PRTH2H,pPara->AreaPara.wPRTH2HSet);
	//..采样通道I分段相位校正寄存器 A B C 
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(PHSIA+i),pPara->AdjustPara.PSHI[i]);
	}
	//..有功功率增益	
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(GPA+i),pPara->AdjustPara.PGain[i]);
	}
	//..无功功率增益
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(GQA+i),pPara->AdjustPara.QGain[i]);
	}
	//..视在功率增益
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(GSA+i),pPara->AdjustPara.SGain[i]);
	}
	//..有功分段相位校正寄存器 低段
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(PA_PHSL+i),pPara->AdjustPara.PhsReg[i][0]);
	}
	//..有功功率Offset
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(PA_OS+i),pPara->AdjustPara.Poffset[i]);
	}
		//..电流有效值Offset
	for(i=0;i<3;i++)
	{
		UWriteRN8302( (WORD)(IA_OS+i),pPara->AdjustPara.Ioffset[i]);
	}
	for(i=0;i<3;i++)
		RamDBase.RemoteData.CToffsetTmp[i] = pPara->AdjustPara.CToffset[i];

	// 有功视在启动电流阈值寄存器
	UWriteRN8302( IStart_PS,pPara->CtrlPara.wIStart_PS);


	// 过零阈值寄存器
	UWriteRN8302( ZXOT,pPara->CtrlPara.wZXOT);

	// cf引脚配置寄存器
	UWriteRN8302( CFCFG,pPara->CtrlPara.dwCfCfg);

	// EMU配置寄存器
	UWriteRN8302( EMUCFG,pPara->CtrlPara.dwEmuCfg);

	// 采样数据写缓存控制寄存器
	UWriteRN8302( WSAVECON,pPara->CtrlPara.byWsaveCon);

	// 写保护寄存器
	UWriteRN8302( WREN,0xDC);


}

void InitSample(void)
{
DWORD dwTmp,dwTmp2,dwOldCount;
	// 确保8302不在复位状态
	gpioSet(RN8302_RESET,ON);	//低电平复位，高电平为正常工作状态
	// 全局变量初始化 
	VolFlag		= 0;
	TaskStep	= 0xff;
	IsAdjust5460 = 0x00;
	AdjustCount  = 0x5a;
	memset(&RamDBase, 0, sizeof(TRamDBase));
	// 8302复位计数器
	RN8302ResetCount = 0;
	RamDBase.RemoteData.CTStatus[0] = 0x55;
	RamDBase.RemoteData.CTStatus[1] = 0x55;
	RamDBase.RemoteData.CTStatus[2] = 0x55;
	//检验当前内存参数是否正常
	if(Check8302Para(&Para8302) != 0x7)
	{
		LoadParameter();
	}
	else
		Trace("参数正常");
	//设置7022参数、初始化硬件芯片
	para8302Set(&Para8302);
	//获取校表数据的校验 资料上说 1/3秒以后才能计算出校验
	MySleep(1000);  //?????????????????????????????????????????????????时间如何确定？
	dwOldCount	= gdwRunCount;
	for(;;)
	{
		dwTmp = UReadRN8302( CheckSum1);
		dwTmp2	= UReadRN8302( CheckSum1);
		if( dwTmp2 == dwTmp )
			break;
		if((DWORD)(gdwRunCount-dwOldCount) > 60000)
			break;
	}
	CheckSum8302	= dwTmp;
#if(SEL_DEAL_HARMONY)
	//初始化谐波计算
//.	InitHarmonyTask();
#endif
}
static void AdjustInit( BYTE Type )
{
BYTE i,j;
TAdjustPara *pPara;
	//参数0和1通过参数来下，不通过命令来初始化
	//add by zhangfazhong 
	//参数0和1在校准电表操作后需要重新通过参数下
	if( Type&0x01 )
	{
		UseDefaultPara(0,&Para8302);
		Para8302.AreaPara.Sum	=  MakeParaCheckSum((BYTE*)&Para8302.AreaPara,(WORD)(sizeof(TAreaPara)-4));
		UseDefaultPara(1,&Para8302);
		Para8302.CtrlPara.Sum	=  MakeParaCheckSum((BYTE*)&Para8302.CtrlPara,(WORD)(sizeof(TCtrlPara)-4));
	}
	pPara	= &Para8302.AdjustPara;
	//清掉电压电流增益系数
	if( Type&0x01 )
	{
		for(i=0; i<3; i++)
		{
			pPara->UGain[i] = 0x0000;
			pPara->IGain[i] = 0x0000;
		}
			pPara->IGain[3] = 0x0000;
	}
	//清掉功率增益系数
	if( Type&0x02 )
	{
			for(j=0; j<3; j++)
			{
				pPara->PGain[j] = 0x0000;		//..有功功率校正值
				pPara->QGain[j] = 0x0000;		//..无功功率校正值
				pPara->SGain[j] = 0x0000;		//..视在功率校正值
				pPara->Poffset[j] = 0x0000;		//..有功功率offset值
				pPara->Ioffset[j] = 0x0000;		//..电流offset值
//..				pPara->CToffset[j] = 0x00000000;//..CT检测offset值	
			}
				pPara->Ioffset[3] = 0x0000;
	}
	
	//清掉相角系数(大)
	if( Type&0x04 )
	{
		for(i=0; i<3; i++)
		{	
			pPara->PSHI[i] = 0x00808080;
			pPara->PhsReg[i][0] = 0x00000000;

		}
	}
	
	//清掉相角系数(小)
	if( Type&0x08 )
	{
		for(i=0; i<3; i++)
		{
			pPara->PhsReg[i][1] = 0x00000000;
			pPara->PhsReg[i][2] = 0x00000000;
		}
	}
	pPara->Sum	=  MakeParaCheckSum((BYTE*)pPara,(WORD)(sizeof(TAdjustPara)-4));
	eepromWrite(EEPROM_JC8302,(BYTE*)&Para8302,sizeof(RN8302Para));
	Write8302ParaFile(&Para8302);
}
//..OFFSET校正，
static void CalibrateOffset( BYTE Type)
{
BYTE i;
WORD Data;
TAdjustPara AdjustPara;
float tP,tI;
	memcpy(&AdjustPara,&Para8302.AdjustPara,sizeof(TAdjustPara));
	for(i=0; i<3; i++)
	{
#if( MTP_JC == MJC_33 )
		if( i == 1 )
		{
			continue;
		}
#endif
		tI = (float)AdjustI[i]/ADJUST_TIMES;
		tI = tI*tI;
		Data = (WORD)(~((WORD)tI&0x7FFF)+1)|0x8000;
		AdjustPara.Ioffset[i] = Data;
		if( i == 2 )
		{
			AdjustPara.Ioffset[3]	= (WORD)Data;

		}
		tP = (float)AdjustP[i]/ADJUST_TIMES;
		tP = tP*tP;
		Data = (WORD)(~((WORD)tP&0x7FFF)+1)|0x8000;
		AdjustPara.Poffset[i] = Data;
	}
	AdjustPara.Sum	=  MakeParaCheckSum((BYTE*)&AdjustPara,(WORD)(sizeof(TAdjustPara)-4));
	memcpy(&Para8302.AdjustPara,&AdjustPara,sizeof(TAdjustPara));
	eepromWrite(EEPROM_JC8302,(BYTE*)&Para8302,sizeof(RN8302Para));
	Write8302ParaFile(&Para8302);
}
//..电压电流整定
void CalibrateUI(BYTE Type)
{
BYTE i;
DWORD Data;
TAdjustPara AdjustPara;
float tf;
	memcpy(&AdjustPara,&Para8302.AdjustPara,sizeof(TAdjustPara));
	for(i=0; i<3; i++)
	{
#if( MTP_JC == MJC_33 )
		if( i == 1 )
		{
			continue;
		}
#endif
		if(AdjustU[i])
			tf = (float)(stdU[i] * ADJUST_TIMES) / AdjustU[i] - 1;
		if( tf < 0 )
		{
			Data = POW16 - (DWORD)(fabs(tf)*(POW15));
		}
		else
		{
			Data = (DWORD)(tf*(POW15));
		}		
		// 写入电压系数
		AdjustPara.UGain[i]	= (WORD)Data;
//..		Trace("写入电压系数=%d",Data);
		if(AdjustI[i])
			tf = (float)stdI[i] * ADJUST_TIMES / AdjustI[i] - 1;
		if( tf < 0 )
		{
			Data = POW16 - (DWORD)(fabs(tf)*(POW15));
		}
		else
		{
			Data = (DWORD)(tf*(POW15));
		}
		// 写入电流系数
		AdjustPara.IGain[i]	= (WORD)Data;
//..		Trace("写入电流系数=%d",Data);
		if( i == 2 )
		{
				// 零序电流只写一次
			tf = 0;
			if(AdjustZeroI)
				tf = (float)stdI[i] * ADJUST_TIMES / AdjustZeroI - 1;
			if( tf < 0 )
			{
				Data = POW16 - (DWORD)(fabs(tf)*(POW15));
			}
			else
			{
				Data = (DWORD)(tf*(POW15));
			}
			AdjustPara.IGain[3]	= (WORD)Data;

		}
	}
	AdjustPara.Sum	=  MakeParaCheckSum((BYTE*)&AdjustPara,(WORD)(sizeof(TAdjustPara)-4));
	memcpy(&Para8302.AdjustPara,&AdjustPara,sizeof(TAdjustPara));
	eepromWrite(EEPROM_JC8302,(BYTE*)&Para8302,sizeof(RN8302Para));
	Write8302ParaFile(&Para8302);
// 	eepromRead(EEPROM_JC8302,sizeof(RN8302Para),(BYTE*)&Para8302Test);
// 	for(i=0;i<3;i++)
// 	{
// 		Trace("bak %d = %d",i,Para8302Test.AdjustPara.UGain[i]);
// 	}

}

//Type 	0	校准电压电流
//	1	功率校准
//	2	角差校准
//..8302只用角差校准。角差校准有三种方法：功率法校准，角度法校准，功率误差法校准。这里选功率法校准。
//..角度整定分分段与不分段两种

static void CalibratePhaseAndPower( BYTE Type )
{
BYTE i;
//..DWORD tdw;
TAdjustPara AdjustPara;
TAreaPara AreaPara;
float gfErr;//..,Sreal,Pfreal,Stest,Pf
float fp,fq,f1,f2;
	if(Type!=2)  //..只有角差整定
		return;
	memcpy(&AdjustPara,&Para8302.AdjustPara,sizeof(TAdjustPara));
	memcpy(&AreaPara,&Para8302.AreaPara,sizeof(TAreaPara));
	for(i=0; i<3; i++)
	{
#if( MTP_JC == MJC_33 )
		if( i == 1 )
		{
			continue;
		}
#endif
		fp		= (float)(AdjustP[i] / ADJUST_TIMES);
		fq		= (float)(AdjustQ[i] / ADJUST_TIMES);
		f1		= (float)stdP[i];
		f2		= (float)stdQ[i];

		gfErr = fp/f1 -1;  //..误差
		gfErr = (float)((asin(-gfErr/1.732))*57.29578/0.017578);				// 弧度转成角度
#if( MJC_RegionSet ) //..分段
			if( stdI[0] < ANGLE_CUR_L ) //..小电流
			{
				if(gfErr >= 0)
				{
					AdjustPara.PSHI[i] = ((AdjustPara.PSHI[i]&0xffff00)|0x000080) - (BYTE)gfErr;
				}
				else
				{
					gfErr = -gfErr;
					AdjustPara.PSHI[i] = ((AdjustPara.PSHI[i]&0xffff00)|0x000080) + (BYTE)gfErr;
				}
//..				Trace("1:PSHI[%d]=%x",i,AdjustPara.PSHI[i]);
			}	
			else//..大电流
			{
				if(gfErr >= 0)
				{
					AdjustPara.PSHI[i] = ((AdjustPara.PSHI[i]&0x00ffff)|800000) - (((DWORD)((BYTE)gfErr)*65536)&0x00ff0000);
				}
				else
				{
					gfErr = -gfErr;
					AdjustPara.PSHI[i] = ((AdjustPara.PSHI[i]&0x00ffff)|0x800000) + (((DWORD)((BYTE)gfErr)*65536)&0x00ff0000);
				}
//..				Trace("2:PSHI[%d]=%x",i,AdjustPara.PSHI[i]);
			}

#else	//..不分段
		if((AreaPara.wPRTH1HSet==0)&&(AreaPara.wPRTH1LSet==0)&&(AreaPara.wPRTH2HSet==0)&&(AreaPara.wPRTH2LSet==0))
		{
			if(gfErr >= 0)
			{
				AdjustPara.PSHI[i] = 0x808080 - (BYTE)gfErr;
			}
			else
			{
				gfErr = -gfErr;
				AdjustPara.PSHI[i] = 0x808080 +(BYTE)gfErr;
			}
//..				Trace("3:PSHI[%d]=%x",i,AdjustPara.PSHI[i]);
		}
		else
		{
			if(gfErr >= 0)
			{
				AdjustPara.PSHI[i] = AdjustPara.PSHI[i] - (((DWORD)((BYTE)gfErr)<<8)&0x0000ff00);
			}
			else
			{
				gfErr = -gfErr;
				AdjustPara.PSHI[i] = AdjustPara.PSHI[i] - (((DWORD)((BYTE)gfErr)<<8)&0x0000ff00);
			}
//..				Trace("4:PSHI[%d]=%x",i,AdjustPara.PSHI[i]);
		}
#endif
	}
	AdjustPara.Sum	=  MakeParaCheckSum((BYTE*)&AdjustPara,(WORD)(sizeof(TAdjustPara)-4));
	memcpy(&Para8302.AdjustPara,&AdjustPara,sizeof(TAdjustPara));
	eepromWrite(EEPROM_JC8302,(BYTE*)&Para8302,sizeof(RN8302Para));
	Write8302ParaFile(&Para8302);
}
#elif(MJC_TYPE==MJC_TYPE_ATT7022)
const BYTE ATT7022BCmd[] = {P_A, P_B, P_C, PT, QA, QB, QC, QT,SA,SB,SC,ST, URMSA, URMSB, URMSC, IRMSA, 
														IRMSB, IRMSC,IRMST, RMSADC7, SFlag, PFlag,PFA,PFB,PFC,PFT, FREQ,PGA,PGB,PGC,PGT, YUAUB,YUAUC,YUBUC,
														EPA,EPB,EPC,EPT,EQA,EQB,EQC,EQT,TempD};
///////////////////////////////////////////////////////////////
//	函 数 名 : SampleMsTask
//	函数功能 : 采样任务
//	处理过程 : 
//	备    注 : 10ms
//	作    者 : 电表
//	时    间 : 2010年12月22日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void SampleMsTask(void)
{
BYTE DataSign,DataPg;
BYTE Cmd,byTmp/*,byTPSD*/;
DWORD tdw/*,TP*/;
static DWORD d;
long tl;
float t2;
TMeterData *pData=pMeterData;
DWORD ll;
float Pg,Yg;

	if( TaskStep == 0xff )
    	return;
	if( TaskStep >= sizeof(ATT7022BCmd) )
	{
		TaskStep	= 0xff;
		byFirstRead	= FALSE;
		AdjustCs5460();
		// 特殊用户处理 
		//更新用户数据
		FreshYCData();
		return;
	}
 	// 命令 
	Cmd = ATT7022BCmd[TaskStep];
	switch( Cmd )
	{
	case P_A://读有功功率
	case P_B:
	case P_C:
	case PT:
	case QA://读无功功率
	case QB:
	case QC:
	case QT:
	case SA:
	case SB:
	case SC:
	case ST:	
#if( MTP_JC	== MJC_33 )
		if((Cmd == P_B) || (Cmd == QB) || (Cmd == SB))	
			tdw =0;
		else
		tdw = ReadMeasureData( Cmd );
#else
		tdw = ReadMeasureData( Cmd );
#endif
		if( tdw > POW23 )
		{
			DataSign = 1;
			tdw = POW24 - tdw;
		}
		else
		{
			DataSign = 0;
		}
		t2 =(float)(tdw*K_RATE*1000);			

		if((Cmd == PT) || (Cmd == QT) || (Cmd == ST) )
		{
			tl = t2*POW01;       //..TTT=TT*2*K
			
			if( DataSign == 1 )
			{
				tl = (long)tl * (-1);
			}
			/*
			else
			{
				tl = tl;
			}
			*/
			if(Cmd == PT)
			{
			//..	Trace("%d=%d",Cmd,tdw);
				WriteRemote(6,0, (long)tl);
			}	
			else if(Cmd == QT)
			{
			//..	Trace("%d=%d",Cmd,tdw);
				WriteRemote(10,0, (long)tl);
			}	
			else if(Cmd == ST)
			{
			//..	Trace("%d=%d",Cmd,tdw);
				WriteRemote(24,0, (long)tl);
			}					
		}
		else
		{
			tl = t2;				//..TTT=TT*K
			if( DataSign == 1 )
			{
				tl = (long)tl*(-1);
			}
			/*
			else
			{
				tl = tl;
			}
			*/
			if((Cmd == P_A) || (Cmd == P_B) || (Cmd == P_C))
			{
		//..		Trace("%d=%d",Cmd,tdw);
				WriteRemote(7+(Cmd-P_A),0, (long)tl);
			}
			else if((Cmd == QA) || (Cmd == QB) || (Cmd == QC))
			{	
				WriteRemote(11+(Cmd-QA),0, (long)tl);
			}
			else if((Cmd == SA) || (Cmd == SB) || (Cmd == SC))
			{	
				WriteRemote(25+(Cmd-SA),0, (long)tl);
			}			
		}
		break;
	case PFlag:	
		d = ReadMeasureData( PFlag );
//..		Trace("PFlag%d=%d",Cmd,d);
		//写扩展电表状态字用于判断电压电流逆相序
		WriteRemote(32,0, (long)d);
		break;	
#if(MAX_ENERGY_PHASE == 4)
		//分相电能数据
/*
	case PosEPA2:
	case PosEPB2:
	case PosEPC2:
	case NegEPA2:
	case NegEPB2:
	case NegEPC2:
	case PosEQA2:
	case PosEQB2:
	case PosEQC2:
	case NegEQA2:
	case NegEQB2:
	case NegEQC2:
*/
	case EPA:
	case EPB:
	case EPC:
	case EQA:
	case EQB:
	case EQC:
		tdw = ReadMeasureData( Cmd );
		//对读出的数据判断是否在合理的范围以内
		//对分相来说，1.5(6)的表，一秒钟内读出的数据最大为6*220*脉冲常数/(3600*1000)=2.34
		//这样给校时准备的时间为70/2.34=29.9秒，超过29.9秒（6a电流下）还没有给交采校时，电能可能丢失
		//对应到总，各数值都要放大
		if(!byFirstRead)
		{//1秒内	
			if( tdw > 10 )//对电能进行限制
			{
			//..	tdw = ReadMeasureData( BckReg );
				tdw = UReadATT7022( BckReg );
				if( tdw > 10 )
				{
					tdw = 0;
				}
			}
		}
		else
		{//系统启动这段时间
			if( tdw > 70 )//对电能进行限制
			{
		//..	tdw = ReadMeasureData( BckReg );
				tdw = UReadATT7022( BckReg );
				if( tdw > 70 )
				{
					tdw = 0;
				}
			}
		}
//..		Trace("%x=%d",Cmd,tdw);
		if(Cmd==EPA)
		{		
			if((d&BIT0)==BIT0)			//A相反向有功
			{
				pData->RemainDBase[1].Data[1]	+= tdw;
			}
			else						//A相正向有功
			{
				pData->RemainDBase[1].Data[0]	+= tdw;
			}
		}
		else if(Cmd==EPB)
		{
			if((d&BIT1)==BIT1)			//B相反向有功	
			{
				pData->RemainDBase[2].Data[1]	+= tdw;
			}
			else						//B相正向有功
			{
				pData->RemainDBase[2].Data[0]	+= tdw;
			}
		}
		else if(Cmd==EPC)
		{
			if((d&BIT2)==BIT2)			//C相反向有功
			{
				pData->RemainDBase[3].Data[1]	+= tdw;
			}
			else						//C相正向有功
			{
				pData->RemainDBase[3].Data[0]	+= tdw;
			}	
		}
		else if(Cmd==EQA)
		{
			if((d&BIT4)==BIT4)			//A相反向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==3)
					pData->RemainDBase[1].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[1].Data[7]	+= tdw;
				//.pData->RemainDBase[1].Data[3]	+= tdw;
			}
			else						//A相正向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==1)
					pData->RemainDBase[1].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[1].Data[5]	+= tdw;
				//.pData->RemainDBase[1].Data[2]	+= tdw;
			}
		}
		else if(Cmd==EQB)
		{
			if((d&BIT5)==BIT5)			//B相反向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==3)
					pData->RemainDBase[2].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[2].Data[7]	+= tdw;
				//.pData->RemainDBase[2].Data[3]	+= tdw;
			}
			else						//B相正向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==1)
					pData->RemainDBase[2].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[2].Data[5]	+= tdw;
				//.pData->RemainDBase[2].Data[2]	+= tdw;
			}	
		}
		else if(Cmd==EQC)
		{
			if((d&BIT6)==BIT6)			//C相反向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==3)
					pData->RemainDBase[3].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[3].Data[7]	+= tdw;
				//.pData->RemainDBase[3].Data[3]	+= tdw;
			}
			else						//C相正向无功
			{
				ll= GetQuadrantNowABC(Cmd);
				if(ll==1)
					pData->RemainDBase[3].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[3].Data[5]	+= tdw;
				//.pData->RemainDBase[3].Data[2]	+= tdw;
			}
		}

/*
		//A相正向有功
		if( Cmd == PosEPA2 )
		{
			pData->RemainDBase[1].Data[0]	+= tdw;
		}
		//A相反向有功
		else if( Cmd == NegEPA2 )	
		{
			pData->RemainDBase[1].Data[1]	+= tdw;
		}
		//C相正向有功
		else if( Cmd == PosEPC2 )	
		{
			pData->RemainDBase[3].Data[0]	+= tdw;
		}
		//C相反向有功
		else if( Cmd == NegEPC2 )	
		{
			pData->RemainDBase[3].Data[1]	+= tdw;
		}
		//A相正向无功
		else if( Cmd == PosEQA2 )	
		{
			pData->RemainDBase[1].Data[2]	+= tdw;
		}

		//A相反向向无功
		else if( Cmd == NegEQA2 )	
		{
			pData->RemainDBase[1].Data[3]	+= tdw;
		}
		//C相正向无功
		else if( Cmd == PosEQC2 )	
		{
			pData->RemainDBase[3].Data[2]	+= tdw;
		}
		//C相反向向无功
		else if( Cmd == NegEQC2 )	
		{
			pData->RemainDBase[3].Data[3]	+= tdw;
		}			
		//B相正向有功
		else if( Cmd == PosEPB2 )	
		{
			pData->RemainDBase[2].Data[0]	+= tdw;
		}
		//B相反向有功
		else if( Cmd == NegEPB2 )	
		{
			pData->RemainDBase[2].Data[1]	+= tdw;
		}
		//B相正向无功
		else if( Cmd == PosEQB2 )	
		{
			pData->RemainDBase[2].Data[2]	+= tdw;
		}
		//B相反向无功
		else if( Cmd == NegEQB2 )	
		{
			pData->RemainDBase[2].Data[3]	+= tdw;
		}
*/
		break;
#endif
/*
	case PosEPT2:
	case NegEPT2:
	case PosEQT2:
	case NegEQT2:	
*/
	case EPT:
	case EQT:
		tdw = ReadMeasureData( Cmd );
		if(!byFirstRead)
		{
			if( tdw > 30 )//对电能进行限制
			{
		//..	tdw = ReadMeasureData( BckReg );
				tdw = UReadATT7022( BckReg );
				if( tdw > 30 )
				{
					tdw = 0;
				}
			}
		}
		else
		{
			if( tdw > 210 )//对电能进行限制
			{
		//..	tdw = ReadMeasureData( BckReg );
				tdw = UReadATT7022( BckReg );
				if( tdw > 210 )
				{
					tdw = 0;
				}
			}
		}
//..		Trace("%x=%d",Cmd,tdw);
		if(Cmd==EPT)
		{
			if((d&BIT3)==BIT3)			//合相反向有功
			{
				pData->RemainDBase[0].Data[1]	+= tdw;
			}
			else						//..合相正向有功
			{
				pData->RemainDBase[0].Data[0]	+= tdw;
			}
		}
		else if(Cmd==EQT)
		{
			if((d&BIT7)==BIT7)			//合相反向无功
			{
				//.pData->RemainDBase[0].Data[3]	+= tdw;
				ll =GetQuadrantNow();
				if(ll==3)
					pData->RemainDBase[0].Data[6]	+= tdw;
				else if(ll==4)
					pData->RemainDBase[0].Data[7]	+= tdw;
			}
			else						//..合相正向无功
			{
				//.pData->RemainDBase[0].Data[2]	+= tdw;
				ll= GetQuadrantNow();
				if(ll==1)
					pData->RemainDBase[0].Data[4]	+= tdw;
				else if(ll==2)
					pData->RemainDBase[0].Data[5]	+= tdw;			
			}
		}
/*
		if( Cmd == PosEPT2 )		//合相正向有功
		{
			pData->RemainDBase[0].Data[0]	+= tdw;
		}
		else if( Cmd == NegEPT2 )	//..合相反向有功
		{
			pData->RemainDBase[0].Data[1]	+= tdw;
		}
		else if( Cmd == PosEQT2 )	//..合相正向无功
		{
			pData->RemainDBase[0].Data[2]	+= tdw;
			ll= GetQuadrantNow();
			if(ll==1)
			pData->RemainDBase[0].Data[4]	+= tdw;
			else if(ll==2)
			pData->RemainDBase[0].Data[5]	+= tdw;

		}
		else if( Cmd == NegEQT2 )		//..合相反向无功
		{
			pData->RemainDBase[0].Data[3]	+= tdw;
			ll =GetQuadrantNow();
			if(ll==3)
				pData->RemainDBase[0].Data[6]	+= tdw;
			else if(ll==4)
				pData->RemainDBase[0].Data[7]	+= tdw;

		}
*/
		break;

		
	case URMSA://读电压值
	case URMSB:
	case URMSC:
	case IRMSA://读电流值
	case IRMSB:
	case IRMSC:
	case RMSADC7:
	case IRMST:					//暂时未处理
#if( MTP_JC	== MJC_33 )
		if((Cmd == URMSB) || (Cmd == IRMSB) )	
			tdw =0;
		else
		tdw = ReadMeasureData( Cmd );
#else
		tdw = ReadMeasureData( Cmd );
#endif
		tdw = tdw*1000/POW13;

		if(Cmd == RMSADC7)
		{
		#if(MTP_JC== MJC_34_220||MTP_JC== MJC_34_57)
			tdw = ReadILData();
		#endif
			WriteRemote(23,0, (long)tdw);
		}
		else
		{
			if((Cmd == URMSA) || (Cmd == URMSB) || (Cmd == URMSC) )
			{					
				WriteRemote((WORD)(Cmd-URMSA),0, (long)tdw);
			}
			else if((Cmd == IRMSA) || (Cmd == IRMSB) || (Cmd == IRMSC) )
			{
				tdw=(float)tdw/N_RATE;
				WriteRemote((WORD)((Cmd-IRMSA)+3),0, (long)tdw);
			}	
		}
		break;
	case PFA://读功率因数值
	case PFB:
	case PFC:
	case PFT:
#if( MTP_JC	== MJC_33 )
		if(Cmd == PFB) 	
			tdw =0;
		else
		tdw = ReadMeasureData( Cmd );
#else
		tdw = ReadMeasureData( Cmd );
#endif
		if( tdw > POW23 )
		{
			tdw = POW24 - tdw;
		}
		tdw = tdw * 125 / POW20;
		if( Cmd == PFT )
		{
			WriteRemote(14,0, (long)tdw);
		}
		else
		{
			WriteRemote((WORD)(15+(Cmd - PFA)),0, (long)tdw);
		}
		break;
	case FREQ:
		tdw = ReadMeasureData( Cmd );
		tdw = tdw * 100 / POW13;//保留2位小数
		Var.wFreq	= (WORD)tdw;
		WriteRemote(18,0, (long)tdw);
		break;
	case PGA:	//电压和电流之间的相位角
	case PGB:
	case PGC:
//	case PGT:
#if( MTP_JC	== MJC_33 )
		if(Cmd == PGB) 	
			tdw =0;
		else
		tdw = ReadMeasureData( Cmd );
#else
		tdw = ReadMeasureData( Cmd );
#endif
		tdw = tdw&0x1FFFFF;
		if( tdw > POW20 )
		{
			tdw = POW24 - tdw;
			DataPg = 1;
		}
		else
			DataPg = 0;
		//规约中要XXX.x°，此处乘以10
		Pg = ((float)tdw/POW20)*180;//../PI;
		tdw = (DWORD)(Pg*10);
		if(tdw>1800)
		{
			tdw = tdw%1800;
		}
		//.. 7022E  UA--0 UB--240 UC--120
#if(MTP_JC==MJC_33)
		if(Cmd==PGB)
			tdw = 0;
#endif
		if(DataPg ==1)		//..负值
		{
			if(RamDBase.RemoteData.PhaseU[Cmd-PGA][0]>=tdw)
				RamDBase.RemoteData.PhaseI[Cmd-PGA][0] = (RamDBase.RemoteData.PhaseU[Cmd-PGA][0]-tdw)%3600;
			else
				RamDBase.RemoteData.PhaseI[Cmd-PGA][0] = (3600+RamDBase.RemoteData.PhaseU[Cmd-PGA][0]-tdw)%3600;
		}
		else
		{
			RamDBase.RemoteData.PhaseI[Cmd-PGA][0] = (RamDBase.RemoteData.PhaseU[Cmd-PGA][0]+tdw)%3600;
		}
		break;	
	case YUAUB:	
	case YUAUC:
	case YUBUC:	
		tdw = ReadMeasureData( Cmd );	
		Yg = ((float)tdw/POW20)*180;//../PI;
		tdw = (DWORD)(Yg*10);
		WriteRemote((Cmd - YUAUB)+28,0, (long)tdw);
		break;	
	case SFlag://状态位标志,7022E增加了一些功能，有些暂时未加上
		byTmp	= 0;
		tdw = ReadMeasureData( Cmd );
		//电压逆相序
		if(tdw & 0x00000008)
			byTmp	|= BIT0;
		//电流逆相序
		if(tdw & 0x00000010)
			byTmp	|= BIT1;
		WriteRemote(31,0, (long)byTmp);
		break;
	case TempD:
/*
		tdw = ReadMeasureData(Cmd);
		byTPSD = (BYTE)(tdw&0xFF);
		if(byTPSD>POW07)
		{
			byTPSD=POW08-byTPSD;
		}
		//..温度测试
//..		TP =	(DWORD)((TC - 0.726*byTPSD)*1000);
*/
		break;
	default:
		break;

	}
	TaskStep++;
}

static void para7022Set(T7022Para *pPara)
{//设置7022参数
BYTE i,j;
//.TAreaPara AreaPara;	
		//。Trace("para7022Set");
	//设置模式配置寄存器
		WriteATT7022B( ModeCfg, pPara->CtrlPara.wModeCfg);
//..		Trace("wModeCfg=%x",pPara->CtrlPara.wModeCfg);
	//设置EMU单元配置寄存器
		WriteATT7022B( EMUCfg, pPara->CtrlPara.wEMUCfg);
//..		Trace("wEMUCfg=%x",pPara->CtrlPara.wEMUCfg);
	//配置模拟模块时能寄存器
		WriteATT7022B( ModuleCFG, pPara->CtrlPara.wModuleCfg);
//..		Trace("wModuleCfg=%x",pPara->CtrlPara.wModuleCfg);
	//配置ADC增益寄存器
		WriteATT7022B( PGACtrl, pPara->CtrlPara.wPGACtrl);
//..		Trace("wPGACtrl=%x",pPara->CtrlPara.wPGACtrl);
	//配置高频脉冲输出参数校表寄存器
		WriteATT7022B( HFConst, pPara->CtrlPara.wHFConst);
//..		Trace("wHFConst=%x",pPara->CtrlPara.wHFConst);
	//配置启动电流到校表寄存器
		WriteATT7022B( IStartup, pPara->CtrlPara.wIStartup);
//..		Trace("wIStartup=%x",pPara->CtrlPara.wIStartup);
	//配置启动功率寄存器
#if(MTP_JC	== MJC_33)
			pPara->CtrlPara.wPstart = 0x0010;
#endif
		WriteATT7022B( Pstart, pPara->CtrlPara.wPstart);
//..		Trace("wPstart=%x",pPara->CtrlPara.wPstart);
	//写断相阀值电压到校表寄存器 
		WriteATT7022B( FailVoltage, pPara->CtrlPara.wFailVoltage);
//..		Trace("wFailVoltage=%x",pPara->CtrlPara.wFailVoltage);
//..写io引脚配置
	WriteATT7022B( PinCtrl, pPara->CtrlPara.wPinCtrl);
//..脉冲加速
	WriteATT7022B( HFDouble, pPara->CtrlPara.wHFDouble); 
	//写相位补偿区设置到校表寄存器
	WriteATT7022B( Iregion, pPara->AreaPara.AreaSet);
//..		Trace("AreaSet=%x",pPara->AreaPara.AreaSet);
	//写功率增益值到相应的校表寄存器：有功增益校正寄存器、无功功率增益校正寄存器和视在功率增益校正寄存器。
	for(i=PGainA,j=0;i<=PGainC;i++,j++)
	{
//..		Trace("PGain[%d]=%x",j,pPara->AdjustPara.PGain[j]);
		WriteATT7022B( i, pPara->AdjustPara.PGain[j]);
	}
	for(i=QGainA,j=0;i<=QGainC;i++,j++)
	{
//..		Trace("QGain[%d]=%x",j,pPara->AdjustPara.QGain[j]);
		WriteATT7022B( i, pPara->AdjustPara.QGain[j]);
	}
	for(i=SGainA,j=0;i<=SGainC;i++,j++)
	{
//..		Trace("SGain[%d]=%x",j,pPara->AdjustPara.SGain[j]);
		WriteATT7022B( i, pPara->AdjustPara.SGain[j]);
	}

	//写相位校正值到相位补偿校表寄存器
		//相区域0相位校正
	for(i=PhSregApq0,j=0;i<=PhSregCpq0;i++,j++)
	{
//..		Trace("PhsReg0[%d]=%x",j,pPara->AdjustPara.PhsReg[j][0]);
		WriteATT7022B( i, pPara->AdjustPara.PhsReg[j][0]);
	}
		//相区域1相位校正
	for(i=PhSregApq1,j=0;i<=PhSregCpq1;i++,j++)
	{
//..		Trace("PhsReg1[%d]=%x",j,pPara->AdjustPara.PhsReg[j][1]);
		WriteATT7022B( i, pPara->AdjustPara.PhsReg[j][1]);
	}
	//写功率offset值到相应相的功率offset校表寄存器，完成小信号精度校正。
	for(i=PoffsetA,j=0;i<=PoffsetC;i++,j++)
	{
//..			Trace("Poffset[%d]=%x",j,pPara->AdjustPara.Poffset[j]);
			WriteATT7022B( i, pPara->AdjustPara.Poffset[j]);
	}
	//写校正值到电压增益校表寄存器
	for(i=UGainA,j=0; i<=UGainC; i++,j++)
	{
//..		Trace("UGain[%d]=%x",j,pPara->AdjustPara.UGain[j]);
		WriteATT7022B( i, pPara->AdjustPara.UGain[j]);
	}	

	//写校正值到电流增益校表寄存器
	for(i=IGainA,j=0; i<=IGainC; i++,j++)
	{
//..		Trace("IGain[%d]=%x",j,pPara->AdjustPara.IGain[j]);
		WriteATT7022B( i, pPara->AdjustPara.IGain[j]);
	}

	WriteATT7022B( QPhscal, pPara->AdjustPara.Q_Phscal);
	//写第七路ADC输入信号增益
	WriteATT7022B( GainADC7, pPara->AdjustPara.wGainADC7);
//..	Trace("wGainADC7=%x",pPara->AdjustPara.wGainADC7);
	//基波增益校正
	WriteATT7022B( LineGain, pPara->AdjustPara.wLineGain);
//..	Trace("wLineGain=%x",pPara->AdjustPara.wLineGain);

	WriteATT7022B( AllGain, pPara->AdjustPara.wAllGain);

}

void InitSample(void)
{
DWORD dwTmp,dwTmp2,dwOldCount;

	// 确保7022不在复位状态
#if(MJC_TYPE==MJC_TYPE_ATT7022)
	gpioSet(AT7022_RESET,ON);	//低电平复位，高电平为正常工作状态
#elif(MJC_TYPE==MJC_TYPE_RN8302)
	gpioSet(RN8302_RESET,ON);	//低电平复位，高电平为正常工作状态
#endif
	// 全局变量初始化 
	VolFlag		= 0;
	TaskStep	= 0xff;
	IsAdjust5460 = 0x00;
	AdjustCount = 0x5a;
	memset(&RamDBase, 0, sizeof(TRamDBase));
	// 7022复位计数器
	Att7022ResetCount = 0;
	//检验当前内存参数是否正常
	if(Check7022Para(&Para7022) != 0x7)
	{
		LoadParameter();
	}
	//设置7022参数、初始化硬件芯片
	para7022Set(&Para7022);
	//获取校表数据的校验 资料上说 1/3秒以后才能计算出校验
	MySleep(1000);
	dwOldCount	= gdwRunCount;
	for(;;)
	{
		dwTmp	= ReadMeasureData( ChkSum1 );
		dwTmp2	= ReadMeasureData( ChkSum1 );
		if( dwTmp2 == dwTmp )
			break;
		if((DWORD)(gdwRunCount-dwOldCount) > 60000)
			break;
	}
	CheckSum7022	= dwTmp;
#if(SEL_DEAL_HARMONY)
	//初始化谐波计算
//.	InitHarmonyTask();
#endif
}

static void AdjustInit( BYTE Type )
{
BYTE i,j;
TAdjustPara *pPara;
	//参数0和1通过参数来下，不通过命令来初始化
	
	//add by zhangfazhong 
	//参数0和1在校准电表操作后需要重新通过参数下
	if( Type&0x01 )
	{
		UseDefaultPara(1,&Para7022);
		Para7022.CtrlPara.Sum	=  MakeParaCheckSum((BYTE*)&Para7022.CtrlPara,(WORD)(sizeof(TCtrlPara)-2));
	}
	pPara	= &Para7022.AdjustPara;
	pPara->wLineGain = 0x2C52;
	pPara->wGainADC7	= 0x0000;
	pPara->wAllGain = 0;
	//清掉电压电流增益系数
	if( Type&0x01 )
	{
		for(i=0; i<3; i++)
		{
			pPara->UGain[i] = 0x0000;
			pPara->IGain[i] = 0x0000;
		}
	}
	//清掉功率增益系数
	if( Type&0x02 )
	{
			for(j=0; j<3; j++)
			{
				pPara->PGain[j] = 0x0000;
				pPara->QGain[j] = 0x0000;
				pPara->SGain[j] = 0x0000;
				pPara->Poffset[j] = 0x0000;
				pPara->Q_Phscal	= 0;

			}
	}
	
	//清掉相角系数(大)
	if( Type&0x04 )
	{
		for(i=0; i<3; i++)
		{
				pPara->PhsReg[i][0] = 0x0000;
		}
	}
	
	//清掉相角系数(小)
	if( Type&0x08 )
	{
		for(i=0; i<3; i++)
		{
				pPara->PhsReg[i][1] = 0x0000;
		}
	}
	pPara->Sum	=  MakeParaCheckSum((BYTE*)pPara,(WORD)(sizeof(TAdjustPara)-2));
	eepromWrite(EEPROM_JC7022,(BYTE*)&Para7022,sizeof(T7022Para));
//..	Write7022ParaFile(&Para7022);
}
void CalibrateUI(BYTE Type)
{
WORD i;
DWORD Data;
TAdjustPara AdjustPara;
float tf;

	memcpy(&AdjustPara,&Para7022.AdjustPara,sizeof(TAdjustPara));
	for(i=0; i<3; i++)
	{
#if( MTP_JC == MJC_33 )
		if( i == 1 )
		{
			continue;
		}
#endif
		tf = (float)(stdU[i] * ADJUST_TIMES) / AdjustU[i] - 1;
		if( tf < 0 )
		{
			Data = POW16 - (DWORD)(fabs(tf)*(POW15));
		}
		else
		{
			Data = tf*(POW15);
		}		
		// 写入电压系数
		AdjustPara.UGain[i]	= Data;
//..		Trace("电压系数=%d",Data);
		tf = (float)stdI[i] * ADJUST_TIMES / AdjustI[i] - 1;
		if( tf < 0 )
		{
			Data = POW16 - (DWORD)(fabs(tf)*(POW15));
		}
		else
		{
			Data = tf*(POW15);
		}
		// 写入电流系数
		AdjustPara.IGain[i]	= Data;
		if( i == 2 )
		{
			// 零序电流只写一次
			tf = (float)stdI[i] * ADJUST_TIMES / AdjustZeroI - 1;
			if( tf < 0 )
			{
				Data = POW16 - (DWORD)(fabs(tf)*(POW15));
			}
			else
			{
				Data = tf*(POW15);
			}
			AdjustPara.wGainADC7	= Data;	
		}
	}
	AdjustPara.Sum	=  MakeParaCheckSum((BYTE*)&AdjustPara,(WORD)(sizeof(TAdjustPara)-2));
	memcpy(&Para7022.AdjustPara,&AdjustPara,sizeof(TAdjustPara));
	eepromWrite(EEPROM_JC7022,(BYTE*)&Para7022,sizeof(T7022Para));
}


//Type 	0	校准电压电流
//	1	功率校准
//	2	角差校准
static void CalibratePhaseAndPower( BYTE Type )
{
BYTE i;
DWORD tdw;
TAdjustPara AdjustPara;
float gf,Sreal,Stest,Pfreal,Pf;
float fp,fq,f1,f2;
	
	memcpy(&AdjustPara,&Para7022.AdjustPara,sizeof(TAdjustPara));
	for(i=0; i<3; i++)
	{
#if( MTP_JC == MJC_33 )
		if( i == 1 )
		{
			continue;
		}
#endif
		fp		= (float)(AdjustP[i] / ADJUST_TIMES);
		fq		= (float)(AdjustQ[i] / ADJUST_TIMES);
		f1		= (float)stdP[i];
		f2		= (float)stdQ[i];
		Sreal	= sqrt(f1*f1+f2*f2);
		Stest	= sqrt(fp*fp+fq*fq);
		if(Stest == 0)
			return;
		if( Type == 1 )
		{
			gf = stdP[i] / fp-1;	
		}
		else
		{
			if(f2==0)
				return;
			Pfreal	= (float)(stdP[i])/Sreal;
			Pf		= (float)fp/Stest;
#if( MTP_JC == MJC_33 )
			gf		= ((Pfreal-Pf)/Pfreal+0.00065)*f1/f2;   //..zsm 2014.5.4
#else
			gf		= ((Pfreal-Pf)/Pfreal)*f1/f2;
#endif
		}	
		if(gf >= 0)
		{
			tdw	= (DWORD)(gf*POW15);
		}
		else
		{
			tdw	= POW16-(DWORD)(fabs(gf)*POW15);
		}
		if( Type == 1 )
		{
			if( stdI[0] < ANGLE_CUR_L )
			{
				return;//功率校准不分段
			}
		//.	AdjustPara.PGain[0][i]	= tdw;
		//.	AdjustPara.PGain[1][i]	= tdw;
			AdjustPara.PGain[i]	= tdw;//..-80;
			AdjustPara.QGain[i]	= tdw;//..-80;
			AdjustPara.SGain[i]	= tdw;//..-80;
			AdjustPara.Poffset[i] = 0;
		}
		else
		{
			if( stdI[0] > ANGLE_CUR_L )
			{
				AdjustPara.PhsReg[i][0]	= tdw;
				AdjustPara.PhsReg[i][1]	= tdw;
			}
			else
			{
				continue;
//..				AdjustPara.PhsReg[i][1]	= tdw;
			}
		}
	}
	AdjustPara.Sum	=  MakeParaCheckSum((BYTE*)&AdjustPara,(WORD)(sizeof(TAdjustPara)-2));
	memcpy(&Para7022.AdjustPara,&AdjustPara,sizeof(TAdjustPara));
	eepromWrite(EEPROM_JC7022,(BYTE*)&Para7022,sizeof(T7022Para));
}
#endif

//Type 	0	校准电压电流
//	1	功率校准
//	2	角差校准
static void CommAdjust( BYTE Type )
{
BYTE i;
//..	Trace("CommAdjust=%d",Type);
	if( (AdjustCount >= 0x80) && (AdjustCount <= (0x80+ADJUST_TIMES)) )
	{
		AdjustCount++;
		if( AdjustCount > (ADJUST_TIMES+0x80) )
		{
			if( (Type != 2)&&(RamDBase.RemoteData.Cos[0][0] > 750 ) )
			{// 只有在功率因素为1.0的时候才能校准电压电流功率增益否则认为校相角
				CalibrateUI(Type);
				// 校准功率增益
#if(MJC_TYPE==MJC_TYPE_ATT7702)
				CalibratePhaseAndPower( 1 );  //..8302芯片不需要校正功率，校正电压电流通道增益后，功率自动校正完成。
#endif
			}
			else
			{
				CalibratePhaseAndPower( Type );
			}			
		}
		else
		{
			for(i=0; i<3; i++)
			{
				if( Type != 2 )
				{// 校准电压电流功率增益					
					AdjustU[i] += RamDBase.RemoteData.U[i][0];
					AdjustI[i] += RamDBase.RemoteData.I[i][0];
					AdjustP[i] += (DWORD)(RamDBase.RemoteData.PP[i+1][0]);
//..					AdjustP[i] += (DWORD)(RamDBase.RemoteData.P[i+1][0]);
					if( i == 2 )
					{// 零序电流只累加一次
						AdjustZeroI += RamDBase.RemoteData.ZSequence[0];
					}
				}
				else
				{
					// 校准相角只累加功率
					AdjustP[i] += (DWORD)(RamDBase.RemoteData.PP[i+1][0]);
					AdjustQ[i] += (DWORD)(RamDBase.RemoteData.QQ[i+1][0]);
//..					AdjustP[i] += (DWORD)(RamDBase.RemoteData.P[i+1][0]);

				}
			}
		}
	}
	
	if( !((AdjustCount >= 0x80) && (AdjustCount <= (0x80+ADJUST_TIMES))) )
	{
		AdjustCount = 0x5a;
		if( Type == 0 )
		{
			RamDBase.FlagByte.ExtSysStatus2 &= ~(0x1010);
		}
		else if( Type == 3 )
		{
			RamDBase.FlagByte.ExtSysStatus2 &= ~(0x2020);
		}	
		else
		{
			RamDBase.FlagByte.ExtSysStatus2 &= ~(0x8080);
		}
	}
}

void StartAdjust( void )
{
	if(AdjustCount == 0x5a)
	{
		AdjustCount = 0x80;
		// 清除累加寄存器
		memset( (void*)&AdjustU[0], 0, (3*sizeof(DWORD)) );
		memset( (void*)&AdjustI[0], 0, (3*sizeof(DWORD)) );
		memset( (void*)&AdjustP[0], 0, (3*sizeof(DWORD)) );
		memset( (void*)&AdjustQ[0], 0, (3*sizeof(DWORD)) );
		AdjustZeroI = 0;
	}
}

void AdjustCs5460(void)
{//整定的主函数
	AdjustMeterDaemon();
//..	Trace("ExtSysStatus2=%d",RamDBase.FlagByte.ExtSysStatus2);
	if( RamDBase.FlagByte.ExtSysStatus2 & 0xffff )
	{//有整定请求
		if( IsAdjust5460 != 0x55 )
		{
			RamDBase.FlagByte.ExtSysStatus2 = 0;
			return;
		}
		//有整定操作
		RamDBase.FlagByte.ExtSysStatus3 |= 0x0001;
		//只有电压微调和相角校准在此显示adjust 其他在adjust5460中显示
		//直流电压偏移整定
		if( RamDBase.FlagByte.ExtSysStatus2 & 0x0001 )
		{
			RamDBase.FlagByte.ExtSysStatus2 &= ~(0x0101);
			//初始化参数到默认值
			AdjustInit( 0xff );//清掉电压电流系数
		}		
		if( RamDBase.FlagByte.ExtSysStatus2 & 0x0010 )
		{//电压增益整定
			StartAdjust();
			CommAdjust( 0 );
		}		
		if( RamDBase.FlagByte.ExtSysStatus2 & 0x0040 )
		{//电压增益微调    CT整定15.07.22
#if(MJC_TYPE==MJC_TYPE_RN8302)
			gbyCTAjustOK = 1;
#endif
			Trace("start CT Adjust");
			RamDBase.FlagByte.ExtSysStatus2 &= ~(0x4040);
		}		
		//相角整定
		if( RamDBase.FlagByte.ExtSysStatus2 & 0x0080 )
		{
			StartAdjust();
			if( RamDBase.RemoteData.Cos[0][0] > 750 )
			{
				CommAdjust( 1 );//功率校准
			}
			else
			{
				CommAdjust( 2 );//角差校准
			}
		}
	}
	if( RamDBase.FlagByte.ExtSysStatus3 & 0x0001 )
	{//整定完成
		if( (RamDBase.FlagByte.ExtSysStatus2&0xff00) == 0 )
		{
			gCalibrate	= 0;
#if(MJC_TYPE==MJC_TYPE_RN8302)
			RN8302Reset();
			InitSample();
#elif(MJC_TYPE==MJC_TYPE_ATT7022)
			ad7022Reset();
			InitSample();
#endif
			Trace("整定结束!!!");	
		}
	}
}
 
void AdjustMeterDaemon(void)
{
	switch(gCalibrate)
	{
	default	:
		return;
	case	0x21:	//清参数
	case	0x11:	//大电流增益整定
	case	0x12:	//大电流角度整定	
	case	0x22:	//小电流角度整定
		if( IsAdjust5460 != 0x55 )
		{
			// 启动校准 
			IsAdjust5460 = 0x55;
			if(gCalibrate == 0x21)
			{//清参数
				RamDBase.FlagByte.ExtSysStatus2 = 0x0101;
			}
			else if(gCalibrate == 0x11)	
			{//大电流增益整定
				RamDBase.FlagByte.ExtSysStatus2 = 0x1010;
			}
//..			else if((gCalibrate == 0x12)||(gCalibrate == 0x22))	
			else if(gCalibrate == 0x12)
			{//大电流角度整定、小电流角度整定
				RamDBase.FlagByte.ExtSysStatus2 = 0x8080;
			}else if(gCalibrate == 0x22)
			{//..用于CT整定  
				RamDBase.FlagByte.ExtSysStatus2 = 0x4040;
			}
			gCalibrate	|= 0x80;	//整定中
		}
		return;
	}
}
#if(MJC_TYPE==MJC_TYPE_RN8302)
void RN8302Reset(void)
{//7022硬复位
	gpioSet(RN8302_RESET,OFF);
	MySleep(50);
	gpioSet(RN8302_RESET,ON);
	MySleep(10);
}

static void RN8302Daemon(void)
{//7022状态检查 1分钟进入一次
DWORD dwCheckSum,dwCheckSum2;

	dwCheckSum = UReadRN8302( CheckSum1);
	dwCheckSum2	= UReadRN8302( CheckSum1);
	if( (dwCheckSum != CheckSum8302) && (dwCheckSum2 != CheckSum8302) )
	{
/*
#if(MUSER!=MAR_GUANG_XI)
		//..7022E模式选择，1-三相四线 0-三相三线
#if(  MTP_JC== MJC_33  )
		gpioSet(ATT7022_SEL,0);
#else
		gpioSet(ATT7022_SEL,1);
#endif
#endif
*/
//..		para8302Read();
		RN8302Reset();
		InitSample();
		Trace("RN8302内参数有变化");
//..		para8302Read();
	}
}
#elif(MJC_TYPE==MJC_TYPE_ATT7022)
void ad7022Reset(void)
{//7022硬复位
	gpioSet(AT7022_RESET,OFF);
	MySleep(50);
	gpioSet(AT7022_RESET,ON);
	MySleep(10);
}

static void AT7022Daemon(void)
{//7022状态检查 1分钟进入一次
DWORD dwCheckSum,dwCheckSum2;

	dwCheckSum = ReadMeasureData( ChkSum1 );
	dwCheckSum2= ReadMeasureData( ChkSum1 );
	if( (dwCheckSum != CheckSum7022) && (dwCheckSum2 != CheckSum7022) )
	{
		ad7022Reset();
		InitSample();
	}
}
#endif //..#if(MJC_TYPE==MJC_TYPE_RN8302)
///////////////////////////////////////////////////////////////
//	函 数 名 : TK_Sample
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年12月24日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_Sample(void)
{
	BYTE byNo;
#if(!MOS_MSVC)	
#if(MJC_TYPE==MJC_TYPE_RN8302)
	if(RN8302_fd < 0)
#else
	if(att7022b_fd < 0)
#endif
	{
		OS_Quit();
		return;
	}
#endif 
	byFirstRead	= TRUE;
	if(IsACSupply())
	{
		bIsResetStatus	= FALSE;
#if(MJC_TYPE != MJC_NULL)
		InitSample();
#endif
		// 初始化谐波分析
#if( SEL_DEAL_HARMONY == YES )
		InitHarmonic();
#endif
	}
	else
	{
		bIsResetStatus	= TRUE;
#if(MJC_TYPE==MJC_TYPE_RN8302)	
		gpioSet(RN8302_RESET,OFF);
#elif(MJC_TYPE==MJC_TYPE_ATT7022)
		gpioSet(AT7022_RESET,OFF);
#endif
		for(byNo=0;byNo<3;byNo++)
		{
			UAverageFlag[byNo] = 3;
			IAverageFlag[byNo] = 3;
		}
	}
#if(MJC_TYPE==MJC_TYPE_RN8302)
	RamDBase.RemoteData.dwCTCheckCount = 0;
	RamDBase.RemoteData.CTAdjustOffset = 0;
#endif
	OS_SetTimer(MTID_USER,20);
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
    OS_Run();
}

void OnTimeOut(DWORD dwTimeID)
{
static DWORD dwTimeCount=0,dwOldFreshTime=0,dwSaveMins=0;
static BYTE byACDelay=0,byDCDelay=0;
BYTE byNo;	
	if(bIsResetStatus)
	{
		if(IsACSupply())
		{
			byDCDelay	= 0;
			if(byACDelay++ < 10)
				return;	
#if(MJC_TYPE==MJC_TYPE_RN8302)		
			gpioSet(RN8302_RESET,ON);
			MySleep(20);
			RN8302Reset();
#elif(MJC_TYPE==MJC_TYPE_ATT7022)
			gpioSet(AT7022_RESET,ON);
			MySleep(20);
			ad7022Reset();
#endif
	#if(MJC_TYPE != MJC_NULL)
			InitSample();
	#endif
	#if( SEL_DEAL_HARMONY == YES )
			InitHarmonic();
	#endif
			bIsResetStatus	= FALSE;
		}
		else
		{
			for(byNo=0;byNo<3;byNo++)
			{
				UAverageFlag[byNo] = 3;
				IAverageFlag[byNo] = 3;
			}
			byACDelay	= 0;
			if(byDCDelay++ > 10)
			{
				byDCDelay	= 0;
//----------------------------------------------				InvalidJCData();
			}			
			return;
		}
	}
	else if(!IsACSupply()) 
	{
		byACDelay		= 0;
		for(byNo=0;byNo<3;byNo++)
		{
			UAverageFlag[byNo] = 3;
			IAverageFlag[byNo] = 3;
		}
		if(byDCDelay++ > 10)
		{
#if(MJC_TYPE==MJC_TYPE_RN8302)
			gpioSet(RN8302_RESET,OFF);
#elif(MJC_TYPE==MJC_TYPE_ATT7022)
			gpioSet(AT7022_RESET,OFF);
#endif
			bIsResetStatus	= TRUE;
			return;
		}		
	}
	else
		byDCDelay	= 0;
	SampleMsTask();
#if( SEL_DEAL_HARMONY == YES )
	HarmonicTask();
#endif
#if(!MOS_MSVC)	
	if((dwTimeCount%60000) == 0)
	{
#if(MJC_TYPE==MJC_TYPE_RN8302)	
		RN8302Daemon();
#else
		AT7022Daemon();
#endif
	}
#endif
	if((TaskStep == 0xFF) || ((gdwRunCount-dwOldFreshTime) >= 1000))
	{
		if (TaskStep == 0xFF)
			TaskStep		= 0;
		dwOldFreshTime	= gdwRunCount;
#if(MDB_METER)
		meterDaemon();
		if(dwSaveMins != Var.dwRunTime)
		{
			dwSaveMins = Var.dwRunTime;
			CheckTimeTable();
		}
#endif
	}
	dwTimeCount	+= 20;
}
#endif
#endif
