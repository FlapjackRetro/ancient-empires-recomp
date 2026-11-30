#include "recomp_all.h"

void fn_00000(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00000");
    cpu->dx = (uint16_t)(0x1FA3);            /* mov dx, 0x1FA3 */
    mem_write16(cpu, SEG_0000, 0x1BA, (uint16_t)(cpu->dx)); /* mov word cs:[0x1BA], dx */
    cpu->ah = (uint8_t)(0x30);               /* mov ah, 0x30 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov bp, word ds:[0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2C)); /* mov bx, word ds:[0x2C] */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    mem_write16(cpu, cpu->ds, 0x7D, (uint16_t)(cpu->ax)); /* mov word ds:[0x7D], ax */
    mem_write16(cpu, cpu->ds, 0x7B, (uint16_t)(cpu->es)); /* mov word ds:[0x7B], es */
    mem_write16(cpu, cpu->ds, 0x77, (uint16_t)(cpu->bx)); /* mov word ds:[0x77], bx */
    mem_write16(cpu, cpu->ds, 0x91, (uint16_t)(cpu->bp)); /* mov word ds:[0x91], bp */
    mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(0xFFFF)); /* mov word ds:[0x81], 0xFFFF */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00124(cpu);                           /* call 0x0124 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x75); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x75 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0x75] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cx = (uint16_t)(0x7FFF);            /* mov cx, 0x7FFF */
L_fn_00000_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->di), 0x3738); /* cmp word es:[di], 0x3738 */
    if (cc_ne(cpu)) goto L_fn_00000_000059;  /* jne 0x0059 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
    flags_cmp8(cpu, cpu->dl, 0x3D);          /* cmp dl, 0x3D */
    if (cc_ne(cpu)) goto L_fn_00000_000059;  /* jne 0x0059 */
    { uint8_t _r = cpu->dh & 0xDF; flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* and dh, 0xDF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x81), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x81] */
    flags_cmp8(cpu, cpu->dh, 0x59);          /* cmp dh, 0x59 */
    if (cc_ne(cpu)) goto L_fn_00000_000059;  /* jne 0x0059 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x81), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x81] */
L_fn_00000_000059:;
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    if (cpu->cx == 0) goto L_fn_00000_000099; /* jcxz 0x0099 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), cpu->al); /* cmp byte es:[di], al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00000_000039;  /* jne 0x0039 */
    { uint8_t _r = cpu->ch | 0x80; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* or ch, 0x80 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, 0, cpu->cx)); /* neg cx */
    mem_write16(cpu, cpu->ds, 0x75, (uint16_t)(cpu->cx)); /* mov word ds:[0x75], cx */
    cpu->cx = (uint16_t)(0x2);               /* mov cx, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x10)); /* add bx, 0x10 */
    { uint16_t _r = cpu->bx & 0xFFF0; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xFFF0 */
    mem_write16(cpu, cpu->ds, 0x79, (uint16_t)(cpu->bx)); /* mov word ds:[0x79], bx */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->dx)); /* sub bp, dx */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x37B8)); /* mov di, word ds:[0x37B8] */
    flags_cmp16(cpu, cpu->di, 0x200);        /* cmp di, 0x200 */
    if (cc_ae(cpu)) goto L_fn_00000_000090;  /* jae 0x0090 */
    cpu->di = (uint16_t)(0x200);             /* mov di, 0x200 */
    mem_write16(cpu, cpu->ds, 0x37B8, (uint16_t)(cpu->di)); /* mov word ds:[0x37B8], di */
L_fn_00000_000090:;
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, cl */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp16(cpu, cpu->bp, cpu->di);      /* cmp bp, di */
    if (cc_ae(cpu)) goto L_fn_00000_00009C;  /* jae 0x009C */
L_fn_00000_000099:;
    goto L_fn_00000_0001A4;                  /* jmp 0x01A4 */
