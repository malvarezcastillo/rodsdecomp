// The version strings of the libraries. Each library defines its own string in a ".version" section, and Nintendo's linker script
// collects them after crt0. Four of the libraries are in overlay 62, and dsd can't split a source file between two modules, so
// this file defines all of them.

    .section .version, 4, 1, 2 // Alignment 4, SHT_PROGBITS, SHF_ALLOC

    .macro version_string name, vendor, module
    .global \name
    .type \name, @object
\name:
    .asciz "[SDK+\vendor:\module]"
    .balign 4, 0
    .size \name, . - \name
    .endm

    version_string cardi_backup_assert, NINTENDO, BACKUP
    version_string dwc_id_string, NINTENDO, DWC3.1.30006.20090131.2222_DWC_3_1_PLUS6
    version_string cps_id_string, UBIQUITOUS, CPS
    version_string socl_id_string, NINTENDO, WiFi2.1.30003.0709200229
    version_string ssl_id_string, UBIQUITOUS, SSL
    .balign 4
