/*
 * Memory.c
 *
 *  Created on: Jan 29, 2024
 *      Author: Joshua
 */

#include <stdint.h>



//-----------------------------------------------------------------------------------------------------------------------------------
// Transfer From Memory To Memory. 32Bits DATA. Maximum Quantity Can Be Transfered Is 16Bits
// Example:
// MOVE_Word_MemToMem(MEMORY3, MEM_WORD_TEMP, 3);  MEMORY3 Location + Offset, MEM_WORD_TEMP + Offset, Number Of Memory To Move
// Offset Memory Location, MOVE_Word_MemToMem(MEMORY3+2, MEM_WORD_TEMP+5, 3);
// MEMORY3+2 Means Start memory Location is MEMORY3[2], +5 Means Start memory Location is MEM_WORD_TEMP[5]
// 'count' is how many double words to move
//------------------------------------------------------------------------------------------------------------------------------------

void MOVE_Long_MemToMem(uint32_t *Mem1_Loc, uint32_t *Mem2_Loc, uint16_t count)
{
uint16_t cntr, i;

cntr=count;

    for(i=0; i<cntr; ++i)
    	{
           *Mem2_Loc=*Mem1_Loc;
           ++Mem1_Loc;
           ++Mem2_Loc;
        }
}



//-----------------------------------------------------------------------------------------------------------------------------------
// Transfer From Memory To Memory. 16Bits DATA. Maximum Quantity Can Be Transfered Is 16Bits
// Example:
// MOVE_Word_MemToMem(MEMORY3, 1, MEM_WORD_TEMP, 0, 3);  MEMORY3 Location + Offset, MEM_WORD_TEMP + Offset, Number Of Memory To Move
//
//------------------------------------------------------------------------------------------------------------------------------------

void MOVE_Word_MemToMem(uint16_t *Mem1_Loc, uint16_t *Mem2_Loc, uint16_t count)
{
uint16_t cntr, i;

cntr=count;

Mem1_Loc= Mem1_Loc;
Mem2_Loc= Mem2_Loc;


    for(i=0; i<cntr; ++i)
    	{
           *Mem2_Loc=*Mem1_Loc;
           ++Mem1_Loc;
           ++Mem2_Loc;
        }
}

//-----------------------------------------------------------------------------------------------------------------------------------
// Transfer From Memory To Memory. 8Bits DATA. Maximum Quantity Can Be Transfered Is 16Bits
// Example:
// MOVE_Word_MemToMem(MEMORY3, MEM_WORD_TEMP, 3);  MEMORY3 Location, MEM_WORD_TEMP, Number Of Memory To Move
//
//------------------------------------------------------------------------------------------------------------------------------------

void MOVE_Byte_MemToMem(uint8_t *Mem1_Loc, uint8_t *Mem2_Loc, uint16_t count)
{
uint8_t cntr, i;

cntr=count;

Mem1_Loc= Mem1_Loc;
Mem2_Loc= Mem2_Loc;


    for(i=0; i<cntr; ++i)
    	{
           *Mem2_Loc=*Mem1_Loc;
           ++Mem1_Loc;
           ++Mem2_Loc;
        }
}


//-----------------------------------------------------------------------------------------------------------------------------------
// Example:    BYTE
// Flag=Mem_Compare_Byte(MEMORY1, MEMORY2, 3);  MEMORY1 Location, MEMORY2, Number Of Memory To Compare
// Flag=1  Compare Same
//------------------------------------------------------------------------------------------------------------------------------------

uint8_t Mem_Compare_Byte(uint8_t *mem1, uint8_t *mem2, uint8_t count)
{
	uint8_t value;
	uint8_t Flag;
	Flag=1;

	value=count;

	while(value)
	{
		if(*mem1 == *mem2)
		{
			mem1++;
			mem2++;
			--value;

		}

		else { Flag=0; break; }

	}

	return(Flag);
}


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Compare 2 Word Memory Content.
// Example:
//
// uint16_t Memory1[]={0x1111,0x2222,0x3333, 0xffff};
// uint16_t Memory2[]={0x1111,0x2222,0x3333, 0xffff};
//
// GEN16A=Mem_Compare_Word(Memory1, Memory2, 4);   4 Is The Number Of Memory Locations To Be Compared
// if(GEN16A==1) { PF6_LO;}   If Return Value is '1', Means Register Compared Is The Same
// else  { PF6_HI; }          If Return Value Is '0', Means Register Compared Is Different
//
// Note: It Is The Duty Of User To Reset The Flag
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

