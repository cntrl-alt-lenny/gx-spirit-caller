/* Compare the leading halfwords of two monster picture index entries. */
int MonsterPicture_CompareIds(unsigned short *a, unsigned short *b) {
    return (int)(unsigned int)*a - (int)(unsigned int)*b;
}
