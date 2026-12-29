#ifndef DWC_UNK_021769B8_H_
#define DWC_UNK_021769B8_H_

#include <gs/gt2/gt2.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef GT2Result (* UnkSendFunc_02176a68)(GT2Connection connection, const GT2Byte * message, int size, GT2Bool reliable);

void func_ov062_021769b8(void);
void func_ov062_021769d0(void);
BOOL func_ov062_02176a38(void);
BOOL func_ov062_02176a54(void);
BOOL func_ov062_02176a68(UnkSendFunc_02176a68 send);
BOOL func_ov062_02176b48(GT2Connection connection, const u8 * message, int size);

#ifdef __cplusplus
}
#endif

#endif
