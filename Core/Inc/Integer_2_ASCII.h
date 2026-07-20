/*
 * Integer_2_ACSII.h
 *
 *  Created on: Apr 26, 2024
 *      Author: LGKhaw
 */

#ifndef INC_INTEGER_2_ASCII_H_
#define INC_INTEGER_2_ASCII_H_

#include <stdint.h>

uint8_t AsciiBuff[20], AsciiBuff_Rev[20], store1[20], Temp_Store8[40], Parameters8[100];

void HexToASCII_Int(uint16_t *value, uint8_t *Mem_LOC);  // Can Be Use For LCD Display Or Any Device Using Ascii Numbers
void HexToASCII_Long_Old(uint32_t *value);  // Can Be Use For LCD Display Or Any Device Using Ascii Numbers
void HexToASCII_Long(uint32_t value, uint8_t *Mem_LOC);  // Can Be Use For LCD Display Or Any Device Using Ascii Numbers

void Convert_Integer_2_ASCII(unsigned int value);
void LONG_2_ASCII_NO_DOT(uint32_t *value);


unsigned int ADC_MATH_VOLT(unsigned int x);
unsigned int DAC_MATH_VOLT(unsigned int x);
int Convert_ASCII_2_INT(uint8_t value1, uint8_t value2, uint8_t value3, uint8_t value4, uint8_t value5);
// void Convert_Int_2_Bytes(unsigned int x);
void Convert_Int_2_Bytes(unsigned int x);

int Conv_ASCII_2_INT(uint8_t *value);




#endif /* INC_INTEGER_2_ASCII_H_ */
