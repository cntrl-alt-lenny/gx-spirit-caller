typedef struct {
    unsigned char pad[0x1c];
    void *value;
    int unused;
    int arg;
} Object;

extern unsigned long long DWC_Acc_CreateFriendKey(void *self, int arg1);

unsigned long long DWC_CreateFriendKey(Object *self) {
    unsigned long long result = 0;
    if (self->value != 0) {
        result = DWC_Acc_CreateFriendKey(self->value, self->arg);
    }
    return result;
}
