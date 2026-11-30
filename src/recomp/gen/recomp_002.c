#include "recomp_all.h"

void fn_04D68(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04D68");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2))); /* mov dx, word ds:[di+0x2] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4))); /* mov cx, word ds:[di+0x4] */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4), (uint16_t)(cpu->cx)); /* mov word ds:[di+0x4], cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x7), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x7], ah */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x6)))); /* add al, byte ds:[di+0x6] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xB))); /* cmp al, byte ds:[di+0xB] */
    if (cc_l(cpu)) goto L_fn_04D68_000053;   /* jl 0x0053 */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xC))); /* cmp al, byte ds:[di+0xC] */
    if (cc_g(cpu)) goto L_fn_04D68_000058;   /* jg 0x0058 */
L_fn_04D68_00002E:;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x6), (uint8_t)(cpu->al)); /* mov byte ds:[di+0x6], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8)), 0x1); /* cmp byte ds:[di+0x8], 0x1 */
    if (cc_e(cpu)) goto L_fn_04D68_000050;   /* je 0x0050 */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x4F84) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ds:[bx+-0x4F84] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xB664 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_04D68_000050:;
    fn_04B53(cpu); return; /* tail-jmp 0x004B53 */ /* jmp 0xFDEB */
L_fn_04D68_000053:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xC))); /* mov al, byte ds:[di+0xC] */
    RECOMP_TICK(cpu);
    goto L_fn_04D68_00002E;                  /* jmp 0x002E */
L_fn_04D68_000058:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xB))); /* mov al, byte ds:[di+0xB] */
    RECOMP_TICK(cpu);
    goto L_fn_04D68_00002E;                  /* jmp 0x002E */
}

void fn_04DC5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04DC5");
    goto L_fn_04DC5_00002F; /* secondary entry @ +0x2F */
L_fn_04DC5_000000:;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x6), (uint8_t)(cpu->al)); /* mov byte ds:[di+0x6], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8)), 0x1); /* cmp byte ds:[di+0x8], 0x1 */
    if (cc_e(cpu)) goto L_fn_04DC5_000022;   /* je 0x0022 */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x4F84) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ds:[bx+-0x4F84] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xB636 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_04DC5_000022:;
    fn_04B53(cpu); return; /* tail-jmp 0x004B53 */ /* jmp 0xFDBD */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xC))); /* mov al, byte ds:[di+0xC] */
    RECOMP_TICK(cpu);
    goto L_fn_04DC5_000000;                  /* jmp 0x0000 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xB))); /* mov al, byte ds:[di+0xB] */
    RECOMP_TICK(cpu);
    goto L_fn_04DC5_000000;                  /* jmp 0x0000 */
L_fn_04DC5_00002F:;
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    cpu->cl = (uint8_t)(cpu->ah);            /* mov cl, ah */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4), (uint16_t)(cpu->cx)); /* mov word ds:[di+0x4], cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x7), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x7], ah */
    RECOMP_TICK(cpu);
    goto L_fn_04DC5_000000;                  /* jmp 0x0000 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    cpu->cl = (uint8_t)(cpu->ah);            /* mov cl, ah */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4), (uint16_t)(cpu->cx)); /* mov word ds:[di+0x4], cx */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x1], ah */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    { uint8_t _t = cpu->ah; cpu->ah = (uint8_t)(cpu->bl); cpu->bl = (uint8_t)(_t); } /* xchg ah, bl */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x7), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x7], ah */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFBA)); /* cmp bx, word ds:[0xBFBA] */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04DC5_000000;   /* je 0x0000 */
    RECOMP_TICK(cpu);
    goto L_fn_04DC5_000022;                  /* jmp 0x0022 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8), (uint8_t)(0x1)); /* mov byte ds:[di+0x8], 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1B), (uint8_t)(0x0)); /* mov byte ds:[di+0x1B], 0x0 */
    fn_04B53(cpu); return; /* tail-jmp 0x004B53 */ /* jmp 0xFDBD */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8), (uint8_t)(0x0)); /* mov byte ds:[di+0x8], 0x0 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x7); /* test byte ds:[bx+0x4374], 0x7 */
    if (cc_e(cpu)) goto L_fn_04DC5_0000EE;   /* je 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x7); /* test byte ds:[bx+0x4374], 0x7 */
    if (cc_ne(cpu)) goto L_fn_04DC5_0000EE;  /* jne 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x10); /* test byte ds:[bx+0x4374], 0x10 */
    if (cc_ne(cpu)) goto L_fn_04DC5_0000EE;  /* jne 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x10); /* test byte ds:[bx+0x4374], 0x10 */
    if (cc_e(cpu)) goto L_fn_04DC5_0000EE;   /* je 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x736), cpu->ax); /* cmp word ds:[0x736], ax */
    if (cc_le(cpu)) goto L_fn_04DC5_0000EE;  /* jle 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x736), cpu->ax); /* cmp word ds:[0x736], ax */
    if (cc_ae(cpu)) goto L_fn_04DC5_0000EE;  /* jae 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x738), cpu->ax); /* cmp word ds:[0x738], ax */
    if (cc_le(cpu)) goto L_fn_04DC5_0000EE;  /* jle 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x738), cpu->ax); /* cmp word ds:[0x738], ax */
    if (cc_ae(cpu)) goto L_fn_04DC5_0000EE;  /* jae 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
L_fn_04DC5_0000EE:;
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x782))); /* mov bl, byte ds:[bx+0x782] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F90F(cpu);                           /* call 0xAB79 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->bl, cpu->al);       /* cmp bl, al */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_04DC5_0000EE;  /* jbe 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
}

void fn_04DE2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04DE2");
    goto L_fn_04DE2_00004C; /* secondary entry @ +0x4C */
L_fn_04DE2_000000:;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x6), (uint8_t)(cpu->al)); /* mov byte ds:[di+0x6], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8)), 0x1); /* cmp byte ds:[di+0x8], 0x1 */
    if (cc_e(cpu)) goto L_fn_04DE2_000022;   /* je 0x0022 */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x4F84) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ds:[bx+-0x4F84] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xB636 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_04DE2_000022:;
    fn_04B53(cpu); return; /* tail-jmp 0x004B53 */ /* jmp 0xFDBD */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xC))); /* mov al, byte ds:[di+0xC] */
    RECOMP_TICK(cpu);
    goto L_fn_04DE2_000000;                  /* jmp 0x0000 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0xB))); /* mov al, byte ds:[di+0xB] */
    RECOMP_TICK(cpu);
    goto L_fn_04DE2_000000;                  /* jmp 0x0000 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    cpu->cl = (uint8_t)(cpu->ah);            /* mov cl, ah */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4), (uint16_t)(cpu->cx)); /* mov word ds:[di+0x4], cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x7), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x7], ah */
    RECOMP_TICK(cpu);
    goto L_fn_04DE2_000000;                  /* jmp 0x0000 */
L_fn_04DE2_00004C:;
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->dl = (uint8_t)(cpu->al);            /* mov dl, al */
    cpu->cl = (uint8_t)(cpu->ah);            /* mov cl, ah */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4), (uint16_t)(cpu->cx)); /* mov word ds:[di+0x4], cx */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x1], ah */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    { uint8_t _t = cpu->ah; cpu->ah = (uint8_t)(cpu->bl); cpu->bl = (uint8_t)(_t); } /* xchg ah, bl */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v >> _c); int _cf = (_c <= 8) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (8 - 1)) & 1) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shr al, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x7), (uint8_t)(cpu->ah)); /* mov byte ds:[di+0x7], ah */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFBA)); /* cmp bx, word ds:[0xBFBA] */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04DE2_000000;   /* je 0x0000 */
    RECOMP_TICK(cpu);
    goto L_fn_04DE2_000022;                  /* jmp 0x0022 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8), (uint8_t)(0x1)); /* mov byte ds:[di+0x8], 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1B), (uint8_t)(0x0)); /* mov byte ds:[di+0x1B], 0x0 */
    fn_04B53(cpu); return; /* tail-jmp 0x004B53 */ /* jmp 0xFDBD */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8), (uint8_t)(0x0)); /* mov byte ds:[di+0x8], 0x0 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x7); /* test byte ds:[bx+0x4374], 0x7 */
    if (cc_e(cpu)) goto L_fn_04DE2_0000EE;   /* je 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x7); /* test byte ds:[bx+0x4374], 0x7 */
    if (cc_ne(cpu)) goto L_fn_04DE2_0000EE;  /* jne 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x10); /* test byte ds:[bx+0x4374], 0x10 */
    if (cc_ne(cpu)) goto L_fn_04DE2_0000EE;  /* jne 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x10); /* test byte ds:[bx+0x4374], 0x10 */
    if (cc_e(cpu)) goto L_fn_04DE2_0000EE;   /* je 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x736), cpu->ax); /* cmp word ds:[0x736], ax */
    if (cc_le(cpu)) goto L_fn_04DE2_0000EE;  /* jle 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x736), cpu->ax); /* cmp word ds:[0x736], ax */
    if (cc_ae(cpu)) goto L_fn_04DE2_0000EE;  /* jae 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x738), cpu->ax); /* cmp word ds:[0x738], ax */
    if (cc_le(cpu)) goto L_fn_04DE2_0000EE;  /* jle 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x738), cpu->ax); /* cmp word ds:[0x738], ax */
    if (cc_ae(cpu)) goto L_fn_04DE2_0000EE;  /* jae 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
L_fn_04DE2_0000EE:;
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x782))); /* mov bl, byte ds:[bx+0x782] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F90F(cpu);                           /* call 0xAB79 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->bl, cpu->al);       /* cmp bl, al */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_04DE2_0000EE;  /* jbe 0x00EE */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFDB0 */
}

void fn_04E0A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E0A");
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8), (uint8_t)(0x1)); /* mov byte ds:[di+0x8], 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1B), (uint8_t)(0x0)); /* mov byte ds:[di+0x1B], 0x0 */
    fn_04B53(cpu); return; /* tail-jmp 0x004B53 */ /* jmp 0xFD49 */
}

void fn_04E15(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E15");
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8), (uint8_t)(0x0)); /* mov byte ds:[di+0x8], 0x0 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFD31 */
}

void fn_04E1C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E1C");
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x7); /* test byte ds:[bx+0x4374], 0x7 */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* je 0x0068 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFD2A */
}

void fn_04E29(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E29");
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x7); /* test byte ds:[bx+0x4374], 0x7 */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* jne 0x005B */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFD1D */
}

void fn_04E36(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E36");
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x10); /* test byte ds:[bx+0x4374], 0x10 */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* jne 0x004E */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFD10 */
}

void fn_04E43(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E43");
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4374)) & 0x10); /* test byte ds:[bx+0x4374], 0x10 */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* je 0x0041 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFD03 */
}

void fn_04E50(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E50");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x736), cpu->ax); /* cmp word ds:[0x736], ax */
    if (cc_le(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* jle 0x0034 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCF6 */
}

void fn_04E5E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E5E");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x736), cpu->ax); /* cmp word ds:[0x736], ax */
    if (cc_ae(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* jae 0x0026 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCE8 */
}

void fn_04E6C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E6C");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x738), cpu->ax); /* cmp word ds:[0x738], ax */
    if (cc_le(cpu)) { recomp_dispatch(cpu, 0x4E8, 0x4); return; } /* tail-jcc 0x004E84 */ /* jle 0x0018 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCDA */
}

void fn_04E78(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E78");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x738), cpu->ax); /* cmp word ds:[0x738], ax */
    if (cc_ae(cpu)) goto L_fn_04E78_00000C;  /* jae 0x000C */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCCE */
L_fn_04E78_00000C:;
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x782))); /* mov bl, byte ds:[bx+0x782] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCCE */
}

void fn_04E92(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E92");
    goto L_fn_04E92_00000E; /* secondary entry @ +0xE */
L_fn_04E92_000000:;
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x782))); /* mov bl, byte ds:[bx+0x782] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCC2 */
L_fn_04E92_00000E:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F90F(cpu);                           /* call 0xAA8B */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->bl, cpu->al);       /* cmp bl, al */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_04E92_000000;  /* jbe 0x0000 */
    fn_04B46(cpu); return; /* tail-jmp 0x004B46 */ /* jmp 0xFCC2 */
}

