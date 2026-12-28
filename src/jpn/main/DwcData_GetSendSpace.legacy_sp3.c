/* DwcData_GetSendSpace: tick Dwc_FindPlayerConnection(), then clamp Gt2_GetSendBufferSpace()-519 to >=0.
 * legacy_sp3 tier (1.2/sp4). */
extern struct Gt2Connection *Dwc_FindPlayerConnection(int key);
struct Gt2Connection;
extern int Gt2_GetSendBufferSpace(struct Gt2Connection *connection);
int DwcData_GetSendSpace(int arg0){
    int r;
    r = Gt2_GetSendBufferSpace(Dwc_FindPlayerConnection(arg0)) - 519;
    if (r <= 0) r = 0;
    return r;
}
