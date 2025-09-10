.include "xc.inc"

.text                       ;BP (put the following data in ROM(program memory))

; This is a library, thus it can *not* contain a _main function: the C file will
; define main().  However, we will need a .global statement to make available ASM
; functions to C code.
; All functions utilized outside of this file will need to have a leading 
; underscore (_) and be included in a comment delimited list below.
.global _write_0, _write_1, _bsv_wait_100us, _bsv_wait_1ms
    
    _write_0: ;2 ;19
    mov #16, W0
    mov W0, LATA ;1
    repeat #2 ;1
    nop ;4
    clr LATA ;1
    repeat #5 ;1
    nop ;6
    return ;3
    
    _write_1: ;2 ;21
    mov #16, W0 ;1
    mov W0, LATA
    repeat #7 ;1
    nop ;9
    clr LATA ;1
    repeat #2 ;1
    nop ;3
    return ;3
    
    _bsv_wait_100us: ;2
    repeat #1593 ;1
    nop ; 1594
    return ;3
    
    _bsv_wait_1ms:;2
    repeat #15993 ;1
    nop ;15994
    return ;3
    