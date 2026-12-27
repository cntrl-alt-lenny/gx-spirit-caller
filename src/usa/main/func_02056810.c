typedef struct Inner { int value; int pad; char *a; char *b; } Inner;
typedef struct Item { int value; int pad; Inner *inner; } Item;
typedef struct Owner { char pad[0x198]; int value; char pad2[0x58]; char buf[0x23c]; volatile int count; } Owner;
extern int func_0205d648(void **pp, int val, Item **out);
extern void Gpi_SetErrorString(void *context, char *message);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern void GsMem_Free(void *block);
extern int func_0205d44c(void *self);
extern int func_0205d600(int **p, Item *item);
extern int func_0205d4ec(Owner **pp, void (*fn)(int, int, int), int arg);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_020569c0(void *unused, void *p, int thr);
extern char data_020ffe84[],data_020ffe98[],data_020ffea4[],data_020ffeb0[],data_020ffec0[],data_020ffec8[],data_020ffed4[],data_020ffee0[];
int func_02056810(Owner **pp, int key) {
 int n;
 Owner *o = *pp;
 Item *items[2];
 if (!func_0205d648((void **)pp,key,&items[0])) { Gpi_SetErrorString(pp,data_020ffe84); return 2; }
 Gpi_AppendString(pp,o->buf,data_020ffe98);
 Gpi_AppendString(pp,o->buf,data_020ffea4);
 Gpi_AppendInt(pp,o->buf,o->value);
 Gpi_AppendString(pp,o->buf,data_020ffeb0);
 Gpi_AppendInt(pp,o->buf,items[0]->value);
 Gpi_AppendString(pp,o->buf,data_020ffec0);
 if (items[0]->inner != 0) {
 n = items[0]->inner->value;
 if (n < 0) Assert_Fail(data_020ffec8,data_020ffed4,0,0x1fd);
 GsMem_Free(items[0]->inner->a); items[0]->inner->a = 0;
 GsMem_Free(items[0]->inner->b); items[0]->inner->b = 0;
 GsMem_Free(items[0]->inner); items[0]->inner = 0;
 if (func_0205d44c(items[0])) func_0205d600((int **)pp, items[0]);
 o->count--; if (o->count < 0) Assert_Fail(data_020ffee0,data_020ffed4,0,0x204);
 func_0205d4ec(pp,(void (*)(int,int,int))func_020569c0,n);
 }
 return 0;
}





