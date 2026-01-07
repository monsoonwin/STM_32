/****************************************************************************************
  * @file    main.c
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
#include "main.h"
#include "common.h"
float    Vout_f=0.0f;
float    Iout_f=0.0f;
float    Vout_f_add=0.0f;
float    Vout_f_COM=0.0f;
extern uint16_t  ADC_RESULT[2];
extern uint16_t AC_vol;
int main(void)
{
	uint16_t m=0;
  Initial_prepheral_();//底层寄存器配置
  while(1)
	{
		for(m=0;m<2000;m++)
		{
			Delay_us(50);
			Vout_f=((ADC_RESULT[0]*3300)>>12)*0.011f;//R93/R94+1=10+1;    //mV转V
			Iout_f=((ADC_RESULT[1]*3300)>>12)*0.0102f;  //R86/R87=19.6078431，采样电阻5m欧
			
			Vout_f_add+=Vout_f;//累加
		}
		Vout_f=Vout_f_add*0.0005f;//求平均
		Vout_f_add=0;
		Vout_f_COM=Vout_f;
	  DISPLAY_Voltage(AC_vol,Vout_f);//显示
		
	}
}
