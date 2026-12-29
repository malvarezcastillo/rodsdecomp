#include <nitro.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_nastime.h>


s64 DWCnastimediff = 0;
s64 DWCnastimediffbase = 0;
BOOL DWCnastimediffvalid = FALSE;

static const char *sNasTimeMonthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                             "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

BOOL DWC_Auth_SetNasTimeDiff(const char *date) {
    RTCDate rtcDate;
    RTCTime rtcTime;
    s64 localSec;
    s64 nasSec;
    int i;
    char buf[32];

    if ((strlen(date) != strlen("Fri, 03 Mar 2006 01:28:13 GMT")) || (date[7] != ' ') || (date[11] != ' ') || (date[16] != ' ') || (date[19] != ':') || (date[22] != ':') || (date[25] != ' ')) {
        goto error;
    }

    if (RTC_GetDateTime(&rtcDate, &rtcTime) != RTC_RESULT_SUCCESS) {
        goto error;
    }

    localSec = RTC_ConvertDateTimeToSecond(&rtcDate, &rtcTime);

    if (localSec == -1) {
        goto error;
    }

    strcpy(buf, date);
    buf[7] = '\0';
    buf[11] = '\0';
    buf[16] = '\0';
    buf[19] = '\0';
    buf[22] = '\0';
    buf[25] = '\0';

    errno = 0;
    rtcDate.year = (u32)atoi(&buf[12]);

    if (errno == ERANGE) {
        goto error;
    }

    rtcDate.year -= 2000;
    rtcDate.month = 13;

    for (i = 0; i < 12; i++) {
        if (strcmp(sNasTimeMonthNames[i], &buf[8]) == 0) {
            rtcDate.month = (u32)(i + 1);
            break;
        }
    }

    if (rtcDate.month > 12) {
        goto error;
    }

    errno = 0;
    rtcDate.day = (u32)atoi(&buf[5]);

    if (errno == ERANGE) {
        goto error;
    }

    errno = 0;
    rtcTime.hour = (u32)atoi(&buf[17]);

    if (errno == ERANGE) {
        goto error;
    }

    errno = 0;
    rtcTime.minute = (u32)atoi(&buf[20]);

    if (errno == ERANGE) {
        goto error;
    }

    errno = 0;
    rtcTime.second = (u32)atoi(&buf[23]);

    if (errno == ERANGE) {
        goto error;
    }

    nasSec = RTC_ConvertDateTimeToSecond(&rtcDate, &rtcTime);

    if (nasSec == -1) {
        goto error;
    }

    DWCnastimediff = localSec - nasSec;
    DWCnastimediffbase = localSec;
    DWCnastimediffvalid = TRUE;

    return TRUE;

error:
    return FALSE;
}
