/*
 * Commands.c
 *
 *  Created on: Jul 7, 2026
 *      Author: LGKhaw
 */

#include "stdio.h"
#include "stdlib.h"
#include <stdint.h>
#include "Variables.h"
#include "PORT_MACRO.h"
#include "stm32f4xx_hal.h"
//#include "motor_control.h"

#include "Motor.h"

//#include "Com_Serial.h"

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart6;

extern void Run_AC1_CCW();
extern void Run_AC1_CW();
extern void Run_AC2_CCW();
extern void Run_AC2_CW();
extern void Run_AC3_CCW();
extern void Run_AC3_CW();
extern void Run_AC4_CCW();
extern void Run_AC4_CW();
extern void Run_AC1_OFF();
extern void Run_AC2_OFF();
extern void Run_AC3_OFF();
extern void Run_AC4_OFF();


extern void VAL1_ON();
extern void VAL2_ON();
extern void VAL3_ON();
extern void VAL4_ON();
extern void VAL5_ON();
extern void VAL6_ON();
extern void VAL1_OFF();
extern void VAL2_OFF();
extern void VAL3_OFF();
extern void VAL4_OFF();
extern void VAL5_OFF();
extern void VAL6_OFF();

extern void RD_SLAVE_SEN();
extern void SEND_E_STOP();
extern void READ_SLAVE_INPUT();
extern void Check_Flags_To_Trigger_SlaveIO();   // OUTPUTs
extern void TRIGGER_R();

extern void Start_Scan_At_Com1();
extern void Stop_Scan_At_Com1();
extern void Start_Scan_At_Com4();
extern void Stop_Scan_At_Com4();
extern void COM_RCV();

//extern void Send_Call_AGV();
//extern void Send_Give_AGV();
//extern void Send_Take_AGV();
//extern void Send_LDONE_AGV();
//extern void Send_RDONE_AGV();
//extern void Send_LDONE_AGV();     // Send To AGV
//extern void Send_LDON_AGV();     // Send To AGV
//extern void Send_AGV_NOT_OK();
//extern void Send_AGV_FAIL(); // Send To AGV
//extern void Send_AGV_PASS(); // Send To AGV
//extern void Send_RDY1_To_AGV();
//extern void Send_RDY2_To_AGV();

//extern void Send_CALL1_To_AGV();     // Call To AGV To Come
//extern void Send_GIVE1_To_AGV();     // Unload Magazine
//extern void Send_TAKE1_To_AGV();     // Send To AGV
//extern void Send_RDY1_To_AGV();
//extern void Send_ERRO1_To_AGV();
//extern void Send_RST_1_To_AGV();
//
//// Station 2
//extern void Send_CALL2_To_AGV();     // Call To AGV To Come
//extern void Send_GIVE2_To_AGV();     // Unload Magazine
//extern void Send_TAKE2_To_AGV();     // Send To AGV
//extern void Send_RDY2_To_AGV();
//extern void Send_ERRO2_To_AGV();
//extern void Send_RST_2_To_AGV();

extern void Send_PASS1_To_AGV();
extern void Send_FAIL1_To_AGV();
extern void Send_CALL1_To_AGV();     // Call To AGV To Come
extern void Send_GIVE1_To_AGV();     // Unload Magazine
extern void Send_TAKE1_To_AGV();     // Send To AGV
extern void Send_RDY1_To_AGV();
extern void Send_ERRO1_To_AGV();
extern void Send_RST_1_To_AGV();
extern void Send_ABOR1_To_AGV();
extern void Send_DONE1_To_AGV();

// Station 2
extern void Send_PASS2_To_AGV();
extern void Send_FAIL2_To_AGV();
extern void Send_CALL2_To_AGV();     // Call To AGV To Come
extern void Send_GIVE2_To_AGV();     // Unload Magazine
extern void Send_TAKE2_To_AGV();     // Send To AGV
extern void Send_RDY2_To_AGV();
extern void Send_ERRO2_To_AGV();
extern void Send_RST_2_To_AGV();
extern void Send_ABOR2_To_AGV();
extern void Send_DONE2_To_AGV();

// This Is Receive From AGV
// Station 1
extern void Receive_AGV_CALL1();
extern void Receive_AGV_GIVE1();
extern void Receive_AGV_TAKE1();
extern void Receive_AGV_PASS1();   // Send To AGV
extern void Receive_AGV_FAIL1();   // Send To AGV
extern void Receive_AGV_Error1();  // Send To AGV
extern void Receive_AGV_Reset1();  // Send To AGV
extern void Receive_AGV_Abort1();


