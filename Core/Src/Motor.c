/*
 * Motor.c
 *
 *  Created on: Jul 12, 2026
 *      Author: J
 */

#include "stm32f4xx_hal.h"
#include "Motor.h"

MotorParam Motor_1 = {0};
MotorParam Motor_2 = {0};
MotorParam Motor_3 = {0};
MotorParam Motor_4 = {0};

uint32_t global_pulse_flag_T3_CH1;
uint32_t global_pulse_flag_T3_CH2;
uint32_t global_pulse_flag_T3_CH3;
uint32_t global_pulse_flag_T3_CH4;


TIM_HandleTypeDef htim3;

//Change to Motor Pin Direction OUTPUT

#define MOTOR1_DIR_GPIO_Port    GPIOC
#define MOTOR1_DIR_Pin          GPIO_PIN_9

#define MOTOR2_DIR_GPIO_Port    GPIOB
#define MOTOR2_DIR_Pin          GPIO_PIN_3

#define MOTOR3_DIR_GPIO_Port    GPIOC
#define MOTOR3_DIR_Pin          GPIO_PIN_14

#define MOTOR4_DIR_GPIO_Port    GPIOC
#define MOTOR4_DIR_Pin          GPIO_PIN_15

//Sensors, Home, Limit INPUT

#define Motor1_Home_GPIO_Port	GPIOD
#define Motor1_Home_Pin			GPIO_PIN_2

#define Motor1_Limit_GPIO_Port	GPIOD
#define Motor1_Limit_Pin		GPIO_PIN_3

#define Motor2_Home_GPIO_Port	GPIOD
#define Motor2_Home_Pin			GPIO_PIN_4

#define Motor2_Limit_GPIO_Port	GPIOD
#define Motor2_Limit_Pin		GPIO_PIN_5

#define Motor3_Home_GPIO_Port	GPIOD
#define Motor3_Home_Pin			GPIO_PIN_7

#define Motor3_Limit_GPIO_Port	GPIOD
#define Motor3_Limit_Pin		GPIO_PIN_6

#define Motor4_Home_GPIO_Port	GPIOD
#define Motor4_Home_Pin			GPIO_PIN_9

#define Motor4_Limit_GPIO_Port	GPIOD
#define Motor4_Limit_Pin		GPIO_PIN_8

