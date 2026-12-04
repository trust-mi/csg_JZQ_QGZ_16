#include <stdarg.h>
#include "_def.h"
#include <string.h> 
#include "ctype.h"
#include "appcfg.h"

int DF_sprintf(char *user_buf, char *format, ...);

/*---------------------------------------------------------------------*/
/* Symbol Definitions                                                  */
/*---------------------------------------------------------------------*/
#define NL           0x0A
#define CR           0x0D
#define BSP          0x08
#define CTRLZ        0x1A
#define RUBOUT       0x7F
#define DEFAULT     -1
#define DEFAULT_P    6      /* default precision */

/*---------------------------------------------------------------------*/
/* General Constants                                                   */
/*---------------------------------------------------------------------*/
#define DECIMAL_BUFF_SIZE   40
#define HEX_BUFF_SIZE       16

/*---------------------------------------------------------------------*/
/* This structure is used to store information obtained from parsing a */
/* format specifier.                                                   */
/*---------------------------------------------------------------------*/
typedef struct  {
    long width;            /* field width */
    long precision;        /* precision specifier */
    DWORD count;           /* character count */
	/* BOOLEAN flags with default values */
    unsigned char space;           /* FALSE */
    unsigned char right;           /* TRUE */
    unsigned char alter;           /* FALSE */
    unsigned char plus;            /* FALSE */
    unsigned char zero;            /* FALSE */
    unsigned char mod;             /* process modifier */
    unsigned char type;            /* conversion type */
} FORMAT;

/*---------------------------------------------------------------------*/
/* Buffer structure - used to set up the formatted output.             */
/*---------------------------------------------------------------------*/
typedef struct{
    unsigned char *ptrFirst;          /* ptr to first pTKItion in buffer */
    unsigned char *ptrCur;            /* ptr to current pTKItion in buffer */
} BUFFER;

static DWORD output(BUFFER *BuffInfo, char *format, va_list *arg_pt,DWORD bufSize);
static void  decout(BUFFER *BuffInfo, FORMAT *f_flags, va_list *arg_pt);
static void  hexout(BUFFER *BuffInfo, FORMAT *f_flags, va_list *arg_pt);
static void  stringout(BUFFER *BuffInfo,FORMAT *f_flags,va_list *arg_pt,DWORD bufSize);
static void  charout(BUFFER *BuffInfo,va_list *arg_pt);
static void  strout(BUFFER *BuffInfo, FORMAT *f_flags, unsigned char *str, long len);
static char *percent(char *format, FORMAT *f_flags, va_list *arg_pt);
int DF_sprintf2(char *buf, char *format, va_list *arg_pt);

int DF_sprintf2(char *buf, char *format, va_list *arg_pt)
{
	int count ;
	BUFFER bufferInfo;
	
	if ( ( buf == NULLP ) || ( format == NULLP ) )
		return ( -1 );                                  /* Abort */
	bufferInfo.ptrCur = (unsigned char *)buf;
	
	count=output(&bufferInfo, format, arg_pt,MLEN_TRACEINFO-1);
	*(bufferInfo.ptrCur) = '\0';                      /* Add trailing NULLP */
	
	return count;
}

int DF_sprintf(char *buf, char *format, ...)
{
	DWORD   count;
	va_list arg_pt;
	BUFFER bufferInfo;
	
	if ( ( buf == NULLP ) || ( format == NULLP ) )
		return ( -1 );                                  /* Abort */
	
	/*---------------------------------------------------------------------*/
	/* will store string directly in the users buffer                      */
	/*---------------------------------------------------------------------*/
	bufferInfo.ptrCur = (unsigned char *)buf;
	
	va_start(arg_pt, format);
	
	/*---------------------------------------------------------------------*/
	/* process the string                                                  */
	/*---------------------------------------------------------------------*/
	count = output(&bufferInfo, format, &arg_pt,0xffff);
	*(bufferInfo.ptrCur) = '\0';                      /* Add trailing NULLP */
	
	va_end(arg_pt);
	
	return(count);
	
}

