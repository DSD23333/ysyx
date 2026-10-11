module Contr_Gen (
    // op code & func
    input  wire [4:0] op,         // since we use 32I, and the low 2 bits is useless
    input  wire [2:0] func3,      // func3
    input  wire       func7_5,    // func7[5]
    input  wire       inst_20,    // inst[20] for sysyem

    // contr signal
    output reg  [2:0] ExtOP,
    output reg        RegWr,
    output reg  [2:0] Branch,
    output reg        MemtoReg,
    output reg        MemWr,
    output reg  [2:0] MemOP,
    output reg        ALUAsrc,
    output reg  [1:0] ALUBsrc,
    output reg  [3:0] ALUctr,
    
    // for ecall and ebreak
    output reg  [7:0] Eflag
);

    always @(*) begin
        // every time init with 0 to avoid latch
        ExtOP   = 3'b000;
        RegWr   = 1'b0;
        Branch  = 3'b000;
        MemtoReg= 1'b0;
        MemWr   = 1'b0;
        MemOP   = 3'b000;
        ALUAsrc = 1'b0;
        ALUBsrc = 2'b00;
        ALUctr  = 4'b0000;

        Eflag   = 8'h00;

        case (op)
            // -------------------------------------------------------------
            // LUI (01101) & AUIPC (00101)
            // -------------------------------------------------------------
            5'b01101: begin // lui
                ExtOP   = 3'b001;
                RegWr   = 1'b1;
                Branch  = 3'b000;
                MemtoReg= 1'b0 ; // 0
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b0; // x
                ALUBsrc = 2'b01;
                ALUctr  = 4'b0011;
            end
            5'b00101: begin // auipc
                ExtOP   = 3'b001;
                RegWr   = 1'b1;
                Branch  = 3'b000;
                MemtoReg= 1'b0;
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b1;
                ALUBsrc = 2'b01;
                ALUctr  = 4'b0000;
            end

            // -------------------------------------------------------------
            // I-Type ALU 指令 (00100)
            // -------------------------------------------------------------
            5'b00100: begin
                ExtOP   = 3'b000;
                RegWr   = 1'b1;
                Branch  = 3'b000;
                MemtoReg= 1'b0;
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b0;
                ALUBsrc = 2'b01;

                case (func3)
                    3'b000: ALUctr = 4'b0000; // addi
                    3'b010: ALUctr = 4'b0010; // slti
                    3'b011: ALUctr = 4'b1010; // sltiu
                    3'b100: ALUctr = 4'b0100; // xori
                    3'b110: ALUctr = 4'b0110; // ori
                    3'b111: ALUctr = 4'b0111; // andi
                    3'b001: ALUctr = 4'b0001; // slli
                    3'b101: ALUctr = (func7_5) ? 4'b1101 : 4'b0101; // srai / srli
                    default: ALUctr = 4'b0000;
                endcase
            end

            // -------------------------------------------------------------
            // R-Type ALU 指令 (01100)
            // -------------------------------------------------------------
            5'b01100: begin
                ExtOP   = 3'b000; // 表中写 x，默认给 000
                RegWr   = 1'b1;
                Branch  = 3'b000;
                MemtoReg= 1'b0;
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b0;
                ALUBsrc = 2'b00;

                case (func3)
                    3'b000: ALUctr = (func7_5) ? 4'b1000 : 4'b0000; // sub / add
                    3'b001: ALUctr = 4'b0001; // sll
                    3'b010: ALUctr = 4'b0010; // slt
                    3'b011: ALUctr = 4'b1010; // sltu
                    3'b100: ALUctr = 4'b0100; // xor
                    3'b101: ALUctr = (func7_5) ? 4'b1101 : 4'b0101; // sra / srl
                    3'b110: ALUctr = 4'b0110; // or
                    3'b111: ALUctr = 4'b0111; // and
                    default: ALUctr = 4'b0000;
                endcase
            end

            // -------------------------------------------------------------
            // JAL (11011) & JALR (11001)
            // -------------------------------------------------------------
            5'b11011: begin // jal
                ExtOP   = 3'b100;
                RegWr   = 1'b1;
                Branch  = 3'b001;
                MemtoReg= 1'b0;
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b1;
                ALUBsrc = 2'b10;
                ALUctr  = 4'b0000;
            end
            5'b11001: begin // jalr
                ExtOP   = 3'b000;
                RegWr   = 1'b1;
                Branch  = 3'b010;
                MemtoReg= 1'b0;
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b1;
                ALUBsrc = 2'b10;
                ALUctr  = 4'b0000;
            end

            // -------------------------------------------------------------
            // B-Type 分支指令 (11000)
            // -------------------------------------------------------------
            5'b11000: begin
                ExtOP   = 3'b011;
                RegWr   = 1'b0;
                MemtoReg= 1'b0; // 表中写 x，设为 0
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b0;
                ALUBsrc = 2'b00;

                case (func3)
                    3'b000: begin Branch = 3'b100; ALUctr = 4'b0010; end // beq
                    3'b001: begin Branch = 3'b101; ALUctr = 4'b0010; end // bne
                    3'b100: begin Branch = 3'b110; ALUctr = 4'b0010; end // blt
                    3'b101: begin Branch = 3'b111; ALUctr = 4'b0010; end // bge
                    3'b110: begin Branch = 3'b110; ALUctr = 4'b1010; end // bltu
                    3'b111: begin Branch = 3'b111; ALUctr = 4'b1010; end // bgeu
                    default: begin Branch = 3'b000; ALUctr = 4'b0000; end
                endcase
            end

            // -------------------------------------------------------------
            // Load 指令 (00000)
            // -------------------------------------------------------------
            5'b00000: begin
                ExtOP   = 3'b000;
                RegWr   = 1'b1;
                Branch  = 3'b000;
                MemtoReg= 1'b1;
                MemWr   = 1'b0;
                ALUAsrc = 1'b0;
                ALUBsrc = 2'b01;
                ALUctr  = 4'b0000;

                case (func3)
                    3'b000: MemOP = 3'b000; // lb
                    3'b001: MemOP = 3'b001; // lh
                    3'b010: MemOP = 3'b010; // lw
                    3'b100: MemOP = 3'b100; // lbu
                    3'b101: MemOP = 3'b101; // lhu
                    default: MemOP = 3'b000;
                endcase
            end

            // -------------------------------------------------------------
            // Store 指令 (01000)
            // -------------------------------------------------------------
            5'b01000: begin
                ExtOP   = 3'b010;
                RegWr   = 1'b0;
                Branch  = 3'b000;
                MemtoReg= 1'b0; // 表中写 x，设为 0
                MemWr   = 1'b1;
                ALUAsrc = 1'b0;
                ALUBsrc = 2'b01;
                ALUctr  = 4'b0000;

                case (func3)
                    3'b000: MemOP = 3'b000; // sb
                    3'b001: MemOP = 3'b001; // sh
                    3'b010: MemOP = 3'b010; // sw
                    default: MemOP = 3'b000;
                endcase
            end

            // -------------------------------------------------------------
            // ecall & ebreak (11000)
            // -------------------------------------------------------------
            5'b11100: begin
                case(inst_20)
                    1'b0: begin
                        Eflag = 8'h01; // ecall
                        Esystem(Eflag);
                    end
                    1'b1: begin
                        Eflag = 8'h02; // ebreak
                        Esystem(Eflag);
                    end
                endcase
            end

            default: begin
                ExtOP   = 3'b000;
                RegWr   = 1'b0;
                Branch  = 3'b000;
                MemtoReg= 1'b0;
                MemWr   = 1'b0;
                MemOP   = 3'b000;
                ALUAsrc = 1'b0;
                ALUBsrc = 2'b00;
                ALUctr  = 4'b0000;

                Eflag = 8'h00;
            end
        endcase
    end

endmodule



// DPI here
import "DPI-C" function void Esystem (input byte Eflag);



