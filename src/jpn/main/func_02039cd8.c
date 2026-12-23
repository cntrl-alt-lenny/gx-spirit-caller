/* func_02039cd8: one pass of the sound loader thread (func_020398cc): finish
 * the tasks whose records are loaded, then stream the waiting records in from
 * the card, highest priority first. Returns 1 if there may be more to do.
 *
 * The request flags are volatile because they must be set from outside the
 * loop below: this function clears 0x80 and then tests it on every pass, and
 * nothing the loop calls sets it. func_020394ec and func_02039130, among
 * others, store 0x81 there when a request is queued, and neither takes the
 * OSMutex at data_0219b2a4 that this function holds; nor does the path to them
 * from func_02035904 (func_0203546c, func_0203a144 with mode 0, func_0203a584).
 * That those run on another thread is inferred.
 *
 * func_02038c04 unlocks the mutex itself before it returns 1, so the two early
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
extern char data_0219b2a4[];
extern Task data_0219c408[];
typedef struct { volatile u16 flags; u16 f2, f4; } Ctl;
extern Ctl data_0219c3a0;
extern state_0_a_t data_0219c3b4;
extern int func_02038c04(void);
extern void *func_02038cdc(void *a);
extern int func_02038e08(Entry *, int, void *, int, int, int);
extern int func_0203998c(Task *, int);
extern void *func_0203a7fc(int a0);
extern void func_0203aa98(Task *);
extern int func_0207cef4(state_0_a_t *p, char *q);
extern void func_02088f20(int idx, int arg);
extern void func_02092660(OSMutex *mutex);
extern void func_020926d0(char *self);
/* The IRQ primitive returns the saved interrupt mask in r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
int func_02039cd8(void) {
    int i;
    int active = 0;
    int priority = 0;
    Task *task;
    func_020926d0(data_0219b2a4);
    task = data_0219c408;
    for (i = 0; i < 32; i++, task++) {
        if (task->active != 0 && task->state != 1) {
            int mode = 0;
            active++;
            if (task->flags & 0x400) {
                mode = 2;
                if (task->flags & 0x200) mode = 1;
            }
            if (mode > priority) priority = mode;
            if (func_02038c04()) return 1;
            if (task->state == 4) continue;
            if (task->state == 3) {
                int result = func_0203998c(task, task->flags);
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
                    if (r == 0 && !(task->mask & (1 << j))) r = func_0203a7fc(id);
                    if (r != 0 && r->state != 1) {
                        if (r->state == -1) func_0203aa98(task);
                        break;
                    }
                }
            }
        }
    }
    if (active <= 0) {
        data_0219c3a0.flags = 0;
        func_02092660((OSMutex *)data_0219b2a4);
        return 0;
    } else {
        int completed, count;
        Entry *entry;
        Rec *r;
        count = 0;
        completed = 0;
        r = 0;
        data_0219c3a0.flags &= ~0x80;
        for (;;) {
            if (func_02038c04()) return 1;
            if (data_0219c3a0.flags & 0x80) break;
            r = (Rec *)func_0207cef4(&data_0219c3b4, (char *)r);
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
                Entry *slot = func_02038cdc(r);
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
                            int result = func_02038e08(entry, r->id, r->payload, amount, position, r->offset);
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
                            if (!(r->id & 0x8000000)) func_02088f20(r->id, (int)r->payload);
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
    func_02092660((OSMutex *)data_0219b2a4);
    return 1;
}