L_fn_00000_00009C:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ds, 0x89, (uint16_t)(cpu->bx)); /* mov word ds:[0x89], bx */
    mem_write16(cpu, cpu->ds, 0x8D, (uint16_t)(cpu->bx)); /* mov word ds:[0x8D], bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B)); /* mov ax, word ds:[0x7B] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x4A);               /* mov ah, 0x4A */
    push16(cpu, cpu->di);                    /* push di */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, cl */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->ss = (uint16_t)(cpu->dx);           /* mov ss, dx */
    cpu->sp = (uint16_t)(cpu->di);           /* mov sp, di */
    cpu->flags |= FLAG_IF;                   /* sti */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->es = (uint16_t)(mem_read16(cpu, SEG_0000, 0x1BA)); /* mov es, word cs:[0x1BA] */
    cpu->di = (uint16_t)(0x3902);            /* mov di, 0x3902 */
    cpu->cx = (uint16_t)(0xCAC8);            /* mov cx, 0xCAC8 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->di)); /* sub cx, di */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x38FC)); /* call word ds:[0x38FC] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E65C(cpu);                           /* call 0xE65C */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E753(cpu);                           /* call 0xE753 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    int_handler(cpu, 0x1A);                  /* int 0x1A */
    mem_write16(cpu, cpu->ds, 0x83, (uint16_t)(cpu->dx)); /* mov word ds:[0x83], dx */
    mem_write16(cpu, cpu->ds, 0x85, (uint16_t)(cpu->cx)); /* mov word ds:[0x85], cx */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x3900)); /* call word ds:[0x3900] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x73)); /* push word ds:[0x73] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x71)); /* push word ds:[0x71] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6F)); /* push word ds:[0x6F] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6D)); /* push word ds:[0x6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6B)); /* push word ds:[0x6B] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04A93(cpu);                           /* call 0x4A93 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E627(cpu);                           /* call 0xE627 */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x1BA)); /* mov ds, word cs:[0x1BA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00167(cpu);                           /* call 0x0167 */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x38FE)); /* call word ds:[0x38FE] */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x4C);               /* mov ah, 0x4C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2))); /* mov al, byte ss:[bp+0x2] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
    /* nop */                                /* nop */
    cpu->dx = (uint16_t)(0x2F);              /* mov dx, 0x2F */
    goto L_fn_00000_0001AB;                  /* jmp 0x01AB */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3500);            /* mov ax, 0x3500 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5B, (uint16_t)(cpu->bx)); /* mov word ds:[0x5B], bx */
    mem_write16(cpu, cpu->ds, 0x5D, (uint16_t)(cpu->es)); /* mov word ds:[0x5D], es */
    cpu->ax = (uint16_t)(0x3504);            /* mov ax, 0x3504 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5F, (uint16_t)(cpu->bx)); /* mov word ds:[0x5F], bx */
    mem_write16(cpu, cpu->ds, 0x61, (uint16_t)(cpu->es)); /* mov word ds:[0x61], es */
    cpu->ax = (uint16_t)(0x3505);            /* mov ax, 0x3505 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x63, (uint16_t)(cpu->bx)); /* mov word ds:[0x63], bx */
    mem_write16(cpu, cpu->ds, 0x65, (uint16_t)(cpu->es)); /* mov word ds:[0x65], es */
    cpu->ax = (uint16_t)(0x3506);            /* mov ax, 0x3506 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x67, (uint16_t)(cpu->bx)); /* mov word ds:[0x67], bx */
    mem_write16(cpu, cpu->ds, 0x69, (uint16_t)(cpu->es)); /* mov word ds:[0x69], es */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    cpu->dx = (uint16_t)(SEG_0000);          /* mov dx, cs */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->dx = (uint16_t)(0x11A);             /* mov dx, 0x11A */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5B); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5B + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5B] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2504);            /* mov ax, 0x2504 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5F); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5F + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5F] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2505);            /* mov ax, 0x2505 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x63); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x63 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x63] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2506);            /* mov ax, 0x2506 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x67); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x67 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x67] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
    mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(0x0)); /* mov word ds:[0x81], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp += 2; return;                    /* ret */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->sp += 2; return;                    /* ret */
L_fn_00000_0001A4:;
    cpu->cx = (uint16_t)(0x1E);              /* mov cx, 0x1E */
    /* nop */                                /* nop */
    cpu->dx = (uint16_t)(0x3D);              /* mov dx, 0x3D */
L_fn_00000_0001AB:;
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x1BA)); /* mov ds, word cs:[0x1BA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0019C(cpu);                           /* call 0x019C */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00104(cpu);                           /* call 0x0104 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_001BC(cpu); return;                   /* fallthrough 0x0001BC */
}

void fn_00104(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00104");
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x1BA)); /* mov ds, word cs:[0x1BA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00167(cpu);                           /* call 0x0063 */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x38FE)); /* call word ds:[0x38FE] */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x4C);               /* mov ah, 0x4C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2))); /* mov al, byte ss:[bp+0x2] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
    /* nop */                                /* nop */
    cpu->dx = (uint16_t)(0x2F);              /* mov dx, 0x2F */
    recomp_dispatch(cpu, 0x1A, 0xB); return; /* tail-jmp 0x0001AB */ /* jmp 0x00A7 */
}

void fn_00124(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00124");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3500);            /* mov ax, 0x3500 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5B, (uint16_t)(cpu->bx)); /* mov word ds:[0x5B], bx */
    mem_write16(cpu, cpu->ds, 0x5D, (uint16_t)(cpu->es)); /* mov word ds:[0x5D], es */
    cpu->ax = (uint16_t)(0x3504);            /* mov ax, 0x3504 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5F, (uint16_t)(cpu->bx)); /* mov word ds:[0x5F], bx */
    mem_write16(cpu, cpu->ds, 0x61, (uint16_t)(cpu->es)); /* mov word ds:[0x61], es */
    cpu->ax = (uint16_t)(0x3505);            /* mov ax, 0x3505 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x63, (uint16_t)(cpu->bx)); /* mov word ds:[0x63], bx */
    mem_write16(cpu, cpu->ds, 0x65, (uint16_t)(cpu->es)); /* mov word ds:[0x65], es */
    cpu->ax = (uint16_t)(0x3506);            /* mov ax, 0x3506 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x67, (uint16_t)(cpu->bx)); /* mov word ds:[0x67], bx */
    mem_write16(cpu, cpu->ds, 0x69, (uint16_t)(cpu->es)); /* mov word ds:[0x69], es */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    cpu->dx = (uint16_t)(SEG_0000);          /* mov dx, cs */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->dx = (uint16_t)(0x11A);             /* mov dx, 0x11A */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00167(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00167");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5B); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5B + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5B] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2504);            /* mov ax, 0x2504 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5F); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5F + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5F] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2505);            /* mov ax, 0x2505 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x63); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x63 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x63] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2506);            /* mov ax, 0x2506 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x67); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x67 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x67] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
    mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(0x0)); /* mov word ds:[0x81], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00194(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00194");
    mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(0x0)); /* mov word ds:[0x81], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0019B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0019B");
    cpu->sp += 2; return;                    /* ret */
}

void fn_0019C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0019C");
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->sp += 2; return;                    /* ret */
    cpu->cx = (uint16_t)(0x1E);              /* mov cx, 0x1E */
    /* nop */                                /* nop */
    cpu->dx = (uint16_t)(0x3D);              /* mov dx, 0x3D */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x1BA)); /* mov ds, word cs:[0x1BA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0019C(cpu);                           /* call 0x0000 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00104(cpu);                           /* call 0xFF68 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_001BC(cpu); return;                   /* fallthrough 0x0001BC */
}

