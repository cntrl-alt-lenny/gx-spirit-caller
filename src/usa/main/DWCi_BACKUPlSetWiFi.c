/* DWCi_BACKUPlSetWiFi: copy 14 bytes to data_0219d99c. */

extern void func_02094688(int src, void *dst, int size);
extern char data_0219d99c[];

void DWCi_BACKUPlSetWiFi(int a) {
    func_02094688(a, data_0219d99c, 0xe);
}
