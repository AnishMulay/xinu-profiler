
    .globl zfunction
zfunction:
    push    %ebp
    mov     %esp,%ebp
    andl    $0xfffff00f,0x8(%ebp)
    shll    $0x8,0x8(%ebp)
    orl     $0xff, 0x8(%ebp)
    mov     0x8(%ebp),%eax
    pop     %ebp
    ret