uint8_t Mem_Compare_Word(uint16_t *mem1, uint16_t *mem2, uint8_t count)
{
	uint8_t value;
	uint8_t Flag;
	Flag=1;

	value=count;

	while(value)
	{
		if(*mem1 == *mem2)
		{
			mem1++;
			mem2++;
			--value;

		}

		else { Flag=0; break; }

	}

	return(Flag);
}

//------------------------------------------------------------------------------------------------------------------------------
// Example: Conv16_8A(value, bytes, 2);   value[] is 16bits data in memory location to read from
//                                        'bytes' is 8bits memory location to store the 2 bytes converted data
//                                        '2' is number of 16bits data to be converted.
// Note: Cannot Use RAW 16bits number. If need to, Fill the RAW 16bits number into memory locations.
//------------------------------------------------------------------------------------------------------------------------------
void Conv16bits_To_8bits(uint16_t *mem16t_loc, uint8_t *mem8t_loc, uint16_t CNTR)
{
unsigned int k;

for(k=0; k<CNTR; ++k)
    {
    *mem8t_loc = *mem16t_loc >> 8;       // high byte Value Not Change
    //Send1(*mem8t_loc);
    ++mem8t_loc;
    *mem8t_loc = *mem16t_loc & 0x00FF;   // low byte
    //Send1(*mem8t_loc);
    ++mem8t_loc;
    ++mem16t_loc;
    }

}

//----------------------------------------------------------------------------------------------------------------
//  OneWord_To_TwoBytes - One 16bit-> Two 8 bytes. 'count' is number of 16bits location to convert.
//  Example: OneWord_To_TwoBytes(Memory16, Byte_Return, 2);
//  If count=2.  1st  Memory16[0]  value = 0x1234   Byte_Return[0]=0x12(Hi)    Lo_Byte_Return[1]=0x34(Lo)
//               2nd  Memory16[1]  value = 0x5678   Byte_Return[3]=0x12(Hi)    Lo_Byte_Return[4]=0x34(Lo)
//
//-----------------------------------------------------------------------------------------------------------------
void OneWord_To_TwoBytes(uint16_t *x, uint8_t *y, uint16_t *count)    // 16bit value=0x1234  Hi_Byte_Return=0x12, Lo_Byte_Return=0x34
{
	uint16_t value1, value2, i;

    for(i=0; i<*count; ++i)
     	{
          value1=value2=*x;

          value2=(value2 & 0xff00) /0x100;
          *y=value2;   // At main.h   General Use
          ++y;

          *y=value1 & 0x00ff;  // At main.h   General Use
          ++y;

          ++x;   // Increment 16bit Memory Location
     	}

}

//------------------------------------------------------------------------------------------------------------------------
//  Convert Four 8bits Memory Locations And Store As Two 16bits In Memory Location Pointed.
//  Example:  Memory8[0] value=(0x12)Hi, Memory8[1] value=(0x34)Lo, Memory8[2] value=(0x56)Hi, Memory8[3] value=(0x78)Lo
//            16bit MEMORY16[0], MEMORY16[1]
//  Convert_Mem_TwoBytes_To_OneWord(MEMORY16, Memory8, 2);  Value 2 = Counter
//  Example: After execution
//             MEMORY16[0]=0x1234
//             MEMORY16[1]=0x5678
//             Memory8[0]=0x12 (Hi Byte)
//             Memory8[1]=0x34 (Lo Byte)
//             Memory8[3]=0x56 (Hi Byte)
//             Memory8[4]=0x78 (Lo Byte)
//
//  Note: To Offset read or save Location Convert_Mem_TwoBytes_To_OneWord(MEMORY16+2, Memory8+10, 2);
//
//------------------------------------------------------------------------------------------------------------------------

