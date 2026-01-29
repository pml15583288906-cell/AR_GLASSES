#ifndef __LOG_H
#define __LOG_H

#include "stm32n6xx_hal.h"
#include <stdio.h>


//打印等级设置
#define ALG_PRTINT_LEVER PRINT_LEVEL_INFO


typedef enum _PRT_LEVEL_E_
{
	PRINT_LEVEL_ERR = 0,        /*错误打印信息*/
	PRINT_LEVEL_WRN = 1,        /*警告打印信息*/
	PRINT_LEVEL_DBG = 2,        /*调试打印信息*/
	PRINT_LEVEL_INFO = 3,       /*无限制打印信息*/
	PRINT_LEVEL_NOLOG = 4,      /*没有打印信息*/
} PRT_LEVEL_E;

void SAL_printf(const char *pFun, uint32_t line, PRT_LEVEL_E levelParam, const char *fmt, ...);

#define ALG_PRTINT(...)  SAL_printf(__VA_ARGS__)
#define PRTINT_INFO(...)    ALG_PRTINT(__FUNCTION__, __LINE__, PRINT_LEVEL_INFO,    __VA_ARGS__)
#define PRTINT_DBG(...)     ALG_PRTINT(__FUNCTION__, __LINE__, PRINT_LEVEL_DBG,     __VA_ARGS__)
#define PRTINT_WAR(...)     ALG_PRTINT(__FUNCTION__, __LINE__, PRINT_LEVEL_WRN,     __VA_ARGS__)
#define PRTINT_ERR(...)     ALG_PRTINT(__FUNCTION__, __LINE__, PRINT_LEVEL_ERR,     __VA_ARGS__)

#endif /*__LOG_H*/

