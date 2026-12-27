typedef struct Inner { int value; int pad; char *a; char *b; } Inner;
typedef struct Item { int value; int pad; Inner *inner; } Item;
typedef struct Owner { char pad[0x198]; int value; char pad2[0x58]; char buf[0x23c]; volatile int count; } Owner;
extern int func_0205d6bc(void **pp, int val, Item **out);
extern void Gpi_SetErrorString(void *context, char *message);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern void GsMem_Free(void *block);
extern int func_0205d4c0(void *self);
extern int func_0205d674(int **p, Item *item);
extern int func_0205d560(Owner **pp, void (*fn)(int, int, int), int arg);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_02056a34(void *unused, void *p, int thr);
extern char data_020fff64[],data_020fff78[],data_020fff84[],data_020fff90[],data_020fffa0[],data_020fffa8[],data_020fffb4[],data_020fffc0[];
int func_02056884(Owner **pp, int key) {
 int n;
 Owner *o = *pp;
 Item *items[2];
 if (!func_0205d6bc((void **)pp,key,&items[0])) { Gpi_SetErrorString(pp,data_020fff64); return 2; }
 Gpi_AppendString(pp,o->buf,data_020fff78);
 Gpi_AppendString(pp,o->buf,data_020fff84);
 Gpi_AppendInt(pp,o->buf,o->value);
 Gpi_AppendString(pp,o->buf,data_020fff90);
 Gpi_AppendInt(pp,o->buf,items[0]->value);
 Gpi_AppendString(pp,o->buf,data_020fffa0);
 if (items[0]->inner != 0) {
 n = items[0]->inner->value;
 if (n < 0) Assert_Fail(data_020fffa8,data_020fffb4,0,0x1fd);
 GsMem_Free(items[0]->inner->a); items[0]->inner->a = 0;
 GsMem_Free(items[0]->inner->b); items[0]->inner->b = 0;
 GsMem_Free(items[0]->inner); items[0]->inner = 0;
 if (func_0205d4c0(items[0])) func_0205d674((int **)pp, items[0]);
 o->count--; if (o->count < 0) Assert_Fail(data_020fffc0,data_020fffb4,0,0x204);
 func_0205d560(pp,(void (*)(int,int,int))func_02056a34,n);
 }
 return 0;
}





