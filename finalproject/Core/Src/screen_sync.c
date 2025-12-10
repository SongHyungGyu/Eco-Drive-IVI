/*
 * screen_sync.c
 *
 *  Created on: May 26, 2025
 *      Author: gue91
 */


#include "screen_sync.h"

volatile int g_screen1_ready = 0;
volatile int g_screen2_ready = 0;
volatile int g_screen3_ready = 0;

uint8_t speedValue = 0;
uint8_t fuelValue = 0;
uint8_t total_fuelValue = 0;
uint16_t rpmValue = 0;
uint32_t t_opValue = 0;
uint8_t d_opValue = 0;
uint8_t fd_opValue = 0;
uint8_t avg_fuelValue = 0;
uint8_t favg_fuelValue = 0;
uint8_t drive_modeValue = 0;
uint16_t po_distValue = 0;
uint8_t po_timeValue = 0;
uint16_t pointValue = 0;
uint8_t real_pointValue = 0;
uint8_t op_hourValue = 0;
uint8_t op_minuteValue = 0;
uint8_t op_secondValue = 0;

bool toggleState = false;

void screen1_ready_flag_set(void) {
    g_screen1_ready = 1;
}

void screen1_ready_flag_clear(void) {
    g_screen1_ready = 0;
}

void screen2_ready_flag_set(void) {
    g_screen2_ready = 1;
}

void screen2_ready_flag_clear(void) {
    g_screen2_ready = 0;
}

void screen3_ready_flag_set(void) {
    g_screen3_ready = 1;
}

void screen3_ready_flag_clear(void) {
    g_screen3_ready = 0;
}


