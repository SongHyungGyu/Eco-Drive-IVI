/*
 * gps.h
 *
 *  Created on: Nov 15, 2019
 *      Author: Bulanov Konstantin
 */

#define GPS_DEBUG 0
#define GPS_USART &huart1
#define GPSBUFSIZE  128       // GPS buffer size

#ifndef INC_GPS_H_
#define INC_GPS_H_

#include "stm32h7xx_hal.h"  // 또는 STM32 시리즈에 맞게 수정

#define GPS_USART &huart1   // 여기서 직접 main.c에 있는 huart1을 참조하게 만듦

extern UART_HandleTypeDef huart1;  // main.c에 정의된 huart1 사용

typedef struct{

    // calculated values
    float dec_longitude;
    float dec_latitude;
    float altitude_ft;

    // GGA - Global Positioning System Fixed Data
    float nmea_longitude;
    float nmea_latitude;
    float utc_time;
    char ns, ew;
    int lock;
    int satelites;
    float hdop;
    float msl_altitude;
    char msl_units;

    // RMC - Recommended Minimmum Specific GNS Data
    char rmc_status;
    float speed_k;
    float course_d;
    int date;

    // GLL
    char gll_status;

    // VTG - Course over ground, ground speed
    float course_t; // ground speed true
    char course_t_unit;
    float course_m; // magnetic
    char course_m_unit;
    char speed_k_unit;
    float speed_km; // speek km/hr
    char speed_km_unit;

    float utm_easting;   // UTM 동쪽 거리
    float utm_northing;  // UTM 북쪽 거리
    int utm_zone;        // UTM 존 번호
    char utm_hemisphere; // 'N' 또는 'S'

    uint8_t hour;    // 시
    uint8_t minute;  // 분
    uint8_t second;  // 초
} GPS_t;

#if (GPS_DEBUG == 1)
void GPS_print(char *data);
#endif

void GPS_Init();
void GSP_USBPrint(char *data);
void GPS_print_val(char *data, int value);
void GPS_UART_CallBack();
int GPS_validate(char *nmeastr);
void GPS_parse(char *GPSstrParse);
float GPS_nmea_to_dec(float deg_coord, char nsew);
void GPS_convert_to_utm(float lat, float lon, float* easting, float* northing, int* zone, char* hemisphere);
void GPS_extract_time(float utc_time, uint8_t* hour, uint8_t* minute, uint8_t* second);


#endif
