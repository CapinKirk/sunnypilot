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
void err_fun(double *nom_x, double *delta_x, double *out_902704809138907944) {
   out_902704809138907944[0] = delta_x[0] + nom_x[0];
   out_902704809138907944[1] = delta_x[1] + nom_x[1];
   out_902704809138907944[2] = delta_x[2] + nom_x[2];
   out_902704809138907944[3] = delta_x[3] + nom_x[3];
   out_902704809138907944[4] = delta_x[4] + nom_x[4];
   out_902704809138907944[5] = delta_x[5] + nom_x[5];
   out_902704809138907944[6] = delta_x[6] + nom_x[6];
   out_902704809138907944[7] = delta_x[7] + nom_x[7];
   out_902704809138907944[8] = delta_x[8] + nom_x[8];
   out_902704809138907944[9] = delta_x[9] + nom_x[9];
   out_902704809138907944[10] = delta_x[10] + nom_x[10];
   out_902704809138907944[11] = delta_x[11] + nom_x[11];
   out_902704809138907944[12] = delta_x[12] + nom_x[12];
   out_902704809138907944[13] = delta_x[13] + nom_x[13];
   out_902704809138907944[14] = delta_x[14] + nom_x[14];
   out_902704809138907944[15] = delta_x[15] + nom_x[15];
   out_902704809138907944[16] = delta_x[16] + nom_x[16];
   out_902704809138907944[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1884585609075614097) {
   out_1884585609075614097[0] = -nom_x[0] + true_x[0];
   out_1884585609075614097[1] = -nom_x[1] + true_x[1];
   out_1884585609075614097[2] = -nom_x[2] + true_x[2];
   out_1884585609075614097[3] = -nom_x[3] + true_x[3];
   out_1884585609075614097[4] = -nom_x[4] + true_x[4];
   out_1884585609075614097[5] = -nom_x[5] + true_x[5];
   out_1884585609075614097[6] = -nom_x[6] + true_x[6];
   out_1884585609075614097[7] = -nom_x[7] + true_x[7];
   out_1884585609075614097[8] = -nom_x[8] + true_x[8];
   out_1884585609075614097[9] = -nom_x[9] + true_x[9];
   out_1884585609075614097[10] = -nom_x[10] + true_x[10];
   out_1884585609075614097[11] = -nom_x[11] + true_x[11];
   out_1884585609075614097[12] = -nom_x[12] + true_x[12];
   out_1884585609075614097[13] = -nom_x[13] + true_x[13];
   out_1884585609075614097[14] = -nom_x[14] + true_x[14];
   out_1884585609075614097[15] = -nom_x[15] + true_x[15];
   out_1884585609075614097[16] = -nom_x[16] + true_x[16];
   out_1884585609075614097[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4337469236373317019) {
   out_4337469236373317019[0] = 1.0;
   out_4337469236373317019[1] = 0.0;
   out_4337469236373317019[2] = 0.0;
   out_4337469236373317019[3] = 0.0;
   out_4337469236373317019[4] = 0.0;
   out_4337469236373317019[5] = 0.0;
   out_4337469236373317019[6] = 0.0;
   out_4337469236373317019[7] = 0.0;
   out_4337469236373317019[8] = 0.0;
   out_4337469236373317019[9] = 0.0;
   out_4337469236373317019[10] = 0.0;
   out_4337469236373317019[11] = 0.0;
   out_4337469236373317019[12] = 0.0;
   out_4337469236373317019[13] = 0.0;
   out_4337469236373317019[14] = 0.0;
   out_4337469236373317019[15] = 0.0;
   out_4337469236373317019[16] = 0.0;
   out_4337469236373317019[17] = 0.0;
   out_4337469236373317019[18] = 0.0;
   out_4337469236373317019[19] = 1.0;
   out_4337469236373317019[20] = 0.0;
   out_4337469236373317019[21] = 0.0;
   out_4337469236373317019[22] = 0.0;
   out_4337469236373317019[23] = 0.0;
   out_4337469236373317019[24] = 0.0;
   out_4337469236373317019[25] = 0.0;
   out_4337469236373317019[26] = 0.0;
   out_4337469236373317019[27] = 0.0;
   out_4337469236373317019[28] = 0.0;
   out_4337469236373317019[29] = 0.0;
   out_4337469236373317019[30] = 0.0;
   out_4337469236373317019[31] = 0.0;
   out_4337469236373317019[32] = 0.0;
   out_4337469236373317019[33] = 0.0;
   out_4337469236373317019[34] = 0.0;
   out_4337469236373317019[35] = 0.0;
   out_4337469236373317019[36] = 0.0;
   out_4337469236373317019[37] = 0.0;
   out_4337469236373317019[38] = 1.0;
   out_4337469236373317019[39] = 0.0;
   out_4337469236373317019[40] = 0.0;
   out_4337469236373317019[41] = 0.0;
   out_4337469236373317019[42] = 0.0;
   out_4337469236373317019[43] = 0.0;
   out_4337469236373317019[44] = 0.0;
   out_4337469236373317019[45] = 0.0;
   out_4337469236373317019[46] = 0.0;
   out_4337469236373317019[47] = 0.0;
   out_4337469236373317019[48] = 0.0;
   out_4337469236373317019[49] = 0.0;
   out_4337469236373317019[50] = 0.0;
   out_4337469236373317019[51] = 0.0;
   out_4337469236373317019[52] = 0.0;
   out_4337469236373317019[53] = 0.0;
   out_4337469236373317019[54] = 0.0;
   out_4337469236373317019[55] = 0.0;
   out_4337469236373317019[56] = 0.0;
   out_4337469236373317019[57] = 1.0;
   out_4337469236373317019[58] = 0.0;
   out_4337469236373317019[59] = 0.0;
   out_4337469236373317019[60] = 0.0;
   out_4337469236373317019[61] = 0.0;
   out_4337469236373317019[62] = 0.0;
   out_4337469236373317019[63] = 0.0;
   out_4337469236373317019[64] = 0.0;
   out_4337469236373317019[65] = 0.0;
   out_4337469236373317019[66] = 0.0;
   out_4337469236373317019[67] = 0.0;
   out_4337469236373317019[68] = 0.0;
   out_4337469236373317019[69] = 0.0;
   out_4337469236373317019[70] = 0.0;
   out_4337469236373317019[71] = 0.0;
   out_4337469236373317019[72] = 0.0;
   out_4337469236373317019[73] = 0.0;
   out_4337469236373317019[74] = 0.0;
   out_4337469236373317019[75] = 0.0;
   out_4337469236373317019[76] = 1.0;
   out_4337469236373317019[77] = 0.0;
   out_4337469236373317019[78] = 0.0;
   out_4337469236373317019[79] = 0.0;
   out_4337469236373317019[80] = 0.0;
   out_4337469236373317019[81] = 0.0;
   out_4337469236373317019[82] = 0.0;
   out_4337469236373317019[83] = 0.0;
   out_4337469236373317019[84] = 0.0;
   out_4337469236373317019[85] = 0.0;
   out_4337469236373317019[86] = 0.0;
   out_4337469236373317019[87] = 0.0;
   out_4337469236373317019[88] = 0.0;
   out_4337469236373317019[89] = 0.0;
   out_4337469236373317019[90] = 0.0;
   out_4337469236373317019[91] = 0.0;
   out_4337469236373317019[92] = 0.0;
   out_4337469236373317019[93] = 0.0;
   out_4337469236373317019[94] = 0.0;
   out_4337469236373317019[95] = 1.0;
   out_4337469236373317019[96] = 0.0;
   out_4337469236373317019[97] = 0.0;
   out_4337469236373317019[98] = 0.0;
   out_4337469236373317019[99] = 0.0;
   out_4337469236373317019[100] = 0.0;
   out_4337469236373317019[101] = 0.0;
   out_4337469236373317019[102] = 0.0;
   out_4337469236373317019[103] = 0.0;
   out_4337469236373317019[104] = 0.0;
   out_4337469236373317019[105] = 0.0;
   out_4337469236373317019[106] = 0.0;
   out_4337469236373317019[107] = 0.0;
   out_4337469236373317019[108] = 0.0;
   out_4337469236373317019[109] = 0.0;
   out_4337469236373317019[110] = 0.0;
   out_4337469236373317019[111] = 0.0;
   out_4337469236373317019[112] = 0.0;
   out_4337469236373317019[113] = 0.0;
   out_4337469236373317019[114] = 1.0;
   out_4337469236373317019[115] = 0.0;
   out_4337469236373317019[116] = 0.0;
   out_4337469236373317019[117] = 0.0;
   out_4337469236373317019[118] = 0.0;
   out_4337469236373317019[119] = 0.0;
   out_4337469236373317019[120] = 0.0;
   out_4337469236373317019[121] = 0.0;
   out_4337469236373317019[122] = 0.0;
   out_4337469236373317019[123] = 0.0;
   out_4337469236373317019[124] = 0.0;
   out_4337469236373317019[125] = 0.0;
   out_4337469236373317019[126] = 0.0;
   out_4337469236373317019[127] = 0.0;
   out_4337469236373317019[128] = 0.0;
   out_4337469236373317019[129] = 0.0;
   out_4337469236373317019[130] = 0.0;
   out_4337469236373317019[131] = 0.0;
   out_4337469236373317019[132] = 0.0;
   out_4337469236373317019[133] = 1.0;
   out_4337469236373317019[134] = 0.0;
   out_4337469236373317019[135] = 0.0;
   out_4337469236373317019[136] = 0.0;
   out_4337469236373317019[137] = 0.0;
   out_4337469236373317019[138] = 0.0;
   out_4337469236373317019[139] = 0.0;
   out_4337469236373317019[140] = 0.0;
   out_4337469236373317019[141] = 0.0;
   out_4337469236373317019[142] = 0.0;
   out_4337469236373317019[143] = 0.0;
   out_4337469236373317019[144] = 0.0;
   out_4337469236373317019[145] = 0.0;
   out_4337469236373317019[146] = 0.0;
   out_4337469236373317019[147] = 0.0;
   out_4337469236373317019[148] = 0.0;
   out_4337469236373317019[149] = 0.0;
   out_4337469236373317019[150] = 0.0;
   out_4337469236373317019[151] = 0.0;
   out_4337469236373317019[152] = 1.0;
   out_4337469236373317019[153] = 0.0;
   out_4337469236373317019[154] = 0.0;
   out_4337469236373317019[155] = 0.0;
   out_4337469236373317019[156] = 0.0;
   out_4337469236373317019[157] = 0.0;
   out_4337469236373317019[158] = 0.0;
   out_4337469236373317019[159] = 0.0;
   out_4337469236373317019[160] = 0.0;
   out_4337469236373317019[161] = 0.0;
   out_4337469236373317019[162] = 0.0;
   out_4337469236373317019[163] = 0.0;
   out_4337469236373317019[164] = 0.0;
   out_4337469236373317019[165] = 0.0;
   out_4337469236373317019[166] = 0.0;
   out_4337469236373317019[167] = 0.0;
   out_4337469236373317019[168] = 0.0;
   out_4337469236373317019[169] = 0.0;
   out_4337469236373317019[170] = 0.0;
   out_4337469236373317019[171] = 1.0;
   out_4337469236373317019[172] = 0.0;
   out_4337469236373317019[173] = 0.0;
   out_4337469236373317019[174] = 0.0;
   out_4337469236373317019[175] = 0.0;
   out_4337469236373317019[176] = 0.0;
   out_4337469236373317019[177] = 0.0;
   out_4337469236373317019[178] = 0.0;
   out_4337469236373317019[179] = 0.0;
   out_4337469236373317019[180] = 0.0;
   out_4337469236373317019[181] = 0.0;
   out_4337469236373317019[182] = 0.0;
   out_4337469236373317019[183] = 0.0;
   out_4337469236373317019[184] = 0.0;
   out_4337469236373317019[185] = 0.0;
   out_4337469236373317019[186] = 0.0;
   out_4337469236373317019[187] = 0.0;
   out_4337469236373317019[188] = 0.0;
   out_4337469236373317019[189] = 0.0;
   out_4337469236373317019[190] = 1.0;
   out_4337469236373317019[191] = 0.0;
   out_4337469236373317019[192] = 0.0;
   out_4337469236373317019[193] = 0.0;
   out_4337469236373317019[194] = 0.0;
   out_4337469236373317019[195] = 0.0;
   out_4337469236373317019[196] = 0.0;
   out_4337469236373317019[197] = 0.0;
   out_4337469236373317019[198] = 0.0;
   out_4337469236373317019[199] = 0.0;
   out_4337469236373317019[200] = 0.0;
   out_4337469236373317019[201] = 0.0;
   out_4337469236373317019[202] = 0.0;
   out_4337469236373317019[203] = 0.0;
   out_4337469236373317019[204] = 0.0;
   out_4337469236373317019[205] = 0.0;
   out_4337469236373317019[206] = 0.0;
   out_4337469236373317019[207] = 0.0;
   out_4337469236373317019[208] = 0.0;
   out_4337469236373317019[209] = 1.0;
   out_4337469236373317019[210] = 0.0;
   out_4337469236373317019[211] = 0.0;
   out_4337469236373317019[212] = 0.0;
   out_4337469236373317019[213] = 0.0;
   out_4337469236373317019[214] = 0.0;
   out_4337469236373317019[215] = 0.0;
   out_4337469236373317019[216] = 0.0;
   out_4337469236373317019[217] = 0.0;
   out_4337469236373317019[218] = 0.0;
   out_4337469236373317019[219] = 0.0;
   out_4337469236373317019[220] = 0.0;
   out_4337469236373317019[221] = 0.0;
   out_4337469236373317019[222] = 0.0;
   out_4337469236373317019[223] = 0.0;
   out_4337469236373317019[224] = 0.0;
   out_4337469236373317019[225] = 0.0;
   out_4337469236373317019[226] = 0.0;
   out_4337469236373317019[227] = 0.0;
   out_4337469236373317019[228] = 1.0;
   out_4337469236373317019[229] = 0.0;
   out_4337469236373317019[230] = 0.0;
   out_4337469236373317019[231] = 0.0;
   out_4337469236373317019[232] = 0.0;
   out_4337469236373317019[233] = 0.0;
   out_4337469236373317019[234] = 0.0;
   out_4337469236373317019[235] = 0.0;
   out_4337469236373317019[236] = 0.0;
   out_4337469236373317019[237] = 0.0;
   out_4337469236373317019[238] = 0.0;
   out_4337469236373317019[239] = 0.0;
   out_4337469236373317019[240] = 0.0;
   out_4337469236373317019[241] = 0.0;
   out_4337469236373317019[242] = 0.0;
   out_4337469236373317019[243] = 0.0;
   out_4337469236373317019[244] = 0.0;
   out_4337469236373317019[245] = 0.0;
   out_4337469236373317019[246] = 0.0;
   out_4337469236373317019[247] = 1.0;
   out_4337469236373317019[248] = 0.0;
   out_4337469236373317019[249] = 0.0;
   out_4337469236373317019[250] = 0.0;
   out_4337469236373317019[251] = 0.0;
   out_4337469236373317019[252] = 0.0;
   out_4337469236373317019[253] = 0.0;
   out_4337469236373317019[254] = 0.0;
   out_4337469236373317019[255] = 0.0;
   out_4337469236373317019[256] = 0.0;
   out_4337469236373317019[257] = 0.0;
   out_4337469236373317019[258] = 0.0;
   out_4337469236373317019[259] = 0.0;
   out_4337469236373317019[260] = 0.0;
   out_4337469236373317019[261] = 0.0;
   out_4337469236373317019[262] = 0.0;
   out_4337469236373317019[263] = 0.0;
   out_4337469236373317019[264] = 0.0;
   out_4337469236373317019[265] = 0.0;
   out_4337469236373317019[266] = 1.0;
   out_4337469236373317019[267] = 0.0;
   out_4337469236373317019[268] = 0.0;
   out_4337469236373317019[269] = 0.0;
   out_4337469236373317019[270] = 0.0;
   out_4337469236373317019[271] = 0.0;
   out_4337469236373317019[272] = 0.0;
   out_4337469236373317019[273] = 0.0;
   out_4337469236373317019[274] = 0.0;
   out_4337469236373317019[275] = 0.0;
   out_4337469236373317019[276] = 0.0;
   out_4337469236373317019[277] = 0.0;
   out_4337469236373317019[278] = 0.0;
   out_4337469236373317019[279] = 0.0;
   out_4337469236373317019[280] = 0.0;
   out_4337469236373317019[281] = 0.0;
   out_4337469236373317019[282] = 0.0;
   out_4337469236373317019[283] = 0.0;
   out_4337469236373317019[284] = 0.0;
   out_4337469236373317019[285] = 1.0;
   out_4337469236373317019[286] = 0.0;
   out_4337469236373317019[287] = 0.0;
   out_4337469236373317019[288] = 0.0;
   out_4337469236373317019[289] = 0.0;
   out_4337469236373317019[290] = 0.0;
   out_4337469236373317019[291] = 0.0;
   out_4337469236373317019[292] = 0.0;
   out_4337469236373317019[293] = 0.0;
   out_4337469236373317019[294] = 0.0;
   out_4337469236373317019[295] = 0.0;
   out_4337469236373317019[296] = 0.0;
   out_4337469236373317019[297] = 0.0;
   out_4337469236373317019[298] = 0.0;
   out_4337469236373317019[299] = 0.0;
   out_4337469236373317019[300] = 0.0;
   out_4337469236373317019[301] = 0.0;
   out_4337469236373317019[302] = 0.0;
   out_4337469236373317019[303] = 0.0;
   out_4337469236373317019[304] = 1.0;
   out_4337469236373317019[305] = 0.0;
   out_4337469236373317019[306] = 0.0;
   out_4337469236373317019[307] = 0.0;
   out_4337469236373317019[308] = 0.0;
   out_4337469236373317019[309] = 0.0;
   out_4337469236373317019[310] = 0.0;
   out_4337469236373317019[311] = 0.0;
   out_4337469236373317019[312] = 0.0;
   out_4337469236373317019[313] = 0.0;
   out_4337469236373317019[314] = 0.0;
   out_4337469236373317019[315] = 0.0;
   out_4337469236373317019[316] = 0.0;
   out_4337469236373317019[317] = 0.0;
   out_4337469236373317019[318] = 0.0;
   out_4337469236373317019[319] = 0.0;
   out_4337469236373317019[320] = 0.0;
   out_4337469236373317019[321] = 0.0;
   out_4337469236373317019[322] = 0.0;
   out_4337469236373317019[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8334173169282629657) {
   out_8334173169282629657[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8334173169282629657[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8334173169282629657[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8334173169282629657[3] = dt*state[12] + state[3];
   out_8334173169282629657[4] = dt*state[13] + state[4];
   out_8334173169282629657[5] = dt*state[14] + state[5];
   out_8334173169282629657[6] = state[6];
   out_8334173169282629657[7] = state[7];
   out_8334173169282629657[8] = state[8];
   out_8334173169282629657[9] = state[9];
   out_8334173169282629657[10] = state[10];
   out_8334173169282629657[11] = state[11];
   out_8334173169282629657[12] = state[12];
   out_8334173169282629657[13] = state[13];
   out_8334173169282629657[14] = state[14];
   out_8334173169282629657[15] = state[15];
   out_8334173169282629657[16] = state[16];
   out_8334173169282629657[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7420973140814345372) {
   out_7420973140814345372[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7420973140814345372[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7420973140814345372[2] = 0;
   out_7420973140814345372[3] = 0;
   out_7420973140814345372[4] = 0;
   out_7420973140814345372[5] = 0;
   out_7420973140814345372[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7420973140814345372[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7420973140814345372[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7420973140814345372[9] = 0;
   out_7420973140814345372[10] = 0;
   out_7420973140814345372[11] = 0;
   out_7420973140814345372[12] = 0;
   out_7420973140814345372[13] = 0;
   out_7420973140814345372[14] = 0;
   out_7420973140814345372[15] = 0;
   out_7420973140814345372[16] = 0;
   out_7420973140814345372[17] = 0;
   out_7420973140814345372[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7420973140814345372[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7420973140814345372[20] = 0;
   out_7420973140814345372[21] = 0;
   out_7420973140814345372[22] = 0;
   out_7420973140814345372[23] = 0;
   out_7420973140814345372[24] = 0;
   out_7420973140814345372[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7420973140814345372[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7420973140814345372[27] = 0;
   out_7420973140814345372[28] = 0;
   out_7420973140814345372[29] = 0;
   out_7420973140814345372[30] = 0;
   out_7420973140814345372[31] = 0;
   out_7420973140814345372[32] = 0;
   out_7420973140814345372[33] = 0;
   out_7420973140814345372[34] = 0;
   out_7420973140814345372[35] = 0;
   out_7420973140814345372[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7420973140814345372[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7420973140814345372[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7420973140814345372[39] = 0;
   out_7420973140814345372[40] = 0;
   out_7420973140814345372[41] = 0;
   out_7420973140814345372[42] = 0;
   out_7420973140814345372[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7420973140814345372[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7420973140814345372[45] = 0;
   out_7420973140814345372[46] = 0;
   out_7420973140814345372[47] = 0;
   out_7420973140814345372[48] = 0;
   out_7420973140814345372[49] = 0;
   out_7420973140814345372[50] = 0;
   out_7420973140814345372[51] = 0;
   out_7420973140814345372[52] = 0;
   out_7420973140814345372[53] = 0;
   out_7420973140814345372[54] = 0;
   out_7420973140814345372[55] = 0;
   out_7420973140814345372[56] = 0;
   out_7420973140814345372[57] = 1;
   out_7420973140814345372[58] = 0;
   out_7420973140814345372[59] = 0;
   out_7420973140814345372[60] = 0;
   out_7420973140814345372[61] = 0;
   out_7420973140814345372[62] = 0;
   out_7420973140814345372[63] = 0;
   out_7420973140814345372[64] = 0;
   out_7420973140814345372[65] = 0;
   out_7420973140814345372[66] = dt;
   out_7420973140814345372[67] = 0;
   out_7420973140814345372[68] = 0;
   out_7420973140814345372[69] = 0;
   out_7420973140814345372[70] = 0;
   out_7420973140814345372[71] = 0;
   out_7420973140814345372[72] = 0;
   out_7420973140814345372[73] = 0;
   out_7420973140814345372[74] = 0;
   out_7420973140814345372[75] = 0;
   out_7420973140814345372[76] = 1;
   out_7420973140814345372[77] = 0;
   out_7420973140814345372[78] = 0;
   out_7420973140814345372[79] = 0;
   out_7420973140814345372[80] = 0;
   out_7420973140814345372[81] = 0;
   out_7420973140814345372[82] = 0;
   out_7420973140814345372[83] = 0;
   out_7420973140814345372[84] = 0;
   out_7420973140814345372[85] = dt;
   out_7420973140814345372[86] = 0;
   out_7420973140814345372[87] = 0;
   out_7420973140814345372[88] = 0;
   out_7420973140814345372[89] = 0;
   out_7420973140814345372[90] = 0;
   out_7420973140814345372[91] = 0;
   out_7420973140814345372[92] = 0;
   out_7420973140814345372[93] = 0;
   out_7420973140814345372[94] = 0;
   out_7420973140814345372[95] = 1;
   out_7420973140814345372[96] = 0;
   out_7420973140814345372[97] = 0;
   out_7420973140814345372[98] = 0;
   out_7420973140814345372[99] = 0;
   out_7420973140814345372[100] = 0;
   out_7420973140814345372[101] = 0;
   out_7420973140814345372[102] = 0;
   out_7420973140814345372[103] = 0;
   out_7420973140814345372[104] = dt;
   out_7420973140814345372[105] = 0;
   out_7420973140814345372[106] = 0;
   out_7420973140814345372[107] = 0;
   out_7420973140814345372[108] = 0;
   out_7420973140814345372[109] = 0;
   out_7420973140814345372[110] = 0;
   out_7420973140814345372[111] = 0;
   out_7420973140814345372[112] = 0;
   out_7420973140814345372[113] = 0;
   out_7420973140814345372[114] = 1;
   out_7420973140814345372[115] = 0;
   out_7420973140814345372[116] = 0;
   out_7420973140814345372[117] = 0;
   out_7420973140814345372[118] = 0;
   out_7420973140814345372[119] = 0;
   out_7420973140814345372[120] = 0;
   out_7420973140814345372[121] = 0;
   out_7420973140814345372[122] = 0;
   out_7420973140814345372[123] = 0;
   out_7420973140814345372[124] = 0;
   out_7420973140814345372[125] = 0;
   out_7420973140814345372[126] = 0;
   out_7420973140814345372[127] = 0;
   out_7420973140814345372[128] = 0;
   out_7420973140814345372[129] = 0;
   out_7420973140814345372[130] = 0;
   out_7420973140814345372[131] = 0;
   out_7420973140814345372[132] = 0;
   out_7420973140814345372[133] = 1;
   out_7420973140814345372[134] = 0;
   out_7420973140814345372[135] = 0;
   out_7420973140814345372[136] = 0;
   out_7420973140814345372[137] = 0;
   out_7420973140814345372[138] = 0;
   out_7420973140814345372[139] = 0;
   out_7420973140814345372[140] = 0;
   out_7420973140814345372[141] = 0;
   out_7420973140814345372[142] = 0;
   out_7420973140814345372[143] = 0;
   out_7420973140814345372[144] = 0;
   out_7420973140814345372[145] = 0;
   out_7420973140814345372[146] = 0;
   out_7420973140814345372[147] = 0;
   out_7420973140814345372[148] = 0;
   out_7420973140814345372[149] = 0;
   out_7420973140814345372[150] = 0;
   out_7420973140814345372[151] = 0;
   out_7420973140814345372[152] = 1;
   out_7420973140814345372[153] = 0;
   out_7420973140814345372[154] = 0;
   out_7420973140814345372[155] = 0;
   out_7420973140814345372[156] = 0;
   out_7420973140814345372[157] = 0;
   out_7420973140814345372[158] = 0;
   out_7420973140814345372[159] = 0;
   out_7420973140814345372[160] = 0;
   out_7420973140814345372[161] = 0;
   out_7420973140814345372[162] = 0;
   out_7420973140814345372[163] = 0;
   out_7420973140814345372[164] = 0;
   out_7420973140814345372[165] = 0;
   out_7420973140814345372[166] = 0;
   out_7420973140814345372[167] = 0;
   out_7420973140814345372[168] = 0;
   out_7420973140814345372[169] = 0;
   out_7420973140814345372[170] = 0;
   out_7420973140814345372[171] = 1;
   out_7420973140814345372[172] = 0;
   out_7420973140814345372[173] = 0;
   out_7420973140814345372[174] = 0;
   out_7420973140814345372[175] = 0;
   out_7420973140814345372[176] = 0;
   out_7420973140814345372[177] = 0;
   out_7420973140814345372[178] = 0;
   out_7420973140814345372[179] = 0;
   out_7420973140814345372[180] = 0;
   out_7420973140814345372[181] = 0;
   out_7420973140814345372[182] = 0;
   out_7420973140814345372[183] = 0;
   out_7420973140814345372[184] = 0;
   out_7420973140814345372[185] = 0;
   out_7420973140814345372[186] = 0;
   out_7420973140814345372[187] = 0;
   out_7420973140814345372[188] = 0;
   out_7420973140814345372[189] = 0;
   out_7420973140814345372[190] = 1;
   out_7420973140814345372[191] = 0;
   out_7420973140814345372[192] = 0;
   out_7420973140814345372[193] = 0;
   out_7420973140814345372[194] = 0;
   out_7420973140814345372[195] = 0;
   out_7420973140814345372[196] = 0;
   out_7420973140814345372[197] = 0;
   out_7420973140814345372[198] = 0;
   out_7420973140814345372[199] = 0;
   out_7420973140814345372[200] = 0;
   out_7420973140814345372[201] = 0;
   out_7420973140814345372[202] = 0;
   out_7420973140814345372[203] = 0;
   out_7420973140814345372[204] = 0;
   out_7420973140814345372[205] = 0;
   out_7420973140814345372[206] = 0;
   out_7420973140814345372[207] = 0;
   out_7420973140814345372[208] = 0;
   out_7420973140814345372[209] = 1;
   out_7420973140814345372[210] = 0;
   out_7420973140814345372[211] = 0;
   out_7420973140814345372[212] = 0;
   out_7420973140814345372[213] = 0;
   out_7420973140814345372[214] = 0;
   out_7420973140814345372[215] = 0;
   out_7420973140814345372[216] = 0;
   out_7420973140814345372[217] = 0;
   out_7420973140814345372[218] = 0;
   out_7420973140814345372[219] = 0;
   out_7420973140814345372[220] = 0;
   out_7420973140814345372[221] = 0;
   out_7420973140814345372[222] = 0;
   out_7420973140814345372[223] = 0;
   out_7420973140814345372[224] = 0;
   out_7420973140814345372[225] = 0;
   out_7420973140814345372[226] = 0;
   out_7420973140814345372[227] = 0;
   out_7420973140814345372[228] = 1;
   out_7420973140814345372[229] = 0;
   out_7420973140814345372[230] = 0;
   out_7420973140814345372[231] = 0;
   out_7420973140814345372[232] = 0;
   out_7420973140814345372[233] = 0;
   out_7420973140814345372[234] = 0;
   out_7420973140814345372[235] = 0;
   out_7420973140814345372[236] = 0;
   out_7420973140814345372[237] = 0;
   out_7420973140814345372[238] = 0;
   out_7420973140814345372[239] = 0;
   out_7420973140814345372[240] = 0;
   out_7420973140814345372[241] = 0;
   out_7420973140814345372[242] = 0;
   out_7420973140814345372[243] = 0;
   out_7420973140814345372[244] = 0;
   out_7420973140814345372[245] = 0;
   out_7420973140814345372[246] = 0;
   out_7420973140814345372[247] = 1;
   out_7420973140814345372[248] = 0;
   out_7420973140814345372[249] = 0;
   out_7420973140814345372[250] = 0;
   out_7420973140814345372[251] = 0;
   out_7420973140814345372[252] = 0;
   out_7420973140814345372[253] = 0;
   out_7420973140814345372[254] = 0;
   out_7420973140814345372[255] = 0;
   out_7420973140814345372[256] = 0;
   out_7420973140814345372[257] = 0;
   out_7420973140814345372[258] = 0;
   out_7420973140814345372[259] = 0;
   out_7420973140814345372[260] = 0;
   out_7420973140814345372[261] = 0;
   out_7420973140814345372[262] = 0;
   out_7420973140814345372[263] = 0;
   out_7420973140814345372[264] = 0;
   out_7420973140814345372[265] = 0;
   out_7420973140814345372[266] = 1;
   out_7420973140814345372[267] = 0;
   out_7420973140814345372[268] = 0;
   out_7420973140814345372[269] = 0;
   out_7420973140814345372[270] = 0;
   out_7420973140814345372[271] = 0;
   out_7420973140814345372[272] = 0;
   out_7420973140814345372[273] = 0;
   out_7420973140814345372[274] = 0;
   out_7420973140814345372[275] = 0;
   out_7420973140814345372[276] = 0;
   out_7420973140814345372[277] = 0;
   out_7420973140814345372[278] = 0;
   out_7420973140814345372[279] = 0;
   out_7420973140814345372[280] = 0;
   out_7420973140814345372[281] = 0;
   out_7420973140814345372[282] = 0;
   out_7420973140814345372[283] = 0;
   out_7420973140814345372[284] = 0;
   out_7420973140814345372[285] = 1;
   out_7420973140814345372[286] = 0;
   out_7420973140814345372[287] = 0;
   out_7420973140814345372[288] = 0;
   out_7420973140814345372[289] = 0;
   out_7420973140814345372[290] = 0;
   out_7420973140814345372[291] = 0;
   out_7420973140814345372[292] = 0;
   out_7420973140814345372[293] = 0;
   out_7420973140814345372[294] = 0;
   out_7420973140814345372[295] = 0;
   out_7420973140814345372[296] = 0;
   out_7420973140814345372[297] = 0;
   out_7420973140814345372[298] = 0;
   out_7420973140814345372[299] = 0;
   out_7420973140814345372[300] = 0;
   out_7420973140814345372[301] = 0;
   out_7420973140814345372[302] = 0;
   out_7420973140814345372[303] = 0;
   out_7420973140814345372[304] = 1;
   out_7420973140814345372[305] = 0;
   out_7420973140814345372[306] = 0;
   out_7420973140814345372[307] = 0;
   out_7420973140814345372[308] = 0;
   out_7420973140814345372[309] = 0;
   out_7420973140814345372[310] = 0;
   out_7420973140814345372[311] = 0;
   out_7420973140814345372[312] = 0;
   out_7420973140814345372[313] = 0;
   out_7420973140814345372[314] = 0;
   out_7420973140814345372[315] = 0;
   out_7420973140814345372[316] = 0;
   out_7420973140814345372[317] = 0;
   out_7420973140814345372[318] = 0;
   out_7420973140814345372[319] = 0;
   out_7420973140814345372[320] = 0;
   out_7420973140814345372[321] = 0;
   out_7420973140814345372[322] = 0;
   out_7420973140814345372[323] = 1;
}
void h_4(double *state, double *unused, double *out_2299227798890197401) {
   out_2299227798890197401[0] = state[6] + state[9];
   out_2299227798890197401[1] = state[7] + state[10];
   out_2299227798890197401[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4606892429684504323) {
   out_4606892429684504323[0] = 0;
   out_4606892429684504323[1] = 0;
   out_4606892429684504323[2] = 0;
   out_4606892429684504323[3] = 0;
   out_4606892429684504323[4] = 0;
   out_4606892429684504323[5] = 0;
   out_4606892429684504323[6] = 1;
   out_4606892429684504323[7] = 0;
   out_4606892429684504323[8] = 0;
   out_4606892429684504323[9] = 1;
   out_4606892429684504323[10] = 0;
   out_4606892429684504323[11] = 0;
   out_4606892429684504323[12] = 0;
   out_4606892429684504323[13] = 0;
   out_4606892429684504323[14] = 0;
   out_4606892429684504323[15] = 0;
   out_4606892429684504323[16] = 0;
   out_4606892429684504323[17] = 0;
   out_4606892429684504323[18] = 0;
   out_4606892429684504323[19] = 0;
   out_4606892429684504323[20] = 0;
   out_4606892429684504323[21] = 0;
   out_4606892429684504323[22] = 0;
   out_4606892429684504323[23] = 0;
   out_4606892429684504323[24] = 0;
   out_4606892429684504323[25] = 1;
   out_4606892429684504323[26] = 0;
   out_4606892429684504323[27] = 0;
   out_4606892429684504323[28] = 1;
   out_4606892429684504323[29] = 0;
   out_4606892429684504323[30] = 0;
   out_4606892429684504323[31] = 0;
   out_4606892429684504323[32] = 0;
   out_4606892429684504323[33] = 0;
   out_4606892429684504323[34] = 0;
   out_4606892429684504323[35] = 0;
   out_4606892429684504323[36] = 0;
   out_4606892429684504323[37] = 0;
   out_4606892429684504323[38] = 0;
   out_4606892429684504323[39] = 0;
   out_4606892429684504323[40] = 0;
   out_4606892429684504323[41] = 0;
   out_4606892429684504323[42] = 0;
   out_4606892429684504323[43] = 0;
   out_4606892429684504323[44] = 1;
   out_4606892429684504323[45] = 0;
   out_4606892429684504323[46] = 0;
   out_4606892429684504323[47] = 1;
   out_4606892429684504323[48] = 0;
   out_4606892429684504323[49] = 0;
   out_4606892429684504323[50] = 0;
   out_4606892429684504323[51] = 0;
   out_4606892429684504323[52] = 0;
   out_4606892429684504323[53] = 0;
}
void h_10(double *state, double *unused, double *out_8556390318111408851) {
   out_8556390318111408851[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8556390318111408851[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8556390318111408851[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1878938083645657374) {
   out_1878938083645657374[0] = 0;
   out_1878938083645657374[1] = 9.8100000000000005*cos(state[1]);
   out_1878938083645657374[2] = 0;
   out_1878938083645657374[3] = 0;
   out_1878938083645657374[4] = -state[8];
   out_1878938083645657374[5] = state[7];
   out_1878938083645657374[6] = 0;
   out_1878938083645657374[7] = state[5];
   out_1878938083645657374[8] = -state[4];
   out_1878938083645657374[9] = 0;
   out_1878938083645657374[10] = 0;
   out_1878938083645657374[11] = 0;
   out_1878938083645657374[12] = 1;
   out_1878938083645657374[13] = 0;
   out_1878938083645657374[14] = 0;
   out_1878938083645657374[15] = 1;
   out_1878938083645657374[16] = 0;
   out_1878938083645657374[17] = 0;
   out_1878938083645657374[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1878938083645657374[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1878938083645657374[20] = 0;
   out_1878938083645657374[21] = state[8];
   out_1878938083645657374[22] = 0;
   out_1878938083645657374[23] = -state[6];
   out_1878938083645657374[24] = -state[5];
   out_1878938083645657374[25] = 0;
   out_1878938083645657374[26] = state[3];
   out_1878938083645657374[27] = 0;
   out_1878938083645657374[28] = 0;
   out_1878938083645657374[29] = 0;
   out_1878938083645657374[30] = 0;
   out_1878938083645657374[31] = 1;
   out_1878938083645657374[32] = 0;
   out_1878938083645657374[33] = 0;
   out_1878938083645657374[34] = 1;
   out_1878938083645657374[35] = 0;
   out_1878938083645657374[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1878938083645657374[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1878938083645657374[38] = 0;
   out_1878938083645657374[39] = -state[7];
   out_1878938083645657374[40] = state[6];
   out_1878938083645657374[41] = 0;
   out_1878938083645657374[42] = state[4];
   out_1878938083645657374[43] = -state[3];
   out_1878938083645657374[44] = 0;
   out_1878938083645657374[45] = 0;
   out_1878938083645657374[46] = 0;
   out_1878938083645657374[47] = 0;
   out_1878938083645657374[48] = 0;
   out_1878938083645657374[49] = 0;
   out_1878938083645657374[50] = 1;
   out_1878938083645657374[51] = 0;
   out_1878938083645657374[52] = 0;
   out_1878938083645657374[53] = 1;
}
void h_13(double *state, double *unused, double *out_1005149291602220627) {
   out_1005149291602220627[0] = state[3];
   out_1005149291602220627[1] = state[4];
   out_1005149291602220627[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3003738778632196606) {
   out_3003738778632196606[0] = 0;
   out_3003738778632196606[1] = 0;
   out_3003738778632196606[2] = 0;
   out_3003738778632196606[3] = 1;
   out_3003738778632196606[4] = 0;
   out_3003738778632196606[5] = 0;
   out_3003738778632196606[6] = 0;
   out_3003738778632196606[7] = 0;
   out_3003738778632196606[8] = 0;
   out_3003738778632196606[9] = 0;
   out_3003738778632196606[10] = 0;
   out_3003738778632196606[11] = 0;
   out_3003738778632196606[12] = 0;
   out_3003738778632196606[13] = 0;
   out_3003738778632196606[14] = 0;
   out_3003738778632196606[15] = 0;
   out_3003738778632196606[16] = 0;
   out_3003738778632196606[17] = 0;
   out_3003738778632196606[18] = 0;
   out_3003738778632196606[19] = 0;
   out_3003738778632196606[20] = 0;
   out_3003738778632196606[21] = 0;
   out_3003738778632196606[22] = 1;
   out_3003738778632196606[23] = 0;
   out_3003738778632196606[24] = 0;
   out_3003738778632196606[25] = 0;
   out_3003738778632196606[26] = 0;
   out_3003738778632196606[27] = 0;
   out_3003738778632196606[28] = 0;
   out_3003738778632196606[29] = 0;
   out_3003738778632196606[30] = 0;
   out_3003738778632196606[31] = 0;
   out_3003738778632196606[32] = 0;
   out_3003738778632196606[33] = 0;
   out_3003738778632196606[34] = 0;
   out_3003738778632196606[35] = 0;
   out_3003738778632196606[36] = 0;
   out_3003738778632196606[37] = 0;
   out_3003738778632196606[38] = 0;
   out_3003738778632196606[39] = 0;
   out_3003738778632196606[40] = 0;
   out_3003738778632196606[41] = 1;
   out_3003738778632196606[42] = 0;
   out_3003738778632196606[43] = 0;
   out_3003738778632196606[44] = 0;
   out_3003738778632196606[45] = 0;
   out_3003738778632196606[46] = 0;
   out_3003738778632196606[47] = 0;
   out_3003738778632196606[48] = 0;
   out_3003738778632196606[49] = 0;
   out_3003738778632196606[50] = 0;
   out_3003738778632196606[51] = 0;
   out_3003738778632196606[52] = 0;
   out_3003738778632196606[53] = 0;
}
void h_14(double *state, double *unused, double *out_6111458129808176317) {
   out_6111458129808176317[0] = state[6];
   out_6111458129808176317[1] = state[7];
   out_6111458129808176317[2] = state[8];
}
void H_14(double *state, double *unused, double *out_643651573345019794) {
   out_643651573345019794[0] = 0;
   out_643651573345019794[1] = 0;
   out_643651573345019794[2] = 0;
   out_643651573345019794[3] = 0;
   out_643651573345019794[4] = 0;
   out_643651573345019794[5] = 0;
   out_643651573345019794[6] = 1;
   out_643651573345019794[7] = 0;
   out_643651573345019794[8] = 0;
   out_643651573345019794[9] = 0;
   out_643651573345019794[10] = 0;
   out_643651573345019794[11] = 0;
   out_643651573345019794[12] = 0;
   out_643651573345019794[13] = 0;
   out_643651573345019794[14] = 0;
   out_643651573345019794[15] = 0;
   out_643651573345019794[16] = 0;
   out_643651573345019794[17] = 0;
   out_643651573345019794[18] = 0;
   out_643651573345019794[19] = 0;
   out_643651573345019794[20] = 0;
   out_643651573345019794[21] = 0;
   out_643651573345019794[22] = 0;
   out_643651573345019794[23] = 0;
   out_643651573345019794[24] = 0;
   out_643651573345019794[25] = 1;
   out_643651573345019794[26] = 0;
   out_643651573345019794[27] = 0;
   out_643651573345019794[28] = 0;
   out_643651573345019794[29] = 0;
   out_643651573345019794[30] = 0;
   out_643651573345019794[31] = 0;
   out_643651573345019794[32] = 0;
   out_643651573345019794[33] = 0;
   out_643651573345019794[34] = 0;
   out_643651573345019794[35] = 0;
   out_643651573345019794[36] = 0;
   out_643651573345019794[37] = 0;
   out_643651573345019794[38] = 0;
   out_643651573345019794[39] = 0;
   out_643651573345019794[40] = 0;
   out_643651573345019794[41] = 0;
   out_643651573345019794[42] = 0;
   out_643651573345019794[43] = 0;
   out_643651573345019794[44] = 1;
   out_643651573345019794[45] = 0;
   out_643651573345019794[46] = 0;
   out_643651573345019794[47] = 0;
   out_643651573345019794[48] = 0;
   out_643651573345019794[49] = 0;
   out_643651573345019794[50] = 0;
   out_643651573345019794[51] = 0;
   out_643651573345019794[52] = 0;
   out_643651573345019794[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_902704809138907944) {
  err_fun(nom_x, delta_x, out_902704809138907944);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1884585609075614097) {
  inv_err_fun(nom_x, true_x, out_1884585609075614097);
}
void pose_H_mod_fun(double *state, double *out_4337469236373317019) {
  H_mod_fun(state, out_4337469236373317019);
}
void pose_f_fun(double *state, double dt, double *out_8334173169282629657) {
  f_fun(state,  dt, out_8334173169282629657);
}
void pose_F_fun(double *state, double dt, double *out_7420973140814345372) {
  F_fun(state,  dt, out_7420973140814345372);
}
void pose_h_4(double *state, double *unused, double *out_2299227798890197401) {
  h_4(state, unused, out_2299227798890197401);
}
void pose_H_4(double *state, double *unused, double *out_4606892429684504323) {
  H_4(state, unused, out_4606892429684504323);
}
void pose_h_10(double *state, double *unused, double *out_8556390318111408851) {
  h_10(state, unused, out_8556390318111408851);
}
void pose_H_10(double *state, double *unused, double *out_1878938083645657374) {
  H_10(state, unused, out_1878938083645657374);
}
void pose_h_13(double *state, double *unused, double *out_1005149291602220627) {
  h_13(state, unused, out_1005149291602220627);
}
void pose_H_13(double *state, double *unused, double *out_3003738778632196606) {
  H_13(state, unused, out_3003738778632196606);
}
void pose_h_14(double *state, double *unused, double *out_6111458129808176317) {
  h_14(state, unused, out_6111458129808176317);
}
void pose_H_14(double *state, double *unused, double *out_643651573345019794) {
  H_14(state, unused, out_643651573345019794);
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
