extern struct Gt2Connection *Dwc_FindPlayerConnection(int key);
extern int Gt2_GetSendBufferSpace(struct Gt2Connection *connection);

/* Keep 519 bytes of the send buffer in reserve. */
int DwcData_GetSendSpace(int playerId) {
    int available = Gt2_GetSendBufferSpace(Dwc_FindPlayerConnection(playerId)) - 519;

    if (available <= 0) {
        available = 0;
    }
    return available;
}
