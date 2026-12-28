typedef struct {
    void *first;
    void *current;
    int field_8;
    unsigned char state;
} State;

extern State data_021a9770;
extern int gMbGameInfoSendCallback;
extern void MBi_ClearSendStatus(void);

void MB_InitSendGameInfoStatus(void) {
    data_021a9770.first = 0;
    data_021a9770.current = 0;
    data_021a9770.state = 1;
    gMbGameInfoSendCallback = 0;
    MBi_ClearSendStatus();
}