void fn_001A4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_001A4");
    cpu->cx = (uint16_t)(0x1E);              /* mov cx, 0x1E */
    /* nop */                                /* nop */
    cpu->dx = (uint16_t)(0x3D);              /* mov dx, 0x3D */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x1BA)); /* mov ds, word cs:[0x1BA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0019C(cpu);                           /* call 0xFFF8 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00104(cpu);                           /* call 0xFF60 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_001BC(cpu); return;                   /* fallthrough 0x0001BC */
}

void fn_001BC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_001BC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0x4] */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->cx = (uint16_t)(0x100);             /* mov cx, 0x100 */
    cpu->ax = (uint16_t)(0x1012);            /* mov ax, 0x1012 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_001CE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_001CE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->ds, 0x3902, (uint16_t)(cpu->si)); /* mov word ds:[0x3902], si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x5); /* cmp byte ds:[0xBFCD], 0x5 */
    if (cc_ne(cpu)) goto L_fn_001CE_00001F;  /* jne 0x001F */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3904))); /* mov ax, word ds:[bx+0x3904] */
    mem_write16(cpu, cpu->ds, 0x40C8, (uint16_t)(cpu->ax)); /* mov word ds:[0x40C8], ax */
    goto L_fn_001CE_00003E;                  /* jmp 0x003E */
L_fn_001CE_00001F:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_001CE_000033;  /* jne 0x0033 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBE))); /* mov ax, word ds:[bx+0xBE] */
    mem_write16(cpu, cpu->ds, 0x40C8, (uint16_t)(cpu->ax)); /* mov word ds:[0x40C8], ax */
    goto L_fn_001CE_00003E;                  /* jmp 0x003E */
L_fn_001CE_000033:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xFE))); /* mov ax, word ds:[bx+0xFE] */
    mem_write16(cpu, cpu->ds, 0x40C8, (uint16_t)(cpu->ax)); /* mov word ds:[0x40C8], ax */
L_fn_001CE_00003E:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0020F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0020F");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3902)); /* mov ax, word ds:[0x3902] */
    goto L_fn_0020F_000005;                  /* jmp 0x0005 */
L_fn_0020F_000005:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_00215(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00215");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3904), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x3904], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBE), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xBE], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00232(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00232");
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3904);            /* mov ax, 0x3904 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9C);              /* mov ax, 0x9C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F348(cpu);                           /* call 0xF116 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBE);              /* mov ax, 0xBE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xDE);              /* mov ax, 0xDE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F348(cpu);                           /* call 0xF116 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0025B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0025B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    goto L_fn_0025B_000022;                  /* jmp 0x0022 */
L_fn_0025B_000022:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00281(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00281");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x5); /* cmp byte ds:[0xBFCD], 0x5 */
    if (cc_ne(cpu)) goto L_fn_00281_000014;  /* jne 0x0014 */
    cpu->si = (uint16_t)(0x140);             /* mov si, 0x140 */
    goto L_fn_00281_000023;                  /* jmp 0x0023 */
L_fn_00281_000014:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_00281_000020;  /* jne 0x0020 */
    cpu->si = (uint16_t)(0x50);              /* mov si, 0x50 */
    goto L_fn_00281_000023;                  /* jmp 0x0023 */
L_fn_00281_000020:;
    cpu->si = (uint16_t)(0xA0);              /* mov si, 0xA0 */
L_fn_00281_000023:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x1E8);             /* mov bx, 0x1E8 */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F2A7(cpu);                           /* call 0000:F2A7 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E9B4(cpu);                           /* call 0xE733 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x40CC, (uint16_t)(cpu->dx)); /* mov word ds:[0x40CC], dx */
    mem_write16(cpu, cpu->ds, 0x40CA, (uint16_t)(cpu->ax)); /* mov word ds:[0x40CA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40CC)); /* mov ax, word ds:[0x40CC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x40CC, (uint16_t)(cpu->dx)); /* mov word ds:[0x40CC], dx */
    mem_write16(cpu, cpu->ds, 0x40CA, (uint16_t)(cpu->ax)); /* mov word ds:[0x40CA], ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x40CC)); /* push word ds:[0x40CC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x40CA)); /* push word ds:[0x40CA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0025B(cpu);                           /* call 0xFFDA */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_00281_000098;                  /* jmp 0x0098 */
L_fn_00281_00006E:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3926), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x3926], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x3924], ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0025B(cpu);                           /* call 0xFFDA */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_00281_000098:;
    flags_cmp16(cpu, cpu->di, 0x1E8);        /* cmp di, 0x1E8 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_00281_00006E;   /* jl 0x006E */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039C);                           /* call 0x011B */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00232(cpu);                           /* call 0xFFB1 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x5); /* cmp byte ds:[0xBFCD], 0x5 */
    if (cc_ne(cpu)) goto L_fn_00281_0000B7;  /* jne 0x00B7 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x11E);             /* mov ax, 0x11E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001BC(cpu);                           /* call 0xFF3B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_00281_0000C8;                  /* jmp 0x00C8 */
L_fn_00281_0000B7:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x4); /* cmp byte ds:[0xBFCD], 0x4 */
    if (cc_ne(cpu)) goto L_fn_00281_0000C8;  /* jne 0x00C8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x41E);             /* mov ax, 0x41E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001BC(cpu);                           /* call 0xFF3B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_00281_0000C8:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0034F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0034F");
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00355(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00355");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x004D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x0050 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A2);                           /* call 0x004D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)))); /* add ax, word ss:[bp+0x8] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0x0050 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00B61(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00B61");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->dx)); /* add si, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { uint8_t _t = cpu->bl; cpu->bl = (uint8_t)(cpu->bh); cpu->bh = (uint8_t)(_t); } /* xchg bl, bh */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, cpu->bl)); /* add ah, bl */
    { uint8_t _r = cpu->bl ^ cpu->bl; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* xor bl, bl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0xB800);            /* mov ax, 0xB800 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->bx = (uint16_t)(0x2000);            /* mov bx, 0x2000 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->dx)); /* sub bx, dx */
    cpu->bp = (uint16_t)(0x80A0);            /* mov bp, 0x80A0 */
