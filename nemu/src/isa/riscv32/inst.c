#include "local-include/reg.h" // NOTE: use "" to include dir that is auto set in CC not -I
#include <isa.h>

#include <common.h>
#include <host/nemu-state.h>

#include <cpu/ifetch.h>
#include <cpu/decode.h>
#include <monitor/sdb/trace.h>


#define R(i)   gpr(i)
#define CSR(i) csr(i)
#define Mr vaddr_read
#define Mw vaddr_write

#define B(op, s_or_us) \
    if ((s_or_us)src1 op (s_or_us)src2) { \
        if (((s->pc + imm) & 0x3) != 0) { \
            printf("for debug: imm = %x, error",imm); \
            NEMUABORT(s->pc, R(10)); \
        } \
        else { \
            s->dnpc = s->pc + imm; \
        } \
    }
#define CMP(src1, op, src2, u_or_s) ((u_or_s)src1 op (u_or_s)src2)
#define MUX(sel, A, B){ \
    if(sel){\
        A;\
    } else{\
        B;\
    }\
}

// for M extension
#define DIV(){ \
    if((signed)src1 == 0x80000000 && (signed)src2 == -1){ \
        R(rd) = src1; \
    } \
    else if((signed)src2 == 0){ \
        R(rd) = 0xffffffff; \
    }else{ \
        R(rd) = (signed)src1 / (signed)src2; \
    } \
} 
#define DIVU(){ \
    if(src2 == 0){ \
        R(rd) = 0xffffffff; \
    }else{ \
        R(rd) = src1 / src2; \
    } \
} 
// TODO: in overflow case, we just set the R(rd), what about the overflow signal?
#define REM(){ \
    if(src2 == 0){ \
        R(rd) = src1; \
    }else if(src1 == 0x80000000 && (signed)src2 == -1){ \
        R(rd) = 0; \
    }else { \
        R(rd) = (signed)src1 % (signed)src2; \
    } \
}
#define REMU(){ \
    if(src2 == 0){ \
        R(rd) = src1; \
    }else { \
        R(rd) = src1 % src2; \
    } \
}



enum {
  TYPE_R, TYPE_I,
  TYPE_S, TYPE_B,
  TYPE_U, TYPE_J,
  TYPE_N, // none
};

#define src1R() do { *src1 = R(rs1); } while (0)
#define src2R() do { *src2 = R(rs2); } while (0)
#define immI() do { *imm = SEXT(BITS(i, 31, 20), 12); } while(0)

#define immS() do { *imm = (SEXT(BITS(i, 31, 25), 7) << 5) | BITS(i, 11, 7); } while(0)
#define immB() do { *imm = (SEXT(BITS(i, 31, 31), 1) << 12)| BITS(i, 7, 7) << 11 | BITS(i, 11, 8) << 1 | BITS(i, 30, 25) << 5;} while(0)

#define immU() do { *imm = SEXT(BITS(i, 31, 12), 20) << 12; } while(0)
#define immJ() do { *imm = (SEXT(BITS(i, 31, 31), 1) << 20)| BITS(i, 30, 21) << 1 | BITS(i, 20,20) << 11 | BITS(i, 19, 12) << 12;} while(0)

static void decode_operand( Decode *s,
                            int *rd, int *csr,
							word_t *src1, word_t *src2,
                            word_t *imm, int type) {
	uint32_t i = s->isa.inst; // note 'i' in macro is defined here
	// rs1 rs2 is just the addr here, we need R(rs) to get the data
	int rs1 = BITS(i, 19, 15);
	int rs2 = BITS(i, 24, 20);
	// and rd we just need its addr first
	*rd      = BITS(i, 11,  7);
	*csr     = BITS(i, 22, 20);
  switch (type) {
    case TYPE_R: src1R(); src2R();         break;
    case TYPE_I: src1R();          immI(); break;
    case TYPE_S: src1R(); src2R(); immS(); break;
    case TYPE_B: src1R(); src2R(); immB(); break;
    case TYPE_U:                   immU(); break;
    case TYPE_J:                   immJ(); break;

    case TYPE_N: break;
    default: panic("unsupported type = %d", type);
  }
}

