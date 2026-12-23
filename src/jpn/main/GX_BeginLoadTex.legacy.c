typedef struct {
    unsigned short field0;
    unsigned short field1;
    unsigned short field2;
} Record020c3198;
extern const Record020c3198 data_020c30a4[];
extern int data_021a6268;
extern int data_021a625c;
extern int data_021a626c;
extern int data_021a6270;
extern int func_0208ce00(void);

void GX_BeginLoadTex(void) {
    int index = func_0208ce00();
    int a = data_020c30a4[index].field0;
    int b = data_020c30a4[index].field1;
    int c = data_020c30a4[index].field2;
    data_021a6268 = index;
    data_021a625c = a << 12;
    data_021a626c = b << 12;
    data_021a6270 = c << 12;
}
