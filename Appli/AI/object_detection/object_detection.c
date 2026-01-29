/**
 ******************************************************************************
 * @file    main.c                  // 文件名：主程序文件
 * @author  GPM Application Team    // 作者：GPM应用团队（可能为STMicroelectronics内部团队）
 *
 ******************************************************************************
 * @attention                       // 注意事项
 *
 * Copyright (c) 2023 STMicroelectronics.  // 版权所有：2023年意法半导体
 * All rights reserved.              // 保留所有权利
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.  // 软件授权条款见根目录LICENSE文件
 * If no LICENSE file comes with this software, it is provided AS-IS.  // 若无LICENSE文件，则按原样提供
 *
 ******************************************************************************
 */

// 头文件包含：各模块驱动及应用接口
#include "cmw_camera.h"                  // 摄像头相关功能接口（可能为ST的摄像头 middleware）
#include "stm32n6570_discovery_bus.h"    // STM32N6570开发板总线驱动（I2C/SPI等）
#include "stm32n6570_discovery_lcd.h"    // STM32N6570开发板LCD驱动
// #include "stm32n6570_discovery_xspi.h"   // STM32N6570开发板XSPI接口驱动（用于外部存储）
#include "stm32n6570_discovery.h"        // STM32N6570开发板通用功能接口
#include "stm32_lcd.h"                   // STM32通用LCD驱动
// #include "app_fuseprogramming.h"         // 熔丝编程应用（可能用于硬件安全配置）
#include "stm32_lcd_ex.h"                // LCD扩展功能接口
#include "app_postprocess.h"             // 后处理应用（神经网络输出解析，如目标检测框提取）
#include "ll_aton_rt_user_api.h"         // ATON实时库底层接口（ST的神经网络加速库）
LL_ATON_DECLARE_NAMED_NN_INSTANCE_AND_INTERFACE(Default);  // 声明默认的神经网络实例及接口
#include "camerapipeline.h"          // 摄像头处理流水线应用（图像采集、预处理）
#include "main.h"                        // 主程序头文件（包含宏定义、函数声明等）
#include <stdio.h>                       // 标准输入输出库
#include "app_config.h"                  // 应用配置（如分辨率、算法参数等）
#include "crop_img.h"                    // 图像裁剪功能（用于适配神经网络输入尺寸）
#include "stlogo.h"                      // ST标志图像数据（欢迎界面显示用）



CLASSES_TABLE;  // 类别表（目标检测的类别名称，如"person"、"car"等，具体定义在其他文件）

// 宏定义：系统配置参数
#define MAX_NUMBER_OUTPUT 5              // 神经网络最大输出数量（支持多输出层的网络）
#define LCD_FG_WIDTH  SCREEN_WIDTH       // LCD前景层宽度（与屏幕宽度一致）
#define LCD_FG_HEIGHT SCREEN_HEIGHT      // LCD前景层高度（与屏幕高度一致）
#define LCD_FG_FRAMEBUFFER_SIZE  (LCD_FG_WIDTH * LCD_FG_HEIGHT * 2)  // 前景帧缓冲区大小（2字节/像素，RGB565）


// 结构体：定义矩形区域（用于描述LCD显示区域）
typedef struct
{
  uint32_t X0;      // 左上角X坐标
  uint32_t Y0;      // 左上角Y坐标
  uint32_t XSize;   // 宽度
  uint32_t YSize;   // 高度
} Rectangle_TypeDef;

/* LCD背景区域配置（用于显示摄像头原始画面） */
Rectangle_TypeDef lcd_bg_area = {
#if ASPECT_RATIO_MODE == ASPECT_RATIO_CROP || ASPECT_RATIO_MODE == ASPECT_RATIO_FIT
  // 若为裁剪或适配模式，背景区域水平居中（左右留边）
  .X0 = (LCD_FG_WIDTH - LCD_FG_HEIGHT) / 2,
#else
  .X0 = 0,  // 其他模式下，背景区域左对齐
#endif
  .Y0 = 0,  // 背景区域顶部对齐
  .XSize = 0,  // 宽度后续由摄像头初始化填充
  .YSize = 0,  // 高度后续由摄像头初始化填充
};