L_fn_00B61_000057:;
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    if (cc_s(cpu)) goto L_fn_00B61_00006D;   /* js 0x006D */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_00B61_000057; /* loop 0x0057 */
    goto L_fn_00B61_000071;                  /* jmp 0x0071 */
L_fn_00B61_00006D:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bp)); /* add di, bp */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_00B61_000057; /* loop 0x0057 */
L_fn_00B61_000071:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_00BD7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00BD7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[bx+0x3924] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x48E))); /* mov ax, word cs:[bx+0x48E] */
    mem_write16(cpu, SEG_0000, 0x12D9, (uint16_t)(cpu->ax)); /* mov word cs:[0x12D9], ax */
    cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->bx)); /* sub dx, bx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->cx = (uint16_t)(0xA000);            /* mov cx, 0xA000 */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bp = (uint16_t)(0x140);             /* mov bp, 0x140 */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->bx)); /* sub bp, bx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12DB)); /* add ax, 0x12DB */
    recomp_dispatch(cpu, SEG_0000, cpu->ax); return; /* jmp ax */
L_fn_00BD7_000064:;
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)(_r); } } /* rol bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bh);            /* mov ah, bh */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->dx)); /* add si, dx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bp)); /* add di, bp */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
    cpu->cx--; if (cpu->cx != 0) goto L_fn_00BD7_000701; /* loop 0x0701 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
L_fn_00BD7_000701:;
    RECOMP_TICK(cpu);
    goto L_fn_00BD7_000064;                  /* jmp 0x0064 */
}

void fn_012DB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_012DB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov ax, word ds:[0x40C8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_012DB_00002B;  /* jae 0x002B */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    { uint8_t _r = cpu->dl & 0xF; flags_logic8(cpu, _r); cpu->dl = (uint8_t)(_r); } /* and dl, 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di)) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(_r)); } /* and byte es:[bx+di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(_r)); } /* or byte es:[bx+di], dl */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_012DB_00002B:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->bx)); /* sub bx, bx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_012DB_000036;  /* jae 0x0036 */
    cpu->bx = (uint16_t)(0x1);               /* mov bx, 0x1 */
L_fn_012DB_000036:;
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (cc_e(cpu)) goto L_fn_012DB_000046;   /* je 0x0046 */
    { uint8_t _r = cpu->al & 0xF0; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], al */
L_fn_012DB_000046:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01324(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01324");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov ax, word ds:[0x40C8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_b(cpu)) goto L_fn_01324_000023;   /* jb 0x0023 */
    { uint8_t _r = cpu->al & 0xF0; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF0 */
    cpu->dl = (uint8_t)(0xF);                /* mov dl, 0xF */
    goto L_fn_01324_000027;                  /* jmp 0x0027 */
L_fn_01324_000023:;
    { uint8_t _r = cpu->al & 0xF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF */
    cpu->dl = (uint8_t)(0xF0);               /* mov dl, 0xF0 */
L_fn_01324_000027:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->bx = (uint16_t)(0xA0);              /* mov bx, 0xA0 */
L_fn_01324_00002C:;
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], dl */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01324_00002C; /* loop 0x002C */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0135D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0135D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov ax, word ds:[0x40C8] */
    cpu->si = (uint16_t)(0xA0);              /* mov si, 0xA0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_0135D_00003A;  /* jae 0x003A */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->dh = (uint8_t)(0xF0);               /* mov dh, 0xF0 */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    { uint8_t _r = cpu->dl & 0xF; flags_logic8(cpu, _r); cpu->dl = (uint8_t)(_r); } /* and dl, 0xF */
L_fn_0135D_00002B:;
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], dh */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], dl */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0135D_00002B; /* loop 0x002B */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+0x8] */
L_fn_0135D_00003A:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->ah = (uint8_t)(flags_sub8(cpu, cpu->ah, cpu->ah)); /* sub ah, ah */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_0135D_000047;  /* jae 0x0047 */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
L_fn_0135D_000047:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
L_fn_0135D_00004C:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0135D_00004C;  /* jne 0x004C */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_e(cpu)) goto L_fn_0135D_000073;   /* je 0x0073 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->si)); /* sub di, si */
    cpu->dh = (uint8_t)(0xF);                /* mov dh, 0xF */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    { uint8_t _r = cpu->dl & 0xF0; flags_logic8(cpu, _r); cpu->dl = (uint8_t)(_r); } /* and dl, 0xF0 */
    cpu->si = (uint16_t)(0xA0);              /* mov si, 0xA0 */
L_fn_0135D_000069:;
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], dh */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], dl */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->si)); /* sub di, si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0135D_000069; /* loop 0x0069 */
L_fn_0135D_000073:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_013D4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_013D4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(0xA0);              /* mov si, 0xA0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_013D4_000031;  /* jae 0x0031 */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->al = (uint8_t)(0xF);                /* mov al, 0xF */
L_fn_013D4_000025:;
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) ^ cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* xor byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_013D4_000025; /* loop 0x0025 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+0x8] */
L_fn_013D4_000031:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ah = (uint8_t)(flags_sub8(cpu, cpu->ah, cpu->ah)); /* sub ah, ah */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_013D4_00003F;  /* jae 0x003F */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
L_fn_013D4_00003F:;
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    if (cpu->cx == 0) goto L_fn_013D4_000054; /* jcxz 0x0054 */
    cpu->al = (uint8_t)(0xFF);               /* mov al, 0xFF */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->cx)); /* sub si, cx */