void fn_04E9F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E9F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(0xB3AE);            /* mov di, 0xB3AE */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->di)); /* mov cl, byte ds:[di] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_e(cpu)) goto L_fn_04E9F_000048;   /* je 0x0048 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_04E9F_000011:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1))); /* mov al, byte ds:[di+0x1] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBA)); /* cmp ax, word ds:[0xBFBA] */
    if (cc_ne(cpu)) goto L_fn_04E9F_000043;  /* jne 0x0043 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8)), 0x1); /* cmp byte ds:[di+0x8], 0x1 */
    if (cc_e(cpu)) goto L_fn_04E9F_000043;   /* je 0x0043 */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x6))); /* mov al, byte ds:[di+0x6] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x409A))); /* mov al, byte ds:[bx+-0x409A] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6404))); /* mov al, byte ds:[bx+-0x6404] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4))); /* mov ax, word ds:[di+0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2))); /* mov ax, word ds:[di+0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04AA8(cpu);                           /* call 0xFC09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_04E9F_000043:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x20)); /* add di, 0x20 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_04E9F_000011; /* loop 0x0011 */
L_fn_04E9F_000048:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_04EEB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04EEB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xB2E3 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(0xB3AE);            /* mov di, 0xB3AE */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->di)); /* mov cl, byte ds:[di] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_e(cpu)) goto L_fn_04EEB_000074;   /* je 0x0074 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_04EEB_000019:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1))); /* mov al, byte ds:[di+0x1] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBA)); /* cmp ax, word ds:[0xBFBA] */
    if (cc_ne(cpu)) goto L_fn_04EEB_00006F;  /* jne 0x006F */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x8)), 0x1); /* cmp byte ds:[di+0x8], 0x1 */
    if (cc_e(cpu)) goto L_fn_04EEB_00006F;   /* je 0x006F */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x7))); /* mov bl, byte ds:[di+0x7] */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x6))); /* mov bl, byte ds:[di+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4F84)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x4F84) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ds:[bx+-0x4F84] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4)))); /* add ax, word ds:[di+0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2))); /* push word ds:[di+0x2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xB4E1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1A)), 0x0); /* cmp byte ds:[di+0x1A], 0x0 */
    if (cc_e(cpu)) goto L_fn_04EEB_00006E;   /* je 0x006E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2))); /* mov ax, word ds:[di+0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x4))); /* mov bx, word ds:[di+0x4] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x1A))); /* mov dl, byte ds:[di+0x1A] */
    { uint8_t _r = cpu->dh ^ cpu->dh; flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* xor dh, dh */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->dx)); /* sub bx, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A5);                           /* call 0xB4BA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
L_fn_04EEB_00006E:;
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_04EEB_00006F:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x20)); /* add di, 0x20 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_04EEB_000019; /* loop 0x0019 */
L_fn_04EEB_000074:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_04F63(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04F63");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F2C0(cpu);                           /* call 0xA35D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->cx = (uint16_t)(cpu->si);           /* mov cx, si */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->ds = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ds, word ss:[bp+-0x2] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_04F96(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04F96");
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_04F96_000120;                  /* jmp 0x0120 */
L_fn_04F96_000007:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x6D); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x6D + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x6D] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x2D); /* cmp byte es:[bx], 0x2D */
    if (cc_e(cpu)) goto L_fn_04F96_000034;   /* je 0x0034 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x6D); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x6D + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x6D] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x2F); /* cmp byte es:[bx], 0x2F */
    if (cc_e(cpu)) goto L_fn_04F96_000034;   /* je 0x0034 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_000034:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x6D); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x6D + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x6D] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov al, byte es:[bx+0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
    cpu->bx = (uint16_t)(0x4FF4);            /* mov bx, 0x4FF4 */
L_fn_04F96_00004E:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_0000, cpu->bx), cpu->ax); /* cmp word cs:[bx], ax */
    if (cc_e(cpu)) goto L_fn_04F96_00005A;   /* je 0x005A */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_04F96_00004E; /* loop 0x004E */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_00005A:;
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x1C)); /* jmp word cs:[bx+0x1C] */
      switch (_t) {
        case 0x5034: goto L_fn_04F96_00009E;
        case 0x502C: goto L_fn_04F96_000096;
        case 0x5052: goto L_fn_04F96_0000BC;
        case 0x5044: goto L_fn_04F96_0000AE;
        case 0x505A: goto L_fn_04F96_0000C4;
        case 0x503C: goto L_fn_04F96_0000A6;
        case 0x504B: goto L_fn_04F96_0000B5;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->al))); /* add byte ds:[di], al */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->cl))); /* add byte ds:[di], cl */
    push16(cpu, cpu->bx);                    /* push bx */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->dl))); /* add byte ds:[si], dl */
    push16(cpu, cpu->si);                    /* push si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->ah))); /* add byte ss:[bp+di], ah */
    mem_write8(cpu, cpu->gs, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->gs, (uint16_t)(cpu->bx + cpu->di)), cpu->ch))); /* add byte gs:[bx+di], ch */
    mem_write16(cpu, cpu->es, cpu->di, port_in16(cpu, cpu->dx)); cpu->di += df(cpu) ? -2 : 2; /* insw */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->dh))); /* add byte ss:[bp+di], dh */
    if (cc_e(cpu)) goto L_fn_04F96_000078;   /* je 0x0078 */
L_fn_04F96_000078:;
    if (cc_be(cpu)) goto L_fn_04F96_00007A;  /* jbe 0x007A */
L_fn_04F96_00007A:;
    { uint8_t _r = cpu->al ^ 0x50; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, 0x50 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x50)); /* sub al, 0x50 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { int _cf = cf(cpu); cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc sp */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp8(cpu, cpu->al, 0x50);          /* cmp al, 0x50 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint8_t _r = cpu->al ^ 0x50; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, 0x50 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x50)); /* sub al, 0x50 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { int _cf = cf(cpu); cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc sp */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp8(cpu, cpu->al, 0x50);          /* cmp al, 0x50 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_04F96_000096:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x1)); /* mov byte ds:[0xBFCD], 0x1 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_00009E:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x2)); /* mov byte ds:[0xBFCD], 0x2 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
    /* nop */                                /* nop */
L_fn_04F96_0000A6:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x3)); /* mov byte ds:[0xBFCD], 0x3 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
    /* nop */                                /* nop */
L_fn_04F96_0000AE:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x4)); /* mov byte ds:[0xBFCD], 0x4 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_0000B5:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x5)); /* mov byte ds:[0xBFCD], 0x5 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_0000BC:;
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x0)); /* mov word ds:[0x1778], 0x0 */
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_0000C4:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x6D); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x6D + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x6D] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->cx = (uint16_t)(0x6);               /* mov cx, 0x6 */
    cpu->bx = (uint16_t)(0x5083);            /* mov bx, 0x5083 */
L_fn_04F96_0000DE:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_0000, cpu->bx), cpu->ax); /* cmp word cs:[bx], ax */
    if (cc_e(cpu)) goto L_fn_04F96_0000E9;   /* je 0x00E9 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_04F96_0000DE; /* loop 0x00DE */
    goto L_fn_04F96_00011D;                  /* jmp 0x011D */
L_fn_04F96_0000E9:;
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0xC)); /* jmp word cs:[bx+0xC] */
      switch (_t) {
        case 0x50A3: goto L_fn_04F96_00010D;
        case 0x509B: goto L_fn_04F96_000105;
        case 0x50AB: goto L_fn_04F96_000115;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->cl))); /* add byte ds:[bx+di], cl */
    push16(cpu, cpu->sp);                    /* push sp */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->ah))); /* add byte ds:[bx+di], ah */
    { long long _r = (long long)(int16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))) * (int16_t)(0x74); cpu->ax = (uint16_t)((uint16_t)_r); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((_r != (int16_t)_r) ? (FLAG_CF|FLAG_OF) : 0); } /* imul ax, 0x74 */
    mem_write16(cpu, cpu->ds, 0x9B50, (uint16_t)(cpu->ax)); /* mov word ds:[0x9B50], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    push16(cpu, cpu->ax);                    /* push ax */
    mem_write16(cpu, cpu->ds, 0x9B50, (uint16_t)(cpu->ax)); /* mov word ds:[0x9B50], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_04F96_000105:;
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x0)); /* mov word ds:[0x1778], 0x0 */
    goto L_fn_04F96_00011D;                  /* jmp 0x011D */
L_fn_04F96_00010D:;
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x2)); /* mov word ds:[0x1778], 0x2 */
    goto L_fn_04F96_00011D;                  /* jmp 0x011D */
L_fn_04F96_000115:;
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x1)); /* mov word ds:[0x1778], 0x1 */
    goto L_fn_04F96_00011D;                  /* jmp 0x011D */
L_fn_04F96_00011D:;
    goto L_fn_04F96_00011F;                  /* jmp 0x011F */
L_fn_04F96_00011F:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_04F96_000120:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x6B)); /* cmp si, word ds:[0x6B] */
    if (cc_ge(cpu)) goto L_fn_04F96_000129;  /* jge 0x0129 */
    RECOMP_TICK(cpu);
    goto L_fn_04F96_000007;                  /* jmp 0x0007 */
L_fn_04F96_000129:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_050C1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_050C1");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    int_handler(cpu, 0x11);                  /* int 0x11 */
    { uint16_t _r = cpu->ax & 0xC0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xC0 */
    cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    mem_write8(cpu, cpu->ds, 0xBFCC, (uint8_t)(cpu->al)); /* mov byte ds:[0xBFCC], al */
    cpu->sp += 2; return;                    /* ret */
}

void fn_050D2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_050D2");
    push16(cpu, cpu->si);                    /* push si */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x0)); /* mov byte ds:[0xBFCD], 0x0 */
    /* nop */                                /* nop */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x7);           /* cmp al, 0x7 */
    if (cc_ne(cpu)) goto L_fn_050D2_000012;  /* jne 0x0012 */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
L_fn_050D2_000012:;
    cpu->ax = (uint16_t)(0xF000);            /* mov ax, 0xF000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->si = (uint16_t)(0xFFFE);            /* mov si, 0xFFFE */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->si), 0xFF); /* cmp byte es:[si], 0xFF */
    if (cc_ne(cpu)) goto L_fn_050D2_000037;  /* jne 0x0037 */
    cpu->si = (uint16_t)(0xC000);            /* mov si, 0xC000 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->si), 0x21); /* cmp byte es:[si], 0x21 */
    if (cc_ne(cpu)) goto L_fn_050D2_000037;  /* jne 0x0037 */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x3)); /* mov byte ds:[0xBFCD], 0x3 */
    /* nop */                                /* nop */
    mem_write8(cpu, cpu->ds, 0x856, (uint8_t)(0x1)); /* mov byte ds:[0x856], 0x1 */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
L_fn_050D2_000037:;
    cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_ne(cpu)) goto L_fn_050D2_000082;  /* jne 0x0082 */
    flags_cmp8(cpu, cpu->bl, 0xA);           /* cmp bl, 0xA */
    if (cc_l(cpu)) goto L_fn_050D2_00004E;   /* jl 0x004E */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x4)); /* mov byte ds:[0xBFCD], 0x4 */
    /* nop */                                /* nop */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
    /* nop */                                /* nop */
L_fn_050D2_00004E:;
    flags_cmp8(cpu, cpu->bl, 0x4);           /* cmp bl, 0x4 */
    if (cc_e(cpu)) goto L_fn_050D2_000058;   /* je 0x0058 */
    flags_cmp8(cpu, cpu->bl, 0x5);           /* cmp bl, 0x5 */
    if (cc_ne(cpu)) goto L_fn_050D2_000061;  /* jne 0x0061 */
L_fn_050D2_000058:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x1)); /* mov byte ds:[0xBFCD], 0x1 */
    /* nop */                                /* nop */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
    /* nop */                                /* nop */
L_fn_050D2_000061:;
    flags_cmp8(cpu, cpu->bl, 0x7);           /* cmp bl, 0x7 */
    if (cc_e(cpu)) goto L_fn_050D2_00006B;   /* je 0x006B */
    flags_cmp8(cpu, cpu->bl, 0x8);           /* cmp bl, 0x8 */
    if (cc_ne(cpu)) goto L_fn_050D2_000074;  /* jne 0x0074 */
L_fn_050D2_00006B:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x5)); /* mov byte ds:[0xBFCD], 0x5 */
    /* nop */                                /* nop */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
    /* nop */                                /* nop */
L_fn_050D2_000074:;
    flags_cmp8(cpu, cpu->bl, 0x2);           /* cmp bl, 0x2 */
    if (cc_ne(cpu)) goto L_fn_050D2_000082;  /* jne 0x0082 */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x2)); /* mov byte ds:[0xBFCD], 0x2 */
    /* nop */                                /* nop */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
    /* nop */                                /* nop */
