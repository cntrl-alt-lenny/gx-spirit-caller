typedef struct {
    void *first;
    void *current;
    int field_8;
    unsigned char state;
} State;

extern State data_021a9850;
extern int data_021a984c;
extern void MBi_ClearSendStatus(void);

void MB_InitSendGameInfoStatus(void) {
    data_021a9850.first = 0;
    data_021a9850.current = 0;
    data_021a9850.state = 1;
    data_021a984c = 0;
    MBi_ClearSendStatus();
}