// Station2
extern void Receive_AGV_CALL2();
extern void Receive_AGV_GIVE2();
extern void Receive_AGV_TAKE2();
extern void Receive_AGV_PASS2();   // Send To AGV
extern void Receive_AGV_FAIL2();   // Send To AGV
extern void Receive_AGV_Error2();  // Send To AGV
extern void Receive_AGV_Reset2();  // Send To AGV
extern void Receive_AGV_Abort2();









// Break 16bits To 2 Byte
////	 portValue = ~(GPIOD->IDR);
////	 SensorData16[0] =~(GPIO_ReadInputData(GPIOD));   // Read Port D INPUT (16 Bits)
////	 TEMP8A=SensorData16[0] & 0x00FF;
////	 TEMP8B=(SensorData16[0] & 0xFF00) >>8;

void READ_SENSORS_SLAVE_BOARD()
{
	   // 5 Have To Be Together
		  RD_SLAVE_SEN();        // Send Command To Slave Board
		  HAL_Delay(50);
		  COM_RCV();   // Check Communication Incoming And Process Data

		  READ_SLAVE_INPUT();    // Convert To Readable S_X0, S_X1, S_X2... For Readability Like PLC
		  HAL_Delay(20);
		  TRIGGER_R();           // After Setting S_X0, S_X1, S_x2.... , Will Trigger R0, R1... Register
		                         // If S_Xo No Change. Use These R Flags For Processing Work Flow.
		  Check_Flags_To_Trigger_SlaveIO();   // Send Output Command To Slave Board

		  HAL_Delay(20);  // For Testing. Need To Be Remove

}



// R36=1;    // Run_AC1_OFF();
// R37=1;    // Run_AC2_OFF();
// R38=1;    // Run_AC3_OFF();
// R39=1;    // Run_AC4_OFF();
// R40=1;    // Run_AC1_CCW();
// R41=1;    // Run_AC1_CW();
// R42=1;    // Run_AC2_CCW();
// R43=1;    // Run_AC2_CW();
// R44=1;    // Run_AC3_CCW();
// R45=1;    // Run_AC3_CW();
// R46=1;    // Run_AC4_CCW();
// R47=1;    // Run_AC4_CW();

// R48=1;    // VAL1_ON();
// R49=1;    // VAL2_ON();
// R50=1;    // VAL3_ON();
// R51=1;    // VAL4_ON();
// R52=1;    // VAL5_ON();
// R53=1;    // VAL6_ON();

// R54=1;    // VAL1_OFF();
// R55=1;    // VAL2_OFF();
// R56=1;    // VAL3_OFF();
// R57=1;    // VAL4_OFF();
// R58=1;    // VAL5_OFF();
// R59=1;    // VAL6_OFF();

// R61=1;    // SEND_E_STOP();



// *************************
// NOTE: REMEMBER TO REMOVE READ SENSOR DELAY TIME FOR TESTING!!!!
// *************************