L_fn_050D2_000082:;
    cpu->bh = (uint8_t)(0xFF);               /* mov bh, 0xFF */
    cpu->cl = (uint8_t)(0xFF);               /* mov cl, 0xFF */
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->bh, 0x1);           /* cmp bh, 0x1 */
    if (cc_a(cpu)) goto L_fn_050D2_00009F;   /* ja 0x009F */
    flags_cmp8(cpu, cpu->cl, 0xF);           /* cmp cl, 0xF */
    if (cc_a(cpu)) goto L_fn_050D2_00009F;   /* ja 0x009F */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x1)); /* mov byte ds:[0xBFCD], 0x1 */
    /* nop */                                /* nop */
    goto L_fn_050D2_0000C0;                  /* jmp 0x00C0 */
    /* nop */                                /* nop */
L_fn_050D2_00009F:;
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    cpu->al = (uint8_t)(0xF);                /* mov al, 0xF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = (uint8_t)(0x66);               /* mov al, 0x66 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->cx = (uint16_t)(0x100);             /* mov cx, 0x100 */
L_fn_050D2_0000AF:;
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_050D2_0000AF; /* loop 0x00AF */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    flags_cmp8(cpu, cpu->ah, 0x66);          /* cmp ah, 0x66 */
    if (cc_ne(cpu)) goto L_fn_050D2_0000C0;  /* jne 0x00C0 */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x2)); /* mov byte ds:[0xBFCD], 0x2 */
    /* nop */                                /* nop */
L_fn_050D2_0000C0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFCD), 0x1); /* cmp word ds:[0xBFCD], 0x1 */
    if (cc_ne(cpu)) goto L_fn_050D2_0000DA;  /* jne 0x00DA */
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    bios_int10(cpu);                         /* int 0x10 */
    { uint8_t _r = cpu->bl | cpu->bl; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* or bl, bl */
    if (cc_ne(cpu)) goto L_fn_050D2_0000EB;  /* jne 0x00EB */
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x2)); /* mov byte ds:[0xBFCD], 0x2 */
    /* nop */                                /* nop */
    goto L_fn_050D2_0000EB;                  /* jmp 0x00EB */
    /* nop */                                /* nop */
L_fn_050D2_0000DA:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFCD), 0x4); /* cmp word ds:[0xBFCD], 0x4 */
    if (cc_ne(cpu)) goto L_fn_050D2_0000E4;  /* jne 0x00E4 */
    goto L_fn_050D2_0000EB;                  /* jmp 0x00EB */
    /* nop */                                /* nop */
L_fn_050D2_0000E4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFCD), 0x5); /* cmp word ds:[0xBFCD], 0x5 */
    if (cc_ne(cpu)) goto L_fn_050D2_0000EB;  /* jne 0x00EB */
L_fn_050D2_0000EB:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_051BF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_051BF");
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x0)); /* mov word ds:[0x1778], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFCD), 0x3); /* cmp word ds:[0xBFCD], 0x3 */
    if (cc_ne(cpu)) goto L_fn_051BF_000015;  /* jne 0x0015 */
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x1)); /* mov word ds:[0x1778], 0x1 */
    goto L_fn_051BF_00004A;                  /* jmp 0x004A */
L_fn_051BF_000015:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E54D(cpu);                           /* call 0x938E */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_051BF_000024;   /* je 0x0024 */
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x2)); /* mov word ds:[0x1778], 0x2 */
    goto L_fn_051BF_00004A;                  /* jmp 0x004A */
L_fn_051BF_000024:;
    cpu->ah = (uint8_t)(0xC0);               /* mov ah, 0xC0 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    { uint8_t _r = cpu->ah | cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* or ah, ah */
    if (cc_ne(cpu)) goto L_fn_051BF_00004A;  /* jne 0x004A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 0xBFC); /* cmp word es:[bx+0x2], 0xBFC */
    if (cc_ne(cpu)) goto L_fn_051BF_00004A;  /* jne 0x004A */
    cpu->cx = (uint16_t)(0xA);               /* mov cx, 0xA */
    cpu->dx = (uint16_t)(0x203);             /* mov dx, 0x203 */
L_fn_051BF_00003A:;
    cpu->al = (uint8_t)(0xA5);               /* mov al, 0xA5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_cmp8(cpu, cpu->al, 0xA5);          /* cmp al, 0xA5 */
    if (cc_ne(cpu)) goto L_fn_051BF_00004A;  /* jne 0x004A */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_051BF_00003A; /* loop 0x003A */
    mem_write16(cpu, cpu->ds, 0x1778, (uint16_t)(0x3)); /* mov word ds:[0x1778], 0x3 */
L_fn_051BF_00004A:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_0520A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0520A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_b(cpu)) goto L_fn_0520A_00002B;   /* jb 0x002B */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x6D); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x6D + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x6D] */
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), 0x3A); /* cmp byte es:[bx+0x1], 0x3A */
    if (cc_ne(cpu)) goto L_fn_0520A_00002B;  /* jne 0x002B */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x6D); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x6D + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x6D] */
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
    goto L_fn_0520A_000033;                  /* jmp 0x0033 */
L_fn_0520A_00002B:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F725(cpu);                           /* call 0xA51B */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x41)); /* add al, 0x41 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
L_fn_0520A_000033:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_0520A_00004C;                  /* jmp 0x004C */
L_fn_0520A_000037:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA22)); /* add bx, 0xA22 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0520A_00004C:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0520A_000037;   /* jl 0x0037 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_050C1(cpu);                           /* call 0xFEB7 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_050D2(cpu);                           /* call 0xFEC8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x0); /* cmp byte ds:[0xBFCD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0520A_00006D;  /* jne 0x006D */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x859);             /* mov ax, 0x859 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04F63(cpu);                           /* call 0xFD59 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    recomp_dispatch(cpu, 0x531, 0xC); return; /* tail-jmp 0x00531C */ /* jmp 0x0112 */
L_fn_0520A_00006D:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_051BF(cpu);                           /* call 0xFFB5 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04F96(cpu);                           /* call 0xFD8C */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F3DA(cpu);                           /* call 0xA1D0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, cpu->dx, 0x3);          /* cmp dx, 0x3 */
    if (cc_g(cpu)) goto L_fn_0520A_000097;   /* jg 0x0097 */
    if (cc_l(cpu)) goto L_fn_0520A_000088;   /* jl 0x0088 */
    flags_cmp16(cpu, cpu->ax, 0xADA0);       /* cmp ax, 0xADA0 */
    if (cc_ae(cpu)) goto L_fn_0520A_000097;  /* jae 0x0097 */
L_fn_0520A_000088:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8A8);             /* mov ax, 0x8A8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04F63(cpu);                           /* call 0xFD59 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    recomp_dispatch(cpu, 0x531, 0xC); return; /* tail-jmp 0x00531C */ /* jmp 0x0112 */
    /* nop */                                /* nop */
L_fn_0520A_000097:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFCD)); /* mov al, byte ds:[0xBFCD] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_be(cpu)) goto L_fn_0520A_0000A4;  /* jbe 0x00A4 */
    recomp_dispatch(cpu, 0x531, 0x7); return; /* tail-jmp 0x005317 */ /* jmp 0x010D */
    /* nop */                                /* nop */
L_fn_0520A_0000A4:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x52B7))); return; /* jmp word cs:[bx+0x52B7] */
    bcd_aad(cpu, 82);                        /* aad 0x52 */
    cpu->ss = (uint16_t)(pop16(cpu));        /* pop ss */
    push16(cpu, cpu->bx);                    /* push bx */
    bcd_aad(cpu, 82);                        /* aad 0x52 */
    recomp_dispatch(cpu, 0x531, 0x1); return; /* tail-jmp 0x005311 */ /* jmp 0x0107 */
}

void fn_052C1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_052C1");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x5); /* cmp word ss:[bp+-0x2], 0x5 */
    if (cc_g(cpu)) goto L_fn_052C1_000014;   /* jg 0x0014 */
    if (cc_l(cpu)) goto L_fn_052C1_00000F;   /* jl 0x000F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x7720); /* cmp word ss:[bp+-0x4], 0x7720 */
    if (cc_ae(cpu)) goto L_fn_052C1_000014;  /* jae 0x0014 */
L_fn_052C1_00000F:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x1)); /* mov byte ds:[0xBFCD], 0x1 */
L_fn_052C1_000014:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x4); /* cmp word ss:[bp+-0x2], 0x4 */
    if (cc_g(cpu)) goto L_fn_052C1_000028;   /* jg 0x0028 */
    if (cc_l(cpu)) goto L_fn_052C1_000023;   /* jl 0x0023 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x4620); /* cmp word ss:[bp+-0x4], 0x4620 */
    if (cc_ae(cpu)) goto L_fn_052C1_000028;  /* jae 0x0028 */
L_fn_052C1_000023:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x2)); /* mov byte ds:[0xBFCD], 0x2 */
L_fn_052C1_000028:;
    goto L_fn_052C1_000056;                  /* jmp 0x0056 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x5); /* cmp word ss:[bp+-0x2], 0x5 */
    if (cc_l(cpu)) goto L_fn_052C1_000040;   /* jl 0x0040 */
    if (cc_ne(cpu)) goto L_fn_052C1_000039;  /* jne 0x0039 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x7720); /* cmp word ss:[bp+-0x4], 0x7720 */
    if (cc_b(cpu)) goto L_fn_052C1_000040;   /* jb 0x0040 */
L_fn_052C1_000039:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x5)); /* mov byte ds:[0xBFCD], 0x5 */
    goto L_fn_052C1_000054;                  /* jmp 0x0054 */
L_fn_052C1_000040:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x4); /* cmp word ss:[bp+-0x2], 0x4 */
    if (cc_g(cpu)) goto L_fn_052C1_000054;   /* jg 0x0054 */
    if (cc_l(cpu)) goto L_fn_052C1_00004F;   /* jl 0x004F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x4620); /* cmp word ss:[bp+-0x4], 0x4620 */
    if (cc_ae(cpu)) goto L_fn_052C1_000054;  /* jae 0x0054 */
L_fn_052C1_00004F:;
    mem_write8(cpu, cpu->ds, 0xBFCD, (uint8_t)(0x2)); /* mov byte ds:[0xBFCD], 0x2 */
L_fn_052C1_000054:;
    goto L_fn_052C1_000056;                  /* jmp 0x0056 */
L_fn_052C1_000056:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_052C1_00005B;                  /* jmp 0x005B */
L_fn_052C1_00005B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05321(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05321");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_05321_000055;                  /* jmp 0x0055 */
L_fn_05321_00001C:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2)); /* lea ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05382(cpu);                           /* call 0x0061 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x26)); /* add sp, 0x26 */
L_fn_05321_000055:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_05321_00001C;   /* jl 0x001C */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05382(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05382");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xB78)); /* cmp dx, word ds:[0xB78] */
    if (cc_b(cpu)) goto L_fn_05382_000023;   /* jb 0x0023 */
    if (cc_a(cpu)) goto L_fn_05382_000020;   /* ja 0x0020 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB76)); /* cmp ax, word ds:[0xB76] */
    if (cc_be(cpu)) goto L_fn_05382_000023;  /* jbe 0x0023 */
L_fn_05382_000020:;
    goto L_fn_05382_0001D3;                  /* jmp 0x01D3 */
L_fn_05382_000023:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov si, word es:[bx] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov di, word es:[bx+0x2] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)))); /* add di, word ss:[bp+0x16] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)))); /* add ax, word ss:[bp+0x18] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
    flags_cmp16(cpu, cpu->ax, 0xFFFE);       /* cmp ax, 0xFFFE */
    if (cc_e(cpu)) goto L_fn_05382_0000F8;   /* je 0x00F8 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_05382_0000CD;   /* je 0x00CD */
    goto L_fn_05382_000103;                  /* jmp 0x0103 */
L_fn_05382_0000CD:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC8)); /* add ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xB032 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xB01D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_05382_0001D3;                  /* jmp 0x01D3 */
L_fn_05382_0000F8:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CB48(cpu);                           /* call 0x77C6 */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CAF1(cpu);                           /* call 0x776F */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_05382_0001D3;                  /* jmp 0x01D3 */
L_fn_05382_000103:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_e(cpu)) goto L_fn_05382_000122;   /* je 0x0122 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    { uint32_t _r = (uint32_t)cpu->ax * mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul word ss:[bp+0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB76))); /* add ax, word ds:[0xB76] */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xB78), 16)); /* adc dx, word ds:[0xB78] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2], dx */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
L_fn_05382_000122:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x1A) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x1A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x1E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x1E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x22)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x22) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x22] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x26)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x26) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x26] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
    if (cc_e(cpu)) goto L_fn_05382_000168;   /* je 0x0168 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC8)); /* add ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xB032 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_05382_000168:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xB04A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
    if (cc_e(cpu)) goto L_fn_05382_0001A0;   /* je 0x01A0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xB01D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_05382_0001A0:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xB01D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x1A) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x1A] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x1E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x1E] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x22)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x22) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x22] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x26)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x26) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x26] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    goto L_fn_05382_0001D3;                  /* jmp 0x01D3 */
