#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1059257302644249402) {
   out_1059257302644249402[0] = delta_x[0] + nom_x[0];
   out_1059257302644249402[1] = delta_x[1] + nom_x[1];
   out_1059257302644249402[2] = delta_x[2] + nom_x[2];
   out_1059257302644249402[3] = delta_x[3] + nom_x[3];
   out_1059257302644249402[4] = delta_x[4] + nom_x[4];
   out_1059257302644249402[5] = delta_x[5] + nom_x[5];
   out_1059257302644249402[6] = delta_x[6] + nom_x[6];
   out_1059257302644249402[7] = delta_x[7] + nom_x[7];
   out_1059257302644249402[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1155376963780334875) {
   out_1155376963780334875[0] = -nom_x[0] + true_x[0];
   out_1155376963780334875[1] = -nom_x[1] + true_x[1];
   out_1155376963780334875[2] = -nom_x[2] + true_x[2];
   out_1155376963780334875[3] = -nom_x[3] + true_x[3];
   out_1155376963780334875[4] = -nom_x[4] + true_x[4];
   out_1155376963780334875[5] = -nom_x[5] + true_x[5];
   out_1155376963780334875[6] = -nom_x[6] + true_x[6];
   out_1155376963780334875[7] = -nom_x[7] + true_x[7];
   out_1155376963780334875[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4381874176711223114) {
   out_4381874176711223114[0] = 1.0;
   out_4381874176711223114[1] = 0.0;
   out_4381874176711223114[2] = 0.0;
   out_4381874176711223114[3] = 0.0;
   out_4381874176711223114[4] = 0.0;
   out_4381874176711223114[5] = 0.0;
   out_4381874176711223114[6] = 0.0;
   out_4381874176711223114[7] = 0.0;
   out_4381874176711223114[8] = 0.0;
   out_4381874176711223114[9] = 0.0;
   out_4381874176711223114[10] = 1.0;
   out_4381874176711223114[11] = 0.0;
   out_4381874176711223114[12] = 0.0;
   out_4381874176711223114[13] = 0.0;
   out_4381874176711223114[14] = 0.0;
   out_4381874176711223114[15] = 0.0;
   out_4381874176711223114[16] = 0.0;
   out_4381874176711223114[17] = 0.0;
   out_4381874176711223114[18] = 0.0;
   out_4381874176711223114[19] = 0.0;
   out_4381874176711223114[20] = 1.0;
   out_4381874176711223114[21] = 0.0;
   out_4381874176711223114[22] = 0.0;
   out_4381874176711223114[23] = 0.0;
   out_4381874176711223114[24] = 0.0;
   out_4381874176711223114[25] = 0.0;
   out_4381874176711223114[26] = 0.0;
   out_4381874176711223114[27] = 0.0;
   out_4381874176711223114[28] = 0.0;
   out_4381874176711223114[29] = 0.0;
   out_4381874176711223114[30] = 1.0;
   out_4381874176711223114[31] = 0.0;
   out_4381874176711223114[32] = 0.0;
   out_4381874176711223114[33] = 0.0;
   out_4381874176711223114[34] = 0.0;
   out_4381874176711223114[35] = 0.0;
   out_4381874176711223114[36] = 0.0;
   out_4381874176711223114[37] = 0.0;
   out_4381874176711223114[38] = 0.0;
   out_4381874176711223114[39] = 0.0;
   out_4381874176711223114[40] = 1.0;
   out_4381874176711223114[41] = 0.0;
   out_4381874176711223114[42] = 0.0;
   out_4381874176711223114[43] = 0.0;
   out_4381874176711223114[44] = 0.0;
   out_4381874176711223114[45] = 0.0;
   out_4381874176711223114[46] = 0.0;
   out_4381874176711223114[47] = 0.0;
   out_4381874176711223114[48] = 0.0;
   out_4381874176711223114[49] = 0.0;
   out_4381874176711223114[50] = 1.0;
   out_4381874176711223114[51] = 0.0;
   out_4381874176711223114[52] = 0.0;
   out_4381874176711223114[53] = 0.0;
   out_4381874176711223114[54] = 0.0;
   out_4381874176711223114[55] = 0.0;
   out_4381874176711223114[56] = 0.0;
   out_4381874176711223114[57] = 0.0;
   out_4381874176711223114[58] = 0.0;
   out_4381874176711223114[59] = 0.0;
   out_4381874176711223114[60] = 1.0;
   out_4381874176711223114[61] = 0.0;
   out_4381874176711223114[62] = 0.0;
   out_4381874176711223114[63] = 0.0;
   out_4381874176711223114[64] = 0.0;
   out_4381874176711223114[65] = 0.0;
   out_4381874176711223114[66] = 0.0;
   out_4381874176711223114[67] = 0.0;
   out_4381874176711223114[68] = 0.0;
   out_4381874176711223114[69] = 0.0;
   out_4381874176711223114[70] = 1.0;
   out_4381874176711223114[71] = 0.0;
   out_4381874176711223114[72] = 0.0;
   out_4381874176711223114[73] = 0.0;
   out_4381874176711223114[74] = 0.0;
   out_4381874176711223114[75] = 0.0;
   out_4381874176711223114[76] = 0.0;
   out_4381874176711223114[77] = 0.0;
   out_4381874176711223114[78] = 0.0;
   out_4381874176711223114[79] = 0.0;
   out_4381874176711223114[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2548029592924366710) {
   out_2548029592924366710[0] = state[0];
   out_2548029592924366710[1] = state[1];
   out_2548029592924366710[2] = state[2];
   out_2548029592924366710[3] = state[3];
   out_2548029592924366710[4] = state[4];
   out_2548029592924366710[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2548029592924366710[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2548029592924366710[7] = state[7];
   out_2548029592924366710[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7362944887174718020) {
   out_7362944887174718020[0] = 1;
   out_7362944887174718020[1] = 0;
   out_7362944887174718020[2] = 0;
   out_7362944887174718020[3] = 0;
   out_7362944887174718020[4] = 0;
   out_7362944887174718020[5] = 0;
   out_7362944887174718020[6] = 0;
   out_7362944887174718020[7] = 0;
   out_7362944887174718020[8] = 0;
   out_7362944887174718020[9] = 0;
   out_7362944887174718020[10] = 1;
   out_7362944887174718020[11] = 0;
   out_7362944887174718020[12] = 0;
   out_7362944887174718020[13] = 0;
   out_7362944887174718020[14] = 0;
   out_7362944887174718020[15] = 0;
   out_7362944887174718020[16] = 0;
   out_7362944887174718020[17] = 0;
   out_7362944887174718020[18] = 0;
   out_7362944887174718020[19] = 0;
   out_7362944887174718020[20] = 1;
   out_7362944887174718020[21] = 0;
   out_7362944887174718020[22] = 0;
   out_7362944887174718020[23] = 0;
   out_7362944887174718020[24] = 0;
   out_7362944887174718020[25] = 0;
   out_7362944887174718020[26] = 0;
   out_7362944887174718020[27] = 0;
   out_7362944887174718020[28] = 0;
   out_7362944887174718020[29] = 0;
   out_7362944887174718020[30] = 1;
   out_7362944887174718020[31] = 0;
   out_7362944887174718020[32] = 0;
   out_7362944887174718020[33] = 0;
   out_7362944887174718020[34] = 0;
   out_7362944887174718020[35] = 0;
   out_7362944887174718020[36] = 0;
   out_7362944887174718020[37] = 0;
   out_7362944887174718020[38] = 0;
   out_7362944887174718020[39] = 0;
   out_7362944887174718020[40] = 1;
   out_7362944887174718020[41] = 0;
   out_7362944887174718020[42] = 0;
   out_7362944887174718020[43] = 0;
   out_7362944887174718020[44] = 0;
   out_7362944887174718020[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7362944887174718020[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7362944887174718020[47] = -dt*stiffness_front*state[0]/state[1];
   out_7362944887174718020[48] = -dt*stiffness_front*state[0]/state[1];
   out_7362944887174718020[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7362944887174718020[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7362944887174718020[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7362944887174718020[52] = dt*stiffness_front*state[0]/state[1];
   out_7362944887174718020[53] = -9.8100000000000005*dt;
   out_7362944887174718020[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7362944887174718020[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7362944887174718020[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7362944887174718020[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7362944887174718020[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7362944887174718020[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7362944887174718020[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7362944887174718020[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7362944887174718020[62] = 0;
   out_7362944887174718020[63] = 0;
   out_7362944887174718020[64] = 0;
   out_7362944887174718020[65] = 0;
   out_7362944887174718020[66] = 0;
   out_7362944887174718020[67] = 0;
   out_7362944887174718020[68] = 0;
   out_7362944887174718020[69] = 0;
   out_7362944887174718020[70] = 1;
   out_7362944887174718020[71] = 0;
   out_7362944887174718020[72] = 0;
   out_7362944887174718020[73] = 0;
   out_7362944887174718020[74] = 0;
   out_7362944887174718020[75] = 0;
   out_7362944887174718020[76] = 0;
   out_7362944887174718020[77] = 0;
   out_7362944887174718020[78] = 0;
   out_7362944887174718020[79] = 0;
   out_7362944887174718020[80] = 1;
}
void h_25(double *state, double *unused, double *out_5667061431869774320) {
   out_5667061431869774320[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3506565432372220134) {
   out_3506565432372220134[0] = 0;
   out_3506565432372220134[1] = 0;
   out_3506565432372220134[2] = 0;
   out_3506565432372220134[3] = 0;
   out_3506565432372220134[4] = 0;
   out_3506565432372220134[5] = 0;
   out_3506565432372220134[6] = 1;
   out_3506565432372220134[7] = 0;
   out_3506565432372220134[8] = 0;
}
void h_24(double *state, double *unused, double *out_8895907356206068134) {
   out_8895907356206068134[0] = state[4];
   out_8895907356206068134[1] = state[5];
}
void H_24(double *state, double *unused, double *out_51360166430103002) {
   out_51360166430103002[0] = 0;
   out_51360166430103002[1] = 0;
   out_51360166430103002[2] = 0;
   out_51360166430103002[3] = 0;
   out_51360166430103002[4] = 1;
   out_51360166430103002[5] = 0;
   out_51360166430103002[6] = 0;
   out_51360166430103002[7] = 0;
   out_51360166430103002[8] = 0;
   out_51360166430103002[9] = 0;
   out_51360166430103002[10] = 0;
   out_51360166430103002[11] = 0;
   out_51360166430103002[12] = 0;
   out_51360166430103002[13] = 0;
   out_51360166430103002[14] = 1;
   out_51360166430103002[15] = 0;
   out_51360166430103002[16] = 0;
   out_51360166430103002[17] = 0;
}
void h_30(double *state, double *unused, double *out_1793497332379114005) {
   out_1793497332379114005[0] = state[4];
}
void H_30(double *state, double *unused, double *out_988232473864971507) {
   out_988232473864971507[0] = 0;
   out_988232473864971507[1] = 0;
   out_988232473864971507[2] = 0;
   out_988232473864971507[3] = 0;
   out_988232473864971507[4] = 1;
   out_988232473864971507[5] = 0;
   out_988232473864971507[6] = 0;
   out_988232473864971507[7] = 0;
   out_988232473864971507[8] = 0;
}
void h_26(double *state, double *unused, double *out_7019404548214438952) {
   out_7019404548214438952[0] = state[7];
}
void H_26(double *state, double *unused, double *out_202039462611419533) {
   out_202039462611419533[0] = 0;
   out_202039462611419533[1] = 0;
   out_202039462611419533[2] = 0;
   out_202039462611419533[3] = 0;
   out_202039462611419533[4] = 0;
   out_202039462611419533[5] = 0;
   out_202039462611419533[6] = 0;
   out_202039462611419533[7] = 1;
   out_202039462611419533[8] = 0;
}
void h_27(double *state, double *unused, double *out_588763290089272934) {
   out_588763290089272934[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3162995785665396418) {
   out_3162995785665396418[0] = 0;
   out_3162995785665396418[1] = 0;
   out_3162995785665396418[2] = 0;
   out_3162995785665396418[3] = 1;
   out_3162995785665396418[4] = 0;
   out_3162995785665396418[5] = 0;
   out_3162995785665396418[6] = 0;
   out_3162995785665396418[7] = 0;
   out_3162995785665396418[8] = 0;
}
void h_29(double *state, double *unused, double *out_3048686238164749416) {
   out_3048686238164749416[0] = state[1];
}
void H_29(double *state, double *unused, double *out_478001129550579323) {
   out_478001129550579323[0] = 0;
   out_478001129550579323[1] = 1;
   out_478001129550579323[2] = 0;
   out_478001129550579323[3] = 0;
   out_478001129550579323[4] = 0;
   out_478001129550579323[5] = 0;
   out_478001129550579323[6] = 0;
   out_478001129550579323[7] = 0;
   out_478001129550579323[8] = 0;
}
void h_28(double *state, double *unused, double *out_2119146258159414234) {
   out_2119146258159414234[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5560400146620109897) {
   out_5560400146620109897[0] = 1;
   out_5560400146620109897[1] = 0;
   out_5560400146620109897[2] = 0;
   out_5560400146620109897[3] = 0;
   out_5560400146620109897[4] = 0;
   out_5560400146620109897[5] = 0;
   out_5560400146620109897[6] = 0;
   out_5560400146620109897[7] = 0;
   out_5560400146620109897[8] = 0;
}
void h_31(double *state, double *unused, double *out_4139805165121235412) {
   out_4139805165121235412[0] = state[8];
}
void H_31(double *state, double *unused, double *out_828247564844771009) {
   out_828247564844771009[0] = 0;
   out_828247564844771009[1] = 0;
   out_828247564844771009[2] = 0;
   out_828247564844771009[3] = 0;
   out_828247564844771009[4] = 0;
   out_828247564844771009[5] = 0;
   out_828247564844771009[6] = 0;
   out_828247564844771009[7] = 0;
   out_828247564844771009[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_1059257302644249402) {
  err_fun(nom_x, delta_x, out_1059257302644249402);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1155376963780334875) {
  inv_err_fun(nom_x, true_x, out_1155376963780334875);
}
void car_H_mod_fun(double *state, double *out_4381874176711223114) {
  H_mod_fun(state, out_4381874176711223114);
}
void car_f_fun(double *state, double dt, double *out_2548029592924366710) {
  f_fun(state,  dt, out_2548029592924366710);
}
void car_F_fun(double *state, double dt, double *out_7362944887174718020) {
  F_fun(state,  dt, out_7362944887174718020);
}
void car_h_25(double *state, double *unused, double *out_5667061431869774320) {
  h_25(state, unused, out_5667061431869774320);
}
void car_H_25(double *state, double *unused, double *out_3506565432372220134) {
  H_25(state, unused, out_3506565432372220134);
}
void car_h_24(double *state, double *unused, double *out_8895907356206068134) {
  h_24(state, unused, out_8895907356206068134);
}
void car_H_24(double *state, double *unused, double *out_51360166430103002) {
  H_24(state, unused, out_51360166430103002);
}
void car_h_30(double *state, double *unused, double *out_1793497332379114005) {
  h_30(state, unused, out_1793497332379114005);
}
void car_H_30(double *state, double *unused, double *out_988232473864971507) {
  H_30(state, unused, out_988232473864971507);
}
void car_h_26(double *state, double *unused, double *out_7019404548214438952) {
  h_26(state, unused, out_7019404548214438952);
}
void car_H_26(double *state, double *unused, double *out_202039462611419533) {
  H_26(state, unused, out_202039462611419533);
}
void car_h_27(double *state, double *unused, double *out_588763290089272934) {
  h_27(state, unused, out_588763290089272934);
}
void car_H_27(double *state, double *unused, double *out_3162995785665396418) {
  H_27(state, unused, out_3162995785665396418);
}
void car_h_29(double *state, double *unused, double *out_3048686238164749416) {
  h_29(state, unused, out_3048686238164749416);
}
void car_H_29(double *state, double *unused, double *out_478001129550579323) {
  H_29(state, unused, out_478001129550579323);
}
void car_h_28(double *state, double *unused, double *out_2119146258159414234) {
  h_28(state, unused, out_2119146258159414234);
}
void car_H_28(double *state, double *unused, double *out_5560400146620109897) {
  H_28(state, unused, out_5560400146620109897);
}
void car_h_31(double *state, double *unused, double *out_4139805165121235412) {
  h_31(state, unused, out_4139805165121235412);
}
void car_H_31(double *state, double *unused, double *out_828247564844771009) {
  H_31(state, unused, out_828247564844771009);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
