/*
 * Integer_2_ASCII.c
 *
 *  Created on: Apr 26, 2024
 *      Author: LGKhaw
 */

//#include <stdint.h>
#include "Integer_2_ASCII.h"



//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This Function Is To Convert AscII To Integer And Return The Integer Value
// Example:
// GEN16A=Convert_ASCII_2_INT('1','2','3','4','5');  // '1' Can Be Either From Actual Numeric Or From Register
// The Value Converter Is Placed Into GEN16A . So GEN16A Now Holds The Value Decimal 12345(or 0x3039 Hex)
// Note: Value Numeric String Should Not Be More Than
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

int Convert_ASCII_2_INT(uint8_t value1, uint8_t value2, uint8_t value3, uint8_t value4, uint8_t value5)
{
uint8_t a1, b1, c1, d1, e1;
uint16_t  conv_reg1, conv_reg2, conv_reg3, conv_reg4, conv_reg5, total_reg;

total_reg=conv_reg1=conv_reg2=conv_reg3=conv_reg4=conv_reg5=0;

a1=b1=c1=d1=e1=0;

a1=value1-'0'; // 10,000
b1=value2-'0'; // 1,000
c1=value3-'0'; // 100
d1=value4-'0'; // 10
e1=value5-'0'; // 1


conv_reg1=a1;
conv_reg1=conv_reg1*10000;
conv_reg2=b1;
conv_reg2=conv_reg2*1000;
conv_reg3=c1;
conv_reg3=conv_reg3*100;
conv_reg4=d1;
conv_reg4=conv_reg4*10;
conv_reg5=e1;
conv_reg5=conv_reg5;


total_reg=conv_reg1+conv_reg2+conv_reg3+conv_reg4+conv_reg5;

return(total_reg);
}

//--------------------------------------------------------------------------------------------------------------------
//  Convert 5 Bytes Of Memory Locations(ASCII NUMERIC) Data To 16Bit Data Value
//  uint8_t VALUE1[5] = {'5', '4', '3', '2', '1'};
//  Gen_Mem16[0]=Conv_ASCII_2_INT(VALUE1);
//
//  Gen_Mem16[0] Value Will Become 0xD431
//--------------------------------------------------------------------------------------------------------------------

