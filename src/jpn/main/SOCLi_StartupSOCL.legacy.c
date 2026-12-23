/* SOCLi_StartupSOCL: query SOCLi_StartupCommandPacketQueue with data_0219ebf8->field_20; on a
 * non-negative result, spin up SOCL_CreateSocket(data_02101d9c) and stash it
 * into data_0219ec08. Returns SOCLi_StartupCommandPacketQueue's result either way. */

typedef struct {
    unsigned char _pad_00[0x20];
    int field_20;
} Vt_0206bcec_t;

extern Vt_0206bcec_t *data_0219ebf8;
extern int SOCLi_StartupCommandPacketQueue(int v);
extern void *SOCL_CreateSocket(void *param0);
extern char data_02101d9c[];
extern void *data_0219ec08;

int SOCLi_StartupSOCL(void) {
    int r4 = SOCLi_StartupCommandPacketQueue(data_0219ebf8->field_20);
    if (r4 >= 0) {
        data_0219ec08 = SOCL_CreateSocket(data_02101d9c);
    }
    return r4;
}
