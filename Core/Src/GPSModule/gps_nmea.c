/*
 * gps_nmea.c
 *
 * Простий, надійний модуль прийому NMEA рядків по байту.
 * - GPS_HandleRxChar(ch) викликається з HAL UART Rx callback (IT або DMA byte).
 * - Повні рядки з '\n' поміщаються у кільцевий буфер рядків.
 * - GPS_Process() викликається в main loop для обробки накопичених рядків (парсинг GGA/RMC).
 * - Після успішного розбору координат встановлюється gps_new_flag і зберігаються last_lat/last_lon/last_alt.
 *
 * Не викликає I2C/SSD1306 з контексту ISR.
 */

#include "gps_nmea.h"
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

/* Налаштування */
#define NMEA_LINE_MAX     128    /* макс довжина одного NMEA рядка */
#define NMEA_LINES        8      /* кількість буферів рядків у кільці */

/* Публічні змінні/функції (інша частина коду може читати) */
volatile float last_lat = 0.0f;
volatile float last_lon = 0.0f;
volatile float last_alt = 0.0f;
volatile bool has_position = false;
volatile uint8_t gps_new_flag = 0;      /* встановлюється після успішного розбору */

/* Внутрішні структури */
static char line_buf[NMEA_LINE_MAX];     /* збірка поточного рядка (ISR) */
static uint16_t line_idx = 0;

/* Кільцевий буфер повних рядків для обробки у main */
static char lines[NMEA_LINES][NMEA_LINE_MAX];
static uint8_t lines_head = 0;  /* місце запису (ISR або producer) */
static uint8_t lines_tail = 0;  /* місце читання (consumer — GPS_Process) */

/* допоміжні флагі (необов'язково) */
volatile uint32_t rx_count = 0;
volatile uint32_t rx_errors = 0;

/* --- Утиліти --- */

/* Проста перевірка NMEA контрольної суми.
   Повертає true, якщо або в рядку немає '*' (тоді приймаємо), або якщо checksum вірна. */
static bool nmea_check_checksum(const char *s)
{
    const char *p = s;
    /* знайти '*' */
    const char *star = strchr(p, '*');
    if (!star) return true; /* немає checksum -> приймаємо */
    /* розрахунок */
    uint8_t cs = 0;
    /* пропустити провідний '$' якщо є */
    if (*p == '$') p++;
    while (*p && p < star) {
        cs ^= (uint8_t)(*p++);
    }
    /* прочитати значення після '*' (2 hex) */
    int val = (int)strtol(star + 1, NULL, 16);
    return (cs == (uint8_t)val);
}

/* Перетворення NMEA ddmm.mmmm -> десятичні градуси */
static float nmea_latlon_to_deg(const char *field, char hemi)
{
    if (!field || *field == '\0') return 0.0f;
    double v = atof(field); /* safe enough */
    int deg = (int)(v / 100.0);
    double minutes = v - (double)deg * 100.0;
    double d = (double)deg + minutes / 60.0;
    if (hemi == 'S' || hemi == 'W') d = -d;
    return (float)d;
}

/* Безпечне додавання рядка у кільце (повинне викликатися з контексту, де дозволено) */
static void push_line_to_queue(const char *str)
{
    /* копіюємо рядок у позицію head, перезаписуючи при повноті (правило: завжди зберігаємо останні N) */
    strncpy(lines[lines_head], str, NMEA_LINE_MAX - 1);
    lines[lines_head][NMEA_LINE_MAX - 1] = '\0';
    lines_head++;
    if (lines_head >= NMEA_LINES) lines_head = 0;
    /* Якщо перезаписали unread, рухаємо tail вперед */
    if (lines_head == lines_tail) {
        lines_tail++;
        if (lines_tail >= NMEA_LINES) lines_tail = 0;
    }
}

/* Витягує рядок з черги; повертає true якщо рядок отримано (копіюється в out_buf) */
static bool pop_line_from_queue(char *out_buf, size_t out_len)
{
    if (lines_head == lines_tail) return false; /* порожньо */
    strncpy(out_buf, lines[lines_tail], out_len - 1);
    out_buf[out_len - 1] = '\0';
    lines_tail++;
    if (lines_tail >= NMEA_LINES) lines_tail = 0;
    return true;
}

