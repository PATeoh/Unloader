/*
 * Com_Serial.h
 *
 *  Created on: Aug 6, 2025
 *      Author: LGKhaw
 */



#ifndef INC_COM_SERIAL_H_
#define INC_COM_SERIAL_H_

uint8_t COM1[5] = {"COM-1"};
uint8_t COM2[5] = {"COM-2"};
uint8_t COM3[5] = {"COM-3"};
uint8_t COM4[5] = {"COM-4"};
uint8_t COM6[5] = {"COM-6"};

uint8_t TX1_OK[6] = {"TX1_OK"};
uint8_t TX2_OK[6] = {"TX2_OK"};
uint8_t TX3_OK[6] = {"TX3_OK"};
uint8_t TX4_OK[6] = {"TX4_OK"};
uint8_t TX6_OK[6] = {"TX6_OK"};

//uint8_t CALL_AGV[4] = {"CALL"};
//uint8_t Scanner1[8] = {"SCANNER1"};



uint8_t tx_buffer[] = "Hello DMA!";

uint8_t Tx1Data[4096], Tx2Data[4096], Tx3Data[4096], Tx4Data[4096], Tx6Data[4096];
uint8_t Tx1_Flag, Tx2_Flag, Tx3_Flag, Tx4_Flag, Tx6_Flag;
uint8_t Rx1_Flag, Rx2_Flag, Rx3_Flag, Rx4_Flag, Rx6_Flag;


//uint8_t Temp[2], Temp_Flag, Checksum8[2];

void COM_RCV();
void Change_Mode();
void Check_Output_State();
void Send_All_Sensor_State_USART6(void);
void Send_All_Valve_State_USART6(void);

// Whatever Receive Will Be Echo Back. This Is Echo Back
// Station 1
void Send_PASS1_To_AGV();
void Send_FAIL1_To_AGV();
void Send_CALL1_To_AGV();     // Call To AGV To Come
void Send_GIVE1_To_AGV();     // Unload Magazine
void Send_TAKE1_To_AGV();     // Send To AGV
void Send_RDY1_To_AGV();
void Send_ERRO1_To_AGV();
void Send_RST_1_To_AGV();
void Send_ABOR1_To_AGV();
void Send_DONE1_To_AGV();

// Station 2
void Send_PASS2_To_AGV();
void Send_FAIL2_To_AGV();
void Send_CALL2_To_AGV();     // Call To AGV To Come
void Send_GIVE2_To_AGV();     // Unload Magazine
void Send_TAKE2_To_AGV();     // Send To AGV
void Send_RDY2_To_AGV();
void Send_ERRO2_To_AGV();
void Send_RST_2_To_AGV();
void Send_ABOR2_To_AGV();
void Send_DONE2_To_AGV();

// This Is Receive From AGV
// Station 1
void Receive_AGV_CALL1();
void Receive_AGV_GIVE1();
void Receive_AGV_TAKE1();
void Receive_AGV_PASS1();   // Send To AGV
void Receive_AGV_FAIL1();   // Send To AGV
void Receive_AGV_Error1();  // Send To AGV
void Receive_AGV_Reset1();  // Send To AGV
void Receive_AGV_Abort1();


// Station2
void Receive_AGV_CALL2();
void Receive_AGV_GIVE2();
void Receive_AGV_TAKE2();
void Receive_AGV_PASS2();   // Send To AGV
void Receive_AGV_FAIL2();   // Send To AGV
void Receive_AGV_Error2();  // Send To AGV
void Receive_AGV_Reset2();  // Send To AGV
void Receive_AGV_Abort2();








// Scanners
void Start_Scan_At_Com1();
void Start_Scan_At_Com2();
void Start_Scan_At_Com3();
void Start_Scan_At_Com4();
void Stop_Scan_At_Com1();
void Stop_Scan_At_Com2();
void Stop_Scan_At_Com3();
void Stop_Scan_At_Com4();
void Send_Scanner1_Data_To_Com6();
void Send_Scanner2_Data_To_Com6();

// Output To COM4 Command
void Run_AC1_CCW();
void Run_AC1_CW();
void Run_AC2_CCW();
void Run_AC2_CW();
void Run_AC3_CCW();
void Run_AC3_CW();
void Run_AC4_CCW();
void Run_AC4_CW();
void Run_AC1_OFF();
void Run_AC2_OFF();
void Run_AC3_OFF();
void Run_AC4_OFF();

void VAL1_ON();
void VAL2_ON();
void VAL3_ON();
void VAL4_ON();
void VAL5_ON();
void VAL6_ON();
void VAL1_OFF();
void VAL2_OFF();
void VAL3_OFF();
void VAL4_OFF();
void VAL5_OFF();
void VAL6_OFF();

void RD_SLAVE_SEN();
void SEND_E_STOP();

void PRO1();
void PRO2();
void PRO3();
void PRO4();
void PRO5();
void PRO6();


#endif /* INC_COM_SERIAL_H_ */
