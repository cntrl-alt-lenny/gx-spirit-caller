extern int DwcMatch_GetPlayerList(int *a0);
extern int DwcMatch_RemovePeerAt(int index, int count);

int Dwc_RemovePlayer(int code) {
    int data;
    int count;
    int i;
    unsigned char *p;
    count = DwcMatch_GetPlayerList(&data);
    i = 0;
    if (count > 0) {
        p = (unsigned char *)data;
        do {
            if (code == *p) break;
            i++;
            p++;
        } while (i < count);
    }
    if (i == count) return 0;
    return DwcMatch_RemovePeerAt(i, count);
}
