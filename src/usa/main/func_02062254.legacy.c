/* A length of -1 includes the terminating zero in the message length. */
typedef struct {
    char _pad_c[0xc];
    int field_c;   /* +0xc */
    char _pad_14[0x14 - 0x10];
    int field_14;  /* +0x14 */
} Obj020622c8;

extern void func_02064d3c(char **str, int *len);
extern int func_02062b30(unsigned char *self, void *data, int len);

void func_02062254(void *p, char *message, int length) {
    Obj020622c8 *self = p;

    self->field_14 = 0;
    if (self->field_c != 4) {
        return;
    }

    func_02064d3c(&message, &length);
    func_02062b30(p, message, length);
    self->field_c = 6;
}
