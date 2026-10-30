module top(
    clk, rst,
    PC,
	inst,
    registers
);
    input clk;
    input rst;



// ==============================
    wire [31:0]Addr_rst = 32'h80000000;
    wire [31:0] NextPC;
    output wire [31:0] PC;
    PC pc(
        .PC(PC),

        .clk(clk),
        .rst(rst),
        .Addr_rst(Addr_rst),
        .NextPC(NextPC)
    );

    /* verilator lint_off UNUSEDSIGNAL */
    output wire [31:0] inst;
    /* verilator lint_on UNUSEDSIGNAL */

    Rom my_rom(
        .rst(rst),
        .Addr_rst(Addr_rst),
        .PC(PC),
        .inst(inst)
    );


    wire [2:0] ExtOP;
    wire       RegWr;
    wire [2:0] Branch;
    wire       DatatoReg;
    wire       MemWr;
    wire [2:0] MemOP;
    wire       ALUAsrc;
    wire [1:0] ALUBsrc;
    wire [3:0] ALUctr;
    /* verilator lint_off UNUSEDSIGNAL */
    wire [7:0] Eflag;
    /* verilator lint_on UNUSEDSIGNAL */

    Contr_Gen contr_gen(
        .op(inst[6:2]),     // the low 2 bits is useless
        .func3(inst[14:12]),
        .func7_5(inst[30]), // the 5th bit of func7
        .inst_20(inst[20]),

        .ExtOP(ExtOP),
        .RegWr(RegWr),
        .Branch(Branch),
        .DatatoReg(DatatoReg),
        .MemWr(MemWr),
        .MemOP(MemOP),
        .ALUAsrc(ALUAsrc),
        .ALUBsrc(ALUBsrc),
        .ALUctr(ALUctr),
        .Eflag(Eflag)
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
    output wire [31:0] registers [31:0];
    Reg_file reg_file(
        .clk(clk),
        .rst(rst),
        .Ra(inst[19:15]),
        .Rb(inst[24:20]),
        .Rw(inst[11:7]),
        .busW(busW),
        .RegWr(RegWr),

        .busA(rs1),
        .busB(rs2),
        .registers(registers)
    );


    /* verilator lint_off UNUSEDSIGNAL */
	wire [31:0] w_csr;
	wire [11:0] w_csr_addr;
    /* verilator lint_on UNUSEDSIGNAL */
	CSR i_CSR (
		.clk  (clk),
		.reset(rst),
		.addr (w_csr_addr),
		.csr (w_csr)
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
    ALU alu(
        .ALUctr(ALUctr),
        .A(ALU_A),
        .B(ALU_B),

        .Less(Less),
        .Zero(Zero),
        .ALUout(Result)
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

    PC_Gen pc_gen(
        .PCAsrc(PCAsrc),
        .PCBsrc(PCBsrc),
        .imm(imm),
        .rs1(rs1),
        .PC(PC),

        .NextPC(NextPC)
    );

    wire [31:0] ram_data;
    Ram my_ram(
        .clk(clk),
        .WrEn(MemWr),
        .MemOP(MemOP),
        .Addr(Result),
        .DataIn(rs2),

        .DataOut(ram_data)
    );

    Mux_BusW mux_busw(
        .Alu_res(Result),
        .ram_data(ram_data),
        .DatatoReg(DatatoReg),

        .busW(busW)
    );



endmodule
