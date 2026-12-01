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
// CREATED		"Mon Jun 08 00:58:03 2026"

module basic_traffic_light(
	EN,
	cp,
	NS_Green,
	NS_Red,
	NS_LA,
	NS_LB,
	NS_LC,
	NS_LD,
	NS_HA,
	NS_HB,
	NS_HC,
	EW_LA,
	EW_LB,
	EW_LC,
	EW_LD,
	EW_HA,
	EW_HB,
	EW_HC,
	EW_Red,
	EW_Green
);


input	EN;
input	cp;
output	NS_Green;
output	NS_Red;
output	NS_LA;
output	NS_LB;
output	NS_LC;
output	NS_LD;
output	NS_HA;
output	NS_HB;
output	NS_HC;
output	EW_LA;
output	EW_LB;
output	EW_LC;
output	EW_LD;
output	EW_HA;
output	EW_HB;
output	EW_HC;
output	EW_Red;
output	EW_Green;

wire	SYNTHESIZED_WIRE_19;
wire	SYNTHESIZED_WIRE_1;
wire	SYNTHESIZED_WIRE_2;
wire	SYNTHESIZED_WIRE_3;
wire	SYNTHESIZED_WIRE_4;
wire	SYNTHESIZED_WIRE_5;
wire	SYNTHESIZED_WIRE_6;
wire	SYNTHESIZED_WIRE_7;
wire	SYNTHESIZED_WIRE_20;
wire	SYNTHESIZED_WIRE_10;
wire	SYNTHESIZED_WIRE_11;
wire	SYNTHESIZED_WIRE_12;
wire	SYNTHESIZED_WIRE_13;
wire	SYNTHESIZED_WIRE_14;
wire	SYNTHESIZED_WIRE_15;
wire	SYNTHESIZED_WIRE_16;
wire	SYNTHESIZED_WIRE_18;

assign	NS_Green = SYNTHESIZED_WIRE_19;
assign	NS_Red = SYNTHESIZED_WIRE_18;
assign	NS_LA = SYNTHESIZED_WIRE_10;
assign	NS_LB = SYNTHESIZED_WIRE_11;
assign	NS_LC = SYNTHESIZED_WIRE_12;
assign	NS_LD = SYNTHESIZED_WIRE_13;
assign	NS_HA = SYNTHESIZED_WIRE_14;
assign	NS_HB = SYNTHESIZED_WIRE_15;
assign	NS_HC = SYNTHESIZED_WIRE_16;
assign	EW_LA = SYNTHESIZED_WIRE_10;
assign	EW_LB = SYNTHESIZED_WIRE_11;
assign	EW_LC = SYNTHESIZED_WIRE_12;
assign	EW_LD = SYNTHESIZED_WIRE_13;
assign	EW_HA = SYNTHESIZED_WIRE_14;
assign	EW_HB = SYNTHESIZED_WIRE_15;
assign	EW_HC = SYNTHESIZED_WIRE_16;
assign	EW_Red = SYNTHESIZED_WIRE_19;
assign	EW_Green = SYNTHESIZED_WIRE_18;




mod60	b2v_inst(
	.EN(EN),
	.cp(cp),
	.CO(SYNTHESIZED_WIRE_20),
	.LA(SYNTHESIZED_WIRE_1),
	.LB(SYNTHESIZED_WIRE_2),
	.LC(SYNTHESIZED_WIRE_3),
	.LD(SYNTHESIZED_WIRE_4),
	.HA(SYNTHESIZED_WIRE_5),
	.HB(SYNTHESIZED_WIRE_6),
	.HC(SYNTHESIZED_WIRE_7));

assign	SYNTHESIZED_WIRE_18 =  ~SYNTHESIZED_WIRE_19;


converter	b2v_inst16(
	.LA(SYNTHESIZED_WIRE_1),
	.LB(SYNTHESIZED_WIRE_2),
	.LC(SYNTHESIZED_WIRE_3),
	.LD(SYNTHESIZED_WIRE_4),
	.HA(SYNTHESIZED_WIRE_5),
	.HB(SYNTHESIZED_WIRE_6),
	.HC(SYNTHESIZED_WIRE_7),
	.convert_LA(SYNTHESIZED_WIRE_10),
	.convert_LB(SYNTHESIZED_WIRE_11),
	.convert_LC(SYNTHESIZED_WIRE_12),
	.convert_LD(SYNTHESIZED_WIRE_13),
	.convert_HA(SYNTHESIZED_WIRE_14),
	.convert_HB(SYNTHESIZED_WIRE_15),
	.convert_HC(SYNTHESIZED_WIRE_16));


lpm_dff0	b2v_inst17(
	.data(SYNTHESIZED_WIRE_20),
	.clock(cp),
	.enable(SYNTHESIZED_WIRE_20),
	.q(SYNTHESIZED_WIRE_19));


endmodule
