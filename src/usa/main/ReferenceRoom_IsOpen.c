typedef struct {
    char pad[0x8];
    unsigned int byte0 : 8;
    unsigned int pad2 : 24;
} Result0201a824;

extern void *GetSystemWork(void);
extern Result0201a824 *Duelist_GetState(int);

int ReferenceRoom_IsOpen(void) {
    Result0201a824 *p;
    GetSystemWork();
    p = Duelist_GetState(0x1b);
    return p->byte0 == 0;
}
