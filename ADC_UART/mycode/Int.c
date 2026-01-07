/****************************************************************************************
  * @file    Int.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/

#include "Int.h"

void Initial_prepheral_(void)
{
	HAL_Init();                //库函数初始化
	SystemClock_Config_HSI();  //系统时钟初始化
	Init_TIM_Basic(TIM14);     //初始化定时器14, 16bit,延时函数使用
	Init_TIM_Basic(TIM16);     //初始化定时器14, 16bit,延时函数使用
	LED_GPIO_CONFIG();         //初始化LEDIO口
	ADC1_Config();             //初始化ADC
	TIM1_INT();                //定时器1初始化，用于输出PWM信号
	USART1_INT();              //初始化串口，用于和上位机通讯，请使用本店铺推荐Stlink_v3_min
	USART2_INT();              //初始化串口，用于和上位机通讯，请使用本店铺推荐Stlink_v3_min
	OLED_Init();               //初始化显示屏
}




































