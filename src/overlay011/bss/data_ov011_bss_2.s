; Variables of overlay 11 that start at zero: the record that removes the walk grid at the end, and
; the grid.

        .bss

        .global gOv011_WalkGridDestructor
gOv011_WalkGridDestructor:
        .space 0xc
        .global gOv011_WalkGrid
gOv011_WalkGrid:
        .space 0x14
