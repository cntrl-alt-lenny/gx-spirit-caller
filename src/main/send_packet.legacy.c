extern char data_02101eb8[];
extern unsigned char data_0219eec0;
extern void func_02094688(void *a, void *b, int n);
extern int WCM_SendDCFData(void *address, void *src, int size);

void send_packet(char *packet, int size, char *extra, int extraSize) {
    if (packet + size != extra) {
        func_02094688(extra, packet + size, extraSize);
    }
    func_02094688(data_02101eb8, packet + 6, 6);
    data_0219eec0 = (WCM_SendDCFData(packet, packet + 6, size + extraSize - 6) < 0) ? 1 : 0;
}
