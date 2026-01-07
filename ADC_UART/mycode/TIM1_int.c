/****************************************************************************************
  * @file    TIM1_int.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
#include "TIM1_int.h"
TIM_HandleTypeDef              TIM1_InitStruct;
void TIM1_INT(void)
{
	TIM_MasterConfigTypeDef        sMasterConfig;        //定义结构体
  TIM_OC_InitTypeDef             sConfigOC;            //定义结构体
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig; //定义结构体
	TIM_ClockConfigTypeDef         sClockSourceConfig = {0};//定义结构体

	__HAL_RCC_GPIOA_CLK_ENABLE();//开启时钟
	__HAL_RCC_TIM1_CLK_ENABLE();//开启时钟
	
	TIM1_InitStruct.Instance = TIM1;             //选择TIM1
  TIM1_InitStruct.Init.Prescaler = 0;          //不分频
  TIM1_InitStruct.Init.CounterMode = TIM_COUNTERMODE_UP;//向上计数
  TIM1_InitStruct.Init.Period = 680;     
  TIM1_InitStruct.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;//不分频
  TIM1_InitStruct.Init.RepetitionCounter = 3;//不重复
  TIM1_InitStruct.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;//开启预加载
	HAL_TIM_Base_Init(&TIM1_InitStruct);//初始化
  HAL_TIM_PWM_Init(&TIM1_InitStruct);//初始化
	
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  HAL_TIM_ConfigClockSource(&TIM1_InitStruct, &sClockSourceConfig);//选择内部时钟

  sMasterConfig.MasterOutputTrigger =  TIM_TRGO_OC4REF;  //触发源
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_OC4REF;//触发源ADC
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;//主从关闭
  HAL_TIMEx_MasterConfigSynchronization(&TIM1_InitStruct, &sMasterConfig);//初始化

  sConfigOC.OCMode = TIM_OCMODE_PWM1;           //模式1
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;   //极性为高
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH; //极性为高
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;    //不适用
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;//不适用
  sConfigOC.OCNIdleState = TIM_OCIDLESTATE_RESET;//不适用
	
	sConfigOC.Pulse = 340;  
  HAL_TIM_PWM_ConfigChannel(&TIM1_InitStruct, &sConfigOC, TIM_CHANNEL_1);//CCR1的值
	
	sConfigOC.Pulse = 340;  
  HAL_TIM_PWM_ConfigChannel(&TIM1_InitStruct, &sConfigOC, TIM_CHANNEL_4);//CCR4的值

  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_ENABLE;  //关闭
	sBreakDeadTimeConfig.BreakAFMode=TIM_BREAK_AFMODE_INPUT; //刹车关闭
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_ENABLE;//空闲模式关闭
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;//不锁定死区
  sBreakDeadTimeConfig.DeadTime = 0; //不用死区时间
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;     //刹车关闭
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_LOW;//刹车极性
  sBreakDeadTimeConfig.BreakFilter = 0;//刹车滤波次数
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_ENABLE;//自动互补输出
	HAL_TIMEx_ConfigBreakDeadTime(&TIM1_InitStruct, &sBreakDeadTimeConfig);	//初始化
	
	__HAL_TIM_ENABLE(&TIM1_InitStruct);//使能定时器
	HAL_TIM_PWM_Start(&TIM1_InitStruct, TIM_CHANNEL_1);//输出PWM信号
}