L_fn_05382_0001D3:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0555B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0555B");
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0656C(cpu);                           /* call 0x1011 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03C9);                           /* call 0xAE6E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xAE59 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05593(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05593");
    goto L_fn_05593_000027;                  /* jmp 0x0027 */
L_fn_05593_000002:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06B4A(cpu);                           /* call 0x15B7 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_05593_000027;   /* je 0x0027 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06B1A(cpu);                           /* call 0x1587 */
    mem_write16(cpu, cpu->ds, 0x8FC, (uint16_t)(cpu->ax)); /* mov word ds:[0x8FC], ax */
    flags_cmp16(cpu, cpu->ax, 0xD);          /* cmp ax, 0xD */
    if (cc_ne(cpu)) goto L_fn_05593_00001B;  /* jne 0x001B */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    goto L_fn_05593_000033;                  /* jmp 0x0033 */
    goto L_fn_05593_000027;                  /* jmp 0x0027 */
L_fn_05593_00001B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x8FC), 0x1B); /* cmp word ds:[0x8FC], 0x1B */
    if (cc_ne(cpu)) goto L_fn_05593_000027;  /* jne 0x0027 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8FC)); /* mov ax, word ds:[0x8FC] */
    goto L_fn_05593_000033;                  /* jmp 0x0033 */
L_fn_05593_000027:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06C87(cpu);                           /* call 0x16F4 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_05593_000002;   /* je 0x0002 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_05593_000033;                  /* jmp 0x0033 */
L_fn_05593_000033:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_055C7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_055C7");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDE);            /* mov ax, 0xBFDE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x34);              /* mov ax, 0x34 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x1283 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_055C7_000041;                  /* jmp 0x0041 */
L_fn_055C7_000015:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFDE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFDE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFDE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE0)); /* mov cx, word ds:[0xBFE0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDE)); /* mov bx, word ds:[0xBFDE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4010), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4010], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4012), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4012], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_055C7_000041:;
    flags_cmp16(cpu, cpu->si, 0x9);          /* cmp si, 0x9 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_055C7_000015;   /* jl 0x0015 */
    cpu->si = (uint16_t)(0x9);               /* mov si, 0x9 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_055C7_000072;                  /* jmp 0x0072 */
L_fn_055C7_00004D:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x2A2);             /* mov dx, 0x2A2 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x99D4)); /* mov cx, word ds:[0x99D4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x99D2)); /* mov bx, word ds:[0x99D2] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4010), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4010], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4012), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4012], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_055C7_000072:;
    flags_cmp16(cpu, cpu->di, 0x9);          /* cmp di, 0x9 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_055C7_00004D;   /* jl 0x004D */
    cpu->si = (uint16_t)(0x12);              /* mov si, 0x12 */
    cpu->di = (uint16_t)(0xC);               /* mov di, 0xC */
    goto L_fn_055C7_0000A4;                  /* jmp 0x00A4 */
L_fn_055C7_00007F:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x2A2);             /* mov dx, 0x2A2 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x99D4)); /* mov cx, word ds:[0x99D4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x99D2)); /* mov bx, word ds:[0x99D2] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4010), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4010], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4012), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4012], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_055C7_0000A4:;
    flags_cmp16(cpu, cpu->di, 0x10);         /* cmp di, 0x10 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_055C7_00007F;   /* jl 0x007F */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05673(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05673");
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFF0)); /* push word ds:[0xBFF0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFEE)); /* push word ds:[0xBFEE] */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xAD59 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0568C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0568C");
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07676(cpu);                           /* call 0x1FEA */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE8);              /* mov ax, 0xE8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09F40(cpu);                           /* call 0x48B4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05673(cpu);                           /* call 0xFFE7 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075F3(cpu);                           /* call 0x1F67 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xAD13 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_056C6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_056C6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x857), 0x0); /* cmp word ds:[0x857], 0x0 */
    if (cc_e(cpu)) goto L_fn_056C6_000015;   /* je 0x0015 */
    goto L_fn_056C6_00033B;                  /* jmp 0x033B */
L_fn_056C6_000015:;
    mem_write16(cpu, cpu->ds, 0x96, (uint16_t)(0x18F)); /* mov word ds:[0x96], 0x18F */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
    mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(0xA0)); /* mov word ds:[0x9A], 0xA0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xAB08 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0xACE2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D5BA(cpu);                           /* call 0x7EF4 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0555B(cpu);                           /* call 0xFE95 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE2);            /* mov ax, 0xBFE2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x38);              /* mov ax, 0x38 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x1184 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE6);            /* mov ax, 0xBFE6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x37);              /* mov ax, 0x37 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0684A(cpu);                           /* call 0x1184 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_055C7(cpu);                           /* call 0xFF01 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFF4)); /* push word ds:[0xBFF4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFF2)); /* push word ds:[0xBFF2] */
    cpu->ax = (uint16_t)(0x89);              /* mov ax, 0x89 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xEC);              /* mov ax, 0xEC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xAD06 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05673(cpu);                           /* call 0xFFAD */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xACD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x1776, (uint16_t)(0x1)); /* mov word ds:[0x1776], 0x1 */
    cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D5F9(cpu);                           /* call 0x7F33 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFEE);            /* mov ax, 0xBFEE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x34);              /* mov ax, 0x34 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE4)); /* mov dx, word ds:[0xBFE4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE2)); /* mov ax, word ds:[0xBFE2] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05321(cpu);                           /* call 0xFC5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075F3(cpu);                           /* call 0x1F2D */
L_fn_056C6_0000CD:;
    goto L_fn_056C6_00010C;                  /* jmp 0x010C */
L_fn_056C6_0000CF:;
    cpu->ax = (uint16_t)(0x1BC6);            /* mov ax, 0x1BC6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06C57(cpu);                           /* call 0x1591 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05593(cpu);                           /* call 0xFECD */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_056C6_000108;   /* je 0x0108 */
    flags_cmp16(cpu, cpu->ax, 0xD);          /* cmp ax, 0xD */
    if (cc_e(cpu)) goto L_fn_056C6_000108;   /* je 0x0108 */
    flags_cmp16(cpu, cpu->ax, 0x1B);         /* cmp ax, 0x1B */
    if (cc_e(cpu)) goto L_fn_056C6_0000F1;   /* je 0x00F1 */
    goto L_fn_056C6_00010A;                  /* jmp 0x010A */
L_fn_056C6_0000F1:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x139D);            /* mov ax, 0x139D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086C9(cpu);                           /* call 0x3003 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_056C6_000106;  /* jne 0x0106 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_056C6_00036F;                  /* jmp 0x036F */
L_fn_056C6_000106:;
    goto L_fn_056C6_00010C;                  /* jmp 0x010C */
L_fn_056C6_000108:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_056C6_00010A:;
    goto L_fn_056C6_00010C;                  /* jmp 0x010C */
L_fn_056C6_00010C:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_056C6_0000CF;  /* jne 0x00CF */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_056C6_0001D4;                  /* jmp 0x01D4 */
L_fn_056C6_000118:;
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8A);              /* mov ax, 0x8A */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE8);              /* mov ax, 0xE8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09F40(cpu);                           /* call 0x487A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_056C6_000145;  /* jne 0x0145 */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xAB08 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_056C6_00014D;                  /* jmp 0x014D */
L_fn_056C6_000145:;
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xAB08 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_056C6_00014D:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFE6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFE6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFE6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE8)); /* mov cx, word ds:[0xBFE8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE6)); /* mov bx, word ds:[0xBFE6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06D3C(cpu);                           /* call 0x1676 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075F3(cpu);                           /* call 0x1F2D */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xACD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_056C6_0001CC;                  /* jmp 0x01CC */
L_fn_056C6_00018F:;
    cpu->ax = (uint16_t)(0x1BC6);            /* mov ax, 0x1BC6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06C57(cpu);                           /* call 0x1591 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05593(cpu);                           /* call 0xFECD */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_056C6_0001C8;   /* je 0x01C8 */
    flags_cmp16(cpu, cpu->ax, 0xD);          /* cmp ax, 0xD */
    if (cc_e(cpu)) goto L_fn_056C6_0001C8;   /* je 0x01C8 */
    flags_cmp16(cpu, cpu->ax, 0x1B);         /* cmp ax, 0x1B */
    if (cc_e(cpu)) goto L_fn_056C6_0001B1;   /* je 0x01B1 */
    goto L_fn_056C6_0001CA;                  /* jmp 0x01CA */
L_fn_056C6_0001B1:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x139D);            /* mov ax, 0x139D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086C9(cpu);                           /* call 0x3003 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_056C6_0001C6;  /* jne 0x01C6 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_056C6_00036F;                  /* jmp 0x036F */
L_fn_056C6_0001C6:;
    goto L_fn_056C6_0001CC;                  /* jmp 0x01CC */
L_fn_056C6_0001C8:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_056C6_0001CA:;
    goto L_fn_056C6_0001CC;                  /* jmp 0x01CC */
L_fn_056C6_0001CC:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_056C6_00018F;  /* jne 0x018F */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_056C6_0001D4:;
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ge(cpu)) goto L_fn_056C6_0001DC;  /* jge 0x01DC */
    RECOMP_TICK(cpu);
    goto L_fn_056C6_000118;                  /* jmp 0x0118 */
L_fn_056C6_0001DC:;
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ne(cpu)) goto L_fn_056C6_0001ED;  /* jne 0x01ED */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xFFFF); /* cmp word ss:[bp+-0x2], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_056C6_0001ED;  /* jne 0x01ED */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0568C(cpu);                           /* call 0xFFC6 */
    RECOMP_TICK(cpu);
    goto L_fn_056C6_0000CD;                  /* jmp 0x00CD */
L_fn_056C6_0001ED:;
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBC);              /* mov ax, 0xBC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x17E);             /* mov ax, 0x17E */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09F40(cpu);                           /* call 0x487A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(0x0)); /* mov word ds:[0x94], 0x0 */
    mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(0x9F)); /* mov word ds:[0x9A], 0x9F */
    mem_write16(cpu, cpu->ds, 0x1774, (uint16_t)(0x1)); /* mov word ds:[0x1774], 0x1 */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CAF1(cpu);                           /* call 0x742B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFEE);            /* mov ax, 0xBFEE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE4)); /* mov dx, word ds:[0xBFE4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE2)); /* mov ax, word ds:[0xBFE2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x344)); /* add ax, 0x344 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05321(cpu);                           /* call 0xFC5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x1770, (uint16_t)(0x1)); /* mov word ds:[0x1770], 0x1 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CB48(cpu);                           /* call 0x7482 */
    mem_write16(cpu, cpu->ds, 0x1774, (uint16_t)(0x0)); /* mov word ds:[0x1774], 0x0 */
    cpu->ax = (uint16_t)(0xED);              /* mov ax, 0xED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06C26(cpu);                           /* call 0x1560 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFEE);            /* mov ax, 0xBFEE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x16);              /* mov ax, 0x16 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE4)); /* mov dx, word ds:[0xBFE4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE2)); /* mov ax, word ds:[0xBFE2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x498)); /* add ax, 0x498 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05321(cpu);                           /* call 0xFC5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFEE);            /* mov ax, 0xBFEE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE4)); /* mov dx, word ds:[0xBFE4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE2)); /* mov ax, word ds:[0xBFE2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E6)); /* add ax, 0x3E6 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05321(cpu);                           /* call 0xFC5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0xED);              /* mov ax, 0xED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06C26(cpu);                           /* call 0x1560 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x1774, (uint16_t)(0x1)); /* mov word ds:[0x1774], 0x1 */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CAF1(cpu);                           /* call 0x742B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFEE);            /* mov ax, 0xBFEE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE4)); /* mov dx, word ds:[0xBFE4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE2)); /* mov ax, word ds:[0xBFE2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x66C)); /* add ax, 0x66C */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05321(cpu);                           /* call 0xFC5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x1774, (uint16_t)(0x0)); /* mov word ds:[0x1774], 0x0 */
    mem_write16(cpu, cpu->ds, 0x1770, (uint16_t)(0x1)); /* mov word ds:[0x1770], 0x1 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CB48(cpu);                           /* call 0x7482 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFEE);            /* mov ax, 0xBFEE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE4)); /* mov dx, word ds:[0xBFE4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE2)); /* mov ax, word ds:[0xBFE2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5FA)); /* add ax, 0x5FA */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05321(cpu);                           /* call 0xFC5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(0x10)); /* mov word ds:[0x94], 0x10 */
    mem_write16(cpu, cpu->ds, 0x96, (uint16_t)(0x9F)); /* mov word ds:[0x96], 0x9F */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x4)); /* mov word ds:[0x98], 0x4 */
    mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(0x9B)); /* mov word ds:[0x9A], 0x9B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE4)); /* push word ds:[0xBFE4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE2)); /* push word ds:[0xBFE2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F6C3(cpu);                           /* call 0x9FFD */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE8)); /* push word ds:[0xBFE8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE6)); /* push word ds:[0xBFE6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F6C3(cpu);                           /* call 0x9FFD */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE0)); /* push word ds:[0xBFE0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDE)); /* push word ds:[0xBFDE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F6C3(cpu);                           /* call 0x9FFD */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_056C6_00036A;                  /* jmp 0x036A */
