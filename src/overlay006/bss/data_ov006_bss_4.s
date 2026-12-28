; The 3D model, and what belongs to gOv006_RecipePage: variables without a value at the start.

        .bss

        .global gOv006_ModelViewDestructor
gOv006_ModelViewDestructor:
        .space 0xc
        .global gOv006_ModelView
gOv006_ModelView:
        .space 0x20
        .global gOv006_RecipePageDestructor
gOv006_RecipePageDestructor:
        .space 0xc
        .global gOv006_RecipePagePlace
gOv006_RecipePagePlace:
        .space 0x10
        .global gOv006_RecipePagePlace_Places
gOv006_RecipePagePlace_Places:
        .space 0x20