L_fn_013D4_000047:;
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) ^ cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* xor byte es:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_013D4_000047; /* loop 0x0047 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_013D4_000047;  /* jne 0x0047 */
L_fn_013D4_000054:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_e(cpu)) goto L_fn_013D4_00006B;   /* je 0x006B */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(0xF0);               /* mov al, 0xF0 */
    cpu->si = (uint16_t)(0xA0);              /* mov si, 0xA0 */
L_fn_013D4_000064:;
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) ^ cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* xor byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_013D4_000064; /* loop 0x0064 */
L_fn_013D4_00006B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01443(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01443");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    { uint16_t _v = cpu->si; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, 0x1 */
    { uint16_t _v = cpu->si; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->si + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[si+0x3924] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->bx)); /* mov word es:[di], bx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
L_fn_01443_000039:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01443_000039;  /* jne 0x0039 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0148A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0148A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->di + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[di+0x3924] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x8] */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
L_fn_0148A_000027:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0148A_000027;  /* jne 0x0027 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_014BF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_014BF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
L_fn_014BF_000038:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_014BF_000038;  /* jne 0x0038 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBC), 0x1); /* cmp word ds:[0xBC], 0x1 */
    if (cc_ne(cpu)) goto L_fn_014BF_000075;  /* jne 0x0075 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    flags_cmp16(cpu, cpu->bx, 0xC8);         /* cmp bx, 0xC8 */
    if (cc_ae(cpu)) goto L_fn_014BF_000075;  /* jae 0x0075 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0x40C4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(cpu->di)); /* mov word ds:[0x40C4], di */
L_fn_014BF_000075:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01538(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01538");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
L_fn_01538_000045:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->bx)); /* sub di, bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01538_000045;  /* jne 0x0045 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01591(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01591");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_01591_000036:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_01591_000038:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01591_000038; /* loop 0x0038 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xA0)); /* add si, 0xA0 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01591_000036;  /* jne 0x0036 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_015EC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_015EC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_015EC_000045:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_015EC_000047:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v << _c) | (_v >> (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ _r) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* rol al, 0x1 */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_015EC_000047; /* loop 0x0047 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xA0)); /* add si, 0xA0 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xA0)); /* sub di, 0xA0 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_015EC_000045;  /* jne 0x0045 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01656(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01656");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_01656_000038:;
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_01656_00003B:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xF00F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF00F */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], ah */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01656_00003B; /* loop 0x003B */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xA0)); /* add si, 0xA0 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_01656_00006B:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xF00F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF00F */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], ah */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01656_00006B; /* loop 0x006B */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xA0)); /* add si, 0xA0 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01656_000038;  /* jne 0x0038 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_016F7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_016F7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[bx+0x3924] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
L_fn_016F7_000044:;
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_016F7_000047:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xF00F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF00F */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], ah */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xA0)); /* sub di, 0xA0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], al */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xA0)); /* sub di, 0xA0 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_016F7_000047; /* loop 0x0047 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xA0)); /* add si, 0xA0 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_016F7_000077:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _r = cpu->ax & 0xF00F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF00F */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shr ah, 0x1 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], ah */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xA0)); /* sub di, 0xA0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* and byte es:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, cpu->di) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(_r)); } /* or byte es:[di], al */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xA0)); /* sub di, 0xA0 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_016F7_000077; /* loop 0x0077 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xA0)); /* add si, 0xA0 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_016F7_000044;  /* jne 0x0044 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_017A4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_017A4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E0)); /* mov ax, word ds:[0xC0E0] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E4)); /* mov di, word ds:[0xC0E4] */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di))); /* mov cl, byte es:[bx+di] */
    cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->ch)); /* sub ch, ch */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E6)); /* mov di, word ds:[0xC0E6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di))); /* mov al, byte es:[bx+di] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E2)); /* mov di, word ds:[0xC0E2] */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di))); /* mov ah, byte es:[bx+di] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0DE)); /* mov si, word ds:[0xC0DE] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0E8)); /* mov dx, word ds:[0xC0E8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov ax, word ds:[0x40C8] */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ds:[bx+0x3924] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_ae(cpu)) goto L_fn_017A4_000054;  /* jae 0x0054 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
L_fn_017A4_000054:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xA0)); /* mov word ss:[bp+-0x4], 0xA0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->cx))); /* sub word ss:[bp+-0x4], cx */
    cpu->cl = (uint8_t)(cpu->dl);            /* mov cl, dl */
    cpu->dh = (uint8_t)(cpu->al);            /* mov dh, al */
    cpu->dl = (uint8_t)(cpu->dh);            /* mov dl, dh */
    { uint16_t _r = cpu->dx & 0xF00F; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xF00F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x188, 0xE); return; } /* tail-jcc 0x00188E */ /* jne 0x00EA */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ah = (uint8_t)(flags_sub8(cpu, cpu->ah, cpu->ah)); /* sub ah, ah */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->bx, 0x10);         /* cmp bx, 0x10 */
    if (cc_ge(cpu)) { fn_01830(cpu); return; } /* tail-jcc 0x001830 */ /* jge 0x008C */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    { uint8_t _r = cpu->ah & 0x2; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* and ah, 0x2 */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x190C))); return; /* jmp word cs:[bx+0x190C] */
}

void fn_01830(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01830");
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01830_00000A;  /* jae 0x000A */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01830_00000A:;
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_01843(cpu); return; } /* tail-jcc 0x001843 */ /* jae 0x0013 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
    fn_01843(cpu); return;                   /* fallthrough 0x001843 */
}

void fn_01843(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01843");
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01843_00000A;  /* jae 0x000A */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01843_00000A:;
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_01856(cpu); return; } /* tail-jcc 0x001856 */ /* jae 0x0013 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
    fn_01856(cpu); return;                   /* fallthrough 0x001856 */
}

