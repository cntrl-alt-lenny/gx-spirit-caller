        .bss

        .global gMbCommWork
gMbCommWork:
        .space 0x4
        .global gMbWork
gMbWork:
        .space 0x4
        .global gMbScanParam
gMbScanParam:
        .space 0x20
        .global gMbTaskWorker
gMbTaskWorker:
        .space 0x4
        .global gMbParentPieceBuffer
gMbParentPieceBuffer:
        .space 0x4
