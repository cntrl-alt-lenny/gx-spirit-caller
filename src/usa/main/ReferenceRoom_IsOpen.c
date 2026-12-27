typedef struct {
    char pad[0x8];
    unsigned int byte0 : 8;
    unsigned int pad2 : 24;
} Result0201a824;

extern void *GetSystemWork(void);
extern Result0201a824 *Duelist_GetState(int duelist);

int ReferenceRoom_IsOpen(void) {
    Result0201a824 *duelist;

    GetSystemWork();
    duelist = Duelist_GetState(0x1b);
    return duelist->byte0 == 0;
}
