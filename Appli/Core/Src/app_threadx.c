/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
    * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_threadx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "object_detection.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CAMERA_THREAD_STACK_SIZE  1024*2  //线程堆栈大小

#define CAMERA_THREAD_PRIO          8   //线程优先级
#define CAMERA_PREEMPTION_THRESHOLD 8   //抢占阈值 此数值必须小于或等于该任务的优先级数值。如果设置为等于该任务的优先级数值，将禁用抢占阈值。
#define CAMERA_THREAD_TIME_SLICE  TX_NO_TIME_SLICE  //时间片大小ticks，同优先级时需设置
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

TX_THREAD       camera_thread;  //线程控制块

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

//函数声明
void camera_thread_func(ULONG thread_input);

/* USER CODE END PFP */

/**
  * @brief  Application ThreadX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT App_ThreadX_Init(VOID *memory_ptr)
{
  UINT ret = TX_SUCCESS;
  /* USER CODE BEGIN App_ThreadX_MEM_POOL */
  // TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  // VOID *pointer;
  // ret = tx_byte_allocate(byte_pool, &pointer, CAMERA_THREAD_STACK_SIZE, TX_NO_WAIT);
  // if (ret != TX_SUCCESS) {
  //   return TX_POOL_ERROR;
  // }
  /* USER CODE END App_ThreadX_MEM_POOL */
  /* USER CODE BEGIN App_ThreadX_Init */
  // ret = tx_thread_create(&camera_thread,    /* 线程控制块地址 */
  //             "camera_thread",              /* 线程名称 */
  //             camera_thread_func,           /* 线程函数 */
  //             0,                            /* 传递给线程的参数 */
  //             pointer,                      /* 线程堆栈地址 */
  //             CAMERA_THREAD_STACK_SIZE,     /* 堆栈大小 */
  //             CAMERA_THREAD_PRIO,           /* 线程优先级 */
  //             CAMERA_PREEMPTION_THRESHOLD,  /* 抢占阈值 */
  //             CAMERA_THREAD_TIME_SLICE,     /* 时间片大小ticks，同优先级时需设置 */
  //             TX_AUTO_START);               /* 线程启动方式 */
  // if (ret != TX_SUCCESS) {
  //   return TX_THREAD_ERROR;
  // }
  /* USER CODE END App_ThreadX_Init */

  return ret;
}

  /**
  * @brief  Function that implements the kernel's initialization.
  * @param  None
  * @retval None
  */
void MX_ThreadX_Init(void)
{
  /* USER CODE BEGIN Before_Kernel_Start */

  /* USER CODE END Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN Kernel_Start_Error */

  /* USER CODE END Kernel_Start_Error */
}

/* USER CODE BEGIN 1 */

/**
 * @brief  摄像头线程函数
 * @param thread_input: 
 * @return None
 */
void camera_thread_func(ULONG thread_input)
{
  object_detection_init();
  while (1)
  {
    object_detection_loop();
    tx_thread_sleep(100);
  }
  
  
}




/* USER CODE END 1 */
