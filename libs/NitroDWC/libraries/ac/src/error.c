#include <nitro.h>
#include <ac/dwc_ac_private.h>

static int func_ov062_021629e8(int error);
static int func_ov062_02162a2c(void);
static int func_ov062_02162a34(DWCACControl *control);
static int func_ov062_02162a50(DWCACControl *control);

u8 func_ov062_02162974(void) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);

    if (func_ov062_02162814(&control->closePhase) == TRUE) {
        return DWC_AC_PHASE_ERROR;
    }
    return DWC_AC_PHASE_CLOSE;
}

int func_ov062_02162998(void) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);
    int error = func_ov062_02161b30();

    if (error < 4) {
        return func_ov062_021629e8(error);
    }
    if (error < 5) {
        return func_ov062_02162a2c();
    }
    if (error == 5) {
        return func_ov062_02162a34(control);
    }
    return func_ov062_02162a50(control);
}

static int func_ov062_021629e8(int error) {
    switch (error) {
        case 1:
            return DWC_AC_STATE_ERROR_START_UP;
        case 0:
            return DWC_AC_STATE_ERROR_FATAL;
        case 2:
            return DWC_AC_STATE_ERROR_SOCKET_START;
        case 3:
            return DWC_AC_STATE_ERROR_NETCHECK_CREATE;
    }
    return 0;
}

static int func_ov062_02162a2c(void) {
    return DWC_AC_STATE_ERROR_IRREGULAR;
}

static int func_ov062_02162a34(DWCACControl *control) {
    if (control->beaconReceived == FALSE) {
        return -50099;
    }
    return -51099;
}

static int func_ov062_02162a50(DWCACControl *control) {
    u8 type = control->overrideApType ? control->overrideApType : control->apType;
    int result;

    if (control->lastPhase < DWC_AC_PHASE_SOC_START) {
        if (control->foundResult == DWC_AC_FOUND_WRONG_KEY) {
            result = -51100 - type;
        } else if (control->foundResult == DWC_AC_FOUND_REJECTED) {
            result = -51200 - type;
        } else {
            result = -51300 - type;
        }
        return result;
    }
    if (control->lastPhase < DWC_AC_PHASE_NETCHECK_START) {
        return -52000 - type;
    }

    result = control->netcheckResult;
    if (result == 0) {
        return -50000 - type;
    }
    if (result == -1) {
        return -52100 - type;
    }
    if (result == -2) {
        return -52200 - type;
    }
    if (result == -3) {
        return -52300 - type;
    }
    if (result == -4) {
        return -53000 - type;
    }
    if (result == -5) {
        return -53100 - type;
    }
    if (result == -6) {
        return -53200 - type;
    }
    return result;
}
