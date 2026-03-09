// adc1 encoder pins 27, 28
// i2c0 eeprom pins 16, 17
// i2c1 limit switch pins 14, 15 // motor side is 14 and encoder 15
#ifndef GARAGE_DOOR_HEADER_H
#define GARAGE_DOOR_HEADER_H

// MOTOR
#define IN1 2
#define IN2 3
#define IN3 6
#define IN4 13
#define MOTOR_SPEED 1

// ENCODER
#define CLK 27
#define SB 28
#define TIME_OUT 2000000 // 2s in us

//LIMIT SWITCH
#define UPPER_LIMIT_SW 14
#define LOWER_LIMIT_SW 15

#endif //GARAGE_DOOR_HEADER_H

