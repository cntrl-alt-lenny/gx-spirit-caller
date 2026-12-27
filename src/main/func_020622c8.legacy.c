/* A length of -1 includes the terminating zero in the message length. */
typedef struct {
    char _pad_c[0xc];
    int field_c;   /* +0xc */
    char _pad_14[0x14 - 0x10];
    int field_14;  /* +0x14 */
} Obj020622c8;

extern void func_02064db0(char **str, int *len);
extern int func_02062ba4(unsigned char *self, void *data, int len);

void func_020622c8(void *p, char *message, int length) {
    Obj020622c8 *self = p;

    self->field_14 = 0;
    if (self->field_c != 4) {
        return;
    }

    func_02064db0(&message, &length);
    func_02062ba4(p, message, length);
    self->field_c = 6;
}
