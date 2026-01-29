#include <gui/shebei_screen/shebeiView.hpp>
#include "app_threadx.h"
#include <images/BitmapDatabase.hpp>
#include <cmath>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif
#include "camerapipeline.h"
#include "cmw_camera.h"

#ifdef __cplusplus
}
#endif

extern uint8_t lcd_bg_buffer[800 * 480 * 2];

BitmapId CameraBitmap; // 摄像头位图


shebeiView::shebeiView()
{

}

void shebeiView::setupScreen()
{
    shebeiViewBase::setupScreen();

    // uint32_t pitch_nn = 0;  // 神经网络处理的行间距
	// uint32_t high = 0;      // 图像高度
	// uint32_t width = 0;
    // CameraPipeline_Init(&width, &high, &pitch_nn);  // 初始化摄像头流水线，获取背景区域尺寸和行间距
	// // 启动LCD显示摄像头流（持续模式）
	// CameraPipeline_DisplayPipe_Start(lcd_bg_buffer, CMW_MODE_CONTINUOUS);

    //如果位图ID有效，则释放动态位图资源
    if (CameraBitmap != BITMAP_INVALID) {
        Bitmap::dynamicBitmapDelete(CameraBitmap); 
        //将位图ID设置为无效状态，防止重复删除
        CameraBitmap = BITMAP_INVALID;
    }
    //创建动态位图
    CameraBitmap = Bitmap::dynamicBitmapCreate(480, 480, Bitmap::RGB565);
    if (CameraBitmap != BITMAP_INVALID)
    {
        //设置位图到控件上
        image1.setBitmap(Bitmap(CameraBitmap));
        image1.setXY(160, 0);
    }
}

void shebeiView::tearDownScreen()
{
    shebeiViewBase::tearDownScreen();
}


void shebeiView::handleTickEvent()
{
    if (CameraBitmap != BITMAP_INVALID)
    {
        //摄像头数据更新
        CameraPipeline_IspUpdate();
        //设置动态位图的图形数据
        memcpy(Bitmap::dynamicBitmapGetAddress(CameraBitmap), lcd_bg_buffer, 480 * 480 * 2);
        //进行控件重绘，每个控件动态更新后都要调用invalidate()进行重绘
        image1.invalidate();
    }
}