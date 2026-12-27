#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4153450809637949048) {
   out_4153450809637949048[0] = delta_x[0] + nom_x[0];
   out_4153450809637949048[1] = delta_x[1] + nom_x[1];
   out_4153450809637949048[2] = delta_x[2] + nom_x[2];
   out_4153450809637949048[3] = delta_x[3] + nom_x[3];
   out_4153450809637949048[4] = delta_x[4] + nom_x[4];
   out_4153450809637949048[5] = delta_x[5] + nom_x[5];
   out_4153450809637949048[6] = delta_x[6] + nom_x[6];
   out_4153450809637949048[7] = delta_x[7] + nom_x[7];
   out_4153450809637949048[8] = delta_x[8] + nom_x[8];
   out_4153450809637949048[9] = delta_x[9] + nom_x[9];
   out_4153450809637949048[10] = delta_x[10] + nom_x[10];
   out_4153450809637949048[11] = delta_x[11] + nom_x[11];
   out_4153450809637949048[12] = delta_x[12] + nom_x[12];
   out_4153450809637949048[13] = delta_x[13] + nom_x[13];
   out_4153450809637949048[14] = delta_x[14] + nom_x[14];
   out_4153450809637949048[15] = delta_x[15] + nom_x[15];
   out_4153450809637949048[16] = delta_x[16] + nom_x[16];
   out_4153450809637949048[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3920225329573756939) {
   out_3920225329573756939[0] = -nom_x[0] + true_x[0];
   out_3920225329573756939[1] = -nom_x[1] + true_x[1];
   out_3920225329573756939[2] = -nom_x[2] + true_x[2];
   out_3920225329573756939[3] = -nom_x[3] + true_x[3];
   out_3920225329573756939[4] = -nom_x[4] + true_x[4];
   out_3920225329573756939[5] = -nom_x[5] + true_x[5];
   out_3920225329573756939[6] = -nom_x[6] + true_x[6];
   out_3920225329573756939[7] = -nom_x[7] + true_x[7];
   out_3920225329573756939[8] = -nom_x[8] + true_x[8];
   out_3920225329573756939[9] = -nom_x[9] + true_x[9];
   out_3920225329573756939[10] = -nom_x[10] + true_x[10];
   out_3920225329573756939[11] = -nom_x[11] + true_x[11];
   out_3920225329573756939[12] = -nom_x[12] + true_x[12];
   out_3920225329573756939[13] = -nom_x[13] + true_x[13];
   out_3920225329573756939[14] = -nom_x[14] + true_x[14];
   out_3920225329573756939[15] = -nom_x[15] + true_x[15];
   out_3920225329573756939[16] = -nom_x[16] + true_x[16];
   out_3920225329573756939[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1734163484153979033) {
   out_1734163484153979033[0] = 1.0;
   out_1734163484153979033[1] = 0.0;
   out_1734163484153979033[2] = 0.0;
   out_1734163484153979033[3] = 0.0;
   out_1734163484153979033[4] = 0.0;
   out_1734163484153979033[5] = 0.0;
   out_1734163484153979033[6] = 0.0;
   out_1734163484153979033[7] = 0.0;
   out_1734163484153979033[8] = 0.0;
   out_1734163484153979033[9] = 0.0;
   out_1734163484153979033[10] = 0.0;
   out_1734163484153979033[11] = 0.0;
   out_1734163484153979033[12] = 0.0;
   out_1734163484153979033[13] = 0.0;
   out_1734163484153979033[14] = 0.0;
   out_1734163484153979033[15] = 0.0;
   out_1734163484153979033[16] = 0.0;
   out_1734163484153979033[17] = 0.0;
   out_1734163484153979033[18] = 0.0;
   out_1734163484153979033[19] = 1.0;
   out_1734163484153979033[20] = 0.0;
   out_1734163484153979033[21] = 0.0;
   out_1734163484153979033[22] = 0.0;
   out_1734163484153979033[23] = 0.0;
   out_1734163484153979033[24] = 0.0;
   out_1734163484153979033[25] = 0.0;
   out_1734163484153979033[26] = 0.0;
   out_1734163484153979033[27] = 0.0;
   out_1734163484153979033[28] = 0.0;
   out_1734163484153979033[29] = 0.0;
   out_1734163484153979033[30] = 0.0;
   out_1734163484153979033[31] = 0.0;
   out_1734163484153979033[32] = 0.0;
   out_1734163484153979033[33] = 0.0;
   out_1734163484153979033[34] = 0.0;
   out_1734163484153979033[35] = 0.0;
   out_1734163484153979033[36] = 0.0;
   out_1734163484153979033[37] = 0.0;
   out_1734163484153979033[38] = 1.0;
   out_1734163484153979033[39] = 0.0;
   out_1734163484153979033[40] = 0.0;
   out_1734163484153979033[41] = 0.0;
   out_1734163484153979033[42] = 0.0;
   out_1734163484153979033[43] = 0.0;
   out_1734163484153979033[44] = 0.0;
   out_1734163484153979033[45] = 0.0;
   out_1734163484153979033[46] = 0.0;
   out_1734163484153979033[47] = 0.0;
   out_1734163484153979033[48] = 0.0;
   out_1734163484153979033[49] = 0.0;
   out_1734163484153979033[50] = 0.0;
   out_1734163484153979033[51] = 0.0;
   out_1734163484153979033[52] = 0.0;
   out_1734163484153979033[53] = 0.0;
   out_1734163484153979033[54] = 0.0;
   out_1734163484153979033[55] = 0.0;
   out_1734163484153979033[56] = 0.0;
   out_1734163484153979033[57] = 1.0;
   out_1734163484153979033[58] = 0.0;
   out_1734163484153979033[59] = 0.0;
   out_1734163484153979033[60] = 0.0;
   out_1734163484153979033[61] = 0.0;
   out_1734163484153979033[62] = 0.0;
   out_1734163484153979033[63] = 0.0;
   out_1734163484153979033[64] = 0.0;
   out_1734163484153979033[65] = 0.0;
   out_1734163484153979033[66] = 0.0;
   out_1734163484153979033[67] = 0.0;
   out_1734163484153979033[68] = 0.0;
   out_1734163484153979033[69] = 0.0;
   out_1734163484153979033[70] = 0.0;
   out_1734163484153979033[71] = 0.0;
   out_1734163484153979033[72] = 0.0;
   out_1734163484153979033[73] = 0.0;
   out_1734163484153979033[74] = 0.0;
   out_1734163484153979033[75] = 0.0;
   out_1734163484153979033[76] = 1.0;
   out_1734163484153979033[77] = 0.0;
   out_1734163484153979033[78] = 0.0;
   out_1734163484153979033[79] = 0.0;
   out_1734163484153979033[80] = 0.0;
   out_1734163484153979033[81] = 0.0;
   out_1734163484153979033[82] = 0.0;
   out_1734163484153979033[83] = 0.0;
   out_1734163484153979033[84] = 0.0;
   out_1734163484153979033[85] = 0.0;
   out_1734163484153979033[86] = 0.0;
   out_1734163484153979033[87] = 0.0;
   out_1734163484153979033[88] = 0.0;
   out_1734163484153979033[89] = 0.0;
   out_1734163484153979033[90] = 0.0;
   out_1734163484153979033[91] = 0.0;
   out_1734163484153979033[92] = 0.0;
   out_1734163484153979033[93] = 0.0;
   out_1734163484153979033[94] = 0.0;
   out_1734163484153979033[95] = 1.0;
   out_1734163484153979033[96] = 0.0;
   out_1734163484153979033[97] = 0.0;
   out_1734163484153979033[98] = 0.0;
   out_1734163484153979033[99] = 0.0;
   out_1734163484153979033[100] = 0.0;
   out_1734163484153979033[101] = 0.0;
   out_1734163484153979033[102] = 0.0;
   out_1734163484153979033[103] = 0.0;
   out_1734163484153979033[104] = 0.0;
   out_1734163484153979033[105] = 0.0;
   out_1734163484153979033[106] = 0.0;
   out_1734163484153979033[107] = 0.0;
   out_1734163484153979033[108] = 0.0;
   out_1734163484153979033[109] = 0.0;
   out_1734163484153979033[110] = 0.0;
   out_1734163484153979033[111] = 0.0;
   out_1734163484153979033[112] = 0.0;
   out_1734163484153979033[113] = 0.0;
   out_1734163484153979033[114] = 1.0;
   out_1734163484153979033[115] = 0.0;
   out_1734163484153979033[116] = 0.0;
   out_1734163484153979033[117] = 0.0;
   out_1734163484153979033[118] = 0.0;
   out_1734163484153979033[119] = 0.0;
   out_1734163484153979033[120] = 0.0;
   out_1734163484153979033[121] = 0.0;
   out_1734163484153979033[122] = 0.0;
   out_1734163484153979033[123] = 0.0;
   out_1734163484153979033[124] = 0.0;
   out_1734163484153979033[125] = 0.0;
   out_1734163484153979033[126] = 0.0;
   out_1734163484153979033[127] = 0.0;
   out_1734163484153979033[128] = 0.0;
   out_1734163484153979033[129] = 0.0;
   out_1734163484153979033[130] = 0.0;
   out_1734163484153979033[131] = 0.0;
   out_1734163484153979033[132] = 0.0;
   out_1734163484153979033[133] = 1.0;
   out_1734163484153979033[134] = 0.0;
   out_1734163484153979033[135] = 0.0;
   out_1734163484153979033[136] = 0.0;
   out_1734163484153979033[137] = 0.0;
   out_1734163484153979033[138] = 0.0;
   out_1734163484153979033[139] = 0.0;
   out_1734163484153979033[140] = 0.0;
   out_1734163484153979033[141] = 0.0;
   out_1734163484153979033[142] = 0.0;
   out_1734163484153979033[143] = 0.0;
   out_1734163484153979033[144] = 0.0;
   out_1734163484153979033[145] = 0.0;
   out_1734163484153979033[146] = 0.0;
   out_1734163484153979033[147] = 0.0;
   out_1734163484153979033[148] = 0.0;
   out_1734163484153979033[149] = 0.0;
   out_1734163484153979033[150] = 0.0;
   out_1734163484153979033[151] = 0.0;
   out_1734163484153979033[152] = 1.0;
   out_1734163484153979033[153] = 0.0;
   out_1734163484153979033[154] = 0.0;
   out_1734163484153979033[155] = 0.0;
   out_1734163484153979033[156] = 0.0;
   out_1734163484153979033[157] = 0.0;
   out_1734163484153979033[158] = 0.0;
   out_1734163484153979033[159] = 0.0;
   out_1734163484153979033[160] = 0.0;
   out_1734163484153979033[161] = 0.0;
   out_1734163484153979033[162] = 0.0;
   out_1734163484153979033[163] = 0.0;
   out_1734163484153979033[164] = 0.0;
   out_1734163484153979033[165] = 0.0;
   out_1734163484153979033[166] = 0.0;
   out_1734163484153979033[167] = 0.0;
   out_1734163484153979033[168] = 0.0;
   out_1734163484153979033[169] = 0.0;
   out_1734163484153979033[170] = 0.0;
   out_1734163484153979033[171] = 1.0;
   out_1734163484153979033[172] = 0.0;
   out_1734163484153979033[173] = 0.0;
   out_1734163484153979033[174] = 0.0;
   out_1734163484153979033[175] = 0.0;
   out_1734163484153979033[176] = 0.0;
   out_1734163484153979033[177] = 0.0;
   out_1734163484153979033[178] = 0.0;
   out_1734163484153979033[179] = 0.0;
   out_1734163484153979033[180] = 0.0;
   out_1734163484153979033[181] = 0.0;
   out_1734163484153979033[182] = 0.0;
   out_1734163484153979033[183] = 0.0;
   out_1734163484153979033[184] = 0.0;
   out_1734163484153979033[185] = 0.0;
   out_1734163484153979033[186] = 0.0;
   out_1734163484153979033[187] = 0.0;
   out_1734163484153979033[188] = 0.0;
   out_1734163484153979033[189] = 0.0;
   out_1734163484153979033[190] = 1.0;
   out_1734163484153979033[191] = 0.0;
   out_1734163484153979033[192] = 0.0;
   out_1734163484153979033[193] = 0.0;
   out_1734163484153979033[194] = 0.0;
   out_1734163484153979033[195] = 0.0;
   out_1734163484153979033[196] = 0.0;
   out_1734163484153979033[197] = 0.0;
   out_1734163484153979033[198] = 0.0;
   out_1734163484153979033[199] = 0.0;
   out_1734163484153979033[200] = 0.0;
   out_1734163484153979033[201] = 0.0;
   out_1734163484153979033[202] = 0.0;
   out_1734163484153979033[203] = 0.0;
   out_1734163484153979033[204] = 0.0;
   out_1734163484153979033[205] = 0.0;
   out_1734163484153979033[206] = 0.0;
   out_1734163484153979033[207] = 0.0;
   out_1734163484153979033[208] = 0.0;
   out_1734163484153979033[209] = 1.0;
   out_1734163484153979033[210] = 0.0;
   out_1734163484153979033[211] = 0.0;
   out_1734163484153979033[212] = 0.0;
   out_1734163484153979033[213] = 0.0;
   out_1734163484153979033[214] = 0.0;
   out_1734163484153979033[215] = 0.0;
   out_1734163484153979033[216] = 0.0;
   out_1734163484153979033[217] = 0.0;
   out_1734163484153979033[218] = 0.0;
   out_1734163484153979033[219] = 0.0;
   out_1734163484153979033[220] = 0.0;
   out_1734163484153979033[221] = 0.0;
   out_1734163484153979033[222] = 0.0;
   out_1734163484153979033[223] = 0.0;
   out_1734163484153979033[224] = 0.0;
   out_1734163484153979033[225] = 0.0;
   out_1734163484153979033[226] = 0.0;
   out_1734163484153979033[227] = 0.0;
   out_1734163484153979033[228] = 1.0;
   out_1734163484153979033[229] = 0.0;
   out_1734163484153979033[230] = 0.0;
   out_1734163484153979033[231] = 0.0;
   out_1734163484153979033[232] = 0.0;
   out_1734163484153979033[233] = 0.0;
   out_1734163484153979033[234] = 0.0;
   out_1734163484153979033[235] = 0.0;
   out_1734163484153979033[236] = 0.0;
   out_1734163484153979033[237] = 0.0;
   out_1734163484153979033[238] = 0.0;
   out_1734163484153979033[239] = 0.0;
   out_1734163484153979033[240] = 0.0;
   out_1734163484153979033[241] = 0.0;
   out_1734163484153979033[242] = 0.0;
   out_1734163484153979033[243] = 0.0;
   out_1734163484153979033[244] = 0.0;
   out_1734163484153979033[245] = 0.0;
   out_1734163484153979033[246] = 0.0;
   out_1734163484153979033[247] = 1.0;
   out_1734163484153979033[248] = 0.0;
   out_1734163484153979033[249] = 0.0;
   out_1734163484153979033[250] = 0.0;
   out_1734163484153979033[251] = 0.0;
   out_1734163484153979033[252] = 0.0;
   out_1734163484153979033[253] = 0.0;
   out_1734163484153979033[254] = 0.0;
   out_1734163484153979033[255] = 0.0;
   out_1734163484153979033[256] = 0.0;
   out_1734163484153979033[257] = 0.0;
   out_1734163484153979033[258] = 0.0;
   out_1734163484153979033[259] = 0.0;
   out_1734163484153979033[260] = 0.0;
   out_1734163484153979033[261] = 0.0;
   out_1734163484153979033[262] = 0.0;
   out_1734163484153979033[263] = 0.0;
   out_1734163484153979033[264] = 0.0;
   out_1734163484153979033[265] = 0.0;
   out_1734163484153979033[266] = 1.0;
   out_1734163484153979033[267] = 0.0;
   out_1734163484153979033[268] = 0.0;
   out_1734163484153979033[269] = 0.0;
   out_1734163484153979033[270] = 0.0;
   out_1734163484153979033[271] = 0.0;
   out_1734163484153979033[272] = 0.0;
   out_1734163484153979033[273] = 0.0;
   out_1734163484153979033[274] = 0.0;
   out_1734163484153979033[275] = 0.0;
   out_1734163484153979033[276] = 0.0;
   out_1734163484153979033[277] = 0.0;
   out_1734163484153979033[278] = 0.0;
   out_1734163484153979033[279] = 0.0;
   out_1734163484153979033[280] = 0.0;
   out_1734163484153979033[281] = 0.0;
   out_1734163484153979033[282] = 0.0;
   out_1734163484153979033[283] = 0.0;
   out_1734163484153979033[284] = 0.0;
   out_1734163484153979033[285] = 1.0;
   out_1734163484153979033[286] = 0.0;
   out_1734163484153979033[287] = 0.0;
   out_1734163484153979033[288] = 0.0;
   out_1734163484153979033[289] = 0.0;
   out_1734163484153979033[290] = 0.0;
   out_1734163484153979033[291] = 0.0;
   out_1734163484153979033[292] = 0.0;
   out_1734163484153979033[293] = 0.0;
   out_1734163484153979033[294] = 0.0;
   out_1734163484153979033[295] = 0.0;
   out_1734163484153979033[296] = 0.0;
   out_1734163484153979033[297] = 0.0;
   out_1734163484153979033[298] = 0.0;
   out_1734163484153979033[299] = 0.0;
   out_1734163484153979033[300] = 0.0;
   out_1734163484153979033[301] = 0.0;
   out_1734163484153979033[302] = 0.0;
   out_1734163484153979033[303] = 0.0;
   out_1734163484153979033[304] = 1.0;
   out_1734163484153979033[305] = 0.0;
   out_1734163484153979033[306] = 0.0;
   out_1734163484153979033[307] = 0.0;
   out_1734163484153979033[308] = 0.0;
   out_1734163484153979033[309] = 0.0;
   out_1734163484153979033[310] = 0.0;
   out_1734163484153979033[311] = 0.0;
   out_1734163484153979033[312] = 0.0;
   out_1734163484153979033[313] = 0.0;
   out_1734163484153979033[314] = 0.0;
   out_1734163484153979033[315] = 0.0;
   out_1734163484153979033[316] = 0.0;
   out_1734163484153979033[317] = 0.0;
   out_1734163484153979033[318] = 0.0;
   out_1734163484153979033[319] = 0.0;
   out_1734163484153979033[320] = 0.0;
   out_1734163484153979033[321] = 0.0;
   out_1734163484153979033[322] = 0.0;
   out_1734163484153979033[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4129075083206218658) {
   out_4129075083206218658[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4129075083206218658[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4129075083206218658[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4129075083206218658[3] = dt*state[12] + state[3];
   out_4129075083206218658[4] = dt*state[13] + state[4];
   out_4129075083206218658[5] = dt*state[14] + state[5];
   out_4129075083206218658[6] = state[6];
   out_4129075083206218658[7] = state[7];
   out_4129075083206218658[8] = state[8];
   out_4129075083206218658[9] = state[9];
   out_4129075083206218658[10] = state[10];
   out_4129075083206218658[11] = state[11];
   out_4129075083206218658[12] = state[12];
   out_4129075083206218658[13] = state[13];
   out_4129075083206218658[14] = state[14];
   out_4129075083206218658[15] = state[15];
   out_4129075083206218658[16] = state[16];
   out_4129075083206218658[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5849962425370722905) {
   out_5849962425370722905[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5849962425370722905[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5849962425370722905[2] = 0;
   out_5849962425370722905[3] = 0;
   out_5849962425370722905[4] = 0;
   out_5849962425370722905[5] = 0;
   out_5849962425370722905[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5849962425370722905[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5849962425370722905[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5849962425370722905[9] = 0;
   out_5849962425370722905[10] = 0;
   out_5849962425370722905[11] = 0;
   out_5849962425370722905[12] = 0;
   out_5849962425370722905[13] = 0;
   out_5849962425370722905[14] = 0;
   out_5849962425370722905[15] = 0;
   out_5849962425370722905[16] = 0;
   out_5849962425370722905[17] = 0;
   out_5849962425370722905[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5849962425370722905[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5849962425370722905[20] = 0;
   out_5849962425370722905[21] = 0;
   out_5849962425370722905[22] = 0;
   out_5849962425370722905[23] = 0;
   out_5849962425370722905[24] = 0;
   out_5849962425370722905[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5849962425370722905[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5849962425370722905[27] = 0;
   out_5849962425370722905[28] = 0;
   out_5849962425370722905[29] = 0;
   out_5849962425370722905[30] = 0;
   out_5849962425370722905[31] = 0;
   out_5849962425370722905[32] = 0;
   out_5849962425370722905[33] = 0;
   out_5849962425370722905[34] = 0;
   out_5849962425370722905[35] = 0;
   out_5849962425370722905[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5849962425370722905[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5849962425370722905[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5849962425370722905[39] = 0;
   out_5849962425370722905[40] = 0;
   out_5849962425370722905[41] = 0;
   out_5849962425370722905[42] = 0;
   out_5849962425370722905[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5849962425370722905[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5849962425370722905[45] = 0;
   out_5849962425370722905[46] = 0;
   out_5849962425370722905[47] = 0;
   out_5849962425370722905[48] = 0;
   out_5849962425370722905[49] = 0;
   out_5849962425370722905[50] = 0;
   out_5849962425370722905[51] = 0;
   out_5849962425370722905[52] = 0;
   out_5849962425370722905[53] = 0;
   out_5849962425370722905[54] = 0;
   out_5849962425370722905[55] = 0;
   out_5849962425370722905[56] = 0;
   out_5849962425370722905[57] = 1;
   out_5849962425370722905[58] = 0;
   out_5849962425370722905[59] = 0;
   out_5849962425370722905[60] = 0;
   out_5849962425370722905[61] = 0;
   out_5849962425370722905[62] = 0;
   out_5849962425370722905[63] = 0;
   out_5849962425370722905[64] = 0;
   out_5849962425370722905[65] = 0;
   out_5849962425370722905[66] = dt;
   out_5849962425370722905[67] = 0;
   out_5849962425370722905[68] = 0;
   out_5849962425370722905[69] = 0;
   out_5849962425370722905[70] = 0;
   out_5849962425370722905[71] = 0;
   out_5849962425370722905[72] = 0;
   out_5849962425370722905[73] = 0;
   out_5849962425370722905[74] = 0;
   out_5849962425370722905[75] = 0;
   out_5849962425370722905[76] = 1;
   out_5849962425370722905[77] = 0;
   out_5849962425370722905[78] = 0;
   out_5849962425370722905[79] = 0;
   out_5849962425370722905[80] = 0;
   out_5849962425370722905[81] = 0;
   out_5849962425370722905[82] = 0;
   out_5849962425370722905[83] = 0;
   out_5849962425370722905[84] = 0;
   out_5849962425370722905[85] = dt;
   out_5849962425370722905[86] = 0;
   out_5849962425370722905[87] = 0;
   out_5849962425370722905[88] = 0;
   out_5849962425370722905[89] = 0;
   out_5849962425370722905[90] = 0;
   out_5849962425370722905[91] = 0;
   out_5849962425370722905[92] = 0;
   out_5849962425370722905[93] = 0;
   out_5849962425370722905[94] = 0;
   out_5849962425370722905[95] = 1;
   out_5849962425370722905[96] = 0;
   out_5849962425370722905[97] = 0;
   out_5849962425370722905[98] = 0;
   out_5849962425370722905[99] = 0;
   out_5849962425370722905[100] = 0;
   out_5849962425370722905[101] = 0;
   out_5849962425370722905[102] = 0;
   out_5849962425370722905[103] = 0;
   out_5849962425370722905[104] = dt;
   out_5849962425370722905[105] = 0;
   out_5849962425370722905[106] = 0;
   out_5849962425370722905[107] = 0;
   out_5849962425370722905[108] = 0;
   out_5849962425370722905[109] = 0;
   out_5849962425370722905[110] = 0;
   out_5849962425370722905[111] = 0;
   out_5849962425370722905[112] = 0;
   out_5849962425370722905[113] = 0;
   out_5849962425370722905[114] = 1;
   out_5849962425370722905[115] = 0;
   out_5849962425370722905[116] = 0;
   out_5849962425370722905[117] = 0;
   out_5849962425370722905[118] = 0;
   out_5849962425370722905[119] = 0;
   out_5849962425370722905[120] = 0;
   out_5849962425370722905[121] = 0;
   out_5849962425370722905[122] = 0;
   out_5849962425370722905[123] = 0;
   out_5849962425370722905[124] = 0;
   out_5849962425370722905[125] = 0;
   out_5849962425370722905[126] = 0;
   out_5849962425370722905[127] = 0;
   out_5849962425370722905[128] = 0;
   out_5849962425370722905[129] = 0;
   out_5849962425370722905[130] = 0;
   out_5849962425370722905[131] = 0;
   out_5849962425370722905[132] = 0;
   out_5849962425370722905[133] = 1;
   out_5849962425370722905[134] = 0;
   out_5849962425370722905[135] = 0;
   out_5849962425370722905[136] = 0;
   out_5849962425370722905[137] = 0;
   out_5849962425370722905[138] = 0;
   out_5849962425370722905[139] = 0;
   out_5849962425370722905[140] = 0;
   out_5849962425370722905[141] = 0;
   out_5849962425370722905[142] = 0;
   out_5849962425370722905[143] = 0;
   out_5849962425370722905[144] = 0;
   out_5849962425370722905[145] = 0;
   out_5849962425370722905[146] = 0;
   out_5849962425370722905[147] = 0;
   out_5849962425370722905[148] = 0;
   out_5849962425370722905[149] = 0;
   out_5849962425370722905[150] = 0;
   out_5849962425370722905[151] = 0;
   out_5849962425370722905[152] = 1;
   out_5849962425370722905[153] = 0;
   out_5849962425370722905[154] = 0;
   out_5849962425370722905[155] = 0;
   out_5849962425370722905[156] = 0;
   out_5849962425370722905[157] = 0;
   out_5849962425370722905[158] = 0;
   out_5849962425370722905[159] = 0;
   out_5849962425370722905[160] = 0;
   out_5849962425370722905[161] = 0;
   out_5849962425370722905[162] = 0;
   out_5849962425370722905[163] = 0;
   out_5849962425370722905[164] = 0;
   out_5849962425370722905[165] = 0;
   out_5849962425370722905[166] = 0;
   out_5849962425370722905[167] = 0;
   out_5849962425370722905[168] = 0;
   out_5849962425370722905[169] = 0;
   out_5849962425370722905[170] = 0;
   out_5849962425370722905[171] = 1;
   out_5849962425370722905[172] = 0;
   out_5849962425370722905[173] = 0;
   out_5849962425370722905[174] = 0;
   out_5849962425370722905[175] = 0;
   out_5849962425370722905[176] = 0;
   out_5849962425370722905[177] = 0;
   out_5849962425370722905[178] = 0;
   out_5849962425370722905[179] = 0;
   out_5849962425370722905[180] = 0;
   out_5849962425370722905[181] = 0;
   out_5849962425370722905[182] = 0;
   out_5849962425370722905[183] = 0;
   out_5849962425370722905[184] = 0;
   out_5849962425370722905[185] = 0;
   out_5849962425370722905[186] = 0;
   out_5849962425370722905[187] = 0;
   out_5849962425370722905[188] = 0;
   out_5849962425370722905[189] = 0;
   out_5849962425370722905[190] = 1;
   out_5849962425370722905[191] = 0;
   out_5849962425370722905[192] = 0;
   out_5849962425370722905[193] = 0;
   out_5849962425370722905[194] = 0;
   out_5849962425370722905[195] = 0;
   out_5849962425370722905[196] = 0;
   out_5849962425370722905[197] = 0;
   out_5849962425370722905[198] = 0;
   out_5849962425370722905[199] = 0;
   out_5849962425370722905[200] = 0;
   out_5849962425370722905[201] = 0;
   out_5849962425370722905[202] = 0;
   out_5849962425370722905[203] = 0;
   out_5849962425370722905[204] = 0;
   out_5849962425370722905[205] = 0;
   out_5849962425370722905[206] = 0;
   out_5849962425370722905[207] = 0;
   out_5849962425370722905[208] = 0;
   out_5849962425370722905[209] = 1;
   out_5849962425370722905[210] = 0;
   out_5849962425370722905[211] = 0;
   out_5849962425370722905[212] = 0;
   out_5849962425370722905[213] = 0;
   out_5849962425370722905[214] = 0;
   out_5849962425370722905[215] = 0;
   out_5849962425370722905[216] = 0;
   out_5849962425370722905[217] = 0;
   out_5849962425370722905[218] = 0;
   out_5849962425370722905[219] = 0;
   out_5849962425370722905[220] = 0;
   out_5849962425370722905[221] = 0;
   out_5849962425370722905[222] = 0;
   out_5849962425370722905[223] = 0;
   out_5849962425370722905[224] = 0;
   out_5849962425370722905[225] = 0;
   out_5849962425370722905[226] = 0;
   out_5849962425370722905[227] = 0;
   out_5849962425370722905[228] = 1;
   out_5849962425370722905[229] = 0;
   out_5849962425370722905[230] = 0;
   out_5849962425370722905[231] = 0;
   out_5849962425370722905[232] = 0;
   out_5849962425370722905[233] = 0;
   out_5849962425370722905[234] = 0;
   out_5849962425370722905[235] = 0;
   out_5849962425370722905[236] = 0;
   out_5849962425370722905[237] = 0;
   out_5849962425370722905[238] = 0;
   out_5849962425370722905[239] = 0;
   out_5849962425370722905[240] = 0;
   out_5849962425370722905[241] = 0;
   out_5849962425370722905[242] = 0;
   out_5849962425370722905[243] = 0;
   out_5849962425370722905[244] = 0;
   out_5849962425370722905[245] = 0;
   out_5849962425370722905[246] = 0;
   out_5849962425370722905[247] = 1;
   out_5849962425370722905[248] = 0;
   out_5849962425370722905[249] = 0;
   out_5849962425370722905[250] = 0;
   out_5849962425370722905[251] = 0;
   out_5849962425370722905[252] = 0;
   out_5849962425370722905[253] = 0;
   out_5849962425370722905[254] = 0;
   out_5849962425370722905[255] = 0;
   out_5849962425370722905[256] = 0;
   out_5849962425370722905[257] = 0;
   out_5849962425370722905[258] = 0;
   out_5849962425370722905[259] = 0;
   out_5849962425370722905[260] = 0;
   out_5849962425370722905[261] = 0;
   out_5849962425370722905[262] = 0;
   out_5849962425370722905[263] = 0;
   out_5849962425370722905[264] = 0;
   out_5849962425370722905[265] = 0;
   out_5849962425370722905[266] = 1;
   out_5849962425370722905[267] = 0;
   out_5849962425370722905[268] = 0;
   out_5849962425370722905[269] = 0;
   out_5849962425370722905[270] = 0;
   out_5849962425370722905[271] = 0;
   out_5849962425370722905[272] = 0;
   out_5849962425370722905[273] = 0;
   out_5849962425370722905[274] = 0;
   out_5849962425370722905[275] = 0;
   out_5849962425370722905[276] = 0;
   out_5849962425370722905[277] = 0;
   out_5849962425370722905[278] = 0;
   out_5849962425370722905[279] = 0;
   out_5849962425370722905[280] = 0;
   out_5849962425370722905[281] = 0;
   out_5849962425370722905[282] = 0;
   out_5849962425370722905[283] = 0;
   out_5849962425370722905[284] = 0;
   out_5849962425370722905[285] = 1;
   out_5849962425370722905[286] = 0;
   out_5849962425370722905[287] = 0;
   out_5849962425370722905[288] = 0;
   out_5849962425370722905[289] = 0;
   out_5849962425370722905[290] = 0;
   out_5849962425370722905[291] = 0;
   out_5849962425370722905[292] = 0;
   out_5849962425370722905[293] = 0;
   out_5849962425370722905[294] = 0;
   out_5849962425370722905[295] = 0;
   out_5849962425370722905[296] = 0;
   out_5849962425370722905[297] = 0;
   out_5849962425370722905[298] = 0;
   out_5849962425370722905[299] = 0;
   out_5849962425370722905[300] = 0;
   out_5849962425370722905[301] = 0;
   out_5849962425370722905[302] = 0;
   out_5849962425370722905[303] = 0;
   out_5849962425370722905[304] = 1;
   out_5849962425370722905[305] = 0;
   out_5849962425370722905[306] = 0;
   out_5849962425370722905[307] = 0;
   out_5849962425370722905[308] = 0;
   out_5849962425370722905[309] = 0;
   out_5849962425370722905[310] = 0;
   out_5849962425370722905[311] = 0;
   out_5849962425370722905[312] = 0;
   out_5849962425370722905[313] = 0;
   out_5849962425370722905[314] = 0;
   out_5849962425370722905[315] = 0;
   out_5849962425370722905[316] = 0;
   out_5849962425370722905[317] = 0;
   out_5849962425370722905[318] = 0;
   out_5849962425370722905[319] = 0;
   out_5849962425370722905[320] = 0;
   out_5849962425370722905[321] = 0;
   out_5849962425370722905[322] = 0;
   out_5849962425370722905[323] = 1;
}
void h_4(double *state, double *unused, double *out_2798398422249191644) {
   out_2798398422249191644[0] = state[6] + state[9];
   out_2798398422249191644[1] = state[7] + state[10];
   out_2798398422249191644[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2488324486208691640) {
   out_2488324486208691640[0] = 0;
   out_2488324486208691640[1] = 0;
   out_2488324486208691640[2] = 0;
   out_2488324486208691640[3] = 0;
   out_2488324486208691640[4] = 0;
   out_2488324486208691640[5] = 0;
   out_2488324486208691640[6] = 1;
   out_2488324486208691640[7] = 0;
   out_2488324486208691640[8] = 0;
   out_2488324486208691640[9] = 1;
   out_2488324486208691640[10] = 0;
   out_2488324486208691640[11] = 0;
   out_2488324486208691640[12] = 0;
   out_2488324486208691640[13] = 0;
   out_2488324486208691640[14] = 0;
   out_2488324486208691640[15] = 0;
   out_2488324486208691640[16] = 0;
   out_2488324486208691640[17] = 0;
   out_2488324486208691640[18] = 0;
   out_2488324486208691640[19] = 0;
   out_2488324486208691640[20] = 0;
   out_2488324486208691640[21] = 0;
   out_2488324486208691640[22] = 0;
   out_2488324486208691640[23] = 0;
   out_2488324486208691640[24] = 0;
   out_2488324486208691640[25] = 1;
   out_2488324486208691640[26] = 0;
   out_2488324486208691640[27] = 0;
   out_2488324486208691640[28] = 1;
   out_2488324486208691640[29] = 0;
   out_2488324486208691640[30] = 0;
   out_2488324486208691640[31] = 0;
   out_2488324486208691640[32] = 0;
   out_2488324486208691640[33] = 0;
   out_2488324486208691640[34] = 0;
   out_2488324486208691640[35] = 0;
   out_2488324486208691640[36] = 0;
   out_2488324486208691640[37] = 0;
   out_2488324486208691640[38] = 0;
   out_2488324486208691640[39] = 0;
   out_2488324486208691640[40] = 0;
   out_2488324486208691640[41] = 0;
   out_2488324486208691640[42] = 0;
   out_2488324486208691640[43] = 0;
   out_2488324486208691640[44] = 1;
   out_2488324486208691640[45] = 0;
   out_2488324486208691640[46] = 0;
   out_2488324486208691640[47] = 1;
   out_2488324486208691640[48] = 0;
   out_2488324486208691640[49] = 0;
   out_2488324486208691640[50] = 0;
   out_2488324486208691640[51] = 0;
   out_2488324486208691640[52] = 0;
   out_2488324486208691640[53] = 0;
}
void h_10(double *state, double *unused, double *out_5154817749545346840) {
   out_5154817749545346840[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5154817749545346840[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5154817749545346840[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4494985562179339775) {
   out_4494985562179339775[0] = 0;
   out_4494985562179339775[1] = 9.8100000000000005*cos(state[1]);
   out_4494985562179339775[2] = 0;
   out_4494985562179339775[3] = 0;
   out_4494985562179339775[4] = -state[8];
   out_4494985562179339775[5] = state[7];
   out_4494985562179339775[6] = 0;
   out_4494985562179339775[7] = state[5];
   out_4494985562179339775[8] = -state[4];
   out_4494985562179339775[9] = 0;
   out_4494985562179339775[10] = 0;
   out_4494985562179339775[11] = 0;
   out_4494985562179339775[12] = 1;
   out_4494985562179339775[13] = 0;
   out_4494985562179339775[14] = 0;
   out_4494985562179339775[15] = 1;
   out_4494985562179339775[16] = 0;
   out_4494985562179339775[17] = 0;
   out_4494985562179339775[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4494985562179339775[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4494985562179339775[20] = 0;
   out_4494985562179339775[21] = state[8];
   out_4494985562179339775[22] = 0;
   out_4494985562179339775[23] = -state[6];
   out_4494985562179339775[24] = -state[5];
   out_4494985562179339775[25] = 0;
   out_4494985562179339775[26] = state[3];
   out_4494985562179339775[27] = 0;
   out_4494985562179339775[28] = 0;
   out_4494985562179339775[29] = 0;
   out_4494985562179339775[30] = 0;
   out_4494985562179339775[31] = 1;
   out_4494985562179339775[32] = 0;
   out_4494985562179339775[33] = 0;
   out_4494985562179339775[34] = 1;
   out_4494985562179339775[35] = 0;
   out_4494985562179339775[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4494985562179339775[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4494985562179339775[38] = 0;
   out_4494985562179339775[39] = -state[7];
   out_4494985562179339775[40] = state[6];
   out_4494985562179339775[41] = 0;
   out_4494985562179339775[42] = state[4];
   out_4494985562179339775[43] = -state[3];
   out_4494985562179339775[44] = 0;
   out_4494985562179339775[45] = 0;
   out_4494985562179339775[46] = 0;
   out_4494985562179339775[47] = 0;
   out_4494985562179339775[48] = 0;
   out_4494985562179339775[49] = 0;
   out_4494985562179339775[50] = 1;
   out_4494985562179339775[51] = 0;
   out_4494985562179339775[52] = 0;
   out_4494985562179339775[53] = 1;
}
void h_13(double *state, double *unused, double *out_3828396387790183361) {
   out_3828396387790183361[0] = state[3];
   out_3828396387790183361[1] = state[4];
   out_3828396387790183361[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5700598311541024441) {
   out_5700598311541024441[0] = 0;
   out_5700598311541024441[1] = 0;
   out_5700598311541024441[2] = 0;
   out_5700598311541024441[3] = 1;
   out_5700598311541024441[4] = 0;
   out_5700598311541024441[5] = 0;
   out_5700598311541024441[6] = 0;
   out_5700598311541024441[7] = 0;
   out_5700598311541024441[8] = 0;
   out_5700598311541024441[9] = 0;
   out_5700598311541024441[10] = 0;
   out_5700598311541024441[11] = 0;
   out_5700598311541024441[12] = 0;
   out_5700598311541024441[13] = 0;
   out_5700598311541024441[14] = 0;
   out_5700598311541024441[15] = 0;
   out_5700598311541024441[16] = 0;
   out_5700598311541024441[17] = 0;
   out_5700598311541024441[18] = 0;
   out_5700598311541024441[19] = 0;
   out_5700598311541024441[20] = 0;
   out_5700598311541024441[21] = 0;
   out_5700598311541024441[22] = 1;
   out_5700598311541024441[23] = 0;
   out_5700598311541024441[24] = 0;
   out_5700598311541024441[25] = 0;
   out_5700598311541024441[26] = 0;
   out_5700598311541024441[27] = 0;
   out_5700598311541024441[28] = 0;
   out_5700598311541024441[29] = 0;
   out_5700598311541024441[30] = 0;
   out_5700598311541024441[31] = 0;
   out_5700598311541024441[32] = 0;
   out_5700598311541024441[33] = 0;
   out_5700598311541024441[34] = 0;
   out_5700598311541024441[35] = 0;
   out_5700598311541024441[36] = 0;
   out_5700598311541024441[37] = 0;
   out_5700598311541024441[38] = 0;
   out_5700598311541024441[39] = 0;
   out_5700598311541024441[40] = 0;
   out_5700598311541024441[41] = 1;
   out_5700598311541024441[42] = 0;
   out_5700598311541024441[43] = 0;
   out_5700598311541024441[44] = 0;
   out_5700598311541024441[45] = 0;
   out_5700598311541024441[46] = 0;
   out_5700598311541024441[47] = 0;
   out_5700598311541024441[48] = 0;
   out_5700598311541024441[49] = 0;
   out_5700598311541024441[50] = 0;
   out_5700598311541024441[51] = 0;
   out_5700598311541024441[52] = 0;
   out_5700598311541024441[53] = 0;
}
void h_14(double *state, double *unused, double *out_2549556538212962436) {
   out_2549556538212962436[0] = state[6];
   out_2549556538212962436[1] = state[7];
   out_2549556538212962436[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6451565342548176169) {
   out_6451565342548176169[0] = 0;
   out_6451565342548176169[1] = 0;
   out_6451565342548176169[2] = 0;
   out_6451565342548176169[3] = 0;
   out_6451565342548176169[4] = 0;
   out_6451565342548176169[5] = 0;
   out_6451565342548176169[6] = 1;
   out_6451565342548176169[7] = 0;
   out_6451565342548176169[8] = 0;
   out_6451565342548176169[9] = 0;
   out_6451565342548176169[10] = 0;
   out_6451565342548176169[11] = 0;
   out_6451565342548176169[12] = 0;
   out_6451565342548176169[13] = 0;
   out_6451565342548176169[14] = 0;
   out_6451565342548176169[15] = 0;
   out_6451565342548176169[16] = 0;
   out_6451565342548176169[17] = 0;
   out_6451565342548176169[18] = 0;
   out_6451565342548176169[19] = 0;
   out_6451565342548176169[20] = 0;
   out_6451565342548176169[21] = 0;
   out_6451565342548176169[22] = 0;
   out_6451565342548176169[23] = 0;
   out_6451565342548176169[24] = 0;
   out_6451565342548176169[25] = 1;
   out_6451565342548176169[26] = 0;
   out_6451565342548176169[27] = 0;
   out_6451565342548176169[28] = 0;
   out_6451565342548176169[29] = 0;
   out_6451565342548176169[30] = 0;
   out_6451565342548176169[31] = 0;
   out_6451565342548176169[32] = 0;
   out_6451565342548176169[33] = 0;
   out_6451565342548176169[34] = 0;
   out_6451565342548176169[35] = 0;
   out_6451565342548176169[36] = 0;
   out_6451565342548176169[37] = 0;
   out_6451565342548176169[38] = 0;
   out_6451565342548176169[39] = 0;
   out_6451565342548176169[40] = 0;
   out_6451565342548176169[41] = 0;
   out_6451565342548176169[42] = 0;
   out_6451565342548176169[43] = 0;
   out_6451565342548176169[44] = 1;
   out_6451565342548176169[45] = 0;
   out_6451565342548176169[46] = 0;
   out_6451565342548176169[47] = 0;
   out_6451565342548176169[48] = 0;
   out_6451565342548176169[49] = 0;
   out_6451565342548176169[50] = 0;
   out_6451565342548176169[51] = 0;
   out_6451565342548176169[52] = 0;
   out_6451565342548176169[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_4153450809637949048) {
  err_fun(nom_x, delta_x, out_4153450809637949048);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3920225329573756939) {
  inv_err_fun(nom_x, true_x, out_3920225329573756939);
}
void pose_H_mod_fun(double *state, double *out_1734163484153979033) {
  H_mod_fun(state, out_1734163484153979033);
}
void pose_f_fun(double *state, double dt, double *out_4129075083206218658) {
  f_fun(state,  dt, out_4129075083206218658);
}
void pose_F_fun(double *state, double dt, double *out_5849962425370722905) {
  F_fun(state,  dt, out_5849962425370722905);
}
void pose_h_4(double *state, double *unused, double *out_2798398422249191644) {
  h_4(state, unused, out_2798398422249191644);
}
void pose_H_4(double *state, double *unused, double *out_2488324486208691640) {
  H_4(state, unused, out_2488324486208691640);
}
void pose_h_10(double *state, double *unused, double *out_5154817749545346840) {
  h_10(state, unused, out_5154817749545346840);
}
void pose_H_10(double *state, double *unused, double *out_4494985562179339775) {
  H_10(state, unused, out_4494985562179339775);
}
void pose_h_13(double *state, double *unused, double *out_3828396387790183361) {
  h_13(state, unused, out_3828396387790183361);
}
void pose_H_13(double *state, double *unused, double *out_5700598311541024441) {
  H_13(state, unused, out_5700598311541024441);
}
void pose_h_14(double *state, double *unused, double *out_2549556538212962436) {
  h_14(state, unused, out_2549556538212962436);
}
void pose_H_14(double *state, double *unused, double *out_6451565342548176169) {
  H_14(state, unused, out_6451565342548176169);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
