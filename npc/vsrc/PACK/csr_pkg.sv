package csr_pkg;

    typedef struct packed {
        logic [31:0] mstatus;   // DPI-C struct hi addr
        logic [31:0] mepc;
        logic [31:0] mcause;
        logic [31:0] mtvec;     // DPI-C struct lo addr
    } csr_pack_t;

endpackage
