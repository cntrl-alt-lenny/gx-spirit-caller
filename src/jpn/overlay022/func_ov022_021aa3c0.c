typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    int index;
    u16 first, last, previous, other, pad0c, saved;
    int pad10;
    int active;
} State;
typedef struct {
    State state;
    char gap18[0x404];
} Entry;
typedef struct {
    char gap0[0x10];
    Entry entries[2];
    char gap848[0x43c];
    char buffer0[0x200];
    char buffer1[0x200];
    char gap1084[0xcc];
    unsigned int flags;
} OverlayData;
typedef struct {
    char gap0[0x198];
    unsigned int enabled : 1;
    unsigned int rest : 31;
} OverlayState;
extern OverlayData data_ov022_021aba08;
extern OverlayState data_ov022_021ac9c0;
extern void func_0207ecac(State *);
extern void func_0207eb80(State *);
extern void func_0208f4c4(void);
extern void func_0208f444(void *, int, int);
extern void func_0208f3e0(void);
extern void func_0208f280(void);
extern void func_0208f20c(void *, int, int);
extern void func_0208f1c0(void);
void func_ov022_021aa3c0(void) {
    OverlayData *data = &data_ov022_021aba08;
    int i;
    Entry *entry;
    if (data_ov022_021ac9c0.enabled == 1) {
        data->flags &= ~1;
        func_0208f4c4();
        func_0208f444(data->buffer0, 0x4000, 0x200);
        func_0208f3e0();
        func_0208f280();
        func_0208f20c(data->buffer1, 0x4000, 0x200);
        func_0208f1c0();
    }
    entry = data->entries;
    for (i = 0; i < 2; entry++, i++) {
        func_0207ecac(&entry->state);
        func_0207eb80(&entry->state);
    }
}