void Convert_Mem_TwoBytes_To_OneWord(uint8_t *Mem8_Loc, uint16_t *Mem16_Loc,  uint16_t cntr)
{

	uint16_t value1, value2;
	uint16_t i;

    for(i=0; i<cntr; ++i)
    	{
           value1=*Mem8_Loc;   // Hi Byte  Even Always Hi Byte
           value1=value1 * 0x100;
		   ++Mem8_Loc;

           value2=*Mem8_Loc;   // Lo Byte  Odd Always Lo Byte
		   value2=value2+value1;
		   ++Mem8_Loc;

           *Mem16_Loc=value2;
		   ++Mem16_Loc;

        }

}


//----------------------------------------------------------------------------------------------------------------
//  Long_To_TwoBytes - One 32bit-> Four 8 bytes. 'count' is number of 16bits location to convert.
//  Example: OneWord_To_TwoBytes(Memory16, Byte, 2);
//  If count=1.  1st  Memory16[0]  value = 0x12345678
//  Byte[0]=0x12(Hi) ,  Byte[1]=0x34 ,  Byte[2]=0x56 ,  Byte[3]=0x34(Lo)
//-----------------------------------------------------------------------------------------------------------------
void Long_To_FourBytes(uint32_t *x, uint8_t *y, uint8_t count)
{
	uint32_t value1, value2, value3, value4, i;

    for(i=0; i<count; ++i)
     	{
          value1=value2=value3=value4=*x;

          value4=(value4 & 0xff000000) /0x1000000;
          *y=value4;   // At main.h   General Use
          ++y;

          value3=(value3 & 0x00ff0000) /0x10000;
          *y=value3;   // At main.h   General Use
          ++y;

          value2=(value2 & 0x0000ff00) /0x100;
          *y=value2;   // At main.h   General Use
          ++y;

          *y=value1 & 0x00ff;  // At main.h   General Use
          ++y;

          ++x;   // Increment 16bit Memory Location
     	}

}

//------------------------------------------------------------------------------------------------------------------------
//  Convert 32bits Memory Location Data And Store Into Two 8bits Memory Location
//  Example:  Memory8[0] value=(0x12)Hi, Memory8[1] value=(0x34), Memory8[2] value=(0x56), Memory8[3] value=(0x78)Lo
//            32bit MEMORY32[0]
//  Convert_Mem_FourBytes_To_Long(Memory8, MEMORY32, 1);
//  Example: After execution
//             Memory8[0]=0x12 (Hi Byte)
//             Memory8[1]=0x34 (Mid1 Byte)
//             Memory8[3]=0x56 (Mid2 Byte)
//             Memory8[4]=0x78 (Lo Byte)
//             MEMORY32[0]=0x12345678
//
//  Note: To Offset read or save Location Convert_Mem_TwoBytes_To_OneWord(MEMORY16+2, Memory8+10, 2);
//
//------------------------------------------------------------------------------------------------------------------------

void Convert_Mem_FourBytes_To_Long(uint8_t *Mem8_Loc, uint32_t *Mem32_Loc,  uint16_t cntr)
{

	uint32_t value1, value2, value3, value4;
	uint16_t i;

	value1=value2=value3=value4=0;

    for(i=0; i<cntr; ++i)
    	{

           value1=*Mem8_Loc;   // Hi Byte  Even Always Hi Byte
           value1=value1 * 0x1000000;
		   ++Mem8_Loc;

           value2=*Mem8_Loc;
           value2=value2 * 0x10000;
		   ++Mem8_Loc;

           value3=*Mem8_Loc;
		   value3=value3 * 0x100;
		   ++Mem8_Loc;

		   value4=*Mem8_Loc;   // Lo Byte  Odd Always Lo Byte
   		   ++Mem8_Loc;

           *Mem32_Loc=value1+value2+value3+value4;
		   ++Mem32_Loc;

        }

}










void ClearMem(uint8_t *mem, uint8_t Bytes)
{
	uint8_t value;
	value=Bytes;

	while(value)
	{
		*mem=0;
		 mem++;
		 --value;
	}
}
