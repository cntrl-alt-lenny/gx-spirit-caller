; .bss from 0x021aa050 to 0x021aa3c0: objects that no C file defines yet.

        .bss

        .global gRuntimeSignalMutex
gRuntimeSignalMutex:
        .space 0x30
        .global gStderrBuffer
gStderrBuffer:
        .space 0x100
        .global gStdoutBuffer
gStdoutBuffer:
        .space 0x100
        .global gStdinBuffer
gStdinBuffer:
        .space 0x100
        .global gErrno
gErrno:
        .space 0x4
        .global gSignalHandlers
gSignalHandlers:
        .space 0x1c
        .global gGlobalDestructorChain
gGlobalDestructorChain:
        .space 0x20

