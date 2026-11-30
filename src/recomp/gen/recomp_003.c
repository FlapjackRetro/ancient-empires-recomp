#include "recomp_all.h"

void fn_06997(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06997");
    mem_write16(cpu, cpu->ds, 0xB72, (uint16_t)(0x0)); /* mov word ds:[0xB72], 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06B1A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06B1A");
    push16(cpu, cpu->si);                    /* push si */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    bios_int16(cpu);                         /* int 0x16 */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_06B1A_00002C;  /* jne 0x002C */
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    flags_cmp8(cpu, cpu->al, 0x3B);          /* cmp al, 0x3B */
    if (cc_b(cpu)) goto L_fn_06B1A_00002E;   /* jb 0x002E */
    flags_cmp8(cpu, cpu->al, 0x44);          /* cmp al, 0x44 */
    if (cc_g(cpu)) goto L_fn_06B1A_00002E;   /* jg 0x002E */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0792C(cpu);                           /* call 0x0E12 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    if (cc_e(cpu)) goto L_fn_06B1A_00002E;   /* je 0x002E */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x13B)); /* sub ax, 0x13B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07964(cpu);                           /* call 0x0E4A */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    goto L_fn_06B1A_00002E;                  /* jmp 0x002E */
L_fn_06B1A_00002C:;
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
L_fn_06B1A_00002E:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06B4A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06B4A");
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    bios_int16(cpu);                         /* int 0x16 */
    if (cc_e(cpu)) goto L_fn_06B4A_000015;   /* je 0x0015 */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_06B4A_000019;  /* jne 0x0019 */
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    goto L_fn_06B4A_00001B;                  /* jmp 0x001B */
    cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
    goto L_fn_06B4A_000019;                  /* jmp 0x0019 */
L_fn_06B4A_000015:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_06B4A_00001B;                  /* jmp 0x001B */
L_fn_06B4A_000019:;
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
L_fn_06B4A_00001B:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06B66(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06B66");
    goto L_fn_06B66_000006;                  /* jmp 0x0006 */
L_fn_06B66_000002:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    bios_int16(cpu);                         /* int 0x16 */
L_fn_06B66_000006:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06B4A(cpu);                           /* call 0xFFE4 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06B66_000002;  /* jne 0x0002 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06B74(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06B74");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB72)); /* mov ax, word ds:[0xB72] */
    goto L_fn_06B74_000005;                  /* jmp 0x0005 */
L_fn_06B74_000005:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06B7A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06B7A");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0x3508);            /* mov ax, 0x3508 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0xB7C, (uint16_t)(cpu->ax)); /* mov word ds:[0xB7C], ax */
    mem_write16(cpu, cpu->ds, 0xB7A, (uint16_t)(cpu->bx)); /* mov word ds:[0xB7A], bx */
    cpu->dx = (uint16_t)(0x6BCF);            /* mov dx, 0x6BCF */
    push16(cpu, SEG_0000);                   /* push cs */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ax = (uint16_t)(0x2508);            /* mov ax, 0x2508 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->al = (uint8_t)(0x36);               /* mov al, 0x36 */
    port_out8(cpu, 0x43, cpu->al);           /* out 0x43, al */
    cpu->ax = (uint16_t)(0x13B1);            /* mov ax, 0x13B1 */
    port_out8(cpu, 0x40, cpu->al);           /* out 0x40, al */
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    port_out8(cpu, 0x40, cpu->al);           /* out 0x40, al */
    cpu->al = (uint8_t)(0xB6);               /* mov al, 0xB6 */
    port_out8(cpu, 0x43, cpu->al);           /* out 0x43, al */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06BAC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06BAC");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB7A)); /* mov dx, word ds:[0xB7A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB7C)); /* mov ax, word ds:[0xB7C] */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x2508);            /* mov ax, 0x2508 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->al = (uint8_t)(0x36);               /* mov al, 0x36 */
    port_out8(cpu, 0x43, cpu->al);           /* out 0x43, al */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    port_out8(cpu, 0x40, cpu->al);           /* out 0x40, al */
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    port_out8(cpu, 0x40, cpu->al);           /* out 0x40, al */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06BCF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06BCF");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(0x1FA3);            /* mov bp, 0x1FA3 */
    cpu->ds = (uint16_t)(cpu->bp);           /* mov ds, bp */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->flags |= FLAG_IF;                   /* sti */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xC0D4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xC0D4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xC0D4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0D4), 0xD); /* cmp word ds:[0xC0D4], 0xD */
    if (cc_l(cpu)) goto L_fn_06BCF_000026;   /* jl 0x0026 */
    mem_write16(cpu, cpu->ds, 0xC0D4, (uint16_t)(0x0)); /* mov word ds:[0xC0D4], 0x0 */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    { uint16_t _o=0xB7A; uint16_t _s=cpu->ds; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xB7A] */
L_fn_06BCF_000026:;
    mem_write16(cpu, cpu->ds, 0xB76, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB76), 0x1))); /* add word ds:[0xB76], 0x1 */
    mem_write16(cpu, cpu->ds, 0xB78, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xB78), 0x0, 16))); /* adc word ds:[0xB78], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x237C), 0x0); /* cmp word ds:[0x237C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06BCF_000048;  /* jne 0x0048 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x176E), 0x0); /* cmp word ds:[0x176E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06BCF_000045;  /* jne 0x0045 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x1772), 0x0); /* cmp word ds:[0x1772], 0x0 */
    if (cc_e(cpu)) goto L_fn_06BCF_000048;   /* je 0x0048 */
