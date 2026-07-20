/*
 * Com_Serial.c
 *
 *  Created on: Aug 6, 2025
 *      Author: LGKhaw\
 *      Borch Temperature Project
 */

#include "stdio.h"
#include "stm32f4xx_hal.h"
#include "Memory.h"
#include "Variables.h"
#include "PORT_MACRO.h"
//#include "Commands.h"


extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart6;

extern uint8_t Com1_Buffer[1024], Com2_Buffer[1024], Com3_Buffer[1024], Com4_Buffer[1024], Com6_Buffer[1024];
extern uint16_t Com1_ByteCnt, Com2_ByteCnt, Com3_ByteCnt, Com4_ByteCnt, Com6_ByteCnt;
extern uint8_t Com1_Flag, Com2_Flag, Com3_Flag,Com4_Flag,  Com6_Flag;
extern uint8_t Com1_Trans, Com2_Trans, Com3_Trans, Com4_Trans, Com6_Trans;

extern uint8_t Tx1_Flag, Tx2_Flag, Tx3_Flag, Tx4_Flag, Tx6_Flag;
extern uint8_t Rx1_Flag, Rx2_Flag, Rx3_Flag, Rx4_Flag, Rx6_Flag;

uint8_t flag, take_flag, pass_flag;
uint8_t s1_on, s2_on, s3_on, s4_on, s5_on;
uint8_t v1_on, v2_on, v3_on, v4_on = 1;
uint8_t s6_on = 1;
uint8_t start_scan, scan1_stop, scan2_stop = 0;
uint8_t AGVMODE = 0;

//uint8_t Rd_Temp1[8] = {"RD_TEMP1"};
//uint8_t Scanner1[8] = {"SCANNER1"};
//uint8_t Rd_Temp1[8] = {"RD_TEMP1"};
//uint8_t Scanner1[8] = {"SCANNER1"};

//uint8_t CALL_AGV[4] = {"CALL"};

#define Command_Count_Ar  6

#define  PD4_Mode  HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_4)
uint8_t AGVMode;


uint8_t Start_Scan[5] = {"START"};  // TO SCANNER 1 & 2 Command Use
uint8_t Stop_Scan[4]  = {"STOP"};    // TO SCANNER 1 & 2 Command Use

#define  AGV_Reg_Count   5
// MAINLY FOR AGV

uint8_t RDSEN[AGV_Reg_Count]   = {"RDSEN"};

uint8_t PASS1[AGV_Reg_Count]   = {"TPASS"};
uint8_t FAIL1[AGV_Reg_Count]   = {"TFAIL"};
uint8_t CALL1[AGV_Reg_Count]   = {"CALL1"};
uint8_t GIVE1[AGV_Reg_Count]   = {"GIVE1"};
uint8_t TAKE1[AGV_Reg_Count]   = {"TAKE1"};
uint8_t ERRO1[AGV_Reg_Count]   = {"ERRO1"};
uint8_t RCV_1[AGV_Reg_Count]   = {"RECV1"};
uint8_t RST_1[AGV_Reg_Count]   = {"RESET"};
uint8_t RDY_1[AGV_Reg_Count]   = {"RDY_1"};
uint8_t ABOR1[AGV_Reg_Count]   = {"ABOR1"};
uint8_t SCAN1[AGV_Reg_Count]   = {"SCAN1"};

uint8_t PASS2[AGV_Reg_Count]  = {"BPASS"};
uint8_t FAIL2[AGV_Reg_Count]  = {"BFAIL"};
uint8_t CALL2[AGV_Reg_Count]   = {"CALL2"};
uint8_t GIVE2[AGV_Reg_Count]   = {"GIVE2"};
uint8_t TAKE2[AGV_Reg_Count]   = {"TAKE2"};
uint8_t ERRO2[AGV_Reg_Count]   = {"ERRO2"};
uint8_t RCV_2[AGV_Reg_Count]   = {"RECV2"};
uint8_t RST_2[AGV_Reg_Count]   = {"RST_2"};
uint8_t RDY_2[AGV_Reg_Count]   = {"RDY_2"};
uint8_t ABOR2[AGV_Reg_Count]   = {"ABOR2"};
uint8_t SCAN2[AGV_Reg_Count]   = {"SCAN2"};

uint8_t DONE1[AGV_Reg_Count]   = {"DONE1"};   // 1 Done
uint8_t DONE2[AGV_Reg_Count]   = {"DONE1"};   // 2 Done

uint8_t GIVE[4]     =   {"GIVE"};
uint8_t TAKE[4]     =   {"TAKE"};
uint8_t GIVEDONE[8] =   {"GIVEDONE"};
uint8_t TAKEDONE[8] =   {"TAKEDONE"};

//uint8_t AGVOK[AGV_Reg_Count]  = {"AGVOK"};


// Testing
//uint8_t PROCESS1[6] = {"PRO1  "};
//uint8_t PROCESS2[6] = {"PRO2  "};
//uint8_t PROCESS3[6] = {"PRO3  "};
//uint8_t PROCESS4[6] = {"PRO4  "};
//uint8_t PROCESS5[6] = {"PRO5  "};
//uint8_t PROCESS6[6] = {"PRO6  "};

//MCU
uint8_t RDY1[4] = {"RDY1"};   // 1 Ready

uint8_t RDY2[4] = {"RDY2"};   // 2 Ready

#define Command_Count  6

uint8_t AC1CCW[Command_Count] = {"AC1CCW"};
uint8_t AC1_CW[Command_Count] = {"AC1_CW"};
uint8_t AC2CCW[Command_Count] = {"AC2CCW"};
uint8_t AC2_CW[Command_Count] = {"AC2_CW"};
uint8_t AC3CCW[Command_Count] = {"AC3CCW"};
uint8_t AC3_CW[Command_Count] = {"AC3_CW"};
uint8_t AC4CCW[Command_Count] = {"AC4CCW"};
uint8_t AC4_CW[Command_Count] = {"AC4_CW"};
uint8_t AC1OFF[Command_Count] = {"AC1OFF"};
uint8_t AC2OFF[Command_Count] = {"AC2OFF"};
uint8_t AC3OFF[Command_Count] = {"AC3OFF"};
uint8_t AC4OFF[Command_Count] = {"AC4OFF"};



