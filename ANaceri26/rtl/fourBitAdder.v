module fullAdder(
    input a, b, cin,
    output cout, sum
);
    wire halfsum, halfcarry, secondhalfcarry;

    assign halfsum = a ^ b;
    assign halfcarry = a & b;

    assign sum = halfsum ^ cin;
    assign secondhalfcarry = halfsum & cin;
    assign cout = halfcarry | secondhalfcarry;
endmodule

module fourBitAdder(
    input  [3:0] a, b,
    input        cin,
    output [3:0] sum,
    output       cout,
    output       overflow
);

    wire carry1, carry2, carry3;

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
        .cout(carry2)
    );

    fullAdder FA2 (
        .a(a[2]),
        .b(b[2]),
        .cin(carry2),
        .sum(sum[2]),
        .cout(carry3)
    );

    fullAdder FA3 (
        .a(a[3]),
        .b(b[3]),
        .cin(carry3),
        .sum(sum[3]),
        .cout(cout)
    );

    assign overflow = carry3 ^ cout;

endmodule