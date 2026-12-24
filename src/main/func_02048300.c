/* func_02048300: 2-deref read of word at offset 0x20. */

extern char *gDwcFriends;
int func_02048300(void) {
    return *(int *)(gDwcFriends + 0x20);
}
