typedef struct Node {
    char pad[0x4b4];
    unsigned char field_4b4;
    char pad_4b5[7];
    struct Node *next;
} Node;
typedef struct {
    Node *first;
    Node *current;
    int field_8;
    unsigned char state;
    unsigned char field_d;
    unsigned char field_e;
} State;
extern State data_021a9850;
extern unsigned char data_021a9880[];
/* No parameter list: the definition takes (int, void *, unsigned int, int,
 * unsigned short, unsigned char), but this caller stores the fifth argument
 * without narrowing it to 16 bits, which that prototype would force. */
extern int WM_SetGameInfo();
extern void MBi_ClearSendStatus(void);
extern unsigned int func_020a36b4(void);
extern int func_020a36c8(void);
int func_020a3190(void) {
    Node *p;
    int d;

    if (data_021a9850.first == 0) {
        d = func_020a36c8();
        WM_SetGameInfo(0, data_021a9880, 0x70, d, func_020a36b4(), 8);
        return 0;
    }
    if (data_021a9850.current == 0 || data_021a9850.current->next == 0) {
        p = data_021a9850.first;
    } else {
        p = data_021a9850.current->next;
    }
    data_021a9850.current = p;
    MBi_ClearSendStatus();
    data_021a9850.field_e = data_021a9850.current->field_4b4;
    data_021a9850.state = 2;
    return 1;
}
