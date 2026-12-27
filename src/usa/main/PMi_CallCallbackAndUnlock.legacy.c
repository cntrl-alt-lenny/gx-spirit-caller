typedef void (*Callback)(int, int);
typedef struct {
    int field_0;
    Callback field_4;
    int field_8;
} State;

extern State data_021a8304;

void PMi_CallCallbackAndUnlock(int result) {
    Callback callback = data_021a8304.field_4;
    int arg = data_021a8304.field_8;
    if (data_021a8304.field_0 != 0) {
        data_021a8304.field_0 = 0;
    }
    if (callback != 0) {
        data_021a8304.field_4 = 0;
        callback(result, arg);
    }
}
