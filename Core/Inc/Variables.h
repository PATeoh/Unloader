/*
 * Variables.h
 *
 *  Created on: Jan 29, 2024
 *      Author: Joshua
 */

#ifndef INC_VARIABLES_H_
#define INC_VARIABLES_H_

#include <stdint.h>

#define  TIMER0     TIMER[0]
#define  TIMER1     TIMER[1]
#define  TIMER2     TIMER[2]
#define  TIMER3     TIMER[3]
#define  TIMER4     TIMER[4]
#define  TIMER5     TIMER[5]
#define  TIMER6     TIMER[6]
#define  TIMER7     TIMER[7]
#define  TIMER8     TIMER[8]
#define  TIMER9     TIMER[9]
#define  TIMER10    TIMER[10]


//************************* AGV Conveyor Flags *********************************************************
// IF AGV RECEIVE COMMAND MUST REPLY AGV_OK_Flag

uint8_t AUTO_RUN;

// Received Flags From AGV
uint8_t MCU_RDY1_Flag, MCU_RDY2_Flag;  // Sent Flag To InDication Ready Command Is Sent. Unloader Side
uint8_t AGV_Send_Fail1_Flag, AGV_Send_Fail2_Flag;
uint8_t AGV_Send_Pass1_Flag, AGV_Send_Pass2_Flag;
uint8_t AGV_Send_Error1_Flag, AGV_Send_Error2_Flag;
uint8_t AGV_Send_Reset1_Flag, AGV_Send_Reset2_Flag;
uint8_t AGV_Send_Call1_Flag, AGV_Send_Call2_Flag;
uint8_t AGV_Send_Give1_Flag, AGV_Send_Give2_Flag;
uint8_t AGV_Send_Take1_Flag, AGV_Send_Take2_Flag;
uint8_t AGV_Send_Buzz1_Flag, AGV_Send_Buzz2_Flag;
uint8_t AGV_Send_Error1_Flg, AGV_Send_Error2_Flg;
uint8_t AGV_Send_EStp1_Flg, AGV_Send_EStp2_Flg;
uint8_t AGV_Send_RDY1_Flag, AGV_Send_RDY2_Flag;
uint8_t AGV_Send_ABORT1_Flag, AGV_Send_ABORT2_Flag;
uint8_t AGV_Send_SCAN1_Flag, AGV_Send_SCAN2_Flag;

uint8_t AGV_Send_RDSEN_Flg;  // Slave Board Only
uint8_t AGV_SENSOR_VALUE[4];


// Send Flags To AGV
uint8_t MCU_Send_RDY1_Flag, MCU_Send_RDY2_Flag;  // Sent Flag To InDication Ready Command Is Sent. Unloader Side
uint8_t MCU_Send_Fail1_Flag, MCU_Send_Fail2_Flag;
uint8_t MCU_Send_Pass1_Flag, MCU_Send_Pass2_Flag;
uint8_t MCU_Send_Error1_Flag, MCU_Send_Error2_Flag;
uint8_t MCU_Send_Reset1_Flag, MCU_Send_Reset2_Flag;
uint8_t MCU_Send_Call1_Flag, MCU_Send_Call2_Flag;
uint8_t MCU_Send_Give1_Flag, MCU_Send_Give2_Flag;
uint8_t MCU_Send_Take1_Flag, MCU_Send_Take2_Flag;
uint8_t MCU_Send_Buzz1_Flag, MCU_Send_Buzz2_Flag;
uint8_t MCU_Send_Error1_Flag, MCU_Send_Error2_Flag;
uint8_t MCU_Send_EStp1_Flag, MCU_Send_EStp2_Flag;
uint8_t MCU_Send_Abort1_Flag, MCU_Send_Abort2_Flag;
uint8_t MCU_Send_Done1_Flag, MCU_Send_Done2_Flag;
uint8_t MCU_Send_Scan1_Flag, MCU_Send_Scan2_Flag;

//************************* Scanner Flags *********************************************************


uint8_t Scanner1_Flag, Scanner2_Flag;
uint8_t Scan1_Rcv_Flg, Scan2_Rcv_Flg;
uint16_t Scanner1_Rcv_Cntr, Scanner2_Rcv_Cntr;