L_fn_056C6_00033B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xAB08 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03A8);                           /* call 0xACE2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x039F);                           /* call 0xACD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_056C6_00036A:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_056C6_00036F;                  /* jmp 0x036F */
L_fn_056C6_00036F:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05A3B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05A3B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    mem_write16(cpu, cpu->ds, 0xC04E, (uint16_t)(0x17)); /* mov word ds:[0xC04E], 0x17 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x736)); /* mov di, word ds:[0x736] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x10)); /* add di, 0x10 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x738)); /* mov ax, word ds:[0x738] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, cpu->di, 0x8);          /* cmp di, 0x8 */
    if (cc_l(cpu)) goto L_fn_05A3B_000036;   /* jl 0x0036 */
    flags_cmp16(cpu, cpu->di, 0x137);        /* cmp di, 0x137 */
    if (cc_g(cpu)) goto L_fn_05A3B_000036;   /* jg 0x0036 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x10); /* cmp word ss:[bp+-0x2], 0x10 */
    if (cc_l(cpu)) goto L_fn_05A3B_000036;   /* jl 0x0036 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x9F); /* cmp word ss:[bp+-0x2], 0x9F */
    if (cc_le(cpu)) goto L_fn_05A3B_000038;  /* jle 0x0038 */
L_fn_05A3B_000036:;
    goto L_fn_05A3B_000082;                  /* jmp 0x0082 */
L_fn_05A3B_000038:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_05A3B_000050;                  /* jmp 0x0050 */
L_fn_05A3B_00003C:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FB0), (uint16_t)(cpu->di)); /* mov word ds:[bx+-0x3FB0], di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3F80), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x3F80], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_05A3B_000050:;
    flags_cmp16(cpu, cpu->si, 0x18);         /* cmp si, 0x18 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_05A3B_00003C;   /* jl 0x003C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x73A), 0x0); /* cmp word ds:[0x73A], 0x0 */
    if (cc_e(cpu)) goto L_fn_05A3B_000064;   /* je 0x0064 */
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(0x9)); /* mov word ds:[0xC0B8], 0x9 */
    goto L_fn_05A3B_00006A;                  /* jmp 0x006A */
L_fn_05A3B_000064:;
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(0x3)); /* mov word ds:[0xC0B8], 0x3 */
L_fn_05A3B_00006A:;
    mem_write16(cpu, cpu->ds, 0xC0B0, (uint16_t)(0x0)); /* mov word ds:[0xC0B0], 0x0 */
    mem_write16(cpu, cpu->ds, 0xC0C0, (uint16_t)(0x18)); /* mov word ds:[0xC0C0], 0x18 */
    mem_write16(cpu, cpu->ds, 0x8FE, (uint16_t)(0x1)); /* mov word ds:[0x8FE], 0x1 */
    mem_write16(cpu, cpu->ds, 0xC0B6, (uint16_t)(0x0)); /* mov word ds:[0xC0B6], 0x0 */
L_fn_05A3B_000082:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05AC3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05AC3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x1)); /* mov word ss:[bp+-0xC], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0020F(cpu);                           /* call 0xA74C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
    mem_write16(cpu, cpu->ds, 0xC0BE, (uint16_t)(0x0)); /* mov word ds:[0xC0BE], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC04E)); /* mov bx, word ds:[0xC04E] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FB0))); /* mov si, word ds:[bx+-0x3FB0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC04E)); /* mov bx, word ds:[0xC04E] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3F80))); /* mov di, word ds:[bx+-0x3F80] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0x7; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0x7; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
    cpu->dx = (uint16_t)(0x26);              /* mov dx, 0x26 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x0)); /* mov word ss:[bp+-0x18], 0x0 */
    goto L_fn_05AC3_0002F4;                  /* jmp 0x02F4 */
L_fn_05AC3_000068:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_05AC3_00006F;  /* jne 0x006F */
    goto L_fn_05AC3_0002BD;                  /* jmp 0x02BD */
L_fn_05AC3_00006F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0B8)); /* mov ax, word ds:[0xC0B8] */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x900)); /* add bx, 0x900 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0B0)); /* mov ax, word ds:[0xC0B0] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xC0B0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xC0B0), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xC0B0] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0B8)); /* mov ax, word ds:[0xC0B8] */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x900)); /* add bx, 0x900 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0B0)); /* mov ax, word ds:[0xC0B0] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xC0B0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xC0B0), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xC0B0] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0B0), 0xC); /* cmp word ds:[0xC0B0], 0xC */
    if (cc_l(cpu)) goto L_fn_05AC3_0000BE;   /* jl 0x00BE */
    mem_write16(cpu, cpu->ds, 0xC0B0, (uint16_t)(0x0)); /* mov word ds:[0xC0B0], 0x0 */
L_fn_05AC3_0000BE:;
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)))); /* add si, word ss:[bp+-0x12] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)))); /* add di, word ss:[bp+-0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), cpu->ax))); /* add word ss:[bp+-0x16], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), cpu->ax))); /* add word ss:[bp+-0x14], ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)) & 0x8); /* test word ss:[bp+-0x16], 0x8 */
    if (cc_e(cpu)) goto L_fn_05AC3_0000EF;   /* je 0x00EF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
    if (cc_ge(cpu)) goto L_fn_05AC3_0000E2;  /* jge 0x00E2 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0xE] */
    goto L_fn_05AC3_0000E5;                  /* jmp 0x00E5 */
L_fn_05AC3_0000E2:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
L_fn_05AC3_0000E5:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)) & 0x7; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(_r)); } /* and word ss:[bp+-0x16], 0x7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x1)); /* mov word ss:[bp+-0xC], 0x1 */
L_fn_05AC3_0000EF:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)) & 0x8); /* test word ss:[bp+-0x14], 0x8 */
    if (cc_e(cpu)) goto L_fn_05AC3_000110;   /* je 0x0110 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
    if (cc_ge(cpu)) goto L_fn_05AC3_000102;  /* jge 0x0102 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x26))); /* sub word ss:[bp+-0xE], 0x26 */
    goto L_fn_05AC3_000106;                  /* jmp 0x0106 */
L_fn_05AC3_000102:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x26))); /* add word ss:[bp+-0xE], 0x26 */
L_fn_05AC3_000106:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)) & 0x7; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(_r)); } /* and word ss:[bp+-0x14], 0x7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x1)); /* mov word ss:[bp+-0xC], 0x1 */
L_fn_05AC3_000110:;
    flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
    if (cc_l(cpu)) goto L_fn_05AC3_000126;   /* jl 0x0126 */
    flags_cmp16(cpu, cpu->si, 0x137);        /* cmp si, 0x137 */
    if (cc_g(cpu)) goto L_fn_05AC3_000126;   /* jg 0x0126 */
    flags_cmp16(cpu, cpu->di, 0x10);         /* cmp di, 0x10 */
    if (cc_l(cpu)) goto L_fn_05AC3_000126;   /* jl 0x0126 */
    flags_cmp16(cpu, cpu->di, 0x9F);         /* cmp di, 0x9F */
    if (cc_le(cpu)) goto L_fn_05AC3_00012A;  /* jle 0x012A */
L_fn_05AC3_000126:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_05AC3_000144;                  /* jmp 0x0144 */
L_fn_05AC3_00012A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
    if (cc_e(cpu)) goto L_fn_05AC3_000144;   /* je 0x0144 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFBC); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFBC + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFBC] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, cpu->bx) & 0x7); /* test byte es:[bx], 0x7 */
    if (cc_e(cpu)) goto L_fn_05AC3_00013F;   /* je 0x013F */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_05AC3_00013F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
L_fn_05AC3_000144:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)) & 0x3); /* test word ss:[bp+-0x18], 0x3 */
    if (cc_e(cpu)) goto L_fn_05AC3_00014E;   /* je 0x014E */
    goto L_fn_05AC3_000218;                  /* jmp 0x0218 */
L_fn_05AC3_00014E:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_05AC3_000155;  /* jne 0x0155 */
    goto L_fn_05AC3_000218;                  /* jmp 0x0218 */
L_fn_05AC3_000155:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D89A(cpu);                           /* call 0x7DD7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
    if (cc_l(cpu)) goto L_fn_05AC3_0001A6;   /* jl 0x01A6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x1F); /* cmp word ss:[bp+-0xA], 0x1F */
    if (cc_g(cpu)) goto L_fn_05AC3_0001A6;   /* jg 0x01A6 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02A2D(cpu);                           /* call 0xCF6A */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0xC0BC, (uint16_t)(cpu->dx)); /* mov word ds:[0xC0BC], dx */
    mem_write16(cpu, cpu->ds, 0xC0BA, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0BA], ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), 0x2); /* cmp byte es:[bx+0x1], 0x2 */
    if (cc_ne(cpu)) goto L_fn_05AC3_0001A6;  /* jne 0x01A6 */
    mem_write16(cpu, cpu->ds, 0xC0BE, (uint16_t)(0x1)); /* mov word ds:[0xC0BE], 0x1 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xC0B6, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    goto L_fn_05AC3_000218;                  /* jmp 0x0218 */
L_fn_05AC3_0001A6:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x30); /* cmp word ss:[bp+-0xA], 0x30 */
    if (cc_l(cpu)) goto L_fn_05AC3_000210;   /* jl 0x0210 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x4F); /* cmp word ss:[bp+-0xA], 0x4F */
    if (cc_g(cpu)) goto L_fn_05AC3_000210;   /* jg 0x0210 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
    cpu->bx = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea bx, word ss:[bp+-0x4] */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFD0)); /* add ax, 0xFFD0 */
    cpu->dx = (uint16_t)(0x3);               /* mov dx, 0x3 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40D0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40D0 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40D0] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->cx = (uint16_t)(0x3);               /* mov cx, 0x3 */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F937(cpu);                           /* call 0000:F937 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0xC0B2, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B2], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0xC0B4, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
    mem_write16(cpu, cpu->ds, 0xC0C2, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0C2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0C2)); /* mov ax, word ds:[0xC0C2] */
    cpu->dx = (uint16_t)(0x1E6);             /* mov dx, 0x1E6 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC8); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC8 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x24)); /* add bx, 0x24 */
    mem_write16(cpu, cpu->ds, 0xC0C6, (uint16_t)(cpu->es)); /* mov word ds:[0xC0C6], es */
    mem_write16(cpu, cpu->ds, 0xC0C4, (uint16_t)(cpu->bx)); /* mov word ds:[0xC0C4], bx */
    goto L_fn_05AC3_000218;                  /* jmp 0x0218 */
L_fn_05AC3_000210:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xC0B6, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
L_fn_05AC3_000218:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_05AC3_000221;  /* jne 0x0221 */
    goto L_fn_05AC3_0002BB;                  /* jmp 0x02BB */
L_fn_05AC3_000221:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0B6), 0x0); /* cmp word ds:[0xC0B6], 0x0 */
    if (cc_e(cpu)) goto L_fn_05AC3_00022B;   /* je 0x022B */
    goto L_fn_05AC3_0002BB;                  /* jmp 0x02BB */
L_fn_05AC3_00022B:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F3C(cpu);                           /* call 0x0479 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_05AC3_000254;  /* jne 0x0254 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0C2)); /* mov ax, word ds:[0xC0C2] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC0B8))); /* sub ax, word ds:[0xC0B8] */
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B8], ax */
    mem_write16(cpu, cpu->ds, 0xC0B6, (uint16_t)(0x1)); /* mov word ds:[0xC0B6], 0x1 */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CAF1(cpu);                           /* call 0x702E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_05AC3_000298;                  /* jmp 0x0298 */
