#ifndef DWC_BM_INIT_H_
#define DWC_BM_INIT_H_

#include <nitro.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DWC_BM_INIT_WORK_SIZE 0x700
#define DWC_INIT_WORK_SIZE 0x700

int DWC_BM_Init(void * work);
BOOL DWCi_BM_GetApInfo(void * config);

#ifdef __cplusplus
}
#endif

#endif
