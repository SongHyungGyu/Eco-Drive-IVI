/*
 * gps.c
 *
 *  Created on: Nov 15, 2019
 *      Author: Bulanov Konstantin
 *
 *  Contact information
 *  -------------------
 *
 * e-mail   :  leech001@gmail.com
 */

/*
 * |---------------------------------------------------------------------------------
 * | Copyright (C) Bulanov Konstantin,2019
 * |
 * | This program is free software: you can redistribute it and/or modify
 * | it under the terms of the GNU General Public License as published by
 * | the Free Software Foundation, either version 3 of the License, or
 * | any later version.
 * |
 * | This program is distributed in the hope that it will be useful,
 * | but WITHOUT ANY WARRANTY; without even the implied warranty of
 * | MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * | GNU General Public License for more details.
 * |
 * | You should have received a copy of the GNU General Public License
 * | along with this program.  If not, see <http://www.gnu.org/licenses/>.
 * |---------------------------------------------------------------------------------
 */


#include <stdio.h>
#include <string.h>
#include "gps.h"
#include <math.h>

#if (GPS_DEBUG == 1)
#include <usbd_cdc_if.h>
#endif

uint8_t rx_data = 0;
uint8_t rx_buffer[GPSBUFSIZE];
uint8_t rx_index = 0;

#define DEG2RAD (M_PI / 180.0)
#define WGS84_A 6378137.0
#define WGS84_E2 0.00669437999014
#define K0 0.9996

GPS_t GPS;

#if (GPS_DEBUG == 1)
void GPS_print(char *data){
  char buf[GPSBUFSIZE] = {0,};
  sprintf(buf, "%s\n", data);
  CDC_Transmit_FS((unsigned char *) buf, (uint16_t) strlen(buf));
}
#endif

void GPS_Init()
{
  HAL_UART_Receive_IT(GPS_USART, &rx_data, 1);
}


void GPS_UART_CallBack(){
  if (rx_data != '\n' && rx_index < sizeof(rx_buffer)) {
    rx_buffer[rx_index++] = rx_data;
  } else {
    #if (GPS_DEBUG == 1)
    GPS_print((char*)rx_buffer);
    #endif

    if(GPS_validate((char*) rx_buffer))
      GPS_parse((char*) rx_buffer);
    rx_index = 0;
    memset(rx_buffer, 0, sizeof(rx_buffer));
  }
  HAL_UART_Receive_IT(GPS_USART, &rx_data, 1);
}


int GPS_validate(char *nmeastr){
    char check[3];
    char checkcalcstr[3];
    int i;
    int calculated_check;

    i=0;
    calculated_check=0;

    // check to ensure that the string starts with a $
    if(nmeastr[i] == '$')
        i++;
    else
        return 0;

    //No NULL reached, 75 char largest possible NMEA message, no '*' reached
    while((nmeastr[i] != 0) && (nmeastr[i] != '*') && (i < 75)){
        calculated_check ^= nmeastr[i];// calculate the checksum
        i++;
    }

    if(i >= 75){
        return 0;// the string was too long so return an error
    }

    if (nmeastr[i] == '*'){
        check[0] = nmeastr[i+1];    //put hex chars in check string
        check[1] = nmeastr[i+2];
        check[2] = 0;
    }
    else
        return 0;// no checksum separator found there for invalid

    sprintf(checkcalcstr,"%02X",calculated_check);
    return((checkcalcstr[0] == check[0])
        && (checkcalcstr[1] == check[1])) ? 1 : 0 ;
}

