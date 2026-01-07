#include "delay.h"
/****************************************************************************************
  * @file    delay.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
void Delay_ms(__IO uint32_t nCount)
{
  while (nCount != 0)
  {
		nCount--;
	  Delay_us(1000);
  }
}
void Delay_us(__IO uint16_t time)
{
		 TIM14->CNT=0;			
	   while((TIM14->CNT)<time);   //TIME6,时钟频率为1MHz，计一个数为1us  
}
/*********************************************************************************************************************/
//关于定时器参数讲解，可以参考哔哩哔哩视频教程，适用于F0,F1,F3,G0,G4系列
void Init_TIM_Basic(TIM_TypeDef *TIM_X)                                                         //初始化定时器16
{
	TIM_HandleTypeDef TIM_HandleTypeDef_Structure;    //定义结构体
	__HAL_RCC_TIM14_CLK_ENABLE();                     //开启时钟
	__HAL_RCC_TIM16_CLK_ENABLE();                     //开启时钟

  TIM_HandleTypeDef_Structure.Instance = TIM_X;      //选择定时器
  TIM_HandleTypeDef_Structure.Init.Prescaler = SystemCoreClock/1000000-1;//时钟频率1MHz
  TIM_HandleTypeDef_Structure.Init.CounterMode = TIM_COUNTERMODE_UP; //向上计数
  TIM_HandleTypeDef_Structure.Init.Period = 0xFFFF; //周期0xFFFF
  TIM_HandleTypeDef_Structure.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;//不分频
  TIM_HandleTypeDef_Structure.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;//关闭预加载
	HAL_TIM_Base_Init(&TIM_HandleTypeDef_Structure);//初始化
	__HAL_TIM_ENABLE(&TIM_HandleTypeDef_Structure);//使能
}


