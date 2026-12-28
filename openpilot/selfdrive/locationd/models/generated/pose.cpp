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
void err_fun(double *nom_x, double *delta_x, double *out_6103243799897504957) {
   out_6103243799897504957[0] = delta_x[0] + nom_x[0];
   out_6103243799897504957[1] = delta_x[1] + nom_x[1];
   out_6103243799897504957[2] = delta_x[2] + nom_x[2];
   out_6103243799897504957[3] = delta_x[3] + nom_x[3];
   out_6103243799897504957[4] = delta_x[4] + nom_x[4];
   out_6103243799897504957[5] = delta_x[5] + nom_x[5];
   out_6103243799897504957[6] = delta_x[6] + nom_x[6];
   out_6103243799897504957[7] = delta_x[7] + nom_x[7];
   out_6103243799897504957[8] = delta_x[8] + nom_x[8];
   out_6103243799897504957[9] = delta_x[9] + nom_x[9];
   out_6103243799897504957[10] = delta_x[10] + nom_x[10];
   out_6103243799897504957[11] = delta_x[11] + nom_x[11];
   out_6103243799897504957[12] = delta_x[12] + nom_x[12];
   out_6103243799897504957[13] = delta_x[13] + nom_x[13];
   out_6103243799897504957[14] = delta_x[14] + nom_x[14];
   out_6103243799897504957[15] = delta_x[15] + nom_x[15];
   out_6103243799897504957[16] = delta_x[16] + nom_x[16];
   out_6103243799897504957[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_146478526661214515) {
   out_146478526661214515[0] = -nom_x[0] + true_x[0];
   out_146478526661214515[1] = -nom_x[1] + true_x[1];
   out_146478526661214515[2] = -nom_x[2] + true_x[2];
   out_146478526661214515[3] = -nom_x[3] + true_x[3];
   out_146478526661214515[4] = -nom_x[4] + true_x[4];
   out_146478526661214515[5] = -nom_x[5] + true_x[5];
   out_146478526661214515[6] = -nom_x[6] + true_x[6];
   out_146478526661214515[7] = -nom_x[7] + true_x[7];
   out_146478526661214515[8] = -nom_x[8] + true_x[8];
   out_146478526661214515[9] = -nom_x[9] + true_x[9];
   out_146478526661214515[10] = -nom_x[10] + true_x[10];
   out_146478526661214515[11] = -nom_x[11] + true_x[11];
   out_146478526661214515[12] = -nom_x[12] + true_x[12];
   out_146478526661214515[13] = -nom_x[13] + true_x[13];
   out_146478526661214515[14] = -nom_x[14] + true_x[14];
   out_146478526661214515[15] = -nom_x[15] + true_x[15];
   out_146478526661214515[16] = -nom_x[16] + true_x[16];
   out_146478526661214515[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3155272913315083552) {
   out_3155272913315083552[0] = 1.0;
   out_3155272913315083552[1] = 0.0;
   out_3155272913315083552[2] = 0.0;
   out_3155272913315083552[3] = 0.0;
   out_3155272913315083552[4] = 0.0;
   out_3155272913315083552[5] = 0.0;
   out_3155272913315083552[6] = 0.0;
   out_3155272913315083552[7] = 0.0;
   out_3155272913315083552[8] = 0.0;
   out_3155272913315083552[9] = 0.0;
   out_3155272913315083552[10] = 0.0;
   out_3155272913315083552[11] = 0.0;
   out_3155272913315083552[12] = 0.0;
   out_3155272913315083552[13] = 0.0;
   out_3155272913315083552[14] = 0.0;
   out_3155272913315083552[15] = 0.0;
   out_3155272913315083552[16] = 0.0;
   out_3155272913315083552[17] = 0.0;
   out_3155272913315083552[18] = 0.0;
   out_3155272913315083552[19] = 1.0;
   out_3155272913315083552[20] = 0.0;
   out_3155272913315083552[21] = 0.0;
   out_3155272913315083552[22] = 0.0;
   out_3155272913315083552[23] = 0.0;
   out_3155272913315083552[24] = 0.0;
   out_3155272913315083552[25] = 0.0;
   out_3155272913315083552[26] = 0.0;
   out_3155272913315083552[27] = 0.0;
   out_3155272913315083552[28] = 0.0;
   out_3155272913315083552[29] = 0.0;
   out_3155272913315083552[30] = 0.0;
   out_3155272913315083552[31] = 0.0;
   out_3155272913315083552[32] = 0.0;
   out_3155272913315083552[33] = 0.0;
   out_3155272913315083552[34] = 0.0;
   out_3155272913315083552[35] = 0.0;
   out_3155272913315083552[36] = 0.0;
   out_3155272913315083552[37] = 0.0;
   out_3155272913315083552[38] = 1.0;
   out_3155272913315083552[39] = 0.0;
   out_3155272913315083552[40] = 0.0;
   out_3155272913315083552[41] = 0.0;
   out_3155272913315083552[42] = 0.0;
   out_3155272913315083552[43] = 0.0;
   out_3155272913315083552[44] = 0.0;
   out_3155272913315083552[45] = 0.0;
   out_3155272913315083552[46] = 0.0;
   out_3155272913315083552[47] = 0.0;
   out_3155272913315083552[48] = 0.0;
   out_3155272913315083552[49] = 0.0;
   out_3155272913315083552[50] = 0.0;
   out_3155272913315083552[51] = 0.0;
   out_3155272913315083552[52] = 0.0;
   out_3155272913315083552[53] = 0.0;
   out_3155272913315083552[54] = 0.0;
   out_3155272913315083552[55] = 0.0;
   out_3155272913315083552[56] = 0.0;
   out_3155272913315083552[57] = 1.0;
   out_3155272913315083552[58] = 0.0;
   out_3155272913315083552[59] = 0.0;
   out_3155272913315083552[60] = 0.0;
   out_3155272913315083552[61] = 0.0;
   out_3155272913315083552[62] = 0.0;
   out_3155272913315083552[63] = 0.0;
   out_3155272913315083552[64] = 0.0;
   out_3155272913315083552[65] = 0.0;
   out_3155272913315083552[66] = 0.0;
   out_3155272913315083552[67] = 0.0;
   out_3155272913315083552[68] = 0.0;
   out_3155272913315083552[69] = 0.0;
   out_3155272913315083552[70] = 0.0;
   out_3155272913315083552[71] = 0.0;
   out_3155272913315083552[72] = 0.0;
   out_3155272913315083552[73] = 0.0;
   out_3155272913315083552[74] = 0.0;
   out_3155272913315083552[75] = 0.0;
   out_3155272913315083552[76] = 1.0;
   out_3155272913315083552[77] = 0.0;
   out_3155272913315083552[78] = 0.0;
   out_3155272913315083552[79] = 0.0;
   out_3155272913315083552[80] = 0.0;
   out_3155272913315083552[81] = 0.0;
   out_3155272913315083552[82] = 0.0;
   out_3155272913315083552[83] = 0.0;
   out_3155272913315083552[84] = 0.0;
   out_3155272913315083552[85] = 0.0;
   out_3155272913315083552[86] = 0.0;
   out_3155272913315083552[87] = 0.0;
   out_3155272913315083552[88] = 0.0;
   out_3155272913315083552[89] = 0.0;
   out_3155272913315083552[90] = 0.0;
   out_3155272913315083552[91] = 0.0;
   out_3155272913315083552[92] = 0.0;
   out_3155272913315083552[93] = 0.0;
   out_3155272913315083552[94] = 0.0;
   out_3155272913315083552[95] = 1.0;
   out_3155272913315083552[96] = 0.0;
   out_3155272913315083552[97] = 0.0;
   out_3155272913315083552[98] = 0.0;
   out_3155272913315083552[99] = 0.0;
   out_3155272913315083552[100] = 0.0;
   out_3155272913315083552[101] = 0.0;
   out_3155272913315083552[102] = 0.0;
   out_3155272913315083552[103] = 0.0;
   out_3155272913315083552[104] = 0.0;
   out_3155272913315083552[105] = 0.0;
   out_3155272913315083552[106] = 0.0;
   out_3155272913315083552[107] = 0.0;
   out_3155272913315083552[108] = 0.0;
   out_3155272913315083552[109] = 0.0;
   out_3155272913315083552[110] = 0.0;
   out_3155272913315083552[111] = 0.0;
   out_3155272913315083552[112] = 0.0;
   out_3155272913315083552[113] = 0.0;
   out_3155272913315083552[114] = 1.0;
   out_3155272913315083552[115] = 0.0;
   out_3155272913315083552[116] = 0.0;
   out_3155272913315083552[117] = 0.0;
   out_3155272913315083552[118] = 0.0;
   out_3155272913315083552[119] = 0.0;
   out_3155272913315083552[120] = 0.0;
   out_3155272913315083552[121] = 0.0;
   out_3155272913315083552[122] = 0.0;
   out_3155272913315083552[123] = 0.0;
   out_3155272913315083552[124] = 0.0;
   out_3155272913315083552[125] = 0.0;
   out_3155272913315083552[126] = 0.0;
   out_3155272913315083552[127] = 0.0;
   out_3155272913315083552[128] = 0.0;
   out_3155272913315083552[129] = 0.0;
   out_3155272913315083552[130] = 0.0;
   out_3155272913315083552[131] = 0.0;
   out_3155272913315083552[132] = 0.0;
   out_3155272913315083552[133] = 1.0;
   out_3155272913315083552[134] = 0.0;
   out_3155272913315083552[135] = 0.0;
   out_3155272913315083552[136] = 0.0;
   out_3155272913315083552[137] = 0.0;
   out_3155272913315083552[138] = 0.0;
   out_3155272913315083552[139] = 0.0;
   out_3155272913315083552[140] = 0.0;
   out_3155272913315083552[141] = 0.0;
   out_3155272913315083552[142] = 0.0;
   out_3155272913315083552[143] = 0.0;
   out_3155272913315083552[144] = 0.0;
   out_3155272913315083552[145] = 0.0;
   out_3155272913315083552[146] = 0.0;
   out_3155272913315083552[147] = 0.0;
   out_3155272913315083552[148] = 0.0;
   out_3155272913315083552[149] = 0.0;
   out_3155272913315083552[150] = 0.0;
   out_3155272913315083552[151] = 0.0;
   out_3155272913315083552[152] = 1.0;
   out_3155272913315083552[153] = 0.0;
   out_3155272913315083552[154] = 0.0;
   out_3155272913315083552[155] = 0.0;
   out_3155272913315083552[156] = 0.0;
   out_3155272913315083552[157] = 0.0;
   out_3155272913315083552[158] = 0.0;
   out_3155272913315083552[159] = 0.0;
   out_3155272913315083552[160] = 0.0;
   out_3155272913315083552[161] = 0.0;
   out_3155272913315083552[162] = 0.0;
   out_3155272913315083552[163] = 0.0;
   out_3155272913315083552[164] = 0.0;
   out_3155272913315083552[165] = 0.0;
   out_3155272913315083552[166] = 0.0;
   out_3155272913315083552[167] = 0.0;
   out_3155272913315083552[168] = 0.0;
   out_3155272913315083552[169] = 0.0;
   out_3155272913315083552[170] = 0.0;
   out_3155272913315083552[171] = 1.0;
   out_3155272913315083552[172] = 0.0;
   out_3155272913315083552[173] = 0.0;
   out_3155272913315083552[174] = 0.0;
   out_3155272913315083552[175] = 0.0;
   out_3155272913315083552[176] = 0.0;
   out_3155272913315083552[177] = 0.0;
   out_3155272913315083552[178] = 0.0;
   out_3155272913315083552[179] = 0.0;
   out_3155272913315083552[180] = 0.0;
   out_3155272913315083552[181] = 0.0;
   out_3155272913315083552[182] = 0.0;
   out_3155272913315083552[183] = 0.0;
   out_3155272913315083552[184] = 0.0;
   out_3155272913315083552[185] = 0.0;
   out_3155272913315083552[186] = 0.0;
   out_3155272913315083552[187] = 0.0;
   out_3155272913315083552[188] = 0.0;
   out_3155272913315083552[189] = 0.0;
   out_3155272913315083552[190] = 1.0;
   out_3155272913315083552[191] = 0.0;
   out_3155272913315083552[192] = 0.0;
   out_3155272913315083552[193] = 0.0;
   out_3155272913315083552[194] = 0.0;
   out_3155272913315083552[195] = 0.0;
   out_3155272913315083552[196] = 0.0;
   out_3155272913315083552[197] = 0.0;
   out_3155272913315083552[198] = 0.0;
   out_3155272913315083552[199] = 0.0;
   out_3155272913315083552[200] = 0.0;
   out_3155272913315083552[201] = 0.0;
   out_3155272913315083552[202] = 0.0;
   out_3155272913315083552[203] = 0.0;
   out_3155272913315083552[204] = 0.0;
   out_3155272913315083552[205] = 0.0;
   out_3155272913315083552[206] = 0.0;
   out_3155272913315083552[207] = 0.0;
   out_3155272913315083552[208] = 0.0;
   out_3155272913315083552[209] = 1.0;
   out_3155272913315083552[210] = 0.0;
   out_3155272913315083552[211] = 0.0;
   out_3155272913315083552[212] = 0.0;
   out_3155272913315083552[213] = 0.0;
   out_3155272913315083552[214] = 0.0;
   out_3155272913315083552[215] = 0.0;
   out_3155272913315083552[216] = 0.0;
   out_3155272913315083552[217] = 0.0;
   out_3155272913315083552[218] = 0.0;
   out_3155272913315083552[219] = 0.0;
   out_3155272913315083552[220] = 0.0;
   out_3155272913315083552[221] = 0.0;
   out_3155272913315083552[222] = 0.0;
   out_3155272913315083552[223] = 0.0;
   out_3155272913315083552[224] = 0.0;
   out_3155272913315083552[225] = 0.0;
   out_3155272913315083552[226] = 0.0;
   out_3155272913315083552[227] = 0.0;
   out_3155272913315083552[228] = 1.0;
   out_3155272913315083552[229] = 0.0;
   out_3155272913315083552[230] = 0.0;
   out_3155272913315083552[231] = 0.0;
   out_3155272913315083552[232] = 0.0;
   out_3155272913315083552[233] = 0.0;
   out_3155272913315083552[234] = 0.0;
   out_3155272913315083552[235] = 0.0;
   out_3155272913315083552[236] = 0.0;
   out_3155272913315083552[237] = 0.0;
   out_3155272913315083552[238] = 0.0;
   out_3155272913315083552[239] = 0.0;
   out_3155272913315083552[240] = 0.0;
   out_3155272913315083552[241] = 0.0;
   out_3155272913315083552[242] = 0.0;
   out_3155272913315083552[243] = 0.0;
   out_3155272913315083552[244] = 0.0;
   out_3155272913315083552[245] = 0.0;
   out_3155272913315083552[246] = 0.0;
   out_3155272913315083552[247] = 1.0;
   out_3155272913315083552[248] = 0.0;
   out_3155272913315083552[249] = 0.0;
   out_3155272913315083552[250] = 0.0;
   out_3155272913315083552[251] = 0.0;
   out_3155272913315083552[252] = 0.0;
   out_3155272913315083552[253] = 0.0;
   out_3155272913315083552[254] = 0.0;
   out_3155272913315083552[255] = 0.0;
   out_3155272913315083552[256] = 0.0;
   out_3155272913315083552[257] = 0.0;
   out_3155272913315083552[258] = 0.0;
   out_3155272913315083552[259] = 0.0;
   out_3155272913315083552[260] = 0.0;
   out_3155272913315083552[261] = 0.0;
   out_3155272913315083552[262] = 0.0;
   out_3155272913315083552[263] = 0.0;
   out_3155272913315083552[264] = 0.0;
   out_3155272913315083552[265] = 0.0;
   out_3155272913315083552[266] = 1.0;
   out_3155272913315083552[267] = 0.0;
   out_3155272913315083552[268] = 0.0;
   out_3155272913315083552[269] = 0.0;
   out_3155272913315083552[270] = 0.0;
   out_3155272913315083552[271] = 0.0;
   out_3155272913315083552[272] = 0.0;
   out_3155272913315083552[273] = 0.0;
   out_3155272913315083552[274] = 0.0;
   out_3155272913315083552[275] = 0.0;
   out_3155272913315083552[276] = 0.0;
   out_3155272913315083552[277] = 0.0;
   out_3155272913315083552[278] = 0.0;
   out_3155272913315083552[279] = 0.0;
   out_3155272913315083552[280] = 0.0;
   out_3155272913315083552[281] = 0.0;
   out_3155272913315083552[282] = 0.0;
   out_3155272913315083552[283] = 0.0;
   out_3155272913315083552[284] = 0.0;
   out_3155272913315083552[285] = 1.0;
   out_3155272913315083552[286] = 0.0;
   out_3155272913315083552[287] = 0.0;
   out_3155272913315083552[288] = 0.0;
   out_3155272913315083552[289] = 0.0;
   out_3155272913315083552[290] = 0.0;
   out_3155272913315083552[291] = 0.0;
   out_3155272913315083552[292] = 0.0;
   out_3155272913315083552[293] = 0.0;
   out_3155272913315083552[294] = 0.0;
   out_3155272913315083552[295] = 0.0;
   out_3155272913315083552[296] = 0.0;
   out_3155272913315083552[297] = 0.0;
   out_3155272913315083552[298] = 0.0;
   out_3155272913315083552[299] = 0.0;
   out_3155272913315083552[300] = 0.0;
   out_3155272913315083552[301] = 0.0;
   out_3155272913315083552[302] = 0.0;
   out_3155272913315083552[303] = 0.0;
   out_3155272913315083552[304] = 1.0;
   out_3155272913315083552[305] = 0.0;
   out_3155272913315083552[306] = 0.0;
   out_3155272913315083552[307] = 0.0;
   out_3155272913315083552[308] = 0.0;
   out_3155272913315083552[309] = 0.0;
   out_3155272913315083552[310] = 0.0;
   out_3155272913315083552[311] = 0.0;
   out_3155272913315083552[312] = 0.0;
   out_3155272913315083552[313] = 0.0;
   out_3155272913315083552[314] = 0.0;
   out_3155272913315083552[315] = 0.0;
   out_3155272913315083552[316] = 0.0;
   out_3155272913315083552[317] = 0.0;
   out_3155272913315083552[318] = 0.0;
   out_3155272913315083552[319] = 0.0;
   out_3155272913315083552[320] = 0.0;
   out_3155272913315083552[321] = 0.0;
   out_3155272913315083552[322] = 0.0;
   out_3155272913315083552[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6984065049060951868) {
   out_6984065049060951868[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6984065049060951868[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6984065049060951868[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6984065049060951868[3] = dt*state[12] + state[3];
   out_6984065049060951868[4] = dt*state[13] + state[4];
   out_6984065049060951868[5] = dt*state[14] + state[5];
   out_6984065049060951868[6] = state[6];
   out_6984065049060951868[7] = state[7];
   out_6984065049060951868[8] = state[8];
   out_6984065049060951868[9] = state[9];
   out_6984065049060951868[10] = state[10];
   out_6984065049060951868[11] = state[11];
   out_6984065049060951868[12] = state[12];
   out_6984065049060951868[13] = state[13];
   out_6984065049060951868[14] = state[14];
   out_6984065049060951868[15] = state[15];
   out_6984065049060951868[16] = state[16];
   out_6984065049060951868[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4809547188899896300) {
   out_4809547188899896300[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4809547188899896300[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4809547188899896300[2] = 0;
   out_4809547188899896300[3] = 0;
   out_4809547188899896300[4] = 0;
   out_4809547188899896300[5] = 0;
   out_4809547188899896300[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4809547188899896300[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4809547188899896300[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4809547188899896300[9] = 0;
   out_4809547188899896300[10] = 0;
   out_4809547188899896300[11] = 0;
   out_4809547188899896300[12] = 0;
   out_4809547188899896300[13] = 0;
   out_4809547188899896300[14] = 0;
   out_4809547188899896300[15] = 0;
   out_4809547188899896300[16] = 0;
   out_4809547188899896300[17] = 0;
   out_4809547188899896300[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4809547188899896300[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4809547188899896300[20] = 0;
   out_4809547188899896300[21] = 0;
   out_4809547188899896300[22] = 0;
   out_4809547188899896300[23] = 0;
   out_4809547188899896300[24] = 0;
   out_4809547188899896300[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4809547188899896300[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4809547188899896300[27] = 0;
   out_4809547188899896300[28] = 0;
   out_4809547188899896300[29] = 0;
   out_4809547188899896300[30] = 0;
   out_4809547188899896300[31] = 0;
   out_4809547188899896300[32] = 0;
   out_4809547188899896300[33] = 0;
   out_4809547188899896300[34] = 0;
   out_4809547188899896300[35] = 0;
   out_4809547188899896300[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4809547188899896300[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4809547188899896300[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4809547188899896300[39] = 0;
   out_4809547188899896300[40] = 0;
   out_4809547188899896300[41] = 0;
   out_4809547188899896300[42] = 0;
   out_4809547188899896300[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4809547188899896300[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4809547188899896300[45] = 0;
   out_4809547188899896300[46] = 0;
   out_4809547188899896300[47] = 0;
   out_4809547188899896300[48] = 0;
   out_4809547188899896300[49] = 0;
   out_4809547188899896300[50] = 0;
   out_4809547188899896300[51] = 0;
   out_4809547188899896300[52] = 0;
   out_4809547188899896300[53] = 0;
   out_4809547188899896300[54] = 0;
   out_4809547188899896300[55] = 0;
   out_4809547188899896300[56] = 0;
   out_4809547188899896300[57] = 1;
   out_4809547188899896300[58] = 0;
   out_4809547188899896300[59] = 0;
   out_4809547188899896300[60] = 0;
   out_4809547188899896300[61] = 0;
   out_4809547188899896300[62] = 0;
   out_4809547188899896300[63] = 0;
   out_4809547188899896300[64] = 0;
   out_4809547188899896300[65] = 0;
   out_4809547188899896300[66] = dt;
   out_4809547188899896300[67] = 0;
   out_4809547188899896300[68] = 0;
   out_4809547188899896300[69] = 0;
   out_4809547188899896300[70] = 0;
   out_4809547188899896300[71] = 0;
   out_4809547188899896300[72] = 0;
   out_4809547188899896300[73] = 0;
   out_4809547188899896300[74] = 0;
   out_4809547188899896300[75] = 0;
   out_4809547188899896300[76] = 1;
   out_4809547188899896300[77] = 0;
   out_4809547188899896300[78] = 0;
   out_4809547188899896300[79] = 0;
   out_4809547188899896300[80] = 0;
   out_4809547188899896300[81] = 0;
   out_4809547188899896300[82] = 0;
   out_4809547188899896300[83] = 0;
   out_4809547188899896300[84] = 0;
   out_4809547188899896300[85] = dt;
   out_4809547188899896300[86] = 0;
   out_4809547188899896300[87] = 0;
   out_4809547188899896300[88] = 0;
   out_4809547188899896300[89] = 0;
   out_4809547188899896300[90] = 0;
   out_4809547188899896300[91] = 0;
   out_4809547188899896300[92] = 0;
   out_4809547188899896300[93] = 0;
   out_4809547188899896300[94] = 0;
   out_4809547188899896300[95] = 1;
   out_4809547188899896300[96] = 0;
   out_4809547188899896300[97] = 0;
   out_4809547188899896300[98] = 0;
   out_4809547188899896300[99] = 0;
   out_4809547188899896300[100] = 0;
   out_4809547188899896300[101] = 0;
   out_4809547188899896300[102] = 0;
   out_4809547188899896300[103] = 0;
   out_4809547188899896300[104] = dt;
   out_4809547188899896300[105] = 0;
   out_4809547188899896300[106] = 0;
   out_4809547188899896300[107] = 0;
   out_4809547188899896300[108] = 0;
   out_4809547188899896300[109] = 0;
   out_4809547188899896300[110] = 0;
   out_4809547188899896300[111] = 0;
   out_4809547188899896300[112] = 0;
   out_4809547188899896300[113] = 0;
   out_4809547188899896300[114] = 1;
   out_4809547188899896300[115] = 0;
   out_4809547188899896300[116] = 0;
   out_4809547188899896300[117] = 0;
   out_4809547188899896300[118] = 0;
   out_4809547188899896300[119] = 0;
   out_4809547188899896300[120] = 0;
   out_4809547188899896300[121] = 0;
   out_4809547188899896300[122] = 0;
   out_4809547188899896300[123] = 0;
   out_4809547188899896300[124] = 0;
   out_4809547188899896300[125] = 0;
   out_4809547188899896300[126] = 0;
   out_4809547188899896300[127] = 0;
   out_4809547188899896300[128] = 0;
   out_4809547188899896300[129] = 0;
   out_4809547188899896300[130] = 0;
   out_4809547188899896300[131] = 0;
   out_4809547188899896300[132] = 0;
   out_4809547188899896300[133] = 1;
   out_4809547188899896300[134] = 0;
   out_4809547188899896300[135] = 0;
   out_4809547188899896300[136] = 0;
   out_4809547188899896300[137] = 0;
   out_4809547188899896300[138] = 0;
   out_4809547188899896300[139] = 0;
   out_4809547188899896300[140] = 0;
   out_4809547188899896300[141] = 0;
   out_4809547188899896300[142] = 0;
   out_4809547188899896300[143] = 0;
   out_4809547188899896300[144] = 0;
   out_4809547188899896300[145] = 0;
   out_4809547188899896300[146] = 0;
   out_4809547188899896300[147] = 0;
   out_4809547188899896300[148] = 0;
   out_4809547188899896300[149] = 0;
   out_4809547188899896300[150] = 0;
   out_4809547188899896300[151] = 0;
   out_4809547188899896300[152] = 1;
   out_4809547188899896300[153] = 0;
   out_4809547188899896300[154] = 0;
   out_4809547188899896300[155] = 0;
   out_4809547188899896300[156] = 0;
   out_4809547188899896300[157] = 0;
   out_4809547188899896300[158] = 0;
   out_4809547188899896300[159] = 0;
   out_4809547188899896300[160] = 0;
   out_4809547188899896300[161] = 0;
   out_4809547188899896300[162] = 0;
   out_4809547188899896300[163] = 0;
   out_4809547188899896300[164] = 0;
   out_4809547188899896300[165] = 0;
   out_4809547188899896300[166] = 0;
   out_4809547188899896300[167] = 0;
   out_4809547188899896300[168] = 0;
   out_4809547188899896300[169] = 0;
   out_4809547188899896300[170] = 0;
   out_4809547188899896300[171] = 1;
   out_4809547188899896300[172] = 0;
   out_4809547188899896300[173] = 0;
   out_4809547188899896300[174] = 0;
   out_4809547188899896300[175] = 0;
   out_4809547188899896300[176] = 0;
   out_4809547188899896300[177] = 0;
   out_4809547188899896300[178] = 0;
   out_4809547188899896300[179] = 0;
   out_4809547188899896300[180] = 0;
   out_4809547188899896300[181] = 0;
   out_4809547188899896300[182] = 0;
   out_4809547188899896300[183] = 0;
   out_4809547188899896300[184] = 0;
   out_4809547188899896300[185] = 0;
   out_4809547188899896300[186] = 0;
   out_4809547188899896300[187] = 0;
   out_4809547188899896300[188] = 0;
   out_4809547188899896300[189] = 0;
   out_4809547188899896300[190] = 1;
   out_4809547188899896300[191] = 0;
   out_4809547188899896300[192] = 0;
   out_4809547188899896300[193] = 0;
   out_4809547188899896300[194] = 0;
   out_4809547188899896300[195] = 0;
   out_4809547188899896300[196] = 0;
   out_4809547188899896300[197] = 0;
   out_4809547188899896300[198] = 0;
   out_4809547188899896300[199] = 0;
   out_4809547188899896300[200] = 0;
   out_4809547188899896300[201] = 0;
   out_4809547188899896300[202] = 0;
   out_4809547188899896300[203] = 0;
   out_4809547188899896300[204] = 0;
   out_4809547188899896300[205] = 0;
   out_4809547188899896300[206] = 0;
   out_4809547188899896300[207] = 0;
   out_4809547188899896300[208] = 0;
   out_4809547188899896300[209] = 1;
   out_4809547188899896300[210] = 0;
   out_4809547188899896300[211] = 0;
   out_4809547188899896300[212] = 0;
   out_4809547188899896300[213] = 0;
   out_4809547188899896300[214] = 0;
   out_4809547188899896300[215] = 0;
   out_4809547188899896300[216] = 0;
   out_4809547188899896300[217] = 0;
   out_4809547188899896300[218] = 0;
   out_4809547188899896300[219] = 0;
   out_4809547188899896300[220] = 0;
   out_4809547188899896300[221] = 0;
   out_4809547188899896300[222] = 0;
   out_4809547188899896300[223] = 0;
   out_4809547188899896300[224] = 0;
   out_4809547188899896300[225] = 0;
   out_4809547188899896300[226] = 0;
   out_4809547188899896300[227] = 0;
   out_4809547188899896300[228] = 1;
   out_4809547188899896300[229] = 0;
   out_4809547188899896300[230] = 0;
   out_4809547188899896300[231] = 0;
   out_4809547188899896300[232] = 0;
   out_4809547188899896300[233] = 0;
   out_4809547188899896300[234] = 0;
   out_4809547188899896300[235] = 0;
   out_4809547188899896300[236] = 0;
   out_4809547188899896300[237] = 0;
   out_4809547188899896300[238] = 0;
   out_4809547188899896300[239] = 0;
   out_4809547188899896300[240] = 0;
   out_4809547188899896300[241] = 0;
   out_4809547188899896300[242] = 0;
   out_4809547188899896300[243] = 0;
   out_4809547188899896300[244] = 0;
   out_4809547188899896300[245] = 0;
   out_4809547188899896300[246] = 0;
   out_4809547188899896300[247] = 1;
   out_4809547188899896300[248] = 0;
   out_4809547188899896300[249] = 0;
   out_4809547188899896300[250] = 0;
   out_4809547188899896300[251] = 0;
   out_4809547188899896300[252] = 0;
   out_4809547188899896300[253] = 0;
   out_4809547188899896300[254] = 0;
   out_4809547188899896300[255] = 0;
   out_4809547188899896300[256] = 0;
   out_4809547188899896300[257] = 0;
   out_4809547188899896300[258] = 0;
   out_4809547188899896300[259] = 0;
   out_4809547188899896300[260] = 0;
   out_4809547188899896300[261] = 0;
   out_4809547188899896300[262] = 0;
   out_4809547188899896300[263] = 0;
   out_4809547188899896300[264] = 0;
   out_4809547188899896300[265] = 0;
   out_4809547188899896300[266] = 1;
   out_4809547188899896300[267] = 0;
   out_4809547188899896300[268] = 0;
   out_4809547188899896300[269] = 0;
   out_4809547188899896300[270] = 0;
   out_4809547188899896300[271] = 0;
   out_4809547188899896300[272] = 0;
   out_4809547188899896300[273] = 0;
   out_4809547188899896300[274] = 0;
   out_4809547188899896300[275] = 0;
   out_4809547188899896300[276] = 0;
   out_4809547188899896300[277] = 0;
   out_4809547188899896300[278] = 0;
   out_4809547188899896300[279] = 0;
   out_4809547188899896300[280] = 0;
   out_4809547188899896300[281] = 0;
   out_4809547188899896300[282] = 0;
   out_4809547188899896300[283] = 0;
   out_4809547188899896300[284] = 0;
   out_4809547188899896300[285] = 1;
   out_4809547188899896300[286] = 0;
   out_4809547188899896300[287] = 0;
   out_4809547188899896300[288] = 0;
   out_4809547188899896300[289] = 0;
   out_4809547188899896300[290] = 0;
   out_4809547188899896300[291] = 0;
   out_4809547188899896300[292] = 0;
   out_4809547188899896300[293] = 0;
   out_4809547188899896300[294] = 0;
   out_4809547188899896300[295] = 0;
   out_4809547188899896300[296] = 0;
   out_4809547188899896300[297] = 0;
   out_4809547188899896300[298] = 0;
   out_4809547188899896300[299] = 0;
   out_4809547188899896300[300] = 0;
   out_4809547188899896300[301] = 0;
   out_4809547188899896300[302] = 0;
   out_4809547188899896300[303] = 0;
   out_4809547188899896300[304] = 1;
   out_4809547188899896300[305] = 0;
   out_4809547188899896300[306] = 0;
   out_4809547188899896300[307] = 0;
   out_4809547188899896300[308] = 0;
   out_4809547188899896300[309] = 0;
   out_4809547188899896300[310] = 0;
   out_4809547188899896300[311] = 0;
   out_4809547188899896300[312] = 0;
   out_4809547188899896300[313] = 0;
   out_4809547188899896300[314] = 0;
   out_4809547188899896300[315] = 0;
   out_4809547188899896300[316] = 0;
   out_4809547188899896300[317] = 0;
   out_4809547188899896300[318] = 0;
   out_4809547188899896300[319] = 0;
   out_4809547188899896300[320] = 0;
   out_4809547188899896300[321] = 0;
   out_4809547188899896300[322] = 0;
   out_4809547188899896300[323] = 1;
}
void h_4(double *state, double *unused, double *out_3814137673664087011) {
   out_3814137673664087011[0] = state[6] + state[9];
   out_3814137673664087011[1] = state[7] + state[10];
   out_3814137673664087011[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2401111911260370945) {
   out_2401111911260370945[0] = 0;
   out_2401111911260370945[1] = 0;
   out_2401111911260370945[2] = 0;
   out_2401111911260370945[3] = 0;
   out_2401111911260370945[4] = 0;
   out_2401111911260370945[5] = 0;
   out_2401111911260370945[6] = 1;
   out_2401111911260370945[7] = 0;
   out_2401111911260370945[8] = 0;
   out_2401111911260370945[9] = 1;
   out_2401111911260370945[10] = 0;
   out_2401111911260370945[11] = 0;
   out_2401111911260370945[12] = 0;
   out_2401111911260370945[13] = 0;
   out_2401111911260370945[14] = 0;
   out_2401111911260370945[15] = 0;
   out_2401111911260370945[16] = 0;
   out_2401111911260370945[17] = 0;
   out_2401111911260370945[18] = 0;
   out_2401111911260370945[19] = 0;
   out_2401111911260370945[20] = 0;
   out_2401111911260370945[21] = 0;
   out_2401111911260370945[22] = 0;
   out_2401111911260370945[23] = 0;
   out_2401111911260370945[24] = 0;
   out_2401111911260370945[25] = 1;
   out_2401111911260370945[26] = 0;
   out_2401111911260370945[27] = 0;
   out_2401111911260370945[28] = 1;
   out_2401111911260370945[29] = 0;
   out_2401111911260370945[30] = 0;
   out_2401111911260370945[31] = 0;
   out_2401111911260370945[32] = 0;
   out_2401111911260370945[33] = 0;
   out_2401111911260370945[34] = 0;
   out_2401111911260370945[35] = 0;
   out_2401111911260370945[36] = 0;
   out_2401111911260370945[37] = 0;
   out_2401111911260370945[38] = 0;
   out_2401111911260370945[39] = 0;
   out_2401111911260370945[40] = 0;
   out_2401111911260370945[41] = 0;
   out_2401111911260370945[42] = 0;
   out_2401111911260370945[43] = 0;
   out_2401111911260370945[44] = 1;
   out_2401111911260370945[45] = 0;
   out_2401111911260370945[46] = 0;
   out_2401111911260370945[47] = 1;
   out_2401111911260370945[48] = 0;
   out_2401111911260370945[49] = 0;
   out_2401111911260370945[50] = 0;
   out_2401111911260370945[51] = 0;
   out_2401111911260370945[52] = 0;
   out_2401111911260370945[53] = 0;
}
void h_10(double *state, double *unused, double *out_2572691970782342090) {
   out_2572691970782342090[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2572691970782342090[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2572691970782342090[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_169383072553636072) {
   out_169383072553636072[0] = 0;
   out_169383072553636072[1] = 9.8100000000000005*cos(state[1]);
   out_169383072553636072[2] = 0;
   out_169383072553636072[3] = 0;
   out_169383072553636072[4] = -state[8];
   out_169383072553636072[5] = state[7];
   out_169383072553636072[6] = 0;
   out_169383072553636072[7] = state[5];
   out_169383072553636072[8] = -state[4];
   out_169383072553636072[9] = 0;
   out_169383072553636072[10] = 0;
   out_169383072553636072[11] = 0;
   out_169383072553636072[12] = 1;
   out_169383072553636072[13] = 0;
   out_169383072553636072[14] = 0;
   out_169383072553636072[15] = 1;
   out_169383072553636072[16] = 0;
   out_169383072553636072[17] = 0;
   out_169383072553636072[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_169383072553636072[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_169383072553636072[20] = 0;
   out_169383072553636072[21] = state[8];
   out_169383072553636072[22] = 0;
   out_169383072553636072[23] = -state[6];
   out_169383072553636072[24] = -state[5];
   out_169383072553636072[25] = 0;
   out_169383072553636072[26] = state[3];
   out_169383072553636072[27] = 0;
   out_169383072553636072[28] = 0;
   out_169383072553636072[29] = 0;
   out_169383072553636072[30] = 0;
   out_169383072553636072[31] = 1;
   out_169383072553636072[32] = 0;
   out_169383072553636072[33] = 0;
   out_169383072553636072[34] = 1;
   out_169383072553636072[35] = 0;
   out_169383072553636072[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_169383072553636072[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_169383072553636072[38] = 0;
   out_169383072553636072[39] = -state[7];
   out_169383072553636072[40] = state[6];
   out_169383072553636072[41] = 0;
   out_169383072553636072[42] = state[4];
   out_169383072553636072[43] = -state[3];
   out_169383072553636072[44] = 0;
   out_169383072553636072[45] = 0;
   out_169383072553636072[46] = 0;
   out_169383072553636072[47] = 0;
   out_169383072553636072[48] = 0;
   out_169383072553636072[49] = 0;
   out_169383072553636072[50] = 1;
   out_169383072553636072[51] = 0;
   out_169383072553636072[52] = 0;
   out_169383072553636072[53] = 1;
}
void h_13(double *state, double *unused, double *out_3286679813593366769) {
   out_3286679813593366769[0] = state[3];
   out_3286679813593366769[1] = state[4];
   out_3286679813593366769[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5209519297056329984) {
   out_5209519297056329984[0] = 0;
   out_5209519297056329984[1] = 0;
   out_5209519297056329984[2] = 0;
   out_5209519297056329984[3] = 1;
   out_5209519297056329984[4] = 0;
   out_5209519297056329984[5] = 0;
   out_5209519297056329984[6] = 0;
   out_5209519297056329984[7] = 0;
   out_5209519297056329984[8] = 0;
   out_5209519297056329984[9] = 0;
   out_5209519297056329984[10] = 0;
   out_5209519297056329984[11] = 0;
   out_5209519297056329984[12] = 0;
   out_5209519297056329984[13] = 0;
   out_5209519297056329984[14] = 0;
   out_5209519297056329984[15] = 0;
   out_5209519297056329984[16] = 0;
   out_5209519297056329984[17] = 0;
   out_5209519297056329984[18] = 0;
   out_5209519297056329984[19] = 0;
   out_5209519297056329984[20] = 0;
   out_5209519297056329984[21] = 0;
   out_5209519297056329984[22] = 1;
   out_5209519297056329984[23] = 0;
   out_5209519297056329984[24] = 0;
   out_5209519297056329984[25] = 0;
   out_5209519297056329984[26] = 0;
   out_5209519297056329984[27] = 0;
   out_5209519297056329984[28] = 0;
   out_5209519297056329984[29] = 0;
   out_5209519297056329984[30] = 0;
   out_5209519297056329984[31] = 0;
   out_5209519297056329984[32] = 0;
   out_5209519297056329984[33] = 0;
   out_5209519297056329984[34] = 0;
   out_5209519297056329984[35] = 0;
   out_5209519297056329984[36] = 0;
   out_5209519297056329984[37] = 0;
   out_5209519297056329984[38] = 0;
   out_5209519297056329984[39] = 0;
   out_5209519297056329984[40] = 0;
   out_5209519297056329984[41] = 1;
   out_5209519297056329984[42] = 0;
   out_5209519297056329984[43] = 0;
   out_5209519297056329984[44] = 0;
   out_5209519297056329984[45] = 0;
   out_5209519297056329984[46] = 0;
   out_5209519297056329984[47] = 0;
   out_5209519297056329984[48] = 0;
   out_5209519297056329984[49] = 0;
   out_5209519297056329984[50] = 0;
   out_5209519297056329984[51] = 0;
   out_5209519297056329984[52] = 0;
   out_5209519297056329984[53] = 0;
}
void h_14(double *state, double *unused, double *out_8175136687489823188) {
   out_8175136687489823188[0] = state[6];
   out_8175136687489823188[1] = state[7];
   out_8175136687489823188[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1562128945079113584) {
   out_1562128945079113584[0] = 0;
   out_1562128945079113584[1] = 0;
   out_1562128945079113584[2] = 0;
   out_1562128945079113584[3] = 0;
   out_1562128945079113584[4] = 0;
   out_1562128945079113584[5] = 0;
   out_1562128945079113584[6] = 1;
   out_1562128945079113584[7] = 0;
   out_1562128945079113584[8] = 0;
   out_1562128945079113584[9] = 0;
   out_1562128945079113584[10] = 0;
   out_1562128945079113584[11] = 0;
   out_1562128945079113584[12] = 0;
   out_1562128945079113584[13] = 0;
   out_1562128945079113584[14] = 0;
   out_1562128945079113584[15] = 0;
   out_1562128945079113584[16] = 0;
   out_1562128945079113584[17] = 0;
   out_1562128945079113584[18] = 0;
   out_1562128945079113584[19] = 0;
   out_1562128945079113584[20] = 0;
   out_1562128945079113584[21] = 0;
   out_1562128945079113584[22] = 0;
   out_1562128945079113584[23] = 0;
   out_1562128945079113584[24] = 0;
   out_1562128945079113584[25] = 1;
   out_1562128945079113584[26] = 0;
   out_1562128945079113584[27] = 0;
   out_1562128945079113584[28] = 0;
   out_1562128945079113584[29] = 0;
   out_1562128945079113584[30] = 0;
   out_1562128945079113584[31] = 0;
   out_1562128945079113584[32] = 0;
   out_1562128945079113584[33] = 0;
   out_1562128945079113584[34] = 0;
   out_1562128945079113584[35] = 0;
   out_1562128945079113584[36] = 0;
   out_1562128945079113584[37] = 0;
   out_1562128945079113584[38] = 0;
   out_1562128945079113584[39] = 0;
   out_1562128945079113584[40] = 0;
   out_1562128945079113584[41] = 0;
   out_1562128945079113584[42] = 0;
   out_1562128945079113584[43] = 0;
   out_1562128945079113584[44] = 1;
   out_1562128945079113584[45] = 0;
   out_1562128945079113584[46] = 0;
   out_1562128945079113584[47] = 0;
   out_1562128945079113584[48] = 0;
   out_1562128945079113584[49] = 0;
   out_1562128945079113584[50] = 0;
   out_1562128945079113584[51] = 0;
   out_1562128945079113584[52] = 0;
   out_1562128945079113584[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6103243799897504957) {
  err_fun(nom_x, delta_x, out_6103243799897504957);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_146478526661214515) {
  inv_err_fun(nom_x, true_x, out_146478526661214515);
}
void pose_H_mod_fun(double *state, double *out_3155272913315083552) {
  H_mod_fun(state, out_3155272913315083552);
}
void pose_f_fun(double *state, double dt, double *out_6984065049060951868) {
  f_fun(state,  dt, out_6984065049060951868);
}
void pose_F_fun(double *state, double dt, double *out_4809547188899896300) {
  F_fun(state,  dt, out_4809547188899896300);
}
void pose_h_4(double *state, double *unused, double *out_3814137673664087011) {
  h_4(state, unused, out_3814137673664087011);
}
void pose_H_4(double *state, double *unused, double *out_2401111911260370945) {
  H_4(state, unused, out_2401111911260370945);
}
void pose_h_10(double *state, double *unused, double *out_2572691970782342090) {
  h_10(state, unused, out_2572691970782342090);
}
void pose_H_10(double *state, double *unused, double *out_169383072553636072) {
  H_10(state, unused, out_169383072553636072);
}
void pose_h_13(double *state, double *unused, double *out_3286679813593366769) {
  h_13(state, unused, out_3286679813593366769);
}
void pose_H_13(double *state, double *unused, double *out_5209519297056329984) {
  H_13(state, unused, out_5209519297056329984);
}
void pose_h_14(double *state, double *unused, double *out_8175136687489823188) {
  h_14(state, unused, out_8175136687489823188);
}
void pose_H_14(double *state, double *unused, double *out_1562128945079113584) {
  H_14(state, unused, out_1562128945079113584);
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
