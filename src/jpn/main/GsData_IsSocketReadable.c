/* GsData_IsSocketReadable: minimal pass-through thunk to Gs_IsSocketReadable. */

#include "../game/gs_data.h"
#include "../game/server_browser.h"

int GsData_IsSocketReadable(int p) {
    return Gs_IsSocketReadable(p);
}
