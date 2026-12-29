#include <ansi_params.h>
#include <stdio.h>
#include <stdio_api.h>

int _MSL_CDECL __StringRead (void * isc, int ch, int Action)
{
    char ret;
    __InStrCtrl * Iscp = (__InStrCtrl *)isc;

    switch (Action) {
        case __GetAChar:
            ret = *(Iscp->NextChar);

            if (ret == '\0') {
                Iscp->NullCharDetected = 1;
                return (EOF);
            } else {
                Iscp->NextChar++;
                return ((unsigned char)ret);
            }

        case __UngetAChar:
            if (!Iscp->NullCharDetected) {
                Iscp->NextChar--;
            } else {
                Iscp->NullCharDetected = 0;
            }

            return (ch);

        case __TestForError:
            return (Iscp->NullCharDetected);
    }

    return (0);
}
