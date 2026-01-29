#ifndef __VERSION_H
#define __VERSION_H



#define VERSION_MAJOR 0x1
#define VERSION_MINOR 0x0
#define VERSION_PATCH 0x1

#define VERSION_STRING ((VERSION_MAJOR << 16) | (VERSION_MINOR << 8) | VERSION_PATCH)


/**
 * @version:    V1.0.0
 * @data:       2026-01-07
 * @person:     pengmeiling
 * @string:     第一次提交项目，新增USART1、SDMMC2、FILEX、LOG分级打印功能
 */

/*后续提交人员，需按上述格式进行版本更新说明*/


/**
 * @version:    V1.0.1
 * @data:       2026-01-19
 * @person:     pengmeiling
 * @string:     .*取消fileX的初始化代码生成，改为自定义，避免多余线程生成
 *              .*添加DCMIPP、CSI，用于摄像头配置，使能摄像头
 *              .*将摄像头内容在UI上显示
 */


 /**
 * @version:    V1.0.2
 * @data:       2026-01-19
 * @person:     pengmeiling
 * @string:     .*更改GFX的UI内容，进行初步显示
 */


#endif /* __VERSION_H */
