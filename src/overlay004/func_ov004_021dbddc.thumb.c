#pragma thumb on
#include "ov004_aoss.h"
/* sendto. */
extern int func_0206eccc(int socket, const void *buf, int length, int flags, AossSockaddr *to);
int func_ov004_021dbddc(int socket, const void *buf, int length, int flags, AossSockaddr *to, int toLength) {
    to->length = toLength;
    return func_0206eccc(socket, buf, length, flags, to);
}