uint8_t ON_V1[Command_Count] = {"ONN_V1"};
uint8_t ON_V2[Command_Count] = {"ONN_V2"};
uint8_t ON_V3[Command_Count] = {"ONN_V3"};
uint8_t ON_V4[Command_Count] = {"ONN_V4"};
uint8_t ON_V5[Command_Count] = {"V5_ONN"};
uint8_t ON_V6[Command_Count] = {"V6_ONN"};

uint8_t OFF_V1[Command_Count] = {"OFF_V1"};
uint8_t OFF_V2[Command_Count] = {"OFF_V2"};
uint8_t OFF_V3[Command_Count] = {"OFF_V3"};
uint8_t OFF_V4[Command_Count] = {"OFF_V4"};
uint8_t OFF_V5[Command_Count] = {"V5_OFF"};
uint8_t OFF_V6[Command_Count] = {"V6_OFF"};

uint8_t RD_SEN[Command_Count] = {"RD_SEN"};   // Slave
uint8_t E_STOP[Command_Count] = {"E-STOP"};   // Slave

// Sensor state update

#define PLC_Sensor 3

uint8_t SEN1_ON[PLC_Sensor] = {"TB1"};
uint8_t SEN2_ON[PLC_Sensor] = {"TF1"};
uint8_t SEN3_ON[PLC_Sensor] = {"LL1"};
uint8_t SEN4_ON[PLC_Sensor] = {"BB1"};
uint8_t SEN5_ON[PLC_Sensor] = {"BF1"};
uint8_t SSLL_ON[PLC_Sensor] = {"LLH"};

uint8_t SEN1_OFF[PLC_Sensor] = {"TB0"};
uint8_t SEN2_OFF[PLC_Sensor] = {"TF0"};
uint8_t SEN3_OFF[PLC_Sensor] = {"LL0"};
uint8_t SEN4_OFF[PLC_Sensor] = {"BB0"};
uint8_t SEN5_OFF[PLC_Sensor] = {"BF0"};
uint8_t SSLL_OFF[PLC_Sensor] = {"LNH"};

#define PLC_State     4
uint8_t IDLE[PLC_State]   =   {"IDLE"};
uint8_t BUSY[PLC_State]   =   {"BUSY"};
uint8_t ERRO[PLC_State]   =   {"ERRO"};
uint8_t NOER[PLC_State]   =   {"NOER"};

#define MODE  7
uint8_t AGVM[MODE]    =  {"AGVMODE"};
uint8_t NAGV[MODE]    =  {"NOTAGVM"};


#define Sensor_State
uint8_t SEN1[Sensor_State]   = {"SEN1"};
uint8_t SEN2[Sensor_State]   = {"SEN2"};
uint8_t SEN3[Sensor_State]   = {"SEN3"};
uint8_t SEN4[Sensor_State]   = {"SEN4"};
uint8_t SEN5[Sensor_State]   = {"SEN5"};

uint8_t SENALL[6]            = {"SENSOR"};
uint8_t VALL[4]              = {"VALL"};

#define Valve_State 4
uint8_t VAL1[Valve_State]    = {"VAL1"};
uint8_t VAL2[Valve_State]    = {"VAL2"};
uint8_t VAL3[Valve_State]    = {"VAL3"};
uint8_t VAL4[Valve_State]    = {"VAL4"};

#define Alarm_Control     8
uint8_t ALARMON[Alarm_Control]     =  {"ALRM_ONN"};
uint8_t ALARMOFF[Alarm_Control]    =  {"ALRM_OFF"};
uint8_t FORCE_UL[Alarm_Control]    =  {"FORCE_UL"};



void Check_Output_State(){
	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_14) == GPIO_PIN_RESET){
		v1_on = 1;
	}else if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_14) == GPIO_PIN_SET){
		v1_on = 0;
	}

	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15) == GPIO_PIN_RESET){
		v2_on = 1;
	}else if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15) == GPIO_PIN_SET){
		v2_on = 0;
	}

	if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET){
		v3_on = 1;
	}else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_SET){
		v3_on = 0;
	}

	if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET){
		v4_on = 1;
	}else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_SET){
		v4_on = 0;
	}
}

void Send_All_Sensor_State_USART6(void)
{
    char sensor_msg[100];

    int length = snprintf(
        sensor_msg,
        sizeof(sensor_msg),
        "%s%s%s%s%s",
        (s1_on == 1) ? "1" : "0",
        (s2_on == 1) ? "1" : "0",
        (s3_on == 1) ? "1" : "0",
        (s4_on == 1) ? "1" : "0",
        (s5_on == 1) ? "1" : "0"
    );

    if (length > 0 && length < sizeof(sensor_msg))
    {
        HAL_UART_Transmit(
            &huart6,
            (uint8_t *)sensor_msg,
            (uint16_t)length,
            100
        );
    }
}

void Send_All_Valve_State_USART6(void)
{
    char sensor_msg[100];

    int length = snprintf(
        sensor_msg,
        sizeof(sensor_msg),
        "%s%s%s%s",
        (v1_on == 1) ? "1" : "0",
        (v2_on == 1) ? "1" : "0",
        (v3_on == 1) ? "1" : "0",
        (v4_on == 1) ? "1" : "0"
    );

    if (length > 0 && length < sizeof(sensor_msg))
    {
        HAL_UART_Transmit(
            &huart6,
            (uint8_t *)sensor_msg,
            (uint16_t)length,
            100
        );
    }
}

