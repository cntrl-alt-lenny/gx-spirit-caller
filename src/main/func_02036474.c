extern void Sound_StopLinkedEntries(void *e, int a);
extern void *data_0219b344[];

void func_02036474(int a) {
    int i;
    for (i = 0; i < 4; i++) {
        void *e = data_0219b344[i];
        if (e == 0) continue;
        if (((signed char *)e)[0x6a] < 0) continue;
        if ((((unsigned short *)e)[0x68/2] & 0x200) == 0) continue;
        Sound_StopLinkedEntries(e, a);
    }
}
