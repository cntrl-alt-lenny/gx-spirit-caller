/* GsData_HasSocket: returns (gGsDataSocket != -1) as a 0/1 bool. */

#include "../game/gs_data.h"

extern int gGsDataSocket;

int GsData_HasSocket(void) {
    return gGsDataSocket != -1;
}