L_fn_06BCF_000045:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C1A0(cpu);                           /* call 0x55D1 */
L_fn_06BCF_000048:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, 0x20, cpu->al);           /* out 0x20, al */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ret_ip = pop16(cpu); cpu->sp += 2; cpu->flags = pop16(cpu); return; /* iret */
}

void fn_06C26(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06C26");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB76))); /* add ax, word ds:[0xB76] */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xB78), 16)); /* adc dx, word ds:[0xB78] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_06C26_00001A;                  /* jmp 0x001A */
L_fn_06C26_00001A:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB78)); /* mov dx, word ds:[0xB78] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB76)); /* mov ax, word ds:[0xB76] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_06C26_00001A;   /* jb 0x001A */
    if (cc_ne(cpu)) goto L_fn_06C26_00002D;  /* jne 0x002D */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_06C26_00001A;   /* jb 0x001A */
L_fn_06C26_00002D:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06C57(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06C57");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB76))); /* add ax, word ds:[0xB76] */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xB78), 16)); /* adc dx, word ds:[0xB78] */
    mem_write16(cpu, cpu->ds, 0xC0D2, (uint16_t)(cpu->dx)); /* mov word ds:[0xC0D2], dx */
    mem_write16(cpu, cpu->ds, 0xC0D0, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0D0], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06C6F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06C6F");
    goto L_fn_06C6F_000002;                  /* jmp 0x0002 */
L_fn_06C6F_000002:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB78)); /* mov dx, word ds:[0xB78] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB76)); /* mov ax, word ds:[0xB76] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xC0D2)); /* cmp dx, word ds:[0xC0D2] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_06C6F_000002;   /* jb 0x0002 */
    if (cc_ne(cpu)) goto L_fn_06C6F_000017;  /* jne 0x0017 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC0D0)); /* cmp ax, word ds:[0xC0D0] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_06C6F_000002;   /* jb 0x0002 */
L_fn_06C6F_000017:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06C87(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06C87");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB78)); /* mov dx, word ds:[0xB78] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB76)); /* mov ax, word ds:[0xB76] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xC0D2)); /* cmp dx, word ds:[0xC0D2] */
    if (cc_a(cpu)) goto L_fn_06C87_000019;   /* ja 0x0019 */
    if (cc_b(cpu)) goto L_fn_06C87_000015;   /* jb 0x0015 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC0D0)); /* cmp ax, word ds:[0xC0D0] */
    if (cc_ae(cpu)) goto L_fn_06C87_000019;  /* jae 0x0019 */
L_fn_06C87_000015:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_06C87_00001E;                  /* jmp 0x001E */
L_fn_06C87_000019:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_06C87_00001E;                  /* jmp 0x001E */
L_fn_06C87_00001E:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06CA6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06CA6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->ds, 0xC0EA, (uint16_t)(cpu->bx)); /* mov word ds:[0xC0EA], bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3F2A)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x3F2A) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[bx+-0x3F2A] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0xC0E0, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0E0], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->si + 0x1))); /* mov cl, byte es:[si+0x1] */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov al, byte es:[si+0x2] */
    mem_write16(cpu, cpu->ds, 0xC0E8, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0E8], ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x3)); /* add si, 0x3 */
    mem_write16(cpu, cpu->ds, 0xC0E4, (uint16_t)(cpu->si)); /* mov word ds:[0xC0E4], si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->cx)); /* add si, cx */
    mem_write16(cpu, cpu->ds, 0xC0E6, (uint16_t)(cpu->si)); /* mov word ds:[0xC0E6], si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->cx)); /* add si, cx */
    mem_write16(cpu, cpu->ds, 0xC0E2, (uint16_t)(cpu->si)); /* mov word ds:[0xC0E2], si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->cx)); /* add si, cx */
    mem_write16(cpu, cpu->ds, 0xC0DE, (uint16_t)(cpu->si)); /* mov word ds:[0xC0DE], si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06CEA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06CEA");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EA)); /* mov ax, word ds:[0xC0EA] */
    goto L_fn_06CEA_000005;                  /* jmp 0x0005 */
L_fn_06CEA_000005:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06CF0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06CF0");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E8)); /* mov ax, word ds:[0xC0E8] */
    goto L_fn_06CF0_000005;                  /* jmp 0x0005 */
L_fn_06CF0_000005:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06CF6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06CF6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E0)); /* mov ax, word ds:[0xC0E0] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E4)); /* mov di, word ds:[0xC0E4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x4] */
L_fn_06CF6_000019:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_06CF6_000039;   /* je 0x0039 */
    flags_cmp8(cpu, cpu->al, 0xA);           /* cmp al, 0xA */
    if (cc_e(cpu)) goto L_fn_06CF6_00002F;   /* je 0x002F */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_06CF6_00002F;   /* je 0x002F */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di))); /* mov bl, byte es:[bx+di] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
    RECOMP_TICK(cpu);
    goto L_fn_06CF6_000019;                  /* jmp 0x0019 */
