// The version strings of the libraries. Each library defines its own string in a ".version" section, and Nintendo's
// linker script collects them after crt0. dsd can only place .text there, so this file defines all of them.

    .text

    .macro version_string name, vendor, module
    .balign 4
    .global \name
    .type \name, @object
\name:
    .asciz "[SDK+\vendor:\module]"
    .size \name, . - \name
    .endm

    version_string cardi_backup_assert, NINTENDO, BACKUP
    version_string dwc_id_string, NINTENDO, DWC3.1.30006.20090131.2222_DWC_3_1_PLUS6
    version_string cps_id_string, UBIQUITOUS, CPS
    version_string socl_id_string, NINTENDO, WiFi2.1.30003.0709200229
    version_string ssl_id_string, UBIQUITOUS, SSL
    .balign 4
