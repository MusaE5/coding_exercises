/*
module ANDgate(
    input a, b,
    output y
);

    assign y = a & b;
endmodule

module top_module(
    input x, z,
    output result
);

    ANDgate gate1   (
        .a(x)
        .b(z)
        .y(result)
    );

    moduleName instanceName (
    .portName(signalName)
    );

//connect signal x to port a, signal z to port b

endmodule
*/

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