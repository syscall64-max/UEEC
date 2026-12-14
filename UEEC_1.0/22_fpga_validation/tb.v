module tb;
    reg a, b;
    wire y;
    integer i;
    logic_and dut(.a(a), .b(b), .y(y));
    initial begin
        for (i=0; i<4; i=i+1) begin
            {a,b}=i[1:0]; #10;
            if (y !== (a & b)) $fatal(1,"AND mismatch: %b %b -> %b",a,b,y);
            $display("PASS %b %b -> %b",a,b,y);
        end
        $finish;
    end
endmodule
