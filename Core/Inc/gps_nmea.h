#ifndef GPS_NMEA_H
#define GPS_NMEA_H

#include "stdint.h"
#include "stdbool.h"

void GPS_Init(void);
void GPS_Process(void);
void GPS_HandleRxChar(uint8_t ch);
bool GPS_GetLastPosition(float *lat_deg, float *lon_deg, float *alt_m);
void GPS_SelfTestInject(void);
uint8_t GPS_PendingLines(void);

extern volatile float last_lat, last_lon, last_alt;
extern volatile uint8_t gps_new_flag;

#endif // GPS_NMEA_H
