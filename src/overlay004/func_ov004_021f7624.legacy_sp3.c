typedef struct {
    unsigned short x;
    unsigned short y;
} Point;

typedef struct {
    void *unk_00;
    char pad_04[0xc];
    unsigned short left;
    unsigned short unk_12;
    unsigned short unk_14;
    unsigned short top;
    unsigned char offset;
    unsigned char count;
    unsigned char unk_1a;
    unsigned char type;
    unsigned char unk_1c;
    unsigned char state;
} Work;

extern Work *data_ov004_02293c28;
extern unsigned char data_ov004_02209884[];
extern char data_ov004_02209a50[];

extern int func_ov004_021ffcbc(void *p);
extern void func_ov004_021ffae8(Point *p);
extern void func_ov004_021f75a8(int a);
extern void func_ov004_021f7314(int a);
extern void func_ov004_021f8b84(void);

void func_ov004_021f7624(void)
{
    Point p;
    int n;

    if (func_ov004_021ffcbc(data_ov004_02209a50)) {
        func_ov004_021ffae8(&p);
        if (p.x >= data_ov004_02293c28->left - 0x1e) {
            n = data_ov004_02293c28->offset + (p.y - data_ov004_02293c28->top);
            if (n < 0) {
                n = 0;
            } else {
                int max = data_ov004_02293c28->count - data_ov004_02209884[data_ov004_02293c28->type];
                if (n >= max) {
                    n = max;
                }
            }
            func_ov004_021f75a8(n);
            func_ov004_021f7314(n);
            data_ov004_02293c28->state = 2;
            return;
        }
    }
    func_ov004_021f8b84();
    data_ov004_02293c28->unk_1c = 0;
    data_ov004_02293c28->state = 3;
}
