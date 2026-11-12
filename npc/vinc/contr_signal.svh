// NOTE: ExtOP
`define immI 3'b000
`define immU 3'b001
`define immS 3'b010
`define immB 3'b011
`define immJ 3'b100

// NOTE: branch and jump
`define branch_normal 3'b000
`define jal           3'b001
`define jalr          3'b010
`define beq           3'b100
`define bneq          3'b101
`define bless         3'b110
`define bbig          3'b111

// NOTE: MemOP
`define len_B  3'b000
`define len_H  3'b001
`define len_W  3'b010
`define len_BU 3'b100
`define len_HU 3'b101

// NOTE: ALUAsrc ALUBsrc
`define RS1 1'b0
`define PC  1'b1

`define RS2  2'b00
`define IMM  2'b01
`define FOUR 2'b10

// NOTE: ALUctr
`define ADD        4'b0000 //0
`define SUB        4'b1000

`define SHIFT_L    4'b0001 //1

`define LESS_S     4'b0010 //2
`define LESS_U     4'b1010

`define B          4'b0011 //3

`define XOR        4'b0100 //4

`define LOGIC_R    4'b0101 //5
`define ARITH_R    4'b1101

`define OR         4'b0110 //6

`define AND        4'b0111 //7

// NOTE: CSR_ALUctr
`define CSR_ALU_A          4'b0000
`define CSR_ALU_OR         4'b0001

// NOTE: csr addr
`define CSR_ADDR_MCYCLE        12'hB00  // mcycle[31:0]
`define CSR_ADDR_MCYCLEH       12'hB80  // mcycle[63:32]
`define CSR_ADDR_MVENDORID     12'hF11  // vendorid:
`define CSR_ADDR_MARCHID       12'hF12  // archid:  
`define CSR_ADDR_MSTATUS       12'h300  // mstatus
`define CSR_ADDR_MTVEC         12'h305  // mtvec
`define CSR_ADDR_MEPC          12'h341  // mepc
`define CSR_ADDR_MCAUSE        12'h342  // mcause

// NOTE: trap
`define NO_TRAP    4'b0000
`define ECALL_INT  4'b0001
`define MRET_INT   4'b0010
`define EBREAK_INT 4'b0011


// NOTE: DatetoReg
`define ALU        2'b00
`define MEM        2'b01
`define CSR        2'b10

// NOTE: common write en
`define WRITE     1'b1
`define NOT_WRITE 1'b0

// NOTE: common read en ( for comb logic read )
`define READ      1'b1
`define NOT_READ  1'b0



