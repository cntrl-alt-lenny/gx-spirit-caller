typedef struct {
    char _pad0[0x198];
    int f_198;
} obj_t;

extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int value);

extern char data_02100790[];
extern char data_021007a8[];
extern char data_021007b4[];
extern char data_021007bc[];

int func_0205a0ec(void *self, int arg1, int arg2) {
    obj_t *obj = *(obj_t **)self;

    Gpi_AppendString(self, (char *)obj + 0x1f4, data_02100790);
    Gpi_AppendInt(self, (char *)obj + 0x1f4, obj->f_198);
    Gpi_AppendString(self, (char *)obj + 0x1f4, data_021007a8);
    Gpi_AppendInt(self, (char *)obj + 0x1f4, arg1);
    Gpi_AppendString(self, (char *)obj + 0x1f4, data_021007b4);
    Gpi_AppendInt(self, (char *)obj + 0x1f4, arg2);
    Gpi_AppendString(self, (char *)obj + 0x1f4, data_021007bc);
    return 0;
}
