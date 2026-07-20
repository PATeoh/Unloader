/*
 * Memory.h
 *
 *  Created on: Jan 29, 2024
 *      Author: Joshua
 */

#ifndef INC_MEMORY_H_
#define INC_MEMORY_H_

#include <stdint.h>

uint8_t Mem_Compare_Byte(uint8_t *mem1, uint8_t *mem2, uint8_t count);
void ClearMem(uint8_t *mem, uint8_t);

void MOVE_Word_MemToMem(uint16_t *Mem1_Loc, uint16_t Mem1_Offset_Loc, uint16_t *Mem2_Loc, uint16_t Mem2_Offset_Loc, uint16_t count);
void MOVE_Byte_MemToMem(uint8_t *Mem1_Loc, uint8_t *Mem2_Loc, uint16_t count);

uint8_t Mem_Compare_Word(uint16_t *mem1, uint16_t *mem2, uint8_t count);

void Convert_Mem_TwoBytes_To_OneWord(uint8_t *Mem8_Loc, uint16_t *Mem16_Loc, uint16_t cntr);

void Conv16bits_To_8bits(uint16_t *mem16t_loc, uint8_t *mem8t_loc, uint16_t CNTR);
void OneWord_To_TwoBytes(uint16_t *x, uint8_t *y, uint16_t *count);
void Long_To_FourBytes(uint32_t *x, uint8_t *y, uint8_t count);
void Convert_Mem_FourBytes_To_Long(uint8_t *Mem8_Loc, uint32_t *Mem32_Loc,  uint16_t cntr);
void MOVE_Long_MemToMem(uint32_t *Mem1_Loc, uint32_t *Mem2_Loc, uint16_t count);

#endif /* INC_MEMORY_H_ */