static DWORD output(BUFFER *BuffInfo, char *format, va_list *arg_pt,DWORD bufSize)
{
	BOOL bBreak=FALSE;
	FORMAT f_flags;
	
	f_flags.count = 0;
	if (format == NULLP)
		format = (char *)"(null)";
	
	/*---------------------------------------------------------------------*/
	/* Process characters in 'format ' string until null terminator is     */
	/* reached.  If the character is not a '%' then simply print it.       */
	/* Otherwise it will require further processing.                       */
	/*---------------------------------------------------------------------*/
	while (*format != '\0')
    {
		if (*format != '%')
        {
			//        putb(BuffInfo, *format++);
			*(BuffInfo->ptrCur) =*format++;
			++(BuffInfo->ptrCur);
			
			f_flags.count++;
        }
		else
        {
			/*-------------------------------------------------------------*/
			/* Set up the fields in the format structure.                  */
			/*-------------------------------------------------------------*/
			format++;
			format = percent(format, &f_flags, arg_pt);
			
			switch (f_flags.type)
            {
            case 'd':
            case 'u':
				if((f_flags.count+10) <= bufSize)
				{					
					decout(BuffInfo, &f_flags, arg_pt);
				}
				else
					bBreak	= TRUE;
                break;
            case 'x':
            case 'X':
				if((f_flags.count+8) <= bufSize)
				{					
					hexout(BuffInfo, &f_flags, arg_pt);
				}
				else
					bBreak	= TRUE;
                break;
            case 'c':
                charout(BuffInfo,arg_pt);
				f_flags.count++;
                break;
            case 's':
                stringout(BuffInfo,&f_flags,arg_pt,bufSize);
                break;
            case '%':
				*(BuffInfo->ptrCur) ='%';
				++(BuffInfo->ptrCur);
				
                f_flags.count++;
                break;
            default:
                break;
            }
        }
		if((f_flags.count >= bufSize)||bBreak)
			break;
    }
	
	return f_flags.count;
}

//转换%d格式(支持%0nd...)
static void decout(BUFFER *BuffInfo, FORMAT *f_flags, va_list *arg_pt)
{
	unsigned char dec_buff[DECIMAL_BUFF_SIZE], *pt, neg;
	long val_s, s_length;
	DWORD val, val_u, t_count;
	
	t_count = 0;
	pt = &dec_buff[DECIMAL_BUFF_SIZE-1];
	neg = FALSE;
	
	if (f_flags->mod == 'h')
    {
		val_u = (WORD) va_arg((*arg_pt), long);
		val_s = (short) val_u;
    }
	else
    {
		val_u = (DWORD) va_arg((*arg_pt), long);
		val_s = (long) val_u;
    }
	
	/*---------------------------------------------------------------------*/
	/* Null terminate the output string.  Not included in output count.    */
	/*---------------------------------------------------------------------*/
	*(pt--) = '\0';
	
	if ( f_flags->type == 'u' )       /* unsigned decimal */
    {
		val = val_u;
    }
	else                              /* signed decimal */
    {
		/*-----------------------------------------------------------------*/
		/* If val is negative, set the true flag and multiply by -1.       */
		/*-----------------------------------------------------------------*/
		if (val_s < 0)
        {
			neg = TRUE;
			val = -val_s;
        }
		else
			val = val_s;
    }
	
	/*---------------------------------------------------------------------*/
	/* While val is greater than zero, output characters to the string     */
	/* from right to left.                                                 */
	/*---------------------------------------------------------------------*/
	do  {
		long tmp;
		tmp = val;
		tmp%=10;
		*(pt--) = (unsigned char) (tmp + '0');
		val/=10;
		t_count++;
    } while (val != 0);
	
	while (t_count < (DWORD)f_flags->precision)
    {
		*(pt--) = '0';
		t_count++;
    }
	
	pt++;
	if (f_flags->zero)
    {
		s_length = strlen((const char *)pt);
		//wcp    while (f_flags->width > s_length + 1)
		while (f_flags->width > s_length )
        {
			*(--pt) = '0';
			s_length += 1;
        }
    }
	
	/*---------------------------------------------------------------------*/
	/* Add leading plus or minus sign, and/or leading zero if needed.      */
	/*---------------------------------------------------------------------*/
	if (neg)
		*(--pt) = '-';
	f_flags->precision = DEFAULT;
	
	strout(BuffInfo, f_flags, pt, (long)strlen((const char *)pt));
	
}

