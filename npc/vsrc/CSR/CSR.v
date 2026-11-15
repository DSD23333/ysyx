`include "contr_signal.svh"

module CSR (
    input  logic        clk,
    input  logic        reset,

    input  logic [11:0] addr,
    input  logic        CsrWr,
    input  logic [31:0] data,

    input  logic [3:0]  trap,
    input  logic [31:0] trap_cause,
    input  logic [31:0] trap_pc,

    output logic [31:0] csr,
    output logic [31:0] w_mtvec,
    output logic [31:0] w_mepc,

    // Debug restore interface
    input  logic                    debug_clk,
    input  logic                    debug_csr_en,
    input  csr_pkg::csr_pack_t      debug_csr_pack
);

// ============================================================
// CSR Registers
// ============================================================

logic [63:0] mcycle;

logic [31:0] mstatus;
logic [31:0] mepc;
logic [31:0] mcause;
logic [31:0] mtvec;


// ============================================================
// CSR Read
// ============================================================

always_comb begin
    case (addr)
        `CSR_ADDR_MCYCLE:    csr = mcycle[31:0];
        `CSR_ADDR_MCYCLEH:   csr = mcycle[63:32];

        `CSR_ADDR_MVENDORID: csr = 32'h79737978;
        `CSR_ADDR_MARCHID:   csr = 32'd26080252;

        `CSR_ADDR_MSTATUS:   csr = mstatus;
        `CSR_ADDR_MEPC:      csr = mepc;
        `CSR_ADDR_MCAUSE:    csr = mcause;
        `CSR_ADDR_MTVEC:     csr = mtvec;

        default:             csr = 32'h0;
    endcase
end


// ============================================================
// External Outputs
// ============================================================

assign w_mtvec = mtvec;
assign w_mepc  = mepc;


// ============================================================
// CSR State Update
//
// Priority:
//   1. Reset
//   2. Debug Restore
//   3. Normal CSR Operation
// ============================================================

always @(posedge clk or posedge debug_clk) begin

    // --------------------------------------------------------
    // Reset
    // --------------------------------------------------------

    if (reset) begin
        mcycle  <= 64'd0;
        mstatus <= 32'h00001800;
        mepc    <= 32'd0;
        mcause  <= 32'd0;
        mtvec   <= 32'd0;
    end

    // --------------------------------------------------------
    // Debug Restore
    // --------------------------------------------------------

    else if (debug_clk && debug_csr_en) begin
        mstatus <= debug_csr_pack.mstatus;
        mepc    <= debug_csr_pack.mepc;
        mcause  <= debug_csr_pack.mcause;
        mtvec   <= debug_csr_pack.mtvec;
    end

    // --------------------------------------------------------
    // Normal Operation
    // --------------------------------------------------------

    else if (clk) begin

        // Cycle counter
        mcycle <= mcycle + 64'd1;

        // Normal CSR write
        if (CsrWr) begin
            case (addr)
                `CSR_ADDR_MSTATUS: mstatus <= data;
                `CSR_ADDR_MEPC:    mepc    <= data;
                `CSR_ADDR_MCAUSE:  mcause  <= data;
                `CSR_ADDR_MTVEC:   mtvec   <= data;
                default: ;
            endcase
        end

        // Trap update
        case (trap)
			//FIXME: we do some hardcode like nemu to fit spike
            `ECALL_INT: begin
				mstatus <= 32'h1800;
                mcause  <= trap_cause;
                mepc    <= trap_pc;
            end
			`MRET_INT:  begin
				mstatus <= 32'h80;
			end

            default: ;
        endcase

    end

end

endmodule

