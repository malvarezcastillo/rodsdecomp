#include <nitro.h>
#include <ac/dwc_ac_private.h>

static int DWCi_AC_GetSystemErrorStatus(int error);
static int DWCi_AC_GetIrregularErrorStatus(void);
static int DWCi_AC_GetNotFoundErrorStatus(DWCACControl *control);
static int DWCi_AC_GetConnectErrorStatus(DWCACControl *control);

u8 DWCi_AC_ProcessClose(void) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);

    if (DWCi_AC_UpdateClose(&control->closePhase) == TRUE) {
        return DWC_AC_PHASE_ERROR;
    }
    return DWC_AC_PHASE_CLOSE;
}

int DWCi_AC_GetErrorStatus(void) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);
    int error = DWCi_AC_GetError();

    if (error < 4) {
        return DWCi_AC_GetSystemErrorStatus(error);
    }
    if (error < 5) {
        return DWCi_AC_GetIrregularErrorStatus();
    }
    if (error == 5) {
        return DWCi_AC_GetNotFoundErrorStatus(control);
    }
    return DWCi_AC_GetConnectErrorStatus(control);
}

static int DWCi_AC_GetSystemErrorStatus(int error) {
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

static int DWCi_AC_GetIrregularErrorStatus(void) {
    return DWC_AC_STATE_ERROR_IRREGULAR;
}

static int DWCi_AC_GetNotFoundErrorStatus(DWCACControl *control) {
    if (control->beaconReceived == FALSE) {
        return -50099;
    }
    return -51099;
}

static int DWCi_AC_GetConnectErrorStatus(DWCACControl *control) {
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
