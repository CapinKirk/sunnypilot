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
void err_fun(double *nom_x, double *delta_x, double *out_1911574708693994093) {
   out_1911574708693994093[0] = delta_x[0] + nom_x[0];
   out_1911574708693994093[1] = delta_x[1] + nom_x[1];
   out_1911574708693994093[2] = delta_x[2] + nom_x[2];
   out_1911574708693994093[3] = delta_x[3] + nom_x[3];
   out_1911574708693994093[4] = delta_x[4] + nom_x[4];
   out_1911574708693994093[5] = delta_x[5] + nom_x[5];
   out_1911574708693994093[6] = delta_x[6] + nom_x[6];
   out_1911574708693994093[7] = delta_x[7] + nom_x[7];
   out_1911574708693994093[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5692637457714093050) {
   out_5692637457714093050[0] = -nom_x[0] + true_x[0];
   out_5692637457714093050[1] = -nom_x[1] + true_x[1];
   out_5692637457714093050[2] = -nom_x[2] + true_x[2];
   out_5692637457714093050[3] = -nom_x[3] + true_x[3];
   out_5692637457714093050[4] = -nom_x[4] + true_x[4];
   out_5692637457714093050[5] = -nom_x[5] + true_x[5];
   out_5692637457714093050[6] = -nom_x[6] + true_x[6];
   out_5692637457714093050[7] = -nom_x[7] + true_x[7];
   out_5692637457714093050[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8970178949354078484) {
   out_8970178949354078484[0] = 1.0;
   out_8970178949354078484[1] = 0.0;
   out_8970178949354078484[2] = 0.0;
   out_8970178949354078484[3] = 0.0;
   out_8970178949354078484[4] = 0.0;
   out_8970178949354078484[5] = 0.0;
   out_8970178949354078484[6] = 0.0;
   out_8970178949354078484[7] = 0.0;
   out_8970178949354078484[8] = 0.0;
   out_8970178949354078484[9] = 0.0;
   out_8970178949354078484[10] = 1.0;
   out_8970178949354078484[11] = 0.0;
   out_8970178949354078484[12] = 0.0;
   out_8970178949354078484[13] = 0.0;
   out_8970178949354078484[14] = 0.0;
   out_8970178949354078484[15] = 0.0;
   out_8970178949354078484[16] = 0.0;
   out_8970178949354078484[17] = 0.0;
   out_8970178949354078484[18] = 0.0;
   out_8970178949354078484[19] = 0.0;
   out_8970178949354078484[20] = 1.0;
   out_8970178949354078484[21] = 0.0;
   out_8970178949354078484[22] = 0.0;
   out_8970178949354078484[23] = 0.0;
   out_8970178949354078484[24] = 0.0;
   out_8970178949354078484[25] = 0.0;
   out_8970178949354078484[26] = 0.0;
   out_8970178949354078484[27] = 0.0;
   out_8970178949354078484[28] = 0.0;
   out_8970178949354078484[29] = 0.0;
   out_8970178949354078484[30] = 1.0;
   out_8970178949354078484[31] = 0.0;
   out_8970178949354078484[32] = 0.0;
   out_8970178949354078484[33] = 0.0;
   out_8970178949354078484[34] = 0.0;
   out_8970178949354078484[35] = 0.0;
   out_8970178949354078484[36] = 0.0;
   out_8970178949354078484[37] = 0.0;
   out_8970178949354078484[38] = 0.0;
   out_8970178949354078484[39] = 0.0;
   out_8970178949354078484[40] = 1.0;
   out_8970178949354078484[41] = 0.0;
   out_8970178949354078484[42] = 0.0;
   out_8970178949354078484[43] = 0.0;
   out_8970178949354078484[44] = 0.0;
   out_8970178949354078484[45] = 0.0;
   out_8970178949354078484[46] = 0.0;
   out_8970178949354078484[47] = 0.0;
   out_8970178949354078484[48] = 0.0;
   out_8970178949354078484[49] = 0.0;
   out_8970178949354078484[50] = 1.0;
   out_8970178949354078484[51] = 0.0;
   out_8970178949354078484[52] = 0.0;
   out_8970178949354078484[53] = 0.0;
   out_8970178949354078484[54] = 0.0;
   out_8970178949354078484[55] = 0.0;
   out_8970178949354078484[56] = 0.0;
   out_8970178949354078484[57] = 0.0;
   out_8970178949354078484[58] = 0.0;
   out_8970178949354078484[59] = 0.0;
   out_8970178949354078484[60] = 1.0;
   out_8970178949354078484[61] = 0.0;
   out_8970178949354078484[62] = 0.0;
   out_8970178949354078484[63] = 0.0;
   out_8970178949354078484[64] = 0.0;
   out_8970178949354078484[65] = 0.0;
   out_8970178949354078484[66] = 0.0;
   out_8970178949354078484[67] = 0.0;
   out_8970178949354078484[68] = 0.0;
   out_8970178949354078484[69] = 0.0;
   out_8970178949354078484[70] = 1.0;
   out_8970178949354078484[71] = 0.0;
   out_8970178949354078484[72] = 0.0;
   out_8970178949354078484[73] = 0.0;
   out_8970178949354078484[74] = 0.0;
   out_8970178949354078484[75] = 0.0;
   out_8970178949354078484[76] = 0.0;
   out_8970178949354078484[77] = 0.0;
   out_8970178949354078484[78] = 0.0;
   out_8970178949354078484[79] = 0.0;
   out_8970178949354078484[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8864488101438252309) {
   out_8864488101438252309[0] = state[0];
   out_8864488101438252309[1] = state[1];
   out_8864488101438252309[2] = state[2];
   out_8864488101438252309[3] = state[3];
   out_8864488101438252309[4] = state[4];
   out_8864488101438252309[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8864488101438252309[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8864488101438252309[7] = state[7];
   out_8864488101438252309[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4335778383470612079) {
   out_4335778383470612079[0] = 1;
   out_4335778383470612079[1] = 0;
   out_4335778383470612079[2] = 0;
   out_4335778383470612079[3] = 0;
   out_4335778383470612079[4] = 0;
   out_4335778383470612079[5] = 0;
   out_4335778383470612079[6] = 0;
   out_4335778383470612079[7] = 0;
   out_4335778383470612079[8] = 0;
   out_4335778383470612079[9] = 0;
   out_4335778383470612079[10] = 1;
   out_4335778383470612079[11] = 0;
   out_4335778383470612079[12] = 0;
   out_4335778383470612079[13] = 0;
   out_4335778383470612079[14] = 0;
   out_4335778383470612079[15] = 0;
   out_4335778383470612079[16] = 0;
   out_4335778383470612079[17] = 0;
   out_4335778383470612079[18] = 0;
   out_4335778383470612079[19] = 0;
   out_4335778383470612079[20] = 1;
   out_4335778383470612079[21] = 0;
   out_4335778383470612079[22] = 0;
   out_4335778383470612079[23] = 0;
   out_4335778383470612079[24] = 0;
   out_4335778383470612079[25] = 0;
   out_4335778383470612079[26] = 0;
   out_4335778383470612079[27] = 0;
   out_4335778383470612079[28] = 0;
   out_4335778383470612079[29] = 0;
   out_4335778383470612079[30] = 1;
   out_4335778383470612079[31] = 0;
   out_4335778383470612079[32] = 0;
   out_4335778383470612079[33] = 0;
   out_4335778383470612079[34] = 0;
   out_4335778383470612079[35] = 0;
   out_4335778383470612079[36] = 0;
   out_4335778383470612079[37] = 0;
   out_4335778383470612079[38] = 0;
   out_4335778383470612079[39] = 0;
   out_4335778383470612079[40] = 1;
   out_4335778383470612079[41] = 0;
   out_4335778383470612079[42] = 0;
   out_4335778383470612079[43] = 0;
   out_4335778383470612079[44] = 0;
   out_4335778383470612079[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4335778383470612079[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4335778383470612079[47] = -dt*stiffness_front*state[0]/state[1];
   out_4335778383470612079[48] = -dt*stiffness_front*state[0]/state[1];
   out_4335778383470612079[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4335778383470612079[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4335778383470612079[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4335778383470612079[52] = dt*stiffness_front*state[0]/state[1];
   out_4335778383470612079[53] = -9.8100000000000005*dt;
   out_4335778383470612079[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4335778383470612079[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4335778383470612079[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4335778383470612079[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4335778383470612079[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4335778383470612079[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4335778383470612079[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4335778383470612079[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4335778383470612079[62] = 0;
   out_4335778383470612079[63] = 0;
   out_4335778383470612079[64] = 0;
   out_4335778383470612079[65] = 0;
   out_4335778383470612079[66] = 0;
   out_4335778383470612079[67] = 0;
   out_4335778383470612079[68] = 0;
   out_4335778383470612079[69] = 0;
   out_4335778383470612079[70] = 1;
   out_4335778383470612079[71] = 0;
   out_4335778383470612079[72] = 0;
   out_4335778383470612079[73] = 0;
   out_4335778383470612079[74] = 0;
   out_4335778383470612079[75] = 0;
   out_4335778383470612079[76] = 0;
   out_4335778383470612079[77] = 0;
   out_4335778383470612079[78] = 0;
   out_4335778383470612079[79] = 0;
   out_4335778383470612079[80] = 1;
}
void h_25(double *state, double *unused, double *out_6285727429793600952) {
   out_6285727429793600952[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5953516485710107984) {
   out_5953516485710107984[0] = 0;
   out_5953516485710107984[1] = 0;
   out_5953516485710107984[2] = 0;
   out_5953516485710107984[3] = 0;
   out_5953516485710107984[4] = 0;
   out_5953516485710107984[5] = 0;
   out_5953516485710107984[6] = 1;
   out_5953516485710107984[7] = 0;
   out_5953516485710107984[8] = 0;
}
void h_24(double *state, double *unused, double *out_2751230080221533844) {
   out_2751230080221533844[0] = state[4];
   out_2751230080221533844[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3780866886704608418) {
   out_3780866886704608418[0] = 0;
   out_3780866886704608418[1] = 0;
   out_3780866886704608418[2] = 0;
   out_3780866886704608418[3] = 0;
   out_3780866886704608418[4] = 1;
   out_3780866886704608418[5] = 0;
   out_3780866886704608418[6] = 0;
   out_3780866886704608418[7] = 0;
   out_3780866886704608418[8] = 0;
   out_3780866886704608418[9] = 0;
   out_3780866886704608418[10] = 0;
   out_3780866886704608418[11] = 0;
   out_3780866886704608418[12] = 0;
   out_3780866886704608418[13] = 0;
   out_3780866886704608418[14] = 1;
   out_3780866886704608418[15] = 0;
   out_3780866886704608418[16] = 0;
   out_3780866886704608418[17] = 0;
}
void h_30(double *state, double *unused, double *out_6010533367509095063) {
   out_6010533367509095063[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8471849444217356611) {
   out_8471849444217356611[0] = 0;
   out_8471849444217356611[1] = 0;
   out_8471849444217356611[2] = 0;
   out_8471849444217356611[3] = 0;
   out_8471849444217356611[4] = 1;
   out_8471849444217356611[5] = 0;
   out_8471849444217356611[6] = 0;
   out_8471849444217356611[7] = 0;
   out_8471849444217356611[8] = 0;
}
void h_26(double *state, double *unused, double *out_992229336283970716) {
   out_992229336283970716[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2212013166836051760) {
   out_2212013166836051760[0] = 0;
   out_2212013166836051760[1] = 0;
   out_2212013166836051760[2] = 0;
   out_2212013166836051760[3] = 0;
   out_2212013166836051760[4] = 0;
   out_2212013166836051760[5] = 0;
   out_2212013166836051760[6] = 0;
   out_2212013166836051760[7] = 1;
   out_2212013166836051760[8] = 0;
}
void h_27(double *state, double *unused, double *out_4904872926822498955) {
   out_4904872926822498955[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7751300558308251788) {
   out_7751300558308251788[0] = 0;
   out_7751300558308251788[1] = 0;
   out_7751300558308251788[2] = 0;
   out_7751300558308251788[3] = 1;
   out_7751300558308251788[4] = 0;
   out_7751300558308251788[5] = 0;
   out_7751300558308251788[6] = 0;
   out_7751300558308251788[7] = 0;
   out_7751300558308251788[8] = 0;
}
void h_29(double *state, double *unused, double *out_7473830708519163321) {
   out_7473830708519163321[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8982080788531748795) {
   out_8982080788531748795[0] = 0;
   out_8982080788531748795[1] = 1;
   out_8982080788531748795[2] = 0;
   out_8982080788531748795[3] = 0;
   out_8982080788531748795[4] = 0;
   out_8982080788531748795[5] = 0;
   out_8982080788531748795[6] = 0;
   out_8982080788531748795[7] = 0;
   out_8982080788531748795[8] = 0;
}
void h_28(double *state, double *unused, double *out_5508188811498976472) {
   out_5508188811498976472[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3899681771462218221) {
   out_3899681771462218221[0] = 1;
   out_3899681771462218221[1] = 0;
   out_3899681771462218221[2] = 0;
   out_3899681771462218221[3] = 0;
   out_3899681771462218221[4] = 0;
   out_3899681771462218221[5] = 0;
   out_3899681771462218221[6] = 0;
   out_3899681771462218221[7] = 0;
   out_3899681771462218221[8] = 0;
}
void h_31(double *state, double *unused, double *out_2354150046924940932) {
   out_2354150046924940932[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5984162447587068412) {
   out_5984162447587068412[0] = 0;
   out_5984162447587068412[1] = 0;
   out_5984162447587068412[2] = 0;
   out_5984162447587068412[3] = 0;
   out_5984162447587068412[4] = 0;
   out_5984162447587068412[5] = 0;
   out_5984162447587068412[6] = 0;
   out_5984162447587068412[7] = 0;
   out_5984162447587068412[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1911574708693994093) {
  err_fun(nom_x, delta_x, out_1911574708693994093);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5692637457714093050) {
  inv_err_fun(nom_x, true_x, out_5692637457714093050);
}
void car_H_mod_fun(double *state, double *out_8970178949354078484) {
  H_mod_fun(state, out_8970178949354078484);
}
void car_f_fun(double *state, double dt, double *out_8864488101438252309) {
  f_fun(state,  dt, out_8864488101438252309);
}
void car_F_fun(double *state, double dt, double *out_4335778383470612079) {
  F_fun(state,  dt, out_4335778383470612079);
}
void car_h_25(double *state, double *unused, double *out_6285727429793600952) {
  h_25(state, unused, out_6285727429793600952);
}
void car_H_25(double *state, double *unused, double *out_5953516485710107984) {
  H_25(state, unused, out_5953516485710107984);
}
void car_h_24(double *state, double *unused, double *out_2751230080221533844) {
  h_24(state, unused, out_2751230080221533844);
}
void car_H_24(double *state, double *unused, double *out_3780866886704608418) {
  H_24(state, unused, out_3780866886704608418);
}
void car_h_30(double *state, double *unused, double *out_6010533367509095063) {
  h_30(state, unused, out_6010533367509095063);
}
void car_H_30(double *state, double *unused, double *out_8471849444217356611) {
  H_30(state, unused, out_8471849444217356611);
}
void car_h_26(double *state, double *unused, double *out_992229336283970716) {
  h_26(state, unused, out_992229336283970716);
}
void car_H_26(double *state, double *unused, double *out_2212013166836051760) {
  H_26(state, unused, out_2212013166836051760);
}
void car_h_27(double *state, double *unused, double *out_4904872926822498955) {
  h_27(state, unused, out_4904872926822498955);
}
void car_H_27(double *state, double *unused, double *out_7751300558308251788) {
  H_27(state, unused, out_7751300558308251788);
}
void car_h_29(double *state, double *unused, double *out_7473830708519163321) {
  h_29(state, unused, out_7473830708519163321);
}
void car_H_29(double *state, double *unused, double *out_8982080788531748795) {
  H_29(state, unused, out_8982080788531748795);
}
void car_h_28(double *state, double *unused, double *out_5508188811498976472) {
  h_28(state, unused, out_5508188811498976472);
}
void car_H_28(double *state, double *unused, double *out_3899681771462218221) {
  H_28(state, unused, out_3899681771462218221);
}
void car_h_31(double *state, double *unused, double *out_2354150046924940932) {
  h_31(state, unused, out_2354150046924940932);
}
void car_H_31(double *state, double *unused, double *out_5984162447587068412) {
  H_31(state, unused, out_5984162447587068412);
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