static void hexout(BUFFER *BuffInfo, FORMAT *f_flags, va_list *arg_pt)
{
	unsigned char c, *pt, d[HEX_BUFF_SIZE], hexbuff[HEX_BUFF_SIZE];
	DWORD val, t_count;
	long s_length;
	WORD i;
	
	t_count = 0;
	
	/*---------------------------------------------------------------------*/
	/* Set up the array of hex digits used in conversion.                  */
	/*---------------------------------------------------------------------*/
	for (i = 0; i <= 9; i++)
		d[i] = (unsigned char)('0' + i);
	c = (unsigned char)((f_flags->type == 'X') ? 'A' : 'a');
	for (i = 10; i <= 15; i++)
		d[i] = c++;
	
	/*---------------------------------------------------------------------*/
	/* Obtain the value to be output.                                      */
	/*---------------------------------------------------------------------*/
	if (f_flags->mod == 'h')
		val = (WORD) va_arg((*arg_pt), DWORD);
	else
		val = (DWORD) va_arg((*arg_pt), DWORD);
	
	/*---------------------------------------------------------------------*/
	/* Null terminate string then process the value.                       */
	/*---------------------------------------------------------------------*/
	pt = &hexbuff[HEX_BUFF_SIZE-1];
	*(pt--) = '\0';
	
	/*---------------------------------------------------------------------*/
	/* Process the value                                                   */
	/*---------------------------------------------------------------------*/
	do
    {
		*(pt--) = d[val & 0xf];
		t_count++;
    } while (val >>= 4);
	
	while (t_count < (DWORD)f_flags->precision)
    {
		*(pt--) = '0';
		t_count++;
    }
	
	/*---------------------------------------------------------------------*/
	/* Next check to see if the 0 flag was used in the format and if the   */
	/* current count is less than the specified field width.  If TRUE then */
	/* fill in the leading zeros.  Temporarily leave room in the field for */
	/* an optional plus or minus sign.                                     */
	/*---------------------------------------------------------------------*/
	pt++;
	
	if (f_flags->zero)
    {
		s_length = strlen((const char *)pt);
		if (f_flags->alter)
			while (f_flags->width > s_length+2)
            {
				*(--pt) = '0';
				s_length += 1;
            }
			else
				while (f_flags->width > s_length)
				{
					*(--pt) = '0';
					s_length += 1;
				}
    }
	
	/*---------------------------------------------------------------------*/
	/* If the "alternate form" flag is set, add 0x or 0X to the front of   */
	/* the string.                                                         */
	/*---------------------------------------------------------------------*/
	if (f_flags->alter)
    {
		if (f_flags->type == 'x')
			*(--pt) = 'x';
		else
			*(--pt) = 'X';
		*(--pt) = '0';
    }
	f_flags->precision = DEFAULT;
	strout(BuffInfo, f_flags, pt, (long)strlen((const char *)pt));
}

static void charout(BUFFER *BuffInfo,va_list *arg_pt)
{
	unsigned char cbuf = (unsigned char) va_arg((*arg_pt), DWORD);
	//putb(BuffInfo,cbuf);
	*(BuffInfo->ptrCur) =cbuf;
	++(BuffInfo->ptrCur);
}

static void stringout(BUFFER *BuffInfo,FORMAT *f_flags,va_list *arg_pt,DWORD dwBufSize)
{
	unsigned char *str;
	str = (unsigned char *)va_arg((*arg_pt), int);
	while(*str)	
	{
		*(BuffInfo->ptrCur) =*str++;
		++(BuffInfo->ptrCur);
		f_flags->count++;
		if(f_flags->count >= dwBufSize)
			break;
	}	
	//	putb(BuffInfo,*str++);
}


/***********************************************************************/
/*      strout: Output a formatted string, adding fill characters and  */
/*              field justification.                                   */
/*                                                                     */
/*      INPUTS: BuffInfo = ptr to BUFFER structure                     */
/*              f_flags = ptr to format data structure                 */
/*              str = ptr to string                                    */
/*              len = length of string                                 */
/*                                                                     */
/***********************************************************************/
static void strout(BUFFER *BuffInfo, 
                   FORMAT *f_flags, unsigned char *str, long len)
{
	long size;
	DWORD i, count = 0;
	
	/*---------------------------------------------------------------------*/
	/* Check for a NULLP string.                                            */
	/*---------------------------------------------------------------------*/
	if (len == 0)
		str = (unsigned char *)"(null)";
	
	/*---------------------------------------------------------------------*/
	/* Calculate the field width.                                          */
	/*---------------------------------------------------------------------*/
	f_flags->count += len;
	size = (f_flags->width < len ) ? len : f_flags->width;
	
	/*---------------------------------------------------------------------*/
	/* If the right justified field is set, fill the leading characters    */
	/* with blanks.                                                        */
	/*---------------------------------------------------------------------*/
	if (f_flags->right)
    {
		for (i = size - len; i > 0; i--)
        {
			//        putb(BuffInfo, ' ');
			*(BuffInfo->ptrCur) =' ';
			++(BuffInfo->ptrCur);
			count++;
        }
		size = len;
    }
	
	/*---------------------------------------------------------------------*/
	/* Output the string.                                                  */
	/*---------------------------------------------------------------------*/
	while (*str != '\0' && len > 0)
    {
		*(BuffInfo->ptrCur) =*str++;
		++(BuffInfo->ptrCur);
		
		//    putb(BuffInfo, *str++);
		len--;
		size--;
    }
	
	/*---------------------------------------------------------------------*/
	/* If left justified, it may be necessary to pad end of the string.    */
	/*---------------------------------------------------------------------*/
	for (i = size - len; i > 0; i--)
    {
		*(BuffInfo->ptrCur) =' ';
		++(BuffInfo->ptrCur);
		//    putb(BuffInfo, ' ');
		count++;
    }
	
	f_flags->count += count;
}



