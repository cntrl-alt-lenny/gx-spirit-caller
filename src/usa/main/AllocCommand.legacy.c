#include <nitro/os_irq.h>

#include <nitro/snd.h>

extern SndCommand *gSndFreeCommands;  /* head */
extern SndCommand *gSndFreeCommandTail;  /* tail */

SndCommand *AllocCommand(void) {
    int saved;
    SndCommand *head;
    SndCommand *nxt;
    saved = OS_DisableIrq();
    head = gSndFreeCommands;
    if (head == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    nxt = head->next;
    gSndFreeCommands = nxt;
    if (nxt == 0) {
        gSndFreeCommandTail = 0;
    }
    OS_RestoreIrq(saved);
    return head;
}