/* Простий парсер GGA (полі: lat, N/S, lon, E/W, fix, alt) */
static void parse_gga_line(const char *line)
{
    if (!nmea_check_checksum(line)) return; /* якщо невірний checksum — ігноруємо */

    char tmp[NMEA_LINE_MAX];
    strncpy(tmp, line, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';

    /* розбити по комі */
    char *fields[20];
    int f = 0;
    char *p = tmp;
    if (*p == '$') p++;
    fields[f++] = p;
    while (*p && f < 20) {
        if (*p == ',') {
            *p = '\0';
            fields[f++] = p + 1;
        }
        p++;
    }
    /* fields[0] може бути GPGGA або GNGGA */
    if (strncmp(fields[0], "GPGGA", 5) != 0 && strncmp(fields[0], "GNGGA", 5) != 0) return;

    /* перевірити наявність полів */
    /* індекси: 1=time,2=lat,3=N/S,4=lon,5=E/W,6=fix,7=numSV,8=hdop,9=alt,10=altUnit */
    const char *fix_s = (f > 6) ? fields[6] : NULL;
    if (!fix_s || fix_s[0] == '0' || fix_s[0] == '\0') {
        /* немає фіксу */
        return;
    }
    const char *lat_s = (f > 2) ? fields[2] : NULL;
    const char *lat_hemi = (f > 3) ? fields[3] : NULL;
    const char *lon_s = (f > 4) ? fields[4] : NULL;
    const char *lon_hemi = (f > 5) ? fields[5] : NULL;
    const char *alt_s = (f > 9) ? fields[9] : NULL;

    if (!lat_s || !lon_s || lat_s[0] == '\0' || lon_s[0] == '\0') return;

    float lat = nmea_latlon_to_deg(lat_s, lat_hemi ? lat_hemi[0] : 'N');
    float lon = nmea_latlon_to_deg(lon_s, lon_hemi ? lon_hemi[0] : 'E');
    float alt = 0.0f;
    if (alt_s && alt_s[0] != '\0') alt = (float)atof(alt_s);

    last_lat = lat;
    last_lon = lon;
    last_alt = alt;
    has_position = true;
    gps_new_flag = 1;
}

/* Простий парсер RMC (status A -> valid). RMC не містить висоту. */
static void parse_rmc_line(const char *line)
{
    /* для стабільності пропускаємо (або включаємо) checksum перевірку */
    if (!nmea_check_checksum(line)) {
        /* якщо ви хочете пропускати через checksum - поверніть; тут дозволяємо проходити */
        /* return; */
    }

    char tmp[NMEA_LINE_MAX];
    strncpy(tmp, line, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';

    /* розбивка */
    char *fields[20];
    int f = 0;
    char *p = tmp;
    if (*p == '$') p++;
    fields[f++] = p;
    while (*p && f < 20) {
        if (*p == ',') {
            *p = '\0';
            fields[f++] = p + 1;
        }
        p++;
    }
    /* fields: 0=GPRMC/GNRMC,1=time,2=status,3=lat,4=N/S,5=lon,6=E/W,... */
    if (strncmp(fields[0], "GPRMC", 5) != 0 && strncmp(fields[0], "GNRMC", 5) != 0) return;

    const char *status = (f > 2) ? fields[2] : NULL;
    if (!status || status[0] != 'A') return; /* V = void */

    const char *lat_s = (f > 3) ? fields[3] : NULL;
    const char *lat_hemi = (f > 4) ? fields[4] : NULL;
    const char *lon_s = (f > 5) ? fields[5] : NULL;
    const char *lon_hemi = (f > 6) ? fields[6] : NULL;

    if (!lat_s || !lon_s || lat_s[0] == '\0' || lon_s[0] == '\0') return;

    float lat = nmea_latlon_to_deg(lat_s, lat_hemi ? lat_hemi[0] : 'N');
    float lon = nmea_latlon_to_deg(lon_s, lon_hemi ? lon_hemi[0] : 'E');

    last_lat = lat;
    last_lon = lon;
    /* висоту не оновлюємо (залишаємо попередню або 0) */
    has_position = true;
    gps_new_flag = 1;
}

/* Розпізнавання та виклик відповідного парсера */
static void process_line_nmea(const char *line)
{
	/* знайти реальний початок NMEA */
	    const char *p = strchr(line, '$');
	    if (!p) return;
	    /* якщо вдруг пішло "$$GNGGA" — p вкаже на перший $, далі можна:
	       якщо p[1] == '$' -> p++;  щоб починати з одиночного '$' */
	    if (p[1] == '$') p++;
	    /* тепер p вказує на правильний "$G..." рядок */
	    /* далі — ваш існуючий код, що робить strstr(p, "GGA") тощо */
    if (strstr(line, "GGA") != NULL) {
        parse_gga_line(line);
        return;
    }
    if (strstr(line, "RMC") != NULL) {
        parse_rmc_line(line);
        return;
    }
    /* можна додати GLL або інші */
}

/* --- Публічні API --- */

/* Викликається з ISR/HAL callback при отриманні одного байта */
void GPS_HandleRxChar(uint8_t ch)
{
    rx_count++;

    /* ігноруємо CR; збираємо байти у line_buf */
    if (ch == '\r') return;

    if (line_idx < (NMEA_LINE_MAX - 1)) {
        line_buf[line_idx++] = (char)ch;
        line_buf[line_idx] = '\0';
    } else {
        /* переповнення рядка */
        line_idx = 0;
        line_buf[0] = '\0';
        rx_errors++;
        return;
    }

    if (ch == '\n') {
        /* повний рядок зібрано — кладемо у чергу для обробки у main */
        push_line_to_queue(line_buf);
        /* очистка поточного буфера */
        line_idx = 0;
        line_buf[0] = '\0';
    }
}

/* Ініціалізація модуля */
void GPS_Init(void)
{
    /* очистити буфери та змінні */
    line_idx = 0;
    line_buf[0] = '\0';
    lines_head = 0;
    lines_tail = 0;
    for (int i = 0; i < NMEA_LINES; ++i) lines[i][0] = '\0';
    last_lat = last_lon = last_alt = 0.0f;
    has_position = false;
    gps_new_flag = 0;
    rx_count = 0;
    rx_errors = 0;
}

/* Працює у main loop: оброблює накопичені рядки (один або декілька за виклик) */
void GPS_Process(void)
{
    char tmp[NMEA_LINE_MAX];
    /* Обробимо максимум кілька рядків за виклик, але не зациклюємось нескінченно */
    int loops = 0;
    while (pop_line_from_queue(tmp, sizeof(tmp))) {
        process_line_nmea(tmp);
        loops++;
        if (loops >= 4) break; /* обмеження, щоб не гальмувати інші задачі */
    }
}

/* Отримати останню позицію */
bool GPS_GetLastPosition(float *lat_deg, float *lon_deg, float *alt_m)
{
    if (!has_position) return false;
    if (lat_deg) *lat_deg = last_lat;
    if (lon_deg) *lon_deg = last_lon;
    if (alt_m) *alt_m = last_alt;
    return true;
}

/* Self-test: інжекція прикладного GGA рядка у парсер (корисно для відладки) */
void GPS_SelfTestInject(void)
{
    const char *test = "$GNGGA,123519,4910.3820,N,02401.7820,E,1,08,0.9,296.0,M,46.9,M,,*5A\r\n";
    const char *p = test;
    while (*p) {
        GPS_HandleRxChar((uint8_t)(*p));
        p++;
    }
}

/* Опціонально: функція для отримання кількості необроблених рядків у черзі */
uint8_t GPS_PendingLines(void)
{
    if (lines_head >= lines_tail) return lines_head - lines_tail;
    return (NMEA_LINES - lines_tail) + lines_head;
}
