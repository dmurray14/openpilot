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
void err_fun(double *nom_x, double *delta_x, double *out_6281803680499024336) {
   out_6281803680499024336[0] = delta_x[0] + nom_x[0];
   out_6281803680499024336[1] = delta_x[1] + nom_x[1];
   out_6281803680499024336[2] = delta_x[2] + nom_x[2];
   out_6281803680499024336[3] = delta_x[3] + nom_x[3];
   out_6281803680499024336[4] = delta_x[4] + nom_x[4];
   out_6281803680499024336[5] = delta_x[5] + nom_x[5];
   out_6281803680499024336[6] = delta_x[6] + nom_x[6];
   out_6281803680499024336[7] = delta_x[7] + nom_x[7];
   out_6281803680499024336[8] = delta_x[8] + nom_x[8];
   out_6281803680499024336[9] = delta_x[9] + nom_x[9];
   out_6281803680499024336[10] = delta_x[10] + nom_x[10];
   out_6281803680499024336[11] = delta_x[11] + nom_x[11];
   out_6281803680499024336[12] = delta_x[12] + nom_x[12];
   out_6281803680499024336[13] = delta_x[13] + nom_x[13];
   out_6281803680499024336[14] = delta_x[14] + nom_x[14];
   out_6281803680499024336[15] = delta_x[15] + nom_x[15];
   out_6281803680499024336[16] = delta_x[16] + nom_x[16];
   out_6281803680499024336[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6034412114087537713) {
   out_6034412114087537713[0] = -nom_x[0] + true_x[0];
   out_6034412114087537713[1] = -nom_x[1] + true_x[1];
   out_6034412114087537713[2] = -nom_x[2] + true_x[2];
   out_6034412114087537713[3] = -nom_x[3] + true_x[3];
   out_6034412114087537713[4] = -nom_x[4] + true_x[4];
   out_6034412114087537713[5] = -nom_x[5] + true_x[5];
   out_6034412114087537713[6] = -nom_x[6] + true_x[6];
   out_6034412114087537713[7] = -nom_x[7] + true_x[7];
   out_6034412114087537713[8] = -nom_x[8] + true_x[8];
   out_6034412114087537713[9] = -nom_x[9] + true_x[9];
   out_6034412114087537713[10] = -nom_x[10] + true_x[10];
   out_6034412114087537713[11] = -nom_x[11] + true_x[11];
   out_6034412114087537713[12] = -nom_x[12] + true_x[12];
   out_6034412114087537713[13] = -nom_x[13] + true_x[13];
   out_6034412114087537713[14] = -nom_x[14] + true_x[14];
   out_6034412114087537713[15] = -nom_x[15] + true_x[15];
   out_6034412114087537713[16] = -nom_x[16] + true_x[16];
   out_6034412114087537713[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_901767501130278655) {
   out_901767501130278655[0] = 1.0;
   out_901767501130278655[1] = 0.0;
   out_901767501130278655[2] = 0.0;
   out_901767501130278655[3] = 0.0;
   out_901767501130278655[4] = 0.0;
   out_901767501130278655[5] = 0.0;
   out_901767501130278655[6] = 0.0;
   out_901767501130278655[7] = 0.0;
   out_901767501130278655[8] = 0.0;
   out_901767501130278655[9] = 0.0;
   out_901767501130278655[10] = 0.0;
   out_901767501130278655[11] = 0.0;
   out_901767501130278655[12] = 0.0;
   out_901767501130278655[13] = 0.0;
   out_901767501130278655[14] = 0.0;
   out_901767501130278655[15] = 0.0;
   out_901767501130278655[16] = 0.0;
   out_901767501130278655[17] = 0.0;
   out_901767501130278655[18] = 0.0;
   out_901767501130278655[19] = 1.0;
   out_901767501130278655[20] = 0.0;
   out_901767501130278655[21] = 0.0;
   out_901767501130278655[22] = 0.0;
   out_901767501130278655[23] = 0.0;
   out_901767501130278655[24] = 0.0;
   out_901767501130278655[25] = 0.0;
   out_901767501130278655[26] = 0.0;
   out_901767501130278655[27] = 0.0;
   out_901767501130278655[28] = 0.0;
   out_901767501130278655[29] = 0.0;
   out_901767501130278655[30] = 0.0;
   out_901767501130278655[31] = 0.0;
   out_901767501130278655[32] = 0.0;
   out_901767501130278655[33] = 0.0;
   out_901767501130278655[34] = 0.0;
   out_901767501130278655[35] = 0.0;
   out_901767501130278655[36] = 0.0;
   out_901767501130278655[37] = 0.0;
   out_901767501130278655[38] = 1.0;
   out_901767501130278655[39] = 0.0;
   out_901767501130278655[40] = 0.0;
   out_901767501130278655[41] = 0.0;
   out_901767501130278655[42] = 0.0;
   out_901767501130278655[43] = 0.0;
   out_901767501130278655[44] = 0.0;
   out_901767501130278655[45] = 0.0;
   out_901767501130278655[46] = 0.0;
   out_901767501130278655[47] = 0.0;
   out_901767501130278655[48] = 0.0;
   out_901767501130278655[49] = 0.0;
   out_901767501130278655[50] = 0.0;
   out_901767501130278655[51] = 0.0;
   out_901767501130278655[52] = 0.0;
   out_901767501130278655[53] = 0.0;
   out_901767501130278655[54] = 0.0;
   out_901767501130278655[55] = 0.0;
   out_901767501130278655[56] = 0.0;
   out_901767501130278655[57] = 1.0;
   out_901767501130278655[58] = 0.0;
   out_901767501130278655[59] = 0.0;
   out_901767501130278655[60] = 0.0;
   out_901767501130278655[61] = 0.0;
   out_901767501130278655[62] = 0.0;
   out_901767501130278655[63] = 0.0;
   out_901767501130278655[64] = 0.0;
   out_901767501130278655[65] = 0.0;
   out_901767501130278655[66] = 0.0;
   out_901767501130278655[67] = 0.0;
   out_901767501130278655[68] = 0.0;
   out_901767501130278655[69] = 0.0;
   out_901767501130278655[70] = 0.0;
   out_901767501130278655[71] = 0.0;
   out_901767501130278655[72] = 0.0;
   out_901767501130278655[73] = 0.0;
   out_901767501130278655[74] = 0.0;
   out_901767501130278655[75] = 0.0;
   out_901767501130278655[76] = 1.0;
   out_901767501130278655[77] = 0.0;
   out_901767501130278655[78] = 0.0;
   out_901767501130278655[79] = 0.0;
   out_901767501130278655[80] = 0.0;
   out_901767501130278655[81] = 0.0;
   out_901767501130278655[82] = 0.0;
   out_901767501130278655[83] = 0.0;
   out_901767501130278655[84] = 0.0;
   out_901767501130278655[85] = 0.0;
   out_901767501130278655[86] = 0.0;
   out_901767501130278655[87] = 0.0;
   out_901767501130278655[88] = 0.0;
   out_901767501130278655[89] = 0.0;
   out_901767501130278655[90] = 0.0;
   out_901767501130278655[91] = 0.0;
   out_901767501130278655[92] = 0.0;
   out_901767501130278655[93] = 0.0;
   out_901767501130278655[94] = 0.0;
   out_901767501130278655[95] = 1.0;
   out_901767501130278655[96] = 0.0;
   out_901767501130278655[97] = 0.0;
   out_901767501130278655[98] = 0.0;
   out_901767501130278655[99] = 0.0;
   out_901767501130278655[100] = 0.0;
   out_901767501130278655[101] = 0.0;
   out_901767501130278655[102] = 0.0;
   out_901767501130278655[103] = 0.0;
   out_901767501130278655[104] = 0.0;
   out_901767501130278655[105] = 0.0;
   out_901767501130278655[106] = 0.0;
   out_901767501130278655[107] = 0.0;
   out_901767501130278655[108] = 0.0;
   out_901767501130278655[109] = 0.0;
   out_901767501130278655[110] = 0.0;
   out_901767501130278655[111] = 0.0;
   out_901767501130278655[112] = 0.0;
   out_901767501130278655[113] = 0.0;
   out_901767501130278655[114] = 1.0;
   out_901767501130278655[115] = 0.0;
   out_901767501130278655[116] = 0.0;
   out_901767501130278655[117] = 0.0;
   out_901767501130278655[118] = 0.0;
   out_901767501130278655[119] = 0.0;
   out_901767501130278655[120] = 0.0;
   out_901767501130278655[121] = 0.0;
   out_901767501130278655[122] = 0.0;
   out_901767501130278655[123] = 0.0;
   out_901767501130278655[124] = 0.0;
   out_901767501130278655[125] = 0.0;
   out_901767501130278655[126] = 0.0;
   out_901767501130278655[127] = 0.0;
   out_901767501130278655[128] = 0.0;
   out_901767501130278655[129] = 0.0;
   out_901767501130278655[130] = 0.0;
   out_901767501130278655[131] = 0.0;
   out_901767501130278655[132] = 0.0;
   out_901767501130278655[133] = 1.0;
   out_901767501130278655[134] = 0.0;
   out_901767501130278655[135] = 0.0;
   out_901767501130278655[136] = 0.0;
   out_901767501130278655[137] = 0.0;
   out_901767501130278655[138] = 0.0;
   out_901767501130278655[139] = 0.0;
   out_901767501130278655[140] = 0.0;
   out_901767501130278655[141] = 0.0;
   out_901767501130278655[142] = 0.0;
   out_901767501130278655[143] = 0.0;
   out_901767501130278655[144] = 0.0;
   out_901767501130278655[145] = 0.0;
   out_901767501130278655[146] = 0.0;
   out_901767501130278655[147] = 0.0;
   out_901767501130278655[148] = 0.0;
   out_901767501130278655[149] = 0.0;
   out_901767501130278655[150] = 0.0;
   out_901767501130278655[151] = 0.0;
   out_901767501130278655[152] = 1.0;
   out_901767501130278655[153] = 0.0;
   out_901767501130278655[154] = 0.0;
   out_901767501130278655[155] = 0.0;
   out_901767501130278655[156] = 0.0;
   out_901767501130278655[157] = 0.0;
   out_901767501130278655[158] = 0.0;
   out_901767501130278655[159] = 0.0;
   out_901767501130278655[160] = 0.0;
   out_901767501130278655[161] = 0.0;
   out_901767501130278655[162] = 0.0;
   out_901767501130278655[163] = 0.0;
   out_901767501130278655[164] = 0.0;
   out_901767501130278655[165] = 0.0;
   out_901767501130278655[166] = 0.0;
   out_901767501130278655[167] = 0.0;
   out_901767501130278655[168] = 0.0;
   out_901767501130278655[169] = 0.0;
   out_901767501130278655[170] = 0.0;
   out_901767501130278655[171] = 1.0;
   out_901767501130278655[172] = 0.0;
   out_901767501130278655[173] = 0.0;
   out_901767501130278655[174] = 0.0;
   out_901767501130278655[175] = 0.0;
   out_901767501130278655[176] = 0.0;
   out_901767501130278655[177] = 0.0;
   out_901767501130278655[178] = 0.0;
   out_901767501130278655[179] = 0.0;
   out_901767501130278655[180] = 0.0;
   out_901767501130278655[181] = 0.0;
   out_901767501130278655[182] = 0.0;
   out_901767501130278655[183] = 0.0;
   out_901767501130278655[184] = 0.0;
   out_901767501130278655[185] = 0.0;
   out_901767501130278655[186] = 0.0;
   out_901767501130278655[187] = 0.0;
   out_901767501130278655[188] = 0.0;
   out_901767501130278655[189] = 0.0;
   out_901767501130278655[190] = 1.0;
   out_901767501130278655[191] = 0.0;
   out_901767501130278655[192] = 0.0;
   out_901767501130278655[193] = 0.0;
   out_901767501130278655[194] = 0.0;
   out_901767501130278655[195] = 0.0;
   out_901767501130278655[196] = 0.0;
   out_901767501130278655[197] = 0.0;
   out_901767501130278655[198] = 0.0;
   out_901767501130278655[199] = 0.0;
   out_901767501130278655[200] = 0.0;
   out_901767501130278655[201] = 0.0;
   out_901767501130278655[202] = 0.0;
   out_901767501130278655[203] = 0.0;
   out_901767501130278655[204] = 0.0;
   out_901767501130278655[205] = 0.0;
   out_901767501130278655[206] = 0.0;
   out_901767501130278655[207] = 0.0;
   out_901767501130278655[208] = 0.0;
   out_901767501130278655[209] = 1.0;
   out_901767501130278655[210] = 0.0;
   out_901767501130278655[211] = 0.0;
   out_901767501130278655[212] = 0.0;
   out_901767501130278655[213] = 0.0;
   out_901767501130278655[214] = 0.0;
   out_901767501130278655[215] = 0.0;
   out_901767501130278655[216] = 0.0;
   out_901767501130278655[217] = 0.0;
   out_901767501130278655[218] = 0.0;
   out_901767501130278655[219] = 0.0;
   out_901767501130278655[220] = 0.0;
   out_901767501130278655[221] = 0.0;
   out_901767501130278655[222] = 0.0;
   out_901767501130278655[223] = 0.0;
   out_901767501130278655[224] = 0.0;
   out_901767501130278655[225] = 0.0;
   out_901767501130278655[226] = 0.0;
   out_901767501130278655[227] = 0.0;
   out_901767501130278655[228] = 1.0;
   out_901767501130278655[229] = 0.0;
   out_901767501130278655[230] = 0.0;
   out_901767501130278655[231] = 0.0;
   out_901767501130278655[232] = 0.0;
   out_901767501130278655[233] = 0.0;
   out_901767501130278655[234] = 0.0;
   out_901767501130278655[235] = 0.0;
   out_901767501130278655[236] = 0.0;
   out_901767501130278655[237] = 0.0;
   out_901767501130278655[238] = 0.0;
   out_901767501130278655[239] = 0.0;
   out_901767501130278655[240] = 0.0;
   out_901767501130278655[241] = 0.0;
   out_901767501130278655[242] = 0.0;
   out_901767501130278655[243] = 0.0;
   out_901767501130278655[244] = 0.0;
   out_901767501130278655[245] = 0.0;
   out_901767501130278655[246] = 0.0;
   out_901767501130278655[247] = 1.0;
   out_901767501130278655[248] = 0.0;
   out_901767501130278655[249] = 0.0;
   out_901767501130278655[250] = 0.0;
   out_901767501130278655[251] = 0.0;
   out_901767501130278655[252] = 0.0;
   out_901767501130278655[253] = 0.0;
   out_901767501130278655[254] = 0.0;
   out_901767501130278655[255] = 0.0;
   out_901767501130278655[256] = 0.0;
   out_901767501130278655[257] = 0.0;
   out_901767501130278655[258] = 0.0;
   out_901767501130278655[259] = 0.0;
   out_901767501130278655[260] = 0.0;
   out_901767501130278655[261] = 0.0;
   out_901767501130278655[262] = 0.0;
   out_901767501130278655[263] = 0.0;
   out_901767501130278655[264] = 0.0;
   out_901767501130278655[265] = 0.0;
   out_901767501130278655[266] = 1.0;
   out_901767501130278655[267] = 0.0;
   out_901767501130278655[268] = 0.0;
   out_901767501130278655[269] = 0.0;
   out_901767501130278655[270] = 0.0;
   out_901767501130278655[271] = 0.0;
   out_901767501130278655[272] = 0.0;
   out_901767501130278655[273] = 0.0;
   out_901767501130278655[274] = 0.0;
   out_901767501130278655[275] = 0.0;
   out_901767501130278655[276] = 0.0;
   out_901767501130278655[277] = 0.0;
   out_901767501130278655[278] = 0.0;
   out_901767501130278655[279] = 0.0;
   out_901767501130278655[280] = 0.0;
   out_901767501130278655[281] = 0.0;
   out_901767501130278655[282] = 0.0;
   out_901767501130278655[283] = 0.0;
   out_901767501130278655[284] = 0.0;
   out_901767501130278655[285] = 1.0;
   out_901767501130278655[286] = 0.0;
   out_901767501130278655[287] = 0.0;
   out_901767501130278655[288] = 0.0;
   out_901767501130278655[289] = 0.0;
   out_901767501130278655[290] = 0.0;
   out_901767501130278655[291] = 0.0;
   out_901767501130278655[292] = 0.0;
   out_901767501130278655[293] = 0.0;
   out_901767501130278655[294] = 0.0;
   out_901767501130278655[295] = 0.0;
   out_901767501130278655[296] = 0.0;
   out_901767501130278655[297] = 0.0;
   out_901767501130278655[298] = 0.0;
   out_901767501130278655[299] = 0.0;
   out_901767501130278655[300] = 0.0;
   out_901767501130278655[301] = 0.0;
   out_901767501130278655[302] = 0.0;
   out_901767501130278655[303] = 0.0;
   out_901767501130278655[304] = 1.0;
   out_901767501130278655[305] = 0.0;
   out_901767501130278655[306] = 0.0;
   out_901767501130278655[307] = 0.0;
   out_901767501130278655[308] = 0.0;
   out_901767501130278655[309] = 0.0;
   out_901767501130278655[310] = 0.0;
   out_901767501130278655[311] = 0.0;
   out_901767501130278655[312] = 0.0;
   out_901767501130278655[313] = 0.0;
   out_901767501130278655[314] = 0.0;
   out_901767501130278655[315] = 0.0;
   out_901767501130278655[316] = 0.0;
   out_901767501130278655[317] = 0.0;
   out_901767501130278655[318] = 0.0;
   out_901767501130278655[319] = 0.0;
   out_901767501130278655[320] = 0.0;
   out_901767501130278655[321] = 0.0;
   out_901767501130278655[322] = 0.0;
   out_901767501130278655[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4493660188842167325) {
   out_4493660188842167325[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4493660188842167325[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4493660188842167325[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4493660188842167325[3] = dt*state[12] + state[3];
   out_4493660188842167325[4] = dt*state[13] + state[4];
   out_4493660188842167325[5] = dt*state[14] + state[5];
   out_4493660188842167325[6] = state[6];
   out_4493660188842167325[7] = state[7];
   out_4493660188842167325[8] = state[8];
   out_4493660188842167325[9] = state[9];
   out_4493660188842167325[10] = state[10];
   out_4493660188842167325[11] = state[11];
   out_4493660188842167325[12] = state[12];
   out_4493660188842167325[13] = state[13];
   out_4493660188842167325[14] = state[14];
   out_4493660188842167325[15] = state[15];
   out_4493660188842167325[16] = state[16];
   out_4493660188842167325[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7065035879071260687) {
   out_7065035879071260687[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7065035879071260687[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7065035879071260687[2] = 0;
   out_7065035879071260687[3] = 0;
   out_7065035879071260687[4] = 0;
   out_7065035879071260687[5] = 0;
   out_7065035879071260687[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7065035879071260687[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7065035879071260687[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7065035879071260687[9] = 0;
   out_7065035879071260687[10] = 0;
   out_7065035879071260687[11] = 0;
   out_7065035879071260687[12] = 0;
   out_7065035879071260687[13] = 0;
   out_7065035879071260687[14] = 0;
   out_7065035879071260687[15] = 0;
   out_7065035879071260687[16] = 0;
   out_7065035879071260687[17] = 0;
   out_7065035879071260687[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7065035879071260687[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7065035879071260687[20] = 0;
   out_7065035879071260687[21] = 0;
   out_7065035879071260687[22] = 0;
   out_7065035879071260687[23] = 0;
   out_7065035879071260687[24] = 0;
   out_7065035879071260687[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7065035879071260687[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7065035879071260687[27] = 0;
   out_7065035879071260687[28] = 0;
   out_7065035879071260687[29] = 0;
   out_7065035879071260687[30] = 0;
   out_7065035879071260687[31] = 0;
   out_7065035879071260687[32] = 0;
   out_7065035879071260687[33] = 0;
   out_7065035879071260687[34] = 0;
   out_7065035879071260687[35] = 0;
   out_7065035879071260687[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7065035879071260687[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7065035879071260687[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7065035879071260687[39] = 0;
   out_7065035879071260687[40] = 0;
   out_7065035879071260687[41] = 0;
   out_7065035879071260687[42] = 0;
   out_7065035879071260687[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7065035879071260687[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7065035879071260687[45] = 0;
   out_7065035879071260687[46] = 0;
   out_7065035879071260687[47] = 0;
   out_7065035879071260687[48] = 0;
   out_7065035879071260687[49] = 0;
   out_7065035879071260687[50] = 0;
   out_7065035879071260687[51] = 0;
   out_7065035879071260687[52] = 0;
   out_7065035879071260687[53] = 0;
   out_7065035879071260687[54] = 0;
   out_7065035879071260687[55] = 0;
   out_7065035879071260687[56] = 0;
   out_7065035879071260687[57] = 1;
   out_7065035879071260687[58] = 0;
   out_7065035879071260687[59] = 0;
   out_7065035879071260687[60] = 0;
   out_7065035879071260687[61] = 0;
   out_7065035879071260687[62] = 0;
   out_7065035879071260687[63] = 0;
   out_7065035879071260687[64] = 0;
   out_7065035879071260687[65] = 0;
   out_7065035879071260687[66] = dt;
   out_7065035879071260687[67] = 0;
   out_7065035879071260687[68] = 0;
   out_7065035879071260687[69] = 0;
   out_7065035879071260687[70] = 0;
   out_7065035879071260687[71] = 0;
   out_7065035879071260687[72] = 0;
   out_7065035879071260687[73] = 0;
   out_7065035879071260687[74] = 0;
   out_7065035879071260687[75] = 0;
   out_7065035879071260687[76] = 1;
   out_7065035879071260687[77] = 0;
   out_7065035879071260687[78] = 0;
   out_7065035879071260687[79] = 0;
   out_7065035879071260687[80] = 0;
   out_7065035879071260687[81] = 0;
   out_7065035879071260687[82] = 0;
   out_7065035879071260687[83] = 0;
   out_7065035879071260687[84] = 0;
   out_7065035879071260687[85] = dt;
   out_7065035879071260687[86] = 0;
   out_7065035879071260687[87] = 0;
   out_7065035879071260687[88] = 0;
   out_7065035879071260687[89] = 0;
   out_7065035879071260687[90] = 0;
   out_7065035879071260687[91] = 0;
   out_7065035879071260687[92] = 0;
   out_7065035879071260687[93] = 0;
   out_7065035879071260687[94] = 0;
   out_7065035879071260687[95] = 1;
   out_7065035879071260687[96] = 0;
   out_7065035879071260687[97] = 0;
   out_7065035879071260687[98] = 0;
   out_7065035879071260687[99] = 0;
   out_7065035879071260687[100] = 0;
   out_7065035879071260687[101] = 0;
   out_7065035879071260687[102] = 0;
   out_7065035879071260687[103] = 0;
   out_7065035879071260687[104] = dt;
   out_7065035879071260687[105] = 0;
   out_7065035879071260687[106] = 0;
   out_7065035879071260687[107] = 0;
   out_7065035879071260687[108] = 0;
   out_7065035879071260687[109] = 0;
   out_7065035879071260687[110] = 0;
   out_7065035879071260687[111] = 0;
   out_7065035879071260687[112] = 0;
   out_7065035879071260687[113] = 0;
   out_7065035879071260687[114] = 1;
   out_7065035879071260687[115] = 0;
   out_7065035879071260687[116] = 0;
   out_7065035879071260687[117] = 0;
   out_7065035879071260687[118] = 0;
   out_7065035879071260687[119] = 0;
   out_7065035879071260687[120] = 0;
   out_7065035879071260687[121] = 0;
   out_7065035879071260687[122] = 0;
   out_7065035879071260687[123] = 0;
   out_7065035879071260687[124] = 0;
   out_7065035879071260687[125] = 0;
   out_7065035879071260687[126] = 0;
   out_7065035879071260687[127] = 0;
   out_7065035879071260687[128] = 0;
   out_7065035879071260687[129] = 0;
   out_7065035879071260687[130] = 0;
   out_7065035879071260687[131] = 0;
   out_7065035879071260687[132] = 0;
   out_7065035879071260687[133] = 1;
   out_7065035879071260687[134] = 0;
   out_7065035879071260687[135] = 0;
   out_7065035879071260687[136] = 0;
   out_7065035879071260687[137] = 0;
   out_7065035879071260687[138] = 0;
   out_7065035879071260687[139] = 0;
   out_7065035879071260687[140] = 0;
   out_7065035879071260687[141] = 0;
   out_7065035879071260687[142] = 0;
   out_7065035879071260687[143] = 0;
   out_7065035879071260687[144] = 0;
   out_7065035879071260687[145] = 0;
   out_7065035879071260687[146] = 0;
   out_7065035879071260687[147] = 0;
   out_7065035879071260687[148] = 0;
   out_7065035879071260687[149] = 0;
   out_7065035879071260687[150] = 0;
   out_7065035879071260687[151] = 0;
   out_7065035879071260687[152] = 1;
   out_7065035879071260687[153] = 0;
   out_7065035879071260687[154] = 0;
   out_7065035879071260687[155] = 0;
   out_7065035879071260687[156] = 0;
   out_7065035879071260687[157] = 0;
   out_7065035879071260687[158] = 0;
   out_7065035879071260687[159] = 0;
   out_7065035879071260687[160] = 0;
   out_7065035879071260687[161] = 0;
   out_7065035879071260687[162] = 0;
   out_7065035879071260687[163] = 0;
   out_7065035879071260687[164] = 0;
   out_7065035879071260687[165] = 0;
   out_7065035879071260687[166] = 0;
   out_7065035879071260687[167] = 0;
   out_7065035879071260687[168] = 0;
   out_7065035879071260687[169] = 0;
   out_7065035879071260687[170] = 0;
   out_7065035879071260687[171] = 1;
   out_7065035879071260687[172] = 0;
   out_7065035879071260687[173] = 0;
   out_7065035879071260687[174] = 0;
   out_7065035879071260687[175] = 0;
   out_7065035879071260687[176] = 0;
   out_7065035879071260687[177] = 0;
   out_7065035879071260687[178] = 0;
   out_7065035879071260687[179] = 0;
   out_7065035879071260687[180] = 0;
   out_7065035879071260687[181] = 0;
   out_7065035879071260687[182] = 0;
   out_7065035879071260687[183] = 0;
   out_7065035879071260687[184] = 0;
   out_7065035879071260687[185] = 0;
   out_7065035879071260687[186] = 0;
   out_7065035879071260687[187] = 0;
   out_7065035879071260687[188] = 0;
   out_7065035879071260687[189] = 0;
   out_7065035879071260687[190] = 1;
   out_7065035879071260687[191] = 0;
   out_7065035879071260687[192] = 0;
   out_7065035879071260687[193] = 0;
   out_7065035879071260687[194] = 0;
   out_7065035879071260687[195] = 0;
   out_7065035879071260687[196] = 0;
   out_7065035879071260687[197] = 0;
   out_7065035879071260687[198] = 0;
   out_7065035879071260687[199] = 0;
   out_7065035879071260687[200] = 0;
   out_7065035879071260687[201] = 0;
   out_7065035879071260687[202] = 0;
   out_7065035879071260687[203] = 0;
   out_7065035879071260687[204] = 0;
   out_7065035879071260687[205] = 0;
   out_7065035879071260687[206] = 0;
   out_7065035879071260687[207] = 0;
   out_7065035879071260687[208] = 0;
   out_7065035879071260687[209] = 1;
   out_7065035879071260687[210] = 0;
   out_7065035879071260687[211] = 0;
   out_7065035879071260687[212] = 0;
   out_7065035879071260687[213] = 0;
   out_7065035879071260687[214] = 0;
   out_7065035879071260687[215] = 0;
   out_7065035879071260687[216] = 0;
   out_7065035879071260687[217] = 0;
   out_7065035879071260687[218] = 0;
   out_7065035879071260687[219] = 0;
   out_7065035879071260687[220] = 0;
   out_7065035879071260687[221] = 0;
   out_7065035879071260687[222] = 0;
   out_7065035879071260687[223] = 0;
   out_7065035879071260687[224] = 0;
   out_7065035879071260687[225] = 0;
   out_7065035879071260687[226] = 0;
   out_7065035879071260687[227] = 0;
   out_7065035879071260687[228] = 1;
   out_7065035879071260687[229] = 0;
   out_7065035879071260687[230] = 0;
   out_7065035879071260687[231] = 0;
   out_7065035879071260687[232] = 0;
   out_7065035879071260687[233] = 0;
   out_7065035879071260687[234] = 0;
   out_7065035879071260687[235] = 0;
   out_7065035879071260687[236] = 0;
   out_7065035879071260687[237] = 0;
   out_7065035879071260687[238] = 0;
   out_7065035879071260687[239] = 0;
   out_7065035879071260687[240] = 0;
   out_7065035879071260687[241] = 0;
   out_7065035879071260687[242] = 0;
   out_7065035879071260687[243] = 0;
   out_7065035879071260687[244] = 0;
   out_7065035879071260687[245] = 0;
   out_7065035879071260687[246] = 0;
   out_7065035879071260687[247] = 1;
   out_7065035879071260687[248] = 0;
   out_7065035879071260687[249] = 0;
   out_7065035879071260687[250] = 0;
   out_7065035879071260687[251] = 0;
   out_7065035879071260687[252] = 0;
   out_7065035879071260687[253] = 0;
   out_7065035879071260687[254] = 0;
   out_7065035879071260687[255] = 0;
   out_7065035879071260687[256] = 0;
   out_7065035879071260687[257] = 0;
   out_7065035879071260687[258] = 0;
   out_7065035879071260687[259] = 0;
   out_7065035879071260687[260] = 0;
   out_7065035879071260687[261] = 0;
   out_7065035879071260687[262] = 0;
   out_7065035879071260687[263] = 0;
   out_7065035879071260687[264] = 0;
   out_7065035879071260687[265] = 0;
   out_7065035879071260687[266] = 1;
   out_7065035879071260687[267] = 0;
   out_7065035879071260687[268] = 0;
   out_7065035879071260687[269] = 0;
   out_7065035879071260687[270] = 0;
   out_7065035879071260687[271] = 0;
   out_7065035879071260687[272] = 0;
   out_7065035879071260687[273] = 0;
   out_7065035879071260687[274] = 0;
   out_7065035879071260687[275] = 0;
   out_7065035879071260687[276] = 0;
   out_7065035879071260687[277] = 0;
   out_7065035879071260687[278] = 0;
   out_7065035879071260687[279] = 0;
   out_7065035879071260687[280] = 0;
   out_7065035879071260687[281] = 0;
   out_7065035879071260687[282] = 0;
   out_7065035879071260687[283] = 0;
   out_7065035879071260687[284] = 0;
   out_7065035879071260687[285] = 1;
   out_7065035879071260687[286] = 0;
   out_7065035879071260687[287] = 0;
   out_7065035879071260687[288] = 0;
   out_7065035879071260687[289] = 0;
   out_7065035879071260687[290] = 0;
   out_7065035879071260687[291] = 0;
   out_7065035879071260687[292] = 0;
   out_7065035879071260687[293] = 0;
   out_7065035879071260687[294] = 0;
   out_7065035879071260687[295] = 0;
   out_7065035879071260687[296] = 0;
   out_7065035879071260687[297] = 0;
   out_7065035879071260687[298] = 0;
   out_7065035879071260687[299] = 0;
   out_7065035879071260687[300] = 0;
   out_7065035879071260687[301] = 0;
   out_7065035879071260687[302] = 0;
   out_7065035879071260687[303] = 0;
   out_7065035879071260687[304] = 1;
   out_7065035879071260687[305] = 0;
   out_7065035879071260687[306] = 0;
   out_7065035879071260687[307] = 0;
   out_7065035879071260687[308] = 0;
   out_7065035879071260687[309] = 0;
   out_7065035879071260687[310] = 0;
   out_7065035879071260687[311] = 0;
   out_7065035879071260687[312] = 0;
   out_7065035879071260687[313] = 0;
   out_7065035879071260687[314] = 0;
   out_7065035879071260687[315] = 0;
   out_7065035879071260687[316] = 0;
   out_7065035879071260687[317] = 0;
   out_7065035879071260687[318] = 0;
   out_7065035879071260687[319] = 0;
   out_7065035879071260687[320] = 0;
   out_7065035879071260687[321] = 0;
   out_7065035879071260687[322] = 0;
   out_7065035879071260687[323] = 1;
}
void h_4(double *state, double *unused, double *out_90425710996027233) {
   out_90425710996027233[0] = state[6] + state[9];
   out_90425710996027233[1] = state[7] + state[10];
   out_90425710996027233[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_222367803063140220) {
   out_222367803063140220[0] = 0;
   out_222367803063140220[1] = 0;
   out_222367803063140220[2] = 0;
   out_222367803063140220[3] = 0;
   out_222367803063140220[4] = 0;
   out_222367803063140220[5] = 0;
   out_222367803063140220[6] = 1;
   out_222367803063140220[7] = 0;
   out_222367803063140220[8] = 0;
   out_222367803063140220[9] = 1;
   out_222367803063140220[10] = 0;
   out_222367803063140220[11] = 0;
   out_222367803063140220[12] = 0;
   out_222367803063140220[13] = 0;
   out_222367803063140220[14] = 0;
   out_222367803063140220[15] = 0;
   out_222367803063140220[16] = 0;
   out_222367803063140220[17] = 0;
   out_222367803063140220[18] = 0;
   out_222367803063140220[19] = 0;
   out_222367803063140220[20] = 0;
   out_222367803063140220[21] = 0;
   out_222367803063140220[22] = 0;
   out_222367803063140220[23] = 0;
   out_222367803063140220[24] = 0;
   out_222367803063140220[25] = 1;
   out_222367803063140220[26] = 0;
   out_222367803063140220[27] = 0;
   out_222367803063140220[28] = 1;
   out_222367803063140220[29] = 0;
   out_222367803063140220[30] = 0;
   out_222367803063140220[31] = 0;
   out_222367803063140220[32] = 0;
   out_222367803063140220[33] = 0;
   out_222367803063140220[34] = 0;
   out_222367803063140220[35] = 0;
   out_222367803063140220[36] = 0;
   out_222367803063140220[37] = 0;
   out_222367803063140220[38] = 0;
   out_222367803063140220[39] = 0;
   out_222367803063140220[40] = 0;
   out_222367803063140220[41] = 0;
   out_222367803063140220[42] = 0;
   out_222367803063140220[43] = 0;
   out_222367803063140220[44] = 1;
   out_222367803063140220[45] = 0;
   out_222367803063140220[46] = 0;
   out_222367803063140220[47] = 1;
   out_222367803063140220[48] = 0;
   out_222367803063140220[49] = 0;
   out_222367803063140220[50] = 0;
   out_222367803063140220[51] = 0;
   out_222367803063140220[52] = 0;
   out_222367803063140220[53] = 0;
}
void h_10(double *state, double *unused, double *out_7186889941284990696) {
   out_7186889941284990696[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7186889941284990696[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7186889941284990696[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1895697602673263268) {
   out_1895697602673263268[0] = 0;
   out_1895697602673263268[1] = 9.8100000000000005*cos(state[1]);
   out_1895697602673263268[2] = 0;
   out_1895697602673263268[3] = 0;
   out_1895697602673263268[4] = -state[8];
   out_1895697602673263268[5] = state[7];
   out_1895697602673263268[6] = 0;
   out_1895697602673263268[7] = state[5];
   out_1895697602673263268[8] = -state[4];
   out_1895697602673263268[9] = 0;
   out_1895697602673263268[10] = 0;
   out_1895697602673263268[11] = 0;
   out_1895697602673263268[12] = 1;
   out_1895697602673263268[13] = 0;
   out_1895697602673263268[14] = 0;
   out_1895697602673263268[15] = 1;
   out_1895697602673263268[16] = 0;
   out_1895697602673263268[17] = 0;
   out_1895697602673263268[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1895697602673263268[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1895697602673263268[20] = 0;
   out_1895697602673263268[21] = state[8];
   out_1895697602673263268[22] = 0;
   out_1895697602673263268[23] = -state[6];
   out_1895697602673263268[24] = -state[5];
   out_1895697602673263268[25] = 0;
   out_1895697602673263268[26] = state[3];
   out_1895697602673263268[27] = 0;
   out_1895697602673263268[28] = 0;
   out_1895697602673263268[29] = 0;
   out_1895697602673263268[30] = 0;
   out_1895697602673263268[31] = 1;
   out_1895697602673263268[32] = 0;
   out_1895697602673263268[33] = 0;
   out_1895697602673263268[34] = 1;
   out_1895697602673263268[35] = 0;
   out_1895697602673263268[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1895697602673263268[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1895697602673263268[38] = 0;
   out_1895697602673263268[39] = -state[7];
   out_1895697602673263268[40] = state[6];
   out_1895697602673263268[41] = 0;
   out_1895697602673263268[42] = state[4];
   out_1895697602673263268[43] = -state[3];
   out_1895697602673263268[44] = 0;
   out_1895697602673263268[45] = 0;
   out_1895697602673263268[46] = 0;
   out_1895697602673263268[47] = 0;
   out_1895697602673263268[48] = 0;
   out_1895697602673263268[49] = 0;
   out_1895697602673263268[50] = 1;
   out_1895697602673263268[51] = 0;
   out_1895697602673263268[52] = 0;
   out_1895697602673263268[53] = 1;
}
void h_13(double *state, double *unused, double *out_4948022174825998667) {
   out_4948022174825998667[0] = state[3];
   out_4948022174825998667[1] = state[4];
   out_4948022174825998667[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3434641628395473021) {
   out_3434641628395473021[0] = 0;
   out_3434641628395473021[1] = 0;
   out_3434641628395473021[2] = 0;
   out_3434641628395473021[3] = 1;
   out_3434641628395473021[4] = 0;
   out_3434641628395473021[5] = 0;
   out_3434641628395473021[6] = 0;
   out_3434641628395473021[7] = 0;
   out_3434641628395473021[8] = 0;
   out_3434641628395473021[9] = 0;
   out_3434641628395473021[10] = 0;
   out_3434641628395473021[11] = 0;
   out_3434641628395473021[12] = 0;
   out_3434641628395473021[13] = 0;
   out_3434641628395473021[14] = 0;
   out_3434641628395473021[15] = 0;
   out_3434641628395473021[16] = 0;
   out_3434641628395473021[17] = 0;
   out_3434641628395473021[18] = 0;
   out_3434641628395473021[19] = 0;
   out_3434641628395473021[20] = 0;
   out_3434641628395473021[21] = 0;
   out_3434641628395473021[22] = 1;
   out_3434641628395473021[23] = 0;
   out_3434641628395473021[24] = 0;
   out_3434641628395473021[25] = 0;
   out_3434641628395473021[26] = 0;
   out_3434641628395473021[27] = 0;
   out_3434641628395473021[28] = 0;
   out_3434641628395473021[29] = 0;
   out_3434641628395473021[30] = 0;
   out_3434641628395473021[31] = 0;
   out_3434641628395473021[32] = 0;
   out_3434641628395473021[33] = 0;
   out_3434641628395473021[34] = 0;
   out_3434641628395473021[35] = 0;
   out_3434641628395473021[36] = 0;
   out_3434641628395473021[37] = 0;
   out_3434641628395473021[38] = 0;
   out_3434641628395473021[39] = 0;
   out_3434641628395473021[40] = 0;
   out_3434641628395473021[41] = 1;
   out_3434641628395473021[42] = 0;
   out_3434641628395473021[43] = 0;
   out_3434641628395473021[44] = 0;
   out_3434641628395473021[45] = 0;
   out_3434641628395473021[46] = 0;
   out_3434641628395473021[47] = 0;
   out_3434641628395473021[48] = 0;
   out_3434641628395473021[49] = 0;
   out_3434641628395473021[50] = 0;
   out_3434641628395473021[51] = 0;
   out_3434641628395473021[52] = 0;
   out_3434641628395473021[53] = 0;
}
void h_14(double *state, double *unused, double *out_3948341726605615235) {
   out_3948341726605615235[0] = state[6];
   out_3948341726605615235[1] = state[7];
   out_3948341726605615235[2] = state[8];
}
void H_14(double *state, double *unused, double *out_212748723581743379) {
   out_212748723581743379[0] = 0;
   out_212748723581743379[1] = 0;
   out_212748723581743379[2] = 0;
   out_212748723581743379[3] = 0;
   out_212748723581743379[4] = 0;
   out_212748723581743379[5] = 0;
   out_212748723581743379[6] = 1;
   out_212748723581743379[7] = 0;
   out_212748723581743379[8] = 0;
   out_212748723581743379[9] = 0;
   out_212748723581743379[10] = 0;
   out_212748723581743379[11] = 0;
   out_212748723581743379[12] = 0;
   out_212748723581743379[13] = 0;
   out_212748723581743379[14] = 0;
   out_212748723581743379[15] = 0;
   out_212748723581743379[16] = 0;
   out_212748723581743379[17] = 0;
   out_212748723581743379[18] = 0;
   out_212748723581743379[19] = 0;
   out_212748723581743379[20] = 0;
   out_212748723581743379[21] = 0;
   out_212748723581743379[22] = 0;
   out_212748723581743379[23] = 0;
   out_212748723581743379[24] = 0;
   out_212748723581743379[25] = 1;
   out_212748723581743379[26] = 0;
   out_212748723581743379[27] = 0;
   out_212748723581743379[28] = 0;
   out_212748723581743379[29] = 0;
   out_212748723581743379[30] = 0;
   out_212748723581743379[31] = 0;
   out_212748723581743379[32] = 0;
   out_212748723581743379[33] = 0;
   out_212748723581743379[34] = 0;
   out_212748723581743379[35] = 0;
   out_212748723581743379[36] = 0;
   out_212748723581743379[37] = 0;
   out_212748723581743379[38] = 0;
   out_212748723581743379[39] = 0;
   out_212748723581743379[40] = 0;
   out_212748723581743379[41] = 0;
   out_212748723581743379[42] = 0;
   out_212748723581743379[43] = 0;
   out_212748723581743379[44] = 1;
   out_212748723581743379[45] = 0;
   out_212748723581743379[46] = 0;
   out_212748723581743379[47] = 0;
   out_212748723581743379[48] = 0;
   out_212748723581743379[49] = 0;
   out_212748723581743379[50] = 0;
   out_212748723581743379[51] = 0;
   out_212748723581743379[52] = 0;
   out_212748723581743379[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6281803680499024336) {
  err_fun(nom_x, delta_x, out_6281803680499024336);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6034412114087537713) {
  inv_err_fun(nom_x, true_x, out_6034412114087537713);
}
void pose_H_mod_fun(double *state, double *out_901767501130278655) {
  H_mod_fun(state, out_901767501130278655);
}
void pose_f_fun(double *state, double dt, double *out_4493660188842167325) {
  f_fun(state,  dt, out_4493660188842167325);
}
void pose_F_fun(double *state, double dt, double *out_7065035879071260687) {
  F_fun(state,  dt, out_7065035879071260687);
}
void pose_h_4(double *state, double *unused, double *out_90425710996027233) {
  h_4(state, unused, out_90425710996027233);
}
void pose_H_4(double *state, double *unused, double *out_222367803063140220) {
  H_4(state, unused, out_222367803063140220);
}
void pose_h_10(double *state, double *unused, double *out_7186889941284990696) {
  h_10(state, unused, out_7186889941284990696);
}
void pose_H_10(double *state, double *unused, double *out_1895697602673263268) {
  H_10(state, unused, out_1895697602673263268);
}
void pose_h_13(double *state, double *unused, double *out_4948022174825998667) {
  h_13(state, unused, out_4948022174825998667);
}
void pose_H_13(double *state, double *unused, double *out_3434641628395473021) {
  H_13(state, unused, out_3434641628395473021);
}
void pose_h_14(double *state, double *unused, double *out_3948341726605615235) {
  h_14(state, unused, out_3948341726605615235);
}
void pose_H_14(double *state, double *unused, double *out_212748723581743379) {
  H_14(state, unused, out_212748723581743379);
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
