/* Data from another console: gives it to the receiver for reliable or for plain data. Does nothing
 * if there is none. */
#include "game/dwc_match.h"
#include "game/dwc_data.h"

void DwcData_HandleReceived(void *connection, void *data, int size, int isReliable) {
    if (gDwcDataWork == 0) {
        return;
    }
    if (data == 0) {
        return;
    }
    if (size == 0) {
        return;
    }
    if (isReliable != 0) {
        DwcData_ReceiveReliableData(connection, data, size);
    } else {
        DwcData_ReceivePlayerData(connection, data, size);
    }
}
