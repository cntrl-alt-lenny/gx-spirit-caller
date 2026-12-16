typedef struct { unsigned int a,b; char pad[0x14]; struct { unsigned int low8:8; unsigned int :24; }; char pad2[4]; struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; }; } state_t;
typedef struct {
    int *slot;
    state_t state;
    char pad38[0x14];
    int tile, palette, pad48, index, arg, pad54, width, height, count;
    int selection, x, y, prevX, prevY, left, top;
} Self;
typedef struct {
    short kind, type, a;
    unsigned char width, height;
    short x, y, w, h, text, text2;
} Entry;

extern struct { int w0; unsigned chan:3; } data_02104f4c;
extern Entry data_ov006_021cec0a[], data_ov006_021cee4e[];
extern unsigned int data_020fbd50[];
extern int func_ov006_021ca4b8(char *self);
extern int func_ov006_021ca518(char *self);
extern int func_ov006_021ca678(char *self);
extern int func_ov006_021ca570(char *self);
extern int func_ov006_021ca6f4(Self *self);
extern int func_ov006_021ca400(int this_, int flag);
extern int func_ov006_021ca45c(int this_, int flag);
extern void *func_020211c8(unsigned int *a0);
extern int func_0202147c(int *p);

int func_ov006_021ca264(Self *self, int index, int arg) {
    Entry *entry;

    if (data_02104f4c.chan == 0)
        entry = data_ov006_021cec0a + index;
    else
        entry = data_ov006_021cee4e + index;

    self->index = index;
    self->arg = arg;
    self->pad54 = 0;
    self->width = entry->width;
    self->height = entry->height;
    self->x = 0;
    self->y = 0;
    self->prevX = self->x;
    self->prevY = self->y;
    self->left = 0x80 - (self->width * 8) / 2;
    self->top = 0x60 - (self->height * 8) / 2;

    switch (entry->kind) {
    case 1:
        self->count = 2;
        self->selection = 1;
        break;
    case 2:
        self->count = 1;
        self->selection = 1;
        break;
    default:
        self->count = 0;
        self->selection = 0;
        break;
    }

    func_ov006_021ca4b8((char *)self);
    func_ov006_021ca518((char *)self);
    func_ov006_021ca678((char *)self);
    func_ov006_021ca570((char *)self);
    func_ov006_021ca6f4(self);
    func_ov006_021ca400((int)self, 1);
    func_ov006_021ca45c((int)self, 1);
    self->slot = func_020211c8(data_020fbd50);
    func_0202147c(self->slot);
    return 1;
}
