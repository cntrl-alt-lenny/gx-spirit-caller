typedef struct {
    char pad[0x18];
    void *field_18;
} Obj02068ab4;

typedef struct {
    char pad[0x498];
    int field_498;
    int field_49c;
} State;

extern State *data_0219ebf4;
extern int data_02101d18;
extern int GsServer_GetStringField(Obj02068ab4 *self, int b, int c);
/* The thunk forwards two comparison operands and its integer result. */
extern int func_020b1864(int a, int b);

int func_0206b818(Obj02068ab4 **a, Obj02068ab4 **b) {
    int first;
    int second;
    int result;
    
    result = func_020b1864(GsServer_GetStringField(*a, data_0219ebf4->field_498, (int)&data_02101d18), GsServer_GetStringField(*b, data_0219ebf4->field_498, (unsigned int)&data_02101d18));
    if (data_0219ebf4->field_49c == 0) result = -result;
    return result;
}




