// Copyright (C) 1991-2010 Altera Corporation
// Your use of Altera Corporation's design tools, logic functions 
// and other software and tools, and its AMPP partner logic 
// functions, and any output files from any of the foregoing 
// (including device programming or simulation files), and any 
// associated documentation or information are expressly subject 
// to the terms and conditions of the Altera Program License 
// Subscription Agreement, Altera MegaCore Function License 
// Agreement, or other applicable license agreement, including, 
// without limitation, that your use is for the sole purpose of 
// programming logic devices manufactured by Altera and sold by 
// Altera or its authorized distributors.  Please refer to the 
// applicable agreement for further details.

// PROGRAM		"Quartus II"
// VERSION		"Version 9.1 Build 350 03/24/2010 Service Pack 2 SJ Web Edition"
// CREATED		"Thu Jun 11 00:35:58 2026"

module fsm(
	cp,
	CO_60,
	CO_5,
	NS,
	EW,
	EN_60,
	EN_5
);


input	cp;
input	CO_60;
input	CO_5;
output	NS;
output	EW;
output	EN_60;
output	EN_5;

wire	SYNTHESIZED_WIRE_11;
wire	SYNTHESIZED_WIRE_1;
wire	SYNTHESIZED_WIRE_2;
wire	SYNTHESIZED_WIRE_3;
wire	SYNTHESIZED_WIRE_12;
wire	SYNTHESIZED_WIRE_5;
wire	SYNTHESIZED_WIRE_7;
wire	SYNTHESIZED_WIRE_10;

assign	NS = SYNTHESIZED_WIRE_5;
assign	EN_60 = SYNTHESIZED_WIRE_12;
assign	EN_5 = SYNTHESIZED_WIRE_10;
assign	SYNTHESIZED_WIRE_11 = 1;




lpm_tff0	b2v_inst(
	.data(SYNTHESIZED_WIRE_11),
	.clock(cp),
	.enable(SYNTHESIZED_WIRE_1),
	.q(SYNTHESIZED_WIRE_12));


assign	SYNTHESIZED_WIRE_1 = SYNTHESIZED_WIRE_2 | SYNTHESIZED_WIRE_3;

assign	SYNTHESIZED_WIRE_10 =  ~SYNTHESIZED_WIRE_12;

assign	EW =  ~SYNTHESIZED_WIRE_5;


lpm_tff0	b2v_inst5(
	.data(SYNTHESIZED_WIRE_11),
	.clock(cp),
	.enable(SYNTHESIZED_WIRE_7),
	.q(SYNTHESIZED_WIRE_5));

assign	SYNTHESIZED_WIRE_7 = SYNTHESIZED_WIRE_12 & CO_5;

assign	SYNTHESIZED_WIRE_2 = SYNTHESIZED_WIRE_12 & CO_60;

assign	SYNTHESIZED_WIRE_3 = SYNTHESIZED_WIRE_10 & CO_5;


endmodule