// the pc update with dnpc is in exec_once()
static int decode_exec(Decode *s) { 
    s->dnpc = s->snpc; // if needed dnpc will be covered later

#define INSTPAT_INST(s) ((s)->isa.inst)
#define INSTPAT_MATCH(s, name, type, ... /* execute body */ ) { \
    int rd = 0; \
	int csr = 0; \
    word_t src1 = 0, src2 = 0, imm = 0; \
    decode_operand(s, &rd, &csr, &src1, &src2, &imm, concat(TYPE_, type)); \
    __VA_ARGS__ ; \
}

    INSTPAT_START()
    // TODO the inst below only for XLEN = 32, when extended to 64 plz redo some inst
    //       f7      rs2   rs1   f3  rd    op
    INSTPAT("??????? ????? ????? ??? ????? 01101 11", lui    , U, R(rd) = imm);
/**/INSTPAT("??????? ????? ????? ??? ????? 00101 11", auipc  , U, R(rd) = s->pc + imm);
/**/INSTPAT("??????? ????? ????? ??? ????? 11011 11", jal    , J, R(rd) = s->snpc, s->dnpc = (s->pc + imm)            );
    INSTPAT("??????? ????? ????? 000 ????? 11001 11", jalr   , I, R(rd) = s->snpc, s->dnpc = (src1 + imm) & 0xfffffffe);

    // TODO B inst may cause error with the addr what about other inst
/**/INSTPAT("??????? ????? ????? 000 ????? 11000 11", beq    , B, B(==,unsigned));
    INSTPAT("??????? ????? ????? 001 ????? 11000 11", bne    , B, B(!=,unsigned));
    INSTPAT("??????? ????? ????? 100 ????? 11000 11", blt    , B, B(< ,signed));
    INSTPAT("??????? ????? ????? 101 ????? 11000 11", bge    , B, B(>=,signed));
    INSTPAT("??????? ????? ????? 110 ????? 11000 11", bltu   , B, B(< ,unsigned));
    INSTPAT("??????? ????? ????? 111 ????? 11000 11", bgeu   , B, B(>=,unsigned));

    INSTPAT("??????? ????? ????? 000 ????? 00000 11", lb     , I, R(rd) = (int32_t)(int8_t)Mr(src1 + imm, 1));
    INSTPAT("??????? ????? ????? 001 ????? 00000 11", lh     , I, R(rd) = (int)   (int16_t)Mr(src1 + imm, 2));
    INSTPAT("??????? ????? ????? 010 ????? 00000 11", lw     , I, R(rd) = Mr(src1 + imm, 4));
    INSTPAT("??????? ????? ????? 100 ????? 00000 11", lbu    , I, R(rd) = Mr(src1 + imm, 1));
    INSTPAT("??????? ????? ????? 101 ????? 00000 11", lhu    , I, R(rd) = Mr(src1 + imm, 2));

    INSTPAT("??????? ????? ????? 000 ????? 01000 11", sb     , S, Mw(src1 + imm, 1, src2));
    INSTPAT("??????? ????? ????? 001 ????? 01000 11", sh     , S, Mw(src1 + imm, 2, src2));
    INSTPAT("??????? ????? ????? 010 ????? 01000 11", sw     , S, Mw(src1 + imm, 4, src2));

/**/INSTPAT("??????? ????? ????? 000 ????? 00100 11", addi   , I, R(rd) = src1 + imm);
/**/INSTPAT("??????? ????? ????? 010 ????? 00100 11", slti   , I, MUX(CMP(src1, <, imm, signed),   R(rd)=1, R(rd)=0));
/**/INSTPAT("??????? ????? ????? 011 ????? 00100 11", sltiu  , I, MUX(CMP(src1, <, imm, unsigned), R(rd)=1, R(rd)=0));
    INSTPAT("??????? ????? ????? 100 ????? 00100 11", xori   , I, R(rd) = src1 ^ imm);
    INSTPAT("??????? ????? ????? 110 ????? 00100 11", ori    , I, R(rd) = src1 | imm);
    INSTPAT("??????? ????? ????? 111 ????? 00100 11", andi   , I, R(rd) = src1 & imm);
    INSTPAT("0000000 ????? ????? 001 ????? 00100 11", slli   , I, R(rd) = src1 << BITS(imm, 4, 0));
    INSTPAT("0000000 ????? ????? 101 ????? 00100 11", srli   , I, R(rd) =         src1 >> BITS(imm, 4, 0));
    INSTPAT("0100000 ????? ????? 101 ????? 00100 11", srai   , I, R(rd) = (signed)src1 >> BITS(imm, 4, 0));

    INSTPAT("0000000 ????? ????? 000 ????? 01100 11", add    , R, R(rd) = src1 + src2);
