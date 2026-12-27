// HDLBits - Full Adder
// https://hdlbits.01xz.net/wiki/Fadd
module top_module (
    input a, b, cin,
    output cout, sum
);
    wire halfsum, halfcarry, secondhalfcarry;

    // First half adder
    assign halfsum = a ^ b;
    assign halfcarry = a & b;

    // Second half adder and combined carry
    assign sum = halfsum ^ cin;
    assign secondhalfcarry = halfsum & cin;
    assign cout = halfcarry | secondhalfcarry;
endmodule