void Homing(void)
{
	static uint8_t HomingStarted = 0;

	static uint8_t Motor1Homed = 0;
	static uint8_t Motor2Homed = 0;
	static uint8_t Motor3Homed = 0;
	static uint8_t Motor4Homed = 0;

	/* Homing already completed */
	if(StartMotors == 1)
	{
		return;
	}

	/* Start all four motors only once */
	if(HomingStarted == 0)
	{
		HomingStarted = 1;

		Motor1Homed = 0;
		Motor2Homed = 0;
		Motor3Homed = 0;
		Motor4Homed = 0;

		/* Reset pulse counters */
		global_pulse_flag_T3_CH1 = 0;
		global_pulse_flag_T3_CH2 = 0;
		global_pulse_flag_T3_CH3 = 0;
		global_pulse_flag_T3_CH4 = 0;

		/*
		 * Prevent the normal pulse-finished callback from stopping
		 * the motors before the home sensors are reached.
		 */
		Motor_1.MotorD = 0xFFFFFFFF;
		Motor_2.MotorD = 0xFFFFFFFF;
		Motor_3.MotorD = 0xFFFFFFFF;
		Motor_4.MotorD = 0xFFFFFFFF;

		Motor_1.MotorMoveFlag = 0;
		Motor_2.MotorMoveFlag = 0;
		Motor_3.MotorMoveFlag = 0;
		Motor_4.MotorMoveFlag = 0;

		Motor_1.MotorDone = 0;
		Motor_2.MotorDone = 0;
		Motor_3.MotorDone = 0;
		Motor_4.MotorDone = 0;

		/*
		 * CW/home direction.
		 * This matches your existing negative/home direction:
		 * DIR = SET and MotorDir = 0.
		 */
		HAL_GPIO_WritePin(
			MOTOR1_DIR_GPIO_Port,
			MOTOR1_DIR_Pin,
			GPIO_PIN_SET
		);

		HAL_GPIO_WritePin(
			MOTOR2_DIR_GPIO_Port,
			MOTOR2_DIR_Pin,
			GPIO_PIN_SET
		);

		HAL_GPIO_WritePin(
			MOTOR3_DIR_GPIO_Port,
			MOTOR3_DIR_Pin,
			GPIO_PIN_SET
		);

		HAL_GPIO_WritePin(
			MOTOR4_DIR_GPIO_Port,
			MOTOR4_DIR_Pin,
			GPIO_PIN_SET
		);

		Motor_1.MotorDir = 0;
		Motor_2.MotorDir = 0;
		Motor_3.MotorDir = 0;
		Motor_4.MotorDir = 0;

		/* Motor 1 */
		if(HAL_GPIO_ReadPin(
			Motor1_Home_GPIO_Port,
			Motor1_Home_Pin) == GPIO_PIN_RESET)
		{
			Motor1Homed = 1;
			Motor_1.MotorBusy = 0;
		}
		else
		{
			Motor_1.MotorBusy = 1;
			HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_1);
		}

		/* Motor 2 */
		if(HAL_GPIO_ReadPin(
			Motor2_Home_GPIO_Port,
			Motor2_Home_Pin) == GPIO_PIN_RESET)
		{
			Motor2Homed = 1;
			Motor_2.MotorBusy = 0;
		}
		else
		{
			Motor_2.MotorBusy = 1;
			HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_2);
		}

		/* Motor 3 */
		if(HAL_GPIO_ReadPin(
			Motor3_Home_GPIO_Port,
			Motor3_Home_Pin) == GPIO_PIN_RESET)
		{
			Motor3Homed = 1;
			Motor_3.MotorBusy = 0;
		}
		else
		{
			Motor_3.MotorBusy = 1;
			HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_3);
		}

		/* Motor 4 */
		if(HAL_GPIO_ReadPin(
			Motor4_Home_GPIO_Port,
			Motor4_Home_Pin) == GPIO_PIN_RESET)
		{
			Motor4Homed = 1;
			Motor_4.MotorBusy = 0;
		}
		else
		{
			Motor_4.MotorBusy = 1;
			HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_4);
		}
	}

	/* Stop Motor 1 when its home sensor triggers */
	if(Motor1Homed == 0 &&
	   HAL_GPIO_ReadPin(
		   Motor1_Home_GPIO_Port,
		   Motor1_Home_Pin) == GPIO_PIN_RESET)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_1);

		global_pulse_flag_T3_CH1 = 0;
		Motor_1.MotorBusy = 0;
		Motor_1.MotorDone = 1;

		Motor1Homed = 1;
	}

	/* Stop Motor 2 when its home sensor triggers */
	if(Motor2Homed == 0 &&
	   HAL_GPIO_ReadPin(
		   Motor2_Home_GPIO_Port,
		   Motor2_Home_Pin) == GPIO_PIN_RESET)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_2);

		global_pulse_flag_T3_CH2 = 0;
		Motor_2.MotorBusy = 0;
		Motor_2.MotorDone = 1;

		Motor2Homed = 1;
	}

	/* Stop Motor 3 when its home sensor triggers */
	if(Motor3Homed == 0 &&
	   HAL_GPIO_ReadPin(
		   Motor3_Home_GPIO_Port,
		   Motor3_Home_Pin) == GPIO_PIN_RESET)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_3);

		global_pulse_flag_T3_CH3 = 0;
		Motor_3.MotorBusy = 0;
		Motor_3.MotorDone = 1;

		Motor3Homed = 1;
	}

	/* Stop Motor 4 when its home sensor triggers */
	if(Motor4Homed == 0 &&
	   HAL_GPIO_ReadPin(
		   Motor4_Home_GPIO_Port,
		   Motor4_Home_Pin) == GPIO_PIN_RESET)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_4);

		global_pulse_flag_T3_CH4 = 0;
		Motor_4.MotorBusy = 0;
		Motor_4.MotorDone = 1;

		Motor4Homed = 1;
	}

}