/**/INSTPAT("0100000 ????? ????? 000 ????? 01100 11", sub    , R, R(rd) = src1 - src2);
    INSTPAT("0000000 ????? ????? 001 ????? 01100 11", sll    , R, R(rd) = src1 << BITS(src2, 4, 0));
    INSTPAT("0000000 ????? ????? 010 ????? 01100 11", slt    , R, MUX(CMP(src1, <, src2, signed),   R(rd)=1, R(rd)=0));
    INSTPAT("0000000 ????? ????? 011 ????? 01100 11", sltu   , R, MUX(CMP(src1, <, src2, unsigned), R(rd)=1, R(rd)=0));
    INSTPAT("0000000 ????? ????? 100 ????? 01100 11", xor    , R, R(rd) = src1 ^ src2);
    INSTPAT("0000000 ????? ????? 101 ????? 01100 11", srl    , R, R(rd) =         src1 >> BITS(src2, 4,0));
    INSTPAT("0100000 ????? ????? 101 ????? 01100 11", sra    , R, R(rd) = (signed)src1 >> BITS(src2, 4,0));
    INSTPAT("0000000 ????? ????? 110 ????? 01100 11", or     , R, R(rd) = src1 | src2);
    INSTPAT("0000000 ????? ????? 111 ????? 01100 11", and    , R, R(rd) = src1 & src2);


//  M extension (be careful of the var type changing order)
    INSTPAT("0000001 ????? ????? 000 ????? 01100 11", mul    , R, R(rd) = src1 * src2);
    INSTPAT("0000001 ????? ????? 001 ????? 01100 11", mulh   , R, R(rd) = BITS((int64_t)(int32_t)src1 * (int64_t)(int32_t)src2, 63, 32));
    INSTPAT("0000001 ????? ????? 010 ????? 01100 11", mulhsu , R, R(rd) = BITS((int64_t)(int32_t)src1 * (uint64_t)src2, 63, 32));
    INSTPAT("0000001 ????? ????? 011 ????? 01100 11", mulhu  , R, R(rd) = BITS((uint64_t)src1 * (uint64_t)src2, 63, 32));
    INSTPAT("0000001 ????? ????? 100 ????? 01100 11", div    , R, DIV());
    INSTPAT("0000001 ????? ????? 101 ????? 01100 11", divu   , R, DIVU());
    INSTPAT("0000001 ????? ????? 110 ????? 01100 11", rem    , R, REM());
    INSTPAT("0000001 ????? ????? 111 ????? 01100 11", remu   , R, REMU());
//  M extension end

	INSTPAT("??????? ????? ????? 001 ????? 11100 11", csrrw  , I, R(rd)   = CSR(csr), CSR(csr) = src1           );
	INSTPAT("??????? ????? ????? 010 ????? 11100 11", csrrs  , I, R(rd)   = CSR(csr), CSR(csr) = src1 | CSR(csr));
	// FIXME:
	// INSTPAT("0011000 00010 00000 000 00000 11100 11", mret   , N,s->dnpc = CSR(IDX_MEPC));
	INSTPAT("0011000 00010 00000 000 00000 11100 11", mret   , N, CSR(IDX_MSTATUS)=0x80 ,s->dnpc = CSR(IDX_MEPC));

	INSTPAT("0000000 00001 00000 000 00000 11100 11", ebreak , N, NEMUTRAP(s->pc, R(10))); // R(10) is $a0
	//FIXME:
	// INSTPAT("0000000 00000 00000 000 00000 11100 11", ecall  , N, s->dnpc = isa_raise_intr(MUXDEF(CONFIG_RVE, R(15), R(17)), s->pc)); 
	INSTPAT("0000000 00000 00000 000 00000 11100 11", ecall  , N, s->dnpc = isa_raise_intr(0xb, s->pc)); 

	INSTPAT("??????? ????? ????? ??? ????? ????? ??", inv    , N, INV(s->pc));
    INSTPAT_END();

    R(0) = 0; // reset $zero to 0

    return 0;
}

int isa_exec_once(Decode *s) {
    //NOTE: before inst_fetch snpc == pc, and then snpc += 4
    s->isa.inst = inst_fetch(&s->snpc, 4);
    return decode_exec(s);
}