L_fn_06CF6_00002F:;
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_be(cpu)) goto L_fn_06CF6_000035;  /* jbe 0x0035 */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
L_fn_06CF6_000035:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    RECOMP_TICK(cpu);
    goto L_fn_06CF6_000019;                  /* jmp 0x0019 */
L_fn_06CF6_000039:;
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_be(cpu)) goto L_fn_06CF6_00003F;  /* jbe 0x003F */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
L_fn_06CF6_00003F:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06D3C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06D3C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    goto L_fn_06D3C_000034;                  /* jmp 0x0034 */
L_fn_06D3C_00000C:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0xA); /* cmp byte ss:[bp+-0x1], 0xA */
    if (cc_e(cpu)) goto L_fn_06D3C_000018;   /* je 0x0018 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0xD); /* cmp byte ss:[bp+-0x1], 0xD */
    if (cc_ne(cpu)) goto L_fn_06D3C_000023;  /* jne 0x0023 */
L_fn_06D3C_000018:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E8)); /* mov ax, word ds:[0xC0E8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), cpu->ax))); /* add word ss:[bp+0x6], ax */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    goto L_fn_06D3C_000034;                  /* jmp 0x0034 */
L_fn_06D3C_000023:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C6);                           /* call 0x968A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_06D3C_000034:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06D3C_00000C;  /* jne 0x000C */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06D86(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06D86");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
L_fn_06D86_000017:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_g(cpu)) goto L_fn_06D86_00002C;   /* jg 0x002C */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    flags_cmp16(cpu, cpu->si, cpu->bx);      /* cmp si, bx */
    if (cc_ge(cpu)) goto L_fn_06D86_000034;  /* jge 0x0034 */
    RECOMP_TICK(cpu);
    goto L_fn_06D86_000017;                  /* jmp 0x0017 */
L_fn_06D86_00002C:;
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    flags_cmp16(cpu, cpu->si, cpu->bx);      /* cmp si, bx */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_06D86_000017;   /* jl 0x0017 */
L_fn_06D86_000034:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06DCC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06DCC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->bp = (uint16_t)(cpu->si);           /* mov bp, si */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x2)); /* sub ax, 0x2 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, SEG_0000, 0x6DC7, (uint16_t)(cpu->ax)); /* mov word cs:[0x6DC7], ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x2)); /* add si, 0x2 */
    mem_write16(cpu, SEG_0000, 0x6DC9, (uint16_t)(0x0)); /* mov word cs:[0x6DC9], 0x0 */
    mem_write16(cpu, SEG_0000, 0x6DC5, (uint16_t)(0x9)); /* mov word cs:[0x6DC5], 0x9 */
L_fn_06DCC_00002E:;
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->di)); /* mov word ds:[bx], di */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
L_fn_06DCC_000033:;
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_0000, 0x6DC9)); /* mov dx, word cs:[0x6DC9] */
    cpu->bl = (uint8_t)(mem_read8(cpu, SEG_0000, 0x6DCB)); /* mov bl, byte cs:[0x6DCB] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_0000, 0x6DC5)); /* mov cx, word cs:[0x6DC5] */
L_fn_06DCC_000045:;
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_l(cpu)) goto L_fn_06DCC_000053;   /* jl 0x0053 */
L_fn_06DCC_00004B:;
    { uint8_t _v = (uint8_t)cpu->bl; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> 8)) & 1) ? FLAG_OF : 0); cpu->bl = (uint8_t)((uint8_t)_r); } } /* rcl bl, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcl ax, 0x1 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_06DCC_000045; /* loop 0x0045 */
    goto L_fn_06DCC_000060;                  /* jmp 0x0060 */
L_fn_06DCC_000053:;
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov bl, byte ds:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_0000, 0x6DC7, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_0000, 0x6DC7), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word cs:[0x6DC7] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06DCC_00004B;  /* jne 0x004B */
L_fn_06DCC_000060:;
    mem_write16(cpu, SEG_0000, 0x6DC9, (uint16_t)(cpu->dx)); /* mov word cs:[0x6DC9], dx */
    mem_write8(cpu, SEG_0000, 0x6DCB, (uint8_t)(cpu->bl)); /* mov byte cs:[0x6DCB], bl */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    flags_cmp16(cpu, cpu->ax, 0x100);        /* cmp ax, 0x100 */
    if (cc_ne(cpu)) goto L_fn_06DCC_000077;  /* jne 0x0077 */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_0000, 0x6DC5, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_0000, 0x6DC5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word cs:[0x6DC5] */
    RECOMP_TICK(cpu);
    goto L_fn_06DCC_000033;                  /* jmp 0x0033 */
L_fn_06DCC_000077:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_0000, 0x6DC7), 0x0); /* cmp word cs:[0x6DC7], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06DCC_000082;  /* jne 0x0082 */
    goto L_fn_06DCC_00012B;                  /* jmp 0x012B */
