/* Compare the leading halfwords of two monster picture index entries. */
int MonsterPicture_CompareIds(const void *left, const void *right) {
    const unsigned short *a = left;
    const unsigned short *b = right;

    return (int)(unsigned int)*a - (int)(unsigned int)*b;
}