int Conv_ASCII_2_INT(uint8_t *value)
{
uint8_t a1, b1, c1, d1, e1;
uint16_t  conv_reg1, conv_reg2, conv_reg3, conv_reg4, conv_reg5, total_reg;

total_reg=conv_reg1=conv_reg2=conv_reg3=conv_reg4=conv_reg5=0;

a1=b1=c1=d1=e1=0;

a1=*value-'0'; // 10,000
b1=*(value+1)-'0'; // 1,000
c1=*(value+2)-'0'; // 100
d1=*(value+3)-'0'; // 10
e1=*(value+4)-'0'; // 1


conv_reg1=a1;
conv_reg1=conv_reg1*10000;
conv_reg2=b1;
conv_reg2=conv_reg2*1000;
conv_reg3=c1;
conv_reg3=conv_reg3*100;
conv_reg4=d1;
conv_reg4=conv_reg4*10;
conv_reg5=e1;
conv_reg5=conv_reg5;


total_reg=conv_reg1+conv_reg2+conv_reg3+conv_reg4+conv_reg5;

return(total_reg);
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This Function Split An Integer To 2bytes
// Example:
// Convert_Int_2_Bytes(GEN16A);  // GEN16A Can Be Replace With Any Register
// The 2 Bytes Are Save In AsciiBuff[0] (Hi Byte)  And AsciiBuff[1] (Lo Byte)
// If End User Wish To Use Own Register, Just Replace The Desired Register To Replace AsciiBuff[].
// General Register Used Is 'uint8_t AsciiBuff' And Placed In maih.h
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void Convert_Int_2_Bytes(unsigned int x)  // SPLIT 1 Word to 2 Byte. Send Thru UART1 . Ok
{
  uint8_t aa[2];
  uint16_t value1, value2;

  value1=value2=x;

  aa[1]=value1 & 0x00ff;
  value2=value2 & 0xff00;
  aa[0]=value2 / 0x100;

  AsciiBuff[1]=aa[1];  // Transfer For Global Use
  AsciiBuff[0]=aa[0];  // Transfer For Globel Use

//  HAL_UART_Transmit(&huart1,  (uint8_t *) AsciiBuff, 2,0xFFFF);

}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This Function Converts An Integer To ASCII With Decimal Points.
// Example:
// Convert_Integer_2_ASCII(0xffff);
// Will Convert The Integer To 5 Digit Numbers In Ascii with 3 Decimal Points At Current.
// store1[i] = '.'; --i;  // Can Change Decimal Point By Replacing 'store1' at Different Order
// General Register Used Is 'uint8_t store1' And Placed In maih.h
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void Convert_Integer_2_ASCII(unsigned int value)
{


unsigned int regx;

unsigned char i; //, store2[6]; Put at main.c program


regx=value;

i = 5;

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;                             // Lo

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;

store1[i] = '.'; --i;  // Can Change Decimal Point By Replace at Different Order In 'store1'

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;

store1[i] = (regx % 10) + '0';   // Hi
regx /= 10;

if(store1[i] == '0') { store1[i] = 0x20; }

}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Convert 12bits Data Bits To Integer Value. Value 3300 Represent 3.3Volts
// After Data Convertion, It Can Be Use For Display Or Output To RS232 Using Function
// Example:
// REG16A=ADC_MATH_VOLT(adc_value);   // Read From 12bit ADC
// Convert_Integer_2_ASCII(REG16A);   // This Will Convert Integer Into AscII at 'store1' Register
//  HAL_UART_Transmit(&huart1,  (uint8_t *) store1, 6,0xFFFF);  // Transmit Read Data In AscII
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
unsigned int ADC_MATH_VOLT(unsigned int x)
{
	unsigned long a;
	unsigned int b=0;

	a= (x*3300)/4095;  // 4095=12Bit 3.3V
	b=b+a;

	return(b);
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This Function Sends 12bit Data To DAC   0x0000=0V    0x0FFF=3.3V
// Example:
// DAC_MATH_VOLT(250); Will Send 2.5V To 12bit DAC For DAC Reference Of 3.3V
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
unsigned int DAC_MATH_VOLT(unsigned int x)
{
	unsigned long a;

    if(x<330)   { a= (x*100000)/8100; } // 3.3V=4094   ( 1 Bit = 0.00085V )   // Now a= (x*100000)/8100; Good
    else        { a=4095; }

	return(a);
}


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This Function Will Convert Integer To Ascii With No Decimal Point
// Example:
// INT_2_ASCII_NO_DOT(0x0FFF);  Will Store Ascii Numbers In Register 'store1'
// HAL_UART_Transmit(&huart1,  (uint8_t *) store1, 5,0xFFFF);  // Transmit 5 'store1' Register
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void INT_2_ASCII_NO_DOT(unsigned int value)
{


uint8_t regx;

uint8_t i; //, store2[6]; Put at main.c program


regx=value;

i = 4;

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;                             // Lo

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;
regx /= 10;

store1[i] = (regx % 10) + '0';   // Hi
regx /= 10;


}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Convert LONG(32bit) To Ascii. Store The Converted Ascii Data In 'store1' Register. 0xffffffff= 4294967295
// Example:
// LONG_2_ASCII_NO_DOT(0xffffffff);  32bit Data Will Be Converted To Ascii In 'store1' register.
// HAL_UART_Transmit(&huart1,  (uint8_t *) store1, 10,0xFFFF);   Will Transmit 4294967295. 10bytes
// General Register Used Is 'uint8_t store1' And Placed In maih.h
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void LONG_2_ASCII_NO_DOT(uint32_t *value)
{

uint32_t regx;

unsigned char i; //, store2[6]; Put at main.c program


regx=*value;

i = 10;  // 32Bits

store1[i] = (regx % 10) + '0'; --i;  // 10
regx /= 10;      // Lo

store1[i] = (regx % 10) + '0'; --i;  // 9
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 8
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 7
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 6
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 5
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 4
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 3
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 2
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 1
regx /= 10;

store1[i] = (regx % 10) + '0'; --i;  // 0
regx /= 10;


}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// One Byte Memory(*value) Location To Convert. Then Save Converted 5 Bytes ASCII Into Memory(*Mem_LOC) Locations.
//
//
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void HexToASCII_Int(uint16_t *value, uint8_t *Mem_LOC)
{
	uint16_t value1;

	value1=*value;

	*Mem_LOC = value1/10000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/1000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/100%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/10%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1%10 + 0x30; // 0;
	++Mem_LOC;
//	AsciiBuff[5] = 0x0A; // 0;
}

void HexToASCII_Long(uint32_t value, uint8_t *Mem_LOC)
{
	uint32_t value1;

	value1=value;

	*Mem_LOC = value1/1000000000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/100000000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/10000000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/1000000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/100000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/10000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/1000%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/100%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1/10%10 + 0x30;
	++Mem_LOC;
	*Mem_LOC = value1%10 + 0x30; // 0;
	++Mem_LOC;

}






// unsigned long value= 4294967295
void HexToASCII_Long_Old(uint32_t *value)
{
	uint32_t value1;

	value1=*value;

	/*
	AsciiBuff[0] = value/10000000000%10 + 0x30;
	AsciiBuff[1] = value/1000000000%10 + 0x30;
	AsciiBuff[2] = value/100000000%10 + 0x30;
	AsciiBuff[3] = value/10000000%10 + 0x30;
	AsciiBuff[4] = value/1000000%10 + 0x30;
	AsciiBuff[5] = value/100000%10 + 0x30;
	AsciiBuff[6] = value/10000%10 + 0x30;
	AsciiBuff[7] = value/1000%10 + 0x30;
	AsciiBuff[8] = value/100%10 + 0x30;
	AsciiBuff[9] = value/10%10 + 0x30;
	AsciiBuff[10] = value%10 + 0x30; // 0;
	AsciiBuff[11] = 0x0A; // 0;
	*/

	AsciiBuff[0] = value1/1000000000%10 + 0x30;
	AsciiBuff[1] = value1/100000000%10 + 0x30;
	AsciiBuff[2] = value1/10000000%10 + 0x30;
	AsciiBuff[3] = value1/1000000%10 + 0x30;
	AsciiBuff[4] = value1/100000%10 + 0x30;
	AsciiBuff[5] = value1/10000%10 + 0x30;
	AsciiBuff[6] = value1/1000%10 + 0x30;
	AsciiBuff[7] = value1/100%10 + 0x30;
	AsciiBuff[8] = value1/10%10 + 0x30;
	AsciiBuff[9] = value1%10 + 0x30; // 0;
	AsciiBuff[10] = 0x0A; // 0;

	AsciiBuff_Rev[0] = AsciiBuff[0];
	AsciiBuff_Rev[1] = AsciiBuff[1];
	AsciiBuff_Rev[2] = AsciiBuff[2];
	AsciiBuff_Rev[3] = AsciiBuff[3];
	AsciiBuff_Rev[4] = AsciiBuff[4];
	AsciiBuff_Rev[5] = AsciiBuff[5];
	AsciiBuff_Rev[6] = AsciiBuff[6];
	AsciiBuff_Rev[7] = AsciiBuff[7];
	AsciiBuff_Rev[8] = AsciiBuff[8];
	AsciiBuff_Rev[9] = AsciiBuff[9];


	AsciiBuff_Rev[10] = 0x0A;

}