void TEST_FLOW(void)
{

READ_SENSORS_SLAVE_BOARD();



// When Power Up, MCU Will Continuously Send CALL1 & CALL2 Every 3 Sec. Waiting For AGV To Reply CALL1 Or CALL2
// Upon Confirmation, MCU Will Just Wait TAKE1 Or TAKE2 From AGV. Then Will On Conveyer To Receive Magazine.



//****************************************************************************************************************
// Station1

if(R[25]==0 && R[23]==0 && R[70]==0)                      // If Sen4, Sen3, R[70]=0, Keep Calling Till AGV ACK
{
	if(MCU_Send_Call1_Flag==0 && AGV_Send_Call1_Flag==0)  // If Send Already, Then Don't Send
	{
		if(MR[0]==0)
		{
		Send_CALL1_To_AGV();  // CALL1 AGV
		MR[0]=1;
		}
	}

	if(MCU_Send_Call1_Flag==1 && AGV_Send_Call1_Flag==0)  // MCU Auto Send Every 3 Seconds Till Receive.
	{
	  if(TIMER[50] >=3000)          // TIMER 50
	 	  {
		      TIMER[50]=0;
		      Send_CALL1_To_AGV();  // CALL1 AGV
	 	  }
	}


	if(AGV_Send_Take1_Flag==1)     // AGV Reply CALL1.
	{
		if(MR[1]==0)               // Cut Off After Send
		{
			Send_TAKE1_To_AGV();
			MR[1]=1;
		}


		if(AGV_Send_Take1_Flag==0) // Not Receive, Retry
		{
			  if(TIMER[51] >=10000)      // TIMER 51
			 	  {
				      TIMER[51]=0;
				      Send_TAKE1_To_AGV();   // When Received Reply Back
			 	  }
		}

		if(AGV_Send_Take1_Flag==1) // Have Reply, Go Next Process
		{
			Send_TAKE1_To_AGV();     // When Received Reply Back
			Run_AC2_CW();            // Run AC2 Motor
			VAL2_ON();               // On V2 Valve
			Start_Scan_At_Com1();    // Start Scan
			R[70]=1;                 // Start Process New Process & Stop This Process
			MR[0]=0;
			MR[1]=0;
			AGV_Send_Take1_Flag=0;
		}


	}

}


// PROCESS 1 - OK
// OFF VALVE 3
// ON AC2 CW
// Scan Barcode At COM1


if(R[70]==1 && R[71]==0)   // Process Flag R[70] On
{
   READ_SENSORS_SLAVE_BOARD();

   if(R[25]==1 && R[70]==0)   // Start Scanning When Sensor4 Blocked
   {
	if(MR[0]==0)
	{
		Scan1_Rcv_Flg=0;
		AGV_Send_Pass1_Flag=0;   // Reset AGV Pass/Fail Flags
		AGV_Send_Fail1_Flag=0;
		Start_Scan_At_Com1();    // Start Scan Send Another Time Is Ok

        HAL_Delay(100);
	    MR[0]=1;
	}

   }

	if(R[25]==1 && R[23]==1)     // When Sen4 And Sen3 Blocked, Stop AC2 Motor
	{
		if(MR[1]==0)
		{
		  Run_AC2_OFF(); R[0]=1; //Here
		  Stop_Scan_At_Com1();    // Stop Scan. If Can Capture, It Is Also Automatically Off
		  MR[1]=1;
		}
	}
	//OK until here

	if(Scan1_Rcv_Flg)
	{
		HAL_UART_Transmit(&huart6, Gen_Mem1, Scanner1_Rcv_Cntr, 4000);  // Trx Com1 Data To COM6
        HAL_Delay(50);
        Scan1_Rcv_Flg=0;    // Clear Scanner Flag Received When Reply From Scanner
	}

	//AGV_Reply_Pass_Flag=1;   // Come From COM 6  ??? NO REPLY???
    if(AGV_Send_Pass1_Flag==1)
    {
    	MR[0]=0;  // Clear Send Command Interlock

        if(MR[10]==0)
        {
    	Send_PASS1_To_AGV();   // Echo Back
		HAL_Delay(20);
		Send_DONE1_To_AGV();
		HAL_Delay(20);
		MR[10]=1;
        }


        if(R[19]==0)     // If Sen1 Not Block Then Do Below
        {
		   Run_AC2_CW();
		   Run_AC1_CW();
		   VAL2_OFF();
		   AGV_Send_Pass1_Flag=0;

		   R[71]=1; // Moved up here
       }


        //R[71]=1;  // Condition Met. Go Next Process 2
    }

//Here OK

    if(AGV_Send_Fail1_Flag==1 && Buzzer==0)  //
	{
		if(MR[1]==0)
		{
			Send_FAIL1_To_AGV();   // Echo Back
			HAL_Delay(20);
			Send_DONE1_To_AGV();
		    HAL_Delay(20);
		    Buzzer=1;
		    MR[1]=1;
		}

		Buzzer=1;  // Can Be Use As Error Flag
        // Put Condition Here. Recovery
		// Please Clear MR[0], MR[1] After Recovery
	}

    // System Sent Reset Command After Clearing Fail
    if(AGV_Send_Reset1_Flag==1)  //
 	{
 		if(MR[1]==0)
 		{
 			Send_RST_1_To_AGV();   // Echo Back
 			HAL_Delay(20);
 			Send_DONE1_To_AGV();
 		    HAL_Delay(20);

 		    R[23]=0;
 		    R[25]=0;
 		    R[70]=0;
 		    MR[1]=0;
 		    MR[1]=0;
 		    MR[10]=0;
		    Buzzer=0;
 		    AGV_Send_Fail1_Flag=0;
 		    AGV_Send_Reset1_Flag=0;


 		}

 		Buzzer=1;  // Can Be Use As Error Flag
         // Put Condition Here. Recovery

 	}

}



// PROCESS 2
// Sen4 On, Sen3 On, AGV Replied OK
// VAL3_ON, STOP AC2 MOTOR
if(R[71]==1 && R[72]==0)    // Sen4 On & Sen3 On &  & R12 Off & AGV_OK. Now 1
{

	READ_SENSORS_SLAVE_BOARD();
//Latching Sensor, Sensor definitely get triggered, even though stopped by sensor.
//Solve by only Turning off Motor when it is out of R[23] range. How to know if it is out of R[23] Range

	if(R[72]==0 && R[21] == 1 && R[19] == 1 && R[73]==0) //Check Sensor Sen1 & Sen2 if blocked
	{
		if(MR[2]==0)
		{
			Run_AC2_OFF();                      // Stop AC2 Motor  //Here //
			Run_AC1_OFF();
			VAL2_ON();
			MR[2]=1;
		}
//		MR[0]=0;
//		MR[1]=0;
		MR[2]=0;
//		MR[10] = 0;
//		R[23]=0;
//		R[25]=0;
//		R[70]=0;
		R[71]=0;
//
		R[73]=1;
//
//		AGV_Send_Call1_Flag = 0;
	}



}  // Done OK


// Start Process 3
if(R[19]==1)
{
       if(S_X9==0 && S_X11==0)      // Wait Here Till Magazine Is Removed
       {
    		  if(TIMER[29] >=2000)
    		 	  {
    			     TIMER[29]=0;

    			     R[19]=0;      // Clear Sensor1 Flag
    			     R[21]=0;      // Clear Sensor2 Flag
    			     //R[71]=0;
    			     R[73]=0;
    		 	  }
       }

       if(!S_X9==0)
        {
    	   TIMER[29]=0;
        }
}

//Error check part.Disabled
//if(R[25] == 1)
//{
//	if(R[23] == 0 && TIMER[31]>7000)
//	{
//		R[99] = 1; //Error check
//	}
//
//	if(R[23] == 1)
//	{
//		TIMER[31] = 0;
//	}
//}

// If Sensor3 Unblocked, Reset Station1 Process
if(R[23]==1)
{
       if(S_X13==0 && S_X15==0)
       {
    		  if(TIMER[30] >=2000)
    		 	  {
    			     TIMER[30]=0;

    			     R[25]=0;
    			     R[23]=0;

    			     MR[0] = 0;
    			     MR[1] = 0;
    			     MR[10] = 0;

    			     R[70]=0;

    			     AGV_Send_Call1_Flag = 0;

    		 	  }
       }

       if(!S_X13==0)
        {
    	   TIMER[30]=0;
        }
}


//if(R[73]==1 && R[74]==0 && R[75]==0)    // SEN3 UNBLOCK
//{
//    // END PROCESS ON LEFT SIDE
//
//}











//
//// PROCESS 2
//if(R81==1 && R15==1 && R12==0)    // Sen3 Block   R12=S_X2
//{
//	R17=0;      // Clear Sensor S_X7 Flag As Magazine Leave Station
//
//	Stop_Scan_At_Com4();            // Stop Scan
//
//	Run_AC2_OFF();
//	Run_AC1_OFF();
//
//	READ_SENSORS_SLAVE_BOARD();
//
//R15=0;
//
//}
//




}  // End


