        .text
        .globl _start
_start: jmp _StdWrapper

        .globl _ErrorMsg
_ErrorMsg:
        move.l  4(sp),d0
        move.l  a6,-(sp)
        move.l  _RexxSysBase,a6
        jsr     -96(a6)
        move.l  (sp)+,a6
        move.l  8(sp),a1
        move.l  a0,(a1)
        rts
