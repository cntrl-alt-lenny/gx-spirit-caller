; The pack page and the card on the upper screen: variables without a value at the start.

        .bss

        .global gOv006_PackPageDestructor
gOv006_PackPageDestructor:
        .space 0xc
        .global gOv006_PackPagePlace
gOv006_PackPagePlace:
        .space 0x14
        .global gOv006_PackPage
gOv006_PackPage:
        .space 0x230
        .global gOv006_CardInfoDestructor
gOv006_CardInfoDestructor:
        .space 0xc
        .global gOv006_CardInfo
gOv006_CardInfo:
        .space 0x38
        .global gOv006_PackInfoDestructor
gOv006_PackInfoDestructor:
        .space 0xc
