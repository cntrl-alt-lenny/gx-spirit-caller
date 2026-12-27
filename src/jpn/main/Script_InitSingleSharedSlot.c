extern int Script_InitShared(int limit);

int Script_InitSingleSharedSlot(void) {
    return Script_InitShared(1);
}
