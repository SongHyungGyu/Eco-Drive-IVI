/*
 * screen_sync.h
 *
 *  Created on: May 26, 2025
 *      Author: gue91
 */

#ifndef INC_SCREEN_SYNC_H_
#define INC_SCREEN_SYNC_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif


extern volatile int g_screen1_ready;
extern volatile int g_screen2_ready;
extern volatile int g_screen3_ready;

extern uint8_t speedValue;
extern uint8_t fuelValue;
extern uint8_t total_fuelValue;
extern uint16_t rpmValue;
extern uint32_t t_opValue;
extern uint8_t d_opValue;
extern uint8_t fd_opValue;
extern uint8_t avg_fuelValue;
extern uint8_t favg_fuelValue;
extern uint8_t drive_modeValue;
extern uint16_t po_distValue;
extern uint8_t po_timeValue;
extern uint16_t pointValue;
extern uint8_t real_pointValue;
extern uint8_t op_hourValue;
extern uint8_t op_minuteValue;
extern uint8_t op_secondValue;

extern bool toggleState;

void screen1_ready_flag_set(void);
void screen1_ready_flag_clear(void);

void screen2_ready_flag_set(void);
void screen2_ready_flag_clear(void);

void screen3_ready_flag_set(void);
void screen3_ready_flag_clear(void);

#ifdef __cplusplus
}
#endif


#endif /* INC_SCREEN_SYNC_H_ */