L_fn_06DCC_000082:;
    flags_cmp16(cpu, cpu->ax, 0xFF);         /* cmp ax, 0xFF */
    if (cc_le(cpu)) goto L_fn_06DCC_0000AE;  /* jle 0x00AE */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x101)); /* sub ax, 0x101 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bp)); /* add ax, bp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov ax, word ds:[si] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2))); /* mov cx, word ds:[si+0x2] */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    flags_logic16(cpu, cpu->cx & 0x1);       /* test cx, 0x1 */
    if (cc_e(cpu)) goto L_fn_06DCC_0000A5;   /* je 0x00A5 */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
L_fn_06DCC_0000A5:;
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    goto L_fn_06DCC_0000AF;                  /* jmp 0x00AF */
L_fn_06DCC_0000AE:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_06DCC_0000AF:;
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_0000, 0x6DC9)); /* mov dx, word cs:[0x6DC9] */
    cpu->bl = (uint8_t)(mem_read8(cpu, SEG_0000, 0x6DCB)); /* mov bl, byte cs:[0x6DCB] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_0000, 0x6DC5)); /* mov cx, word cs:[0x6DC5] */
L_fn_06DCC_0000C1:;
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_l(cpu)) goto L_fn_06DCC_0000CF;   /* jl 0x00CF */
L_fn_06DCC_0000C7:;
    { uint8_t _v = (uint8_t)cpu->bl; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> 8)) & 1) ? FLAG_OF : 0); cpu->bl = (uint8_t)((uint8_t)_r); } } /* rcl bl, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcl ax, 0x1 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_06DCC_0000C1; /* loop 0x00C1 */
    goto L_fn_06DCC_0000DC;                  /* jmp 0x00DC */
L_fn_06DCC_0000CF:;
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov bl, byte ds:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_0000, 0x6DC7, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_0000, 0x6DC7), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word cs:[0x6DC7] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06DCC_0000C7;  /* jne 0x00C7 */
L_fn_06DCC_0000DC:;
    mem_write16(cpu, SEG_0000, 0x6DC9, (uint16_t)(cpu->dx)); /* mov word cs:[0x6DC9], dx */
    mem_write8(cpu, SEG_0000, 0x6DCB, (uint8_t)(cpu->bl)); /* mov byte cs:[0x6DCB], bl */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    flags_cmp16(cpu, cpu->ax, 0x100);        /* cmp ax, 0x100 */
    if (cc_ne(cpu)) goto L_fn_06DCC_0000F3;  /* jne 0x00F3 */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_0000, 0x6DC5, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_0000, 0x6DC5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word cs:[0x6DC5] */
    RECOMP_TICK(cpu);
    goto L_fn_06DCC_0000AF;                  /* jmp 0x00AF */
L_fn_06DCC_0000F3:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_0000, 0x6DC7), 0x0); /* cmp word cs:[0x6DC7], 0x0 */
    if (cc_e(cpu)) goto L_fn_06DCC_00012B;   /* je 0x012B */
    flags_cmp16(cpu, cpu->ax, 0xFF);         /* cmp ax, 0xFF */
    if (cc_le(cpu)) goto L_fn_06DCC_000127;  /* jle 0x0127 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x101)); /* sub ax, 0x101 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bp)); /* add ax, bp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov ax, word ds:[si] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2))); /* mov cx, word ds:[si+0x2] */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    flags_logic16(cpu, cpu->cx & 0x1);       /* test cx, 0x1 */
    if (cc_e(cpu)) goto L_fn_06DCC_00011E;   /* je 0x011E */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
L_fn_06DCC_00011E:;
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    goto L_fn_06DCC_000128;                  /* jmp 0x0128 */
L_fn_06DCC_000127:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_06DCC_000128:;
    RECOMP_TICK(cpu);
    goto L_fn_06DCC_00002E;                  /* jmp 0x002E */
L_fn_06DCC_00012B:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06EFF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06EFF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cx = (uint16_t)(0x8);               /* mov cx, 0x8 */
L_fn_06EFF_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov ax, word es:[di] */
    { uint16_t _r = cpu->ax & 0xF0F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF0F */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_06EFF_000013; /* loop 0x0013 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x10)); /* add di, 0x10 */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = (uint16_t)cpu->al * cpu->ah; cpu->ax = _r; cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (_r > 0xFF ? FLAG_CF|FLAG_OF : 0); } /* mul ah */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