//Control the Motor with Motor_1.MotorMoveFlag = 1. If you want to Move Motor1, then set the Distance. Ex: Motor1(50000), means 50000 pulses in positive direction. Then trigger Motor_1.MotorMoveFlag
//If you want positive direction you put positive distance, if negative direction negative distance. Ex: Motor1(-50000), means 50000 pulses in negative direction.
void Motor1(int32_t Distance)
{
	if(Motor_1.MotorMoveFlag == 1 && Motor_1.MotorBusy == 1)
	{
		Motor_1.MotorMoveFlag = 0;
	}

	if(Motor_1.MotorMoveFlag == 1 && Motor_1.MotorBusy == 0)
	{
		global_pulse_flag_T3_CH1 = 0; //either add this here or add when u stop the PWM. When you hit the Home or Limit Sensor

		Motor_1.MotorDone = 0;

		Motor_1.MotorBusy = 1;

		if(Distance > 0)
		{
			// Swap Line 1 With 2 To Stop The PWM When Limit Or Home Sensor is Reached. The Direction Pin
			//1
			HAL_GPIO_WritePin(MOTOR1_DIR_GPIO_Port, MOTOR1_DIR_Pin, GPIO_PIN_RESET ); //Change here to change the direction. GPIO_PIN_SET -> GPIO_PIN_RESET if opposite

			Motor_1.MotorDir = 1; //Motor_1.MotorDir = 0 means the motor is traveling in the NEGATIVE direction. This flag is used in CheckLimit()

			Motor_1.MotorD = Distance;
		}
		else
		{
			// 2
			HAL_GPIO_WritePin(MOTOR1_DIR_GPIO_Port, MOTOR1_DIR_Pin, GPIO_PIN_SET ); //Change here to change the direction. GPIO_PIN_RESET -> GPIO_PIN_SET if opposite

			Motor_1.MotorDir = 0; //Motor_1.MotorDir = 1 means the motor is traveling in the POSITIVE direction

			Motor_1.MotorD = (uint32_t)(-Distance);
		}

		HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_1);

		Motor_1.MotorMoveFlag = 0;
	}
}

void Motor2(int32_t Distance)
{
	if(Motor_2.MotorMoveFlag == 1 && Motor_2.MotorBusy == 1)
	{
		Motor_2.MotorMoveFlag = 0;
	}

	if(Motor_2.MotorMoveFlag == 1 && Motor_2.MotorBusy == 0)
	{
		global_pulse_flag_T3_CH2 = 0;

		Motor_2.MotorDone = 0;

		Motor_2.MotorBusy = 1;

		if(Distance > 0)
		{
			HAL_GPIO_WritePin(MOTOR2_DIR_GPIO_Port, MOTOR2_DIR_Pin, GPIO_PIN_RESET );

			Motor_2.MotorDir = 1;

			Motor_2.MotorD = Distance;
		}
		else
		{
			HAL_GPIO_WritePin(MOTOR2_DIR_GPIO_Port, MOTOR2_DIR_Pin, GPIO_PIN_SET );

			Motor_2.MotorDir = 0;

			Motor_2.MotorD = (uint32_t)(-Distance);
		}

		HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_2);

		Motor_2.MotorMoveFlag = 0;
	}
}

void Motor3(int32_t Distance)
{
	if(Motor_3.MotorMoveFlag == 1 && Motor_3.MotorBusy == 1)
	{
		Motor_3.MotorMoveFlag = 0;
	}

	if(Motor_3.MotorMoveFlag == 1 && Motor_3.MotorBusy == 0)
	{
		global_pulse_flag_T3_CH3 = 0;

		Motor_3.MotorDone = 0;

		Motor_3.MotorBusy = 1;

		if(Distance > 0)
		{
			HAL_GPIO_WritePin(MOTOR3_DIR_GPIO_Port, MOTOR3_DIR_Pin, GPIO_PIN_RESET );

			Motor_3.MotorDir = 1;

			Motor_3.MotorD = Distance;
		}
		else
		{
			HAL_GPIO_WritePin(MOTOR3_DIR_GPIO_Port, MOTOR3_DIR_Pin, GPIO_PIN_SET );

			Motor_3.MotorDir = 0;

			Motor_3.MotorD = (uint32_t)(-Distance);
		}

		HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_3);

		Motor_3.MotorMoveFlag = 0;
	}
}

void Motor4(int32_t Distance)
{
	if(Motor_4.MotorMoveFlag == 1 && Motor_4.MotorBusy == 1)
	{
		Motor_4.MotorMoveFlag = 0;
	}

	if(Motor_4.MotorMoveFlag == 1 && Motor_4.MotorBusy == 0)
	{
		global_pulse_flag_T3_CH4 = 0;

		Motor_4.MotorDone = 0;

		Motor_4.MotorBusy = 1;

		if(Distance > 0)
		{
			HAL_GPIO_WritePin(MOTOR4_DIR_GPIO_Port, MOTOR4_DIR_Pin, GPIO_PIN_RESET );

			Motor_4.MotorDir = 1;

			Motor_4.MotorD = Distance;
		}
		else
		{
			HAL_GPIO_WritePin(MOTOR4_DIR_GPIO_Port, MOTOR4_DIR_Pin, GPIO_PIN_SET );

			Motor_4.MotorDir = 0;

			Motor_4.MotorD = (uint32_t)(-Distance);
		}

		HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_4);

		Motor_4.MotorMoveFlag = 0;
	}
}

