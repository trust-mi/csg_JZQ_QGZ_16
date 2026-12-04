#ifndef _GB_2008_AFN_06_H_
#define _GB_2008_AFN_06_H_
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif
//////////////////////////////////////////////////////////////////////////
//F1：身份认证请求
typedef struct GB28_DATA_AFN06_F1
{
	BYTE byReqKey[16];	//密文

}PACK GB28_DATA_AFN06_F1;
//////////////////////////////////////////////////////////////////////////
//F2: 身份认证响应
typedef struct GB28_DATA_AFN06_F2
{
	BYTE byRespKey[16];	//密文
}PACK GB28_DATA_AFN06_F2;

//F5:读取终端随机数
typedef struct GB28_DATA_AFN06_F5_UP
{
//.	BYTE bySRandNum[8];	//终端随机数
//.	BYTE byRegKey[8];	//模块序列号
	BYTE bySRandNum[16];	//终端随机数
}PACK GB28_DATA_AFN06_F5_UP;
//F6：公钥验证
typedef struct GB28_DATA_AFN06_F6_DWN
{
	BYTE byPKeyType;	//公钥类型 1-主控公钥类型；2-主站公钥类型
	BYTE byMRandNum[8];	//主站随机数
	BYTE byDataSign[128];	//数据签名
}PACK GB28_DATA_AFN06_F6_DWN;
//F7：密钥更新请求
typedef struct GB28_DATA_AFN06_F7_DWN
{
	BYTE byType;	//请求类型 1-主控公钥更新；2-主站公钥本地更新
					//3-主站公钥远程更新；4-终端非对称密钥对1注册
					//5-终端非对称密钥对2注册；6-终端非对称密钥对1更新
					//7-终端非对称密钥对2更新；8-终端对称密钥更新
}PACK GB28_DATA_AFN06_F7_DWN;
//F7：密钥更新请求
typedef struct GB28_DATA_AFN06_F7_UP
{
	BYTE byType;	//请求类型,见 F7_DWN
	BYTE bySRandNum[8];	//终端随机数
	BYTE byRegKey[8];	//模块序列号
}PACK GB28_DATA_AFN06_F7_UP;
//F8：密钥更新
typedef struct GB28_DATA_AFN06_F8_DWN
{
	BYTE byType;	//请求类型,见 F7_DWN
	 WORD wLen;	//写入长度
	BYTE _byTypeDataAddr;//根据类型，不同结构
}PACK GB28_DATA_AFN06_F8_DWN;
//主控公钥更新 / 主站公钥本地更新
typedef struct GB28_DATA_AFN06_F8_DWN_1_2
{
	BYTE byPKey[144];	//主控公钥、主站公钥
	BYTE bySRandNum[8];	//终端随机数
	BYTE byDataSign[128];	//数据签名
}PACK GB28_DATA_AFN06_F8_DWN_1_2;
//主站公钥远程更新
typedef struct GB28_DATA_AFN06_F8_DWN_3
{
	BYTE byCKey[128];	//会话密钥
	GB28_DATA_AFN06_F8_DWN_1_2 dwn12;
}PACK GB28_DATA_AFN06_F8_DWN_3;
//终端对称密钥更新
//typedef struct GB28_DATA_AFN06_F8_DWN_8
//{
//	BYTE byCKey[128];		//会话密钥
//	BYTE bySymKey[32*N];	//终端对称密钥
//	BYTE bySRandNum[8];		//终端随机数
//	BYTE byDataSign[128];	//数据签名
//}GB28_DATA_AFN06_F8_DWN_8;
//F9：终端非对称密钥注册
typedef struct GB28_DATA_AFN06_F9_DWN
{
	BYTE byType;			//请求类型,3-终端非对称密钥对1注册；4-终端非对称密钥对2注册
	BYTE byMRandNum[8];		//主站随机数
	BYTE bySRandNum[8];		//终端随机数
	BYTE byDataSign[128];	//数据签名
}PACK GB28_DATA_AFN06_F9_DWN;
typedef struct GB28_DATA_AFN06_F9_UP
{
	BYTE byType;		//请求类型,3-终端非对称密钥对1注册；4-终端非对称密钥对2注册
	BYTE bySPKey[256];	//终端公钥1/2+主站随机数
}PACK GB28_DATA_AFN06_F9_UP;
//F10：终端非对称密钥更新
typedef struct GB28_DATA_AFN06_F10_DWN
{
	BYTE byType;			//请求类型,5-终端非对称密钥对1更新；6-终端非对称密钥对2更新;7-现场主站公钥更新
	BYTE byCKey[128];		//会话密钥
	BYTE byMRandNum[8];		//主站随机数
	BYTE bySRandNum[8];		//终端随机数
	BYTE byDataSign[128];	//数据签名
}PACK GB28_DATA_AFN06_F10_DWN;
typedef struct GB28_DATA_AFN06_F10_UP
{
	BYTE byType;			//请求类型,5-终端非对称密钥对1更新；6-终端非对称密钥对2更新;7-现场主站公钥更新
	BYTE bySPKey[144+8];		//终端公钥主站随机数
//	BYTE byMRandNum[8];		//
	BYTE byDataSign[128];	//数据签名
}PACK GB28_DATA_AFN06_F10_UP;

