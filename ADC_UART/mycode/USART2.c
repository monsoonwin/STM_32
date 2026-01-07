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

DMA_HandleTypeDef  hdma_usart2_tx;
UART_HandleTypeDef USART2_Handler;  	//USART2句柄(用于RS485)

//串口通信IO配置
// 
//	PA2    USART2_TX  		串口接发送           
//	PA3    USART2_RX  		串口发接收      

void USART2_INT(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	__HAL_RCC_GPIOA_CLK_ENABLE();							//使能GPIOA时钟
	
	//TX RX 收发IO口
	GPIO_InitStruct.Pin=GPIO_PIN_2|GPIO_PIN_3; 	//PB6,7
	GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;				//复用推挽输出
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_LOW;
	GPIO_InitStruct.Pull=GPIO_PULLUP;
	GPIO_InitStruct.Alternate=GPIO_AF1_USART2;		//复用为USART1
	HAL_GPIO_Init(GPIOA,&GPIO_InitStruct);	   		//初始化PA2,3
	
	__HAL_RCC_USART2_CLK_ENABLE();						//使能USART1时钟
	//USART 初始化设置
	USART2_Handler.Instance=USART2;			        												  //USART1
	USART2_Handler.Init.BaudRate=9600;		        							        //波特率
	USART2_Handler.Init.WordLength=UART_WORDLENGTH_8B;										//字长为8位数据格式
	USART2_Handler.Init.StopBits=UART_STOPBITS_1;												  //一个停止位
	USART2_Handler.Init.Parity=UART_PARITY_NONE;													//无奇偶校验位
	USART2_Handler.Init.HwFlowCtl=UART_HWCONTROL_NONE;										//无硬件流控
	USART2_Handler.Init.Mode=UART_MODE_TX_RX;		    										  //收发模式
	USART2_Handler.Init.OverSampling = UART_OVERSAMPLING_16;							//过采样率
	USART2_Handler.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;     //NA
	USART2_Handler.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  USART2_Handler.AdvancedInit.AutoBaudRateEnable = UART_ADVFEATURE_AUTOBAUDRATE_DISABLE;
  USART2_Handler.AdvancedInit.AutoBaudRateMode = UART_ADVFEATURE_AUTOBAUDRATE_ONSTARTBIT;

	HAL_UART_Init(&USART2_Handler);			        												  //HAL_UART_Init()会使能USART1

	__HAL_UART_ENABLE_IT(&USART2_Handler,UART_IT_RXNE);
	
	HAL_NVIC_EnableIRQ(USART2_IRQn);
	HAL_NVIC_SetPriority(USART2_IRQn,1,1);
	
	Iint_TIM17(); //初始化定时器17，定时计算LLC环路
}
__IO DP_FlagStatus    Time_out_flag_485=START;
uint8_t               RX_count_485=0x00;
uint8_t    RX_data[25] 	 ={0};
uint8_t    TX_data[10]   ={0};
void USART2_IRQHandler(void)
{
   if((__HAL_UART_GET_IT(&USART2_Handler, UART_IT_RXNE) != RESET&&Time_out_flag_485!=STOP))
		 {
			  __HAL_UART_CLEAR_FLAG(&USART2_Handler, UART_FLAG_RXNE);
				RX_data[RX_count_485]=USART2->RDR & 0x01FF;
				if(RX_data[0]!=0xAA)																									 //地址错误，忽略数据
					{
					  RX_count_485=0;
					  TIM17->CR1 &= (uint16_t)~TIM_CR1_CEN; 																	 //关闭超时定时器
					}														
					else if(RX_count_485<24)
					{
					  RX_count_485++;
						TIM17->CNT=0x00;                                                        //计数器清零
						TIM17->CR1 |= TIM_CR1_CEN;//TIM_Cmd(TIM17, ENABLE);                      //接收到第一个数据开始计时
						Time_out_flag_485=START;                                               //超时Flag清零
					}
					else 
					{
						TIM17->CNT=0x00;                                                        //计数器清零
						TIM17->CR1 |= TIM_CR1_CEN;//TIM_Cmd(TIM17, ENABLE);                      //接收到第一个数据开始计时
					 //TIM17->CR1 &= (uint16_t)~TIM_CR1_CEN; 																	 //关闭超时定时器
					 Time_out_flag_485=STOP; 
					 RX_count_485=0x00;
					}
		 }
	 if((__HAL_UART_GET_IT(&USART2_Handler, UART_IT_TC) != RESET))
		 {
			 __HAL_UART_DISABLE_IT(&USART2_Handler,UART_IT_TC);
			 __HAL_UART_CLEAR_FLAG(&USART2_Handler, UART_CLEAR_TCF);
		 }
		 
	 __HAL_UART_SEND_REQ(&USART2_Handler, UART_RXDATA_FLUSH_REQUEST); //清除接收数据非空中断标志
	__HAL_UART_CLEAR_OREFLAG(&USART2_Handler);
		 
}
TIM_HandleTypeDef TIM17_InitStruct;
void Iint_TIM17(void)
{

	__HAL_RCC_TIM17_CLK_ENABLE();               //开启时钟

	TIM17_InitStruct.Instance = TIM17;          //选择定时器17
  TIM17_InitStruct.Init.Prescaler = SystemCoreClock/1000000-1;//1MHZ
  TIM17_InitStruct.Init.CounterMode = TIM_COUNTERMODE_UP;//向上计数
  TIM17_InitStruct.Init.Period = 2000;   //周期1000us
	TIM17_InitStruct.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;//不分频
  TIM17_InitStruct.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;//关闭预加载
  HAL_TIM_Base_Init(&TIM17_InitStruct);//初始化
	
	__HAL_TIM_CLEAR_IT(&TIM17_InitStruct, TIM_IT_UPDATE);											//清除中断源
	__HAL_TIM_CLEAR_FLAG(&TIM17_InitStruct, TIM_IT_UPDATE);                   //清除标志位
	 __HAL_TIM_ENABLE_IT(&TIM17_InitStruct, TIM_IT_UPDATE);
	
	HAL_NVIC_SetPriority(TIM17_IRQn,3,1); //抢占优先级为3，子优先级为3
  HAL_NVIC_EnableIRQ(TIM17_IRQn); //使能中断线13
	
//	__HAL_TIM_ENABLE(&TIM17_InitStruct);  //使能
}
void TIM17_IRQHandler(void) 																					//TIME3中断服务函数  需要设定中断优先级  即NVIC配置
{
	if(__HAL_TIM_GET_IT_SOURCE(&TIM17_InitStruct, TIM_IT_UPDATE)!=RESET)				//判断是否发生了更新(溢出)中断
	{
		__HAL_TIM_CLEAR_IT(&TIM17_InitStruct, TIM_IT_UPDATE);											//清除中断源
		__HAL_TIM_CLEAR_FLAG(&TIM17_InitStruct, TIM_IT_UPDATE);                   //清除标志位
		__HAL_TIM_DISABLE(&TIM17_InitStruct);                                      //关闭定时器
		Time_out_flag_485=STOP;                                                 //接收停止，接收完毕，开始分析数据
		MODS_Poll();
	}
}


