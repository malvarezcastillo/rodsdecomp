#ifndef NITRO_OS_SRC_LINKER_H_
#define NITRO_OS_SRC_LINKER_H_

#ifdef __cplusplus
extern "C" {
#endif

// Defined by the linker script, see LCF_SYMBOLS in tools/configure.py
extern void SDK_SYS_STACKSIZE(void);
extern void SDK_IRQ_STACKSIZE(void);
extern void SDK_MAIN_ARENA_LO(void);
extern void SDK_SECTION_ARENA_ITCM_START(void);
extern void SDK_SECTION_ARENA_DTCM_START(void);

// Without an extended arena section, it starts where the ARM9's main memory ends
#define SDK_SECTION_ARENA_EX_START HW_MAIN_MEM_MAIN_END

#ifdef __cplusplus
}
#endif

#endif