L_fn_05AC3_000254:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x2); /* cmp word ss:[bp+-0x8], 0x2 */
    if (cc_ne(cpu)) goto L_fn_05AC3_000277;  /* jne 0x0277 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0C2)); /* mov ax, word ds:[0xC0C2] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC0B8))); /* sub ax, word ds:[0xC0B8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B8], ax */
    mem_write16(cpu, cpu->ds, 0xC0B6, (uint16_t)(0x1)); /* mov word ds:[0xC0B6], 0x1 */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CAF1(cpu);                           /* call 0x702E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_05AC3_000298;                  /* jmp 0x0298 */
L_fn_05AC3_000277:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x3); /* cmp word ss:[bp+-0x8], 0x3 */
    if (cc_ne(cpu)) goto L_fn_05AC3_000298;  /* jne 0x0298 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC0C2)); /* mov ax, word ds:[0xC0C2] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC0B8))); /* sub ax, word ds:[0xC0B8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0B8], ax */
    mem_write16(cpu, cpu->ds, 0xC0B6, (uint16_t)(0x1)); /* mov word ds:[0xC0B6], 0x1 */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CAF1(cpu);                           /* call 0x702E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_05AC3_000298:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0B6), 0x0); /* cmp word ds:[0xC0B6], 0x0 */
    if (cc_e(cpu)) goto L_fn_05AC3_0002BB;   /* je 0x02BB */
    goto L_fn_05AC3_0002A6;                  /* jmp 0x02A6 */
L_fn_05AC3_0002A1:;
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xC0B8), 0xC))); /* add word ds:[0xC0B8], 0xC */
L_fn_05AC3_0002A6:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0B8), 0x0); /* cmp word ds:[0xC0B8], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_05AC3_0002A1;   /* jl 0x02A1 */
    goto L_fn_05AC3_0002B4;                  /* jmp 0x02B4 */
L_fn_05AC3_0002AF:;
    mem_write16(cpu, cpu->ds, 0xC0B8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xC0B8), 0xC))); /* sub word ds:[0xC0B8], 0xC */
L_fn_05AC3_0002B4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0B8), 0xC); /* cmp word ds:[0xC0B8], 0xC */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_05AC3_0002AF;  /* jge 0x02AF */
L_fn_05AC3_0002BB:;
    goto L_fn_05AC3_0002CB;                  /* jmp 0x02CB */
L_fn_05AC3_0002BD:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xC0C0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xC0C0), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xC0C0] */
    if (cc_g(cpu)) goto L_fn_05AC3_0002CB;   /* jg 0x02CB */
    mem_write16(cpu, cpu->ds, 0x8FE, (uint16_t)(0x0)); /* mov word ds:[0x8FE], 0x0 */
L_fn_05AC3_0002CB:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xC04E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xC04E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xC04E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC04E)); /* mov ax, word ds:[0xC04E] */
    flags_cmp16(cpu, cpu->ax, 0x18);         /* cmp ax, 0x18 */
    if (cc_l(cpu)) goto L_fn_05AC3_0002DD;   /* jl 0x02DD */
    mem_write16(cpu, cpu->ds, 0xC04E, (uint16_t)(0x0)); /* mov word ds:[0xC04E], 0x0 */
L_fn_05AC3_0002DD:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC04E)); /* mov bx, word ds:[0xC04E] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FB0), (uint16_t)(cpu->si)); /* mov word ds:[bx+-0x3FB0], si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC04E)); /* mov bx, word ds:[0xC04E] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3F80), (uint16_t)(cpu->di)); /* mov word ds:[bx+-0x3F80], di */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x18] */
L_fn_05AC3_0002F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x8); /* cmp word ss:[bp+-0x18], 0x8 */
    if (cc_ge(cpu)) goto L_fn_05AC3_0002FD;  /* jge 0x02FD */
    RECOMP_TICK(cpu);
    goto L_fn_05AC3_000068;                  /* jmp 0x0068 */
L_fn_05AC3_0002FD:;
    mem_write16(cpu, cpu->ds, 0xC046, (uint16_t)(0x140)); /* mov word ds:[0xC046], 0x140 */
    mem_write16(cpu, cpu->ds, 0xC04A, (uint16_t)(0xC8)); /* mov word ds:[0xC04A], 0xC8 */
    mem_write16(cpu, cpu->ds, 0xC048, (uint16_t)(0x0)); /* mov word ds:[0xC048], 0x0 */
    mem_write16(cpu, cpu->ds, 0xC04C, (uint16_t)(0x0)); /* mov word ds:[0xC04C], 0x0 */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xA70B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x0)); /* mov word ss:[bp+-0x18], 0x0 */
    goto L_fn_05AC3_000372;                  /* jmp 0x0372 */
L_fn_05AC3_000324:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* mov bx, word ss:[bp+-0x18] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FB0))); /* mov si, word ds:[bx+-0x3FB0] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_05AC3_00036F;   /* je 0x036F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* mov bx, word ss:[bp+-0x18] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3F80))); /* mov di, word ds:[bx+-0x3F80] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03D2);                           /* call 0xA90F */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xC046)); /* cmp si, word ds:[0xC046] */
    if (cc_ge(cpu)) goto L_fn_05AC3_00034F;  /* jge 0x034F */
    mem_write16(cpu, cpu->ds, 0xC046, (uint16_t)(cpu->si)); /* mov word ds:[0xC046], si */
L_fn_05AC3_00034F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC048)); /* mov ax, word ds:[0xC048] */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_ge(cpu)) goto L_fn_05AC3_00035A;  /* jge 0x035A */
    mem_write16(cpu, cpu->ds, 0xC048, (uint16_t)(cpu->si)); /* mov word ds:[0xC048], si */
L_fn_05AC3_00035A:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0xC04A)); /* cmp di, word ds:[0xC04A] */
    if (cc_ge(cpu)) goto L_fn_05AC3_000364;  /* jge 0x0364 */
    mem_write16(cpu, cpu->ds, 0xC04A, (uint16_t)(cpu->di)); /* mov word ds:[0xC04A], di */
L_fn_05AC3_000364:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC04C)); /* mov ax, word ds:[0xC04C] */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_ge(cpu)) goto L_fn_05AC3_00036F;  /* jge 0x036F */
    mem_write16(cpu, cpu->ds, 0xC04C, (uint16_t)(cpu->di)); /* mov word ds:[0xC04C], di */
L_fn_05AC3_00036F:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x18] */
L_fn_05AC3_000372:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x18); /* cmp word ss:[bp+-0x18], 0x18 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_05AC3_000324;   /* jl 0x0324 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC048), 0x0); /* cmp word ds:[0xC048], 0x0 */
    if (cc_e(cpu)) goto L_fn_05AC3_0003C8;   /* je 0x03C8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC046)); /* mov ax, word ds:[0xC046] */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC04A)); /* mov al, byte ds:[0xC04A] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC048)); /* mov ax, word ds:[0xC048] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC046))); /* sub ax, word ds:[0xC046] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC04C)); /* mov al, byte ds:[0xC04C] */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0xC04A))); /* sub al, byte ds:[0xC04A] */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
L_fn_05AC3_0003C8:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xA70B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05E98(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05E98");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0020F(cpu);                           /* call 0xA377 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_05E98_000042;                  /* jmp 0x0042 */
L_fn_05E98_000012:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FB0))); /* mov di, word ds:[bx+-0x3FB0] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_05E98_000041;   /* je 0x0041 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3F80))); /* mov ax, word ds:[bx+-0x3F80] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB8)); /* add ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03D5);                           /* call 0xA53D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x40C8, (uint16_t)(cpu->ax)); /* mov word ds:[0x40C8], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03D2);                           /* call 0xA53A */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_05E98_000041:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_05E98_000042:;
    flags_cmp16(cpu, cpu->si, 0x18);         /* cmp si, 0x18 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_05E98_000012;   /* jl 0x0012 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC048), 0x0); /* cmp word ds:[0xC048], 0x0 */
    if (cc_e(cpu)) goto L_fn_05E98_000097;   /* je 0x0097 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC046)); /* mov ax, word ds:[0xC046] */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC04A)); /* mov al, byte ds:[0xC04A] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC048)); /* mov ax, word ds:[0xC048] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xC046))); /* sub ax, word ds:[0xC046] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC04C)); /* mov al, byte ds:[0xC04C] */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0xC04A))); /* sub al, byte ds:[0xC04A] */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x40C4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x40C4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x40C4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x40C4] */
L_fn_05E98_000097:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001CE(cpu);                           /* call 0xA336 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_05F3C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05F3C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x5); /* cmp byte ds:[0xBFCD], 0x5 */
    if (cc_ne(cpu)) goto L_fn_05F3C_00004C;  /* jne 0x004C */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB8)); /* add ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03D5);                           /* call 0xA499 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, 0x83);         /* cmp ax, 0x83 */
    if (cc_e(cpu)) goto L_fn_05F3C_000032;   /* je 0x0032 */
    flags_cmp16(cpu, cpu->ax, 0x86);         /* cmp ax, 0x86 */
    if (cc_e(cpu)) goto L_fn_05F3C_000038;   /* je 0x0038 */
    flags_cmp16(cpu, cpu->ax, 0x8A);         /* cmp ax, 0x8A */
    if (cc_e(cpu)) goto L_fn_05F3C_00003E;   /* je 0x003E */
    goto L_fn_05F3C_000044;                  /* jmp 0x0044 */
L_fn_05F3C_000032:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_000038:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_00003E:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_000044:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_00004C:;
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xC0B2))); /* sub si, word ds:[0xC0B2] */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0xC0B4))); /* sub di, word ds:[0xC0B4] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC0C4); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC0C4 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC0C4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    flags_logic16(cpu, cpu->si & 0x1);       /* test si, 0x1 */
    if (cc_e(cpu)) goto L_fn_05F3C_00007A;   /* je 0x007A */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)) & 0xF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(_r)); } /* and byte ss:[bp+-0x1], 0xF */
    goto L_fn_05F3C_000086;                  /* jmp 0x0086 */
L_fn_05F3C_00007A:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int8_t _v = (int8_t)cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 8) ? 7 : _c; int8_t _r = _v >> _s; int _cf = (_c >= 8) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift8(cpu, (uint8_t)_r); cpu->al = (uint8_t)((uint8_t)_r); } } /* sar al, cl */
    { uint8_t _r = cpu->al & 0xF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
L_fn_05F3C_000086:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_05F3C_0000B7;  /* jne 0x00B7 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_05F3C_0000A2;   /* je 0x00A2 */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_05F3C_0000A7;   /* je 0x00A7 */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_e(cpu)) goto L_fn_05F3C_0000AC;   /* je 0x00AC */
    goto L_fn_05F3C_0000B1;                  /* jmp 0x00B1 */
L_fn_05F3C_0000A2:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000A7:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000AC:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000B1:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000B7:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
    if (cc_e(cpu)) goto L_fn_05F3C_0000D6;   /* je 0x00D6 */
    flags_cmp16(cpu, cpu->ax, 0x9);          /* cmp ax, 0x9 */
    if (cc_e(cpu)) goto L_fn_05F3C_0000D1;   /* je 0x00D1 */
    flags_cmp16(cpu, cpu->ax, 0xB);          /* cmp ax, 0xB */
    if (cc_e(cpu)) goto L_fn_05F3C_0000CC;   /* je 0x00CC */
    goto L_fn_05F3C_0000DB;                  /* jmp 0x00DB */
L_fn_05F3C_0000CC:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000D1:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000D6:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000DB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_05F3C_0000DF;                  /* jmp 0x00DF */
L_fn_05F3C_0000DF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06021(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06021");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0BE), 0x0); /* cmp word ds:[0xC0BE], 0x0 */
    if (cc_e(cpu)) goto L_fn_06021_000014;   /* je 0x0014 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0BC)); /* push word ds:[0xC0BC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0BA)); /* push word ds:[0xC0BA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338A(cpu);                           /* call 0xD369 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_06021_000014:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_06036(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06036");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bp = (uint16_t)(0x2F);              /* mov bp, 0x2F */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC8); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC8 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0xBFC8] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40D0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40D0 + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[0x40D0] */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
