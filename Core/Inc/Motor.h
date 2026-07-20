/*
 * Motor.h
 *
 *  Created on: Jul 14, 2026
 *      Author: lugik
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_

void Motor1();
void Motor2();
void Motor3();
void Motor4();
void Homing(void);

void CheckLimit();
void SensorRead();

typedef struct
{
	uint8_t MotorMoveFlag;  //Flag to move Motor, to be controlled by user

	//See how you use this MotorDone Flag
	uint8_t MotorDone; //This flag to know the motor finished moving. You can off this flag yourself if you want. But it off every time Motor starts running

	//Below variables not to be controlled by user. May only be read by user.
	uint32_t MotorD;
	uint8_t MotorBusy;
	uint8_t MotorDir; //Note that this variable is not to be controlled.

	uint8_t HomeSensor;
	uint8_t LimitSensor;
} MotorParam;

extern MotorParam Motor_1;
extern MotorParam Motor_2;
extern MotorParam Motor_3;
extern MotorParam Motor_4;

extern uint32_t global_pulse_flag_T3_CH1;
extern uint32_t global_pulse_flag_T3_CH2;
extern uint32_t global_pulse_flag_T3_CH3;
extern uint32_t global_pulse_flag_T3_CH4;

extern TIM_HandleTypeDef htim3;

extern uint8_t StartMotors;

#endif /* INC_MOTOR_H_ */

