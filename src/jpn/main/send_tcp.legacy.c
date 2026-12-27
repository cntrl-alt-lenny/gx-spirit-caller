typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern char gOsThreadInfo[];
extern u32 gOwnIpAddress;
extern char data_0219f098[];
extern char data_0219ee96[];
extern u16 data_0219ede8;
extern u16 calc_checksum_do(u8 *p, u32 n, u32 sum);
extern u32 invert_checksum(u32 sum);
extern void send_ip(void *header, u32 length, void *data, u32 size, u32 address, u8 protocol);
#define SWAP(x) (((x) >> 8) | ((x) << 8))

void send_tcp(void *data, u32 size, char *ctx, u32 flags, u32 unused4) {
    char *p;
    u32 length;
    u16 n;
    int checksum;

    if (*(u8 *)(ctx + 8) == 0) {
        return;
    }
    if (*(void **)(gOsThreadInfo + 4) == data_0219f098) {
        p = data_0219ee96;
    } else {
        p = *(char **)(ctx + 0x4c) + 0x22;
    }
    if (flags & 2) {
        length = 0x18;
    } else {
        length = 0x14;
    }
    n = (u16)(gOwnIpAddress >> 16);
    *(u16 *)(p - 12) = SWAP(n);
    n = (u16)gOwnIpAddress;
    *(u16 *)(p - 10) = SWAP(n);
    n = (u16)(*(u32 *)(ctx + 0x1c) >> 16);
    *(u16 *)(p - 8) = SWAP(n);
    n = (u16) * (u32 *)(ctx + 0x1c);
    *(u16 *)(p - 6) = SWAP(n);
    *(u16 *)(p - 4) = 0x600;
    n = length + size;
    *(u16 *)(p - 2) = SWAP(n);
    n = *(u16 *)(ctx + 0xa);
    *(u16 *)(p + 0) = SWAP(n);
    n = *(u16 *)(ctx + 0x18);
    *(u16 *)(p + 2) = SWAP(n);
    n = (u16)(*(u32 *)(ctx + 0x28) >> 16);
    *(u16 *)(p + 4) = SWAP(n);
    n = (u16) * (u32 *)(ctx + 0x28);
    *(u16 *)(p + 6) = SWAP(n);
    n = (u16)(*(u32 *)(ctx + 0x24) >> 16);
    *(u16 *)(p + 8) = SWAP(n);
    n = (u16) * (u32 *)(ctx + 0x24);
    *(u16 *)(p + 10) = SWAP(n);
    *(u8 *)(p + 12) = (length >> 2) << 4;
    *(u8 *)(p + 13) = flags;
    n = *(u32 *)(ctx + 0x3c) - *(u32 *)(ctx + 0x44);
    *(u16 *)(p + 14) = SWAP(n);
    *(u16 *)(p + 16) = 0;
    *(u16 *)(p + 18) = 0;
    if (flags & 2) {
        n = (u16)((data_0219ede8 + 0x2040000U) >> 16);
        *(u16 *)(p + 20) = SWAP(n);
        n = (u16)(data_0219ede8 + 0x2040000U);
        *(u16 *)(p + 22) = SWAP(n);
    }
    checksum = calc_checksum_do((u8 *)p - 12, length + 12, 0);
    checksum = calc_checksum_do(data, size, checksum);
    checksum = invert_checksum((u16)checksum);
    *(u16 *)(p + 16) = SWAP(checksum);
    send_ip(p, length, data, size, *(u32 *)(ctx + 0x1c), 6);
    *(u32 *)(ctx + 0x28) += size;
    if (flags & 3) {
        ++* (u32 *)(ctx + 0x28);
    }
}
