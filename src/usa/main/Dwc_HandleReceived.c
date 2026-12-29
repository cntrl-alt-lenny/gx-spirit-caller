/* Dwc_HandleReceived: data came over a connection to another console; DwcData_HandleReceived takes it. */
#include "../game/dwc_data.h"

struct Gt2Connection;

void Dwc_HandleReceived(struct Gt2Connection *connection, void *data, int size, int isReliable) {
    DwcData_HandleReceived(connection, data, size, isReliable);
}