/* LCD前景区域配置（用于叠加显示检测框、文字等） */
Rectangle_TypeDef lcd_fg_area = {
  .X0 = 0,          // 左上角X=0（全屏）
  .Y0 = 0,          // 左上角Y=0（全屏）
  .XSize = LCD_FG_WIDTH,   // 宽度=屏幕宽度
  .YSize = LCD_FG_HEIGHT,  // 高度=屏幕高度
};

// 颜色定义：用于绘制检测框、文字等（10种颜色循环使用）
#define NUMBER_COLORS 10
const uint32_t colors[NUMBER_COLORS] = {
    UTIL_LCD_COLOR_GREEN,    // 绿色
    UTIL_LCD_COLOR_RED,      // 红色
    UTIL_LCD_COLOR_CYAN,     // 青色
    UTIL_LCD_COLOR_MAGENTA,  // 品红
    UTIL_LCD_COLOR_YELLOW,   // 黄色
    UTIL_LCD_COLOR_GRAY,     // 灰色
    UTIL_LCD_COLOR_BLACK,    // 黑色
    UTIL_LCD_COLOR_BROWN,    // 棕色
    UTIL_LCD_COLOR_BLUE,     // 蓝色
    UTIL_LCD_COLOR_ORANGE    // 橙色
};

// 后处理参数：根据不同的后处理类型（目标检测算法）定义对应的参数结构体
#if POSTPROCESS_TYPE == POSTPROCESS_OD_YOLO_V2_UI
  od_yolov2_pp_static_param_t pp_params;  // YOLOv2后处理参数
#elif POSTPROCESS_TYPE == POSTPROCESS_OD_YOLO_V5_UU
  od_yolov5_pp_static_param_t pp_params;  // YOLOv5后处理参数
#elif POSTPROCESS_TYPE == POSTPROCESS_OD_YOLO_V8_UI
  od_yolov8_pp_static_param_t pp_params;  // YOLOv8后处理参数
#elif POSTPROCESS_TYPE == POSTPROCESS_OD_ST_YOLOX_UI
  od_st_yolox_pp_static_param_t pp_params;  // ST-YOLOX后处理参数
#elif POSTPROCESS_TYPE == POSTPROCESS_OD_ST_SSD_UF
  od_ssd_st_pp_static_param_t pp_params;  // ST-SSD后处理参数
#elif POSTPROCESS_TYPE == POSTPROCESS_OD_FD_BLAZEFACE_UI
  od_fd_blazeface_pp_static_param_t pp_params;  // Blazeface人脸检测后处理参数
#else
  #error "PostProcessing type not supported"  // 不支持的后处理类型报错
#endif

// 全局变量：系统状态及缓冲区
volatile int32_t cameraFrameReceived;  // 摄像头帧接收标志（0：未接收，1：已接收）
uint8_t *nn_in;  // 神经网络输入数据指针
BSP_LCD_LayerConfig_t LayerConfig = {0};  // LCD层配置结构体
void* pp_input;  // 后处理输入数据指针
od_pp_out_t pp_output;  // 后处理输出结果（检测框、类别等）

// 宏定义：16字节对齐（硬件如DCMIPP可能要求数据地址对齐）
#define ALIGN_TO_16(value) (((value) + 15) & ~15)

/*
 * 若神经网络输入尺寸（宽度×每像素字节数）不是16的倍数，
 * 需要额外的工作缓冲区（DCMIPP硬件要求输出尺寸为16的倍数）
 */
#if (NN_WIDTH * NN_BPP) != ALIGN_TO_16(NN_WIDTH * NN_BPP)
#define DCMIPP_OUT_NN_LEN (ALIGN_TO_16(NN_WIDTH * NN_BPP) * NN_HEIGHT)  // DCMIPP输出长度（对齐后）
#define DCMIPP_OUT_NN_BUFF_LEN (DCMIPP_OUT_NN_LEN + 32 - DCMIPP_OUT_NN_LEN%32)  // 缓冲区长度（32字节对齐）

