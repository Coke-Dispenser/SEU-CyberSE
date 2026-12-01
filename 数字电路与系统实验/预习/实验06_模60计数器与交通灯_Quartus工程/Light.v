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
// CREATED		"Mon Jun 08 11:53:03 2026"

module light(
	LA,
	LB,
	LC,
	LD,
	HA,
	HB,
	HC,
	QA,
	QB,
	QC,
	EN_60,
	EN_5,
	NS,
	EW,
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
	NS_LA
);

input	LA;
input	LB;
input	LC;
input	LD;
input	HA;
input	HB;
input	HC;
input	QA;
input	QB;
input	QC;
input	EN_60;
input	EN_5;
input	NS;
input	EW;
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
output	NS_LA;

// ==========================================
// 1. 内部信号拼接（将离散的引脚拼接为总线便于计算）
// ==========================================
wire [2:0] bcd_60_tens  = {HC, HB, HA};          // mod60的十位 (最高位是HC)
wire [3:0] bcd_60_units = {LD, LC, LB, LA};      // mod60的个位 (最高位是LD)
wire [2:0] bcd_5_units  = {QC, QB, QA};          // mod5的个位  (最高位是QC)

// ==========================================
// 2. 红灯高位转换逻辑：计算红灯在绿灯期的倒计时 (mod60 + 5)
// ==========================================
reg [2:0] red_60_tens;
reg [3:0] red_60_units;

always @(*) begin
	if (bcd_60_units >= 4'd5) begin
		red_60_units = bcd_60_units - 4'd5;      // 个位满10进1，相当于 +5-10 = -5
		red_60_tens  = bcd_60_tens + 3'd1;       // 十位进1
	end else begin
		red_60_units = bcd_60_units + 4'd5;      // 个位不满10，直接+5
		red_60_tens  = bcd_60_tens;              // 十位不变
	end
end

// ==========================================
// 3. MUX 多路选择器：根据当前状态协调南北(NS)和东西(EW)的输出
// ==========================================
reg [2:0] ns_tens_out;
reg [3:0] ns_units_out;
reg [2:0] ew_tens_out;
reg [3:0] ew_units_out;

always @(*) begin
	// 默认清零，防止产生锁存器(Latch)
	ns_tens_out  = 3'b000;
	ns_units_out = 4'b0000;
	ew_tens_out  = 3'b000;
	ew_units_out = 4'b0000;

	if (NS) begin
		// 【NS方向为绿/黄灯，EW方向必然为红灯】
		if (EN_60) begin
			ns_tens_out  = bcd_60_tens;           // NS显示绿灯倒计时 (59 -> 00)
			ns_units_out = bcd_60_units;
			ew_tens_out  = red_60_tens;          // EW显示红灯前半段 (64 -> 05)
			ew_units_out = red_60_units;
		end else if (EN_5) begin
			ns_tens_out  = 3'b000;               // NS显示黄灯倒计时 (04 -> 00)
			ns_units_out = {1'b0, bcd_5_units};
			ew_tens_out  = 3'b000;               // EW显示红灯后半段 (04 -> 00)
			ew_units_out = {1'b0, bcd_5_units};
		end
	end else if (EW) begin
		// 【EW方向为绿/黄灯，NS方向必然为红灯】
		if (EN_60) begin
			ew_tens_out  = bcd_60_tens;           // EW显示绿灯倒计时 (59 -> 00)
			ew_units_out = bcd_60_units;
			ns_tens_out  = red_60_tens;          // NS显示红灯前半段 (64 -> 05)
			ns_units_out = red_60_units;
		end else if (EN_5) begin
			ew_tens_out  = 3'b000;               // EW显示黄灯倒计时 (04 -> 00)
			ew_units_out = {1'b0, bcd_5_units};
			ns_tens_out  = 3'b000;               // NS显示红灯后半段 (04 -> 00)
			ns_units_out = {1'b0, bcd_5_units};
		end
	end
end

// ==========================================
// 4. 将内部寄存器输出拆解映射回独立的引脚
// ==========================================
assign {NS_HC, NS_HB, NS_HA} = ns_tens_out;
assign {NS_LD, NS_LC, NS_LB, NS_LA} = ns_units_out;

assign {EW_HC, EW_HB, EW_HA} = ew_tens_out;
assign {EW_LD, EW_LC, EW_LB, EW_LA} = ew_units_out;

endmodule