//For 2nd Station
void TEST_FLOW_2(void)
{

	READ_SENSORS_SLAVE_BOARD();

// FOR TESTING. NEED TO BE REMOVE
// For Testing Use Only To On Conveyer 1st Section
// Then Magazine Needs To Block S_X7 Sensor 4
//

// Remove or Add R[17] With Take_AGV_Flag=1 From AGV; For Testing
// Compare CALL_TAKE[4] = {"TAKE"}; At COM6-AGV
// For Testing Only. Both Can
//R[70] -> R[100], R[71] -> R[101], R[72] -> R[102], R[73] -> R[103]
//MR[0] -> MR[20], MR[1] -> MR[21], MR[10] -> MR[30], MR[2] -> MR[22]
//TIMER[50] -> TIMER[40], TIMER[51] -> TIMER[41], Timer[29] -> Timer[42], Timer[30] -> Timer[43]

	if(R[11]==0 && R[13]==0 && R[100]==0)                     // If Sen8, Sen7 Keep Calling Till AGV ACK
	{
		if(MCU_Send_Call2_Flag==0 && AGV_Send_Call2_Flag==0)  // If Send Already, Then Don't Send
		{
			if(MR[20]==0)
			{
			Send_CALL2_To_AGV();  // CALL1 AGV
			MR[20]=1;
			}
		}

		if(MCU_Send_Call2_Flag==1 && AGV_Send_Call2_Flag==0)  // MCU Auto Send Every 3 Seconds Till Receive.
		{
		  if(TIMER[40] >=3000)      // TIMER 50
			  {
				  TIMER[40]=0;
				  Send_CALL2_To_AGV();  // CALL1 AGV
			  }
		}

		if(AGV_Send_Take2_Flag==1)     // AGV Reply CALL1.
		{
			if(MR[21]==0)      // Cut Off After Send
			{
				Send_TAKE2_To_AGV();
				MR[21]=1;
			}


			if(AGV_Send_Take2_Flag==0) // Not Receive, Retry
			{
				  if(TIMER[41] >=10000)      // TIMER 51
					  {
						  TIMER[41]=0;
						  Send_TAKE2_To_AGV();   // When Received Reply Back
					  }
			}

			if(AGV_Send_Take2_Flag==1) // Have Reply, Go Next Process
			{
				Send_TAKE2_To_AGV();   // When Received Reply Back
				Run_AC3_CW();          // Run AC2 Motor
				VAL5_ON();
				Start_Scan_At_Com4();    // Start Scan  //NOTE DK WHAT TO CHANGE TO. currently change to com4, was com1
				R[100]=1;                 // Start Process New Process & Stop This Process
				MR[20]=0;
				MR[21]=0;
				AGV_Send_Take2_Flag=0;
			}
		}
	}




// PROCESS 1 - OK
// OFF VALVE 3
// ON AC2 CW
// Scan Barcode At COM1


	if(R[100]==1 && R[101]==0)   // Put In AGV Command Ready  Now Replace With R70
	{
	   READ_SENSORS_SLAVE_BOARD();

	   if(R[11]==1 && R[100]==0)   // Start Scanning When Sensor4 Blocked
	   {
		if(MR[20]==0)
		{
			// Clear All The Results Before Going Into Scan Check
			Scan2_Rcv_Flg=0;
			AGV_Send_Pass2_Flag=0;
			AGV_Send_Fail2_Flag=0;
			Start_Scan_At_Com4();    // Start Scan Send Another Time Is Ok

			HAL_Delay(100);

			MR[20]=1;
		}

	   }

		if(R[11]==1 && R[13]==1)     // When Sen4 And Sen3 Blocked, Stop AC2 Motor
		{
			if(MR[21]==0)
			{
			  Run_AC3_OFF();
			  Stop_Scan_At_Com4();    // Stop Scan. If Can Capture, It Is Also Automatically Off
			  MR[21]=1;
			}
		}

		if(Scan2_Rcv_Flg)
		{                             //This one changed from Gen_Mem1 to Gen_Mem2
			HAL_UART_Transmit(&huart6, Gen_Mem2, Scanner2_Rcv_Cntr, 4000);  // Trx Com1 Data To COM6
			HAL_Delay(50);
			Scan2_Rcv_Flg=0;    // Clear Scanner Flag Received When Reply From Scanner
		}

		//AGV_Reply_Pass_Flag=1;   // Come From COM 6  ??? NO REPLY???
		if(AGV_Send_Pass2_Flag==1)
		{
			MR[20]=0;  // Clear Send Command Interlock

			if(MR[30]==0)
			{
			Send_PASS2_To_AGV();   // Echo Back
			HAL_Delay(20);
			Send_DONE2_To_AGV();
			HAL_Delay(20);
			MR[30]=1;
			}

			if(R[17]==0)
			{
			   Run_AC3_CW();
			   Run_AC4_CW();
			   VAL5_OFF();
			   AGV_Send_Pass2_Flag=0;

			   R[101]=1; //Moved up here
		   }
	//Go Next Process 2
		}

	//Here OK
									//Check this buzzer.
		if(AGV_Send_Fail2_Flag==1 && Buzzer==0)  //
		{
			if(MR[21]==0)
			{
				Send_FAIL2_To_AGV();   // Echo Back
				HAL_Delay(20);
				Send_DONE2_To_AGV();
				HAL_Delay(20);
				Buzzer=1;
				MR[21]=1;
			}

			Buzzer=1;  // Can Be Use As Error Flag
			// Put Condition Here. Recovery
			// Please Clear MR[0], MR[1] After Recovery
		}

		// System Sent Reset Command After Clearing Fail
		if(AGV_Send_Reset2_Flag==1)  //
		{
			if(MR[21]==0)
			{
				Send_RST_2_To_AGV();   // Echo Back  //Was Send_RST_1_To_AGV, but Send_RST_2_To_AGV does not exist in Com_Serial.c
				HAL_Delay(20);
				Send_DONE2_To_AGV();
				HAL_Delay(20);

				R[13]=0;
				R[11]=0;
				R[100]=0;
				MR[21]=0;
				Buzzer=0;
				AGV_Send_Fail2_Flag=0;
				AGV_Send_Reset2_Flag=0;


			}

			Buzzer=1;  // Can Be Use As Error Flag
			 // Put Condition Here. Recovery
			// Please Clear MR[0], MR[1] After Recovery
		}

	}

//

// PROCESS 2
// Sen4 On, Sen3 On, AGV Replied OK
// VAL3_ON, STOP AC2 MOTOR
	if(R[101]==1 && R[102]==0)    // Sen4 On & Sen3 On &  & R12 Off & AGV_OK. Now 1
	{

		READ_SENSORS_SLAVE_BOARD();
	//Latching Sensor, Sensor definitely get triggered, even though stopped by sensor.
	//Solve by only Turning off Motor when it is out of R[23] range. How to know if it is out of R[23] Range

		if(R[102]==0 && R[15] == 1 && R[17] == 1 && R[103]==0) //Check Sensor Sen4 On, Sen3 On  R[25] is Sen4, R[23] is Sen3 R[23] = 1 if blocked
		{
			if(MR[22]==0)
			{
				Run_AC3_OFF();                      // Stop AC2 Motor  //Here //
				Run_AC4_OFF();
				VAL5_ON();
				MR[22]=1;
			}

			//MR[20]=0;
			//MR[21]=0;
			MR[22]=0;
			//MR[30] = 0;
//			R[13]=0;
//			R[11]=0;
			//R[100]=0;  //All these moved down to reset when R[13] is no longer blocked
			R[101]=0;

			R[103]=1;

			//AGV_Send_Call2_Flag = 0;
		}

	// UNTIL HERE IS OK

	}  // Done OK


// Start Process 3
// Retract Valve V3, Run AC mMotor 2
	if(R[17]==1)
	{
		if(S_X7==0 && S_X5==0)
		{
			if(TIMER[42] >=5000)
			{
				TIMER[42]=0;

				R[15]=0;
				R[17]=0;
				//R[71]=0;
				R[103]=0;
			}
		}

		if(!S_X7==0)
		{
			TIMER[42]=0;
		}

	}

	if(R[13]==1)
	{
		if(S_X3==0 && S_X5==0)
	    {
			if(TIMER[43] >=2000)
	    	{
	    		TIMER[43]=0;

	    		R[11]=0;
	    		R[13]=0;

	    		MR[20] = 0;
	    		MR[21] = 0;
	    		MR[30] = 0;

	    		R[100]=0;

	    	    AGV_Send_Call2_Flag = 0;

	    	}
	      }

	    if(!S_X3==0)
	    {
	    	TIMER[43]=0;
	    }
	}

}  // End

