typedef struct {
    union {
        void *ptr;
        int handle;
    } buffer;
    int unk04;
    int used;
    int capacity;
    unsigned flags;
} Buffer;

extern void Task_InvokeLocked(void *p);
extern int Task_PostLocked(void *arg0, int arg1, int arg2);

void func_ov000_021b3920(Buffer *buf, int count) {
    buf->used = 0;
    if (buf->buffer.ptr && count > buf->capacity) {
        Task_InvokeLocked(buf->buffer.ptr);
    }
    buf->buffer.handle = Task_PostLocked((void *)(count * 0x1c), 4, 0);
    buf->capacity = count;
    buf->flags &= ~1u;
}
