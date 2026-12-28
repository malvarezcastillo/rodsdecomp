#ifndef NITRO_INIT_CRT0_H_
#define NITRO_INIT_CRT0_H_

// Names that dsd looks for in the linked program
#define _start Entry
#define _start_ModuleParams BuildInfo
#define _start_AutoloadDoneCallback AutoloadCallback

#ifdef __cplusplus
extern "C" {
#endif

#ifdef SDK_ARM9
void NitroMain(void);
void NitroStartUp(void);
#else
void NitroSpMain(void);
void NitroSpStartUp(void);
#define NitroMain(x) NitroSpMain(x)
#define NitroStartUp(x) NitroSpStartUp(x)
#endif

#ifdef __cplusplus
}
#endif

#endif
