/* The data of a picture block, after the block's header. */
typedef struct {
    unsigned char unk00[0x14];
    unsigned int data; /* 0x14: an offset from the start in the file, an address after this */
} PictureData;

void G2d_ResolvePictureData(void *picture) {
    ((PictureData *)picture)->data += (int)picture;
}
