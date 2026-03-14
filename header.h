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

//EEPROM MEM addresses
#define IS_CALIB 0x00
#define POSITION 0x02
#define PREVIOUS_POSITION 0x03

//EEPROM
#define PORT_NR 0
#define DEFAULT_ADDRESS 0x50
#define SDA_PIN 16
#define SCL_PIN 17
#define SPEED 100000


#endif //GARAGE_DOOR_HEADER_H