/***********************************************************************/
/*     percent: Interpret a conversion specification                   */
/*                                                                     */
/*      INPUTS: format = ptr to current pTKItion in format string      */
/*              arg_pt = ptr to next argument                          */
/*                                                                     */
/*     RETURNS: Ptr to next char in format string past this specifier. */
/*     OUTPUTS: *f_flags = filled in with format specification         */
/*                                                                     */
/***********************************************************************/
static char *percent(char *format, FORMAT *f_flags, va_list *arg_pt)
{
	unsigned char p_flag = FALSE;
	
	/*---------------------------------------------------------------------*/
	/*  Initialize the f_flag structure with the default values.           */
	/*---------------------------------------------------------------------*/
	f_flags->width = DEFAULT;
	f_flags->precision = DEFAULT_P;
	f_flags->right = TRUE;
	f_flags->plus = FALSE;
	f_flags->alter = FALSE;
	f_flags->zero = FALSE;
	f_flags->space = FALSE;
	f_flags->type = '\0';
	f_flags->mod = '\0';
	
	/*---------------------------------------------------------------------*/
	/* Process the flags that may exists between the '%' and the start of  */
	/* the width specification.  The following flags may exist:            */
	/*                                                                     */
	/*      '-'    to set left justified                                   */
	/*      '+'    result will always have sign (+ or -)                   */
	/*      space  for leading space                                       */
	/*      '#'    for alternate form                                      */
	/*      '0'    use leading zeros instead of spaces.                    */
	/*                                                                     */
	/* The sequence of these flags is important.                           */
	/*---------------------------------------------------------------------*/
	if (*format == '-')
    {
		f_flags->right = FALSE;
		format++;
    }
	
	if (*format == '+')
    {
		f_flags->plus = TRUE;
		format++;
    }
	
	if (*format == ' ')
    {
		if (f_flags->plus == FALSE)
			f_flags->space = TRUE;
		format++;
    }
	
	if (*format == '#')
    {
		f_flags->alter = TRUE;
		format++;
    }
	
	if (*format == '0')
    {
		if (f_flags->right)
			f_flags->zero = TRUE;
		format++;
    }
	
	/*---------------------------------------------------------------------*/
	/* Process the width specification of the format.  The width can be    */
	/* specified by the next value in the arg_pt list.  If the next        */
	/* character is '*' then get the width from arg_pt with a call to the  */
	/* va_arg() macro.                                                     */
	/*                                                                     */
	/* The width can also be specified as a value in the format.   In this */
	/* case the width is specified by a decimal number.                    */
	/*---------------------------------------------------------------------*/
	if (*format == '*')
    {
		f_flags->width = va_arg((*arg_pt), int);
		if (f_flags->width < 0)
        {
			f_flags->right = FALSE;
			f_flags->width = -f_flags->width;
        }
		format++;
    }
	else
    {
		if (isdigit(*format))
			for (f_flags->width = 0; isdigit(*format); )
				f_flags->width = f_flags->width * 10 + *format++ - '0';
    }
	
	/*---------------------------------------------------------------------*/
	/* Process the precision field.  The same options that are allowed for */
	/* the width field are permitted here.                                 */
	/*---------------------------------------------------------------------*/
	if (*format == '.')
    {
		p_flag = TRUE;
		format++;
		if (*format == '*')
        {
			f_flags->precision = va_arg((*arg_pt), int);
			format++;
        }
		else
        {
			f_flags->precision = 0;
			while (isdigit (*format))
				f_flags->precision = f_flags->precision * 10 + *format++ - '0';
        }
    }
	
	/*---------------------------------------------------------------------*/
	/*  Check for process modifier characters. {h, l, L}                   */
	/*---------------------------------------------------------------------*/
	if ((*format == 'h') || (*format == 'l') || (*format == 'L'))
		f_flags->mod = *format++;
	
	/*---------------------------------------------------------------------*/
	/* Based on the type of conversion it may be necessary to readjust the */
	/* precision flag to a default value of 0.                             */
	/*---------------------------------------------------------------------*/
	if ((p_flag == FALSE) && (*format != 'c') && (*format != '%'))
		f_flags->precision = 0;
	
	/*---------------------------------------------------------------------*/
	/* The final step is to read in the conversion type.                   */
	/*---------------------------------------------------------------------*/
	f_flags->type = *format++;
	return format;
}
