/* Find the block with the given tag in a file; the tag is given with its bytes the other way
 * round. Answers 0 when there is none. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Header {
    unsigned char pad[12];
    u16 offset, count;
} Header;
typedef struct Block {
    u32 tag, length;
} Block;
static inline u16 swap16(u16 value) {
    return (u16)((u8)(value >> 8) | ((u8)value << 8));
}
static inline u32 swap32(u32 value) {
    return swap16((u16)((value >> 16) & 0xffff)) | (swap16(value) << 16);
}
Block *GraphicsFile_FindBlock(Header *file, u32 tag) {
    int count = file->count;
    Block *block = (Block *)((char *)file + file->offset);
    int i;
    for (i = 0; i < count; i++) {
        if (block->tag == swap32(tag)) return block;
        block = (Block *)((char *)block + block->length);
    }
    return 0;
}
