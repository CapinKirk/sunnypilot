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
void err_fun(double *nom_x, double *delta_x, double *out_2063992147343621786) {
   out_2063992147343621786[0] = delta_x[0] + nom_x[0];
   out_2063992147343621786[1] = delta_x[1] + nom_x[1];
   out_2063992147343621786[2] = delta_x[2] + nom_x[2];
   out_2063992147343621786[3] = delta_x[3] + nom_x[3];
   out_2063992147343621786[4] = delta_x[4] + nom_x[4];
   out_2063992147343621786[5] = delta_x[5] + nom_x[5];
   out_2063992147343621786[6] = delta_x[6] + nom_x[6];
   out_2063992147343621786[7] = delta_x[7] + nom_x[7];
   out_2063992147343621786[8] = delta_x[8] + nom_x[8];
   out_2063992147343621786[9] = delta_x[9] + nom_x[9];
   out_2063992147343621786[10] = delta_x[10] + nom_x[10];
   out_2063992147343621786[11] = delta_x[11] + nom_x[11];
   out_2063992147343621786[12] = delta_x[12] + nom_x[12];
   out_2063992147343621786[13] = delta_x[13] + nom_x[13];
   out_2063992147343621786[14] = delta_x[14] + nom_x[14];
   out_2063992147343621786[15] = delta_x[15] + nom_x[15];
   out_2063992147343621786[16] = delta_x[16] + nom_x[16];
   out_2063992147343621786[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8755895648315935860) {
   out_8755895648315935860[0] = -nom_x[0] + true_x[0];
   out_8755895648315935860[1] = -nom_x[1] + true_x[1];
   out_8755895648315935860[2] = -nom_x[2] + true_x[2];
   out_8755895648315935860[3] = -nom_x[3] + true_x[3];
   out_8755895648315935860[4] = -nom_x[4] + true_x[4];
   out_8755895648315935860[5] = -nom_x[5] + true_x[5];
   out_8755895648315935860[6] = -nom_x[6] + true_x[6];
   out_8755895648315935860[7] = -nom_x[7] + true_x[7];
   out_8755895648315935860[8] = -nom_x[8] + true_x[8];
   out_8755895648315935860[9] = -nom_x[9] + true_x[9];
   out_8755895648315935860[10] = -nom_x[10] + true_x[10];
   out_8755895648315935860[11] = -nom_x[11] + true_x[11];
   out_8755895648315935860[12] = -nom_x[12] + true_x[12];
   out_8755895648315935860[13] = -nom_x[13] + true_x[13];
   out_8755895648315935860[14] = -nom_x[14] + true_x[14];
   out_8755895648315935860[15] = -nom_x[15] + true_x[15];
   out_8755895648315935860[16] = -nom_x[16] + true_x[16];
   out_8755895648315935860[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_9119506009058905095) {
   out_9119506009058905095[0] = 1.0;
   out_9119506009058905095[1] = 0.0;
   out_9119506009058905095[2] = 0.0;
   out_9119506009058905095[3] = 0.0;
   out_9119506009058905095[4] = 0.0;
   out_9119506009058905095[5] = 0.0;
   out_9119506009058905095[6] = 0.0;
   out_9119506009058905095[7] = 0.0;
   out_9119506009058905095[8] = 0.0;
   out_9119506009058905095[9] = 0.0;
   out_9119506009058905095[10] = 0.0;
   out_9119506009058905095[11] = 0.0;
   out_9119506009058905095[12] = 0.0;
   out_9119506009058905095[13] = 0.0;
   out_9119506009058905095[14] = 0.0;
   out_9119506009058905095[15] = 0.0;
   out_9119506009058905095[16] = 0.0;
   out_9119506009058905095[17] = 0.0;
   out_9119506009058905095[18] = 0.0;
   out_9119506009058905095[19] = 1.0;
   out_9119506009058905095[20] = 0.0;
   out_9119506009058905095[21] = 0.0;
   out_9119506009058905095[22] = 0.0;
   out_9119506009058905095[23] = 0.0;
   out_9119506009058905095[24] = 0.0;
   out_9119506009058905095[25] = 0.0;
   out_9119506009058905095[26] = 0.0;
   out_9119506009058905095[27] = 0.0;
   out_9119506009058905095[28] = 0.0;
   out_9119506009058905095[29] = 0.0;
   out_9119506009058905095[30] = 0.0;
   out_9119506009058905095[31] = 0.0;
   out_9119506009058905095[32] = 0.0;
   out_9119506009058905095[33] = 0.0;
   out_9119506009058905095[34] = 0.0;
   out_9119506009058905095[35] = 0.0;
   out_9119506009058905095[36] = 0.0;
   out_9119506009058905095[37] = 0.0;
   out_9119506009058905095[38] = 1.0;
   out_9119506009058905095[39] = 0.0;
   out_9119506009058905095[40] = 0.0;
   out_9119506009058905095[41] = 0.0;
   out_9119506009058905095[42] = 0.0;
   out_9119506009058905095[43] = 0.0;
   out_9119506009058905095[44] = 0.0;
   out_9119506009058905095[45] = 0.0;
   out_9119506009058905095[46] = 0.0;
   out_9119506009058905095[47] = 0.0;
   out_9119506009058905095[48] = 0.0;
   out_9119506009058905095[49] = 0.0;
   out_9119506009058905095[50] = 0.0;
   out_9119506009058905095[51] = 0.0;
   out_9119506009058905095[52] = 0.0;
   out_9119506009058905095[53] = 0.0;
   out_9119506009058905095[54] = 0.0;
   out_9119506009058905095[55] = 0.0;
   out_9119506009058905095[56] = 0.0;
   out_9119506009058905095[57] = 1.0;
   out_9119506009058905095[58] = 0.0;
   out_9119506009058905095[59] = 0.0;
   out_9119506009058905095[60] = 0.0;
   out_9119506009058905095[61] = 0.0;
   out_9119506009058905095[62] = 0.0;
   out_9119506009058905095[63] = 0.0;
   out_9119506009058905095[64] = 0.0;
   out_9119506009058905095[65] = 0.0;
   out_9119506009058905095[66] = 0.0;
   out_9119506009058905095[67] = 0.0;
   out_9119506009058905095[68] = 0.0;
   out_9119506009058905095[69] = 0.0;
   out_9119506009058905095[70] = 0.0;
   out_9119506009058905095[71] = 0.0;
   out_9119506009058905095[72] = 0.0;
   out_9119506009058905095[73] = 0.0;
   out_9119506009058905095[74] = 0.0;
   out_9119506009058905095[75] = 0.0;
   out_9119506009058905095[76] = 1.0;
   out_9119506009058905095[77] = 0.0;
   out_9119506009058905095[78] = 0.0;
   out_9119506009058905095[79] = 0.0;
   out_9119506009058905095[80] = 0.0;
   out_9119506009058905095[81] = 0.0;
   out_9119506009058905095[82] = 0.0;
   out_9119506009058905095[83] = 0.0;
   out_9119506009058905095[84] = 0.0;
   out_9119506009058905095[85] = 0.0;
   out_9119506009058905095[86] = 0.0;
   out_9119506009058905095[87] = 0.0;
   out_9119506009058905095[88] = 0.0;
   out_9119506009058905095[89] = 0.0;
   out_9119506009058905095[90] = 0.0;
   out_9119506009058905095[91] = 0.0;
   out_9119506009058905095[92] = 0.0;
   out_9119506009058905095[93] = 0.0;
   out_9119506009058905095[94] = 0.0;
   out_9119506009058905095[95] = 1.0;
   out_9119506009058905095[96] = 0.0;
   out_9119506009058905095[97] = 0.0;
   out_9119506009058905095[98] = 0.0;
   out_9119506009058905095[99] = 0.0;
   out_9119506009058905095[100] = 0.0;
   out_9119506009058905095[101] = 0.0;
   out_9119506009058905095[102] = 0.0;
   out_9119506009058905095[103] = 0.0;
   out_9119506009058905095[104] = 0.0;
   out_9119506009058905095[105] = 0.0;
   out_9119506009058905095[106] = 0.0;
   out_9119506009058905095[107] = 0.0;
   out_9119506009058905095[108] = 0.0;
   out_9119506009058905095[109] = 0.0;
   out_9119506009058905095[110] = 0.0;
   out_9119506009058905095[111] = 0.0;
   out_9119506009058905095[112] = 0.0;
   out_9119506009058905095[113] = 0.0;
   out_9119506009058905095[114] = 1.0;
   out_9119506009058905095[115] = 0.0;
   out_9119506009058905095[116] = 0.0;
   out_9119506009058905095[117] = 0.0;
   out_9119506009058905095[118] = 0.0;
   out_9119506009058905095[119] = 0.0;
   out_9119506009058905095[120] = 0.0;
   out_9119506009058905095[121] = 0.0;
   out_9119506009058905095[122] = 0.0;
   out_9119506009058905095[123] = 0.0;
   out_9119506009058905095[124] = 0.0;
   out_9119506009058905095[125] = 0.0;
   out_9119506009058905095[126] = 0.0;
   out_9119506009058905095[127] = 0.0;
   out_9119506009058905095[128] = 0.0;
   out_9119506009058905095[129] = 0.0;
   out_9119506009058905095[130] = 0.0;
   out_9119506009058905095[131] = 0.0;
   out_9119506009058905095[132] = 0.0;
   out_9119506009058905095[133] = 1.0;
   out_9119506009058905095[134] = 0.0;
   out_9119506009058905095[135] = 0.0;
   out_9119506009058905095[136] = 0.0;
   out_9119506009058905095[137] = 0.0;
   out_9119506009058905095[138] = 0.0;
   out_9119506009058905095[139] = 0.0;
   out_9119506009058905095[140] = 0.0;
   out_9119506009058905095[141] = 0.0;
   out_9119506009058905095[142] = 0.0;
   out_9119506009058905095[143] = 0.0;
   out_9119506009058905095[144] = 0.0;
   out_9119506009058905095[145] = 0.0;
   out_9119506009058905095[146] = 0.0;
   out_9119506009058905095[147] = 0.0;
   out_9119506009058905095[148] = 0.0;
   out_9119506009058905095[149] = 0.0;
   out_9119506009058905095[150] = 0.0;
   out_9119506009058905095[151] = 0.0;
   out_9119506009058905095[152] = 1.0;
   out_9119506009058905095[153] = 0.0;
   out_9119506009058905095[154] = 0.0;
   out_9119506009058905095[155] = 0.0;
   out_9119506009058905095[156] = 0.0;
   out_9119506009058905095[157] = 0.0;
   out_9119506009058905095[158] = 0.0;
   out_9119506009058905095[159] = 0.0;
   out_9119506009058905095[160] = 0.0;
   out_9119506009058905095[161] = 0.0;
   out_9119506009058905095[162] = 0.0;
   out_9119506009058905095[163] = 0.0;
   out_9119506009058905095[164] = 0.0;
   out_9119506009058905095[165] = 0.0;
   out_9119506009058905095[166] = 0.0;
   out_9119506009058905095[167] = 0.0;
   out_9119506009058905095[168] = 0.0;
   out_9119506009058905095[169] = 0.0;
   out_9119506009058905095[170] = 0.0;
   out_9119506009058905095[171] = 1.0;
   out_9119506009058905095[172] = 0.0;
   out_9119506009058905095[173] = 0.0;
   out_9119506009058905095[174] = 0.0;
   out_9119506009058905095[175] = 0.0;
   out_9119506009058905095[176] = 0.0;
   out_9119506009058905095[177] = 0.0;
   out_9119506009058905095[178] = 0.0;
   out_9119506009058905095[179] = 0.0;
   out_9119506009058905095[180] = 0.0;
   out_9119506009058905095[181] = 0.0;
   out_9119506009058905095[182] = 0.0;
   out_9119506009058905095[183] = 0.0;
   out_9119506009058905095[184] = 0.0;
   out_9119506009058905095[185] = 0.0;
   out_9119506009058905095[186] = 0.0;
   out_9119506009058905095[187] = 0.0;
   out_9119506009058905095[188] = 0.0;
   out_9119506009058905095[189] = 0.0;
   out_9119506009058905095[190] = 1.0;
   out_9119506009058905095[191] = 0.0;
   out_9119506009058905095[192] = 0.0;
   out_9119506009058905095[193] = 0.0;
   out_9119506009058905095[194] = 0.0;
   out_9119506009058905095[195] = 0.0;
   out_9119506009058905095[196] = 0.0;
   out_9119506009058905095[197] = 0.0;
   out_9119506009058905095[198] = 0.0;
   out_9119506009058905095[199] = 0.0;
   out_9119506009058905095[200] = 0.0;
   out_9119506009058905095[201] = 0.0;
   out_9119506009058905095[202] = 0.0;
   out_9119506009058905095[203] = 0.0;
   out_9119506009058905095[204] = 0.0;
   out_9119506009058905095[205] = 0.0;
   out_9119506009058905095[206] = 0.0;
   out_9119506009058905095[207] = 0.0;
   out_9119506009058905095[208] = 0.0;
   out_9119506009058905095[209] = 1.0;
   out_9119506009058905095[210] = 0.0;
   out_9119506009058905095[211] = 0.0;
   out_9119506009058905095[212] = 0.0;
   out_9119506009058905095[213] = 0.0;
   out_9119506009058905095[214] = 0.0;
   out_9119506009058905095[215] = 0.0;
   out_9119506009058905095[216] = 0.0;
   out_9119506009058905095[217] = 0.0;
   out_9119506009058905095[218] = 0.0;
   out_9119506009058905095[219] = 0.0;
   out_9119506009058905095[220] = 0.0;
   out_9119506009058905095[221] = 0.0;
   out_9119506009058905095[222] = 0.0;
   out_9119506009058905095[223] = 0.0;
   out_9119506009058905095[224] = 0.0;
   out_9119506009058905095[225] = 0.0;
   out_9119506009058905095[226] = 0.0;
   out_9119506009058905095[227] = 0.0;
   out_9119506009058905095[228] = 1.0;
   out_9119506009058905095[229] = 0.0;
   out_9119506009058905095[230] = 0.0;
   out_9119506009058905095[231] = 0.0;
   out_9119506009058905095[232] = 0.0;
   out_9119506009058905095[233] = 0.0;
   out_9119506009058905095[234] = 0.0;
   out_9119506009058905095[235] = 0.0;
   out_9119506009058905095[236] = 0.0;
   out_9119506009058905095[237] = 0.0;
   out_9119506009058905095[238] = 0.0;
   out_9119506009058905095[239] = 0.0;
   out_9119506009058905095[240] = 0.0;
   out_9119506009058905095[241] = 0.0;
   out_9119506009058905095[242] = 0.0;
   out_9119506009058905095[243] = 0.0;
   out_9119506009058905095[244] = 0.0;
   out_9119506009058905095[245] = 0.0;
   out_9119506009058905095[246] = 0.0;
   out_9119506009058905095[247] = 1.0;
   out_9119506009058905095[248] = 0.0;
   out_9119506009058905095[249] = 0.0;
   out_9119506009058905095[250] = 0.0;
   out_9119506009058905095[251] = 0.0;
   out_9119506009058905095[252] = 0.0;
   out_9119506009058905095[253] = 0.0;
   out_9119506009058905095[254] = 0.0;
   out_9119506009058905095[255] = 0.0;
   out_9119506009058905095[256] = 0.0;
   out_9119506009058905095[257] = 0.0;
   out_9119506009058905095[258] = 0.0;
   out_9119506009058905095[259] = 0.0;
   out_9119506009058905095[260] = 0.0;
   out_9119506009058905095[261] = 0.0;
   out_9119506009058905095[262] = 0.0;
   out_9119506009058905095[263] = 0.0;
   out_9119506009058905095[264] = 0.0;
   out_9119506009058905095[265] = 0.0;
   out_9119506009058905095[266] = 1.0;
   out_9119506009058905095[267] = 0.0;
   out_9119506009058905095[268] = 0.0;
   out_9119506009058905095[269] = 0.0;
   out_9119506009058905095[270] = 0.0;
   out_9119506009058905095[271] = 0.0;
   out_9119506009058905095[272] = 0.0;
   out_9119506009058905095[273] = 0.0;
   out_9119506009058905095[274] = 0.0;
   out_9119506009058905095[275] = 0.0;
   out_9119506009058905095[276] = 0.0;
   out_9119506009058905095[277] = 0.0;
   out_9119506009058905095[278] = 0.0;
   out_9119506009058905095[279] = 0.0;
   out_9119506009058905095[280] = 0.0;
   out_9119506009058905095[281] = 0.0;
   out_9119506009058905095[282] = 0.0;
   out_9119506009058905095[283] = 0.0;
   out_9119506009058905095[284] = 0.0;
   out_9119506009058905095[285] = 1.0;
   out_9119506009058905095[286] = 0.0;
   out_9119506009058905095[287] = 0.0;
   out_9119506009058905095[288] = 0.0;
   out_9119506009058905095[289] = 0.0;
   out_9119506009058905095[290] = 0.0;
   out_9119506009058905095[291] = 0.0;
   out_9119506009058905095[292] = 0.0;
   out_9119506009058905095[293] = 0.0;
   out_9119506009058905095[294] = 0.0;
   out_9119506009058905095[295] = 0.0;
   out_9119506009058905095[296] = 0.0;
   out_9119506009058905095[297] = 0.0;
   out_9119506009058905095[298] = 0.0;
   out_9119506009058905095[299] = 0.0;
   out_9119506009058905095[300] = 0.0;
   out_9119506009058905095[301] = 0.0;
   out_9119506009058905095[302] = 0.0;
   out_9119506009058905095[303] = 0.0;
   out_9119506009058905095[304] = 1.0;
   out_9119506009058905095[305] = 0.0;
   out_9119506009058905095[306] = 0.0;
   out_9119506009058905095[307] = 0.0;
   out_9119506009058905095[308] = 0.0;
   out_9119506009058905095[309] = 0.0;
   out_9119506009058905095[310] = 0.0;
   out_9119506009058905095[311] = 0.0;
   out_9119506009058905095[312] = 0.0;
   out_9119506009058905095[313] = 0.0;
   out_9119506009058905095[314] = 0.0;
   out_9119506009058905095[315] = 0.0;
   out_9119506009058905095[316] = 0.0;
   out_9119506009058905095[317] = 0.0;
   out_9119506009058905095[318] = 0.0;
   out_9119506009058905095[319] = 0.0;
   out_9119506009058905095[320] = 0.0;
   out_9119506009058905095[321] = 0.0;
   out_9119506009058905095[322] = 0.0;
   out_9119506009058905095[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2299314545460828252) {
   out_2299314545460828252[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2299314545460828252[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2299314545460828252[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2299314545460828252[3] = dt*state[12] + state[3];
   out_2299314545460828252[4] = dt*state[13] + state[4];
   out_2299314545460828252[5] = dt*state[14] + state[5];
   out_2299314545460828252[6] = state[6];
   out_2299314545460828252[7] = state[7];
   out_2299314545460828252[8] = state[8];
   out_2299314545460828252[9] = state[9];
   out_2299314545460828252[10] = state[10];
   out_2299314545460828252[11] = state[11];
   out_2299314545460828252[12] = state[12];
   out_2299314545460828252[13] = state[13];
   out_2299314545460828252[14] = state[14];
   out_2299314545460828252[15] = state[15];
   out_2299314545460828252[16] = state[16];
   out_2299314545460828252[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1733031574991507381) {
   out_1733031574991507381[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1733031574991507381[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1733031574991507381[2] = 0;
   out_1733031574991507381[3] = 0;
   out_1733031574991507381[4] = 0;
   out_1733031574991507381[5] = 0;
   out_1733031574991507381[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1733031574991507381[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1733031574991507381[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1733031574991507381[9] = 0;
   out_1733031574991507381[10] = 0;
   out_1733031574991507381[11] = 0;
   out_1733031574991507381[12] = 0;
   out_1733031574991507381[13] = 0;
   out_1733031574991507381[14] = 0;
   out_1733031574991507381[15] = 0;
   out_1733031574991507381[16] = 0;
   out_1733031574991507381[17] = 0;
   out_1733031574991507381[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1733031574991507381[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1733031574991507381[20] = 0;
   out_1733031574991507381[21] = 0;
   out_1733031574991507381[22] = 0;
   out_1733031574991507381[23] = 0;
   out_1733031574991507381[24] = 0;
   out_1733031574991507381[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1733031574991507381[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1733031574991507381[27] = 0;
   out_1733031574991507381[28] = 0;
   out_1733031574991507381[29] = 0;
   out_1733031574991507381[30] = 0;
   out_1733031574991507381[31] = 0;
   out_1733031574991507381[32] = 0;
   out_1733031574991507381[33] = 0;
   out_1733031574991507381[34] = 0;
   out_1733031574991507381[35] = 0;
   out_1733031574991507381[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1733031574991507381[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1733031574991507381[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1733031574991507381[39] = 0;
   out_1733031574991507381[40] = 0;
   out_1733031574991507381[41] = 0;
   out_1733031574991507381[42] = 0;
   out_1733031574991507381[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1733031574991507381[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1733031574991507381[45] = 0;
   out_1733031574991507381[46] = 0;
   out_1733031574991507381[47] = 0;
   out_1733031574991507381[48] = 0;
   out_1733031574991507381[49] = 0;
   out_1733031574991507381[50] = 0;
   out_1733031574991507381[51] = 0;
   out_1733031574991507381[52] = 0;
   out_1733031574991507381[53] = 0;
   out_1733031574991507381[54] = 0;
   out_1733031574991507381[55] = 0;
   out_1733031574991507381[56] = 0;
   out_1733031574991507381[57] = 1;
   out_1733031574991507381[58] = 0;
   out_1733031574991507381[59] = 0;
   out_1733031574991507381[60] = 0;
   out_1733031574991507381[61] = 0;
   out_1733031574991507381[62] = 0;
   out_1733031574991507381[63] = 0;
   out_1733031574991507381[64] = 0;
   out_1733031574991507381[65] = 0;
   out_1733031574991507381[66] = dt;
   out_1733031574991507381[67] = 0;
   out_1733031574991507381[68] = 0;
   out_1733031574991507381[69] = 0;
   out_1733031574991507381[70] = 0;
   out_1733031574991507381[71] = 0;
   out_1733031574991507381[72] = 0;
   out_1733031574991507381[73] = 0;
   out_1733031574991507381[74] = 0;
   out_1733031574991507381[75] = 0;
   out_1733031574991507381[76] = 1;
   out_1733031574991507381[77] = 0;
   out_1733031574991507381[78] = 0;
   out_1733031574991507381[79] = 0;
   out_1733031574991507381[80] = 0;
   out_1733031574991507381[81] = 0;
   out_1733031574991507381[82] = 0;
   out_1733031574991507381[83] = 0;
   out_1733031574991507381[84] = 0;
   out_1733031574991507381[85] = dt;
   out_1733031574991507381[86] = 0;
   out_1733031574991507381[87] = 0;
   out_1733031574991507381[88] = 0;
   out_1733031574991507381[89] = 0;
   out_1733031574991507381[90] = 0;
   out_1733031574991507381[91] = 0;
   out_1733031574991507381[92] = 0;
   out_1733031574991507381[93] = 0;
   out_1733031574991507381[94] = 0;
   out_1733031574991507381[95] = 1;
   out_1733031574991507381[96] = 0;
   out_1733031574991507381[97] = 0;
   out_1733031574991507381[98] = 0;
   out_1733031574991507381[99] = 0;
   out_1733031574991507381[100] = 0;
   out_1733031574991507381[101] = 0;
   out_1733031574991507381[102] = 0;
   out_1733031574991507381[103] = 0;
   out_1733031574991507381[104] = dt;
   out_1733031574991507381[105] = 0;
   out_1733031574991507381[106] = 0;
   out_1733031574991507381[107] = 0;
   out_1733031574991507381[108] = 0;
   out_1733031574991507381[109] = 0;
   out_1733031574991507381[110] = 0;
   out_1733031574991507381[111] = 0;
   out_1733031574991507381[112] = 0;
   out_1733031574991507381[113] = 0;
   out_1733031574991507381[114] = 1;
   out_1733031574991507381[115] = 0;
   out_1733031574991507381[116] = 0;
   out_1733031574991507381[117] = 0;
   out_1733031574991507381[118] = 0;
   out_1733031574991507381[119] = 0;
   out_1733031574991507381[120] = 0;
   out_1733031574991507381[121] = 0;
   out_1733031574991507381[122] = 0;
   out_1733031574991507381[123] = 0;
   out_1733031574991507381[124] = 0;
   out_1733031574991507381[125] = 0;
   out_1733031574991507381[126] = 0;
   out_1733031574991507381[127] = 0;
   out_1733031574991507381[128] = 0;
   out_1733031574991507381[129] = 0;
   out_1733031574991507381[130] = 0;
   out_1733031574991507381[131] = 0;
   out_1733031574991507381[132] = 0;
   out_1733031574991507381[133] = 1;
   out_1733031574991507381[134] = 0;
   out_1733031574991507381[135] = 0;
   out_1733031574991507381[136] = 0;
   out_1733031574991507381[137] = 0;
   out_1733031574991507381[138] = 0;
   out_1733031574991507381[139] = 0;
   out_1733031574991507381[140] = 0;
   out_1733031574991507381[141] = 0;
   out_1733031574991507381[142] = 0;
   out_1733031574991507381[143] = 0;
   out_1733031574991507381[144] = 0;
   out_1733031574991507381[145] = 0;
   out_1733031574991507381[146] = 0;
   out_1733031574991507381[147] = 0;
   out_1733031574991507381[148] = 0;
   out_1733031574991507381[149] = 0;
   out_1733031574991507381[150] = 0;
   out_1733031574991507381[151] = 0;
   out_1733031574991507381[152] = 1;
   out_1733031574991507381[153] = 0;
   out_1733031574991507381[154] = 0;
   out_1733031574991507381[155] = 0;
   out_1733031574991507381[156] = 0;
   out_1733031574991507381[157] = 0;
   out_1733031574991507381[158] = 0;
   out_1733031574991507381[159] = 0;
   out_1733031574991507381[160] = 0;
   out_1733031574991507381[161] = 0;
   out_1733031574991507381[162] = 0;
   out_1733031574991507381[163] = 0;
   out_1733031574991507381[164] = 0;
   out_1733031574991507381[165] = 0;
   out_1733031574991507381[166] = 0;
   out_1733031574991507381[167] = 0;
   out_1733031574991507381[168] = 0;
   out_1733031574991507381[169] = 0;
   out_1733031574991507381[170] = 0;
   out_1733031574991507381[171] = 1;
   out_1733031574991507381[172] = 0;
   out_1733031574991507381[173] = 0;
   out_1733031574991507381[174] = 0;
   out_1733031574991507381[175] = 0;
   out_1733031574991507381[176] = 0;
   out_1733031574991507381[177] = 0;
   out_1733031574991507381[178] = 0;
   out_1733031574991507381[179] = 0;
   out_1733031574991507381[180] = 0;
   out_1733031574991507381[181] = 0;
   out_1733031574991507381[182] = 0;
   out_1733031574991507381[183] = 0;
   out_1733031574991507381[184] = 0;
   out_1733031574991507381[185] = 0;
   out_1733031574991507381[186] = 0;
   out_1733031574991507381[187] = 0;
   out_1733031574991507381[188] = 0;
   out_1733031574991507381[189] = 0;
   out_1733031574991507381[190] = 1;
   out_1733031574991507381[191] = 0;
   out_1733031574991507381[192] = 0;
   out_1733031574991507381[193] = 0;
   out_1733031574991507381[194] = 0;
   out_1733031574991507381[195] = 0;
   out_1733031574991507381[196] = 0;
   out_1733031574991507381[197] = 0;
   out_1733031574991507381[198] = 0;
   out_1733031574991507381[199] = 0;
   out_1733031574991507381[200] = 0;
   out_1733031574991507381[201] = 0;
   out_1733031574991507381[202] = 0;
   out_1733031574991507381[203] = 0;
   out_1733031574991507381[204] = 0;
   out_1733031574991507381[205] = 0;
   out_1733031574991507381[206] = 0;
   out_1733031574991507381[207] = 0;
   out_1733031574991507381[208] = 0;
   out_1733031574991507381[209] = 1;
   out_1733031574991507381[210] = 0;
   out_1733031574991507381[211] = 0;
   out_1733031574991507381[212] = 0;
   out_1733031574991507381[213] = 0;
   out_1733031574991507381[214] = 0;
   out_1733031574991507381[215] = 0;
   out_1733031574991507381[216] = 0;
   out_1733031574991507381[217] = 0;
   out_1733031574991507381[218] = 0;
   out_1733031574991507381[219] = 0;
   out_1733031574991507381[220] = 0;
   out_1733031574991507381[221] = 0;
   out_1733031574991507381[222] = 0;
   out_1733031574991507381[223] = 0;
   out_1733031574991507381[224] = 0;
   out_1733031574991507381[225] = 0;
   out_1733031574991507381[226] = 0;
   out_1733031574991507381[227] = 0;
   out_1733031574991507381[228] = 1;
   out_1733031574991507381[229] = 0;
   out_1733031574991507381[230] = 0;
   out_1733031574991507381[231] = 0;
   out_1733031574991507381[232] = 0;
   out_1733031574991507381[233] = 0;
   out_1733031574991507381[234] = 0;
   out_1733031574991507381[235] = 0;
   out_1733031574991507381[236] = 0;
   out_1733031574991507381[237] = 0;
   out_1733031574991507381[238] = 0;
   out_1733031574991507381[239] = 0;
   out_1733031574991507381[240] = 0;
   out_1733031574991507381[241] = 0;
   out_1733031574991507381[242] = 0;
   out_1733031574991507381[243] = 0;
   out_1733031574991507381[244] = 0;
   out_1733031574991507381[245] = 0;
   out_1733031574991507381[246] = 0;
   out_1733031574991507381[247] = 1;
   out_1733031574991507381[248] = 0;
   out_1733031574991507381[249] = 0;
   out_1733031574991507381[250] = 0;
   out_1733031574991507381[251] = 0;
   out_1733031574991507381[252] = 0;
   out_1733031574991507381[253] = 0;
   out_1733031574991507381[254] = 0;
   out_1733031574991507381[255] = 0;
   out_1733031574991507381[256] = 0;
   out_1733031574991507381[257] = 0;
   out_1733031574991507381[258] = 0;
   out_1733031574991507381[259] = 0;
   out_1733031574991507381[260] = 0;
   out_1733031574991507381[261] = 0;
   out_1733031574991507381[262] = 0;
   out_1733031574991507381[263] = 0;
   out_1733031574991507381[264] = 0;
   out_1733031574991507381[265] = 0;
   out_1733031574991507381[266] = 1;
   out_1733031574991507381[267] = 0;
   out_1733031574991507381[268] = 0;
   out_1733031574991507381[269] = 0;
   out_1733031574991507381[270] = 0;
   out_1733031574991507381[271] = 0;
   out_1733031574991507381[272] = 0;
   out_1733031574991507381[273] = 0;
   out_1733031574991507381[274] = 0;
   out_1733031574991507381[275] = 0;
   out_1733031574991507381[276] = 0;
   out_1733031574991507381[277] = 0;
   out_1733031574991507381[278] = 0;
   out_1733031574991507381[279] = 0;
   out_1733031574991507381[280] = 0;
   out_1733031574991507381[281] = 0;
   out_1733031574991507381[282] = 0;
   out_1733031574991507381[283] = 0;
   out_1733031574991507381[284] = 0;
   out_1733031574991507381[285] = 1;
   out_1733031574991507381[286] = 0;
   out_1733031574991507381[287] = 0;
   out_1733031574991507381[288] = 0;
   out_1733031574991507381[289] = 0;
   out_1733031574991507381[290] = 0;
   out_1733031574991507381[291] = 0;
   out_1733031574991507381[292] = 0;
   out_1733031574991507381[293] = 0;
   out_1733031574991507381[294] = 0;
   out_1733031574991507381[295] = 0;
   out_1733031574991507381[296] = 0;
   out_1733031574991507381[297] = 0;
   out_1733031574991507381[298] = 0;
   out_1733031574991507381[299] = 0;
   out_1733031574991507381[300] = 0;
   out_1733031574991507381[301] = 0;
   out_1733031574991507381[302] = 0;
   out_1733031574991507381[303] = 0;
   out_1733031574991507381[304] = 1;
   out_1733031574991507381[305] = 0;
   out_1733031574991507381[306] = 0;
   out_1733031574991507381[307] = 0;
   out_1733031574991507381[308] = 0;
   out_1733031574991507381[309] = 0;
   out_1733031574991507381[310] = 0;
   out_1733031574991507381[311] = 0;
   out_1733031574991507381[312] = 0;
   out_1733031574991507381[313] = 0;
   out_1733031574991507381[314] = 0;
   out_1733031574991507381[315] = 0;
   out_1733031574991507381[316] = 0;
   out_1733031574991507381[317] = 0;
   out_1733031574991507381[318] = 0;
   out_1733031574991507381[319] = 0;
   out_1733031574991507381[320] = 0;
   out_1733031574991507381[321] = 0;
   out_1733031574991507381[322] = 0;
   out_1733031574991507381[323] = 1;
}
void h_4(double *state, double *unused, double *out_6497617231031009672) {
   out_6497617231031009672[0] = state[6] + state[9];
   out_6497617231031009672[1] = state[7] + state[10];
   out_6497617231031009672[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6319617030375480085) {
   out_6319617030375480085[0] = 0;
   out_6319617030375480085[1] = 0;
   out_6319617030375480085[2] = 0;
   out_6319617030375480085[3] = 0;
   out_6319617030375480085[4] = 0;
   out_6319617030375480085[5] = 0;
   out_6319617030375480085[6] = 1;
   out_6319617030375480085[7] = 0;
   out_6319617030375480085[8] = 0;
   out_6319617030375480085[9] = 1;
   out_6319617030375480085[10] = 0;
   out_6319617030375480085[11] = 0;
   out_6319617030375480085[12] = 0;
   out_6319617030375480085[13] = 0;
   out_6319617030375480085[14] = 0;
   out_6319617030375480085[15] = 0;
   out_6319617030375480085[16] = 0;
   out_6319617030375480085[17] = 0;
   out_6319617030375480085[18] = 0;
   out_6319617030375480085[19] = 0;
   out_6319617030375480085[20] = 0;
   out_6319617030375480085[21] = 0;
   out_6319617030375480085[22] = 0;
   out_6319617030375480085[23] = 0;
   out_6319617030375480085[24] = 0;
   out_6319617030375480085[25] = 1;
   out_6319617030375480085[26] = 0;
   out_6319617030375480085[27] = 0;
   out_6319617030375480085[28] = 1;
   out_6319617030375480085[29] = 0;
   out_6319617030375480085[30] = 0;
   out_6319617030375480085[31] = 0;
   out_6319617030375480085[32] = 0;
   out_6319617030375480085[33] = 0;
   out_6319617030375480085[34] = 0;
   out_6319617030375480085[35] = 0;
   out_6319617030375480085[36] = 0;
   out_6319617030375480085[37] = 0;
   out_6319617030375480085[38] = 0;
   out_6319617030375480085[39] = 0;
   out_6319617030375480085[40] = 0;
   out_6319617030375480085[41] = 0;
   out_6319617030375480085[42] = 0;
   out_6319617030375480085[43] = 0;
   out_6319617030375480085[44] = 1;
   out_6319617030375480085[45] = 0;
   out_6319617030375480085[46] = 0;
   out_6319617030375480085[47] = 1;
   out_6319617030375480085[48] = 0;
   out_6319617030375480085[49] = 0;
   out_6319617030375480085[50] = 0;
   out_6319617030375480085[51] = 0;
   out_6319617030375480085[52] = 0;
   out_6319617030375480085[53] = 0;
}
void h_10(double *state, double *unused, double *out_7039697979854687836) {
   out_7039697979854687836[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7039697979854687836[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7039697979854687836[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_590878536969366591) {
   out_590878536969366591[0] = 0;
   out_590878536969366591[1] = 9.8100000000000005*cos(state[1]);
   out_590878536969366591[2] = 0;
   out_590878536969366591[3] = 0;
   out_590878536969366591[4] = -state[8];
   out_590878536969366591[5] = state[7];
   out_590878536969366591[6] = 0;
   out_590878536969366591[7] = state[5];
   out_590878536969366591[8] = -state[4];
   out_590878536969366591[9] = 0;
   out_590878536969366591[10] = 0;
   out_590878536969366591[11] = 0;
   out_590878536969366591[12] = 1;
   out_590878536969366591[13] = 0;
   out_590878536969366591[14] = 0;
   out_590878536969366591[15] = 1;
   out_590878536969366591[16] = 0;
   out_590878536969366591[17] = 0;
   out_590878536969366591[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_590878536969366591[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_590878536969366591[20] = 0;
   out_590878536969366591[21] = state[8];
   out_590878536969366591[22] = 0;
   out_590878536969366591[23] = -state[6];
   out_590878536969366591[24] = -state[5];
   out_590878536969366591[25] = 0;
   out_590878536969366591[26] = state[3];
   out_590878536969366591[27] = 0;
   out_590878536969366591[28] = 0;
   out_590878536969366591[29] = 0;
   out_590878536969366591[30] = 0;
   out_590878536969366591[31] = 1;
   out_590878536969366591[32] = 0;
   out_590878536969366591[33] = 0;
   out_590878536969366591[34] = 1;
   out_590878536969366591[35] = 0;
   out_590878536969366591[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_590878536969366591[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_590878536969366591[38] = 0;
   out_590878536969366591[39] = -state[7];
   out_590878536969366591[40] = state[6];
   out_590878536969366591[41] = 0;
   out_590878536969366591[42] = state[4];
   out_590878536969366591[43] = -state[3];
   out_590878536969366591[44] = 0;
   out_590878536969366591[45] = 0;
   out_590878536969366591[46] = 0;
   out_590878536969366591[47] = 0;
   out_590878536969366591[48] = 0;
   out_590878536969366591[49] = 0;
   out_590878536969366591[50] = 1;
   out_590878536969366591[51] = 0;
   out_590878536969366591[52] = 0;
   out_590878536969366591[53] = 1;
}
void h_13(double *state, double *unused, double *out_5128002508018824492) {
   out_5128002508018824492[0] = state[3];
   out_5128002508018824492[1] = state[4];
   out_5128002508018824492[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3107343205043147284) {
   out_3107343205043147284[0] = 0;
   out_3107343205043147284[1] = 0;
   out_3107343205043147284[2] = 0;
   out_3107343205043147284[3] = 1;
   out_3107343205043147284[4] = 0;
   out_3107343205043147284[5] = 0;
   out_3107343205043147284[6] = 0;
   out_3107343205043147284[7] = 0;
   out_3107343205043147284[8] = 0;
   out_3107343205043147284[9] = 0;
   out_3107343205043147284[10] = 0;
   out_3107343205043147284[11] = 0;
   out_3107343205043147284[12] = 0;
   out_3107343205043147284[13] = 0;
   out_3107343205043147284[14] = 0;
   out_3107343205043147284[15] = 0;
   out_3107343205043147284[16] = 0;
   out_3107343205043147284[17] = 0;
   out_3107343205043147284[18] = 0;
   out_3107343205043147284[19] = 0;
   out_3107343205043147284[20] = 0;
   out_3107343205043147284[21] = 0;
   out_3107343205043147284[22] = 1;
   out_3107343205043147284[23] = 0;
   out_3107343205043147284[24] = 0;
   out_3107343205043147284[25] = 0;
   out_3107343205043147284[26] = 0;
   out_3107343205043147284[27] = 0;
   out_3107343205043147284[28] = 0;
   out_3107343205043147284[29] = 0;
   out_3107343205043147284[30] = 0;
   out_3107343205043147284[31] = 0;
   out_3107343205043147284[32] = 0;
   out_3107343205043147284[33] = 0;
   out_3107343205043147284[34] = 0;
   out_3107343205043147284[35] = 0;
   out_3107343205043147284[36] = 0;
   out_3107343205043147284[37] = 0;
   out_3107343205043147284[38] = 0;
   out_3107343205043147284[39] = 0;
   out_3107343205043147284[40] = 0;
   out_3107343205043147284[41] = 1;
   out_3107343205043147284[42] = 0;
   out_3107343205043147284[43] = 0;
   out_3107343205043147284[44] = 0;
   out_3107343205043147284[45] = 0;
   out_3107343205043147284[46] = 0;
   out_3107343205043147284[47] = 0;
   out_3107343205043147284[48] = 0;
   out_3107343205043147284[49] = 0;
   out_3107343205043147284[50] = 0;
   out_3107343205043147284[51] = 0;
   out_3107343205043147284[52] = 0;
   out_3107343205043147284[53] = 0;
}
void h_14(double *state, double *unused, double *out_6010518412612493369) {
   out_6010518412612493369[0] = state[6];
   out_6010518412612493369[1] = state[7];
   out_6010518412612493369[2] = state[8];
}
void H_14(double *state, double *unused, double *out_9044338611038699235) {
   out_9044338611038699235[0] = 0;
   out_9044338611038699235[1] = 0;
   out_9044338611038699235[2] = 0;
   out_9044338611038699235[3] = 0;
   out_9044338611038699235[4] = 0;
   out_9044338611038699235[5] = 0;
   out_9044338611038699235[6] = 1;
   out_9044338611038699235[7] = 0;
   out_9044338611038699235[8] = 0;
   out_9044338611038699235[9] = 0;
   out_9044338611038699235[10] = 0;
   out_9044338611038699235[11] = 0;
   out_9044338611038699235[12] = 0;
   out_9044338611038699235[13] = 0;
   out_9044338611038699235[14] = 0;
   out_9044338611038699235[15] = 0;
   out_9044338611038699235[16] = 0;
   out_9044338611038699235[17] = 0;
   out_9044338611038699235[18] = 0;
   out_9044338611038699235[19] = 0;
   out_9044338611038699235[20] = 0;
   out_9044338611038699235[21] = 0;
   out_9044338611038699235[22] = 0;
   out_9044338611038699235[23] = 0;
   out_9044338611038699235[24] = 0;
   out_9044338611038699235[25] = 1;
   out_9044338611038699235[26] = 0;
   out_9044338611038699235[27] = 0;
   out_9044338611038699235[28] = 0;
   out_9044338611038699235[29] = 0;
   out_9044338611038699235[30] = 0;
   out_9044338611038699235[31] = 0;
   out_9044338611038699235[32] = 0;
   out_9044338611038699235[33] = 0;
   out_9044338611038699235[34] = 0;
   out_9044338611038699235[35] = 0;
   out_9044338611038699235[36] = 0;
   out_9044338611038699235[37] = 0;
   out_9044338611038699235[38] = 0;
   out_9044338611038699235[39] = 0;
   out_9044338611038699235[40] = 0;
   out_9044338611038699235[41] = 0;
   out_9044338611038699235[42] = 0;
   out_9044338611038699235[43] = 0;
   out_9044338611038699235[44] = 1;
   out_9044338611038699235[45] = 0;
   out_9044338611038699235[46] = 0;
   out_9044338611038699235[47] = 0;
   out_9044338611038699235[48] = 0;
   out_9044338611038699235[49] = 0;
   out_9044338611038699235[50] = 0;
   out_9044338611038699235[51] = 0;
   out_9044338611038699235[52] = 0;
   out_9044338611038699235[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2063992147343621786) {
  err_fun(nom_x, delta_x, out_2063992147343621786);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8755895648315935860) {
  inv_err_fun(nom_x, true_x, out_8755895648315935860);
}
void pose_H_mod_fun(double *state, double *out_9119506009058905095) {
  H_mod_fun(state, out_9119506009058905095);
}
void pose_f_fun(double *state, double dt, double *out_2299314545460828252) {
  f_fun(state,  dt, out_2299314545460828252);
}
void pose_F_fun(double *state, double dt, double *out_1733031574991507381) {
  F_fun(state,  dt, out_1733031574991507381);
}
void pose_h_4(double *state, double *unused, double *out_6497617231031009672) {
  h_4(state, unused, out_6497617231031009672);
}
void pose_H_4(double *state, double *unused, double *out_6319617030375480085) {
  H_4(state, unused, out_6319617030375480085);
}
void pose_h_10(double *state, double *unused, double *out_7039697979854687836) {
  h_10(state, unused, out_7039697979854687836);
}
void pose_H_10(double *state, double *unused, double *out_590878536969366591) {
  H_10(state, unused, out_590878536969366591);
}
void pose_h_13(double *state, double *unused, double *out_5128002508018824492) {
  h_13(state, unused, out_5128002508018824492);
}
void pose_H_13(double *state, double *unused, double *out_3107343205043147284) {
  H_13(state, unused, out_3107343205043147284);
}
void pose_h_14(double *state, double *unused, double *out_6010518412612493369) {
  h_14(state, unused, out_6010518412612493369);
}
void pose_H_14(double *state, double *unused, double *out_9044338611038699235) {
  H_14(state, unused, out_9044338611038699235);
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