L_fn_06036_000017:;
    push16(cpu, cpu->di);                    /* push di */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { uint8_t _r = cpu->al & 0x1F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x1F */
    cpu->dx = (uint16_t)(0x1E6);             /* mov dx, 0x1E6 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->dl = (uint8_t)(cpu->bh);            /* mov dl, bh */
    cpu->bh = (uint8_t)(cpu->dh);            /* mov bh, dh */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0x1FA3);            /* mov ax, 0x1FA3 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->bp);                    /* push bp */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D825(cpu);                           /* call 0x77EF */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB8)); /* add dx, 0xB8 */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xA396 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_06036_000017; /* loop 0x0017 */
    mem_write16(cpu, cpu->ds, 0xA20, (uint16_t)(0xA)); /* mov word ds:[0xA20], 0xA */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_060A9(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_060A9");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x8FE), 0x0); /* cmp word ds:[0x8FE], 0x0 */
    if (cc_e(cpu)) goto L_fn_060A9_000011;   /* je 0x0011 */
    goto L_fn_060A9_0000D3;                  /* jmp 0x00D3 */
L_fn_060A9_000011:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xA20, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA20), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xA20] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA20), 0x0); /* cmp word ds:[0xA20], 0x0 */
    if (cc_e(cpu)) goto L_fn_060A9_00001F;   /* je 0x001F */
    goto L_fn_060A9_0000D3;                  /* jmp 0x00D3 */
L_fn_060A9_00001F:;
    mem_write16(cpu, cpu->ds, 0xA20, (uint16_t)(0xA)); /* mov word ds:[0xA20], 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC8); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC8 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0xBFC8] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40D0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40D0 + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[0x40D0] */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
L_fn_060A9_000032:;
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->dl = (uint8_t)(cpu->ah);            /* mov dl, ah */
    cpu->bh = (uint8_t)(cpu->dh);            /* mov bh, dh */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_ne(cpu)) goto L_fn_060A9_00004A;  /* jne 0x004A */
    goto L_fn_060A9_0000CC;                  /* jmp 0x00CC */
L_fn_060A9_00004A:;
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    if (cc_e(cpu)) goto L_fn_060A9_000058;   /* je 0x0058 */
    { uint8_t _r = cpu->al & 0x1F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x1F */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec al */
    if (cc_ge(cpu)) goto L_fn_060A9_000056;  /* jge 0x0056 */
    cpu->al = (uint8_t)(0x17);               /* mov al, 0x17 */
L_fn_060A9_000056:;
    goto L_fn_060A9_000062;                  /* jmp 0x0062 */
L_fn_060A9_000058:;
    { uint8_t _r = cpu->al & 0x1F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x1F */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    flags_cmp8(cpu, cpu->al, 0x17);          /* cmp al, 0x17 */
    if (cc_le(cpu)) goto L_fn_060A9_000062;  /* jle 0x0062 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
L_fn_060A9_000062:;
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1)) & 0xE0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1), (uint8_t)(_r)); } /* and byte ds:[si+-0x1], 0xE0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1), (uint8_t)(_r)); } /* or byte ds:[si+-0x1], al */
    cpu->dx = (uint16_t)(0x1E6);             /* mov dx, 0x1E6 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->dx = (uint16_t)(cpu->bp);           /* mov dx, bp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x1FA3);            /* mov ax, 0x1FA3 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x148)); /* add ax, 0x148 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xA30B */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bp), 0xB8))); /* add word ss:[bp], 0xB8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xA30B */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xA323 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB8)); /* add ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xA30B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
L_fn_060A9_0000CC:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    if (cpu->cx == 0) goto L_fn_060A9_0000D3; /* jcxz 0x00D3 */
    RECOMP_TICK(cpu);
    goto L_fn_060A9_000032;                  /* jmp 0x0032 */
L_fn_060A9_0000D3:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06181(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06181");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC8); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC8 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0xBFC8] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x40D0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x40D0 + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[0x40D0] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->dl = (uint8_t)(cpu->ah);            /* mov dl, ah */
    cpu->bh = (uint8_t)(cpu->dh);            /* mov bh, dh */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov al, byte ds:[si] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    if (cc_e(cpu)) goto L_fn_06181_00003A;   /* je 0x003A */
    { uint8_t _r = cpu->al & 0x1F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x1F */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec al */
    if (cc_ge(cpu)) goto L_fn_06181_000038;  /* jge 0x0038 */
    cpu->al = (uint8_t)(0x17);               /* mov al, 0x17 */
L_fn_06181_000038:;
    goto L_fn_06181_000044;                  /* jmp 0x0044 */
L_fn_06181_00003A:;
    { uint8_t _r = cpu->al & 0x1F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x1F */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    flags_cmp8(cpu, cpu->al, 0x17);          /* cmp al, 0x17 */
    if (cc_le(cpu)) goto L_fn_06181_000044;  /* jle 0x0044 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
L_fn_06181_000044:;
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->si) & 0xE0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(_r)); } /* and byte ds:[si], 0xE0 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->si) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(_r)); } /* or byte ds:[si], al */
    cpu->dx = (uint16_t)(0x1E6);             /* mov dx, 0x1E6 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->dx = (uint16_t)(cpu->bp);           /* mov dx, bp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x1FA3);            /* mov ax, 0x1FA3 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x148)); /* add ax, 0x148 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xA233 */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bp), 0xB8))); /* add word ss:[bp], 0xB8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xA233 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03CC);                           /* call 0xA24B */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB8)); /* add ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    ovl_call(cpu, 0x03B4);                           /* call 0xA233 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0622C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0622C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    mem_write16(cpu, cpu->ds, 0xB3E, (uint16_t)(0x1)); /* mov word ds:[0xB3E], 0x1 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    { uint8_t _r = cpu->al & 0xFF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFF */
    mem_write8(cpu, cpu->ds, 0xC0C8, (uint8_t)(cpu->al)); /* mov byte ds:[0xC0C8], al */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB40), 0x0); /* cmp word ds:[0xB40], 0x0 */
    if (cc_e(cpu)) goto L_fn_0622C_000022;   /* je 0x0022 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F7CD(cpu);                           /* call 0x95A1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_0622C_00002A;                  /* jmp 0x002A */
L_fn_0622C_000022:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F7B2(cpu);                           /* call 0x9586 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0622C_00002A:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    goto L_fn_0622C_00002F;                  /* jmp 0x002F */
L_fn_0622C_00002F:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0625D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0625D");
    cpu->ax = (uint16_t)(0x622C);            /* mov ax, 0x622C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F799(cpu);                           /* call 0x953C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06266(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06266");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB40)); /* mov ax, word ds:[0xB40] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ds, 0xB40, (uint16_t)(0x1)); /* mov word ds:[0xB40], 0x1 */
L_fn_06266_000017:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    mem_write16(cpu, cpu->ds, 0xB3E, (uint16_t)(cpu->di)); /* mov word ds:[0xB3E], di */
    cpu->ax = (uint16_t)(0x8004);            /* mov ax, 0x8004 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA22)); /* add ax, 0xA22 */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA22)); /* add bx, 0xA22 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x42); /* cmp byte es:[bx], 0x42 */
    if (cc_le(cpu)) goto L_fn_06266_000045;  /* jle 0x0045 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_06266_000047;                  /* jmp 0x0047 */
L_fn_06266_000045:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_06266_000047:;
    cpu->dx = (uint16_t)(0x3);               /* mov dx, 0x3 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0ECDA(cpu);                           /* call 0x8A74 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ds, 0xC0C9, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0C9], ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8C98 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9), 0x0); /* cmp word ds:[0xC0C9], 0x0 */
    if (cc_l(cpu)) goto L_fn_06266_0000A0;   /* jl 0x00A0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB3E), 0x0); /* cmp word ds:[0xB3E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06266_0000A0;  /* jne 0x00A0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x4); /* cmp word ss:[bp+-0x2], 0x4 */
    if (cc_l(cpu)) goto L_fn_06266_0000A0;   /* jl 0x00A0 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA54))); /* mov dx, word ds:[bx+0xA54] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA52))); /* mov ax, word ds:[bx+0xA52] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    if (cc_ne(cpu)) goto L_fn_06266_0000A0;  /* jne 0x00A0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_ne(cpu)) goto L_fn_06266_0000A0;  /* jne 0x00A0 */
    goto L_fn_06266_0001C1;                  /* jmp 0x01C1 */
L_fn_06266_0000A0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9), 0x0); /* cmp word ds:[0xC0C9], 0x0 */
    if (cc_l(cpu)) goto L_fn_06266_0000AF;   /* jl 0x00AF */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEAD(cpu);                           /* call 0x8C47 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_06266_0000AF:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCC), 0x1); /* cmp byte ds:[0xBFCC], 0x1 */
    if (cc_g(cpu)) goto L_fn_06266_0000B9;   /* jg 0x00B9 */
    goto L_fn_06266_00019D;                  /* jmp 0x019D */
L_fn_06266_0000B9:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA22)); /* add bx, 0xA22 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x9], al */
    flags_cmp8(cpu, cpu->al, 0x42);          /* cmp al, 0x42 */
    if (cc_le(cpu)) goto L_fn_06266_0000D2;  /* jle 0x00D2 */
    goto L_fn_06266_00019D;                  /* jmp 0x019D */
L_fn_06266_0000D2:;
    cpu->al = (uint8_t)(0x42);               /* mov al, 0x42 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9)))); /* sub al, byte ss:[bp+-0x9] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x41)); /* add al, 0x41 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x9], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9))); /* mov al, byte ss:[bp+-0x9] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA22)); /* add bx, 0xA22 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    mem_write16(cpu, cpu->ds, 0xB3E, (uint16_t)(0x0)); /* mov word ds:[0xB3E], 0x0 */
    cpu->ax = (uint16_t)(0x8004);            /* mov ax, 0x8004 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA22)); /* add ax, 0xA22 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0ECDA(cpu);                           /* call 0x8A74 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ds, 0xC0C9, (uint16_t)(cpu->ax)); /* mov word ds:[0xC0C9], ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8C98 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9), 0x0); /* cmp word ds:[0xC0C9], 0x0 */
    if (cc_l(cpu)) goto L_fn_06266_000150;   /* jl 0x0150 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB3E), 0x0); /* cmp word ds:[0xB3E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06266_000150;  /* jne 0x0150 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x4); /* cmp word ss:[bp+-0x2], 0x4 */
    if (cc_l(cpu)) goto L_fn_06266_000150;   /* jl 0x0150 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA54))); /* mov dx, word ds:[bx+0xA54] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA52))); /* mov ax, word ds:[bx+0xA52] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    if (cc_ne(cpu)) goto L_fn_06266_000150;  /* jne 0x0150 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_e(cpu)) goto L_fn_06266_00019B;   /* je 0x019B */
L_fn_06266_000150:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9), 0x0); /* cmp word ds:[0xC0C9], 0x0 */
    if (cc_l(cpu)) goto L_fn_06266_00015F;   /* jl 0x015F */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEAD(cpu);                           /* call 0x8C47 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_06266_00015F:;
    cpu->al = (uint8_t)(0x42);               /* mov al, 0x42 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9)))); /* sub al, byte ss:[bp+-0x9] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x41)); /* add al, 0x41 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA22)); /* add bx, 0xA22 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x23);              /* mov dx, 0x23 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA5E)); /* add bx, 0xA5E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->ds, 0xB33, (uint16_t)(cpu->es)); /* mov word ds:[0xB33], es */
    mem_write16(cpu, cpu->ds, 0xB31, (uint16_t)(cpu->bx)); /* mov word ds:[0xB31], bx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB2A);             /* mov ax, 0xB2A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086C9(cpu);                           /* call 0x2463 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
L_fn_06266_00019B:;
    goto L_fn_06266_0001C1;                  /* jmp 0x01C1 */
L_fn_06266_00019D:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x23);              /* mov dx, 0x23 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA5E)); /* add bx, 0xA5E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->ds, 0xB33, (uint16_t)(cpu->es)); /* mov word ds:[0xB33], es */
    mem_write16(cpu, cpu->ds, 0xB31, (uint16_t)(cpu->bx)); /* mov word ds:[0xB31], bx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB2A);             /* mov ax, 0xB2A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086C9(cpu);                           /* call 0x2463 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
L_fn_06266_0001C1:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_06266_0001C8;   /* je 0x01C8 */
    RECOMP_TICK(cpu);
    goto L_fn_06266_000017;                  /* jmp 0x0017 */
L_fn_06266_0001C8:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, 0xB40, (uint16_t)(cpu->ax)); /* mov word ds:[0xB40], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0643A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0643A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    cpu->cl = (uint8_t)(0xC);                /* mov cl, 0xC */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB40)); /* mov ax, word ds:[0xB40] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->si & 0xFFF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xFFF */
    mem_write16(cpu, cpu->ds, 0xB40, (uint16_t)(0x1)); /* mov word ds:[0xB40], 0x1 */