__attribute__ ((aligned (32)))  // 32字节对齐（提升访问效率）
uint8_t dcmipp_out_nn[DCMIPP_OUT_NN_BUFF_LEN];  // DCMIPP输出缓冲区（用于暂存未对齐的图像数据）
#else
uint8_t *dcmipp_out_nn;  // 若尺寸对齐，直接指向神经网络输入缓冲区
#endif

/*
 * LCD缓冲区：使用外部PSRAM（通过section指定存储区域），32字节对齐
 * - 背景缓冲区：存储摄像头原始画面
 * - 前景缓冲区：双缓冲（避免显示闪烁），存储检测框、文字等叠加层
 */
__attribute__ ((section (".psram_bss")))  // 存储在PSRAM的.bss段（未初始化数据）
__attribute__ ((aligned (32)))
uint8_t lcd_bg_buffer[800 * 480 * 2];  // 背景缓冲区（800×480分辨率，2字节/像素）
__attribute__ ((section (".psram_bss")))
__attribute__ ((aligned (32)))
uint8_t lcd_fg_buffer[2][LCD_FG_WIDTH * LCD_FG_HEIGHT * 2];  // 前景双缓冲区
static int lcd_fg_buffer_rd_idx;  // 前景缓冲区读取索引（0或1，双缓冲切换）

// 函数声明：各模块初始化及功能函数
// static void SystemClock_Config(void);               // 系统时钟配置
// static void NPURam_enable(void);                    // NPU（神经网络处理器）内存使能
// static void NPUCache_config(void);                  // NPU缓存配置
static void Display_NetworkOutput(od_pp_out_t *p_postprocess, uint32_t inference_ms);  // 显示神经网络输出
static void LCD_init(void);                         // LCD初始化
// static void Security_Config(void);                  // 安全配置（权限、访问控制）
// static void set_clk_sleep_mode(void);               // 配置睡眠模式下的时钟
// static void IAC_Config(void);                       // IAC（非法访问捕获）配置
static void Display_WelcomeScreen(void);            // 显示欢迎界面
// static void Hardware_init(void);                    // 硬件初始化（入口）
static void Run_Inference(void);                    // 运行神经网络推理
static void NeuralNetwork_init(uint32_t *nnin_length, float32_t *nn_out[], int *number_output, int32_t nn_out_len[]);  // 神经网络初始化
static void set_clk_sleep_mode(void);               // 配置睡眠模式下的时钟


/**
  * @brief  主程序入口
  * @param  无
  * @retval 无
  */
