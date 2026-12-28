`timescale 1ns/1ps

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

