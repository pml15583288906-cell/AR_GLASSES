#include "log.h"
#include <stdarg.h>



/*******************************************************************************
	Function:	SAL_printf
	Description: 该函数能够通过设置的打印等级ALG_PRTINT_LEVER，来控制是否输出相关语句
	Input:
	Output:
	Return:
			0:			Successful
			ohters:		Failed
*******************************************************************************/

/**
 * @brief	打印函数
 * @param	pFun:		打印函数名
 * @param	line:		打印行号
 * @param	levelParam:	打印等级
 * @param	fmt:		打印格式
 * @param	...:		可变参数
 * @return	void
 */
void SAL_printf(const char *pFun, uint32_t line, PRT_LEVEL_E levelParam, const char *fmt, ...)
{
	static char g_printfInfo[4][16] = { "ERROR", "WRING", "DEBUG", "INFO" };
	va_list p;
	if (ALG_PRTINT_LEVER == PRINT_LEVEL_NOLOG || levelParam == PRINT_LEVEL_NOLOG)
	{
		return;
	}
	else if (ALG_PRTINT_LEVER == PRINT_LEVEL_INFO || levelParam == PRINT_LEVEL_NOLOG)	//如果是INFO等级，则打印所有内容
	{
		va_start(p, fmt);
		printf("[DSP][%s][%s]", g_printfInfo[levelParam], pFun);
		// printf("[DSP][%s][%s][%4d] ", g_printfInfo[levelParam], pFun, line);
		vprintf(fmt, p);
		va_end(p);
	}
	else if (levelParam == ALG_PRTINT_LEVER)	//如果是其他等级，则只打印等级相关内容
	{
		va_start(p, fmt);
		printf("[DSP][%s][%s]", g_printfInfo[levelParam], pFun);
		// printf("[DSP][%s][%s][%4d] ", g_printfInfo[levelParam], pFun, line);
		vprintf(fmt, p);
		va_end(p);
	}
}
