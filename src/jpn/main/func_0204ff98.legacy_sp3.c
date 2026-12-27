typedef struct {
    unsigned char pad0[0x10];
    void *field_10;
    unsigned char field_14;
    unsigned char field_15;
    unsigned char field_16;
} Ctx_0205000c;

extern Ctx_0205000c *DwcMatch_GetWork(void);
extern void GsReport_ReportStateChange(void *);

void func_0204ff98(void) {
    if (DwcMatch_GetWork()->field_15 == 2) {
        return;
    }
    DwcMatch_GetWork()->field_14 = 0;
    DwcMatch_GetWork()->field_16 = 0;
    GsReport_ReportStateChange(DwcMatch_GetWork()->field_10);
}
