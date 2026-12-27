/* func_02066708: mark a1 busy (field_800=1), stamp byte0='\', run
 * GsReport_AppendTextFields three times (modes 0,1,2), announce to GsReport_AppendString,
 * then release the busy mark (field_800-=1). */

extern void GsReport_AppendTextFields(void *a0, void *a1, int mode);
extern void GsReport_AppendString(void *a1, void *data);
extern char data_02101670[];

typedef struct {
    char byte0;
    unsigned char _pad_1[0x7ff];
    int field_800;
} Obj_0206677c_t;

void func_02066708(void *a0, Obj_0206677c_t *a1) {
    a1->field_800 = 1;
    a1->byte0 = 0x5c;
    GsReport_AppendTextFields(a0, a1, 0);
    GsReport_AppendTextFields(a0, a1, 1);
    GsReport_AppendTextFields(a0, a1, 2);
    GsReport_AppendString(a1, data_02101670);
    a1->field_800 -= 1;
}
