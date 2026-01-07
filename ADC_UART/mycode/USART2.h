/****************************************************************************************
  * @file    USART2.h
  * @author  尖叫的变压器
  * @version V1.0.0
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/



#ifndef __USART2_H_
#define __USART2_H_

#include "common.h"
void Iint_TIM17(void); 
void USART2_INT(void);
void MODS_Poll(void);
void MODS_AnalyzeApp(void);
void Get_crc1(void);
uint16_t CRC16 ( uint8_t *arr_buff, uint8_t len);
void MODS_01H(void);
void MODS_06H(void);
	 

/******************************************************


寄存器定义


*/

/******************************************************                                 设定输出电压
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出电压值
# AA 06 01 02 2E E0 CRC1 CRC2   设定输出电压12000mV(0x2EE0)
# 从机返回
# AA 06 01 02 00 01 CRC1 CRC2   返回指令
*/
#define Reg_Vset_Hbyte         			0x01   		 //设定输出电压    高字节
#define Reg_Vset_Lbyte         			0x02  		 //设定输出电压    低字节
#define Reg_vset                    0x0102




/******************************************************                                 设定输出电流
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出电流值
# AA 06 03 04 13 88 CRC1 CRC2   设定输出电流5000mA(0x1388)
# AA 06 03 04 00 01 CRC1 CRC2   返回指令
*/
#define Reg_Iset_Hbyte         			0x03   		 //设定输出电流    高字节
#define Reg_Iset_Lbyte         			0x04       //设定输出电流    低字节
#define Reg_Iset                    0x0304


/******************************************************                                  读输出电压
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取输出电压值
# AA 01 09 A0 00 02 CRC1 CRC2   读取输出电压
# 从机返回
# AA 01 02 2E E0 CRC1 CRC2   当前电压值：12000mV
*/
#define Reg_vout_Hbyte  						0x09       //读取输出电压    高字节
#define Reg_vout_Lbyte  						0xA0       //读取输出电压    低字节  
#define Reg_vout                    0x09A0




/******************************************************                                  读输出电流
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读输出电流值
# AA 01 A1 A2 00 02 CRC1 CRC2   读取输出电流
# 从机返回
# AA 01 02 13 88 CRC1 CRC2    当前电流值5000mA
*/
#define Reg_iout_Hbyte  						0xA1       //读取输出电流    高字节
#define Reg_iout_Lbyte  						0xA2       //读取输出电流    低字节
#define Reg_iout                    0xA1A2

#endif