int object_detection_init(void)
{

	npu_cache_init();    // 初始化NPU缓存
	npu_cache_enable();  // 使能NPU缓存

	/*** 神经网络初始化 ***************************************************/
	uint32_t pitch_nn = 0;  // 神经网络输入图像的行间距（字节）
	uint32_t nn_in_len = 0;  // 神经网络输入数据长度（字节）
	int number_output = 0;  // 神经网络输出层数量
	float32_t *nn_out[MAX_NUMBER_OUTPUT] = {0};  // 神经网络输出数据指针数组
	int32_t nn_out_len[MAX_NUMBER_OUTPUT] = {0};  // 各输出层数据长度（字节）
    
	NeuralNetwork_init(&nn_in_len, nn_out, &number_output, nn_out_len);  // 初始化神经网络

	/*** 后处理初始化 *****************************************************/
	app_postprocess_init(&pp_params, &NN_Instance_Default);  // 初始化后处理（绑定神经网络实例）

	/*** 摄像头初始化 *****************************************************/
	CameraPipeline_Init(&lcd_bg_area.XSize, &lcd_bg_area.YSize, &pitch_nn);  // 初始化摄像头流水线，获取背景区域尺寸和行间距

	// LCD初始化：配置前后景层、字体等
	LCD_init();
	
	// 启动LCD显示摄像头流（持续模式）
	CameraPipeline_DisplayPipe_Start(lcd_bg_buffer, CMW_MODE_CONTINUOUS);
	
  printf("nn_in_len  = %ld\n", nn_in_len);
  printf("in  = 0x%08lx\n", (uint32_t)nn_in);
  printf("out = 0x%08lx\n", (uint32_t)nn_out[0]);

	/*** 应用主循环 *******************************************************/
	while (1)
	{
		// 更新摄像头ISP（图像信号处理）输出
		CameraPipeline_IspUpdate();

		// 根据神经网络输入行间距与实际需求的匹配情况，选择不同的缓冲区启动摄像头捕获
		if (pitch_nn != (NN_WIDTH * NN_BPP))
		{
			// 行间距不匹配：使用中间缓冲区dcmipp_out_nn（后续需裁剪）
			CameraPipeline_NNPipe_Start(dcmipp_out_nn, CMW_MODE_SNAPSHOT);  // 单帧捕获模式
		}
		else
		{
			// 行间距匹配：直接使用神经网络输入缓冲区
			CameraPipeline_NNPipe_Start(dcmipp_out_nn, CMW_MODE_SNAPSHOT);
		}
		// 等待摄像头帧捕获完成
		while (cameraFrameReceived == 0) {};
        CameraPipeline_NNPipe_Stop();
		cameraFrameReceived = 0;  // 重置标志


		uint32_t ts[2] = { 0 };  // 时间戳（用于计算推理耗时）

		// 若行间距不匹配，需裁剪图像以适配神经网络输入尺寸
		if (pitch_nn != (NN_WIDTH * NN_BPP))
		{
			//  invalidate DCache（确保读取最新数据，因缓冲区可能被DMA修改）
			SCB_InvalidateDCache_by_Addr(dcmipp_out_nn, sizeof(dcmipp_out_nn));
			/*
			* 裁剪图像：当神经网络输入尺寸不是16的倍数时，
			* DCMIPP硬件输出必须是16的倍数，因此需要裁剪以适配神经网络输入
			*/
			img_crop(dcmipp_out_nn, nn_in, pitch_nn, NN_WIDTH, NN_HEIGHT, NN_BPP);
			// 清理并 invalidate DCache（确保神经网络能读取到最新的裁剪后数据）
			SCB_CleanInvalidateDCache_by_Addr(nn_in, nn_in_len);
		}

		// 运行神经网络推理并计算耗时
		ts[0] = HAL_GetTick();  // 记录开始时间
		Run_Inference();        // 执行推理
		ts[1] = HAL_GetTick();  // 记录结束时间

		// 执行后处理（解析神经网络输出，得到检测框、类别等）
		int32_t ret = app_postprocess_run((void **) nn_out, number_output, &pp_output, &pp_params);
		assert(ret == 0);  // 断言：后处理必须成功

		// 显示推理结果（检测框、类别、耗时等）
		Display_NetworkOutput(&pp_output, ts[1] - ts[0]);

		// 清理输出缓冲区的DCache（避免后续推理时缓存数据不一致）
		for (int i = 0; i < number_output; i++)
		{
			float32_t *tmp = nn_out[i];
			SCB_InvalidateDCache_by_Addr(tmp, nn_out_len[i]);
		}
	}
}




/**
  * @brief  运行神经网络推理（使用ATON库）
  * @param  无
  * @retval 无
  */
static void Run_Inference(void) {
  LL_ATON_RT_RetValues_t ll_aton_rt_ret;  // ATON库返回值

  do
  {
    // 运行神经网络的一个 epoch 块
    ll_aton_rt_ret = LL_ATON_RT_RunEpochBlock(&NN_Instance_Default);

    // 若返回等待事件（WFE），则进入低功耗等待
    if (ll_aton_rt_ret == LL_ATON_RT_WFE)
    {
      LL_ATON_OSAL_WFE();  // 执行等待事件指令

    }
  } while (ll_aton_rt_ret != LL_ATON_RT_DONE);  // 直到推理完成

  // 重置神经网络（准备下一次推理）
  LL_ATON_RT_Reset_Network(&NN_Instance_Default);
}

/**
  * @brief  神经网络初始化：获取输入输出缓冲区信息，初始化ATON运行时
  * @param  nnin_length：神经网络输入数据长度（输出参数）
  * @param  nn_out：神经网络输出数据指针数组（输出参数）
  * @param  number_output：神经网络输出层数量（输出参数）
  * @param  nn_out_len：各输出层数据长度（输出参数）
  * @retval 无
  */
