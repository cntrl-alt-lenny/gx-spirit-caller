typedef struct {
    unsigned int    magic;          /* +0x00 */
    unsigned short  ver;            /* +0x04 */
    unsigned short  n;              /* +0x06 */
} hdr_0207de6c_t;

int IsValidArchiveBinary(hdr_0207de6c_t *hdr) {
    if (hdr->magic != 0x4352414e) {
        return 0;
    }
    if (hdr->ver != 0xfffe) {
        return 0;
    }
    return hdr->n == 0x100;
}