//EndOfProcess Station2.

#define Command_Send_Delay  20

void Check_Flags_To_Trigger_SlaveIO()
{
	if(R[36]==1) { Run_AC1_OFF(); R[36]=0; HAL_Delay(Command_Send_Delay); }
	//if(R[37]==1) { Run_AC2_OFF(); R[37]=0; HAL_Delay(Command_Send_Delay); } //Here
	if(R[38]==1) { Run_AC3_OFF(); R[38]=0; HAL_Delay(Command_Send_Delay); }
	if(R[39]==1) { Run_AC4_OFF(); R[39]=0; HAL_Delay(Command_Send_Delay); }
	if(R[40]==1) { Run_AC1_CCW(); R[40]=0; HAL_Delay(Command_Send_Delay); }
	if(R[41]==1) { Run_AC1_CW();  R[41]=0; HAL_Delay(Command_Send_Delay); }
	if(R[42]==1) { Run_AC2_CCW(); R[42]=0; HAL_Delay(Command_Send_Delay); }
	if(R[43]==1) { Run_AC2_CW();  R[43]=0; HAL_Delay(Command_Send_Delay); }
	if(R[44]==1) { Run_AC3_CCW(); R[44]=0; HAL_Delay(Command_Send_Delay); }
	if(R[45]==1) { Run_AC3_CW();  R[45]=0; HAL_Delay(Command_Send_Delay); }
	if(R[46]==1) { Run_AC4_CCW(); R[46]=0; HAL_Delay(Command_Send_Delay); }
	if(R[47]==1) { Run_AC4_CW();  R[47]=0; HAL_Delay(Command_Send_Delay); }




	if(R[48]==1) { VAL1_ON(); R[48]=0; HAL_Delay(Command_Send_Delay); }
	if(R[49]==1) { VAL2_ON(); R[49]=0; HAL_Delay(Command_Send_Delay); }
	if(R[50]==1) { VAL3_ON(); R[50]=0; HAL_Delay(Command_Send_Delay); }
	if(R[51]==1) { VAL4_ON(); R[51]=0; HAL_Delay(Command_Send_Delay); }
	if(R[52]==1) { VAL5_ON(); R[52]=0; HAL_Delay(Command_Send_Delay); }
	if(R[53]==1) { VAL6_ON(); R[53]=0; HAL_Delay(Command_Send_Delay); }

	if(R[54]==1) { VAL1_OFF(); R[54]=0; HAL_Delay(Command_Send_Delay); }
	if(R[55]==1) { VAL2_OFF(); R[55]=0; HAL_Delay(Command_Send_Delay); }
	if(R[56]==1) { VAL3_OFF(); R[56]=0; HAL_Delay(Command_Send_Delay); }
	if(R[57]==1) { VAL4_OFF(); R[57]=0; HAL_Delay(Command_Send_Delay); }
	if(R[58]==1) { VAL5_OFF(); R[58]=0; HAL_Delay(Command_Send_Delay); }
	if(R[59]==1) { VAL6_OFF(); R[59]=0; HAL_Delay(Command_Send_Delay); }

	if(R[60]==1) { RD_SLAVE_SEN(); R[60]=0; HAL_Delay(Command_Send_Delay); }
//	if(R[61]==1) { SEND_E_STOP(); R[61]=0; HAL_Delay(Command_Send_Delay); }
//	if(R[62]==1) { motor_control_process(); R[62]=0; HAL_Delay(Command_Send_Delay); }


}


