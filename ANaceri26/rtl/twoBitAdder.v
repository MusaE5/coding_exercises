module twoBitAdder(
    input [1:0] a, b,
    input cin,
    output [1:0] sum,
    output cout
);

    wire carry1;

    fullAdder FA0 (
        .a(a[0]),
        .b(b[0]),
        .cin(cin),
        .sum(sum[0]),
        .cout(carry1)
    );

    fullAdder FA1 (
        .a(a[1]),
        .b(b[1]),
        .cin(carry1),
        .sum(sum[1]),
        .cout(cout)
    );

endmodule