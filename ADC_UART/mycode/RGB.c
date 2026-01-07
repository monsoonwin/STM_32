#include "RGB.h"
/****************************************************************************************
  * @file    RGB.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
// LED控制IO
//  PA6     LED          推挽输出            高电平绿灯亮，低电平绿灯灭
void LED_GPIO_CONFIG(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;//定义结构体
	
	__HAL_RCC_GPIOA_CLK_ENABLE();			//开启GPIOB时钟
	
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;           //推挽输出
  GPIO_InitStruct.Pull  = GPIO_PULLDOWN;                 //下拉
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;           //低速
  GPIO_InitStruct.Pin = GPIO_PIN_6;//选择IO口
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);                //初始化
	GREEN_ON();
}

void GREEN_ON(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);  //输出高电平
}
void GREEN_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);  //输出高电平
}
