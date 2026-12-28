; .bss from 0x021a666c to 0x021a81a8: objects that no C file defines yet.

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
        .global data_021a7940
data_021a7940:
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