void GPS_parse(char *GPSstrParse){
    if(!strncmp(GPSstrParse, "$GNGGA", 6)){
      if (sscanf(GPSstrParse, "$GNGGA,%f,%f,%c,%f,%c,%d,%d,%f,%f,%c", &GPS.utc_time, &GPS.nmea_latitude, &GPS.ns, &GPS.nmea_longitude, &GPS.ew, &GPS.lock, &GPS.satelites, &GPS.hdop, &GPS.msl_altitude, &GPS.msl_units) >= 1){
        GPS.dec_latitude = GPS_nmea_to_dec(GPS.nmea_latitude, GPS.ns);
        GPS.dec_longitude = GPS_nmea_to_dec(GPS.nmea_longitude, GPS.ew);

        GPS_convert_to_utm(GPS.dec_latitude, GPS.dec_longitude,
                           &GPS.utm_easting, &GPS.utm_northing,
                           &GPS.utm_zone, &GPS.utm_hemisphere);

        GPS_extract_time(GPS.utc_time, &GPS.hour, &GPS.minute, &GPS.second);

        return;
      }
    }
    else if (!strncmp(GPSstrParse, "$GNRMC", 6)){
      if(sscanf(GPSstrParse, "$GNRMC,%f,%f,%c,%f,%c,%f,%f,%d", &GPS.utc_time, &GPS.nmea_latitude, &GPS.ns, &GPS.nmea_longitude, &GPS.ew, &GPS.speed_k, &GPS.course_d, &GPS.date) >= 1)
        return;

    }
    else if (!strncmp(GPSstrParse, "$GPGLL", 6)){
        if(sscanf(GPSstrParse, "$GPGLL,%f,%c,%f,%c,%f,%c", &GPS.nmea_latitude, &GPS.ns, &GPS.nmea_longitude, &GPS.ew, &GPS.utc_time, &GPS.gll_status) >= 1)
            return;
    }
    else if (!strncmp(GPSstrParse, "$VTG", 6)){
        if(sscanf(GPSstrParse, "$VTG,%f,%c,%f,%c,%f,%c,%f,%c", &GPS.course_t, &GPS.course_t_unit, &GPS.course_m, &GPS.course_m_unit, &GPS.speed_k, &GPS.speed_k_unit, &GPS.speed_km, &GPS.speed_km_unit) >= 1)
            return;
    }

}

float GPS_nmea_to_dec(float deg_coord, char nsew) {
    int degree = (int)(deg_coord/100);
    float minutes = deg_coord - degree*100;
    float dec_deg = minutes / 60;
    float decimal = degree + dec_deg;
    if (nsew == 'S' || nsew == 'W') { // return negative
        decimal *= -1;
    }
    return decimal;
}

void GPS_convert_to_utm(float lat, float lon, float* easting, float* northing, int* zone, char* hemisphere) {
    double a = WGS84_A;
    double e2 = WGS84_E2;

    *zone = (int)((lon + 180) / 6) + 1;

    double lambda0 = ((*zone - 1) * 6 - 180 + 3) * DEG2RAD;
    double phi = lat * DEG2RAD;
    double lambda = lon * DEG2RAD;

    *hemisphere = (lat >= 0) ? 'N' : 'S';

    double N = a / sqrt(1 - e2 * sin(phi) * sin(phi));
    double T = tan(phi) * tan(phi);
    double C = e2 / (1 - e2) * cos(phi) * cos(phi);
    double A = cos(phi) * (lambda - lambda0);

    double M = a * ((1 - e2 / 4 - 3 * e2*e2 / 64 - 5 * e2*e2*e2 / 256) * phi
        - (3 * e2 / 8 + 3 * e2*e2 / 32 + 45 * e2*e2*e2 / 1024) * sin(2 * phi)
        + (15 * e2*e2 / 256 + 45 * e2*e2*e2 / 1024) * sin(4 * phi)
        - (35 * e2*e2*e2 / 3072) * sin(6 * phi));

    *easting = K0 * N * (A + (1 - T + C) * A*A*A / 6 +
                (5 - 18 * T + T*T + 72 * C - 58 * e2 / (1 - e2)) * A*A*A*A*A / 120) + 500000.0;

    *northing = K0 * (M + N * tan(phi) * (A*A / 2 +
                 (5 - T + 9 * C + 4 * C*C) * A*A*A*A / 24 +
                 (61 - 58 * T + T*T + 600 * C - 330 * e2 / (1 - e2)) * A*A*A*A*A*A / 720));

    if (lat < 0) *northing += 10000000.0;
}

void GPS_extract_time(float utc_time, uint8_t* hour, uint8_t* minute, uint8_t* second) {
    int time_int = (int)utc_time;           // 123519
    *hour = (uint8_t)(time_int / 10000);    // 12
    *minute = (uint8_t)((time_int / 100) % 100); // 35
    *second = (uint8_t)(time_int % 100);    // 19
}
