module top(
    input clk,
    input reset,

    output wire [31:0] PC,
    output wire [31:0] inst,
    output wire [31:0] registers [31:0],

	input debug_clk,
	input debug_pc_en,
	input [31: 0] debug_pc,

	input debug_reg_en,
	input [31: 0] debug_reg_idx,
	input [31: 0] debug_reg,

	input debug_csr_en,
	input csr_pkg::csr_pack_t csr_pack
);

    wire [31:0] Addr_rst = 32'h80000000;
    wire [31:0] NextPC;

    PC_Reg i_PC_Reg(
        .clk(clk),
        .rst(reset),
        .Addr_rst(Addr_rst),
        .NextPC(NextPC),

        .PC(PC),
		.debug_clk(debug_clk),
		.debug_pc_en(debug_pc_en),
		.debug_pc(debug_pc)
    );

    Rom i_Rom(
        .rst(reset),
        .Addr_rst(Addr_rst),
        .PC(PC),

        .inst(inst)
    );


    wire [2:0] ExtOP;

    wire       RegWr; wire [1:0] DatatoReg;
    wire       MemWr; wire MemRe; wire [2:0] MemOP;

    wire       ALUAsrc;
    wire [1:0] ALUBsrc;
    wire [3:0] ALUctr;

    wire [2:0] Branch;

    wire       CsrWr; wire [3:0] CSR_ALUctr;
	wire [3:0] w_trap;

    Decoder i_Decoder(
		.inst(inst),

        .ExtOP(ExtOP),

        .RegWr(RegWr), .DatatoReg(DatatoReg),
        .MemWr(MemWr), .MemRe(MemRe), .MemOP(MemOP),

        .ALUAsrc(ALUAsrc),
        .ALUBsrc(ALUBsrc),
        .ALUctr(ALUctr),

        .Branch(Branch),

        .CsrWr(CsrWr), .CSR_ALUctr(CSR_ALUctr),
		.trap (w_trap)
    );

	hostcall i_hostcall (
		.clk (clk),
		.trap(w_trap),
		.pc(PC)
	);

    wire [31:0] imm;
    Imm_Gen imm_gen(
        .inst(inst[31:7]),
        .ExtOP(ExtOP),

        .imm(imm)
    );


    wire [31:0] busW;
    wire [31:0] rs1;
    wire [31:0] rs2;

    Reg_file reg_file(
        .clk(clk),
        .rst(reset),
        .Ra(inst[19:15]),
        .Rb(inst[24:20]),
        .Rw(inst[11:7]),
        .busW(busW),
        .RegWr(RegWr),

        .busA(rs1),
        .busB(rs2),
        .registers(registers),

		.debug_clk(debug_clk),
		.debug_reg_en(debug_reg_en),
		.debug_reg_idx(debug_reg_idx),
		.debug_reg(debug_reg)
    );


	wire [31:0]  w_csr;
	wire [31: 0] w_CSR_ALU_res;
	wire [31: 0] w_mtvec;
	wire [31: 0] w_mepc;

	CSR i_CSR (
		.clk  (clk),
		.reset(reset),
		.addr (inst[31:20]),
		.CsrWr(CsrWr),
		.data (w_CSR_ALU_res),

		.trap      (w_trap),
		.trap_pc   (PC),
		.trap_cause(32'hb), // FIXME: this is hardcode for ecall

		.csr  (w_csr),      // port driven by addr
		.w_mtvec (w_mtvec), // port not driven by addr
		.w_mepc  (w_mepc ),  // port not driven by addr

		.debug_clk(debug_clk),
		.debug_csr_en(debug_csr_en),
		.debug_csr_pack(csr_pack)
	);

	CSR_ALU i_CSR_ALU (
		.CSR_ALUctr(CSR_ALUctr),
		.rs1       (rs1),
		.csr       (w_csr),

		.result     (w_CSR_ALU_res)
	);


    wire [31:0] ALU_A;
    Mux_Alu_A mux_alu_a(
        .ALUAsrc(ALUAsrc),
        .pc(PC),
        .rs1(rs1),

        .ALU_A(ALU_A)
    );

    wire [31:0] ALU_B;
    Mux_Alu_B mux_alu_b(
        .ALUBsrc(ALUBsrc),
        .rs2(rs2),
        .imm(imm),

        .ALU_B(ALU_B)
    );

    wire [0:0] Less;
    wire [0:0] Zero;
    wire [31:0] Result;
    ALU i_ALU(
        .ALUctr(ALUctr),
        .A(ALU_A),
        .B(ALU_B),

        .Less(Less),
        .Zero(Zero),
        .Result(Result)
    );

    wire [0:0] PCAsrc;
    wire [0:0] PCBsrc;
    Branch_Cond branch_cond(
        .Branch(Branch),
        .Zero(Zero),
        .Less(Less),

        .PCAsrc(PCAsrc),
        .PCBsrc(PCBsrc)
    );

    PC_Gen i_PC_Gen(
        .PCAsrc(PCAsrc), .PCBsrc(PCBsrc),

        .imm(imm),
        .rs1(rs1),
        .PC(PC),

		.mtvec(w_mtvec),
		.mepc (w_mepc),
		.trap(w_trap),

        .NextPC(NextPC)
    );

    wire [31:0] ram_data;
    Ram i_Ram(
        .clk(clk),
        .WrEn(MemWr),
		.ReEn(MemRe),
        .MemOP(MemOP),
        .Addr(Result),
        .DataIn(rs2),

        .DataOut(ram_data)
    );

    Mux_BusW i_Mux_BusW(
        .Alu_res(Result),
        .ram_data(ram_data),
		.csr_data(w_csr),
        .DatatoReg(DatatoReg),

        .busW(busW)
    );



endmodule
