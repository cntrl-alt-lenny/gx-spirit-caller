/* GsData_HasSocket: returns (gGsDataSocket != -1) as a 0/1 bool. */

#include "../game/gs_request_data.h"
#include "../game/gs_data.h"

int GsData_HasSocket(void) {
    return gGsDataSocket != -1;
}
