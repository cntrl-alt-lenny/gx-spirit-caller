typedef struct {
    void (*handler)(void *arg);
    void *arg;
    unsigned char tag;
} AlarmHandler;

extern AlarmHandler gSNDi_AlarmHandlers[];

void SNDi_IncAlarmId(int slot) {
    unsigned char *tag = &gSNDi_AlarmHandlers[slot].tag;

    *tag = (unsigned char)(*tag + 1);
}