void fn_01856(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01856");
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01856_00000A;  /* jae 0x000A */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01856_00000A:;
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_01869(cpu); return; } /* tail-jcc 0x001869 */ /* jae 0x0013 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
    fn_01869(cpu); return;                   /* fallthrough 0x001869 */
}

void fn_01869(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01869");
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01869_00000A;  /* jae 0x000A */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01869_00000A:;
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x188, 0x6); return; } /* tail-jcc 0x001886 */ /* jne 0x001D */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_01881(cpu); return; } /* tail-jcc 0x001881 */ /* jae 0x0018 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
    fn_01881(cpu); return;                   /* fallthrough 0x001881 */
}

void fn_01881(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01881");
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x10)); /* sub bx, 0x10 */
    if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1181, 0xD); return; } /* tail-jcc 0x01181D */ /* jg 0xFF9C */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add di, word ss:[bp+-0x4] */
    cpu->cx--; if (cpu->cx != 0) { recomp_dispatch(cpu, 0x1181, 0xA); return; } /* loop tail 0x01181A */ /* loop 0xFF99 */
    recomp_dispatch(cpu, 0x190, 0x0); return; /* tail-jmp 0x001900 */ /* jmp 0x007F */
}

void fn_018A4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_018A4");
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_018A4_000009;  /* jae 0x0009 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_018A4_000009:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_018B7(cpu); return; } /* tail-jcc 0x0018B7 */ /* jae 0x0013 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
    fn_018B7(cpu); return;                   /* fallthrough 0x0018B7 */
}

void fn_018B7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_018B7");
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_018B7_000009;  /* jae 0x0009 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_018B7_000009:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_018CA(cpu); return; } /* tail-jcc 0x0018CA */ /* jae 0x0013 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
    fn_018CA(cpu); return;                   /* fallthrough 0x0018CA */
}

void fn_018CA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_018CA");
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_018CA_000009;  /* jae 0x0009 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_018CA_000009:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_018DD(cpu); return; } /* tail-jcc 0x0018DD */ /* jae 0x0013 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
    fn_018DD(cpu); return;                   /* fallthrough 0x0018DD */
}

void fn_018DD(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_018DD");
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_018DD_000009;  /* jae 0x0009 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_018DD_000009:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x18F, 0xA); return; } /* tail-jcc 0x0018FA */ /* jne 0x001D */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) { fn_018F5(cpu); return; } /* tail-jcc 0x0018F5 */ /* jae 0x0018 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
    fn_018F5(cpu); return;                   /* fallthrough 0x0018F5 */
}

void fn_018F5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_018F5");
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x10)); /* sub bx, 0x10 */
    if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1189, 0x1); return; } /* tail-jcc 0x011891 */ /* jg 0xFF9C */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add di, word ss:[bp+-0x4] */
    cpu->cx--; if (cpu->cx != 0) { recomp_dispatch(cpu, 0x1188, 0xE); return; } /* loop tail 0x01188E */ /* loop 0xFF99 */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01930(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01930");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x8] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x20)); /* add si, 0x20 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bh = (uint8_t)(flags_sub8(cpu, cpu->bh, cpu->bh)); /* sub bh, bh */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->dh = (uint8_t)(cpu->bh);            /* mov dh, bh */
    cpu->dl = (uint8_t)(cpu->ah);            /* mov dl, ah */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
L_fn_01930_00002E:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01930_00002E;  /* jne 0x002E */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBC), 0x1); /* cmp word ds:[0xBC], 0x1 */
    if (cc_ne(cpu)) goto L_fn_01930_000064;  /* jne 0x0064 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->cx, 0xC8);         /* cmp cx, 0xC8 */
    if (cc_ae(cpu)) goto L_fn_01930_000064;  /* jae 0x0064 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0x40C4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ah = (uint8_t)(cpu->cl);            /* mov ah, cl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    cpu->ah = (uint8_t)(cpu->dl);            /* mov ah, dl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(cpu->di)); /* mov word ds:[0x40C4], di */
L_fn_01930_000064:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01A98(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01A98");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->bp);                    /* push bp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x8] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x20)); /* add si, 0x20 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x2)); /* add si, 0x2 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
    cpu->dl = (uint8_t)(cpu->ah);            /* mov dl, ah */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x96)); /* mov ax, word ds:[0x96] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    if (cc_s(cpu)) goto L_fn_01A98_00006B;   /* js 0x006B */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
    if (cc_be(cpu)) goto L_fn_01A98_00002C;  /* jbe 0x002C */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
L_fn_01A98_00002C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x94)); /* mov ax, word ds:[0x94] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    if (cc_le(cpu)) goto L_fn_01A98_00003D;  /* jle 0x003D */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    if (cc_be(cpu)) goto L_fn_01A98_00006B;  /* jbe 0x006B */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _r = (uint16_t)cpu->al * cpu->cl; cpu->ax = _r; cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (_r > 0xFF ? FLAG_CF|FLAG_OF : 0); } /* mul cl */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_01A98_00003D:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0); /* cmp word ss:[bp+0xC], 0x0 */
    if (cc_e(cpu)) goto L_fn_01A98_000049;   /* je 0x0049 */
    goto L_fn_01A98_0000CB;                  /* jmp 0x00CB */
L_fn_01A98_000049:;
    { int16_t _v = (int16_t)cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->bx = (uint16_t)((uint16_t)_r); } } /* sar bx, 0x1 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _r = cpu->bp ^ cpu->bp; flags_logic16(cpu, _r); cpu->bp = (uint16_t)(_r); } /* xor bp, bp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9A)); /* mov ax, word ds:[0x9A] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
    if (cc_s(cpu)) goto L_fn_01A98_00006B;   /* js 0x006B */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->cx, cpu->ax);      /* cmp cx, ax */
    if (cc_be(cpu)) goto L_fn_01A98_000060;  /* jbe 0x0060 */
    cpu->bp = (uint16_t)(cpu->cx);           /* mov bp, cx */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->ax)); /* sub bp, ax */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
