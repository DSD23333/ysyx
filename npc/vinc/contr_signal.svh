// NOTE: ExtOP
`define immI 3'b000
`define immU 3'b001
`define immS 3'b010
`define immB 3'b011
`define immJ 3'b100

// NOTE: branch
`define branch_normal 3'b000
`define jal          3'b001
`define jalr         3'b010
`define beq          3'b100
`define bneq         3'b101
`define bless        3'b110
`define bbig         3'b111

// NOTE: MemOP
`define len_B  3'b000
`define len_H  3'b001
`define len_W  3'b010
`define len_BU 3'b100
`define len_HU 3'b101
