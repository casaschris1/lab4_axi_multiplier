`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 10/04/2026 01:42:01 PM
// Design Name: 
// Module Name: sc_fifo
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////

`timescale 1ns / 1ps
module sc_fifo #(
    parameter WIDTH = 16,
    parameter DEPTH = 32,
    parameter ALMOST_EMPTY_THRESHOLD = 1,
    parameter ALMOST_FULL_THRESHOLD = 31,
    parameter READ_LATENCY = 1
 )(
 input wire         clk,
 input wire         srst,
 input wire [WIDTH-1:0] data_in,
 input wire         write_enable,
 input wire         read_enable,
 
 output wire [$clog2(DEPTH + 1)-1:0]  data_count,
 output wire        full,
 output wire        empty,
 output wire        almost_full,
 output wire        almost_empty,
 output wire        valid,
 output wire [WIDTH-1:0]    data_out

);
// address width for DEPTH entries
localparam ADDR_WIDTH = $clog2(DEPTH);
// internal FIFO memory 
(* ram_style = "block" *)
reg [WIDTH-1:0] mem [0:DEPTH-1];
// read and write pointers
reg [ADDR_WIDTH-1:0] write_ptr;
reg [ADDR_WIDTH-1:0] read_ptr;
// number of words currently stored
reg [$clog2(DEPTH + 1)-1:0] count;
//status outputs
assign data_count = count;
assign empty      = (count == 0);
assign full       = (count == DEPTH);
assign almost_empty = (count <= ALMOST_EMPTY_THRESHOLD);
assign almost_full = (count >= ALMOST_FULL_THRESHOLD);
// a request is accepted only when the operation is legal
wire write_accept = write_enable && !full;
wire read_accept = read_enable && !empty;
// FIFO control logic 
always @(posedge clk) begin
    if (srst) begin
        write_ptr <= 0;
        read_ptr <= 0;
        count <= 0;
    end 
    else begin
        // write operation
        if (write_accept) begin
            mem[write_ptr] <= data_in;
            write_ptr <= write_ptr + 1'b1;
        end
        // advance read point after a successful read request
        if (read_accept) begin
            read_ptr <= read_ptr +1'b1;
        end 
        //update number of words stored
        case ({write_accept, read_accept})
            2'b10: count <= count + 1'b1; // write only
            2'b01: count <= count - 1'b1; // read only
            default: count <= count; // both or neither
        endcase
     end 
  end 
 reg [WIDTH-1:0] data_pipeline [0:READ_LATENCY-1];
 reg [READ_LATENCY-1:0] valid_pipeline;
 integer i;
 assign data_out = data_pipeline[READ_LATENCY-1];
 assign valid = valid_pipeline[READ_LATENCY-1];
 always @(posedge clk) begin
    if (srst) begin
    valid_pipeline <= 0;
    for (i = 0; i < READ_LATENCY; i = i + 1) begin
        data_pipeline[i] <= 0;
     end 
     end 
     else begin
         // stage 0: synchronous BRAM read
         if (read_accept) 
         data_pipeline[0] <= mem[read_ptr];
         valid_pipeline[0] <= read_accept;
         //additional read-latency stages
     for (i = 1; i < READ_LATENCY; i = i + 1) begin
        data_pipeline[i] <= data_pipeline[i-1];
        valid_pipeline[i] <= valid_pipeline[i-1];
     end
   end 
  end
endmodule
