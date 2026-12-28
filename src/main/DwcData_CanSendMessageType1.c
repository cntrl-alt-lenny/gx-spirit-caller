/* DwcData_CanSendMessageType1: thunk — `DwcData_CanSendMessage` with r1 = 1. */

extern int DwcData_CanSendMessage(int a, int b);

int DwcData_CanSendMessageType1(int a) {
    return DwcData_CanSendMessage(a, 1);
}
