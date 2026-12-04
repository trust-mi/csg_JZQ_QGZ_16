#ifndef _OSTYPE_H_
#define _OSTYPE_H_
/*用于选择操作系统*/

/*=====================================================
向端口输出数据(8位)
=====================================================*/
BYTE  inb(DWORD Addr);
WORD  inw(DWORD Addr);
DWORD indw(DWORD Addr);

void outb(DWORD Addr,BYTE ch);
void outw(DWORD Addr,WORD w);
void outdw(DWORD Addr,DWORD dw);

void orb(DWORD Addr,BYTE ch);
void orw(DWORD Addr,WORD w);
void ordw(DWORD Addr,DWORD dw);

void andb(DWORD Addr,BYTE ch);
void andw(DWORD Addr,WORD w);
void anddw(DWORD Addr,DWORD dw);

void xorb(DWORD Addr,BYTE ch);
void xorw(DWORD Addr,WORD w);
void xordw(DWORD Addr,DWORD dw);

void addb(DWORD Addr,BYTE x);
void decb(DWORD Addr,BYTE x);
void addw(DWORD Addr,WORD x);
void decw(DWORD Addr,WORD x);
void adddw(DWORD Addr,DWORD x);
void decdw(DWORD Addr,DWORD x);

//#else
//
///*=====================================================
//向端口输出数据(8位)
//=====================================================*/
//#define inb(addr)		*((volatile BYTE * const) (addr))
//#define inw(addr)		*((volatile WORD * const) (addr))
//#define outb(addr,ch)   *((volatile BYTE * const) (addr))=ch
//#define orb(addr,ch)    *((volatile BYTE * const) (addr))|=ch
//#define andb(addr,ch)   *((volatile BYTE * const) (addr))&=ch
//#define xorb(addr,ch)   *((volatile BYTE * const) (addr))^=ch
//
///*=====================================================
//向端口输出数据(16位)
//=====================================================*/
//#define outw(addr,ch)    *((volatile WORD * const) (addr))=ch				
//#define orw(addr,ch)     *((volatile WORD * const) (addr))|=ch				
//#define andw(addr,ch)    *((volatile WORD * const) (addr))&=ch				
//#define xorw(addr,ch)    *((volatile WORD * const) (addr))^=ch				
//
///*=====================================================
//向端口输出数据(32位)
//=====================================================*/
//
//#define indw(addr)	*((volatile DWORD * const) (addr))
//#define outdw(addr,ch)  *((volatile DWORD * const) (addr))=ch				
//#define ordw(addr,ch)   *((volatile DWORD * const) (addr))|=ch				
//#define anddw(addr,ch)  *((volatile DWORD * const) (addr))&=ch				
//#define xordw(addr,ch)  *((volatile DWORD * const) (addr))^=ch				
//
//#define addb(addr,x)		*((volatile BYTE * const) (addr)) += x
//#define decb(addr,x)		*((volatile BYTE * const) (addr)) -= x
//#define addw(addr,x)		*((volatile WORD * const) (addr)) += x
//#define decw(addr,x)		*((volatile WORD * const) (addr)) -= x
//#define adddw(addr,x)		*((volatile DWORD * const) (addr)) +=x 				
//#define decdw(addr,x)		*((volatile DWORD * const) (addr)) -=x 				
//
//#endif


//X86格式转换
#if(MDATATYPE==MFF_X86)
	#define WX86(w)   w  //将WORD从X86格式转换为系统格式
	#define DWX86(dw) dw //将DWORD从X86格式转换为系统格式
	
	#define W68K(w)   SwapWord(w)  //将WORD从68K格式转换为系统格式
	#define DW68K(dw) SwapDWord(dw) //将WORD从系统格式转换为68K格式
#else

	#define W68K(w)   w  //将WORD从68K格式转换为系统格式
	#define DW68K(dw)   dw //将WORD从系统格式转换为68K格式
	
	#define WX86(w)   SwapWord(w)  //将WORD从X86格式转换为系统格式
	#define DWX86(dw)   SwapDWord(dw) //将WORD从系统格式转换为X86格式
#endif


#if(MOS_MSVC)

//#define KEY_NULL	0x0
//#define KEY_UP		(0x0100^0xFFFF)
//#define KEY_DOWN	(0x0080^0xFFFF)
//#define KEY_LEFT	(0x0200^0xFFFF)
//#define KEY_RIGHT	(0x0020^0xFFFF)
//#define KEY_ADD		(1<<4)
//#define KEY_DEC		(1<<5)
//#define KEY_ESC		(0x0400^0xFFFF)
//#define KEY_ENT		(0x0008^0xFFFF)
//#define KEY_FUNCTION (0x0044^0xFFFF)
//#define KEY_SELECT	(0x0088^0xFFFF)
//#define KEY_0		(0x0010^0xFFFF)
//#define KEY_1		(0x1000^0xFFFF)
//#define KEY_2		(0x4000^0xFFFF)
//#define KEY_3		(0x0001^0xFFFF)
//#define KEY_4		(0x0002^0xFFFF)
//#define KEY_5		(0x0004^0xFFFF)
//#define KEY_6		(0x0800^0xFFFF)
//#define KEY_7		(0x2000^0xFFFF)
//#define KEY_8		(0x8000^0xFFFF)
//#define KEY_9		(0x0040^0xFFFF)
//#define KEY_LEFT_RIGHT (0x0220^0xFFFF)
//#define KEY_RIGHT_UP	(KEY_RIGHT & KEY_UP)	//组合键
//#define KEY_RIGHT_DOWN	(KEY_RIGHT & KEY_DOWN)	//组合键
//#define KEY_RIGHT_UP_LEFT (0x12)	
//
//#define KEY_LEFT_UP		0x1A	//组合键
//#define KEY_LEFT_DOWN	0x19	//组合键
//#define KEY_UP_DOWN    (0x0180^0xFFFF)
//
//#define KEY_LEFT_RIGHT_UP	0x12	//组合键
//#define KEY_LEFT_RIGHT_DOWN	0x11	//组合键

#endif

#ifndef MT_MODULE
#error 没定义MT_MODULE
#endif

#define AISIZE  4
typedef long NAI;

#endif