static void NeuralNetwork_init(uint32_t *nnin_length, float32_t *nn_out[], int *number_output, int32_t nn_out_len[])
{
	// 获取神经网络输入缓冲区信息（地址、长度等）
	const LL_Buffer_InfoTypeDef *nn_in_info = LL_ATON_Input_Buffers_Info(&NN_Instance_Default);
	// 获取神经网络输出缓冲区信息
	const LL_Buffer_InfoTypeDef *nn_out_info = LL_ATON_Output_Buffers_Info(&NN_Instance_Default);

	// 保存输入缓冲区地址
	nn_in = (uint8_t *) LL_Buffer_addr_start(&nn_in_info[0]);

	/* 统计输出层数量（遍历直到名称为NULL的终止符） */
	while (nn_out_info[*number_output].name != NULL)
	{
	(*number_output)++;
	}
	assert(*number_output <= MAX_NUMBER_OUTPUT);  // 确保输出层数量不超过最大值

	// 初始化各输出层的指针和长度
	for (int i = 0; i < *number_output; i++)
	{
	nn_out[i] = (float32_t *) LL_Buffer_addr_start(&nn_out_info[i]);  // 输出缓冲区地址
	nn_out_len[i] = LL_Buffer_len(&nn_out_info[i]);  // 输出数据长度
	}

	// 保存输入数据长度
	*nnin_length = LL_Buffer_len(&nn_in_info[0]);

	// 初始化ATON实时库及神经网络实例
	LL_ATON_RT_RuntimeInit();
	LL_ATON_RT_Init_Network(&NN_Instance_Default);
}






/**
* @brief  显示神经网络输出结果（检测框、类别、推理时间等）
*
* @param  p_postprocess：后处理输出结果（检测框、类别等）
* @param  inference_ms：推理耗时（毫秒）
*/
static void Display_NetworkOutput(od_pp_out_t *p_postprocess, uint32_t inference_ms)
{
  od_pp_outBuffer_t *rois = p_postprocess->pOutBuff;  // 检测框数组（ROI：感兴趣区域）
  uint32_t nb_rois = p_postprocess->nb_detect;        // 检测到的目标数量
  int ret;

  // 设置LCD前景层的显示地址（使用当前读取索引的缓冲区）
  ret = HAL_LTDC_SetAddress_NoReload(&hlcd_ltdc, (uint32_t) lcd_fg_buffer[lcd_fg_buffer_rd_idx], LTDC_LAYER_2);
  assert(ret == HAL_OK);  // 断言：设置地址必须成功

  // 绘制检测框
  // 先清空前景层（清除上一帧的检测框）
  UTIL_LCD_FillRect(lcd_fg_area.X0, lcd_fg_area.Y0, lcd_fg_area.XSize, lcd_fg_area.YSize, 0x00000000);
  for (int32_t i = 0; i < nb_rois; i++)
  {
    // 将归一化的检测框坐标（0~1）转换为LCD实际坐标
    uint32_t x0 = (uint32_t) ((rois[i].x_center - rois[i].width / 2) * ((float32_t) lcd_bg_area.XSize)) + lcd_bg_area.X0;
    uint32_t y0 = (uint32_t) ((rois[i].y_center - rois[i].height / 2) * ((float32_t) lcd_bg_area.YSize));
    uint32_t width = (uint32_t) (rois[i].width * ((float32_t) lcd_bg_area.XSize));
    uint32_t height = (uint32_t) (rois[i].height * ((float32_t) lcd_bg_area.YSize));

    // 确保检测框不超出背景区域（避免覆盖文字区域）
    x0 = x0 < lcd_bg_area.X0 + lcd_bg_area.XSize ? x0 : lcd_bg_area.X0 + lcd_bg_area.XSize - 1;
    y0 = y0 < lcd_bg_area.Y0 + lcd_bg_area.YSize ? y0 : lcd_bg_area.Y0 + lcd_bg_area.YSize  - 1;
    width = ((x0 + width) < lcd_bg_area.X0 + lcd_bg_area.XSize) ? width : (lcd_bg_area.X0 + lcd_bg_area.XSize - x0 - 1);
    height = ((y0 + height) < lcd_bg_area.Y0 + lcd_bg_area.YSize) ? height : (lcd_bg_area.Y0 + lcd_bg_area.YSize - y0 - 1);

    // 绘制检测框（使用类别对应的颜色）
    UTIL_LCD_DrawRect(x0, y0, width, height, colors[rois[i].class_index % NUMBER_COLORS]);
    // 显示类别名称（左上角）
    UTIL_LCDEx_PrintfAt(x0, y0, LEFT_MODE, classes_table[rois[i].class_index]);
    // 显示置信度（右上角，百分比）
    UTIL_LCDEx_PrintfAt(-x0-width, y0, RIGHT_MODE, "%.0f%%", rois[i].conf*100.0f);
  }

  // 显示目标数量和推理时间（半透明背景）
  UTIL_LCD_SetBackColor(0x40000000);  // 背景色：半透明黑色（ARGB4444格式）
  UTIL_LCDEx_PrintfAt(0, LINE(2), CENTER_MODE, "Objects %u", nb_rois);  // 目标数量
  UTIL_LCDEx_PrintfAt(0, LINE(20), CENTER_MODE, "Inference: %ums", inference_ms);  // 推理耗时
  UTIL_LCD_SetBackColor(0);  // 重置背景色为透明

  // 显示欢迎界面（程序启动后4秒内）
  Display_WelcomeScreen();

  // 清理前景缓冲区的DCache（确保LCD控制器读取最新数据）
  SCB_CleanDCache_by_Addr(lcd_fg_buffer[lcd_fg_buffer_rd_idx], LCD_FG_FRAMEBUFFER_SIZE);
  // 重载LCD层（垂直消隐期间更新，避免闪烁）
  ret = HAL_LTDC_ReloadLayer(&hlcd_ltdc, LTDC_RELOAD_VERTICAL_BLANKING, LTDC_LAYER_2);
  assert(ret == HAL_OK);
  // 切换前景缓冲区索引（双缓冲切换）
  lcd_fg_buffer_rd_idx = 1 - lcd_fg_buffer_rd_idx;
}

