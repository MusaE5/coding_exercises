// HDLBits - AND Gate
// https://hdlbits.01xz.net/wiki/Andgate
module top_module (
    input a, b,
    output out
);
    assign out = a && b;
endmodule
