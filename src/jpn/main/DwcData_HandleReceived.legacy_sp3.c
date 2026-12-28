/* DwcData_HandleReceived -> src/main/DwcData_HandleReceived.legacy_sp3.c (mwcc 1.2/sp4) */
extern void *gDwcDataWork;
extern void DwcData_ReceivePlayerData(void *connection, void *data, int size);
extern void DwcData_ReceiveReliableData(void *connection, void *data, int size);

void DwcData_HandleReceived(void *connection, void *data, int size, int isReliable) {
    if (gDwcDataWork == 0) return;
    if (data == 0) return;
    if (size == 0) return;
    if (isReliable != 0)
        DwcData_ReceiveReliableData(connection, data, size);
    else
        DwcData_ReceivePlayerData(connection, data, size);
}
