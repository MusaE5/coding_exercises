`timescale 1ns/1ps

/*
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
*/

module tb_twoBitAdder;

    reg [1:0] a;
    reg [1:0] b;
    reg cin;
    wire [1:0] sum;
    wire cout;

    twoBitAdder dut (
        .a(a),
        .b(b),
        .cin(cin),
        .sum(sum),
        .cout(cout)
    );

integer i, j, k, n;
reg [2:0] expected;

initial begin

    for (i = 0; i < 4; i++) begin
       for (j = 0; j < 4; j++) begin 
            for (k = 0; k < 2; k++) begin
            a = i;
            b = j;
            cin = k;
            #10;
            expected = a + b + cin;
            $display("nested a=%b b=%b cin=%b sum=%b cout=%b", a, b, cin, sum, cout);
            if ({cout, sum} !== expected)
                $fatal(1, "Expected %b, got %b", expected, {cout, sum});
            end
        end
    end
    $display("Nested loops: 32/32 passed");

    for (n = 0; n < 32; n++) begin
        {a, b, cin} = n[4:0];
        #10;
        expected = a + b + cin;
        $display("packed a=%b b=%b cin=%b sum=%b cout=%b", a, b, cin, sum, cout);
        if ({cout, sum} !== expected)
            $fatal(1, "Expected %b, got %b", expected, {cout, sum});

    end
    $display("Single loop: 32/32 passed");
    $finish;

end

endmodule

