/* The start of an archive file (NARC). */
typedef struct NarcHeader {
    unsigned int    magic;          /* +0x00 */
    unsigned short  byteOrder;      /* +0x04 */
    unsigned short  version;        /* +0x06 */
} NarcHeader;

int IsValidArchiveBinary(NarcHeader *header) {
    if (header->magic != 0x4352414e) {
        return 0;
    }
    if (header->byteOrder != 0xfffe) {
        return 0;
    }
    return header->version == 0x100;
}
