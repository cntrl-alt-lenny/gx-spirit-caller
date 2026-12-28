/* What the AOSS client starts the sockets with. The two functions are Thumb code, and given as
 * addresses: the baseline names them. */
typedef struct {
    unsigned char version[4];
    void *alloc;
    void *free;
    int useDhcp;
    unsigned int address, netmask, gateway;     /* set by Ov004_StartAossSockets */
    unsigned int unk1c[2];
    unsigned int unk24;
    unsigned int unk28;
    unsigned char unk2c[44];
} AossSocketConfig;

AossSocketConfig gOv004_AossSocketConfig = {
    { 0x00, 0x00, 0x00, 0x01 },
    (void *)0x021dbf49,         /* Ov004_AllocAossSocketMemory */
    (void *)0x021dbf31,         /* Ov004_AossSocketFree */
    0,
    0, 0, 0,
    { 0 },
    0x1000,
    0x1000,
    { 0 },
};