//F11:获取卡片信息
// typedef struct GB28_DATA_AFN06_F11_DWN
// {
// 
// 
// }PACK GB28_DATA_AFN06_F11_DWN;
typedef struct GB28_DATA_AFN06_FN_ARRAY
{
    BYTE  byArray;        //字节
}PACK GB28_DATA_AFN06_FN_ARRAY;
typedef struct GB28_DATA_AFN06_F11_UP
{
	BYTE byProId[8];  //芯片id//8
	BYTE byProInfo[16];//证书序列号 厂商 版本 序列号21
 DWORD dwCnt;//4
	BYTE byCardStatus;//1
	BYTE byKeyStatus[8];//1
}PACK GB28_DATA_AFN06_F11_UP;

//F12:会话建立/恢复流程
typedef struct GB28_DATA_AFN06_F12_DWN
{
 WORD wLen;			//长度
	BYTE _byArryStartAddr; //版本 //会话 //主站证书 MAC //数据签名
}PACK GB28_DATA_AFN06_F12_DWN;
typedef struct GB28_DATA_AFN06_F12_UP
{
 WORD wLen;			//长度
	BYTE _byArryStartAddr; //版本 //会话 //主站证书 MAC //数据签名
}PACK GB28_DATA_AFN06_F12_UP;
//F13:会话协商
//typedef GB28_DATA_AFN06_F12_UP GB28_DATA_AFN06_F13_UP;

typedef struct GB28_DATA_AFN06_F13_DWN
{
	WORD wLen;			//长度
	BYTE _byArryStartAddr; //密文 //主站证书 //MAC //数据签名
}PACK GB28_DATA_AFN06_F13_DWN;

typedef struct GB28_DATA_AFN06_F13_UP
{
    BYTE byR3[16];			//r3
	BYTE byMac3[4];        //mac3
}PACK GB28_DATA_AFN06_F13_UP;
// typedef struct GB28_DATA_AFN06_F13_UP
// {
// 	WORD wLen;			//长度
// 	BYTE _byArryStartAddr; //密文 //主站证书 //MAC //数据签名
// }PACK GB28_DATA_AFN06_F13_UP;
//F14:密钥更新
typedef struct GB28_DATA_AFN06_F14_ARRAY2
{
    BYTE  dwArray[32];        //32字节
}PACK GB28_DATA_AFN06_F14_ARRAY2;
typedef struct GB28_DATA_AFN06_F14_DWN
{
	BYTE byKeyVer;		//密钥版本 记录F11招测
	BYTE byNum;	//byNum<<30
	BYTE _byArryStartAddr; 
}PACK GB28_DATA_AFN06_F14_DWN;
//F15:请求终端证书公钥
typedef struct GB28_DATA_AFN06_F15_UP
{
	BYTE byNo[16]; //序列号
	BYTE byArray[64];
}PACK GB28_DATA_AFN06_F15_UP;
//F16:CA证书更新
typedef struct GB28_DATA_AFN06_F16_DWN
{
 WORD wLen;			//长度
	BYTE _byArryStartAddr; //证书类型 内容
}PACK GB28_DATA_AFN06_F16_DWN;
//F17:内部认证
typedef struct GB28_DATA_AFN06_F17_DWN
{
	BYTE byArray[16]; //随机数
}PACK GB28_DATA_AFN06_F17_DWN;
typedef struct GB28_DATA_AFN06_F17_UP
{
	BYTE byArray[16]; //加密后随机数
	BYTE byArray2[16]; //ESam产生后随机数
}PACK GB28_DATA_AFN06_F17_UP;
//F18:外部认证
typedef GB28_DATA_AFN06_F17_DWN GB28_DATA_AFN06_F18_DWN;
typedef struct GB28_DATA_AFN06_F18_UP
{
	BYTE byArray[16]; //加密随机数
//.	BYTE byArray2[16]; //ESam产生后随机数
}PACK GB28_DATA_AFN06_F18_UP;
//F19:切换证书
typedef struct GB28_DATA_AFN06_F19_DWN
{
	BYTE byStatus; //证书状态
	BYTE byArray[20]; //加密随机数+MAC
}PACK GB28_DATA_AFN06_F19_DWN;
//F20:重置离线计数器
typedef struct GB28_DATA_AFN06_F20_DWN
{
	BYTE byArray[20]; //16个字节的离线计数器密文+4Mac
}PACK GB28_DATA_AFN06_F20_DWN;
//F21:转加密授权
typedef struct GB28_DATA_AFN06_F21_DWN
{
	BYTE byArray[32]; //内部认证电表密钥
}PACK GB28_DATA_AFN06_F21_DWN;
//////////////////////////////////////////////////////////////////////////
//自定义规约存储列表
typedef struct GB28_DATA_AFN06_F133_ARRAY
{
	BYTE bySelf;		//程序自身序号 BIN
	BYTE byMainS;		//主站序号	BIN
}PACK GB28_DATA_AFN06_F133_ARRAY;

typedef struct GB28_DATA_AFN06_F133
{
	GB28_DATA_AFN06_F133_ARRAY list[8];
}PACK GB28_DATA_AFN06_F133;

#if(!__arm)
#pragma pack()
#endif

//移动当前指针
void MoveNextAfn06( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );

//处理AFN06请求
void DealAfn06( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_06_H_

