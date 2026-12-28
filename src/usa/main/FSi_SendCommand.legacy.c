#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern int FSi_ExecuteSyncCommand(FsFile *self);

int FSi_SendCommand(FsFile *self, int type) {
    FSArchive *ctx = self->archive;
    int mask = 1 << type;
    int irq;
    FsQueueLink *head, *cur, *next;
    int active;

    self->command = type;
    self->result = 2;
    self->flags |= 1;
    irq = OS_DisableIrq();
    if (ctx->flags & 0x80) {
        FSi_ReleaseCommand(self, 3);
        OS_RestoreIrq(irq);
        return 0;
    }
    head = &ctx->queueHead;
    if (mask & 0x1fc) {
        self->flags |= 4;
    }
    cur = self->link.prev;
    next = self->link.next;
    if (cur) {
        cur->next = next;
    }
    if (next) {
        next->prev = cur;
    }
    cur = head;
    next = cur->next;
    while (next) {
        cur = next;
        next = next->next;
    }
    cur->next = &self->link;
    self->link.prev = cur;
    self->link.next = 0;
    active = 0;
    if (ctx->flags & 8) {
        active = 1;
    }
    if (!active && !(ctx->flags & 0x10)) {
        ctx->flags |= 0x10;
        OS_RestoreIrq(irq);
        if (ctx->modeBits & 0x200) {
            FsArchiveProc *proc = ctx->procHandler;
            proc(self, FS_COMMAND_BEGIN);
        }
        irq = OS_DisableIrq();
        self->flags |= 0x40;
        active = (self->flags & 4) ? 1 : 0;
        if (!active) {
            OS_RestoreIrq(irq);
            FSi_ExecuteAsyncCommand(self);
            return 1;
        }
        OS_RestoreIrq(irq);
    } else {
        active = (self->flags & 4) ? 1 : 0;
        if (!active) {
            OS_RestoreIrq(irq);
            return 1;
        }
        do {
            OS_SleepThread(&self->queue);
        } while (!(self->flags & 0x40));
        OS_RestoreIrq(irq);
    }
    return FSi_ExecuteSyncCommand(self);
}
