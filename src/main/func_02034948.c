typedef struct {
    unsigned int   head;
    unsigned int   tail;
    unsigned int   size;
    unsigned char *buf;
} ring_t;

extern int PacketQueue_GetCurrent(void);
extern void *PacketQueue_Peek(ring_t *r, unsigned short *out_len);
extern void PacketQueue_Drop(ring_t *r);
extern void func_02094688(void *src, void *dst, int n);

int func_02034948(int arg0, char *arg1) {
    unsigned short outLen;

    for (;;) {
        unsigned char *entry = (unsigned char *)PacketQueue_Peek((ring_t *)PacketQueue_GetCurrent(), &outLen);

        if (entry != 0) {
            unsigned short id = *(unsigned short *)entry & 0x7ff;
            if (id != arg0) {
                return 0;
            }

            func_02094688(entry + 8, arg1 + *(unsigned short *)(entry + 2), *(unsigned short *)(entry + 4));

            if (entry[6] & 2) {
                PacketQueue_Drop((ring_t *)PacketQueue_GetCurrent());
                return *(unsigned short *)(entry + 2) + *(unsigned short *)(entry + 4);
            }

            PacketQueue_Drop((ring_t *)PacketQueue_GetCurrent());
        } else {
            return 0;
        }
    }
}
