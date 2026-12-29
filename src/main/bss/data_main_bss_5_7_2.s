        .bss

        .global gWmCommandBufferMessages
gWmCommandBufferMessages:
        .space 0x28
        .global gWmPortEvent
gWmPortEvent:
        .space 0x14
        .global gWmPortEvent_Mac
gWmPortEvent_Mac:
        .space 0x10
        .global gWmPortEvent_Ssid
gWmPortEvent_Ssid:
        .space 0x24
        .global gWmCommandBuffers
gWmCommandBuffers:
        .space 0xa00
