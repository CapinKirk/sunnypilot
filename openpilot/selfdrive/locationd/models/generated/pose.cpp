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
void err_fun(double *nom_x, double *delta_x, double *out_5277084205385902144) {
   out_5277084205385902144[0] = delta_x[0] + nom_x[0];
   out_5277084205385902144[1] = delta_x[1] + nom_x[1];
   out_5277084205385902144[2] = delta_x[2] + nom_x[2];
   out_5277084205385902144[3] = delta_x[3] + nom_x[3];
   out_5277084205385902144[4] = delta_x[4] + nom_x[4];
   out_5277084205385902144[5] = delta_x[5] + nom_x[5];
   out_5277084205385902144[6] = delta_x[6] + nom_x[6];
   out_5277084205385902144[7] = delta_x[7] + nom_x[7];
   out_5277084205385902144[8] = delta_x[8] + nom_x[8];
   out_5277084205385902144[9] = delta_x[9] + nom_x[9];
   out_5277084205385902144[10] = delta_x[10] + nom_x[10];
   out_5277084205385902144[11] = delta_x[11] + nom_x[11];
   out_5277084205385902144[12] = delta_x[12] + nom_x[12];
   out_5277084205385902144[13] = delta_x[13] + nom_x[13];
   out_5277084205385902144[14] = delta_x[14] + nom_x[14];
   out_5277084205385902144[15] = delta_x[15] + nom_x[15];
   out_5277084205385902144[16] = delta_x[16] + nom_x[16];
   out_5277084205385902144[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1508525882803924963) {
   out_1508525882803924963[0] = -nom_x[0] + true_x[0];
   out_1508525882803924963[1] = -nom_x[1] + true_x[1];
   out_1508525882803924963[2] = -nom_x[2] + true_x[2];
   out_1508525882803924963[3] = -nom_x[3] + true_x[3];
   out_1508525882803924963[4] = -nom_x[4] + true_x[4];
   out_1508525882803924963[5] = -nom_x[5] + true_x[5];
   out_1508525882803924963[6] = -nom_x[6] + true_x[6];
   out_1508525882803924963[7] = -nom_x[7] + true_x[7];
   out_1508525882803924963[8] = -nom_x[8] + true_x[8];
   out_1508525882803924963[9] = -nom_x[9] + true_x[9];
   out_1508525882803924963[10] = -nom_x[10] + true_x[10];
   out_1508525882803924963[11] = -nom_x[11] + true_x[11];
   out_1508525882803924963[12] = -nom_x[12] + true_x[12];
   out_1508525882803924963[13] = -nom_x[13] + true_x[13];
   out_1508525882803924963[14] = -nom_x[14] + true_x[14];
   out_1508525882803924963[15] = -nom_x[15] + true_x[15];
   out_1508525882803924963[16] = -nom_x[16] + true_x[16];
   out_1508525882803924963[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6800340807580627386) {
   out_6800340807580627386[0] = 1.0;
   out_6800340807580627386[1] = 0.0;
   out_6800340807580627386[2] = 0.0;
   out_6800340807580627386[3] = 0.0;
   out_6800340807580627386[4] = 0.0;
   out_6800340807580627386[5] = 0.0;
   out_6800340807580627386[6] = 0.0;
   out_6800340807580627386[7] = 0.0;
   out_6800340807580627386[8] = 0.0;
   out_6800340807580627386[9] = 0.0;
   out_6800340807580627386[10] = 0.0;
   out_6800340807580627386[11] = 0.0;
   out_6800340807580627386[12] = 0.0;
   out_6800340807580627386[13] = 0.0;
   out_6800340807580627386[14] = 0.0;
   out_6800340807580627386[15] = 0.0;
   out_6800340807580627386[16] = 0.0;
   out_6800340807580627386[17] = 0.0;
   out_6800340807580627386[18] = 0.0;
   out_6800340807580627386[19] = 1.0;
   out_6800340807580627386[20] = 0.0;
   out_6800340807580627386[21] = 0.0;
   out_6800340807580627386[22] = 0.0;
   out_6800340807580627386[23] = 0.0;
   out_6800340807580627386[24] = 0.0;
   out_6800340807580627386[25] = 0.0;
   out_6800340807580627386[26] = 0.0;
   out_6800340807580627386[27] = 0.0;
   out_6800340807580627386[28] = 0.0;
   out_6800340807580627386[29] = 0.0;
   out_6800340807580627386[30] = 0.0;
   out_6800340807580627386[31] = 0.0;
   out_6800340807580627386[32] = 0.0;
   out_6800340807580627386[33] = 0.0;
   out_6800340807580627386[34] = 0.0;
   out_6800340807580627386[35] = 0.0;
   out_6800340807580627386[36] = 0.0;
   out_6800340807580627386[37] = 0.0;
   out_6800340807580627386[38] = 1.0;
   out_6800340807580627386[39] = 0.0;
   out_6800340807580627386[40] = 0.0;
   out_6800340807580627386[41] = 0.0;
   out_6800340807580627386[42] = 0.0;
   out_6800340807580627386[43] = 0.0;
   out_6800340807580627386[44] = 0.0;
   out_6800340807580627386[45] = 0.0;
   out_6800340807580627386[46] = 0.0;
   out_6800340807580627386[47] = 0.0;
   out_6800340807580627386[48] = 0.0;
   out_6800340807580627386[49] = 0.0;
   out_6800340807580627386[50] = 0.0;
   out_6800340807580627386[51] = 0.0;
   out_6800340807580627386[52] = 0.0;
   out_6800340807580627386[53] = 0.0;
   out_6800340807580627386[54] = 0.0;
   out_6800340807580627386[55] = 0.0;
   out_6800340807580627386[56] = 0.0;
   out_6800340807580627386[57] = 1.0;
   out_6800340807580627386[58] = 0.0;
   out_6800340807580627386[59] = 0.0;
   out_6800340807580627386[60] = 0.0;
   out_6800340807580627386[61] = 0.0;
   out_6800340807580627386[62] = 0.0;
   out_6800340807580627386[63] = 0.0;
   out_6800340807580627386[64] = 0.0;
   out_6800340807580627386[65] = 0.0;
   out_6800340807580627386[66] = 0.0;
   out_6800340807580627386[67] = 0.0;
   out_6800340807580627386[68] = 0.0;
   out_6800340807580627386[69] = 0.0;
   out_6800340807580627386[70] = 0.0;
   out_6800340807580627386[71] = 0.0;
   out_6800340807580627386[72] = 0.0;
   out_6800340807580627386[73] = 0.0;
   out_6800340807580627386[74] = 0.0;
   out_6800340807580627386[75] = 0.0;
   out_6800340807580627386[76] = 1.0;
   out_6800340807580627386[77] = 0.0;
   out_6800340807580627386[78] = 0.0;
   out_6800340807580627386[79] = 0.0;
   out_6800340807580627386[80] = 0.0;
   out_6800340807580627386[81] = 0.0;
   out_6800340807580627386[82] = 0.0;
   out_6800340807580627386[83] = 0.0;
   out_6800340807580627386[84] = 0.0;
   out_6800340807580627386[85] = 0.0;
   out_6800340807580627386[86] = 0.0;
   out_6800340807580627386[87] = 0.0;
   out_6800340807580627386[88] = 0.0;
   out_6800340807580627386[89] = 0.0;
   out_6800340807580627386[90] = 0.0;
   out_6800340807580627386[91] = 0.0;
   out_6800340807580627386[92] = 0.0;
   out_6800340807580627386[93] = 0.0;
   out_6800340807580627386[94] = 0.0;
   out_6800340807580627386[95] = 1.0;
   out_6800340807580627386[96] = 0.0;
   out_6800340807580627386[97] = 0.0;
   out_6800340807580627386[98] = 0.0;
   out_6800340807580627386[99] = 0.0;
   out_6800340807580627386[100] = 0.0;
   out_6800340807580627386[101] = 0.0;
   out_6800340807580627386[102] = 0.0;
   out_6800340807580627386[103] = 0.0;
   out_6800340807580627386[104] = 0.0;
   out_6800340807580627386[105] = 0.0;
   out_6800340807580627386[106] = 0.0;
   out_6800340807580627386[107] = 0.0;
   out_6800340807580627386[108] = 0.0;
   out_6800340807580627386[109] = 0.0;
   out_6800340807580627386[110] = 0.0;
   out_6800340807580627386[111] = 0.0;
   out_6800340807580627386[112] = 0.0;
   out_6800340807580627386[113] = 0.0;
   out_6800340807580627386[114] = 1.0;
   out_6800340807580627386[115] = 0.0;
   out_6800340807580627386[116] = 0.0;
   out_6800340807580627386[117] = 0.0;
   out_6800340807580627386[118] = 0.0;
   out_6800340807580627386[119] = 0.0;
   out_6800340807580627386[120] = 0.0;
   out_6800340807580627386[121] = 0.0;
   out_6800340807580627386[122] = 0.0;
   out_6800340807580627386[123] = 0.0;
   out_6800340807580627386[124] = 0.0;
   out_6800340807580627386[125] = 0.0;
   out_6800340807580627386[126] = 0.0;
   out_6800340807580627386[127] = 0.0;
   out_6800340807580627386[128] = 0.0;
   out_6800340807580627386[129] = 0.0;
   out_6800340807580627386[130] = 0.0;
   out_6800340807580627386[131] = 0.0;
   out_6800340807580627386[132] = 0.0;
   out_6800340807580627386[133] = 1.0;
   out_6800340807580627386[134] = 0.0;
   out_6800340807580627386[135] = 0.0;
   out_6800340807580627386[136] = 0.0;
   out_6800340807580627386[137] = 0.0;
   out_6800340807580627386[138] = 0.0;
   out_6800340807580627386[139] = 0.0;
   out_6800340807580627386[140] = 0.0;
   out_6800340807580627386[141] = 0.0;
   out_6800340807580627386[142] = 0.0;
   out_6800340807580627386[143] = 0.0;
   out_6800340807580627386[144] = 0.0;
   out_6800340807580627386[145] = 0.0;
   out_6800340807580627386[146] = 0.0;
   out_6800340807580627386[147] = 0.0;
   out_6800340807580627386[148] = 0.0;
   out_6800340807580627386[149] = 0.0;
   out_6800340807580627386[150] = 0.0;
   out_6800340807580627386[151] = 0.0;
   out_6800340807580627386[152] = 1.0;
   out_6800340807580627386[153] = 0.0;
   out_6800340807580627386[154] = 0.0;
   out_6800340807580627386[155] = 0.0;
   out_6800340807580627386[156] = 0.0;
   out_6800340807580627386[157] = 0.0;
   out_6800340807580627386[158] = 0.0;
   out_6800340807580627386[159] = 0.0;
   out_6800340807580627386[160] = 0.0;
   out_6800340807580627386[161] = 0.0;
   out_6800340807580627386[162] = 0.0;
   out_6800340807580627386[163] = 0.0;
   out_6800340807580627386[164] = 0.0;
   out_6800340807580627386[165] = 0.0;
   out_6800340807580627386[166] = 0.0;
   out_6800340807580627386[167] = 0.0;
   out_6800340807580627386[168] = 0.0;
   out_6800340807580627386[169] = 0.0;
   out_6800340807580627386[170] = 0.0;
   out_6800340807580627386[171] = 1.0;
   out_6800340807580627386[172] = 0.0;
   out_6800340807580627386[173] = 0.0;
   out_6800340807580627386[174] = 0.0;
   out_6800340807580627386[175] = 0.0;
   out_6800340807580627386[176] = 0.0;
   out_6800340807580627386[177] = 0.0;
   out_6800340807580627386[178] = 0.0;
   out_6800340807580627386[179] = 0.0;
   out_6800340807580627386[180] = 0.0;
   out_6800340807580627386[181] = 0.0;
   out_6800340807580627386[182] = 0.0;
   out_6800340807580627386[183] = 0.0;
   out_6800340807580627386[184] = 0.0;
   out_6800340807580627386[185] = 0.0;
   out_6800340807580627386[186] = 0.0;
   out_6800340807580627386[187] = 0.0;
   out_6800340807580627386[188] = 0.0;
   out_6800340807580627386[189] = 0.0;
   out_6800340807580627386[190] = 1.0;
   out_6800340807580627386[191] = 0.0;
   out_6800340807580627386[192] = 0.0;
   out_6800340807580627386[193] = 0.0;
   out_6800340807580627386[194] = 0.0;
   out_6800340807580627386[195] = 0.0;
   out_6800340807580627386[196] = 0.0;
   out_6800340807580627386[197] = 0.0;
   out_6800340807580627386[198] = 0.0;
   out_6800340807580627386[199] = 0.0;
   out_6800340807580627386[200] = 0.0;
   out_6800340807580627386[201] = 0.0;
   out_6800340807580627386[202] = 0.0;
   out_6800340807580627386[203] = 0.0;
   out_6800340807580627386[204] = 0.0;
   out_6800340807580627386[205] = 0.0;
   out_6800340807580627386[206] = 0.0;
   out_6800340807580627386[207] = 0.0;
   out_6800340807580627386[208] = 0.0;
   out_6800340807580627386[209] = 1.0;
   out_6800340807580627386[210] = 0.0;
   out_6800340807580627386[211] = 0.0;
   out_6800340807580627386[212] = 0.0;
   out_6800340807580627386[213] = 0.0;
   out_6800340807580627386[214] = 0.0;
   out_6800340807580627386[215] = 0.0;
   out_6800340807580627386[216] = 0.0;
   out_6800340807580627386[217] = 0.0;
   out_6800340807580627386[218] = 0.0;
   out_6800340807580627386[219] = 0.0;
   out_6800340807580627386[220] = 0.0;
   out_6800340807580627386[221] = 0.0;
   out_6800340807580627386[222] = 0.0;
   out_6800340807580627386[223] = 0.0;
   out_6800340807580627386[224] = 0.0;
   out_6800340807580627386[225] = 0.0;
   out_6800340807580627386[226] = 0.0;
   out_6800340807580627386[227] = 0.0;
   out_6800340807580627386[228] = 1.0;
   out_6800340807580627386[229] = 0.0;
   out_6800340807580627386[230] = 0.0;
   out_6800340807580627386[231] = 0.0;
   out_6800340807580627386[232] = 0.0;
   out_6800340807580627386[233] = 0.0;
   out_6800340807580627386[234] = 0.0;
   out_6800340807580627386[235] = 0.0;
   out_6800340807580627386[236] = 0.0;
   out_6800340807580627386[237] = 0.0;
   out_6800340807580627386[238] = 0.0;
   out_6800340807580627386[239] = 0.0;
   out_6800340807580627386[240] = 0.0;
   out_6800340807580627386[241] = 0.0;
   out_6800340807580627386[242] = 0.0;
   out_6800340807580627386[243] = 0.0;
   out_6800340807580627386[244] = 0.0;
   out_6800340807580627386[245] = 0.0;
   out_6800340807580627386[246] = 0.0;
   out_6800340807580627386[247] = 1.0;
   out_6800340807580627386[248] = 0.0;
   out_6800340807580627386[249] = 0.0;
   out_6800340807580627386[250] = 0.0;
   out_6800340807580627386[251] = 0.0;
   out_6800340807580627386[252] = 0.0;
   out_6800340807580627386[253] = 0.0;
   out_6800340807580627386[254] = 0.0;
   out_6800340807580627386[255] = 0.0;
   out_6800340807580627386[256] = 0.0;
   out_6800340807580627386[257] = 0.0;
   out_6800340807580627386[258] = 0.0;
   out_6800340807580627386[259] = 0.0;
   out_6800340807580627386[260] = 0.0;
   out_6800340807580627386[261] = 0.0;
   out_6800340807580627386[262] = 0.0;
   out_6800340807580627386[263] = 0.0;
   out_6800340807580627386[264] = 0.0;
   out_6800340807580627386[265] = 0.0;
   out_6800340807580627386[266] = 1.0;
   out_6800340807580627386[267] = 0.0;
   out_6800340807580627386[268] = 0.0;
   out_6800340807580627386[269] = 0.0;
   out_6800340807580627386[270] = 0.0;
   out_6800340807580627386[271] = 0.0;
   out_6800340807580627386[272] = 0.0;
   out_6800340807580627386[273] = 0.0;
   out_6800340807580627386[274] = 0.0;
   out_6800340807580627386[275] = 0.0;
   out_6800340807580627386[276] = 0.0;
   out_6800340807580627386[277] = 0.0;
   out_6800340807580627386[278] = 0.0;
   out_6800340807580627386[279] = 0.0;
   out_6800340807580627386[280] = 0.0;
   out_6800340807580627386[281] = 0.0;
   out_6800340807580627386[282] = 0.0;
   out_6800340807580627386[283] = 0.0;
   out_6800340807580627386[284] = 0.0;
   out_6800340807580627386[285] = 1.0;
   out_6800340807580627386[286] = 0.0;
   out_6800340807580627386[287] = 0.0;
   out_6800340807580627386[288] = 0.0;
   out_6800340807580627386[289] = 0.0;
   out_6800340807580627386[290] = 0.0;
   out_6800340807580627386[291] = 0.0;
   out_6800340807580627386[292] = 0.0;
   out_6800340807580627386[293] = 0.0;
   out_6800340807580627386[294] = 0.0;
   out_6800340807580627386[295] = 0.0;
   out_6800340807580627386[296] = 0.0;
   out_6800340807580627386[297] = 0.0;
   out_6800340807580627386[298] = 0.0;
   out_6800340807580627386[299] = 0.0;
   out_6800340807580627386[300] = 0.0;
   out_6800340807580627386[301] = 0.0;
   out_6800340807580627386[302] = 0.0;
   out_6800340807580627386[303] = 0.0;
   out_6800340807580627386[304] = 1.0;
   out_6800340807580627386[305] = 0.0;
   out_6800340807580627386[306] = 0.0;
   out_6800340807580627386[307] = 0.0;
   out_6800340807580627386[308] = 0.0;
   out_6800340807580627386[309] = 0.0;
   out_6800340807580627386[310] = 0.0;
   out_6800340807580627386[311] = 0.0;
   out_6800340807580627386[312] = 0.0;
   out_6800340807580627386[313] = 0.0;
   out_6800340807580627386[314] = 0.0;
   out_6800340807580627386[315] = 0.0;
   out_6800340807580627386[316] = 0.0;
   out_6800340807580627386[317] = 0.0;
   out_6800340807580627386[318] = 0.0;
   out_6800340807580627386[319] = 0.0;
   out_6800340807580627386[320] = 0.0;
   out_6800340807580627386[321] = 0.0;
   out_6800340807580627386[322] = 0.0;
   out_6800340807580627386[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1867933193051537359) {
   out_1867933193051537359[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1867933193051537359[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1867933193051537359[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1867933193051537359[3] = dt*state[12] + state[3];
   out_1867933193051537359[4] = dt*state[13] + state[4];
   out_1867933193051537359[5] = dt*state[14] + state[5];
   out_1867933193051537359[6] = state[6];
   out_1867933193051537359[7] = state[7];
   out_1867933193051537359[8] = state[8];
   out_1867933193051537359[9] = state[9];
   out_1867933193051537359[10] = state[10];
   out_1867933193051537359[11] = state[11];
   out_1867933193051537359[12] = state[12];
   out_1867933193051537359[13] = state[13];
   out_1867933193051537359[14] = state[14];
   out_1867933193051537359[15] = state[15];
   out_1867933193051537359[16] = state[16];
   out_1867933193051537359[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3916029550870332888) {
   out_3916029550870332888[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3916029550870332888[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3916029550870332888[2] = 0;
   out_3916029550870332888[3] = 0;
   out_3916029550870332888[4] = 0;
   out_3916029550870332888[5] = 0;
   out_3916029550870332888[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3916029550870332888[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3916029550870332888[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3916029550870332888[9] = 0;
   out_3916029550870332888[10] = 0;
   out_3916029550870332888[11] = 0;
   out_3916029550870332888[12] = 0;
   out_3916029550870332888[13] = 0;
   out_3916029550870332888[14] = 0;
   out_3916029550870332888[15] = 0;
   out_3916029550870332888[16] = 0;
   out_3916029550870332888[17] = 0;
   out_3916029550870332888[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3916029550870332888[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3916029550870332888[20] = 0;
   out_3916029550870332888[21] = 0;
   out_3916029550870332888[22] = 0;
   out_3916029550870332888[23] = 0;
   out_3916029550870332888[24] = 0;
   out_3916029550870332888[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3916029550870332888[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3916029550870332888[27] = 0;
   out_3916029550870332888[28] = 0;
   out_3916029550870332888[29] = 0;
   out_3916029550870332888[30] = 0;
   out_3916029550870332888[31] = 0;
   out_3916029550870332888[32] = 0;
   out_3916029550870332888[33] = 0;
   out_3916029550870332888[34] = 0;
   out_3916029550870332888[35] = 0;
   out_3916029550870332888[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3916029550870332888[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3916029550870332888[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3916029550870332888[39] = 0;
   out_3916029550870332888[40] = 0;
   out_3916029550870332888[41] = 0;
   out_3916029550870332888[42] = 0;
   out_3916029550870332888[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3916029550870332888[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3916029550870332888[45] = 0;
   out_3916029550870332888[46] = 0;
   out_3916029550870332888[47] = 0;
   out_3916029550870332888[48] = 0;
   out_3916029550870332888[49] = 0;
   out_3916029550870332888[50] = 0;
   out_3916029550870332888[51] = 0;
   out_3916029550870332888[52] = 0;
   out_3916029550870332888[53] = 0;
   out_3916029550870332888[54] = 0;
   out_3916029550870332888[55] = 0;
   out_3916029550870332888[56] = 0;
   out_3916029550870332888[57] = 1;
   out_3916029550870332888[58] = 0;
   out_3916029550870332888[59] = 0;
   out_3916029550870332888[60] = 0;
   out_3916029550870332888[61] = 0;
   out_3916029550870332888[62] = 0;
   out_3916029550870332888[63] = 0;
   out_3916029550870332888[64] = 0;
   out_3916029550870332888[65] = 0;
   out_3916029550870332888[66] = dt;
   out_3916029550870332888[67] = 0;
   out_3916029550870332888[68] = 0;
   out_3916029550870332888[69] = 0;
   out_3916029550870332888[70] = 0;
   out_3916029550870332888[71] = 0;
   out_3916029550870332888[72] = 0;
   out_3916029550870332888[73] = 0;
   out_3916029550870332888[74] = 0;
   out_3916029550870332888[75] = 0;
   out_3916029550870332888[76] = 1;
   out_3916029550870332888[77] = 0;
   out_3916029550870332888[78] = 0;
   out_3916029550870332888[79] = 0;
   out_3916029550870332888[80] = 0;
   out_3916029550870332888[81] = 0;
   out_3916029550870332888[82] = 0;
   out_3916029550870332888[83] = 0;
   out_3916029550870332888[84] = 0;
   out_3916029550870332888[85] = dt;
   out_3916029550870332888[86] = 0;
   out_3916029550870332888[87] = 0;
   out_3916029550870332888[88] = 0;
   out_3916029550870332888[89] = 0;
   out_3916029550870332888[90] = 0;
   out_3916029550870332888[91] = 0;
   out_3916029550870332888[92] = 0;
   out_3916029550870332888[93] = 0;
   out_3916029550870332888[94] = 0;
   out_3916029550870332888[95] = 1;
   out_3916029550870332888[96] = 0;
   out_3916029550870332888[97] = 0;
   out_3916029550870332888[98] = 0;
   out_3916029550870332888[99] = 0;
   out_3916029550870332888[100] = 0;
   out_3916029550870332888[101] = 0;
   out_3916029550870332888[102] = 0;
   out_3916029550870332888[103] = 0;
   out_3916029550870332888[104] = dt;
   out_3916029550870332888[105] = 0;
   out_3916029550870332888[106] = 0;
   out_3916029550870332888[107] = 0;
   out_3916029550870332888[108] = 0;
   out_3916029550870332888[109] = 0;
   out_3916029550870332888[110] = 0;
   out_3916029550870332888[111] = 0;
   out_3916029550870332888[112] = 0;
   out_3916029550870332888[113] = 0;
   out_3916029550870332888[114] = 1;
   out_3916029550870332888[115] = 0;
   out_3916029550870332888[116] = 0;
   out_3916029550870332888[117] = 0;
   out_3916029550870332888[118] = 0;
   out_3916029550870332888[119] = 0;
   out_3916029550870332888[120] = 0;
   out_3916029550870332888[121] = 0;
   out_3916029550870332888[122] = 0;
   out_3916029550870332888[123] = 0;
   out_3916029550870332888[124] = 0;
   out_3916029550870332888[125] = 0;
   out_3916029550870332888[126] = 0;
   out_3916029550870332888[127] = 0;
   out_3916029550870332888[128] = 0;
   out_3916029550870332888[129] = 0;
   out_3916029550870332888[130] = 0;
   out_3916029550870332888[131] = 0;
   out_3916029550870332888[132] = 0;
   out_3916029550870332888[133] = 1;
   out_3916029550870332888[134] = 0;
   out_3916029550870332888[135] = 0;
   out_3916029550870332888[136] = 0;
   out_3916029550870332888[137] = 0;
   out_3916029550870332888[138] = 0;
   out_3916029550870332888[139] = 0;
   out_3916029550870332888[140] = 0;
   out_3916029550870332888[141] = 0;
   out_3916029550870332888[142] = 0;
   out_3916029550870332888[143] = 0;
   out_3916029550870332888[144] = 0;
   out_3916029550870332888[145] = 0;
   out_3916029550870332888[146] = 0;
   out_3916029550870332888[147] = 0;
   out_3916029550870332888[148] = 0;
   out_3916029550870332888[149] = 0;
   out_3916029550870332888[150] = 0;
   out_3916029550870332888[151] = 0;
   out_3916029550870332888[152] = 1;
   out_3916029550870332888[153] = 0;
   out_3916029550870332888[154] = 0;
   out_3916029550870332888[155] = 0;
   out_3916029550870332888[156] = 0;
   out_3916029550870332888[157] = 0;
   out_3916029550870332888[158] = 0;
   out_3916029550870332888[159] = 0;
   out_3916029550870332888[160] = 0;
   out_3916029550870332888[161] = 0;
   out_3916029550870332888[162] = 0;
   out_3916029550870332888[163] = 0;
   out_3916029550870332888[164] = 0;
   out_3916029550870332888[165] = 0;
   out_3916029550870332888[166] = 0;
   out_3916029550870332888[167] = 0;
   out_3916029550870332888[168] = 0;
   out_3916029550870332888[169] = 0;
   out_3916029550870332888[170] = 0;
   out_3916029550870332888[171] = 1;
   out_3916029550870332888[172] = 0;
   out_3916029550870332888[173] = 0;
   out_3916029550870332888[174] = 0;
   out_3916029550870332888[175] = 0;
   out_3916029550870332888[176] = 0;
   out_3916029550870332888[177] = 0;
   out_3916029550870332888[178] = 0;
   out_3916029550870332888[179] = 0;
   out_3916029550870332888[180] = 0;
   out_3916029550870332888[181] = 0;
   out_3916029550870332888[182] = 0;
   out_3916029550870332888[183] = 0;
   out_3916029550870332888[184] = 0;
   out_3916029550870332888[185] = 0;
   out_3916029550870332888[186] = 0;
   out_3916029550870332888[187] = 0;
   out_3916029550870332888[188] = 0;
   out_3916029550870332888[189] = 0;
   out_3916029550870332888[190] = 1;
   out_3916029550870332888[191] = 0;
   out_3916029550870332888[192] = 0;
   out_3916029550870332888[193] = 0;
   out_3916029550870332888[194] = 0;
   out_3916029550870332888[195] = 0;
   out_3916029550870332888[196] = 0;
   out_3916029550870332888[197] = 0;
   out_3916029550870332888[198] = 0;
   out_3916029550870332888[199] = 0;
   out_3916029550870332888[200] = 0;
   out_3916029550870332888[201] = 0;
   out_3916029550870332888[202] = 0;
   out_3916029550870332888[203] = 0;
   out_3916029550870332888[204] = 0;
   out_3916029550870332888[205] = 0;
   out_3916029550870332888[206] = 0;
   out_3916029550870332888[207] = 0;
   out_3916029550870332888[208] = 0;
   out_3916029550870332888[209] = 1;
   out_3916029550870332888[210] = 0;
   out_3916029550870332888[211] = 0;
   out_3916029550870332888[212] = 0;
   out_3916029550870332888[213] = 0;
   out_3916029550870332888[214] = 0;
   out_3916029550870332888[215] = 0;
   out_3916029550870332888[216] = 0;
   out_3916029550870332888[217] = 0;
   out_3916029550870332888[218] = 0;
   out_3916029550870332888[219] = 0;
   out_3916029550870332888[220] = 0;
   out_3916029550870332888[221] = 0;
   out_3916029550870332888[222] = 0;
   out_3916029550870332888[223] = 0;
   out_3916029550870332888[224] = 0;
   out_3916029550870332888[225] = 0;
   out_3916029550870332888[226] = 0;
   out_3916029550870332888[227] = 0;
   out_3916029550870332888[228] = 1;
   out_3916029550870332888[229] = 0;
   out_3916029550870332888[230] = 0;
   out_3916029550870332888[231] = 0;
   out_3916029550870332888[232] = 0;
   out_3916029550870332888[233] = 0;
   out_3916029550870332888[234] = 0;
   out_3916029550870332888[235] = 0;
   out_3916029550870332888[236] = 0;
   out_3916029550870332888[237] = 0;
   out_3916029550870332888[238] = 0;
   out_3916029550870332888[239] = 0;
   out_3916029550870332888[240] = 0;
   out_3916029550870332888[241] = 0;
   out_3916029550870332888[242] = 0;
   out_3916029550870332888[243] = 0;
   out_3916029550870332888[244] = 0;
   out_3916029550870332888[245] = 0;
   out_3916029550870332888[246] = 0;
   out_3916029550870332888[247] = 1;
   out_3916029550870332888[248] = 0;
   out_3916029550870332888[249] = 0;
   out_3916029550870332888[250] = 0;
   out_3916029550870332888[251] = 0;
   out_3916029550870332888[252] = 0;
   out_3916029550870332888[253] = 0;
   out_3916029550870332888[254] = 0;
   out_3916029550870332888[255] = 0;
   out_3916029550870332888[256] = 0;
   out_3916029550870332888[257] = 0;
   out_3916029550870332888[258] = 0;
   out_3916029550870332888[259] = 0;
   out_3916029550870332888[260] = 0;
   out_3916029550870332888[261] = 0;
   out_3916029550870332888[262] = 0;
   out_3916029550870332888[263] = 0;
   out_3916029550870332888[264] = 0;
   out_3916029550870332888[265] = 0;
   out_3916029550870332888[266] = 1;
   out_3916029550870332888[267] = 0;
   out_3916029550870332888[268] = 0;
   out_3916029550870332888[269] = 0;
   out_3916029550870332888[270] = 0;
   out_3916029550870332888[271] = 0;
   out_3916029550870332888[272] = 0;
   out_3916029550870332888[273] = 0;
   out_3916029550870332888[274] = 0;
   out_3916029550870332888[275] = 0;
   out_3916029550870332888[276] = 0;
   out_3916029550870332888[277] = 0;
   out_3916029550870332888[278] = 0;
   out_3916029550870332888[279] = 0;
   out_3916029550870332888[280] = 0;
   out_3916029550870332888[281] = 0;
   out_3916029550870332888[282] = 0;
   out_3916029550870332888[283] = 0;
   out_3916029550870332888[284] = 0;
   out_3916029550870332888[285] = 1;
   out_3916029550870332888[286] = 0;
   out_3916029550870332888[287] = 0;
   out_3916029550870332888[288] = 0;
   out_3916029550870332888[289] = 0;
   out_3916029550870332888[290] = 0;
   out_3916029550870332888[291] = 0;
   out_3916029550870332888[292] = 0;
   out_3916029550870332888[293] = 0;
   out_3916029550870332888[294] = 0;
   out_3916029550870332888[295] = 0;
   out_3916029550870332888[296] = 0;
   out_3916029550870332888[297] = 0;
   out_3916029550870332888[298] = 0;
   out_3916029550870332888[299] = 0;
   out_3916029550870332888[300] = 0;
   out_3916029550870332888[301] = 0;
   out_3916029550870332888[302] = 0;
   out_3916029550870332888[303] = 0;
   out_3916029550870332888[304] = 1;
   out_3916029550870332888[305] = 0;
   out_3916029550870332888[306] = 0;
   out_3916029550870332888[307] = 0;
   out_3916029550870332888[308] = 0;
   out_3916029550870332888[309] = 0;
   out_3916029550870332888[310] = 0;
   out_3916029550870332888[311] = 0;
   out_3916029550870332888[312] = 0;
   out_3916029550870332888[313] = 0;
   out_3916029550870332888[314] = 0;
   out_3916029550870332888[315] = 0;
   out_3916029550870332888[316] = 0;
   out_3916029550870332888[317] = 0;
   out_3916029550870332888[318] = 0;
   out_3916029550870332888[319] = 0;
   out_3916029550870332888[320] = 0;
   out_3916029550870332888[321] = 0;
   out_3916029550870332888[322] = 0;
   out_3916029550870332888[323] = 1;
}
void h_4(double *state, double *unused, double *out_8695930862519892421) {
   out_8695930862519892421[0] = state[6] + state[9];
   out_8695930862519892421[1] = state[7] + state[10];
   out_8695930862519892421[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3457495974933814983) {
   out_3457495974933814983[0] = 0;
   out_3457495974933814983[1] = 0;
   out_3457495974933814983[2] = 0;
   out_3457495974933814983[3] = 0;
   out_3457495974933814983[4] = 0;
   out_3457495974933814983[5] = 0;
   out_3457495974933814983[6] = 1;
   out_3457495974933814983[7] = 0;
   out_3457495974933814983[8] = 0;
   out_3457495974933814983[9] = 1;
   out_3457495974933814983[10] = 0;
   out_3457495974933814983[11] = 0;
   out_3457495974933814983[12] = 0;
   out_3457495974933814983[13] = 0;
   out_3457495974933814983[14] = 0;
   out_3457495974933814983[15] = 0;
   out_3457495974933814983[16] = 0;
   out_3457495974933814983[17] = 0;
   out_3457495974933814983[18] = 0;
   out_3457495974933814983[19] = 0;
   out_3457495974933814983[20] = 0;
   out_3457495974933814983[21] = 0;
   out_3457495974933814983[22] = 0;
   out_3457495974933814983[23] = 0;
   out_3457495974933814983[24] = 0;
   out_3457495974933814983[25] = 1;
   out_3457495974933814983[26] = 0;
   out_3457495974933814983[27] = 0;
   out_3457495974933814983[28] = 1;
   out_3457495974933814983[29] = 0;
   out_3457495974933814983[30] = 0;
   out_3457495974933814983[31] = 0;
   out_3457495974933814983[32] = 0;
   out_3457495974933814983[33] = 0;
   out_3457495974933814983[34] = 0;
   out_3457495974933814983[35] = 0;
   out_3457495974933814983[36] = 0;
   out_3457495974933814983[37] = 0;
   out_3457495974933814983[38] = 0;
   out_3457495974933814983[39] = 0;
   out_3457495974933814983[40] = 0;
   out_3457495974933814983[41] = 0;
   out_3457495974933814983[42] = 0;
   out_3457495974933814983[43] = 0;
   out_3457495974933814983[44] = 1;
   out_3457495974933814983[45] = 0;
   out_3457495974933814983[46] = 0;
   out_3457495974933814983[47] = 1;
   out_3457495974933814983[48] = 0;
   out_3457495974933814983[49] = 0;
   out_3457495974933814983[50] = 0;
   out_3457495974933814983[51] = 0;
   out_3457495974933814983[52] = 0;
   out_3457495974933814983[53] = 0;
}
void h_10(double *state, double *unused, double *out_2695508887601855845) {
   out_2695508887601855845[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2695508887601855845[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2695508887601855845[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3149697195053271315) {
   out_3149697195053271315[0] = 0;
   out_3149697195053271315[1] = 9.8100000000000005*cos(state[1]);
   out_3149697195053271315[2] = 0;
   out_3149697195053271315[3] = 0;
   out_3149697195053271315[4] = -state[8];
   out_3149697195053271315[5] = state[7];
   out_3149697195053271315[6] = 0;
   out_3149697195053271315[7] = state[5];
   out_3149697195053271315[8] = -state[4];
   out_3149697195053271315[9] = 0;
   out_3149697195053271315[10] = 0;
   out_3149697195053271315[11] = 0;
   out_3149697195053271315[12] = 1;
   out_3149697195053271315[13] = 0;
   out_3149697195053271315[14] = 0;
   out_3149697195053271315[15] = 1;
   out_3149697195053271315[16] = 0;
   out_3149697195053271315[17] = 0;
   out_3149697195053271315[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3149697195053271315[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3149697195053271315[20] = 0;
   out_3149697195053271315[21] = state[8];
   out_3149697195053271315[22] = 0;
   out_3149697195053271315[23] = -state[6];
   out_3149697195053271315[24] = -state[5];
   out_3149697195053271315[25] = 0;
   out_3149697195053271315[26] = state[3];
   out_3149697195053271315[27] = 0;
   out_3149697195053271315[28] = 0;
   out_3149697195053271315[29] = 0;
   out_3149697195053271315[30] = 0;
   out_3149697195053271315[31] = 1;
   out_3149697195053271315[32] = 0;
   out_3149697195053271315[33] = 0;
   out_3149697195053271315[34] = 1;
   out_3149697195053271315[35] = 0;
   out_3149697195053271315[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3149697195053271315[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3149697195053271315[38] = 0;
   out_3149697195053271315[39] = -state[7];
   out_3149697195053271315[40] = state[6];
   out_3149697195053271315[41] = 0;
   out_3149697195053271315[42] = state[4];
   out_3149697195053271315[43] = -state[3];
   out_3149697195053271315[44] = 0;
   out_3149697195053271315[45] = 0;
   out_3149697195053271315[46] = 0;
   out_3149697195053271315[47] = 0;
   out_3149697195053271315[48] = 0;
   out_3149697195053271315[49] = 0;
   out_3149697195053271315[50] = 1;
   out_3149697195053271315[51] = 0;
   out_3149697195053271315[52] = 0;
   out_3149697195053271315[53] = 1;
}
void h_13(double *state, double *unused, double *out_5896173861970806851) {
   out_5896173861970806851[0] = state[3];
   out_5896173861970806851[1] = state[4];
   out_5896173861970806851[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7291251438236339007) {
   out_7291251438236339007[0] = 0;
   out_7291251438236339007[1] = 0;
   out_7291251438236339007[2] = 0;
   out_7291251438236339007[3] = 1;
   out_7291251438236339007[4] = 0;
   out_7291251438236339007[5] = 0;
   out_7291251438236339007[6] = 0;
   out_7291251438236339007[7] = 0;
   out_7291251438236339007[8] = 0;
   out_7291251438236339007[9] = 0;
   out_7291251438236339007[10] = 0;
   out_7291251438236339007[11] = 0;
   out_7291251438236339007[12] = 0;
   out_7291251438236339007[13] = 0;
   out_7291251438236339007[14] = 0;
   out_7291251438236339007[15] = 0;
   out_7291251438236339007[16] = 0;
   out_7291251438236339007[17] = 0;
   out_7291251438236339007[18] = 0;
   out_7291251438236339007[19] = 0;
   out_7291251438236339007[20] = 0;
   out_7291251438236339007[21] = 0;
   out_7291251438236339007[22] = 1;
   out_7291251438236339007[23] = 0;
   out_7291251438236339007[24] = 0;
   out_7291251438236339007[25] = 0;
   out_7291251438236339007[26] = 0;
   out_7291251438236339007[27] = 0;
   out_7291251438236339007[28] = 0;
   out_7291251438236339007[29] = 0;
   out_7291251438236339007[30] = 0;
   out_7291251438236339007[31] = 0;
   out_7291251438236339007[32] = 0;
   out_7291251438236339007[33] = 0;
   out_7291251438236339007[34] = 0;
   out_7291251438236339007[35] = 0;
   out_7291251438236339007[36] = 0;
   out_7291251438236339007[37] = 0;
   out_7291251438236339007[38] = 0;
   out_7291251438236339007[39] = 0;
   out_7291251438236339007[40] = 0;
   out_7291251438236339007[41] = 1;
   out_7291251438236339007[42] = 0;
   out_7291251438236339007[43] = 0;
   out_7291251438236339007[44] = 0;
   out_7291251438236339007[45] = 0;
   out_7291251438236339007[46] = 0;
   out_7291251438236339007[47] = 0;
   out_7291251438236339007[48] = 0;
   out_7291251438236339007[49] = 0;
   out_7291251438236339007[50] = 0;
   out_7291251438236339007[51] = 0;
   out_7291251438236339007[52] = 0;
   out_7291251438236339007[53] = 0;
}
void h_14(double *state, double *unused, double *out_5387906978077947085) {
   out_5387906978077947085[0] = state[6];
   out_5387906978077947085[1] = state[7];
   out_5387906978077947085[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6540284407229187279) {
   out_6540284407229187279[0] = 0;
   out_6540284407229187279[1] = 0;
   out_6540284407229187279[2] = 0;
   out_6540284407229187279[3] = 0;
   out_6540284407229187279[4] = 0;
   out_6540284407229187279[5] = 0;
   out_6540284407229187279[6] = 1;
   out_6540284407229187279[7] = 0;
   out_6540284407229187279[8] = 0;
   out_6540284407229187279[9] = 0;
   out_6540284407229187279[10] = 0;
   out_6540284407229187279[11] = 0;
   out_6540284407229187279[12] = 0;
   out_6540284407229187279[13] = 0;
   out_6540284407229187279[14] = 0;
   out_6540284407229187279[15] = 0;
   out_6540284407229187279[16] = 0;
   out_6540284407229187279[17] = 0;
   out_6540284407229187279[18] = 0;
   out_6540284407229187279[19] = 0;
   out_6540284407229187279[20] = 0;
   out_6540284407229187279[21] = 0;
   out_6540284407229187279[22] = 0;
   out_6540284407229187279[23] = 0;
   out_6540284407229187279[24] = 0;
   out_6540284407229187279[25] = 1;
   out_6540284407229187279[26] = 0;
   out_6540284407229187279[27] = 0;
   out_6540284407229187279[28] = 0;
   out_6540284407229187279[29] = 0;
   out_6540284407229187279[30] = 0;
   out_6540284407229187279[31] = 0;
   out_6540284407229187279[32] = 0;
   out_6540284407229187279[33] = 0;
   out_6540284407229187279[34] = 0;
   out_6540284407229187279[35] = 0;
   out_6540284407229187279[36] = 0;
   out_6540284407229187279[37] = 0;
   out_6540284407229187279[38] = 0;
   out_6540284407229187279[39] = 0;
   out_6540284407229187279[40] = 0;
   out_6540284407229187279[41] = 0;
   out_6540284407229187279[42] = 0;
   out_6540284407229187279[43] = 0;
   out_6540284407229187279[44] = 1;
   out_6540284407229187279[45] = 0;
   out_6540284407229187279[46] = 0;
   out_6540284407229187279[47] = 0;
   out_6540284407229187279[48] = 0;
   out_6540284407229187279[49] = 0;
   out_6540284407229187279[50] = 0;
   out_6540284407229187279[51] = 0;
   out_6540284407229187279[52] = 0;
   out_6540284407229187279[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5277084205385902144) {
  err_fun(nom_x, delta_x, out_5277084205385902144);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1508525882803924963) {
  inv_err_fun(nom_x, true_x, out_1508525882803924963);
}
void pose_H_mod_fun(double *state, double *out_6800340807580627386) {
  H_mod_fun(state, out_6800340807580627386);
}
void pose_f_fun(double *state, double dt, double *out_1867933193051537359) {
  f_fun(state,  dt, out_1867933193051537359);
}
void pose_F_fun(double *state, double dt, double *out_3916029550870332888) {
  F_fun(state,  dt, out_3916029550870332888);
}
void pose_h_4(double *state, double *unused, double *out_8695930862519892421) {
  h_4(state, unused, out_8695930862519892421);
}
void pose_H_4(double *state, double *unused, double *out_3457495974933814983) {
  H_4(state, unused, out_3457495974933814983);
}
void pose_h_10(double *state, double *unused, double *out_2695508887601855845) {
  h_10(state, unused, out_2695508887601855845);
}
void pose_H_10(double *state, double *unused, double *out_3149697195053271315) {
  H_10(state, unused, out_3149697195053271315);
}
void pose_h_13(double *state, double *unused, double *out_5896173861970806851) {
  h_13(state, unused, out_5896173861970806851);
}
void pose_H_13(double *state, double *unused, double *out_7291251438236339007) {
  H_13(state, unused, out_7291251438236339007);
}
void pose_h_14(double *state, double *unused, double *out_5387906978077947085) {
  h_14(state, unused, out_5387906978077947085);
}
void pose_H_14(double *state, double *unused, double *out_6540284407229187279) {
  H_14(state, unused, out_6540284407229187279);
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