/**
  * @brief  LCD初始化：配置前后景层、字体、颜色等
  * @param  无
  * @retval 无
  */
static void LCD_init(void)
{
  // 初始化LCD（横向模式）
  BSP_LCD_Init(0, LCD_ORIENTATION_LANDSCAPE);

  /* 配置背景层（显示摄像头画面） */
  LayerConfig.X0          = lcd_bg_area.X0;          // 起始X坐标
  LayerConfig.Y0          = lcd_bg_area.Y0;          // 起始Y坐标
  LayerConfig.X1          = lcd_bg_area.X0 + lcd_bg_area.XSize;  // 结束X坐标
  LayerConfig.Y1          = lcd_bg_area.Y0 + lcd_bg_area.YSize;  // 结束Y坐标
  LayerConfig.PixelFormat = LCD_PIXEL_FORMAT_RGB565;  // 像素格式：RGB565（2字节/像素）
  LayerConfig.Address     = (uint32_t) lcd_bg_buffer; // 缓冲区地址
  BSP_LCD_ConfigLayer(0, LTDC_LAYER_1, &LayerConfig);  // 配置层1（背景）

  /* 配置前景层（叠加检测框、文字） */
  LayerConfig.X0 = lcd_fg_area.X0;          // 起始X坐标（0）
  LayerConfig.Y0 = lcd_fg_area.Y0;          // 起始Y坐标（0）
  LayerConfig.X1 = lcd_fg_area.X0 + lcd_fg_area.XSize;  // 结束X坐标（全屏）
  LayerConfig.Y1 = lcd_fg_area.Y0 + lcd_fg_area.YSize;  // 结束Y坐标（全屏）
  LayerConfig.PixelFormat = LCD_PIXEL_FORMAT_ARGB4444;  // 像素格式：ARGB4444（带透明度）
  LayerConfig.Address = (uint32_t) lcd_fg_buffer;       // 缓冲区地址（外部PSRAM）
  BSP_LCD_ConfigLayer(0, LTDC_LAYER_2, &LayerConfig);  // 配置层2（前景）

  // 初始化LCD工具函数（绑定驱动、设置当前层、清屏、配置字体和文字颜色）
  UTIL_LCD_SetFuncDriver(&LCD_Driver);
  UTIL_LCD_SetLayer(LTDC_LAYER_2);  // 操作前景层
  UTIL_LCD_Clear(0x00000000);       // 清屏（全透明）
  UTIL_LCD_SetFont(&Font20);        // 设置字体（20号）
  UTIL_LCD_SetTextColor(UTIL_LCD_COLOR_WHITE);  // 文字颜色：白色
}

