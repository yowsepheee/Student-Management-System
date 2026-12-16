
; marks.asm
; Separate MASM x64 module

.code

PUBLIC calculateTotalASM

calculateTotalASM PROC
    xor eax, eax

    add eax, DWORD PTR [rcx]
    add eax, DWORD PTR [rcx+4]
    add eax, DWORD PTR [rcx+8]
    add eax, DWORD PTR [rcx+12]
    add eax, DWORD PTR [rcx+16]

    ret
calculateTotalASM ENDP

END
