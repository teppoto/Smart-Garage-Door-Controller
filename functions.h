//
// Created by olive on 2/27/2026.
//
#pragma once
#include "header.h"

#ifndef GARAGE_DOOR_FUNCTIONS_H
#define GARAGE_DOOR_FUNCTIONS_H

//global
static queue_t events;
void encoderHandler(uint gpio, uint32_t event);
void init();
int removeEvent();

#endif //GARAGE_DOOR_FUNCTIONS_H