; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 17 .bss symbols, range 0x021a674c..0x021a8288.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 6 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 3 of 3, cm-bss-convert-7).

        .bss

        .global gSndFreeCommands
gSndFreeCommands:
        .space 0x4
        .global gSndFinishedCommandTag
gSndFinishedCommandTag:
        .space 0x4
        .global gSndPendingCommandHead
gSndPendingCommandHead:
        .space 0x4
        .global gSndCommandListTail
gSndCommandListTail:
        .space 0x4
        .global gSndFreeCommandTail
gSndFreeCommandTail:
        .space 0x4
        .global gSNDi_ReplyReadIndex
gSNDi_ReplyReadIndex:
        .space 0x4
        .global gSndSentListWriteIndex
gSndSentListWriteIndex:
        .space 0x4
        .global gSndWaitingCommandListCount
gSndWaitingCommandListCount:
        .space 0x4
        .global gSndCurrentCommandTag
gSndCurrentCommandTag:
        .space 0x4
        .global gSndFlushedCommands
gSndFlushedCommands:
        .space 0x30
        .global gSndSharedWorkBuffer
gSndSharedWorkBuffer:
        .space 0x280
        .global gSndCommandPool
gSndCommandPool:
        .space 0x1000
        .global data_021a7a20
data_021a7a20:
        .space 0x7e8
        .global gSndCommandPool_Last
gSndCommandPool_Last:
        .space 0x18
        .global gSNDi_AlarmHandlers
gSNDi_AlarmHandlers:
        .space 0x60
        .global gSndSharedWork
gSndSharedWork:
        .space 0x4
        .global gPxiFifoInitialised
gPxiFifoInitialised:
        .space 0x4
