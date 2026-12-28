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
void err_fun(double *nom_x, double *delta_x, double *out_2906032771743880508) {
   out_2906032771743880508[0] = delta_x[0] + nom_x[0];
   out_2906032771743880508[1] = delta_x[1] + nom_x[1];
   out_2906032771743880508[2] = delta_x[2] + nom_x[2];
   out_2906032771743880508[3] = delta_x[3] + nom_x[3];
   out_2906032771743880508[4] = delta_x[4] + nom_x[4];
   out_2906032771743880508[5] = delta_x[5] + nom_x[5];
   out_2906032771743880508[6] = delta_x[6] + nom_x[6];
   out_2906032771743880508[7] = delta_x[7] + nom_x[7];
   out_2906032771743880508[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1442465243045756182) {
   out_1442465243045756182[0] = -nom_x[0] + true_x[0];
   out_1442465243045756182[1] = -nom_x[1] + true_x[1];
   out_1442465243045756182[2] = -nom_x[2] + true_x[2];
   out_1442465243045756182[3] = -nom_x[3] + true_x[3];
   out_1442465243045756182[4] = -nom_x[4] + true_x[4];
   out_1442465243045756182[5] = -nom_x[5] + true_x[5];
   out_1442465243045756182[6] = -nom_x[6] + true_x[6];
   out_1442465243045756182[7] = -nom_x[7] + true_x[7];
   out_1442465243045756182[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5470207029434387312) {
   out_5470207029434387312[0] = 1.0;
   out_5470207029434387312[1] = 0.0;
   out_5470207029434387312[2] = 0.0;
   out_5470207029434387312[3] = 0.0;
   out_5470207029434387312[4] = 0.0;
   out_5470207029434387312[5] = 0.0;
   out_5470207029434387312[6] = 0.0;
   out_5470207029434387312[7] = 0.0;
   out_5470207029434387312[8] = 0.0;
   out_5470207029434387312[9] = 0.0;
   out_5470207029434387312[10] = 1.0;
   out_5470207029434387312[11] = 0.0;
   out_5470207029434387312[12] = 0.0;
   out_5470207029434387312[13] = 0.0;
   out_5470207029434387312[14] = 0.0;
   out_5470207029434387312[15] = 0.0;
   out_5470207029434387312[16] = 0.0;
   out_5470207029434387312[17] = 0.0;
   out_5470207029434387312[18] = 0.0;
   out_5470207029434387312[19] = 0.0;
   out_5470207029434387312[20] = 1.0;
   out_5470207029434387312[21] = 0.0;
   out_5470207029434387312[22] = 0.0;
   out_5470207029434387312[23] = 0.0;
   out_5470207029434387312[24] = 0.0;
   out_5470207029434387312[25] = 0.0;
   out_5470207029434387312[26] = 0.0;
   out_5470207029434387312[27] = 0.0;
   out_5470207029434387312[28] = 0.0;
   out_5470207029434387312[29] = 0.0;
   out_5470207029434387312[30] = 1.0;
   out_5470207029434387312[31] = 0.0;
   out_5470207029434387312[32] = 0.0;
   out_5470207029434387312[33] = 0.0;
   out_5470207029434387312[34] = 0.0;
   out_5470207029434387312[35] = 0.0;
   out_5470207029434387312[36] = 0.0;
   out_5470207029434387312[37] = 0.0;
   out_5470207029434387312[38] = 0.0;
   out_5470207029434387312[39] = 0.0;
   out_5470207029434387312[40] = 1.0;
   out_5470207029434387312[41] = 0.0;
   out_5470207029434387312[42] = 0.0;
   out_5470207029434387312[43] = 0.0;
   out_5470207029434387312[44] = 0.0;
   out_5470207029434387312[45] = 0.0;
   out_5470207029434387312[46] = 0.0;
   out_5470207029434387312[47] = 0.0;
   out_5470207029434387312[48] = 0.0;
   out_5470207029434387312[49] = 0.0;
   out_5470207029434387312[50] = 1.0;
   out_5470207029434387312[51] = 0.0;
   out_5470207029434387312[52] = 0.0;
   out_5470207029434387312[53] = 0.0;
   out_5470207029434387312[54] = 0.0;
   out_5470207029434387312[55] = 0.0;
   out_5470207029434387312[56] = 0.0;
   out_5470207029434387312[57] = 0.0;
   out_5470207029434387312[58] = 0.0;
   out_5470207029434387312[59] = 0.0;
   out_5470207029434387312[60] = 1.0;
   out_5470207029434387312[61] = 0.0;
   out_5470207029434387312[62] = 0.0;
   out_5470207029434387312[63] = 0.0;
   out_5470207029434387312[64] = 0.0;
   out_5470207029434387312[65] = 0.0;
   out_5470207029434387312[66] = 0.0;
   out_5470207029434387312[67] = 0.0;
   out_5470207029434387312[68] = 0.0;
   out_5470207029434387312[69] = 0.0;
   out_5470207029434387312[70] = 1.0;
   out_5470207029434387312[71] = 0.0;
   out_5470207029434387312[72] = 0.0;
   out_5470207029434387312[73] = 0.0;
   out_5470207029434387312[74] = 0.0;
   out_5470207029434387312[75] = 0.0;
   out_5470207029434387312[76] = 0.0;
   out_5470207029434387312[77] = 0.0;
   out_5470207029434387312[78] = 0.0;
   out_5470207029434387312[79] = 0.0;
   out_5470207029434387312[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5568615598470480643) {
   out_5568615598470480643[0] = state[0];
   out_5568615598470480643[1] = state[1];
   out_5568615598470480643[2] = state[2];
   out_5568615598470480643[3] = state[3];
   out_5568615598470480643[4] = state[4];
   out_5568615598470480643[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5568615598470480643[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5568615598470480643[7] = state[7];
   out_5568615598470480643[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4806880737361349091) {
   out_4806880737361349091[0] = 1;
   out_4806880737361349091[1] = 0;
   out_4806880737361349091[2] = 0;
   out_4806880737361349091[3] = 0;
   out_4806880737361349091[4] = 0;
   out_4806880737361349091[5] = 0;
   out_4806880737361349091[6] = 0;
   out_4806880737361349091[7] = 0;
   out_4806880737361349091[8] = 0;
   out_4806880737361349091[9] = 0;
   out_4806880737361349091[10] = 1;
   out_4806880737361349091[11] = 0;
   out_4806880737361349091[12] = 0;
   out_4806880737361349091[13] = 0;
   out_4806880737361349091[14] = 0;
   out_4806880737361349091[15] = 0;
   out_4806880737361349091[16] = 0;
   out_4806880737361349091[17] = 0;
   out_4806880737361349091[18] = 0;
   out_4806880737361349091[19] = 0;
   out_4806880737361349091[20] = 1;
   out_4806880737361349091[21] = 0;
   out_4806880737361349091[22] = 0;
   out_4806880737361349091[23] = 0;
   out_4806880737361349091[24] = 0;
   out_4806880737361349091[25] = 0;
   out_4806880737361349091[26] = 0;
   out_4806880737361349091[27] = 0;
   out_4806880737361349091[28] = 0;
   out_4806880737361349091[29] = 0;
   out_4806880737361349091[30] = 1;
   out_4806880737361349091[31] = 0;
   out_4806880737361349091[32] = 0;
   out_4806880737361349091[33] = 0;
   out_4806880737361349091[34] = 0;
   out_4806880737361349091[35] = 0;
   out_4806880737361349091[36] = 0;
   out_4806880737361349091[37] = 0;
   out_4806880737361349091[38] = 0;
   out_4806880737361349091[39] = 0;
   out_4806880737361349091[40] = 1;
   out_4806880737361349091[41] = 0;
   out_4806880737361349091[42] = 0;
   out_4806880737361349091[43] = 0;
   out_4806880737361349091[44] = 0;
   out_4806880737361349091[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4806880737361349091[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4806880737361349091[47] = -dt*stiffness_front*state[0]/state[1];
   out_4806880737361349091[48] = -dt*stiffness_front*state[0]/state[1];
   out_4806880737361349091[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4806880737361349091[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4806880737361349091[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4806880737361349091[52] = dt*stiffness_front*state[0]/state[1];
   out_4806880737361349091[53] = -9.8100000000000005*dt;
   out_4806880737361349091[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4806880737361349091[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4806880737361349091[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4806880737361349091[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4806880737361349091[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4806880737361349091[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4806880737361349091[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4806880737361349091[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4806880737361349091[62] = 0;
   out_4806880737361349091[63] = 0;
   out_4806880737361349091[64] = 0;
   out_4806880737361349091[65] = 0;
   out_4806880737361349091[66] = 0;
   out_4806880737361349091[67] = 0;
   out_4806880737361349091[68] = 0;
   out_4806880737361349091[69] = 0;
   out_4806880737361349091[70] = 1;
   out_4806880737361349091[71] = 0;
   out_4806880737361349091[72] = 0;
   out_4806880737361349091[73] = 0;
   out_4806880737361349091[74] = 0;
   out_4806880737361349091[75] = 0;
   out_4806880737361349091[76] = 0;
   out_4806880737361349091[77] = 0;
   out_4806880737361349091[78] = 0;
   out_4806880737361349091[79] = 0;
   out_4806880737361349091[80] = 1;
}
void h_25(double *state, double *unused, double *out_7415324277418408034) {
   out_7415324277418408034[0] = state[6];
}
void H_25(double *state, double *unused, double *out_626701337171987304) {
   out_626701337171987304[0] = 0;
   out_626701337171987304[1] = 0;
   out_626701337171987304[2] = 0;
   out_626701337171987304[3] = 0;
   out_626701337171987304[4] = 0;
   out_626701337171987304[5] = 0;
   out_626701337171987304[6] = 1;
   out_626701337171987304[7] = 0;
   out_626701337171987304[8] = 0;
}
void h_24(double *state, double *unused, double *out_6090124549548177745) {
   out_6090124549548177745[0] = state[4];
   out_6090124549548177745[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2931224261630335832) {
   out_2931224261630335832[0] = 0;
   out_2931224261630335832[1] = 0;
   out_2931224261630335832[2] = 0;
   out_2931224261630335832[3] = 0;
   out_2931224261630335832[4] = 1;
   out_2931224261630335832[5] = 0;
   out_2931224261630335832[6] = 0;
   out_2931224261630335832[7] = 0;
   out_2931224261630335832[8] = 0;
   out_2931224261630335832[9] = 0;
   out_2931224261630335832[10] = 0;
   out_2931224261630335832[11] = 0;
   out_2931224261630335832[12] = 0;
   out_2931224261630335832[13] = 0;
   out_2931224261630335832[14] = 1;
   out_2931224261630335832[15] = 0;
   out_2931224261630335832[16] = 0;
   out_2931224261630335832[17] = 0;
}
void h_30(double *state, double *unused, double *out_465948373335641151) {
   out_465948373335641151[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1891631621335261323) {
   out_1891631621335261323[0] = 0;
   out_1891631621335261323[1] = 0;
   out_1891631621335261323[2] = 0;
   out_1891631621335261323[3] = 0;
   out_1891631621335261323[4] = 1;
   out_1891631621335261323[5] = 0;
   out_1891631621335261323[6] = 0;
   out_1891631621335261323[7] = 0;
   out_1891631621335261323[8] = 0;
}
void h_26(double *state, double *unused, double *out_4930488563051625085) {
   out_4930488563051625085[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4368204656046043528) {
   out_4368204656046043528[0] = 0;
   out_4368204656046043528[1] = 0;
   out_4368204656046043528[2] = 0;
   out_4368204656046043528[3] = 0;
   out_4368204656046043528[4] = 0;
   out_4368204656046043528[5] = 0;
   out_4368204656046043528[6] = 0;
   out_4368204656046043528[7] = 1;
   out_4368204656046043528[8] = 0;
}
void h_27(double *state, double *unused, double *out_8999890733740181659) {
   out_8999890733740181659[0] = state[3];
}
void H_27(double *state, double *unused, double *out_283131690465163588) {
   out_283131690465163588[0] = 0;
   out_283131690465163588[1] = 0;
   out_283131690465163588[2] = 0;
   out_283131690465163588[3] = 1;
   out_283131690465163588[4] = 0;
   out_283131690465163588[5] = 0;
   out_283131690465163588[6] = 0;
   out_283131690465163588[7] = 0;
   out_283131690465163588[8] = 0;
}
void h_29(double *state, double *unused, double *out_950192658705629965) {
   out_950192658705629965[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2401862965649653507) {
   out_2401862965649653507[0] = 0;
   out_2401862965649653507[1] = 1;
   out_2401862965649653507[2] = 0;
   out_2401862965649653507[3] = 0;
   out_2401862965649653507[4] = 0;
   out_2401862965649653507[5] = 0;
   out_2401862965649653507[6] = 0;
   out_2401862965649653507[7] = 0;
   out_2401862965649653507[8] = 0;
}
void h_28(double *state, double *unused, double *out_3357160862659224824) {
   out_3357160862659224824[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2680536051419877067) {
   out_2680536051419877067[0] = 1;
   out_2680536051419877067[1] = 0;
   out_2680536051419877067[2] = 0;
   out_2680536051419877067[3] = 0;
   out_2680536051419877067[4] = 0;
   out_2680536051419877067[5] = 0;
   out_2680536051419877067[6] = 0;
   out_2680536051419877067[7] = 0;
   out_2680536051419877067[8] = 0;
}
void h_31(double *state, double *unused, double *out_583496595880022660) {
   out_583496595880022660[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4994412758279395004) {
   out_4994412758279395004[0] = 0;
   out_4994412758279395004[1] = 0;
   out_4994412758279395004[2] = 0;
   out_4994412758279395004[3] = 0;
   out_4994412758279395004[4] = 0;
   out_4994412758279395004[5] = 0;
   out_4994412758279395004[6] = 0;
   out_4994412758279395004[7] = 0;
   out_4994412758279395004[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2906032771743880508) {
  err_fun(nom_x, delta_x, out_2906032771743880508);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1442465243045756182) {
  inv_err_fun(nom_x, true_x, out_1442465243045756182);
}
void car_H_mod_fun(double *state, double *out_5470207029434387312) {
  H_mod_fun(state, out_5470207029434387312);
}
void car_f_fun(double *state, double dt, double *out_5568615598470480643) {
  f_fun(state,  dt, out_5568615598470480643);
}
void car_F_fun(double *state, double dt, double *out_4806880737361349091) {
  F_fun(state,  dt, out_4806880737361349091);
}
void car_h_25(double *state, double *unused, double *out_7415324277418408034) {
  h_25(state, unused, out_7415324277418408034);
}
void car_H_25(double *state, double *unused, double *out_626701337171987304) {
  H_25(state, unused, out_626701337171987304);
}
void car_h_24(double *state, double *unused, double *out_6090124549548177745) {
  h_24(state, unused, out_6090124549548177745);
}
void car_H_24(double *state, double *unused, double *out_2931224261630335832) {
  H_24(state, unused, out_2931224261630335832);
}
void car_h_30(double *state, double *unused, double *out_465948373335641151) {
  h_30(state, unused, out_465948373335641151);
}
void car_H_30(double *state, double *unused, double *out_1891631621335261323) {
  H_30(state, unused, out_1891631621335261323);
}
void car_h_26(double *state, double *unused, double *out_4930488563051625085) {
  h_26(state, unused, out_4930488563051625085);
}
void car_H_26(double *state, double *unused, double *out_4368204656046043528) {
  H_26(state, unused, out_4368204656046043528);
}
void car_h_27(double *state, double *unused, double *out_8999890733740181659) {
  h_27(state, unused, out_8999890733740181659);
}
void car_H_27(double *state, double *unused, double *out_283131690465163588) {
  H_27(state, unused, out_283131690465163588);
}
void car_h_29(double *state, double *unused, double *out_950192658705629965) {
  h_29(state, unused, out_950192658705629965);
}
void car_H_29(double *state, double *unused, double *out_2401862965649653507) {
  H_29(state, unused, out_2401862965649653507);
}
void car_h_28(double *state, double *unused, double *out_3357160862659224824) {
  h_28(state, unused, out_3357160862659224824);
}
void car_H_28(double *state, double *unused, double *out_2680536051419877067) {
  H_28(state, unused, out_2680536051419877067);
}
void car_h_31(double *state, double *unused, double *out_583496595880022660) {
  h_31(state, unused, out_583496595880022660);
}
void car_H_31(double *state, double *unused, double *out_4994412758279395004) {
  H_31(state, unused, out_4994412758279395004);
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
