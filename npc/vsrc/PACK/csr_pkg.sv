package csr_pkg;

    typedef struct packed {
        logic [31:0] mstatus;
        logic [31:0] mepc;
        logic [31:0] mcause;
        logic [31:0] mtvec;
    } csr_pack_t;

endpackage