/**
 * @brief  显示欢迎界面（程序启动后4秒内显示ST标志和欢迎信息）
 */
static void Display_WelcomeScreen(void)
{
  static uint32_t t0 = 0;  // 启动时间（静态变量，只初始化一次）
  if (t0 == 0)
    t0 = HAL_GetTick();  // 记录首次调用时间

  // 若启动后未满4秒，显示欢迎界面
  if (HAL_GetTick() - t0 < 4000)
  {
    /* 绘制ST标志 */
    UTIL_LCD_FillRGBRect(300, 100, (uint8_t *) stlogo, 200, 107);  // 坐标(300,100)，尺寸200×107

    /* 显示欢迎信息 */
    UTIL_LCD_SetBackColor(0x40000000);  // 半透明黑色背景
    UTIL_LCDEx_PrintfAt(0, LINE(16), CENTER_MODE, "Object detection");  // 居中显示"目标检测"
    UTIL_LCDEx_PrintfAt(0, LINE(17), CENTER_MODE, WELCOME_MSG_1);      // 欢迎信息1（宏定义）
    UTIL_LCDEx_PrintfAt(0, LINE(18), CENTER_MODE, WELCOME_MSG_2);      // 欢迎信息2（宏定义）
    UTIL_LCD_SetBackColor(0);  // 重置背景为透明
  }
}


/**
  * @brief  配置睡眠模式下的时钟（确保关键外设在CPU睡眠时仍能工作）
  * @param  无
  * @retval 无
  */
static void set_clk_sleep_mode(void)
{
  /*** 使能NPU推理期间的睡眠模式支持 *************************/
  /* 配置外设时钟在睡眠模式下保持活跃 */
  /* 保持所有IP在WFE期间使能，以便唤醒CPU。如需极致省电可微调 */
  __HAL_RCC_XSPI1_CLK_SLEEP_ENABLE();    // XSPI1（显示帧缓冲区）
  __HAL_RCC_XSPI2_CLK_SLEEP_ENABLE();    // XSPI2（神经网络权重）
  __HAL_RCC_NPU_CLK_SLEEP_ENABLE();      // NPU（推理）
  __HAL_RCC_CACHEAXI_CLK_SLEEP_ENABLE(); // CACHEAXI（推理加速）
  __HAL_RCC_LTDC_CLK_SLEEP_ENABLE();     // LTDC（LCD控制器）
  __HAL_RCC_DMA2D_CLK_SLEEP_ENABLE();    // DMA2D（LCD加速绘制）
  __HAL_RCC_DCMIPP_CLK_SLEEP_ENABLE();   // DCMIPP（摄像头图像处理）
  __HAL_RCC_CSI_CLK_SLEEP_ENABLE();      // CSI（摄像头接口）

  // 使能各类RAM在睡眠模式下的时钟
  __HAL_RCC_FLEXRAM_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM1_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM2_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM3_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM4_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM5_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM6_MEM_CLK_SLEEP_ENABLE(); 
}



#ifdef  USE_FULL_ASSERT  // 若启用完整断言

/**
  * @brief  报告断言失败的文件名和行号
  * @param  file：源文件名指针
  * @param  line：断言失败的行号
  * @retval 无
  */
void assert_failed(uint8_t* file, uint32_t line)
{
//	printf("Wrong parameters value: file %s on line %d\r\n", file, line);
//   UNUSED(file);  // 未使用参数（避免编译警告）
//   UNUSED(line);
//   __BKPT(0);  // 调试断点
  
//   while (1)  // 死循环（防止系统继续运行）
//   {
//   }
}

#endif






/**
 * @brief 物体检测循环函数
 * 该函数实现了一个物体检测的循环处理流程，包括延时、ISP更新等操作
 */
void object_detection_loop(void)
{
	CameraPipeline_IspUpdate();
}