// NOTE:
// COM1 - SCANNER 1
// COM2 - RS485 TO SLAVE BD
// COM3 - HMI
// COM4 - SCANNER 2
// COM6 - AGV
void COM_RCV()
{

	if(Rx1_Flag==1)
	{

		// Either One Only. Reply From Scanner To Determine Which Flag
		Scan1_Rcv_Flg=1;      // Reply Flag 1
		// Scan2_Rcv_Flg=1;

		/* Remove trailing \r and \n */
		while (Com1_ByteCnt > 0 &&
				(Com1_Buffer[Com1_ByteCnt - 1] == '\r' ||
						Com1_Buffer[Com1_ByteCnt - 1] == '\n'))
		{
			Com1_ByteCnt--;
		}

		////////////////////////////////////////

		/*
		 *     Output will be #UID#
		 */
		///////////////////////////////////////

		Gen_Mem1[0]='#';  // ID
		Gen_Mem1[1]='B';  // ID
		MOVE_Byte_MemToMem(Com1_Buffer, Gen_Mem1+2, Com1_ByteCnt);  // Save Scanner Data To Gen_Mem1
		Gen_Mem1[Com1_ByteCnt+2]='#'; //ID
		Scanner1_Rcv_Cntr = Com1_ByteCnt + 3;

		// Save Scanner1 Data In Gen_Mem1 And The Count Bytes In Scanner1_Rcv_Cntr
		//		Gen_Mem1[0]='B';  // ID
		//		MOVE_Byte_MemToMem(Com1_Buffer, Gen_Mem1+1, Com1_ByteCnt);  // Save Scanner Data To Gen_Mem1
		//		Scanner1_Rcv_Cntr=Com1_ByteCnt+1;                           // Save Received Counts

		// For Testing Only
		//HAL_UART_Transmit(&huart6, Gen_Mem1, Scanner1_Rcv_Cntr, 4000);  // ECHO To COM6

		// HAL_UART_Transmit(&huart1, Com1_Buffer, Com1_ByteCnt, 4000);  //

		Com1_Flag=Com1_Trans=Com1_ByteCnt=0;

		Com1_Buffer[0]=Com1_Buffer[1]=Com1_Buffer[2]=0;

		Rx1_Flag=0;
	}


	if(Com2_Trans==1)
	{
		//
		//		uint8_t flag=0;
		//
		//		MOVE_Byte_MemToMem(Com2_Buffer, Gen_Mem3, Com2_ByteCnt);
		//
		//		flag=Mem_Compare_Byte(Com2_Buffer, RD_SEN, 6);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			// No Need. Read Directly From RCV Buffer
		//			//			  Slave_Sen_Data8[0]=Com2_Buffer+6;
		//			//			  Slave_Sen_Data8[1]=Com2_Buffer+7;
		//			//			  Convert_Mem_TwoBytes_To_OneWord(Slave_Sen_Data8, Slave_Sen_Data16, 1);
		//
		//			Convert_Mem_TwoBytes_To_OneWord(Com2_Buffer+6, Slave_Sen_Data16, 1);
		//
		//		}
		//
		//
		//
		//		// Direction OK
		//		// PC4_HI;  //set to enable TTL-485 Chip, for transmission
		//		// HAL_UART_Transmit(&huart2, REG, 8, 0xFFFF);
		//		// PC4_LO;  //set to enable TTL-485 Chip, for transmission
		//
		//
		//
		//		//		  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
		//		//		  HAL_UART_Transmit(&huart2, Com2_Buffer, Com2_ByteCnt, 4000);
		//		//		  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
		//
		//		Com2_Flag=Com2_Trans=Com2_ByteCnt=0;
		//
		//		Com2_Buffer[0]=Com2_Buffer[1]=Com2_Buffer[2]=0;
		//
		//		Rx2_Flag=0;      // Clear At  Autonics_TK4S_Reply_CRC_Check(); when Called
	}


	if(Rx3_Flag==1)
	{
		////////////////////////////////////////

		/*
		 *     Output will be #UID#
		 */
		///////////////////////////////////////

		/* Remove trailing \r and \n */
		while (Com3_ByteCnt > 0 &&
				(Com3_Buffer[Com3_ByteCnt - 1] == '\r' ||
						Com3_Buffer[Com3_ByteCnt - 1] == '\n'))
		{
			Com3_ByteCnt--;
		}

		Gen_Mem2[0]='#';  // ID
		Gen_Mem2[1]='T';  // ID
		MOVE_Byte_MemToMem(Com3_Buffer, Gen_Mem2+2, Com3_ByteCnt);  // Save Scanner Data To Gen_Mem1
		Gen_Mem2[Com3_ByteCnt+2]='#'; //ID
		Scanner2_Rcv_Cntr = Com3_ByteCnt + 3;


//		if(Scan2_Rcv_Flg)
//		{
//			HAL_UART_Transmit(&huart6, Gen_Mem2, Scanner2_Rcv_Cntr, 4000);  // Trx Com1 Data To COM6
//			HAL_Delay(50);
//			Scan2_Rcv_Flg=0;    // Clear Scanner Flag Received When Reply From Scanner
//		}

		// Either One Only Reply From Scanner To Determine Which Flag
		//Scan1_Rcv_Flg=1;
		//Scan2_Rcv_Flg=1;   // Select 2

		//		Gen_Mem2[0]='T';
		//		MOVE_Byte_MemToMem(Com3_Buffer, Gen_Mem2+1, Com3_ByteCnt);  // Save Scanner Data To Gen_Mem2
		//		Scanner2_Rcv_Cntr=Com3_ByteCnt+1;   // Save Received Counts

		//		  MOVE_Byte_MemToMem(Com3_Buffer, Gen_Mem2, Com3_ByteCnt);  // Save Scanner Data To Gen_Mem2
		//
		//		  Scanner2_Rcv_Cntr=Com3_ByteCnt;   // Save Received Counts


		//		  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,SET);  //set to enable TTL-485 Chip, for transmission
		//		  HAL_UART_Transmit(&huart3, Com3_Buffer, Com3_ByteCnt, 0xFFFF);
		//		  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,RESET);  //set to enable TTL-485 Chip, for transmission

		Scan2_Rcv_Flg=1;

		Com3_Flag=Com3_Trans=Com3_ByteCnt=0;
		Com3_Buffer[0]=Com3_Buffer[1]=Com3_Buffer[2]=0;
		Rx3_Flag=0;



	}

	if(Rx4_Flag==1)
	{
		//uint8_t flag=0;

		// Save Scanner2 Data In Gen_Mem2 And The Count Bytes In Scanner1_Rcv_Cntr

		/////////////////////////////////
		/*
		 *    Sensor ON
		 */
		////////////////////////////////

		flag=Mem_Compare_Byte(Com4_Buffer, SEN1_ON, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s1_on = 1;
			//HAL_UART_Transmit(&huart6, "SEN1_ONN", 8, 100);
			//HAL_Delay(100);
			HAL_UART_Transmit(&huart6, (uint8_t*)"GIVEDONE", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN2_ON, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s2_on = 1;
			//HAL_UART_Transmit(&huart6, "SEN2_ONN", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN3_ON, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s3_on = 1;
			//HAL_UART_Transmit(&huart6, "SEN3_ONN", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN4_ON, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s4_on = 1;
			//HAL_UART_Transmit(&huart6, "SEN4_ONN", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN5_ON, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s5_on = 1;
			//HAL_UART_Transmit(&huart6, "SEN5_ONN", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SSLL_ON, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s6_on = 1;
			//HAL_UART_Transmit(&huart6, "SEN5_ONN", 8, 100);
			flag=0;
		}

		////////////////////////////////////
		/*
		 *    Sensor OFF
		 */
		////////////////////////////////////

		flag=Mem_Compare_Byte(Com4_Buffer, SEN1_OFF, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s1_on = 0;
			//HAL_UART_Transmit(&huart6, "SEN1_OFF", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN2_OFF, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s2_on = 0;
			//HAL_UART_Transmit(&huart6, "SEN2_OFF", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN3_OFF, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s3_on = 0;
			//HAL_UART_Transmit(&huart6, "SEN3_OFF", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN4_OFF, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s4_on = 0;
			//HAL_UART_Transmit(&huart6, "SEN4_OFF", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SEN5_OFF, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s5_on = 0;
			//HAL_UART_Transmit(&huart6, "SEN5_OFF", 8, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, SSLL_OFF, PLC_Sensor);   // Check AGV Reply
		if(flag==1)
		{
			s6_on = 0;
			//HAL_UART_Transmit(&huart6, "SEN5_OFF", 8, 100);
			flag=0;
		}


		///////////////////////////////////////
		/*
		 *  PLC_State
		 */
		///////////////////////////////////////

		//		flag=Mem_Compare_Byte(Com4_Buffer, IDLE, PLC_State);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			HAL_UART_Transmit(&huart6, (uint8_t*)"<IDLE>", 6, 100);
		//			flag=0;
		//		}
		//
		//		flag=Mem_Compare_Byte(Com4_Buffer, BUSY, PLC_State);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			HAL_UART_Transmit(&huart6, (uint8_t*)"<BUSY>", 6, 100);
		//			flag=0;
		//		}

		flag=Mem_Compare_Byte(Com4_Buffer, ERRO, PLC_State);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart6, (uint8_t*)"<ERRO>", 6, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com4_Buffer, NOER, PLC_State);   // Check AGV Reply
		if(flag==1)
		{
			//HAL_UART_Transmit(&huart6, (uint8_t*)"<ERCL>", 6, 100);
			flag=0;
		}

		// For Testing Only
		//HAL_UART_Transmit(&huart6, Gen_Mem2, Scanner2_Rcv_Cntr, 4000);  // ECHO To COM6


		//		  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,SET);  //set to enable TTL-485 Chip, for transmission
		//HAL_UART_Transmit(&huart4, Com4_Buffer, Com4_ByteCnt, 0xFFFF);
		//		  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,RESET);  //set to enable TTL-485 Chip, for transmission




		Com4_Flag=Com4_Trans=Com4_ByteCnt=0;
		Com4_Buffer[0]=Com4_Buffer[1]=Com4_Buffer[2]=0;
		Rx4_Flag=0;
	}

 if(AGVMODE == 1)
 {
	if(s1_on == 1 && s2_on == 0){

		if(pass_flag == 1){
		PC14_HI;
		pass_flag = 0;
		}
		if(Scan2_Rcv_Flg)
		{
			HAL_UART_Transmit(&huart6, Gen_Mem2, Scanner2_Rcv_Cntr, 4000);  // Trx Com1 Data To COM6
			HAL_Delay(50);
			Scan2_Rcv_Flg=0;    // Clear Scanner Flag Received When Reply From Scanner
			scan2_stop = 0;
		}
	}
	else if (s1_on == 0 && s2_on == 1){
		PC14_LO;
	}
	if(s2_on == 1 && s3_on == 0 && s6_on == 1){
		PC15_HI;
	}
	else if (s6_on == 0){
		PC15_LO;
	}
	if(s4_on == 1 && s5_on == 0 && start_scan == 0){
		PB0_HI;
		scan2_stop = 1;
		HAL_UART_Transmit(&huart1, (uint8_t*)"START", 5, 100);
		start_scan = 1;
	}
	else if(s4_on == 0 && s5_on == 1){
		PB0_LO;

	}


	if (scan1_stop == 1 && TIMER[99] >= 5000)
	{
		HAL_UART_Transmit(&huart3, (uint8_t*)"STOP", 4, 100);
		scan1_stop = 0;
	}

	if (scan2_stop == 1 && TIMER[100] >= 5000)
	{
		HAL_UART_Transmit(&huart1, (uint8_t*)"STOP", 4, 100);
		scan2_stop = 0;
	}

	if(Scan1_Rcv_Flg)
	{
		HAL_UART_Transmit(&huart6, Gen_Mem1, Scanner1_Rcv_Cntr, 4000);  // Trx Com1 Data To COM6
		HAL_Delay(50);
		Scan1_Rcv_Flg=0;    // Clear Scanner Flag Received When Reply From Scanner
		scan1_stop = 0;
	}


 }
	//	if(s5_on == 1 ){
	//		PC14_LO;
	//	}else if (s5_on == 0){
	//		PC14_HI;
	//	}



	//	  uint8_t AGV_Reply_OK_Flag;
	//	  uint8_t AGV_Reply_NG_Flag;
	//	  uint8_t Give_AGV_Flag;
	//	  uint8_t Take_AGV_Flag;
	//	  uint8_t AGV_Command_Send_Flag;

	if(Rx6_Flag==1)
	{

		uint8_t flag=0;

		flag=Mem_Compare_Byte(Com6_Buffer, RDSEN, AGV_Reg_Count);   // Check AGV Reply
		if(flag==1)
		{
			uint8_t S_SX_Sensors[10];

			MOVE_Byte_MemToMem(RDSEN, S_SX_Sensors, 5);
			S_SX_Sensors[5]=AGV_SENSOR_VALUE[0];
			S_SX_Sensors[6]=AGV_SENSOR_VALUE[1];

			HAL_UART_Transmit(&huart6, S_SX_Sensors, 7, 0xFFFF); // Add 2 Bytes For ID
			//AGV_Send_RDSEN_Flg=1;
			flag=0;
		}


		//		flag=Mem_Compare_Byte(Com6_Buffer, CALL1, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_Call1_Flag=1;
		//			flag=0;
		//		}
		//
		//		flag=Mem_Compare_Byte(Com6_Buffer, GIVE1, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_Give1_Flag=1;
		//			flag=0;
		//		}
		//
		//		flag=Mem_Compare_Byte(Com6_Buffer, TAKE1, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_Take1_Flag=1;     // Clear When AGV Reply AGV_OK Reset To= 0
		//			flag=0;
		//		}

		flag=Mem_Compare_Byte(Com6_Buffer, PASS1, AGV_Reg_Count);   // Check AGV Reply
		if(flag==1)
		{
			//HAL_UART_Transmit(&huart4, "TPASS\r\n", 7, 100);
			HAL_UART_Transmit(&huart4, (uint8_t*)"4", 1, 100);
			//HAL_UART_Transmit(&huart6, (uint8_t*)"TPASS", 5, 100);
			pass_flag = 1;
			//AGV_Send_Pass1_Flag=1;     // Clear When AGV Reply AGV_OK Reset To= 0
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, FAIL1, AGV_Reg_Count);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart4, (uint8_t*)"5", 1, 100);
			//HAL_UART_Transmit(&huart6, (uint8_t*)"TFAIL", 5, 100);
			//AGV_Send_Fail1_Flag=1;
			flag=0;
		}

		//		flag=Mem_Compare_Byte(Com6_Buffer, ABOR1, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_ABORT1_Flag=1;
		//			flag=0;
		//		}
		//
		//		flag=Mem_Compare_Byte(Com6_Buffer, SCAN1, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_SCAN1_Flag=1;
		//			flag=0;
		//		}

		//		flag=Mem_Compare_Byte(Com6_Buffer, CALL2, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_Call2_Flag=1;
		//			flag=0;
		//		}


		//		flag=Mem_Compare_Byte(Com6_Buffer, GIVE2, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_Give2_Flag=1;
		//			flag=0;
		//		}
		//
		//
		//		flag=Mem_Compare_Byte(Com6_Buffer, TAKE2, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_Take2_Flag=1;     // Clear When AGV Reply AGV_OK Reset To= 0
		//			flag=0;
		//		}

		flag=Mem_Compare_Byte(Com6_Buffer, PASS2, AGV_Reg_Count);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart4, (uint8_t*)"6", 1, 100);
			//HAL_UART_Transmit(&huart6, (uint8_t*)"BPASS", 5, 100);
			//AGV_Send_Pass2_Flag=1;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, FAIL2, AGV_Reg_Count);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart4, (uint8_t*)"7", 1, 100);
			//HAL_UART_Transmit(&huart6, (uint8_t*)"BFAIL", 5, 100);
			//AGV_Send_Fail2_Flag=1;
			flag=0;
		}

		//		flag=Mem_Compare_Byte(Com6_Buffer, ABOR2, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_ABORT2_Flag=1;
		//			flag=0;
		//		}
		//
		//		flag=Mem_Compare_Byte(Com6_Buffer, SCAN2, AGV_Reg_Count);   // Check AGV Reply
		//		if(flag==1)
		//		{
		//			AGV_Send_SCAN2_Flag=1;
		//			flag=0;
		//		}

		flag=Mem_Compare_Byte(Com6_Buffer, ON_V1, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PC14_LO;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, ON_V2, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PC15_LO;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, ON_V3, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PB0_LO;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, ON_V4, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PB1_LO;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, OFF_V1, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PC14_HI;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, OFF_V2, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PC15_HI;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, OFF_V3, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PB0_HI;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, OFF_V4, Command_Count);   // Check AGV Reply
		if(flag==1)
		{
			PB1_HI;
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, GIVE, 4);   // Check AGV Reply
		if(flag==1)
		{
			scan1_stop = 1;
			HAL_UART_Transmit(&huart3, (uint8_t*)"START", 5, 100);
			HAL_UART_Transmit(&huart4, (uint8_t*)"1", 1, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, TAKE, 4);   // Check AGV Reply
		if(flag==1)
		{
			PB1_HI;
			if(take_flag == 0){
			HAL_UART_Transmit(&huart4, (uint8_t*)"2", 1, 100);
			HAL_UART_Transmit(&huart6, (uint8_t*)"TAKE", 4, 100);
			take_flag = 1;
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, GIVEDONE, 8);   // Check AGV Reply
		if(flag==1)
		{
			// HAL_UART_Transmit(&huart4, "GIVEDONE", 4, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, TAKEDONE, 8);   // Check AGV Reply
		if(flag==1)
		{

			PB1_LO;
			start_scan = 0;
			if(take_flag == 1){
			HAL_UART_Transmit(&huart4, (uint8_t*)"3", 1, 100);
			HAL_UART_Transmit(&huart6, (uint8_t*)"TAKEDONE", 8, 100);
			take_flag = 0;
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, RST_1, 5);   // Check AGV Reply
		if(flag==1)
		{
			//PC15_LO;
			HAL_UART_Transmit(&huart6, (uint8_t*)"RESET", 5, 100);
			HAL_UART_Transmit(&huart4, (uint8_t*)"RSTT", 4, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, SEN1, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(s1_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}
			else if (s1_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, SEN2, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(s2_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}
			else if (s2_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, SEN3, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(s3_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}
			else if (s3_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, SEN4, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(s4_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}
			else if (s4_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, SEN5, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(s5_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}
			else if (s5_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, "RSCANT", 6);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart3, (uint8_t*)"START", 5, 100);

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, "RSCANB", 6);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart1, (uint8_t*)"START", 5, 100);

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, "SSCANT", 6);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart3, (uint8_t*)"STOP", 4, 100);

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, "SSCANB", 6);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart1, (uint8_t*)"STOP", 4, 100);

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, "MODE", 4);   // Check AGV Reply
		if(flag==1)
		{
			if(AGVMODE == 1){
				HAL_UART_Transmit(&huart6, AGVM, sizeof(AGVM), 100);
			}
			else if(AGVMODE == 0){
				HAL_UART_Transmit(&huart6, NAGV, sizeof(NAGV), 100);
			}

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, VAL1, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(v1_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			else if(v1_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, VAL2, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(v2_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			else if(v2_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, VAL3, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(v3_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			else if(v3_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, VAL4, 4);   // Check AGV Reply
		if(flag==1)
		{
			if(v4_on == 1){
				HAL_UART_Transmit(&huart6, (uint8_t*)"1", 1, 100);
			}
			else if(v4_on == 0){
				HAL_UART_Transmit(&huart6, (uint8_t*)"0", 1, 100);
			}

			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, ALARMON, 8);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart6, (uint8_t*)"ALRM_ONN", 8, 100);
			HAL_UART_Transmit(&huart4, (uint8_t*)"8", 1, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, ALARMOFF, 8);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart6, (uint8_t*)"ALRM_OFF", 8, 100);
			HAL_UART_Transmit(&huart4, (uint8_t*)"9", 1, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, FORCE_UL, 8);   // Check AGV Reply
		if(flag==1)
		{
			HAL_UART_Transmit(&huart4, (uint8_t*)"FL", 2, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, SENALL, 6);   // Check AGV Reply
		if(flag==1)
		{
			Send_All_Sensor_State_USART6();
			//HAL_UART_Transmit(&huart4, (uint8_t*)"FL", 2, 100);
			flag=0;
		}

		flag=Mem_Compare_Byte(Com6_Buffer, VALL, 4);   // Check AGV Reply
		if(flag==1)
		{
			Send_All_Valve_State_USART6();
			//HAL_UART_Transmit(&huart4, (uint8_t*)"FL", 2, 100);
			flag=0;
		}


		//HAL_UART_Transmit(&huart6, Com6_Buffer, Com6_ByteCnt, 0xFFFF);

		Com6_Flag=Com6_Trans=Com6_ByteCnt=0;
		Com6_Buffer[0]=Com6_Buffer[1]=Com6_Buffer[2]=Com6_Buffer[4]=Com6_Buffer[5]=0;
		Rx6_Flag=0;



	}


}

//void Change_Mode(void)
//{
//	static uint8_t previous_mode = 0;
//	uint8_t new_mode = 0;
//
//	if (PD4_Mode == GPIO_PIN_RESET &&
//			s1_on == 0 &&
//			s2_on == 0 &&
//			s3_on == 0 &&
//			s4_on == 0 &&
//			s5_on == 0)
//	{
//		new_mode = 1;
//	}
//	else if (PD4_Mode == GPIO_PIN_SET &&
//			s1_on == 0 &&
//			s2_on == 0 &&
//			s3_on == 0 &&
//			s4_on == 0 &&
//			s5_on == 0)
//	{
//		new_mode = 0;
//	}
//	else
//	{
//		return;
//	}
//
//	/* Send only when the mode changes */
//	if (new_mode != previous_mode)
//	{
//		AGVMode = new_mode;
//		previous_mode = new_mode;
//
//		if (new_mode == 1)
//		{
//			HAL_UART_Transmit(&huart6, AGVM, 7, 100);
//			HAL_UART_Transmit(
//					&huart4,
//					(uint8_t *)"AGVN\r\n",
//					6,
//					100
//			);
//			AGVMODE = 1;
//			PB0_LO;
//			PB1_LO;
//			PC14_LO;
//			PC15_LO;
//		}
//		else
//		{
//			HAL_UART_Transmit(&huart6, NAGV, 7, 100);
//			HAL_UART_Transmit(
//					&huart4,
//					(uint8_t *)"AGVF\r\n",
//					6,
//					100
//			);
//			AGVMODE = 0;
//			PB0_HI;
//			PB1_LO;
//			PC14_HI;
//			PC15_HI;
//		}
//	}
//}

void Change_Mode(void)
{
    static uint8_t previous_mode = 0;
    static GPIO_PinState last_pd4_state = GPIO_PIN_SET;
    static uint32_t pd4_change_time = 0;

    GPIO_PinState pd4_state;
    uint8_t new_mode;
    HAL_StatusTypeDef uart4_status;

    /*
     * Read PD4 only once.
     */
    pd4_state = PD4_Mode;

    /*
     * Simple 50 ms button debounce.
     */
    if (pd4_state != last_pd4_state)
    {
        last_pd4_state = pd4_state;
        pd4_change_time = HAL_GetTick();
        return;
    }

    if ((HAL_GetTick() - pd4_change_time) < 50)
    {
        return;
    }

    /*
     * Only change mode when all sensors are clear.
     */
    if (s1_on != 0 ||
        s2_on != 0 ||
        s3_on != 0 ||
        s4_on != 0 ||
        s5_on != 0)
    {
        return;
    }

    if (pd4_state == GPIO_PIN_RESET)
    {
        new_mode = 1;
    }
    else
    {
        new_mode = 0;
    }

    /*
     * Do nothing if the mode has not changed.
     */
    if (new_mode == previous_mode)
    {
        return;
    }

    if (new_mode == 1)
    {
        /*
         * Send AGVN first.
         */
        uart4_status = HAL_UART_Transmit(
            &huart4,
            (uint8_t *)"AGVN\r\n",
            6,
            1000
        );

        /*
         * If USART4 failed or was busy, retry on the next loop.
         */
        if (uart4_status != HAL_OK)
        {
            return;
        }

        HAL_UART_Transmit(
            &huart6,
            AGVM,
            sizeof(AGVM),
            1000
        );

        AGVMode = 1;
        AGVMODE = 1;

        PC15_LO;
        PC14_LO;
        PB1_LO;
        PB0_LO;
    }
    else
    {
        uart4_status = HAL_UART_Transmit(
            &huart4,
            (uint8_t *)"AGVF\r\n",
            6,
            1000
        );

        if (uart4_status != HAL_OK)
        {
            return;
        }

        HAL_UART_Transmit(
            &huart6,
            NAGV,
            sizeof(NAGV),
            1000
        );

        AGVMode = 0;
        AGVMODE = 0;

        PC15_HI;
        PC14_HI;
        PB1_LO;
        PB0_HI;
    }

    /*
     * Update only after USART4 sends successfully.
     */
    previous_mode = new_mode;
}


#define    Arr_Count    5

//***********************   AGV COMMAND ACTION AT COM6  ***************************************************
// SEND to Station 1 & 2

// Station 1
void Send_PASS1_To_AGV()
{
	HAL_UART_Transmit(&huart6, PASS1, Arr_Count, 0xFFFF);    // Send Command
	MCU_Send_Pass1_Flag=1;
}

void Send_FAIL1_To_AGV()
{
	HAL_UART_Transmit(&huart6, FAIL1, Arr_Count, 0xFFFF);    // Send Command
	MCU_Send_Fail1_Flag=1;
}

void Send_CALL1_To_AGV()     // Call To AGV To Come
{
	//HAL_UART_Transmit(&huart6, CALL1, Arr_Count, 0xFFFF);    // Send Command
	MCU_Send_Call1_Flag=1;
}

void Send_GIVE1_To_AGV()     // Unload Magazine
{
	HAL_UART_Transmit(&huart6, GIVE1, Arr_Count, 0xFFFF);  // Send Command
	MCU_Send_Give1_Flag=1;
}

void Send_TAKE1_To_AGV()     // Send To AGV
{
	HAL_UART_Transmit(&huart6, TAKE1, Arr_Count, 0xFFFF);  // Send Command
	MCU_Send_Take1_Flag=1;
}

void Send_RDY1_To_AGV()
{
	HAL_UART_Transmit(&huart6, RDY1, Arr_Count, 0xFFFF);   // Send From Unloader To AGV
	MCU_Send_RDY1_Flag=1;
}

void Send_ERRO1_To_AGV()
{
	HAL_UART_Transmit(&huart6, ERRO1, Arr_Count, 0xFFFF);
	MCU_Send_Error1_Flag=1;

}

void Send_RST_1_To_AGV()
{
	HAL_UART_Transmit(&huart6, RST_1, Arr_Count, 0xFFFF);
	MCU_Send_Reset1_Flag=1;
}

void Send_ABOR1_To_AGV()
{
	HAL_UART_Transmit(&huart6, ABOR1, Arr_Count, 0xFFFF);
	MCU_Send_Abort1_Flag=1;
}

void Send_DONE1_To_AGV()
{
	HAL_UART_Transmit(&huart6, DONE1, Arr_Count, 0xFFFF);
	MCU_Send_Done1_Flag=1;
}

void Send_SCAN1_To_AGV()
{
	HAL_UART_Transmit(&huart6, SCAN1, Arr_Count, 0xFFFF);
	MCU_Send_Scan1_Flag=1;
}


// Station 2
void Send_PASS2_To_AGV()
{
	HAL_UART_Transmit(&huart6, PASS2, Arr_Count, 0xFFFF);    // Send Command
	MCU_Send_Pass2_Flag=1;
}

void Send_FAIL2_To_AGV()
{
	HAL_UART_Transmit(&huart6, FAIL2, Arr_Count, 0xFFFF);    // Send Command
	MCU_Send_Fail2_Flag=1;
}

void Send_CALL2_To_AGV()     // Call To AGV To Come
{
	//HAL_UART_Transmit(&huart6, CALL2, Arr_Count, 0xFFFF);    // Send Command
	MCU_Send_Call2_Flag=1;
}

void Send_GIVE2_To_AGV()     // Unload Magazine
{
	HAL_UART_Transmit(&huart6, GIVE2, Arr_Count, 0xFFFF);  // Send Command
	MCU_Send_Give2_Flag=1;
}

void Send_TAKE2_To_AGV()     // Send To AGV
{
	HAL_UART_Transmit(&huart6, TAKE2, Arr_Count, 0xFFFF);  // Send Command
	MCU_Send_Take2_Flag=1;
}

void Send_RDY2_To_AGV()
{
	HAL_UART_Transmit(&huart6, RDY2, Arr_Count, 0xFFFF);
	MCU_Send_RDY2_Flag=1;
}

void Send_RST_2_To_AGV()
{
	HAL_UART_Transmit(&huart6, RST_2, Arr_Count, 0xFFFF);
	MCU_Send_Reset1_Flag=1;
}


void Send_ABOR2_To_AGV()
{
	HAL_UART_Transmit(&huart6, ABOR2, Arr_Count, 0xFFFF);
	MCU_Send_Abort2_Flag=1;
}

void Send_DONE2_To_AGV()
{
	HAL_UART_Transmit(&huart6, DONE2, Arr_Count, 0xFFFF);
	MCU_Send_Done2_Flag=1;
}

void Send_SCAN2_To_AGV()
{
	HAL_UART_Transmit(&huart6, SCAN2, Arr_Count, 0xFFFF);
	MCU_Send_Scan2_Flag=1;
}


//********************** RECEIVE COMMAND FROM AGV *********************************
//********************** RECEIVE COMMAND FROM AGV *********************************
// Station 1
void Receive_AGV_CALL1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, CALL1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Call1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_GIVE1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, GIVE1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Give1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_TAKE1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, TAKE1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Take1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_PASS1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, PASS1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Pass1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_FAIL1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, FAIL1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Fail1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_Error1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, ERRO1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Error1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_Reset1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, RST_1, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Reset1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_Abort1() // Send To AGV
{
	HAL_UART_Transmit(&huart6, ABOR1, Arr_Count, 0xFFFF);  // Send Command
	MCU_Send_Abort1_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}



// Station2
void Receive_AGV_PASS2() // Send To AGV
{
	HAL_UART_Transmit(&huart6, PASS2, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Pass2_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_FAIL2() // Send To AGV
{
	HAL_UART_Transmit(&huart6, FAIL2, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Fail2_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_Error2() // Send To AGV
{
	HAL_UART_Transmit(&huart6, ERRO2, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Error2_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_Reset2() // Send To AGV
{
	HAL_UART_Transmit(&huart6, RST_2, Arr_Count, 0xFFFF);  // Send Command
	AGV_Send_Reset2_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}

void Receive_AGV_Abort2() // Send To AGV
{
	HAL_UART_Transmit(&huart6, ABOR2, Arr_Count, 0xFFFF);  // Send Command
	MCU_Send_Abort2_Flag=1;     // Set Flag To Check AGV Reply  When Reply = 0
}


//************************ START SCAN COMMAND For COM1, COM2, COM3 ****************************

void Send_Scanner1_Data_To_Com6()
{
	if(Scan1_Rcv_Flg==1)
	{
		HAL_UART_Transmit(&huart6, Gen_Mem1, Scanner1_Rcv_Cntr+2, 0xFFFF); // Add 2 Bytes For ID
		Scan1_Rcv_Flg=1;
	}

	HAL_Delay(10);
}

void Send_Scanner2_Data_To_Com6()
{
	if(Scan1_Rcv_Flg==1)
	{
		HAL_UART_Transmit(&huart6, Gen_Mem2, Scanner2_Rcv_Cntr+2, 0xFFFF); // Add 2 Bytes For ID
		Scan2_Rcv_Flg=1;
	}

	HAL_Delay(10);
}





//************************ START SCAN COMMAND For COM1, COM2, COM3 ****************************

//void PRO1()
//{
//	HAL_UART_Transmit(&huart1, PROCESS1, 6, 0xFFFF);
//}

//void PRO2()
//{
//	HAL_UART_Transmit(&huart1, PROCESS2, 6, 0xFFFF);
//}
//
//void PRO3()
//{
//	HAL_UART_Transmit(&huart1, PROCESS3, 6, 0xFFFF);
//}
//
//void PRO4()
//{
//	HAL_UART_Transmit(&huart1, PROCESS4, 6, 0xFFFF);
//}
//
//void PRO5()
//{
//	HAL_UART_Transmit(&huart1, PROCESS5, 6, 0xFFFF);
//}
//
//void PRO6()
//{
//	HAL_UART_Transmit(&huart1, PROCESS6, 6, 0xFFFF);
//}
//




void Data_To_Com6()
{
	if(Scan2_Rcv_Flg==1)
	{
		HAL_UART_Transmit(&huart6, Gen_Mem1, Scanner2_Rcv_Cntr+2, 0xFFFF); // Add 2 Bytes For ID
		Scan2_Rcv_Flg=0;
	}

	HAL_Delay(10);
}



void Start_Scan_At_Com1()   // SCANNER 1
{
	HAL_UART_Transmit(&huart1, Start_Scan, 5, 0xFFFF);
}

//void Start_Scan_At_Com2()   // Send To AGV   COM2
//{
//		HAL_UART_Transmit(&huart2, Start_Scan, 5, 0xFFFF);
//}
//
void Start_Scan_At_Com3()     // Send To AGV   COM3
{
	HAL_UART_Transmit(&huart3, Start_Scan, 5, 0xFFFF);
}

void Start_Scan_At_Com4()     // SCANNER 2
{
	HAL_UART_Transmit(&huart4, Start_Scan, 5, 0xFFFF);
}


void Stop_Scan_At_Com1()     // SCANNER 1
{
	HAL_UART_Transmit(&huart1, Stop_Scan, 4, 0xFFFF);
}

//void Stop_Scan_At_Com2()     //
//{
//		HAL_UART_Transmit(&huart2, Stop_Scan, 4, 0xFFFF);
//}
//
void Stop_Scan_At_Com3()     // Send To AGV  COM3
{
	HAL_UART_Transmit(&huart3, Stop_Scan, 4, 0xFFFF);
}

void Stop_Scan_At_Com4()     // SCANNER 2
{
	HAL_UART_Transmit(&huart4, Stop_Scan, 4, 0xFFFF);
}


//******************* COM2 COMMAND IO ***************************************

#define  RS485_Delay_Time   25

void Run_AC1_CCW()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC1CCW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC1_CW()
{

	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC1_CW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC2_CCW()
{

	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC2CCW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC2_CW()
{

	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC2_CW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC3_CCW()
{

	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC3CCW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC3_CW()
{

	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC3_CW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);

}

void Run_AC4_CCW()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC4CCW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC4_CW()
{

	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC4_CW, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC1_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC1OFF, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC2_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC2OFF, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC3_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC3OFF, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void Run_AC4_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, AC4OFF, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}





void VAL1_ON()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, ON_V1, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL2_ON()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, ON_V2, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL3_ON()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, ON_V3, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL4_ON()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, ON_V4, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL5_ON()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, ON_V5, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL6_ON()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, ON_V6, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL1_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, OFF_V1, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL2_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, OFF_V2, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL3_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, OFF_V3, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL4_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, OFF_V4, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL5_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, OFF_V5, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void VAL6_OFF()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, OFF_V6, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}


void RD_SLAVE_SEN()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, RD_SEN, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

void SEND_E_STOP()
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,SET);  //set to enable TTL-485 Chip, for transmission
	HAL_UART_Transmit(&huart2, E_STOP, Command_Count, 0xFFFF);
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,RESET);  //set to enable TTL-485 Chip, for transmission
	HAL_Delay(RS485_Delay_Time);
}