L_fn_06EFF_000028:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xF00F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF00F */
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->al)); /* xlat */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->al)); /* xlat */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _r = cpu->al | cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, ah */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_06EFF_000028; /* loop 0x0028 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06F4B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06F4B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->ds = _s; } /* lds bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->cx = (uint16_t)(0xF);               /* mov cx, 0xF */
L_fn_06F4B_00001A:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xC030; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xC030 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1001)); /* add ax, 0x1001 */
    { uint8_t _r = cpu->al | cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, ah */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_06F4B_00001A; /* loop 0x001A */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x10)); /* add di, 0x10 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov ax, word es:[di] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->dh = (uint8_t)(cpu->al);            /* mov dh, al */
    { uint16_t _r = (uint16_t)cpu->al * cpu->ah; cpu->ax = _r; cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (_r > 0xFF ? FLAG_CF|FLAG_OF : 0); } /* mul ah */
    cpu->bp = (uint16_t)(cpu->ax);           /* mov bp, ax */
    { uint8_t _r = cpu->cl ^ cpu->cl; flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* xor cl, cl */
    cpu->dl = (uint8_t)(cpu->dh);            /* mov dl, dh */
L_fn_06F4B_000044:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFF0 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->al)); /* xlat */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, cl */
    { uint8_t _t = cpu->ah; cpu->ah = (uint8_t)(cpu->al); cpu->al = (uint8_t)(_t); } /* xchg ah, al */
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->al)); /* xlat */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, cl */
    { uint16_t _r = cpu->ax & 0xF00F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF00F */
    { uint8_t _r = cpu->al | cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, ah */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
    if (cc_e(cpu)) goto L_fn_06F4B_000070;   /* je 0x0070 */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06F4B_000044;  /* jne 0x0044 */
    cpu->dl = (uint8_t)(cpu->dh);            /* mov dl, dh */
    { uint8_t _r = cpu->cl ^ 0x4; flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* xor cl, 0x4 */
    RECOMP_TICK(cpu);
    goto L_fn_06F4B_000044;                  /* jmp 0x0044 */
L_fn_06F4B_000070:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06FC3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06FC3");
    mem_write16(cpu, cpu->ds, 0xB83, (uint16_t)(0x0)); /* mov word ds:[0xB83], 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06FCA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06FCA");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC0EE);            /* mov ax, 0xC0EE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0xF880 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06FDA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06FDA");
    mem_write16(cpu, cpu->ds, 0xC0FA, (uint16_t)(0x0)); /* mov word ds:[0xC0FA], 0x0 */
    mem_write16(cpu, cpu->ds, 0xB83, (uint16_t)(0x1)); /* mov word ds:[0xB83], 0x1 */
    mem_write16(cpu, cpu->ds, 0xC0FC, (uint16_t)(0x1)); /* mov word ds:[0xC0FC], 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x93EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07202(cpu);                           /* call 0x0228 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07298(cpu);                           /* call 0x02BE */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0738A(cpu);                           /* call 0x03B0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07417(cpu);                           /* call 0x043D */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07443(cpu);                           /* call 0x0469 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93C5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0747B(cpu);                           /* call 0x04A1 */
    mem_write16(cpu, cpu->ds, 0xC0FA, (uint16_t)(0x1)); /* mov word ds:[0xC0FA], 0x1 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0703E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0703E");
    goto L_fn_0703E_000040; /* secondary entry @ +0x40 */
L_fn_0703E_000000:;
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x93CB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07202(cpu);                           /* call 0x0204 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07298(cpu);                           /* call 0x029A */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0738A(cpu);                           /* call 0x038C */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07417(cpu);                           /* call 0x0419 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07443(cpu);                           /* call 0x0445 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0747B(cpu);                           /* call 0x047D */
L_fn_0703E_000039:;
    mem_write16(cpu, cpu->ds, 0xC0FA, (uint16_t)(0x1)); /* mov word ds:[0xC0FA], 0x1 */
    cpu->sp += 2; return;                    /* ret */
L_fn_0703E_000040:;
    push16(cpu, cpu->si);                    /* push si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB85), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xB85] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0020F(cpu);                           /* call 0x9211 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB83)); /* mov ax, word ds:[0xB83] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_be(cpu)) goto L_fn_0703E_000056;  /* jbe 0x0056 */
    goto L_fn_0703E_00015D;                  /* jmp 0x015D */
L_fn_0703E_000056:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x705D))); return; /* jmp word cs:[bx+0x705D] */
    RECOMP_TICK(cpu);
    if (cc_o(cpu)) goto L_fn_0703E_000000;   /* jo 0x0000 */
    RECOMP_TICK(cpu);
    if (cc_o(cpu)) goto L_fn_0703E_000039;   /* jo 0x0039 */
    if (cc_o(cpu)) goto L_fn_0703E_0000C1;   /* jo 0x00C1 */
    if (cc_no(cpu)) goto L_fn_0703E_000070;  /* jno 0x0070 */
    if (cc_no(cpu)) { fn_07067(cpu); return; } /* tail-jcc 0x007067 */ /* jno 0x0069 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint8_t _v = cpu->al; uint8_t _c = (0x60) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x60 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
L_fn_0703E_000070:;
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x93AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0703E_00015D;                  /* jmp 0x015D */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x94);              /* mov ax, 0x94 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x184);             /* mov ax, 0x184 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0x93B6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
L_fn_0703E_0000C1:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x94);              /* mov ax, 0x94 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0703E_00015D;                  /* jmp 0x015D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x91D0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x93AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0703E_00015D;                  /* jmp 0x015D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x91D0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00355(cpu);                           /* call 0x9357 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0FC)); /* push word ds:[0xC0FC] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x91D0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x130);             /* mov ax, 0x130 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA3);              /* mov ax, 0xA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x93AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0703E_00015D;                  /* jmp 0x015D */
L_fn_0703E_00015D:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x91D0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
L_fn_0703E_000163:;
    cpu->sp += 2; return;                    /* ret */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xB85), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xB85] */
    if (cc_ge(cpu)) goto L_fn_0703E_000172;  /* jge 0x0172 */
L_fn_0703E_00016A:;
    mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(0x0)); /* mov word ds:[0xB85], 0x0 */
    goto L_fn_0703E_00017C;                  /* jmp 0x017C */
