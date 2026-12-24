/* Scene_ResumeSaved: if data_02105904+0x80 (a count) is 0, return 0. Else
 * pull the (count-1)th 16-byte record from data_02105904 into
 * gSharedState's 0x3c/0x40/0x44/0xb64 fields, then loop refreshing via
 * Scene_Pop while gSharedState+0xb64 + 1 lands on a stage
 * boundary (22/38/46/54/56), finally reporting whether it's past the
 * intro (>=4). */
extern char data_02105904[];
extern char gSharedState[];
extern int Scene_Pop(void);

int Scene_ResumeSaved(void)
{
    int count = *(int *)(data_02105904 + 0x80);
    char *rec;
    int v;

    if (count == 0) {
        return 0;
    }

    rec = data_02105904 + (count - 1) * 0x10;
    *(int *)(gSharedState + 0x3c) = *(int *)(rec + 4);
    *(int *)(gSharedState + 0x40) = *(int *)(rec + 8);
    *(int *)(gSharedState + 0x44) = *(int *)(rec + 0xc);
    *(int *)(gSharedState + 0xb64) = *(int *)(rec + 0x10) - 1;

    goto loop_test;
loop_body:
    *(int *)(gSharedState + 0xb64) = Scene_Pop() - 1;
    *(int *)(gSharedState + 0x3c) = 0;
    *(int *)(gSharedState + 0x40) = 0;
loop_test:
    v = *(int *)(gSharedState + 0xb64) + 1;
    if (v == 0x16 || v == 0x36 || v == 0x2e || v == 0x38 || v == 0x26) {
        goto loop_body;
    }

    return (v >= 4) ? 1 : 0;
}