L_fn_01A98_000060:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x98)); /* mov ax, word ds:[0x98] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
    if (cc_le(cpu)) goto L_fn_01A98_000078;  /* jle 0x0078 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    if (cc_a(cpu)) goto L_fn_01A98_000072;   /* ja 0x0072 */
L_fn_01A98_00006B:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
L_fn_01A98_000072:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, cpu->ax)); /* add bp, ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_01A98_000078:;
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBC), 0x1); /* cmp word ds:[0xBC], 0x1 */
    if (cc_ne(cpu)) goto L_fn_01A98_00009B;  /* jne 0x009B */
    flags_cmp16(cpu, cpu->di, 0xC8);         /* cmp di, 0xC8 */
    if (cc_ae(cpu)) goto L_fn_01A98_00009B;  /* jae 0x009B */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0x40C4] */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->cl);            /* mov al, cl */
    cpu->ah = (uint8_t)(cpu->dl);            /* mov ah, dl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(cpu->di)); /* mov word ds:[0x40C4], di */
L_fn_01A98_00009B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->di + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[di+0x3924] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bx = (uint16_t)(0x1998);            /* mov bx, 0x1998 */
L_fn_01A98_0000AA:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->cx);                    /* push cx */
L_fn_01A98_0000AC:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = mem_read8(cpu, SEG_0000, (uint16_t)(cpu->bx + cpu->al)); /* xlat */
    { uint8_t _r = cpu->al & mem_read8(cpu, cpu->es, cpu->di); flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, byte es:[di] */
    { uint8_t _r = cpu->al | cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, ah */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01A98_0000AC; /* loop 0x00AC */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bp)); /* add si, bp */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01A98_0000AA;  /* jne 0x00AA */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
L_fn_01A98_0000CB:;
    cpu->flags |= FLAG_DF;                   /* std */
    { uint16_t _r = cpu->bp ^ cpu->bp; flags_logic16(cpu, _r); cpu->bp = (uint16_t)(_r); } /* xor bp, bp */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x98))); /* sub ax, word ds:[0x98] */
    if (cc_s(cpu)) goto L_fn_01A98_0000F4;   /* js 0x00F4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->cx, cpu->ax);      /* cmp cx, ax */
    if (cc_be(cpu)) goto L_fn_01A98_0000E8;  /* jbe 0x00E8 */
    cpu->bp = (uint16_t)(cpu->cx);           /* mov bp, cx */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->ax)); /* sub bp, ax */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
L_fn_01A98_0000E8:;
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x9A))); /* sub ax, word ds:[0x9A] */
    if (cc_be(cpu)) goto L_fn_01A98_000101;  /* jbe 0x0101 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    if (cc_a(cpu)) goto L_fn_01A98_0000FB;   /* ja 0x00FB */
L_fn_01A98_0000F4:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
L_fn_01A98_0000FB:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, cpu->ax)); /* add bp, ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_01A98_000101:;
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBC), 0x1); /* cmp word ds:[0xBC], 0x1 */
    if (cc_ne(cpu)) goto L_fn_01A98_00012A;  /* jne 0x012A */
    flags_cmp16(cpu, cpu->di, 0xC8);         /* cmp di, 0xC8 */
    if (cc_ae(cpu)) goto L_fn_01A98_00012A;  /* jae 0x012A */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, cpu->cl)); /* sub al, cl */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0x40C4] */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->al = (uint8_t)(cpu->cl);            /* mov al, cl */
    cpu->ah = (uint8_t)(cpu->dl);            /* mov ah, dl */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->flags |= FLAG_DF;                   /* std */
    mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(cpu->di)); /* mov word ds:[0x40C4], di */
L_fn_01A98_00012A:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->di + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[di+0x3924] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bx = (uint16_t)(0x1998);            /* mov bx, 0x1998 */
L_fn_01A98_000139:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->cx);                    /* push cx */
L_fn_01A98_00013B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov al, byte ds:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = mem_read8(cpu, SEG_0000, (uint16_t)(cpu->bx + cpu->al)); /* xlat */
    { uint8_t _r = cpu->al & mem_read8(cpu, cpu->es, cpu->di); flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, byte es:[di] */
    { uint8_t _r = cpu->al | cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, ah */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01A98_00013B; /* loop 0x013B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA0)); /* add di, 0xA0 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bp)); /* add si, bp */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01A98_000139;  /* jne 0x0139 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01BFC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01BFC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov dx, word ds:[0x40C8] */
    cpu->dh = (uint8_t)(cpu->dl);            /* mov dh, dl */
    { uint16_t _r = cpu->dx & 0xF00F; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xF00F */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov bl, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xA0)); /* mov word ss:[bp+-0x2], 0xA0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->bx))); /* sub word ss:[bp+-0x2], bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov cl, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_01BFC_000042:;
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ah = (uint8_t)(flags_sub8(cpu, cpu->ah, cpu->ah)); /* sub ah, ah */
L_fn_01BFC_000045:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->bx, 0x10);         /* cmp bx, 0x10 */
    if (cc_ge(cpu)) goto L_fn_01BFC_000058;  /* jge 0x0058 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    { uint8_t _r = cpu->ah & 0x2; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* and ah, 0x2 */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x190C))); return; /* jmp word cs:[bx+0x190C] */