L_fn_0643A_000021:;
    mem_write16(cpu, cpu->ds, 0xB3E, (uint16_t)(0x0)); /* mov word ds:[0xB3E], 0x0 */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06266(cpu);                           /* call 0xFE2C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F183(cpu);                           /* call 0x8D49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8AC4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8AC4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* sub ax, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F183(cpu);                           /* call 0x8D49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EFDB(cpu);                           /* call 0x8BA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEAD(cpu);                           /* call 0x8A73 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB3E), 0x0); /* cmp word ds:[0xB3E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0643A_0000D9;   /* je 0x00D9 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC0C8)); /* mov al, byte ds:[0xC0C8] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0652A(cpu);                           /* call 0x00F0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0xB33, (uint16_t)(cpu->ds)); /* mov word ds:[0xB33], ds */
    mem_write16(cpu, cpu->ds, 0xB31, (uint16_t)(0xAC7)); /* mov word ds:[0xB31], 0xAC7 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB2A);             /* mov ax, 0xB2A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086C9(cpu);                           /* call 0x228F */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC0C8)); /* mov al, byte ds:[0xC0C8] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0652A(cpu);                           /* call 0x00F0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0643A_0000D9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB3E), 0x0); /* cmp word ds:[0xB3E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0643A_0000E3;   /* je 0x00E3 */
    RECOMP_TICK(cpu);
    goto L_fn_0643A_000021;                  /* jmp 0x0021 */
L_fn_0643A_0000E3:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0xB40, (uint16_t)(cpu->ax)); /* mov word ds:[0xB40], ax */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0652A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0652A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x200)); /* sub sp, 0x200 */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_0652A_000034;                  /* jmp 0x0034 */
L_fn_0652A_00000C:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC0C8)); /* mov dl, byte ds:[0xC0C8] */
    int_handler(cpu, 0x13);                  /* int 0x13 */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x200)); /* lea ax, word ss:[bp+-0x200] */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x200)); /* lea ax, word ss:[bp+-0x200] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    cpu->ch = (uint8_t)(0x1);                /* mov ch, 0x1 */
    cpu->cl = (uint8_t)(0x1);                /* mov cl, 0x1 */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov dl, byte ss:[bp+0x4] */
    int_handler(cpu, 0x13);                  /* int 0x13 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0652A_000034:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0652A_00000C;   /* jl 0x000C */
    cpu->ah = (uint8_t)(0xD);                /* mov ah, 0xD */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0656C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0656C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->cl = (uint8_t)(0xC);                /* mov cl, 0xC */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB40)); /* mov ax, word ds:[0xB40] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)) & 0xFFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(_r)); } /* and word ss:[bp+0x4], 0xFFF */
    mem_write16(cpu, cpu->ds, 0xB40, (uint16_t)(0x1)); /* mov word ds:[0xB40], 0x1 */
L_fn_0656C_000020:;
    mem_write16(cpu, cpu->ds, 0xB3E, (uint16_t)(0x0)); /* mov word ds:[0xB3E], 0x0 */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06266(cpu);                           /* call 0xFCFA */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F183(cpu);                           /* call 0x8C17 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8992 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8992 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov si, word ss:[bp+-0x8] */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)))); /* sub si, word ss:[bp+-0xC] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F183(cpu);                           /* call 0x8C17 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5CC)); /* push word ds:[0xC5CC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5CA)); /* push word ds:[0xC5CA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEFE(cpu);                           /* call 0x8992 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC0C9)); /* push word ds:[0xC0C9] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0EEAD(cpu);                           /* call 0x8941 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB3E), 0x0); /* cmp word ds:[0xB3E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0656C_0000C5;   /* je 0x00C5 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x23);              /* mov dx, 0x23 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xA5E)); /* add bx, 0xA5E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->ds, 0xB33, (uint16_t)(cpu->es)); /* mov word ds:[0xB33], es */
    mem_write16(cpu, cpu->ds, 0xB31, (uint16_t)(cpu->bx)); /* mov word ds:[0xB31], bx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB2A);             /* mov ax, 0xB2A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086C9(cpu);                           /* call 0x215D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0656C_0000C5:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB3E), 0x0); /* cmp word ds:[0xB3E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0656C_0000CF;   /* je 0x00CF */
    RECOMP_TICK(cpu);
    goto L_fn_0656C_000020;                  /* jmp 0x0020 */
L_fn_0656C_0000CF:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0xB40, (uint16_t)(cpu->ax)); /* mov word ds:[0xB40], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC5CA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC5CA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC5CA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ds, 0xC0CB, (uint8_t)(cpu->al)); /* mov byte ds:[0xC0CB], al */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xC5CA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xC5CA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xC5CA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov al, byte es:[bx+0x1] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x3], al */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)) & 0x2); /* test byte ss:[bp+-0x3], 0x2 */
    if (cc_e(cpu)) goto L_fn_0656C_00012C;   /* je 0x012C */
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)) & 0x1); /* test byte ss:[bp+-0x3], 0x1 */
    if (cc_e(cpu)) goto L_fn_0656C_00012C;   /* je 0x012C */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C0)); /* push word ds:[0xC5C0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5BE)); /* push word ds:[0xC5BE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06DCC(cpu);                           /* call 0x0860 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C0)); /* push word ds:[0xC5C0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5BE)); /* push word ds:[0xC5BE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06D86(cpu);                           /* call 0x081A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_0656C_00019A;                  /* jmp 0x019A */
L_fn_0656C_00012C:;
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)) & 0x2); /* test byte ss:[bp+-0x3], 0x2 */
    if (cc_e(cpu)) goto L_fn_0656C_000164;   /* je 0x0164 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C0)); /* push word ds:[0xC5C0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5BE)); /* push word ds:[0xC5BE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06DCC(cpu);                           /* call 0x0860 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C0)); /* push word ds:[0xC5C0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5BE)); /* push word ds:[0xC5BE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F39C(cpu);                           /* call 0x8E30 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_0656C_00019A;                  /* jmp 0x019A */
L_fn_0656C_000164:;
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)) & 0x1); /* test byte ss:[bp+-0x3], 0x1 */
    if (cc_e(cpu)) goto L_fn_0656C_00019A;   /* je 0x019A */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C0)); /* push word ds:[0xC5C0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5BE)); /* push word ds:[0xC5BE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06D86(cpu);                           /* call 0x081A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C0)); /* push word ds:[0xC5C0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5BE)); /* push word ds:[0xC5BE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F39C(cpu);                           /* call 0x8E30 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_0656C_00019A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x5); /* cmp byte ds:[0xBFCD], 0x5 */
    if (cc_e(cpu)) goto L_fn_0656C_0001FA;   /* je 0x01FA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xC0CB)); /* mov al, byte ds:[0xC0CB] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0656C_0001DA;   /* je 0x01DA */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_0656C_0001EB;   /* je 0x01EB */
    flags_cmp16(cpu, cpu->ax, 0x47);         /* cmp ax, 0x47 */
    if (cc_e(cpu)) goto L_fn_0656C_0001B5;   /* je 0x01B5 */
    goto L_fn_0656C_0001FA;                  /* jmp 0x01FA */
L_fn_0656C_0001B5:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0656C_0001CB;  /* jne 0x01CB */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06F4B(cpu);                           /* call 0x09DF */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_0656C_0001D8;                  /* jmp 0x01D8 */
L_fn_0656C_0001CB:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06EFF(cpu);                           /* call 0x0993 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0656C_0001D8:;
    goto L_fn_0656C_0001FA;                  /* jmp 0x01FA */
L_fn_0656C_0001DA:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06771(cpu);                           /* call 0x0205 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_0656C_0001FA;                  /* jmp 0x01FA */
L_fn_0656C_0001EB:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_067DC(cpu);                           /* call 0x0270 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_0656C_0001FA;                  /* jmp 0x01FA */
L_fn_0656C_0001FA:;
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    goto L_fn_0656C_0001FF;                  /* jmp 0x01FF */
L_fn_0656C_0001FF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_06771(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06771");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_06771_000061;                  /* jmp 0x0061 */
L_fn_06771_00000B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->es)); /* mov word ss:[bp+-0x2], es */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x47); /* cmp byte es:[bx], 0x47 */
    if (cc_e(cpu)) goto L_fn_06771_000021;   /* je 0x0021 */
    goto L_fn_06771_000066;                  /* jmp 0x0066 */
L_fn_06771_000021:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_06771_000039;  /* jne 0x0039 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06F4B(cpu);                           /* call 0x07DA */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_06771_000048;                  /* jmp 0x0048 */
L_fn_06771_000039:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06EFF(cpu);                           /* call 0x078E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_06771_000048:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov al, byte es:[bx+0x22] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x23))); /* mov dl, byte es:[bx+0x23] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x24)); /* add ax, 0x24 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_06771_000061:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp si, word ss:[bp+0x8] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_06771_00000B;   /* jb 0x000B */
L_fn_06771_000066:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_067DC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_067DC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->es)); /* mov word ss:[bp+-0x6], es */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov di, word es:[bx] */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_067DC_000064;                  /* jmp 0x0064 */
L_fn_067DC_00001E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->es)); /* mov word ss:[bp+-0x2], es */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x2))); /* add word ss:[bp+-0x8], 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x47); /* cmp byte es:[bx], 0x47 */
    if (cc_ne(cpu)) goto L_fn_067DC_000063;  /* jne 0x0063 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFCD), 0x2); /* cmp byte ds:[0xBFCD], 0x2 */
    if (cc_ne(cpu)) goto L_fn_067DC_000054;  /* jne 0x0054 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06F4B(cpu);                           /* call 0x076F */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_067DC_000063;                  /* jmp 0x0063 */
L_fn_067DC_000054:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06EFF(cpu);                           /* call 0x0723 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_067DC_000063:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_067DC_000064:;
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_067DC_00001E;   /* jl 0x001E */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0684A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0684A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0656C(cpu);                           /* call 0xFD22 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E9B4(cpu);                           /* call 0x816A */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2], dx */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
    if (cc_ne(cpu)) goto L_fn_0684A_000044;  /* jne 0x0044 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_049E3(cpu);                           /* call 0xE199 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0034F(cpu);                           /* call 0x9B05 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB42);             /* mov ax, 0xB42 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04F63(cpu);                           /* call 0xE719 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E627(cpu);                           /* call 0x7DDD */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0684A_000044:;
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F348(cpu);                           /* call 0x8AFE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_068AA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_068AA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0656C(cpu);                           /* call 0xFCC2 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C8)); /* push word ds:[0xC5C8] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xC5C6)); /* push word ds:[0xC5C6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F348(cpu);                           /* call 0x8A9E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_068CF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_068CF");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x1772), 0x0); /* cmp word ds:[0x1772], 0x0 */
    if (cc_e(cpu)) goto L_fn_068CF_00004C;   /* je 0x004C */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CB48(cpu);                           /* call 0x6279 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C834(cpu);                           /* call 0x5F65 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x176E, (uint16_t)(cpu->ax)); /* mov word ds:[0x176E], ax */
    mem_write16(cpu, cpu->ds, 0x1772, (uint16_t)(cpu->ax)); /* mov word ds:[0x1772], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x13ED), 0x0); /* cmp word ds:[0x13ED], 0x0 */
    if (cc_l(cpu)) goto L_fn_068CF_00004A;   /* jl 0x004A */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x13ED)); /* mov ax, word ds:[0x13ED] */
    cpu->dx = (uint16_t)(0x1B);              /* mov dx, 0x1B */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xC470)); /* add bx, 0xC470 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x13ED)); /* mov ax, word ds:[0x13ED] */
    cpu->dx = (uint16_t)(0x1B);              /* mov dx, 0x1B */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xC470)); /* add bx, 0xC470 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xF], ax */
L_fn_068CF_00004A:;
    goto L_fn_068CF_00008E;                  /* jmp 0x008E */
L_fn_068CF_00004C:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x176E, (uint16_t)(cpu->ax)); /* mov word ds:[0x176E], ax */
    mem_write16(cpu, cpu->ds, 0x1772, (uint16_t)(cpu->ax)); /* mov word ds:[0x1772], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x13ED), 0x0); /* cmp word ds:[0x13ED], 0x0 */
    if (cc_l(cpu)) goto L_fn_068CF_00008B;   /* jl 0x008B */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x13ED)); /* mov ax, word ds:[0x13ED] */
    cpu->dx = (uint16_t)(0x1B);              /* mov dx, 0x1B */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xC470)); /* add bx, 0xC470 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x13ED)); /* mov ax, word ds:[0x13ED] */
    cpu->dx = (uint16_t)(0x1B);              /* mov dx, 0x1B */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xC470)); /* add bx, 0xC470 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xF], ax */
L_fn_068CF_00008B:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D60C(cpu);                           /* call 0x6D3D */
L_fn_068CF_00008E:;
    cpu->sp += 2; return;                    /* ret */
}