L_fn_0703E_000172:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB85), 0x0); /* cmp word ds:[0xB85], 0x0 */
    if (cc_e(cpu)) goto L_fn_0703E_00017C;   /* je 0x017C */
    goto L_fn_0703E_0001FC;                  /* jmp 0x01FC */
L_fn_0703E_00017C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB83)); /* mov ax, word ds:[0xB83] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_a(cpu)) goto L_fn_0703E_0001FC;   /* ja 0x01FC */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x718C))); return; /* jmp word cs:[bx+0x718C] */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
L_fn_0703E_00018F:;
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_0703E_000163;  /* jno 0x0163 */
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_0703E_00016A;  /* jno 0x016A */
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_0703E_00018F;  /* jno 0x018F */
    if (cc_no(cpu)) { recomp_dispatch(cpu, 0x717, 0xB); return; } /* tail-jcc 0x00717B */ /* jno 0x017D */
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_0703E_00015D;  /* jno 0x015D */
    push16(cpu, cpu->ds);                    /* push ds */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { uint8_t _v = mem_read8(cpu, cpu->ds, 0x478B); uint8_t _c = (0x4) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); mem_write8(cpu, cpu->ds, 0x478B, (uint8_t)(_r)); } } /* shl byte ds:[0x478B], 0x4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x93CB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x93A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0703E_0001FC;                  /* jmp 0x01FC */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075F3(cpu);                           /* call 0x05F5 */
    goto L_fn_0703E_0001FC;                  /* jmp 0x01FC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F8)); /* push word ds:[0xC0F8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F6)); /* push word ds:[0xC0F6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07695(cpu);                           /* call 0x0697 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_0703E_0001FC;                  /* jmp 0x01FC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0EC)); /* push word ds:[0xC0EC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F4)); /* push word ds:[0xC0F4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F2)); /* push word ds:[0xC0F2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07856(cpu);                           /* call 0x0858 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_0703E_0001FC;                  /* jmp 0x01FC */
L_fn_0703E_0001FC:;
    cpu->sp += 2; return;                    /* ret */
    mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(0x0)); /* mov word ds:[0xB85], 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07067(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07067");
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0FC)); /* push word ds:[0xC0FC] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x9167 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x9341 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9338 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    fn_0715B(cpu); return; /* tail-jmp 0x00715B */ /* jmp 0x00F4 */
}

void fn_0709E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0709E");
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x94);              /* mov ax, 0x94 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x184);             /* mov ax, 0x184 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0x9316 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x94);              /* mov ax, 0x94 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9301 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    fn_0715B(cpu); return; /* tail-jmp 0x00715B */ /* jmp 0x00BD */
}

void fn_070D5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_070D5");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x90F9 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x92D3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x92CA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    fn_0715B(cpu); return; /* tail-jmp 0x00715B */ /* jmp 0x0086 */
}

void fn_07108(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07108");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x90C6 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00355(cpu);                           /* call 0x924D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0FC)); /* push word ds:[0xC0FC] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x90C6 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x130);             /* mov ax, 0x130 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA3);              /* mov ax, 0xA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x92A0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9297 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    fn_0715B(cpu); return; /* tail-jmp 0x00715B */ /* jmp 0x0053 */
}

void fn_0715B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0715B");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x9073 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07162(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07162");
    goto L_fn_07162_000007; /* secondary entry @ +0x7 */
L_fn_07162_000000:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x9073 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
L_fn_07162_000006:;
    cpu->sp += 2; return;                    /* ret */
L_fn_07162_000007:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xB85), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xB85] */
    if (cc_ge(cpu)) goto L_fn_07162_000015;  /* jge 0x0015 */
L_fn_07162_00000D:;
    mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(0x0)); /* mov word ds:[0xB85], 0x0 */
    goto L_fn_07162_00001F;                  /* jmp 0x001F */
L_fn_07162_000015:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB85), 0x0); /* cmp word ds:[0xB85], 0x0 */
    if (cc_e(cpu)) goto L_fn_07162_00001F;   /* je 0x001F */
    goto L_fn_07162_00009F;                  /* jmp 0x009F */
L_fn_07162_00001F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB83)); /* mov ax, word ds:[0xB83] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_a(cpu)) goto L_fn_07162_00009F;   /* ja 0x009F */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x718C))); return; /* jmp word cs:[bx+0x718C] */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
L_fn_07162_000032:;
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_07162_000006;  /* jno 0x0006 */
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_07162_00000D;  /* jno 0x000D */
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_07162_000032;  /* jno 0x0032 */
    if (cc_no(cpu)) { recomp_dispatch(cpu, 0x717, 0xB); return; } /* tail-jcc 0x00717B */ /* jno 0x0020 */
    RECOMP_TICK(cpu);
    if (cc_no(cpu)) goto L_fn_07162_000000;  /* jno 0x0000 */
    push16(cpu, cpu->ds);                    /* push ds */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { uint8_t _v = mem_read8(cpu, cpu->ds, 0x478B); uint8_t _c = (0x4) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); mem_write8(cpu, cpu->ds, 0x478B, (uint8_t)(_r)); } } /* shl byte ds:[0x478B], 0x4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x926E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9244 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_07162_00009F;                  /* jmp 0x009F */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075F3(cpu);                           /* call 0x0498 */
    goto L_fn_07162_00009F;                  /* jmp 0x009F */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F8)); /* push word ds:[0xC0F8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F6)); /* push word ds:[0xC0F6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07695(cpu);                           /* call 0x053A */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_07162_00009F;                  /* jmp 0x009F */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0EC)); /* push word ds:[0xC0EC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F4)); /* push word ds:[0xC0F4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F2)); /* push word ds:[0xC0F2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07856(cpu);                           /* call 0x06FB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_07162_00009F;                  /* jmp 0x009F */
