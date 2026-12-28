/* Dwc_HandleReceived: data came over a connection to another console; DwcData_HandleReceived takes it. */
struct Gt2Connection;

extern void DwcData_HandleReceived(void *connection, void *data, int size, int isReliable);

void Dwc_HandleReceived(struct Gt2Connection *connection, void *data, int size, int isReliable) {
    DwcData_HandleReceived(connection, data, size, isReliable);
}