L_fn_01BFC_000058:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_000062;  /* jae 0x0062 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01BFC_000062:;
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_00006B;  /* jae 0x006B */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_01BFC_00006B:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_000075;  /* jae 0x0075 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01BFC_000075:;
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_00007E;  /* jae 0x007E */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_01BFC_00007E:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_000088;  /* jae 0x0088 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01BFC_000088:;
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_000091;  /* jae 0x0091 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_01BFC_000091:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_00009B;  /* jae 0x009B */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dh */
L_fn_01BFC_00009B:;
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_ne(cpu)) goto L_fn_01BFC_0000AE;  /* jne 0x00AE */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    if (cc_ae(cpu)) goto L_fn_01BFC_0000A9;  /* jae 0x00A9 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) & 0xF0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* and byte ds:[di], 0xF0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], dl */
L_fn_01BFC_0000A9:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x10)); /* sub bx, 0x10 */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_01BFC_000045;   /* jg 0x0045 */
L_fn_01BFC_0000AE:;
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add di, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01BFC_000042; /* loop 0x0042 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01CCA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01CCA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_b(cpu)) goto L_fn_01CCA_00002B;   /* jb 0x002B */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint8_t _r = cpu->al & 0xF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov bx, word ds:[0x40C8] */
    { uint8_t _v = cpu->bl; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bl = (uint8_t)(_r); } } /* shl bl, 0x1 */
    { uint8_t _v = cpu->bl; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bl = (uint8_t)(_r); } } /* shl bl, 0x1 */
    { uint8_t _v = cpu->bl; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bl = (uint8_t)(_r); } } /* shl bl, 0x1 */
    { uint8_t _v = cpu->bl; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bl = (uint8_t)(_r); } } /* shl bl, 0x1 */
    goto L_fn_01CCA_000039;                  /* jmp 0x0039 */
L_fn_01CCA_00002B:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint8_t _r = cpu->al & 0xF0; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x40C8)); /* mov bx, word ds:[0x40C8] */
    { uint8_t _r = cpu->bl & 0xF; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0xF */
L_fn_01CCA_000039:;
    { uint8_t _r = cpu->al | cpu->bl; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bl */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01D0B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01D0B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3924)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x3924) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[bx+0x3924] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    if (cc_b(cpu)) goto L_fn_01D0B_000028;   /* jb 0x0028 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint16_t _r = cpu->ax & 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    goto L_fn_01D0B_000030;                  /* jmp 0x0030 */
L_fn_01D0B_000028:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
L_fn_01D0B_000030:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01D47(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01D47");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x720), 0x1); /* cmp word ds:[0x720], 0x1 */
    if (cc_ne(cpu)) goto L_fn_01D47_00000E;  /* jne 0x000E */
    recomp_dispatch(cpu, 0x1EA, 0x2); return; /* tail-jmp 0x001EA2 */ /* jmp 0x015B */
    goto L_fn_01D47_000018;                  /* jmp 0x0018 */
L_fn_01D47_00000E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x720), 0x2); /* cmp word ds:[0x720], 0x2 */
    if (cc_ne(cpu)) goto L_fn_01D47_000018;  /* jne 0x0018 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0B593(cpu);                           /* call 0x984C */
L_fn_01D47_000018:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7352);            /* mov ax, 0x7352 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x4B03 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    goto L_fn_01D47_00005A;                  /* jmp 0x005A */
L_fn_01D47_00002D:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7352); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7352 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7352] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7354)); /* mov cx, word ds:[0x7354] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7352)); /* mov bx, word ds:[0x7352] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F82), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4F82], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4F84], ax */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_01D47_00005A:;
    flags_cmp16(cpu, cpu->si, 0x17);         /* cmp si, 0x17 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_01D47_00002D;   /* jl 0x002D */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7356);            /* mov ax, 0x7356 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x15);              /* mov ax, 0x15 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x4B03 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_01D47_00009F;                  /* jmp 0x009F */
L_fn_01D47_000072:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7356); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7356 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7356] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7358)); /* mov cx, word ds:[0x7358] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7356)); /* mov bx, word ds:[0x7356] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F82), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4F82], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4F84], ax */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_01D47_00009F:;
    flags_cmp16(cpu, cpu->si, 0x14);         /* cmp si, 0x14 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_01D47_000072;   /* jl 0x0072 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x735A);            /* mov ax, 0x735A */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x16);              /* mov ax, 0x16 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x4B03 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_01D47_0000E4;                  /* jmp 0x00E4 */
L_fn_01D47_0000B7:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x735A); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x735A + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x735A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x735C)); /* mov cx, word ds:[0x735C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x735A)); /* mov bx, word ds:[0x735A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F82), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4F82], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4F84], ax */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_01D47_0000E4:;
    flags_cmp16(cpu, cpu->si, 0x29);         /* cmp si, 0x29 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_01D47_0000B7;   /* jl 0x00B7 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFC8);            /* mov ax, 0xBFC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x4B03 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x17);              /* mov ax, 0x17 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0656C(cpu);                           /* call 0x4825 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x54);              /* mov ax, 0x54 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, cpu->ds);                    /* push ds */
    recomp_dispatch(cpu, 0x1E5, 0x4); return; /* fallthrough 0x001E54 */
}

void fn_01E56(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01E56");
    /* wait */                               /* wait */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F39C(cpu);                           /* call 0xD546 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0656C(cpu);                           /* call 0x4716 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x54);              /* mov ax, 0x54 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF66);            /* mov ax, 0xBF66 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F39C(cpu);                           /* call 0xD546 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0656C(cpu);                           /* call 0x4716 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0x2A0);             /* mov ax, 0x2A0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x40D4);            /* mov ax, 0x40D4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F39C(cpu);                           /* call 0xD546 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x720, (uint16_t)(0x1)); /* mov word ds:[0x720], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01EA5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01EA5");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ADE)); /* mov ax, word ds:[0x9ADE] */
    { uint16_t _r = cpu->ax & 0x7; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x000A; recomp_div0("idiv16"); } } /* idiv bx */
    goto L_fn_01EA5_00000E;                  /* jmp 0x000E */
L_fn_01EA5_00000E:;
    cpu->sp += 2; return;                    /* ret */
}