#define  SEN_Delay_Time  50

#define  SEN_Delay_Time1  300

void TRIGGER_R()
{
// IN1 With Timer 10 ***********
	  if(S_X0)  // SET
	  {
	  	if(TIMER[10] >= SEN_Delay_Time)
	  	{
	  		TIMER[10]=0;
	  		R[10]=1;
	  	}
	  }
	  if(!S_X0)  //RESET
	  {
	  	TIMER[10]=0;

	  }


// IN2 With Timer 11 **********
	  if(S_X1)  // SET
	  {
	  	if(TIMER[11] >= SEN_Delay_Time)
	  	{
	  		TIMER[11]=0	;
	  		R[11]=1;
	  	}
	  }
	  if(!S_X1)  // RESET
	  {
	  	TIMER[11]=0;
	  }

// IN3 With Timer 12 **********
	  if(S_X2)  // SET
	  {
	  	if(TIMER[12] >= SEN_Delay_Time1)
	  	{
	  		TIMER[12]=0;
	  		R[12]=1;
	  	}
	  }
	  if(!S_X2)  // RESET
	  {
	  	TIMER[12]=0;

	  }

// IN4 With Timer 13 **********
	  if(S_X3)  // SET
	  {
	  	if(TIMER[13] >= SEN_Delay_Time)
	  	{
	  		TIMER[13]=0;
	  		R[13]=1;
	  	}
	  }
	  if(!S_X3)  // RESET
	  {
	  	TIMER[13]=0;
	  }

// IN5 With Timer 14 **********
	  if(S_X4)  // SET
	  {
	  	if(TIMER[14] >= SEN_Delay_Time1)
	  	{
	  		TIMER[14]=0;
	  		R[14]=1;
	  	}
	  }
	  if(!S_X4)  // RESET
	  {
	  	TIMER[14]=0;
	  }

// IN6 With Timer 15 **********
	  if(S_X5)  // SET
	  {
	  	if(TIMER[15] >= SEN_Delay_Time)
	  	{
	  		TIMER[15]=0;
	  		R[15]=1;
	  	}
	  }
	  if(!S_X5)  // RESET
	  {
	  	TIMER[15]=0;

	  }

// IN7 With Timer 16 ***********
	  	  if(S_X6)  // SET
	  	  {
	  	  	if(TIMER[16] >= SEN_Delay_Time1)
	  	  	{
	  	  		TIMER[16]=0;
	  	  	    R[16]=1;
	  	  	}
	  	  }
	  	  if(!S_X6)  //RESET
	  	  {
	  	  	TIMER[16]=0;

	  	  }

// IN8 With Timer 17 **********
	  	  if(S_X7)  // SET
	  	  {
	  	  	if(TIMER[17] >=SEN_Delay_Time)
	  	  	{
	  	  		TIMER[17]=0;
	  	      	R[17]=1;
	  	  	}
	  	  }
	  	  if(!S_X7)  // RESET
	  	  {
	  	  	TIMER[17]=0;

	  	  }

// IN9 With Timer 18 **********
	  	  if(S_X8)  // SET
	  	  {
	  	  	if(TIMER[18] >=SEN_Delay_Time1)
	  	  	{
	  	  		TIMER[18]=0;
	  	  	    R[18]=1;
	  	  	}
	  	  }
	  	  if(!S_X8)  // RESET
	  	  {
	  	  	TIMER[18]=0;
	  	  }

// IN10 With Timer 19 **********
	  	  if(S_X9)  // SET
	  	  {
	  	  	if(TIMER[19] >=SEN_Delay_Time)
	  	  	{
	  	  		TIMER[19]=0;
	  	  	    R[19]=1;
	  	  	}
	  	  }
	  	  if(!S_X9)  // RESET
	  	  {
	  	  	TIMER[19]=0;
	  	  }

// IN11 With Timer 20 **********
	  	  if(S_X10)  // SET
	  	  {
	  	  	if(TIMER[20] >=SEN_Delay_Time1)
	  	  	{
	  	  		TIMER[20]=0;
	  	  	    R[20]=1;
	  	  	}
	  	  }
	  	  if(!S_X10)  // RESET
	  	  {
	  	  	TIMER[20]=0;
	  	  }

// IN12 With Timer 21 **********
	  	  if(S_X11)  // SET
	  	  {
	  	  	if(TIMER[21] >=SEN_Delay_Time)
	  	  	{
	  	  		TIMER[21]=0;
	  	  	    R[21]=1;
	  	  	}
	  	  }
	  	  if(!S_X11)  // RESET
	  	  {
	  	  	TIMER[21]=0;
	  	  }

// IN13 With Timer 22 **********

	  	  if(S_X12)  // SET
	  	  {
	  		  if(TIMER[22] >=SEN_Delay_Time1)
	  		  {
	  			  TIMER[22]=0;
	  			  R[22]=1;
	  		  }
	  	  }

	  	  if(!S_X12)  // RESET
	  	  {
	  		  TIMER[22]=0;
	  	  }

// IN14 With Timer 23 **********

	  	  if(S_X13)  // SET
	  	  {
	  		  if(TIMER[23] >=SEN_Delay_Time)
	  		  {
	  			  TIMER[23]=0;
	  			  R[23]=1;
	  		  }
	  	  }
	  	  if(!S_X13)  // RESET
	  	  {
	  		  TIMER[23]=0;
	  	  }

// IN14 With Timer 24 **********

	  	  if(S_X14)  // SET
	  	  {
	  		  if(TIMER[24] >=SEN_Delay_Time)
	  		  {
	  			  TIMER[24]=0;
	  			  R[24]=1;
	  		  }
	  	  }
	  	  if(!S_X14)  // RESET
	  	  {
	  		  TIMER[24]=0;
	  	  }

// IN15 With Timer 25 **********
	  	  if(S_X15)  // SET
	  	  {
	  		  if(TIMER[25] >=SEN_Delay_Time)
	  		  {
	  			  TIMER[25]=0;
	  			  R[25]=1;
	  		  }
	  	  }
	  	  if(!S_X15)  // RESET
	  	  {
	  		  TIMER[25]=0;
	  	  }


}


