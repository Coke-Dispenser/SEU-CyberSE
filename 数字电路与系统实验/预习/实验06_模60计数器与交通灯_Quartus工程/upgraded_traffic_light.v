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
// CREATED		"Mon Jun 08 13:43:04 2026"

module upgraded_traffic_light(
	cp,
	NS_LB,
	NS_LC,
	NS_LD,
	NS_LA,
	NS_HA,
	NS_HB,
	NS_HC,
	EW_LA,
	EW_LB,
	EW_LC,
	EW_LD,
	EW_HA,
	EW_HB,
	EW_HC
);


input	cp;
output	NS_LB;
output	NS_LC;
output	NS_LD;
output	NS_LA;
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

wire	SYNTHESIZED_WIRE_28;
wire	SYNTHESIZED_WIRE_29;
wire	SYNTHESIZED_WIRE_2;
wire	SYNTHESIZED_WIRE_3;
wire	SYNTHESIZED_WIRE_4;
wire	SYNTHESIZED_WIRE_5;
wire	SYNTHESIZED_WIRE_6;
wire	SYNTHESIZED_WIRE_7;
wire	SYNTHESIZED_WIRE_8;
wire	SYNTHESIZED_WIRE_9;
wire	SYNTHESIZED_WIRE_10;
wire	SYNTHESIZED_WIRE_11;
wire	SYNTHESIZED_WIRE_12;
wire	SYNTHESIZED_WIRE_13;
wire	SYNTHESIZED_WIRE_14;
wire	SYNTHESIZED_WIRE_15;
wire	SYNTHESIZED_WIRE_16;
wire	SYNTHESIZED_WIRE_17;
wire	SYNTHESIZED_WIRE_18;
wire	SYNTHESIZED_WIRE_19;
wire	SYNTHESIZED_WIRE_20;
wire	SYNTHESIZED_WIRE_21;
wire	SYNTHESIZED_WIRE_22;
wire	SYNTHESIZED_WIRE_23;
wire	SYNTHESIZED_WIRE_26;
wire	SYNTHESIZED_WIRE_27;





mod60	b2v_inst(
	.EN(SYNTHESIZED_WIRE_28),
	.cp(cp),
	.CO(SYNTHESIZED_WIRE_13),
	.LA(SYNTHESIZED_WIRE_2),
	.LB(SYNTHESIZED_WIRE_3),
	.LC(SYNTHESIZED_WIRE_4),
	.LD(SYNTHESIZED_WIRE_5),
	.HA(SYNTHESIZED_WIRE_6),
	.HB(SYNTHESIZED_WIRE_7),
	.HC(SYNTHESIZED_WIRE_8));


mod5	b2v_inst1(
	.EN(SYNTHESIZED_WIRE_29),
	.cp(cp),
	.CO(SYNTHESIZED_WIRE_12),
	.QA(SYNTHESIZED_WIRE_9),
	.QB(SYNTHESIZED_WIRE_10),
	.QC(SYNTHESIZED_WIRE_11));


converter	b2v_inst2(
	.LA(SYNTHESIZED_WIRE_2),
	.LB(SYNTHESIZED_WIRE_3),
	.LC(SYNTHESIZED_WIRE_4),
	.LD(SYNTHESIZED_WIRE_5),
	.HA(SYNTHESIZED_WIRE_6),
	.HB(SYNTHESIZED_WIRE_7),
	.HC(SYNTHESIZED_WIRE_8),
	.convert_LA(SYNTHESIZED_WIRE_14),
	.convert_LB(SYNTHESIZED_WIRE_15),
	.convert_LC(SYNTHESIZED_WIRE_16),
	.convert_LD(SYNTHESIZED_WIRE_17),
	.convert_HA(SYNTHESIZED_WIRE_18),
	.convert_HB(SYNTHESIZED_WIRE_19),
	.convert_HC(SYNTHESIZED_WIRE_20));


mod5_converter	b2v_inst3(
	.QA(SYNTHESIZED_WIRE_9),
	.QB(SYNTHESIZED_WIRE_10),
	.QC(SYNTHESIZED_WIRE_11),
	.convert_QA(SYNTHESIZED_WIRE_21),
	.convert_QB(SYNTHESIZED_WIRE_22),
	.convert_QC(SYNTHESIZED_WIRE_23));


FSM	b2v_inst4(
	.CO_5(SYNTHESIZED_WIRE_12),
	.cp(cp),
	.CO_60(SYNTHESIZED_WIRE_13),
	.EN_60(SYNTHESIZED_WIRE_28),
	.EN_5(SYNTHESIZED_WIRE_29),
	.NS(SYNTHESIZED_WIRE_26),
	.EW(SYNTHESIZED_WIRE_27));


light	b2v_inst5(
	.LA(SYNTHESIZED_WIRE_14),
	.LB(SYNTHESIZED_WIRE_15),
	.LC(SYNTHESIZED_WIRE_16),
	.LD(SYNTHESIZED_WIRE_17),
	.HA(SYNTHESIZED_WIRE_18),
	.HB(SYNTHESIZED_WIRE_19),
	.HC(SYNTHESIZED_WIRE_20),
	.QA(SYNTHESIZED_WIRE_21),
	.QB(SYNTHESIZED_WIRE_22),
	.QC(SYNTHESIZED_WIRE_23),
	.EN_60(SYNTHESIZED_WIRE_28),
	.EN_5(SYNTHESIZED_WIRE_29),
	.NS(SYNTHESIZED_WIRE_26),
	.EW(SYNTHESIZED_WIRE_27),
	.NS_LB(NS_LB),
	.NS_LC(NS_LC),
	.NS_LD(NS_LD),
	.NS_HA(NS_HA),
	.NS_HB(NS_HB),
	.NS_HC(NS_HC),
	.EW_LA(EW_LA),
	.EW_LB(EW_LB),
	.EW_LC(EW_LC),
	.EW_LD(EW_LD),
	.EW_HA(EW_HA),
	.EW_HB(EW_HB),
	.EW_HC(EW_HC),
	.NS_LA(NS_LA));


endmodule
