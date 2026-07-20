/*
 * Commands.h
 *
 *  Created on: Jan 29, 2024
 *      Author: Joshua
 */

#ifndef INC_COMMANDS_H_
#define INC_COMMANDS_H_

#include <stdint.h>
#include "Com_Serial.h"
#include "Memory.h"
#include "Integer_2_ASCII.h"


void READ_SLAVE_INPUT();
void Check_Flags_To_Trigger_SlaveIO();
void TEST_FLOW();
void TEST_FLOW_2();
void TRIGGER_R();
void READ_SENSORS_SLAVE_BOARD();


#endif /* INC_COMMANDS_H_ */
