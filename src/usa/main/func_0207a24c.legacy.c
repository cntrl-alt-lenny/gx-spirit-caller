typedef struct {
    unsigned short pad0;
    unsigned short state;
    unsigned short kind;
    unsigned short pad6;
    char *payload;
} Event;
extern void *data_021a07ac;
extern int func_0207ae40(void);
extern void func_0207af50(int a0);
extern int func_0207b054(int a, int b, int c, int d);
extern void func_0207cc4c(char *a0);
extern void func_0207cce8(int a0);
extern void func_020927e4(void *start, int size);

void func_0207a24c(Event *self) {
    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0xe:
            if (*(int *)((char *)data_021a07ac + 0x2260) == 0xc) {
                func_0207af50(8);
                func_0207ae40();
            } else {
                func_0207af50(9);
                func_0207b054(0, (int)((char *)data_021a07ac + 0x2140), 0, 0x872);
            }
            return;
        case 0xf:
            func_0207cce8((*(unsigned short *)(self->payload + 0xe) >> 8) & 0xff);
            func_020927e4(self->payload, 0x620);
            func_0207cc4c(self->payload);
            return;
        default:
            func_0207af50(0xb);
            func_0207b054(7, (int)((char *)data_021a07ac + 0x2140), self->kind, 0x881);
            return;
        }
    case 4:
    default:
        func_0207af50(0xb);
        func_0207b054(7, (int)((char *)data_021a07ac + 0x2140), 0, 0x88c);
        return;
    }
}