void CheckLimit()
{
	//Motor1
	if(Motor_1.HomeSensor == 1 && Motor_1.MotorBusy == 1 && Motor_1.MotorDir == 0) //Motor_1.MotorDir = 0 means the motor is traveling in the NEGATIVE direction
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_1);

		Motor_1.MotorBusy = 0;
	}

	if(Motor_1.LimitSensor == 1 && Motor_1.MotorBusy == 1 && Motor_1.MotorDir == 1) //Motor_1.MotorDir = 1 means the motor is traveling in the POSITIVE direction
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_1);

		Motor_1.MotorBusy = 0;
	}

	//Motor2
	if(Motor_2.HomeSensor == 1 && Motor_2.MotorBusy == 1 && Motor_2.MotorDir == 0)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_2);

		Motor_2.MotorBusy = 0;
	}

	if(Motor_2.LimitSensor == 1 && Motor_2.MotorBusy == 1 && Motor_2.MotorDir == 1)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_2);

		Motor_2.MotorBusy = 0;
	}

	//Motor3
	if(Motor_3.HomeSensor == 1 && Motor_3.MotorBusy == 1 && Motor_3.MotorDir == 0)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_3);

		Motor_3.MotorBusy = 0;
	}

	if(Motor_3.LimitSensor == 1 && Motor_3.MotorBusy == 1 && Motor_3.MotorDir == 1)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_3);

		Motor_3.MotorBusy = 0;
	}

	//Motor4
	if(Motor_4.HomeSensor == 1 && Motor_4.MotorBusy == 1 && Motor_4.MotorDir == 0)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_4);

		Motor_4.MotorBusy = 0;
	}

	if(Motor_4.LimitSensor == 1 && Motor_4.MotorBusy == 1 && Motor_4.MotorDir == 1)
	{
		HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_4);

		Motor_4.MotorBusy = 0;
	}
}

void SensorRead()
{
	//Motor1
	if(HAL_GPIO_ReadPin(Motor1_Home_GPIO_Port, Motor1_Home_Pin) == 0)
	{
		Motor_1.HomeSensor = 1; //1 means sensor activated
		Motor_1.LimitSensor = 0;
	}

	if(HAL_GPIO_ReadPin(Motor1_Limit_GPIO_Port,Motor1_Limit_Pin) == 0)
	{
		Motor_1.LimitSensor = 1;
		Motor_1.HomeSensor = 0;
	}

	if((HAL_GPIO_ReadPin(Motor1_Home_GPIO_Port, Motor1_Home_Pin) == 1) && (HAL_GPIO_ReadPin(Motor1_Limit_GPIO_Port,Motor1_Limit_Pin) == 1))
	{
		Motor_1.LimitSensor = 0; //this is for in middle when no sensors are activated.
		Motor_1.HomeSensor = 0;
	}

	//Motor2
	if(HAL_GPIO_ReadPin(Motor2_Home_GPIO_Port, Motor2_Home_Pin) == 0)
	{
		Motor_2.HomeSensor = 1; //1 means sensor activated
		Motor_2.LimitSensor = 0;
	}

	if(HAL_GPIO_ReadPin(Motor2_Limit_GPIO_Port,Motor2_Limit_Pin) == 0)
	{
		Motor_2.LimitSensor = 1;
		Motor_2.HomeSensor = 0;
	}

	if((HAL_GPIO_ReadPin(Motor2_Home_GPIO_Port, Motor2_Home_Pin) == 1) && (HAL_GPIO_ReadPin(Motor2_Limit_GPIO_Port,Motor2_Limit_Pin) == 1))
	{
		Motor_2.LimitSensor = 0; //this is for in middle when no sensors are activated.
		Motor_2.HomeSensor = 0;
	}

	//Motor3
	if(HAL_GPIO_ReadPin(Motor3_Home_GPIO_Port, Motor3_Home_Pin) == 0)
	{
		Motor_3.HomeSensor = 1; //1 means sensor activated
		Motor_3.LimitSensor = 0;
	}

	if(HAL_GPIO_ReadPin(Motor3_Limit_GPIO_Port,Motor3_Limit_Pin) == 0)
	{
		Motor_3.LimitSensor = 1;
		Motor_3.HomeSensor = 0;
	}

	if((HAL_GPIO_ReadPin(Motor3_Home_GPIO_Port, Motor3_Home_Pin) == 1) && (HAL_GPIO_ReadPin(Motor3_Limit_GPIO_Port,Motor3_Limit_Pin) == 1))
	{
		Motor_3.LimitSensor = 0; //this is for in middle when no sensors are activated.
		Motor_3.HomeSensor = 0;
	}

	//Motor4
	if(HAL_GPIO_ReadPin(Motor4_Home_GPIO_Port, Motor4_Home_Pin) == 0)
	{
		Motor_4.HomeSensor = 1; //1 means sensor activated
		Motor_4.LimitSensor = 0;
	}

	if(HAL_GPIO_ReadPin(Motor4_Limit_GPIO_Port,Motor4_Limit_Pin) == 0)
	{
		Motor_4.LimitSensor = 1;
		Motor_4.HomeSensor = 0;
	}

	if((HAL_GPIO_ReadPin(Motor4_Home_GPIO_Port, Motor4_Home_Pin) == 1) && (HAL_GPIO_ReadPin(Motor4_Limit_GPIO_Port,Motor4_Limit_Pin) == 1))
	{
		Motor_4.LimitSensor = 0; //this is for in middle when no sensors are activated.
		Motor_4.HomeSensor = 0;
	}
}