/*
*********************************************************************************************************
*	函 数 名: MODS_Poll
*	功能说明: 解析数据包. 在主程序中轮流调用。
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void MODS_Poll(void)
{
	uint16_t crc1=0x00;
	uint16_t crc2=0x00;
	if (RX_count_485 < 4)				/* 接收到的数据小于4个字节就认为错误 */
		{	
			Time_out_flag_485=START;
			RX_count_485=0x00;
			return;
		}
	/* 计算CRC校验和 */
	crc1 = CRC16(RX_data, RX_count_485-2);
	crc2=(uint16_t)RX_data[RX_count_485-2]<<8|RX_data[RX_count_485-1];
	//Delay_us(10);
	crc1=crc2;
	if (crc1 !=crc2)
		{
			Time_out_flag_485=START;
			RX_count_485=0x00;
			return;
		}
	/* 分析应用层协议 */
	MODS_AnalyzeApp();	
  RX_count_485=0x00;	
  Time_out_flag_485=START;		
}

/*
*********************************************************************************************************
*	函 数 名: MODS_AnalyzeApp
*	功能说明: 分析应用层协议
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void MODS_AnalyzeApp(void)
{
	switch (RX_data[1])				/* 第2个字节 功能码 */
	{
		case 0x01:							/* 读取线圈状态（此例程用led代替）*/
			MODS_01H();
			break;
		case 0x06:							/* 写单个保存寄存器（此例程改写g_tVar中的参数）*/
			MODS_06H();
			break;
		default:
			break;
	}
	
}

 uint8_t te_j[8]={0};
