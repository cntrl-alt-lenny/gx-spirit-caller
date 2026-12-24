/* What the AOSS client starts the sockets with. The two functions are Thumb code, and given as
 * addresses: the baseline names them. */
typedef struct {
    unsigned char version[4];
    void *alloc;
    void *free;
    unsigned char unk0c[24];    /* useDhcp and the addresses, set by Ov004_StartAossSockets */
    unsigned int unk24;
    unsigned int unk28;
    unsigned char unk2c[44];
} AossSocketConfig;

AossSocketConfig data_ov004_0220a2a0 = {
    { 0x00, 0x00, 0x00, 0x01 },
    (void *)0x021dbf49,         /* func_ov004_021dbf48 */
    (void *)0x021dbf31,         /* func_ov004_021dbf30 */
    { 0 },
    0x1000,
    0x1000,
    { 0 },
};