uint8_t Buzzer;

uint8_t MR[100], R[200];

uint8_t S_X0, S_X1, S_X2,  S_X3,  S_X4,  S_X5,  S_X6,  S_X7;
uint8_t S_X8, S_X9, S_X10, S_X11, S_X12, S_X13, S_X14, S_X15;

uint8_t Slave_Sen_Data8[2];
uint16_t Slave_Sen_Data16[2];

//uint8_t TEMP8A, TEMP8B;

//********************************************************************************************************

uint8_t TEMP8A, TEMP8B;

uint32_t Reg_Systick;
uint32_t TIMER[100];

uint16_t TIM[30];

uint16_t T4_Count;   // Used In stm32F4xx_it.c
uint16_t Count1, Count2, Count3, Count4;
uint16_t Gen_Mem16[20];
uint16_t GEN_MEM16A[1], GEN_MEM16B[1], GEN_MEM16C[1], GEN_MEM16D[1];

uint8_t MCU_ID;
uint8_t Gen_Mem1[30], Gen_Mem2[30], Gen_Mem3[30], Temp_Mem[512], TEST[20];

char TEST1[20];  // Signed Integer

uint32_t Gen_Mem32[20];

uint8_t TEST8A_MEM, TEST8B_MEM, TEST8C_MEM;
uint16_t TEST16A_MEM, TEST16B_MEM, TEST16C_MEM, TEST16D_MEM, TEST16E_MEM;
uint8_t Temperature_Reading[6];

uint32_t state1, state2, counter32A, counter32B;


uint32_t status1, status2, status3;
uint32_t status4, status5, status6;




// SERIAL VARIABLES
//********************************************************************************************************************
uint8_t Check_Uart_Flg[10];  // Checksum Flag.
uint8_t Com1_Buffer[1024], Com2_Buffer[1024], Com3_Buffer[1024], Com4_Buffer[1024], Com6_Buffer[1024];
uint8_t Com1_Data[1024], Com2_Data[1024], Com3_Data[1024], Com4_Data[1024], Com6_Data[1024];
uint16_t Com1_ByteCnt, Com2_ByteCnt, Com3_ByteCnt, Com4_ByteCnt, Com6_ByteCnt;
uint16_t Com1_Rcv_Counter, Com2_Rcv_Counter, Com3_Rcv_Counter, Com4_Rcv_Counter, Com6_Rcv_Counter;
uint8_t Com1_Timer, Com2_Timer, Com3_Timer, Com4_Timer, Com6_Timer;
uint8_t Com1_Flag, Com2_Flag, Com3_Flag,Com4_Flag,  Com6_Flag;
uint8_t Com1_Trans, Com2_Trans, Com3_Trans, Com4_Trans, Com6_Trans;
uint16_t Echo_Temp16[10], Calculated_CRC_Checksum[6], Received_CRC_Checksum[6];

// For Com1
uint8_t Com1_DMA_Flag;
uint16_t Com1_DMA_Counter, Com1_Cnt;
uint16_t Tx1_Counter, Tx1_Gen;
uint8_t Tx1_Data[4096], Tx1_Modbus_Flag;

// For Com2
uint8_t Com2_DMA_Flag;
uint16_t Com2_DMA_Counter, Com2_Cnt;
uint16_t Tx2_Counter, Tx2_Gen;
uint8_t Tx2_Data[4096], Tx2_Modbus_Flag;

// For Com2
uint8_t Com3_DMA_Flag;
uint16_t Com3_DMA_Counter, Com3_Cnt;
uint16_t Tx3_Counter, Tx3_Gen;
uint8_t Tx3_Data[4096], Tx3_Modbus_Flag;
uint8_t TxD_3Buf[1024];


// For Com6
uint8_t Com6_DMA_Flag;
uint16_t Com6_DMA_Counter, Com6_Cnt;
uint16_t Tx6_Counter, Tx6_Gen;
uint8_t Tx6_Data[4096], Tx6_Modbus_Flag;

uint8_t COM1_Wr_EEP00, COM3_Wr_EEP00;

//******************************************************************************************************************



#endif /* INC_VARIABLES_H_ */
