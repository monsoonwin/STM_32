/****************************************************************************************
  * @file    ADC.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/

#include "ADC.h"

// PA0   ADC12_IN0     模拟  检测输出电流                 
// PA1   ADC12_IN1     模拟  检测输入电压

ADC_HandleTypeDef  ADC1_Handler;      //ADC1句柄
DMA_HandleTypeDef  ADC1_DMA_Handler;  //ADC1的DMA句柄
uint16_t  ADC_RESULT[2]={0};
//关于ADC参数讲解，可以参考哔哩哔哩视频教程，适用于F0,F1,F3,G0,G4系列
void ADC1_Config(void)
{
	GPIO_InitTypeDef       GPIO_Initure;                                       //定义IO口相关结构体
	ADC_ChannelConfTypeDef ADC1_ChanConf;                                      //定义ADC2相关结构体
	ADC_AnalogWDGConfTypeDef AnalogWDGConfig = {0};
	RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  
  __HAL_RCC_GPIOA_CLK_ENABLE(); 																						 //开启GPIOA时钟
	__HAL_RCC_DMA1_CLK_ENABLE();                                               //DMA1时钟使能
	
  GPIO_Initure.Pin=GPIO_PIN_0|GPIO_PIN_1; 									          			 //
  GPIO_Initure.Mode=GPIO_MODE_ANALOG; 								 										   //模拟
  GPIO_Initure.Pull=GPIO_NOPULL; 																						 //不带上下拉
  HAL_GPIO_Init(GPIOA,&GPIO_Initure);                                        //GPIOA初始化
	
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCCLKSOURCE_SYSCLK;
  HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);
	__HAL_RCC_ADC_CLK_ENABLE();                                                //使能ADC1时钟
	
	ADC1_Handler.Instance=ADC1;
	ADC1_Handler.Init.ClockPrescaler=ADC_CLOCK_SYNC_PCLK_DIV2;                 //4分频，ADCCLK=64MHZ/2=34MHZ
	ADC1_Handler.Init.Resolution=ADC_RESOLUTION_12B; 													 //12位模式
	ADC1_Handler.Init.DataAlign=ADC_DATAALIGN_RIGHT;													 //右对齐
	ADC1_Handler.Init.ScanConvMode=DISABLE; 															       //非扫描模式
	ADC1_Handler.Init.EOCSelection=DISABLE; 																	 //关闭EOC中断
	ADC1_Handler.Init.ContinuousConvMode=DISABLE; 														   //关闭连续转换
	ADC1_Handler.Init.NbrOfConversion=2; 																       //1个转换在规则序列中
	ADC1_Handler.Init.DiscontinuousConvMode=DISABLE; 													 //禁止不连续采样模式
	ADC1_Handler.Init.ExternalTrigConv=ADC_EXTERNALTRIG_T1_TRGO2;              //ADC触发源选择，定时器1触发
	ADC1_Handler.Init.ExternalTrigConvEdge=ADC_EXTERNALTRIGCONVEDGE_RISING ;		 //上升沿触发
	ADC1_Handler.Init.DMAContinuousRequests=ENABLE; 													 //使能DMA请求
	ADC1_Handler.Init.LowPowerAutoWait = DISABLE;                               //不适用低功耗
	ADC1_Handler.Init.SamplingTimeCommon1=ADC_SAMPLETIME_160CYCLES_5;
	ADC1_Handler.Init.SamplingTimeCommon2=ADC_SAMPLETIME_160CYCLES_5;
  ADC1_Handler.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;                        //数据溢出覆盖
  ADC1_Handler.Init.OversamplingMode = DISABLE;                              //不使用过采样
	HAL_ADC_Init(&ADC1_Handler);																							 //初始化

  AnalogWDGConfig.WatchdogMode = ADC_ANALOGWATCHDOG_NONE ;
  HAL_ADC_AnalogWDGConfig(&ADC1_Handler, &AnalogWDGConfig);

	ADC1_ChanConf.Channel=ADC_CHANNEL_0;                                       //通道
	ADC1_ChanConf.Rank=ADC_REGULAR_RANK_1;                                     //第1个序列
	ADC1_ChanConf.SamplingTime=ADC_SAMPLETIME_160CYCLES_5;                       //采样时间
	HAL_ADC_ConfigChannel(&ADC1_Handler,&ADC1_ChanConf);                       //通道配置

	ADC1_ChanConf.Channel=ADC_CHANNEL_1;                                       //通道
	ADC1_ChanConf.Rank=ADC_REGULAR_RANK_2;                                     //第1个序列
	ADC1_ChanConf.SamplingTime=ADC_SAMPLETIME_160CYCLES_5;                      //采样时间
	HAL_ADC_ConfigChannel(&ADC1_Handler,&ADC1_ChanConf);                       //通道配置
	
	HAL_ADCEx_Calibration_Start(&ADC1_Handler);

	ADC1_DMA_Handler.Instance = DMA1_Channel1;                                 //使用DMA1的通道3
  ADC1_DMA_Handler.Init.Request = DMA_REQUEST_ADC1;                          //DMA需求来源ADC1	
  ADC1_DMA_Handler.Init.Direction = DMA_PERIPH_TO_MEMORY;                    //数据传输方向：内存到外设
  ADC1_DMA_Handler.Init.PeriphInc = DMA_PINC_DISABLE;                        //外设地址不增加
  ADC1_DMA_Handler.Init.MemInc = DMA_MINC_ENABLE;                            //内存地址增加
  ADC1_DMA_Handler.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;       //外设数据宽度
  ADC1_DMA_Handler.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;          //外设数据对齐方式
  ADC1_DMA_Handler.Init.Mode = DMA_CIRCULAR;                                 //循环传输
  ADC1_DMA_Handler.Init.Priority = DMA_PRIORITY_VERY_HIGH ;									 //DMA抢占优先级最高
	HAL_DMA_Init(&ADC1_DMA_Handler);								                           //初始化
	__HAL_LINKDMA(&ADC1_Handler,DMA_Handle,ADC1_DMA_Handler);                  //把hdma_usart1_Tx结构体的参数赋给DMA
	
	HAL_ADC_Start_DMA(&ADC1_Handler,(uint32_t*)ADC_RESULT,2);                  //初始化ADC采样
	//HAL_ADC_Start(&ADC1_Handler);                                              //开启AD
}


