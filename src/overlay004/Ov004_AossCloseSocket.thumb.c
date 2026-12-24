#pragma thumb on
#include "ov004_aoss.h"

extern int func_0206ecb4(int socket);

/* closesocket. */
void Ov004_AossCloseSocket(int socket) {
    func_0206ecb4(socket);
}
