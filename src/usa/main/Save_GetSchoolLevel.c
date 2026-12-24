/* Save_GetSchoolLevel: read u16 at data_0210586c+0x52. */

extern char data_0210586c[];

unsigned int Save_GetSchoolLevel(void) {
    return *(unsigned short *)(data_0210586c + 0x52);
}