void READ_SLAVE_INPUT()
{
//	uint8_t TEMP8A, TEMP8B;

	 TEMP8B=~(Slave_Sen_Data16[0] & 0x00FF);
	 TEMP8A=~(Slave_Sen_Data16[0] & 0xFF00) >>8;
	 AGV_SENSOR_VALUE[0]=~(TEMP8B);  // This AGV_SENSOR_VALUE 0, 1 Is Save And Transmit To AGV When Called By AGV
	 AGV_SENSOR_VALUE[1]=~(TEMP8A);

	 if((TEMP8A&0x01)==0) { S_X0=1; }
	 else  { S_X0=0; }

	 if((TEMP8A&0x02)==0) { S_X1=1; }
	 else        { S_X1=0; }

	 if((TEMP8A&0x04)==0) { S_X2=1; }
	 else        { S_X2=0; }

	 if((TEMP8A&0x08)==0) { S_X3=1; }
	 else        { S_X3=0; }

	 if((TEMP8A&0x10)==0) { S_X4=1; }
	 else        { S_X4=0; }

 	 if((TEMP8A&0x20)==0) { S_X5=1; }
 	 else        { S_X5=0; }

 	 if((TEMP8A&0x40)==0) { S_X6=1; }
 	 else        { S_X6=0; }

 	 if((TEMP8A&0x80)==0) { S_X7=1; }
 	 else        { S_X7=0; }

 	    if((TEMP8B&0x01)==0) { S_X8=1; }
 	    else        { S_X8=0; }

 	    if((TEMP8B&0x02)==0) { S_X9=1; }
 	    else        { S_X9=0; }

 	    if((TEMP8B&0x04)==0) { S_X10=1; }
 	    else        { S_X10=0; }

 	    if((TEMP8B&0x08)==0) { S_X11=1; }
 	    else        { S_X11=0; }

 	    if((TEMP8B&0x10)==0) { S_X12=1; }
 	    else        { S_X12=0; }

 	    if((TEMP8B&0x20)==0) { S_X13=1; }
 	    else        { S_X13=0; }

 	    if((TEMP8B&0x40)==0) { S_X14=1; }
 	    else        { S_X14=0; }

 	    if((TEMP8B&0x80)==0) { S_X15=1; }
 	    else        { S_X15=0; }

}

