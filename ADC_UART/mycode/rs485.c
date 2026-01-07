#include "common.h"
/****************************************************************************************
  * @file    rs485.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
__IO uint32_t         Baud_rate_set    =2000000;

DMA_HandleTypeDef  hdma_usart1_tx;
UART_HandleTypeDef USART1_Handler;  	//USART1句柄(用于RS485)

uint8_t    PC_command[25] 	 ={0};
uint8_t    Send_to_PC[10]   ={0};


//串口通信IO配置
// 
//	PB7    USART1_RX  		串口接发送           
//	PB6    USART1_TX  		串口发接收      

void USART1_INT(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
	
	__HAL_RCC_GPIOB_CLK_ENABLE();							//使能GPIOA时钟
	__HAL_RCC_DMA1_CLK_ENABLE();              //DMA1时钟使能
	
	//TX RX 收发IO口
	GPIO_InitStruct.Pin=GPIO_PIN_6|GPIO_PIN_7; 	//PB6,7
	GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;				//复用推挽输出
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_LOW;
	GPIO_InitStruct.Pull=GPIO_PULLUP;
	GPIO_InitStruct.Alternate=GPIO_AF0_USART1;		//复用为USART1
	HAL_GPIO_Init(GPIOB,&GPIO_InitStruct);	   		//初始化PA2,3
	
	
	PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;
  HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);
	__HAL_RCC_USART1_CLK_ENABLE();						//使能USART1时钟
	//USART 初始化设置
	USART1_Handler.Instance=USART1;			        												  //USART1
	USART1_Handler.Init.BaudRate=Baud_rate_set ;		        							//波特率
	USART1_Handler.Init.WordLength=UART_WORDLENGTH_8B;										//字长为8位数据格式
	USART1_Handler.Init.StopBits=UART_STOPBITS_1;												  //一个停止位
	USART1_Handler.Init.Parity=UART_PARITY_NONE;													//无奇偶校验位
	USART1_Handler.Init.HwFlowCtl=UART_HWCONTROL_NONE;										//无硬件流控
	USART1_Handler.Init.Mode=UART_MODE_TX_RX;		    										  //收发模式
	USART1_Handler.Init.OverSampling = UART_OVERSAMPLING_16;							//过采样率
	USART1_Handler.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;     //NA
	USART1_Handler.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  USART1_Handler.AdvancedInit.AutoBaudRateEnable = UART_ADVFEATURE_AUTOBAUDRATE_DISABLE;
  USART1_Handler.AdvancedInit.AutoBaudRateMode = UART_ADVFEATURE_AUTOBAUDRATE_ONSTARTBIT;

	HAL_UART_Init(&USART1_Handler);			        												  //HAL_UART_Init()会使能USART1

	__HAL_UART_CLEAR_FLAG(&USART1_Handler, UART_CLEAR_TCF);
	__HAL_UART_ENABLE_IT(&USART1_Handler,UART_IT_RXNE);
	__HAL_UART_ENABLE_IT(&USART1_Handler,UART_IT_TC);
	
	HAL_NVIC_EnableIRQ(USART1_IRQn);
	HAL_NVIC_SetPriority(USART1_IRQn,0,0);
	
	//TX
	hdma_usart1_tx.Instance = DMA1_Channel2;                                    //USART1的发送通道DMA1_CH1
	hdma_usart1_tx.Init.Request = DMA_REQUEST_USART1_TX;
  hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;                       //数据传输方向：内存到外设
  hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;                           //外设地址不增加
  hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;                               //内存地址增加
  hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;              //外设数据宽度
  hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;                 //外设数据对齐方式
  hdma_usart1_tx.Init.Mode = DMA_NORMAL;                                      //单次发送完毕，结束
  hdma_usart1_tx.Init.Priority = DMA_PRIORITY_VERY_HIGH ;											//DMA抢占优先级最高
	HAL_DMA_Init(&hdma_usart1_tx);								                              //初始化

	__HAL_LINKDMA(&USART1_Handler,hdmatx,hdma_usart1_tx);                       //把hdma_usart1_Tx结构体的参数赋给DMA
	
	USART_TEST();
}
uint16_t AC_vol=0;
void USART1_IRQHandler(void)
{
   if((__HAL_UART_GET_IT(&USART1_Handler, UART_IT_RXNE) != RESET))//&&Time_out_flag_485!=STOP))
		 {
			  __HAL_UART_CLEAR_FLAG(&USART1_Handler, UART_FLAG_RXNE);
			 PC_command[0]=USART1->RDR & 0x01FF;
			 if(PC_command[0]<20)AC_vol=255+PC_command[0]; //数据溢出，8位数最大表示255V
			 else AC_vol=PC_command[0]; //数据未溢出
		 }
	 if((__HAL_UART_GET_IT(&USART1_Handler, UART_IT_TC) != RESET))
		 {
			 __HAL_UART_DISABLE_IT(&USART1_Handler,UART_IT_TC);
			 __HAL_UART_CLEAR_FLAG(&USART1_Handler, UART_CLEAR_TCF);
			 USART_TEST();
		 }
		 
	 __HAL_UART_SEND_REQ(&USART1_Handler, UART_RXDATA_FLUSH_REQUEST); //清除接收数据非空中断标志
	__HAL_UART_CLEAR_OREFLAG(&USART1_Handler);
		 
}

void Send_data_to_PC(UART_HandleTypeDef *huart,uint32_t *pData,uint32_t count_data)
{
	  CLEAR_BIT(USART1->CR3, USART_CR3_DMAT);//失能USART DMA发送
    __HAL_DMA_DISABLE(huart->hdmatx);      // Disable the peripheral
    DMA_SetConfig(huart->hdmatx, (uint32_t)pData, (uint32_t)&huart->Instance->TDR, count_data); /* Configure the source, destination address and the data length & clear flags*/
	 __HAL_UART_CLEAR_FLAG(&USART1_Handler, UART_CLEAR_TCF);
	 __HAL_UART_ENABLE_IT(&USART1_Handler,UART_IT_TC);
   __HAL_DMA_ENABLE(huart->hdmatx);        // Enable the Peripheral 
	 SET_BIT(USART1->CR3, USART_CR3_DMAT);   //使能USART DMA发送
}
extern uint16_t  ADC_RESULT[2];
extern int16_t Voltage_adj;
void USART_TEST(void)
{
	uint16_t temp_v=ADC_RESULT[0]+Voltage_adj;
	
	Send_to_PC[0]=temp_v&0x3F;                //第8位和第7位是00
	Send_to_PC[1]=((temp_v>>6)&0x3F)|0x40;    //第8位和第7位是01
	
	Send_to_PC[2]=(ADC_RESULT[1]&0x3F)|0x80;         //第8位和第7位是10
	Send_to_PC[3]=((ADC_RESULT[1]>>6)&0x3F)|0xC0;    //第8位和第7位是11
	
  Send_data_to_PC(&USART1_Handler,(uint32_t*)Send_to_PC,4);
}
