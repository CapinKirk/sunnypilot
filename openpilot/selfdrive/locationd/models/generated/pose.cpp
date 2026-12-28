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
void err_fun(double *nom_x, double *delta_x, double *out_2043414364683072017) {
   out_2043414364683072017[0] = delta_x[0] + nom_x[0];
   out_2043414364683072017[1] = delta_x[1] + nom_x[1];
   out_2043414364683072017[2] = delta_x[2] + nom_x[2];
   out_2043414364683072017[3] = delta_x[3] + nom_x[3];
   out_2043414364683072017[4] = delta_x[4] + nom_x[4];
   out_2043414364683072017[5] = delta_x[5] + nom_x[5];
   out_2043414364683072017[6] = delta_x[6] + nom_x[6];
   out_2043414364683072017[7] = delta_x[7] + nom_x[7];
   out_2043414364683072017[8] = delta_x[8] + nom_x[8];
   out_2043414364683072017[9] = delta_x[9] + nom_x[9];
   out_2043414364683072017[10] = delta_x[10] + nom_x[10];
   out_2043414364683072017[11] = delta_x[11] + nom_x[11];
   out_2043414364683072017[12] = delta_x[12] + nom_x[12];
   out_2043414364683072017[13] = delta_x[13] + nom_x[13];
   out_2043414364683072017[14] = delta_x[14] + nom_x[14];
   out_2043414364683072017[15] = delta_x[15] + nom_x[15];
   out_2043414364683072017[16] = delta_x[16] + nom_x[16];
   out_2043414364683072017[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_80121272565006798) {
   out_80121272565006798[0] = -nom_x[0] + true_x[0];
   out_80121272565006798[1] = -nom_x[1] + true_x[1];
   out_80121272565006798[2] = -nom_x[2] + true_x[2];
   out_80121272565006798[3] = -nom_x[3] + true_x[3];
   out_80121272565006798[4] = -nom_x[4] + true_x[4];
   out_80121272565006798[5] = -nom_x[5] + true_x[5];
   out_80121272565006798[6] = -nom_x[6] + true_x[6];
   out_80121272565006798[7] = -nom_x[7] + true_x[7];
   out_80121272565006798[8] = -nom_x[8] + true_x[8];
   out_80121272565006798[9] = -nom_x[9] + true_x[9];
   out_80121272565006798[10] = -nom_x[10] + true_x[10];
   out_80121272565006798[11] = -nom_x[11] + true_x[11];
   out_80121272565006798[12] = -nom_x[12] + true_x[12];
   out_80121272565006798[13] = -nom_x[13] + true_x[13];
   out_80121272565006798[14] = -nom_x[14] + true_x[14];
   out_80121272565006798[15] = -nom_x[15] + true_x[15];
   out_80121272565006798[16] = -nom_x[16] + true_x[16];
   out_80121272565006798[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2988299417341232858) {
   out_2988299417341232858[0] = 1.0;
   out_2988299417341232858[1] = 0.0;
   out_2988299417341232858[2] = 0.0;
   out_2988299417341232858[3] = 0.0;
   out_2988299417341232858[4] = 0.0;
   out_2988299417341232858[5] = 0.0;
   out_2988299417341232858[6] = 0.0;
   out_2988299417341232858[7] = 0.0;
   out_2988299417341232858[8] = 0.0;
   out_2988299417341232858[9] = 0.0;
   out_2988299417341232858[10] = 0.0;
   out_2988299417341232858[11] = 0.0;
   out_2988299417341232858[12] = 0.0;
   out_2988299417341232858[13] = 0.0;
   out_2988299417341232858[14] = 0.0;
   out_2988299417341232858[15] = 0.0;
   out_2988299417341232858[16] = 0.0;
   out_2988299417341232858[17] = 0.0;
   out_2988299417341232858[18] = 0.0;
   out_2988299417341232858[19] = 1.0;
   out_2988299417341232858[20] = 0.0;
   out_2988299417341232858[21] = 0.0;
   out_2988299417341232858[22] = 0.0;
   out_2988299417341232858[23] = 0.0;
   out_2988299417341232858[24] = 0.0;
   out_2988299417341232858[25] = 0.0;
   out_2988299417341232858[26] = 0.0;
   out_2988299417341232858[27] = 0.0;
   out_2988299417341232858[28] = 0.0;
   out_2988299417341232858[29] = 0.0;
   out_2988299417341232858[30] = 0.0;
   out_2988299417341232858[31] = 0.0;
   out_2988299417341232858[32] = 0.0;
   out_2988299417341232858[33] = 0.0;
   out_2988299417341232858[34] = 0.0;
   out_2988299417341232858[35] = 0.0;
   out_2988299417341232858[36] = 0.0;
   out_2988299417341232858[37] = 0.0;
   out_2988299417341232858[38] = 1.0;
   out_2988299417341232858[39] = 0.0;
   out_2988299417341232858[40] = 0.0;
   out_2988299417341232858[41] = 0.0;
   out_2988299417341232858[42] = 0.0;
   out_2988299417341232858[43] = 0.0;
   out_2988299417341232858[44] = 0.0;
   out_2988299417341232858[45] = 0.0;
   out_2988299417341232858[46] = 0.0;
   out_2988299417341232858[47] = 0.0;
   out_2988299417341232858[48] = 0.0;
   out_2988299417341232858[49] = 0.0;
   out_2988299417341232858[50] = 0.0;
   out_2988299417341232858[51] = 0.0;
   out_2988299417341232858[52] = 0.0;
   out_2988299417341232858[53] = 0.0;
   out_2988299417341232858[54] = 0.0;
   out_2988299417341232858[55] = 0.0;
   out_2988299417341232858[56] = 0.0;
   out_2988299417341232858[57] = 1.0;
   out_2988299417341232858[58] = 0.0;
   out_2988299417341232858[59] = 0.0;
   out_2988299417341232858[60] = 0.0;
   out_2988299417341232858[61] = 0.0;
   out_2988299417341232858[62] = 0.0;
   out_2988299417341232858[63] = 0.0;
   out_2988299417341232858[64] = 0.0;
   out_2988299417341232858[65] = 0.0;
   out_2988299417341232858[66] = 0.0;
   out_2988299417341232858[67] = 0.0;
   out_2988299417341232858[68] = 0.0;
   out_2988299417341232858[69] = 0.0;
   out_2988299417341232858[70] = 0.0;
   out_2988299417341232858[71] = 0.0;
   out_2988299417341232858[72] = 0.0;
   out_2988299417341232858[73] = 0.0;
   out_2988299417341232858[74] = 0.0;
   out_2988299417341232858[75] = 0.0;
   out_2988299417341232858[76] = 1.0;
   out_2988299417341232858[77] = 0.0;
   out_2988299417341232858[78] = 0.0;
   out_2988299417341232858[79] = 0.0;
   out_2988299417341232858[80] = 0.0;
   out_2988299417341232858[81] = 0.0;
   out_2988299417341232858[82] = 0.0;
   out_2988299417341232858[83] = 0.0;
   out_2988299417341232858[84] = 0.0;
   out_2988299417341232858[85] = 0.0;
   out_2988299417341232858[86] = 0.0;
   out_2988299417341232858[87] = 0.0;
   out_2988299417341232858[88] = 0.0;
   out_2988299417341232858[89] = 0.0;
   out_2988299417341232858[90] = 0.0;
   out_2988299417341232858[91] = 0.0;
   out_2988299417341232858[92] = 0.0;
   out_2988299417341232858[93] = 0.0;
   out_2988299417341232858[94] = 0.0;
   out_2988299417341232858[95] = 1.0;
   out_2988299417341232858[96] = 0.0;
   out_2988299417341232858[97] = 0.0;
   out_2988299417341232858[98] = 0.0;
   out_2988299417341232858[99] = 0.0;
   out_2988299417341232858[100] = 0.0;
   out_2988299417341232858[101] = 0.0;
   out_2988299417341232858[102] = 0.0;
   out_2988299417341232858[103] = 0.0;
   out_2988299417341232858[104] = 0.0;
   out_2988299417341232858[105] = 0.0;
   out_2988299417341232858[106] = 0.0;
   out_2988299417341232858[107] = 0.0;
   out_2988299417341232858[108] = 0.0;
   out_2988299417341232858[109] = 0.0;
   out_2988299417341232858[110] = 0.0;
   out_2988299417341232858[111] = 0.0;
   out_2988299417341232858[112] = 0.0;
   out_2988299417341232858[113] = 0.0;
   out_2988299417341232858[114] = 1.0;
   out_2988299417341232858[115] = 0.0;
   out_2988299417341232858[116] = 0.0;
   out_2988299417341232858[117] = 0.0;
   out_2988299417341232858[118] = 0.0;
   out_2988299417341232858[119] = 0.0;
   out_2988299417341232858[120] = 0.0;
   out_2988299417341232858[121] = 0.0;
   out_2988299417341232858[122] = 0.0;
   out_2988299417341232858[123] = 0.0;
   out_2988299417341232858[124] = 0.0;
   out_2988299417341232858[125] = 0.0;
   out_2988299417341232858[126] = 0.0;
   out_2988299417341232858[127] = 0.0;
   out_2988299417341232858[128] = 0.0;
   out_2988299417341232858[129] = 0.0;
   out_2988299417341232858[130] = 0.0;
   out_2988299417341232858[131] = 0.0;
   out_2988299417341232858[132] = 0.0;
   out_2988299417341232858[133] = 1.0;
   out_2988299417341232858[134] = 0.0;
   out_2988299417341232858[135] = 0.0;
   out_2988299417341232858[136] = 0.0;
   out_2988299417341232858[137] = 0.0;
   out_2988299417341232858[138] = 0.0;
   out_2988299417341232858[139] = 0.0;
   out_2988299417341232858[140] = 0.0;
   out_2988299417341232858[141] = 0.0;
   out_2988299417341232858[142] = 0.0;
   out_2988299417341232858[143] = 0.0;
   out_2988299417341232858[144] = 0.0;
   out_2988299417341232858[145] = 0.0;
   out_2988299417341232858[146] = 0.0;
   out_2988299417341232858[147] = 0.0;
   out_2988299417341232858[148] = 0.0;
   out_2988299417341232858[149] = 0.0;
   out_2988299417341232858[150] = 0.0;
   out_2988299417341232858[151] = 0.0;
   out_2988299417341232858[152] = 1.0;
   out_2988299417341232858[153] = 0.0;
   out_2988299417341232858[154] = 0.0;
   out_2988299417341232858[155] = 0.0;
   out_2988299417341232858[156] = 0.0;
   out_2988299417341232858[157] = 0.0;
   out_2988299417341232858[158] = 0.0;
   out_2988299417341232858[159] = 0.0;
   out_2988299417341232858[160] = 0.0;
   out_2988299417341232858[161] = 0.0;
   out_2988299417341232858[162] = 0.0;
   out_2988299417341232858[163] = 0.0;
   out_2988299417341232858[164] = 0.0;
   out_2988299417341232858[165] = 0.0;
   out_2988299417341232858[166] = 0.0;
   out_2988299417341232858[167] = 0.0;
   out_2988299417341232858[168] = 0.0;
   out_2988299417341232858[169] = 0.0;
   out_2988299417341232858[170] = 0.0;
   out_2988299417341232858[171] = 1.0;
   out_2988299417341232858[172] = 0.0;
   out_2988299417341232858[173] = 0.0;
   out_2988299417341232858[174] = 0.0;
   out_2988299417341232858[175] = 0.0;
   out_2988299417341232858[176] = 0.0;
   out_2988299417341232858[177] = 0.0;
   out_2988299417341232858[178] = 0.0;
   out_2988299417341232858[179] = 0.0;
   out_2988299417341232858[180] = 0.0;
   out_2988299417341232858[181] = 0.0;
   out_2988299417341232858[182] = 0.0;
   out_2988299417341232858[183] = 0.0;
   out_2988299417341232858[184] = 0.0;
   out_2988299417341232858[185] = 0.0;
   out_2988299417341232858[186] = 0.0;
   out_2988299417341232858[187] = 0.0;
   out_2988299417341232858[188] = 0.0;
   out_2988299417341232858[189] = 0.0;
   out_2988299417341232858[190] = 1.0;
   out_2988299417341232858[191] = 0.0;
   out_2988299417341232858[192] = 0.0;
   out_2988299417341232858[193] = 0.0;
   out_2988299417341232858[194] = 0.0;
   out_2988299417341232858[195] = 0.0;
   out_2988299417341232858[196] = 0.0;
   out_2988299417341232858[197] = 0.0;
   out_2988299417341232858[198] = 0.0;
   out_2988299417341232858[199] = 0.0;
   out_2988299417341232858[200] = 0.0;
   out_2988299417341232858[201] = 0.0;
   out_2988299417341232858[202] = 0.0;
   out_2988299417341232858[203] = 0.0;
   out_2988299417341232858[204] = 0.0;
   out_2988299417341232858[205] = 0.0;
   out_2988299417341232858[206] = 0.0;
   out_2988299417341232858[207] = 0.0;
   out_2988299417341232858[208] = 0.0;
   out_2988299417341232858[209] = 1.0;
   out_2988299417341232858[210] = 0.0;
   out_2988299417341232858[211] = 0.0;
   out_2988299417341232858[212] = 0.0;
   out_2988299417341232858[213] = 0.0;
   out_2988299417341232858[214] = 0.0;
   out_2988299417341232858[215] = 0.0;
   out_2988299417341232858[216] = 0.0;
   out_2988299417341232858[217] = 0.0;
   out_2988299417341232858[218] = 0.0;
   out_2988299417341232858[219] = 0.0;
   out_2988299417341232858[220] = 0.0;
   out_2988299417341232858[221] = 0.0;
   out_2988299417341232858[222] = 0.0;
   out_2988299417341232858[223] = 0.0;
   out_2988299417341232858[224] = 0.0;
   out_2988299417341232858[225] = 0.0;
   out_2988299417341232858[226] = 0.0;
   out_2988299417341232858[227] = 0.0;
   out_2988299417341232858[228] = 1.0;
   out_2988299417341232858[229] = 0.0;
   out_2988299417341232858[230] = 0.0;
   out_2988299417341232858[231] = 0.0;
   out_2988299417341232858[232] = 0.0;
   out_2988299417341232858[233] = 0.0;
   out_2988299417341232858[234] = 0.0;
   out_2988299417341232858[235] = 0.0;
   out_2988299417341232858[236] = 0.0;
   out_2988299417341232858[237] = 0.0;
   out_2988299417341232858[238] = 0.0;
   out_2988299417341232858[239] = 0.0;
   out_2988299417341232858[240] = 0.0;
   out_2988299417341232858[241] = 0.0;
   out_2988299417341232858[242] = 0.0;
   out_2988299417341232858[243] = 0.0;
   out_2988299417341232858[244] = 0.0;
   out_2988299417341232858[245] = 0.0;
   out_2988299417341232858[246] = 0.0;
   out_2988299417341232858[247] = 1.0;
   out_2988299417341232858[248] = 0.0;
   out_2988299417341232858[249] = 0.0;
   out_2988299417341232858[250] = 0.0;
   out_2988299417341232858[251] = 0.0;
   out_2988299417341232858[252] = 0.0;
   out_2988299417341232858[253] = 0.0;
   out_2988299417341232858[254] = 0.0;
   out_2988299417341232858[255] = 0.0;
   out_2988299417341232858[256] = 0.0;
   out_2988299417341232858[257] = 0.0;
   out_2988299417341232858[258] = 0.0;
   out_2988299417341232858[259] = 0.0;
   out_2988299417341232858[260] = 0.0;
   out_2988299417341232858[261] = 0.0;
   out_2988299417341232858[262] = 0.0;
   out_2988299417341232858[263] = 0.0;
   out_2988299417341232858[264] = 0.0;
   out_2988299417341232858[265] = 0.0;
   out_2988299417341232858[266] = 1.0;
   out_2988299417341232858[267] = 0.0;
   out_2988299417341232858[268] = 0.0;
   out_2988299417341232858[269] = 0.0;
   out_2988299417341232858[270] = 0.0;
   out_2988299417341232858[271] = 0.0;
   out_2988299417341232858[272] = 0.0;
   out_2988299417341232858[273] = 0.0;
   out_2988299417341232858[274] = 0.0;
   out_2988299417341232858[275] = 0.0;
   out_2988299417341232858[276] = 0.0;
   out_2988299417341232858[277] = 0.0;
   out_2988299417341232858[278] = 0.0;
   out_2988299417341232858[279] = 0.0;
   out_2988299417341232858[280] = 0.0;
   out_2988299417341232858[281] = 0.0;
   out_2988299417341232858[282] = 0.0;
   out_2988299417341232858[283] = 0.0;
   out_2988299417341232858[284] = 0.0;
   out_2988299417341232858[285] = 1.0;
   out_2988299417341232858[286] = 0.0;
   out_2988299417341232858[287] = 0.0;
   out_2988299417341232858[288] = 0.0;
   out_2988299417341232858[289] = 0.0;
   out_2988299417341232858[290] = 0.0;
   out_2988299417341232858[291] = 0.0;
   out_2988299417341232858[292] = 0.0;
   out_2988299417341232858[293] = 0.0;
   out_2988299417341232858[294] = 0.0;
   out_2988299417341232858[295] = 0.0;
   out_2988299417341232858[296] = 0.0;
   out_2988299417341232858[297] = 0.0;
   out_2988299417341232858[298] = 0.0;
   out_2988299417341232858[299] = 0.0;
   out_2988299417341232858[300] = 0.0;
   out_2988299417341232858[301] = 0.0;
   out_2988299417341232858[302] = 0.0;
   out_2988299417341232858[303] = 0.0;
   out_2988299417341232858[304] = 1.0;
   out_2988299417341232858[305] = 0.0;
   out_2988299417341232858[306] = 0.0;
   out_2988299417341232858[307] = 0.0;
   out_2988299417341232858[308] = 0.0;
   out_2988299417341232858[309] = 0.0;
   out_2988299417341232858[310] = 0.0;
   out_2988299417341232858[311] = 0.0;
   out_2988299417341232858[312] = 0.0;
   out_2988299417341232858[313] = 0.0;
   out_2988299417341232858[314] = 0.0;
   out_2988299417341232858[315] = 0.0;
   out_2988299417341232858[316] = 0.0;
   out_2988299417341232858[317] = 0.0;
   out_2988299417341232858[318] = 0.0;
   out_2988299417341232858[319] = 0.0;
   out_2988299417341232858[320] = 0.0;
   out_2988299417341232858[321] = 0.0;
   out_2988299417341232858[322] = 0.0;
   out_2988299417341232858[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_265308954414231447) {
   out_265308954414231447[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_265308954414231447[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_265308954414231447[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_265308954414231447[3] = dt*state[12] + state[3];
   out_265308954414231447[4] = dt*state[13] + state[4];
   out_265308954414231447[5] = dt*state[14] + state[5];
   out_265308954414231447[6] = state[6];
   out_265308954414231447[7] = state[7];
   out_265308954414231447[8] = state[8];
   out_265308954414231447[9] = state[9];
   out_265308954414231447[10] = state[10];
   out_265308954414231447[11] = state[11];
   out_265308954414231447[12] = state[12];
   out_265308954414231447[13] = state[13];
   out_265308954414231447[14] = state[14];
   out_265308954414231447[15] = state[15];
   out_265308954414231447[16] = state[16];
   out_265308954414231447[17] = state[17];
}
void F_fun(double *state, double dt, double *out_991196366611732438) {
   out_991196366611732438[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_991196366611732438[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_991196366611732438[2] = 0;
   out_991196366611732438[3] = 0;
   out_991196366611732438[4] = 0;
   out_991196366611732438[5] = 0;
   out_991196366611732438[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_991196366611732438[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_991196366611732438[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_991196366611732438[9] = 0;
   out_991196366611732438[10] = 0;
   out_991196366611732438[11] = 0;
   out_991196366611732438[12] = 0;
   out_991196366611732438[13] = 0;
   out_991196366611732438[14] = 0;
   out_991196366611732438[15] = 0;
   out_991196366611732438[16] = 0;
   out_991196366611732438[17] = 0;
   out_991196366611732438[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_991196366611732438[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_991196366611732438[20] = 0;
   out_991196366611732438[21] = 0;
   out_991196366611732438[22] = 0;
   out_991196366611732438[23] = 0;
   out_991196366611732438[24] = 0;
   out_991196366611732438[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_991196366611732438[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_991196366611732438[27] = 0;
   out_991196366611732438[28] = 0;
   out_991196366611732438[29] = 0;
   out_991196366611732438[30] = 0;
   out_991196366611732438[31] = 0;
   out_991196366611732438[32] = 0;
   out_991196366611732438[33] = 0;
   out_991196366611732438[34] = 0;
   out_991196366611732438[35] = 0;
   out_991196366611732438[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_991196366611732438[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_991196366611732438[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_991196366611732438[39] = 0;
   out_991196366611732438[40] = 0;
   out_991196366611732438[41] = 0;
   out_991196366611732438[42] = 0;
   out_991196366611732438[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_991196366611732438[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_991196366611732438[45] = 0;
   out_991196366611732438[46] = 0;
   out_991196366611732438[47] = 0;
   out_991196366611732438[48] = 0;
   out_991196366611732438[49] = 0;
   out_991196366611732438[50] = 0;
   out_991196366611732438[51] = 0;
   out_991196366611732438[52] = 0;
   out_991196366611732438[53] = 0;
   out_991196366611732438[54] = 0;
   out_991196366611732438[55] = 0;
   out_991196366611732438[56] = 0;
   out_991196366611732438[57] = 1;
   out_991196366611732438[58] = 0;
   out_991196366611732438[59] = 0;
   out_991196366611732438[60] = 0;
   out_991196366611732438[61] = 0;
   out_991196366611732438[62] = 0;
   out_991196366611732438[63] = 0;
   out_991196366611732438[64] = 0;
   out_991196366611732438[65] = 0;
   out_991196366611732438[66] = dt;
   out_991196366611732438[67] = 0;
   out_991196366611732438[68] = 0;
   out_991196366611732438[69] = 0;
   out_991196366611732438[70] = 0;
   out_991196366611732438[71] = 0;
   out_991196366611732438[72] = 0;
   out_991196366611732438[73] = 0;
   out_991196366611732438[74] = 0;
   out_991196366611732438[75] = 0;
   out_991196366611732438[76] = 1;
   out_991196366611732438[77] = 0;
   out_991196366611732438[78] = 0;
   out_991196366611732438[79] = 0;
   out_991196366611732438[80] = 0;
   out_991196366611732438[81] = 0;
   out_991196366611732438[82] = 0;
   out_991196366611732438[83] = 0;
   out_991196366611732438[84] = 0;
   out_991196366611732438[85] = dt;
   out_991196366611732438[86] = 0;
   out_991196366611732438[87] = 0;
   out_991196366611732438[88] = 0;
   out_991196366611732438[89] = 0;
   out_991196366611732438[90] = 0;
   out_991196366611732438[91] = 0;
   out_991196366611732438[92] = 0;
   out_991196366611732438[93] = 0;
   out_991196366611732438[94] = 0;
   out_991196366611732438[95] = 1;
   out_991196366611732438[96] = 0;
   out_991196366611732438[97] = 0;
   out_991196366611732438[98] = 0;
   out_991196366611732438[99] = 0;
   out_991196366611732438[100] = 0;
   out_991196366611732438[101] = 0;
   out_991196366611732438[102] = 0;
   out_991196366611732438[103] = 0;
   out_991196366611732438[104] = dt;
   out_991196366611732438[105] = 0;
   out_991196366611732438[106] = 0;
   out_991196366611732438[107] = 0;
   out_991196366611732438[108] = 0;
   out_991196366611732438[109] = 0;
   out_991196366611732438[110] = 0;
   out_991196366611732438[111] = 0;
   out_991196366611732438[112] = 0;
   out_991196366611732438[113] = 0;
   out_991196366611732438[114] = 1;
   out_991196366611732438[115] = 0;
   out_991196366611732438[116] = 0;
   out_991196366611732438[117] = 0;
   out_991196366611732438[118] = 0;
   out_991196366611732438[119] = 0;
   out_991196366611732438[120] = 0;
   out_991196366611732438[121] = 0;
   out_991196366611732438[122] = 0;
   out_991196366611732438[123] = 0;
   out_991196366611732438[124] = 0;
   out_991196366611732438[125] = 0;
   out_991196366611732438[126] = 0;
   out_991196366611732438[127] = 0;
   out_991196366611732438[128] = 0;
   out_991196366611732438[129] = 0;
   out_991196366611732438[130] = 0;
   out_991196366611732438[131] = 0;
   out_991196366611732438[132] = 0;
   out_991196366611732438[133] = 1;
   out_991196366611732438[134] = 0;
   out_991196366611732438[135] = 0;
   out_991196366611732438[136] = 0;
   out_991196366611732438[137] = 0;
   out_991196366611732438[138] = 0;
   out_991196366611732438[139] = 0;
   out_991196366611732438[140] = 0;
   out_991196366611732438[141] = 0;
   out_991196366611732438[142] = 0;
   out_991196366611732438[143] = 0;
   out_991196366611732438[144] = 0;
   out_991196366611732438[145] = 0;
   out_991196366611732438[146] = 0;
   out_991196366611732438[147] = 0;
   out_991196366611732438[148] = 0;
   out_991196366611732438[149] = 0;
   out_991196366611732438[150] = 0;
   out_991196366611732438[151] = 0;
   out_991196366611732438[152] = 1;
   out_991196366611732438[153] = 0;
   out_991196366611732438[154] = 0;
   out_991196366611732438[155] = 0;
   out_991196366611732438[156] = 0;
   out_991196366611732438[157] = 0;
   out_991196366611732438[158] = 0;
   out_991196366611732438[159] = 0;
   out_991196366611732438[160] = 0;
   out_991196366611732438[161] = 0;
   out_991196366611732438[162] = 0;
   out_991196366611732438[163] = 0;
   out_991196366611732438[164] = 0;
   out_991196366611732438[165] = 0;
   out_991196366611732438[166] = 0;
   out_991196366611732438[167] = 0;
   out_991196366611732438[168] = 0;
   out_991196366611732438[169] = 0;
   out_991196366611732438[170] = 0;
   out_991196366611732438[171] = 1;
   out_991196366611732438[172] = 0;
   out_991196366611732438[173] = 0;
   out_991196366611732438[174] = 0;
   out_991196366611732438[175] = 0;
   out_991196366611732438[176] = 0;
   out_991196366611732438[177] = 0;
   out_991196366611732438[178] = 0;
   out_991196366611732438[179] = 0;
   out_991196366611732438[180] = 0;
   out_991196366611732438[181] = 0;
   out_991196366611732438[182] = 0;
   out_991196366611732438[183] = 0;
   out_991196366611732438[184] = 0;
   out_991196366611732438[185] = 0;
   out_991196366611732438[186] = 0;
   out_991196366611732438[187] = 0;
   out_991196366611732438[188] = 0;
   out_991196366611732438[189] = 0;
   out_991196366611732438[190] = 1;
   out_991196366611732438[191] = 0;
   out_991196366611732438[192] = 0;
   out_991196366611732438[193] = 0;
   out_991196366611732438[194] = 0;
   out_991196366611732438[195] = 0;
   out_991196366611732438[196] = 0;
   out_991196366611732438[197] = 0;
   out_991196366611732438[198] = 0;
   out_991196366611732438[199] = 0;
   out_991196366611732438[200] = 0;
   out_991196366611732438[201] = 0;
   out_991196366611732438[202] = 0;
   out_991196366611732438[203] = 0;
   out_991196366611732438[204] = 0;
   out_991196366611732438[205] = 0;
   out_991196366611732438[206] = 0;
   out_991196366611732438[207] = 0;
   out_991196366611732438[208] = 0;
   out_991196366611732438[209] = 1;
   out_991196366611732438[210] = 0;
   out_991196366611732438[211] = 0;
   out_991196366611732438[212] = 0;
   out_991196366611732438[213] = 0;
   out_991196366611732438[214] = 0;
   out_991196366611732438[215] = 0;
   out_991196366611732438[216] = 0;
   out_991196366611732438[217] = 0;
   out_991196366611732438[218] = 0;
   out_991196366611732438[219] = 0;
   out_991196366611732438[220] = 0;
   out_991196366611732438[221] = 0;
   out_991196366611732438[222] = 0;
   out_991196366611732438[223] = 0;
   out_991196366611732438[224] = 0;
   out_991196366611732438[225] = 0;
   out_991196366611732438[226] = 0;
   out_991196366611732438[227] = 0;
   out_991196366611732438[228] = 1;
   out_991196366611732438[229] = 0;
   out_991196366611732438[230] = 0;
   out_991196366611732438[231] = 0;
   out_991196366611732438[232] = 0;
   out_991196366611732438[233] = 0;
   out_991196366611732438[234] = 0;
   out_991196366611732438[235] = 0;
   out_991196366611732438[236] = 0;
   out_991196366611732438[237] = 0;
   out_991196366611732438[238] = 0;
   out_991196366611732438[239] = 0;
   out_991196366611732438[240] = 0;
   out_991196366611732438[241] = 0;
   out_991196366611732438[242] = 0;
   out_991196366611732438[243] = 0;
   out_991196366611732438[244] = 0;
   out_991196366611732438[245] = 0;
   out_991196366611732438[246] = 0;
   out_991196366611732438[247] = 1;
   out_991196366611732438[248] = 0;
   out_991196366611732438[249] = 0;
   out_991196366611732438[250] = 0;
   out_991196366611732438[251] = 0;
   out_991196366611732438[252] = 0;
   out_991196366611732438[253] = 0;
   out_991196366611732438[254] = 0;
   out_991196366611732438[255] = 0;
   out_991196366611732438[256] = 0;
   out_991196366611732438[257] = 0;
   out_991196366611732438[258] = 0;
   out_991196366611732438[259] = 0;
   out_991196366611732438[260] = 0;
   out_991196366611732438[261] = 0;
   out_991196366611732438[262] = 0;
   out_991196366611732438[263] = 0;
   out_991196366611732438[264] = 0;
   out_991196366611732438[265] = 0;
   out_991196366611732438[266] = 1;
   out_991196366611732438[267] = 0;
   out_991196366611732438[268] = 0;
   out_991196366611732438[269] = 0;
   out_991196366611732438[270] = 0;
   out_991196366611732438[271] = 0;
   out_991196366611732438[272] = 0;
   out_991196366611732438[273] = 0;
   out_991196366611732438[274] = 0;
   out_991196366611732438[275] = 0;
   out_991196366611732438[276] = 0;
   out_991196366611732438[277] = 0;
   out_991196366611732438[278] = 0;
   out_991196366611732438[279] = 0;
   out_991196366611732438[280] = 0;
   out_991196366611732438[281] = 0;
   out_991196366611732438[282] = 0;
   out_991196366611732438[283] = 0;
   out_991196366611732438[284] = 0;
   out_991196366611732438[285] = 1;
   out_991196366611732438[286] = 0;
   out_991196366611732438[287] = 0;
   out_991196366611732438[288] = 0;
   out_991196366611732438[289] = 0;
   out_991196366611732438[290] = 0;
   out_991196366611732438[291] = 0;
   out_991196366611732438[292] = 0;
   out_991196366611732438[293] = 0;
   out_991196366611732438[294] = 0;
   out_991196366611732438[295] = 0;
   out_991196366611732438[296] = 0;
   out_991196366611732438[297] = 0;
   out_991196366611732438[298] = 0;
   out_991196366611732438[299] = 0;
   out_991196366611732438[300] = 0;
   out_991196366611732438[301] = 0;
   out_991196366611732438[302] = 0;
   out_991196366611732438[303] = 0;
   out_991196366611732438[304] = 1;
   out_991196366611732438[305] = 0;
   out_991196366611732438[306] = 0;
   out_991196366611732438[307] = 0;
   out_991196366611732438[308] = 0;
   out_991196366611732438[309] = 0;
   out_991196366611732438[310] = 0;
   out_991196366611732438[311] = 0;
   out_991196366611732438[312] = 0;
   out_991196366611732438[313] = 0;
   out_991196366611732438[314] = 0;
   out_991196366611732438[315] = 0;
   out_991196366611732438[316] = 0;
   out_991196366611732438[317] = 0;
   out_991196366611732438[318] = 0;
   out_991196366611732438[319] = 0;
   out_991196366611732438[320] = 0;
   out_991196366611732438[321] = 0;
   out_991196366611732438[322] = 0;
   out_991196366611732438[323] = 1;
}
void h_4(double *state, double *unused, double *out_266957885314239472) {
   out_266957885314239472[0] = state[6] + state[9];
   out_266957885314239472[1] = state[7] + state[10];
   out_266957885314239472[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_783507792502674714) {
   out_783507792502674714[0] = 0;
   out_783507792502674714[1] = 0;
   out_783507792502674714[2] = 0;
   out_783507792502674714[3] = 0;
   out_783507792502674714[4] = 0;
   out_783507792502674714[5] = 0;
   out_783507792502674714[6] = 1;
   out_783507792502674714[7] = 0;
   out_783507792502674714[8] = 0;
   out_783507792502674714[9] = 1;
   out_783507792502674714[10] = 0;
   out_783507792502674714[11] = 0;
   out_783507792502674714[12] = 0;
   out_783507792502674714[13] = 0;
   out_783507792502674714[14] = 0;
   out_783507792502674714[15] = 0;
   out_783507792502674714[16] = 0;
   out_783507792502674714[17] = 0;
   out_783507792502674714[18] = 0;
   out_783507792502674714[19] = 0;
   out_783507792502674714[20] = 0;
   out_783507792502674714[21] = 0;
   out_783507792502674714[22] = 0;
   out_783507792502674714[23] = 0;
   out_783507792502674714[24] = 0;
   out_783507792502674714[25] = 1;
   out_783507792502674714[26] = 0;
   out_783507792502674714[27] = 0;
   out_783507792502674714[28] = 1;
   out_783507792502674714[29] = 0;
   out_783507792502674714[30] = 0;
   out_783507792502674714[31] = 0;
   out_783507792502674714[32] = 0;
   out_783507792502674714[33] = 0;
   out_783507792502674714[34] = 0;
   out_783507792502674714[35] = 0;
   out_783507792502674714[36] = 0;
   out_783507792502674714[37] = 0;
   out_783507792502674714[38] = 0;
   out_783507792502674714[39] = 0;
   out_783507792502674714[40] = 0;
   out_783507792502674714[41] = 0;
   out_783507792502674714[42] = 0;
   out_783507792502674714[43] = 0;
   out_783507792502674714[44] = 1;
   out_783507792502674714[45] = 0;
   out_783507792502674714[46] = 0;
   out_783507792502674714[47] = 1;
   out_783507792502674714[48] = 0;
   out_783507792502674714[49] = 0;
   out_783507792502674714[50] = 0;
   out_783507792502674714[51] = 0;
   out_783507792502674714[52] = 0;
   out_783507792502674714[53] = 0;
}
void h_10(double *state, double *unused, double *out_855950883351616434) {
   out_855950883351616434[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_855950883351616434[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_855950883351616434[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2937371190214589252) {
   out_2937371190214589252[0] = 0;
   out_2937371190214589252[1] = 9.8100000000000005*cos(state[1]);
   out_2937371190214589252[2] = 0;
   out_2937371190214589252[3] = 0;
   out_2937371190214589252[4] = -state[8];
   out_2937371190214589252[5] = state[7];
   out_2937371190214589252[6] = 0;
   out_2937371190214589252[7] = state[5];
   out_2937371190214589252[8] = -state[4];
   out_2937371190214589252[9] = 0;
   out_2937371190214589252[10] = 0;
   out_2937371190214589252[11] = 0;
   out_2937371190214589252[12] = 1;
   out_2937371190214589252[13] = 0;
   out_2937371190214589252[14] = 0;
   out_2937371190214589252[15] = 1;
   out_2937371190214589252[16] = 0;
   out_2937371190214589252[17] = 0;
   out_2937371190214589252[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2937371190214589252[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2937371190214589252[20] = 0;
   out_2937371190214589252[21] = state[8];
   out_2937371190214589252[22] = 0;
   out_2937371190214589252[23] = -state[6];
   out_2937371190214589252[24] = -state[5];
   out_2937371190214589252[25] = 0;
   out_2937371190214589252[26] = state[3];
   out_2937371190214589252[27] = 0;
   out_2937371190214589252[28] = 0;
   out_2937371190214589252[29] = 0;
   out_2937371190214589252[30] = 0;
   out_2937371190214589252[31] = 1;
   out_2937371190214589252[32] = 0;
   out_2937371190214589252[33] = 0;
   out_2937371190214589252[34] = 1;
   out_2937371190214589252[35] = 0;
   out_2937371190214589252[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2937371190214589252[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2937371190214589252[38] = 0;
   out_2937371190214589252[39] = -state[7];
   out_2937371190214589252[40] = state[6];
   out_2937371190214589252[41] = 0;
   out_2937371190214589252[42] = state[4];
   out_2937371190214589252[43] = -state[3];
   out_2937371190214589252[44] = 0;
   out_2937371190214589252[45] = 0;
   out_2937371190214589252[46] = 0;
   out_2937371190214589252[47] = 0;
   out_2937371190214589252[48] = 0;
   out_2937371190214589252[49] = 0;
   out_2937371190214589252[50] = 1;
   out_2937371190214589252[51] = 0;
   out_2937371190214589252[52] = 0;
   out_2937371190214589252[53] = 1;
}
void h_13(double *state, double *unused, double *out_4008961713645120831) {
   out_4008961713645120831[0] = state[3];
   out_4008961713645120831[1] = state[4];
   out_4008961713645120831[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3995781617835007515) {
   out_3995781617835007515[0] = 0;
   out_3995781617835007515[1] = 0;
   out_3995781617835007515[2] = 0;
   out_3995781617835007515[3] = 1;
   out_3995781617835007515[4] = 0;
   out_3995781617835007515[5] = 0;
   out_3995781617835007515[6] = 0;
   out_3995781617835007515[7] = 0;
   out_3995781617835007515[8] = 0;
   out_3995781617835007515[9] = 0;
   out_3995781617835007515[10] = 0;
   out_3995781617835007515[11] = 0;
   out_3995781617835007515[12] = 0;
   out_3995781617835007515[13] = 0;
   out_3995781617835007515[14] = 0;
   out_3995781617835007515[15] = 0;
   out_3995781617835007515[16] = 0;
   out_3995781617835007515[17] = 0;
   out_3995781617835007515[18] = 0;
   out_3995781617835007515[19] = 0;
   out_3995781617835007515[20] = 0;
   out_3995781617835007515[21] = 0;
   out_3995781617835007515[22] = 1;
   out_3995781617835007515[23] = 0;
   out_3995781617835007515[24] = 0;
   out_3995781617835007515[25] = 0;
   out_3995781617835007515[26] = 0;
   out_3995781617835007515[27] = 0;
   out_3995781617835007515[28] = 0;
   out_3995781617835007515[29] = 0;
   out_3995781617835007515[30] = 0;
   out_3995781617835007515[31] = 0;
   out_3995781617835007515[32] = 0;
   out_3995781617835007515[33] = 0;
   out_3995781617835007515[34] = 0;
   out_3995781617835007515[35] = 0;
   out_3995781617835007515[36] = 0;
   out_3995781617835007515[37] = 0;
   out_3995781617835007515[38] = 0;
   out_3995781617835007515[39] = 0;
   out_3995781617835007515[40] = 0;
   out_3995781617835007515[41] = 1;
   out_3995781617835007515[42] = 0;
   out_3995781617835007515[43] = 0;
   out_3995781617835007515[44] = 0;
   out_3995781617835007515[45] = 0;
   out_3995781617835007515[46] = 0;
   out_3995781617835007515[47] = 0;
   out_3995781617835007515[48] = 0;
   out_3995781617835007515[49] = 0;
   out_3995781617835007515[50] = 0;
   out_3995781617835007515[51] = 0;
   out_3995781617835007515[52] = 0;
   out_3995781617835007515[53] = 0;
}
void h_14(double *state, double *unused, double *out_1349514513743311848) {
   out_1349514513743311848[0] = state[6];
   out_1349514513743311848[1] = state[7];
   out_1349514513743311848[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2299280639792697582) {
   out_2299280639792697582[0] = 0;
   out_2299280639792697582[1] = 0;
   out_2299280639792697582[2] = 0;
   out_2299280639792697582[3] = 0;
   out_2299280639792697582[4] = 0;
   out_2299280639792697582[5] = 0;
   out_2299280639792697582[6] = 1;
   out_2299280639792697582[7] = 0;
   out_2299280639792697582[8] = 0;
   out_2299280639792697582[9] = 0;
   out_2299280639792697582[10] = 0;
   out_2299280639792697582[11] = 0;
   out_2299280639792697582[12] = 0;
   out_2299280639792697582[13] = 0;
   out_2299280639792697582[14] = 0;
   out_2299280639792697582[15] = 0;
   out_2299280639792697582[16] = 0;
   out_2299280639792697582[17] = 0;
   out_2299280639792697582[18] = 0;
   out_2299280639792697582[19] = 0;
   out_2299280639792697582[20] = 0;
   out_2299280639792697582[21] = 0;
   out_2299280639792697582[22] = 0;
   out_2299280639792697582[23] = 0;
   out_2299280639792697582[24] = 0;
   out_2299280639792697582[25] = 1;
   out_2299280639792697582[26] = 0;
   out_2299280639792697582[27] = 0;
   out_2299280639792697582[28] = 0;
   out_2299280639792697582[29] = 0;
   out_2299280639792697582[30] = 0;
   out_2299280639792697582[31] = 0;
   out_2299280639792697582[32] = 0;
   out_2299280639792697582[33] = 0;
   out_2299280639792697582[34] = 0;
   out_2299280639792697582[35] = 0;
   out_2299280639792697582[36] = 0;
   out_2299280639792697582[37] = 0;
   out_2299280639792697582[38] = 0;
   out_2299280639792697582[39] = 0;
   out_2299280639792697582[40] = 0;
   out_2299280639792697582[41] = 0;
   out_2299280639792697582[42] = 0;
   out_2299280639792697582[43] = 0;
   out_2299280639792697582[44] = 1;
   out_2299280639792697582[45] = 0;
   out_2299280639792697582[46] = 0;
   out_2299280639792697582[47] = 0;
   out_2299280639792697582[48] = 0;
   out_2299280639792697582[49] = 0;
   out_2299280639792697582[50] = 0;
   out_2299280639792697582[51] = 0;
   out_2299280639792697582[52] = 0;
   out_2299280639792697582[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2043414364683072017) {
  err_fun(nom_x, delta_x, out_2043414364683072017);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_80121272565006798) {
  inv_err_fun(nom_x, true_x, out_80121272565006798);
}
void pose_H_mod_fun(double *state, double *out_2988299417341232858) {
  H_mod_fun(state, out_2988299417341232858);
}
void pose_f_fun(double *state, double dt, double *out_265308954414231447) {
  f_fun(state,  dt, out_265308954414231447);
}
void pose_F_fun(double *state, double dt, double *out_991196366611732438) {
  F_fun(state,  dt, out_991196366611732438);
}
void pose_h_4(double *state, double *unused, double *out_266957885314239472) {
  h_4(state, unused, out_266957885314239472);
}
void pose_H_4(double *state, double *unused, double *out_783507792502674714) {
  H_4(state, unused, out_783507792502674714);
}
void pose_h_10(double *state, double *unused, double *out_855950883351616434) {
  h_10(state, unused, out_855950883351616434);
}
void pose_H_10(double *state, double *unused, double *out_2937371190214589252) {
  H_10(state, unused, out_2937371190214589252);
}
void pose_h_13(double *state, double *unused, double *out_4008961713645120831) {
  h_13(state, unused, out_4008961713645120831);
}
void pose_H_13(double *state, double *unused, double *out_3995781617835007515) {
  H_13(state, unused, out_3995781617835007515);
}
void pose_h_14(double *state, double *unused, double *out_1349514513743311848) {
  h_14(state, unused, out_1349514513743311848);
}
void pose_H_14(double *state, double *unused, double *out_2299280639792697582) {
  H_14(state, unused, out_2299280639792697582);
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