//The bottom part to stop PWM has been moved to void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) to solve pulse inaccuracy issue/pulse overshoot
//Moved from the void Motor1() function

//IMPORTANT
/*
Put this function into main.c 'USER CODE BEGIN 4' . Also remember to enable global tim interrupt

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if(htim -> Instance == TIM3)
    {
        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
        {
            global_pulse_flag_T3_CH1++;

            if(global_pulse_flag_T3_CH1 >= Motor_1.MotorD)
            {
            	HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_1);

            	global_pulse_flag_T3_CH1 = 0;

            	Motor_1.MotorBusy = 0;

            	//Motor_1.MotorDone = 1;
            }


        }

        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
        {
            global_pulse_flag_T3_CH2++;

            if(global_pulse_flag_T3_CH2 >= Motor_2.MotorD)
            {
            	HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_2);

            	global_pulse_flag_T3_CH2 = 0;

            	Motor_2.MotorBusy = 0;
            }
        }

        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
        {
            global_pulse_flag_T3_CH3++;

            if(global_pulse_flag_T3_CH3 >= Motor_3.MotorD)
            {
            	HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_3);

            	global_pulse_flag_T3_CH3 = 0;

            	Motor_3.MotorBusy = 0;
            }
        }

        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4)
        {
            global_pulse_flag_T3_CH4++;

            if(global_pulse_flag_T3_CH4 >= Motor_4.MotorD)
            {
            	HAL_TIM_PWM_Stop_IT(&htim3, TIM_CHANNEL_4);

            	global_pulse_flag_T3_CH4 = 0;

            	Motor_4.MotorBusy = 0;
            }
        }
    }
}
  */
//

//How to use. At your main while loop
/*
 //Lets say Condition 1 is to Move Motor1 in the POSITIVE direction for 50000 pulses.

	  if(condition1 = 1)
	  {
		  DynamicDistance1 = 50000;
		  Motor_1.MotorMoveFlag = 1;
		  condition1 = 0;
	  }

 //Condition 2 is to Move Motor1 in the NEGATIVE direction for 50000 pulses
	  if(condition2 = 1)
	  {
		  DynamicDistance1 = -50000;
		  Motor_1.MotorMoveFlag = 1;
		  condition2 = 0;
	  }

 //Condition3 is to Move Motor 4 in the POSITIVE direction for 20000 pulses
  	  if(condition3 = 1)
	  {
		  DynamicDistance4 = 20000;
		  Motor_4.MotorMoveFlag = 1;
		  condition3 = 0;
	  }

//These are all functions
	  SensorRead();
	  CheckLimit();



	  Motor1(DynamicDistance1);  //DynamicDistance1 is the distance variable. Can put any int32_t variableName u want
	  Motor2(DynamicDistance2);
	  Motor3(DynamicDistance3);
	  Motor4(DynamicDistance4);

 */