L_fn_07162_00009F:;
    cpu->sp += 2; return;                    /* ret */
    mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(0x0)); /* mov word ds:[0xB85], 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07196(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07196");
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x9233 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9209 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    fn_071FA(cpu); return; /* tail-jmp 0x0071FA */ /* jmp 0x0064 */
}

void fn_071D2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_071D2");
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075F3(cpu);                           /* call 0x0421 */
    fn_071FA(cpu); return; /* tail-jmp 0x0071FA */ /* jmp 0x0028 */
}

void fn_071D7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_071D7");
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F8)); /* push word ds:[0xC0F8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F6)); /* push word ds:[0xC0F6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07695(cpu);                           /* call 0x04BE */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    fn_071FA(cpu); return; /* tail-jmp 0x0071FA */ /* jmp 0x0023 */
}

void fn_071E6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_071E6");
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0EC)); /* push word ds:[0xC0EC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F4)); /* push word ds:[0xC0F4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0F2)); /* push word ds:[0xC0F2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07856(cpu);                           /* call 0x0670 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    fn_071FA(cpu); return; /* tail-jmp 0x0071FA */ /* jmp 0x0014 */
}

void fn_071FA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_071FA");
    cpu->sp += 2; return;                    /* ret */
}

void fn_071FB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_071FB");
    mem_write16(cpu, cpu->ds, 0xB85, (uint16_t)(0x0)); /* mov word ds:[0xB85], 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07202(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07202");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(0x10);              /* mov di, 0x10 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08BA5(cpu);                           /* call 0x19A3 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0012; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_07202_000040;                  /* jmp 0x0040 */
L_fn_07202_00001B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xB0);              /* mov ax, 0xB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x91C7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x12)); /* add di, 0x12 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_07202_000040:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp si, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_07202_00001B;   /* jl 0x001B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0FA), 0x0); /* cmp word ds:[0xC0FA], 0x0 */
    if (cc_e(cpu)) goto L_fn_07202_000062;   /* je 0x0062 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB0);              /* mov ax, 0xB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x919D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_07202_000062:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0726A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0726A");
    mem_write16(cpu, cpu->ds, 0xB7E, (uint16_t)(0x0)); /* mov word ds:[0xB7E], 0x0 */
    mem_write16(cpu, cpu->ds, 0xB80, (uint16_t)(0x4)); /* mov word ds:[0xB80], 0x4 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07277(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07277");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB7E)); /* mov ax, word ds:[0xB7E] */
    goto L_fn_07277_000005;                  /* jmp 0x0005 */
L_fn_07277_000005:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_0727D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0727D");
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xB7E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB7E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xB7E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB7E)); /* mov ax, word ds:[0xB7E] */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_l(cpu)) goto L_fn_0727D_000012;   /* jl 0x0012 */
    mem_write16(cpu, cpu->ds, 0xB7E, (uint16_t)(0x0)); /* mov word ds:[0xB7E], 0x0 */
L_fn_0727D_000012:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07298(cpu);                           /* call 0x001B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB7E)); /* mov ax, word ds:[0xB7E] */
    goto L_fn_0727D_00001A;                  /* jmp 0x001A */
L_fn_0727D_00001A:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_07298(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07298");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB7E)); /* mov ax, word ds:[0xB7E] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xA6);              /* mov ax, 0xA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x9131 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB7E), 0x2); /* cmp word ds:[0xB7E], 0x2 */
    if (cc_ne(cpu)) goto L_fn_07298_00005D;  /* jne 0x005D */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB80)); /* mov ax, word ds:[0xB80] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xAE);              /* mov ax, 0xAE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA6);              /* mov ax, 0xA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x9131 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_07298_00005D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0FA), 0x0); /* cmp word ds:[0xC0FA], 0x0 */
    if (cc_e(cpu)) goto L_fn_07298_00007A;   /* je 0x007A */
    cpu->ax = (uint16_t)(0x1C);              /* mov ax, 0x1C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2C);              /* mov ax, 0x2C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA6);              /* mov ax, 0xA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9107 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_07298_00007A:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_07313(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07313");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->ds, 0xB80, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB80), cpu->ax))); /* add word ds:[0xB80], ax */
    if (cc_ge(cpu)) goto L_fn_07313_000019;  /* jge 0x0019 */
    mem_write16(cpu, cpu->ds, 0xB80, (uint16_t)(0x0)); /* mov word ds:[0xB80], 0x0 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_07313_00002E;                  /* jmp 0x002E */
    goto L_fn_07313_000026;                  /* jmp 0x0026 */
