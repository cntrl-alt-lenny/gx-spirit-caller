typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
} cfg_0206baec_t;

typedef struct {
    int a;
    int b;
} pair_0206baec_t;

extern cfg_0206baec_t *data_0219ebf8;
extern unsigned int data_0219ec04;
extern int data_0219ee08;
extern int data_0219ee18;
extern int data_0219ee3c;
extern pair_0206baec_t data_0219ee54;

void SOCLi_SetMyIP(void) {
    cfg_0206baec_t *c = data_0219ebf8;
    unsigned int fl = data_0219ec04;

    data_0219ee3c = c->f4;
    data_0219ee08 = c->f8;
    data_0219ee18 = c->fc;
    data_0219ee54.a = c->f10;
    data_0219ee54.b = c->f14;
    data_0219ec04 = fl | 2;
}
