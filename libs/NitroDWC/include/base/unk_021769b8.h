#ifndef DWC_UNK_021769B8_H_
#define DWC_UNK_021769B8_H_

#include <gs/gt2/gt2.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef GT2Result (* UnkSendFunc_02176a68)(GT2Connection connection, const GT2Byte * message, int size, GT2Bool reliable);

void DWCi_InitSendQueue(void);
void DWCi_ShutdownSendQueue(void);
BOOL DWCi_IsSendQueueAvailable(void);
BOOL DWCi_FlushSendQueue(void);
BOOL DWCi_FlushSendQueueWith(UnkSendFunc_02176a68 send);
BOOL DWCi_AddToSendQueue(GT2Connection connection, const u8 *message, int size);

#ifdef __cplusplus
}
#endif

#endif
