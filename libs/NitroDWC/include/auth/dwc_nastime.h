#ifndef DWC_NASTIME_H_
#define DWC_NASTIME_H_

#include <nitro.h>

#ifdef __cplusplus
extern "C" {
#endif

extern BOOL DWCnastimediffvalid;
extern s64 DWCnastimediffbase;
extern s64 DWCnastimediff;

BOOL DWC_Auth_SetNasTimeDiff(const char * date);

#ifdef __cplusplus
}
#endif

#endif