L_fn_07313_000019:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB80), 0x4); /* cmp word ds:[0xB80], 0x4 */
    if (cc_le(cpu)) goto L_fn_07313_000026;  /* jle 0x0026 */
    mem_write16(cpu, cpu->ds, 0xB80, (uint16_t)(0x4)); /* mov word ds:[0xB80], 0x4 */
L_fn_07313_000026:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07298(cpu);                           /* call 0xFF85 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB80)); /* mov ax, word ds:[0xB80] */
    goto L_fn_07313_00002E;                  /* jmp 0x002E */
L_fn_07313_00002E:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07343(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07343");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    mem_write8(cpu, cpu->ds, 0xB82, (uint8_t)(cpu->al)); /* mov byte ds:[0xB82], al */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0734E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0734E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x0); /* cmp word ss:[bp+0x4], 0x0 */
    if (cc_e(cpu)) goto L_fn_0734E_000034;   /* je 0x0034 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xB82), 0x2); /* cmp byte ds:[0xB82], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0734E_00001E;  /* jne 0x001E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x0); /* cmp word ss:[bp+0x4], 0x0 */
    if (cc_ge(cpu)) goto L_fn_0734E_00001E;  /* jge 0x001E */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D4B3(cpu);                           /* call 0x6165 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0734E_00001E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    mem_write8(cpu, cpu->ds, 0xB82, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0xB82), cpu->al))); /* add byte ds:[0xB82], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB82)); /* mov al, byte ds:[0xB82] */
    flags_cmp8(cpu, cpu->al, 0x4);           /* cmp al, 0x4 */
    if (cc_le(cpu)) goto L_fn_0734E_000031;  /* jle 0x0031 */
    mem_write8(cpu, cpu->ds, 0xB82, (uint8_t)(0x4)); /* mov byte ds:[0xB82], 0x4 */
L_fn_0734E_000031:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0738A(cpu);                           /* call 0x003C */
L_fn_0734E_000034:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB82)); /* mov al, byte ds:[0xB82] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    goto L_fn_0734E_00003A;                  /* jmp 0x003A */
L_fn_0734E_00003A:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0738A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0738A");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0020F(cpu);                           /* call 0x8E85 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB82)); /* mov al, byte ds:[0xB82] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->si; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, cl */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0738A_000022;  /* jne 0x0022 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8E44 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_0738A_00002A;                  /* jmp 0x002A */
L_fn_0738A_000022:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8E44 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0738A_00002A:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_le(cpu)) goto L_fn_0738A_000041;  /* jle 0x0041 */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF4);              /* mov ax, 0xF4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x901E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0738A_000041:;
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8E44 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->si, 0x40);         /* cmp si, 0x40 */
    if (cc_ge(cpu)) goto L_fn_0738A_000068;  /* jge 0x0068 */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF4)); /* add ax, 0xF4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x901E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0738A_000068:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0FA), 0x0); /* cmp word ds:[0xC0FA], 0x0 */
    if (cc_e(cpu)) goto L_fn_0738A_000085;   /* je 0x0085 */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF4);              /* mov ax, 0xF4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x9015 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0738A_000085:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8E44 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07417(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07417");
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01EB4(cpu);                           /* call 0xAA9D */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov ax, word es:[bx+0x16] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xAF);              /* mov ax, 0xAF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF4);              /* mov ax, 0xF4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x8FB2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07443(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_07443");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01EA5(cpu);                           /* call 0xAA62 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov ax, word es:[bx+0x20] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0F0)); /* mov cx, word ds:[0xC0F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0EE)); /* mov bx, word ds:[0xC0EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0xBA);              /* mov ax, 0xBA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF4)); /* add ax, 0xF4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0x8F86 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0747B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0747B");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0020F(cpu);                           /* call 0x8D94 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8D53 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xBA);              /* mov ax, 0xBA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0xBA);              /* mov ax, 0xBA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x13F);             /* mov ax, 0x13F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x138);             /* mov ax, 0x138 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x139);             /* mov ax, 0x139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x138);             /* mov ax, 0x138 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x139);             /* mov ax, 0x139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x8F2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8D53 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x13E);             /* mov ax, 0x13E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x13E);             /* mov ax, 0x13E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x134);             /* mov ax, 0x134 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x13E);             /* mov ax, 0x13E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC6);              /* mov ax, 0xC6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x8F27 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0xBA);              /* mov ax, 0xBA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x8F2D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xBA);              /* mov ax, 0xBA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0x8F2D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8D53 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_075F3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_075F3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB87);             /* mov ax, 0xB87 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->cx = (uint16_t)(0xF);               /* mov cx, 0xF */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F937(cpu);                           /* call 0000:F937 */
    mem_write16(cpu, cpu->ds, 0xB83, (uint16_t)(0x2)); /* mov word ds:[0xB83], 0x2 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0020F(cpu);                           /* call 0x8C1C */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06CEA(cpu);                           /* call 0xF6F7 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_075F3_00003B;  /* jne 0x003B */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8BDB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_075F3_000043;                  /* jmp 0x0043 */
L_fn_075F3_00003B:;
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8BDB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_075F3_000043:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06CA6(cpu);                           /* call 0xF6B3 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06D3C(cpu);                           /* call 0xF749 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x94);              /* mov ax, 0x94 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0x8DAC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0x8BDB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06CA6(cpu);                           /* call 0xF6B3 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}
