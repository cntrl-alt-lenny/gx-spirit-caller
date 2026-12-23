/* func_02039d28: one pass of the sound loader thread (func_0203991c): finish
 * the tasks whose records are loaded, then stream the waiting records in from
 * the card, highest priority first. Returns 1 if there may be more to do.
 *
 * The request flags are volatile because they must be set from outside the
 * loop below: this function clears 0x80 and then tests it on every pass, and
 * nothing the loop calls sets it. func_0203953c and func_02039180, among
 * others, store 0x81 there when a request is queued, and neither takes the
 * OSMutex at data_0219b384 that this function holds; nor does the path to them
 * from func_02035954 (func_020354bc, func_0203a194 with mode 0, func_0203a5d4).
 * That those run on another thread is inferred.
 *
 * func_02038c54 unlocks the mutex itself before it returns 1, so the two early
 * returns after it do not.
 *
 * finish_task: the original has one copy of this block, reached from the
 * finished callback and from an empty record list. */
#include <nitro/os_thread.h>
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Rec Rec;
typedef struct Entry { int f0; Rec *owner; short state; u16 mode; } Entry;
struct Rec { char pad[8]; Entry *entry; int size, remaining, id, offset; u8 refs; signed char state; u8 f1e, priority; char payload[1]; };
typedef struct Task { int f0, active, flags, fc; void *work; int ids[8]; Rec *records[8]; u16 mask; u8 f56, f57, state, f59, f5a, f5b; } Task;
typedef struct { int f0; char pad[6]; u16 h_a; } state_0_a_t;
extern char data_0219b384[];
extern Task data_0219c4e8[];
typedef struct { volatile u16 flags; u16 f2, f4; } Ctl;
extern Ctl data_0219c480;
extern state_0_a_t data_0219c494;
extern int func_02038c54(void);
extern void *func_02038d2c(void *a);
extern int func_02038e58(Entry *, int, void *, int, int, int);
extern int func_020399dc(Task *, int);
extern void *func_0203a84c(int a0);
extern void func_0203aae8(Task *);
extern int func_0207cfdc(state_0_a_t *p, char *q);
extern void func_02089008(int idx, int arg);
extern void func_02092748(OSMutex *mutex);
extern void func_020927b8(char *self);
/* The IRQ primitive returns the saved interrupt mask in r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
int func_02039d28(void) {
    int i;
    int active = 0;
    int priority = 0;
    Task *task;
    func_020927b8(data_0219b384);
    task = data_0219c4e8;
    for (i = 0; i < 32; i++, task++) {
        if (task->active != 0 && task->state != 1) {
            int mode = 0;
            active++;
            if (task->flags & 0x400) {
                mode = 2;
                if (task->flags & 0x200) mode = 1;
            }
            if (mode > priority) priority = mode;
            if (func_02038c54()) return 1;
            if (task->state == 4) continue;
            if (task->state == 3) {
                int result = func_020399dc(task, task->flags);
                if (result == 0) continue;
                if (result < 0) task->state = 4;
                else {
finish_task:
                    task->state = 1;
                    active--;
                }
            } else {
                int j;
                for (j = 0; j < 8; j++) {
                    int id = task->ids[j];
                    Rec *r;
                    if (id == 0xffff) {
                        if (task->work == 0) goto finish_task;
                        task->state = 3;
                        break;
                    }
                    r = task->records[j];
                    if (r == 0 && !(task->mask & (1 << j))) r = func_0203a84c(id);
                    if (r != 0 && r->state != 1) {
                        if (r->state == -1) func_0203aae8(task);
                        break;
                    }
                }
            }
        }
    }
    if (active <= 0) {
        data_0219c480.flags = 0;
        func_02092748((OSMutex *)data_0219b384);
        return 0;
    } else {
        int completed, count;
        Entry *entry;
        Rec *r;
        count = 0;
        completed = 0;
        r = 0;
        data_0219c480.flags &= ~0x80;
        for (;;) {
            if (func_02038c54()) return 1;
            if (data_0219c480.flags & 0x80) break;
            r = (Rec *)func_0207cfdc(&data_0219c494, (char *)r);
            if (r == 0) {
                if (completed != 0) break;
                if (count == 0) { if (--priority < 0) break; }
                count = 0;
                continue;
            }
            if (r->state == 1) continue;
            if (r->priority < priority) continue;
            count++;
            switch (r->state) {
            case 2:
                r->remaining = r->size;
                r->state = 4;
            case 4: {
                Entry *slot = func_02038d2c(r);
                if (slot == 0) continue;
                r->entry = slot;
                slot->owner = r;
                slot->mode = r->priority;
                slot->state = 1;
                r->state = 3;
            }
            case 3:
                entry = r->entry;
                if (entry == 0) {
                    r->state = -1;
                    r->entry = 0;
                    continue;
                }
                if (entry->state == 1) {
                    int amount = r->remaining;
                    int position = r->size - amount;
                    if (amount != 0) {
                        int time;
                        if (amount > 0x200) {
                            amount = 0x200;
                            if (position == 0) amount = -512;
                        }
                        time = 0xb6 - *(volatile u16 *)0x04000006;
                        if (time <= -42) time += 0x107;
                        if (time < 0) {
                            r->state = 4;
                            r->entry->owner = 0;
                            r->entry = 0;
                        } else {
                            int result = func_02038e58(entry, r->id, r->payload, amount, position, r->offset);
                            if (result < 0) entry->state = -1;
                            else { r->remaining -= result; entry->state = 0; }
                        }
                    }
                }
                if ((unsigned int)(entry->state + 1) <= 1) {
                    if (entry->state != 0) r->state = -1;
                    else {
                        r->state = 4;
                        if (r->remaining == 0) {
                            int irq;
                            completed = 1;
                            count--;
                            irq = OS_DisableIrq();
                            r->state = 1;
                            if (!(r->id & 0x8000000)) func_02089008(r->id, (int)r->payload);
                            OS_RestoreIrq(irq);
                        }
                    }
                    r->entry->owner = 0;
                    r->entry = 0;
                }
                break;
            }
        }
    }
    func_02092748((OSMutex *)data_0219b384);
    return 1;
}