__IO uint16_t crc_1=0x00;
void Get_crc1(void)
{
	
//# AA 01 09 A0 00 02 CRC1 CRC2   读取输出电压
  te_j[0]=0xAA;
	te_j[1]=0x01;
	te_j[2]=0x09;
	te_j[3]=0xA0;
	te_j[4]=0x00;
	te_j[5]=0x02;
	crc_1=CRC16(te_j,6);

}
uint16_t CRC16 ( uint8_t *arr_buff, uint8_t len)
{
 uint16_t crc=0xFFFF;
 uint16_t i, j;
 for ( j=0; j < len;j++ )
 {
   crc=crc ^*arr_buff++;
   for ( i=0; i<8; i++)
   {
        if(( crc&0x0001) >0){crc=crc>>1;crc=crc^ 0xa001;}
        else crc=crc>>1;
    }
 }
 return crc<<8|crc>>8;
}
extern float    Vout_f;
extern float    Iout_f;
extern float    Vout_f_COM;
 void MODS_01H(void)
{
	uint8_t c=0;
	uint16_t Register_power_board=0x00;
	uint16_t crc_send_data=0x00;
	Register_power_board=(uint16_t)RX_data[2]<<8|RX_data[3];
	TX_data[0]=0xAA;           //地址
	TX_data[1]=0x01;           //功能吗
	TX_data[2]=0x02;           //字节数
	switch(Register_power_board)
	{
	  case Reg_vout:
									TX_data[3]=(uint16_t)(Vout_f_COM*1000.0f)>>8;
									TX_data[4]=(uint16_t)(Vout_f_COM*1000.0f)&0x00FF;
				break;
		case Reg_iout:
									TX_data[3]=(uint16_t)(Iout_f*1000.0f)>>8;
									TX_data[4]=(uint16_t)(Iout_f*1000.0f)&0x00FF;
				break;
		default :
			            TX_data[3]=0x00;
		              TX_data[4]=0x00;
			break;
	}
	crc_send_data=CRC16(TX_data,5);
	TX_data[5]=crc_send_data>>8;
	TX_data[6]=crc_send_data;
	for(c=0;c<7;c++)
	{
		USART2->TDR=TX_data[c];TIM16->CNT=0;while(TIM16->CNT<2000);
	}
}

int16_t Voltage_adj=0;
float Voltage_21V=2369;
extern uint16_t AC_vol;
 void MODS_06H(void)
{
	uint8_t c=0;
	uint16_t Register_power_board;
	uint16_t crc_send_data;
	uint16_t temp_var;
	TX_data[0]=0xAA;            //地址
	TX_data[1]=RX_data[1];   //功能吗
	TX_data[2]=RX_data[2];   //寄存器地址
	TX_data[3]=RX_data[3];   //寄存器地址
	Register_power_board=(uint16_t)RX_data[2]<<8|RX_data[3];
	temp_var=(uint16_t)RX_data[4]<<8|RX_data[5];
	switch(Register_power_board)
	{
	  case Reg_vset:
			            if(temp_var>25000)temp_var=25000;
									if(temp_var<=18000)temp_var=18000; //设定电压必须小于8.0V
		              //Voltage_adj=4096*((temp_var/11)/3300);//0.112837465
				          if(AC_vol<50||Vout_f_COM<10)break;//异常
		              Voltage_adj=Voltage_21V-temp_var*0.112837465f;
									break;
		case Reg_Iset:
									break;
		default :
									break;
	}
	TX_data[4]=0x00;           //字节数
	TX_data[5]=0x01;
	
	crc_send_data=CRC16(TX_data,6);
	TX_data[6]=crc_send_data>>8;
	TX_data[7]=crc_send_data;
	for(c=0;c<8;c++)
	{
		USART2->TDR=TX_data[c];TIM16->CNT=0;while(TIM16->CNT<2000);
	}
}




