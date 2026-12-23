extern unsigned char data_020bedb0[];
typedef struct { void *vtable; int a, b, state; } Object;
void func_0207ddc8(Object *object, int a, int b)
{
    object->vtable = data_020bedb0;
    object->a = a; object->b = b; object->state = 0;
}
