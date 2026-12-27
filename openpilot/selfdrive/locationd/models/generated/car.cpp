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
void err_fun(double *nom_x, double *delta_x, double *out_6990808875644713926) {
   out_6990808875644713926[0] = delta_x[0] + nom_x[0];
   out_6990808875644713926[1] = delta_x[1] + nom_x[1];
   out_6990808875644713926[2] = delta_x[2] + nom_x[2];
   out_6990808875644713926[3] = delta_x[3] + nom_x[3];
   out_6990808875644713926[4] = delta_x[4] + nom_x[4];
   out_6990808875644713926[5] = delta_x[5] + nom_x[5];
   out_6990808875644713926[6] = delta_x[6] + nom_x[6];
   out_6990808875644713926[7] = delta_x[7] + nom_x[7];
   out_6990808875644713926[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8061406972888295755) {
   out_8061406972888295755[0] = -nom_x[0] + true_x[0];
   out_8061406972888295755[1] = -nom_x[1] + true_x[1];
   out_8061406972888295755[2] = -nom_x[2] + true_x[2];
   out_8061406972888295755[3] = -nom_x[3] + true_x[3];
   out_8061406972888295755[4] = -nom_x[4] + true_x[4];
   out_8061406972888295755[5] = -nom_x[5] + true_x[5];
   out_8061406972888295755[6] = -nom_x[6] + true_x[6];
   out_8061406972888295755[7] = -nom_x[7] + true_x[7];
   out_8061406972888295755[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6723424744671385946) {
   out_6723424744671385946[0] = 1.0;
   out_6723424744671385946[1] = 0.0;
   out_6723424744671385946[2] = 0.0;
   out_6723424744671385946[3] = 0.0;
   out_6723424744671385946[4] = 0.0;
   out_6723424744671385946[5] = 0.0;
   out_6723424744671385946[6] = 0.0;
   out_6723424744671385946[7] = 0.0;
   out_6723424744671385946[8] = 0.0;
   out_6723424744671385946[9] = 0.0;
   out_6723424744671385946[10] = 1.0;
   out_6723424744671385946[11] = 0.0;
   out_6723424744671385946[12] = 0.0;
   out_6723424744671385946[13] = 0.0;
   out_6723424744671385946[14] = 0.0;
   out_6723424744671385946[15] = 0.0;
   out_6723424744671385946[16] = 0.0;
   out_6723424744671385946[17] = 0.0;
   out_6723424744671385946[18] = 0.0;
   out_6723424744671385946[19] = 0.0;
   out_6723424744671385946[20] = 1.0;
   out_6723424744671385946[21] = 0.0;
   out_6723424744671385946[22] = 0.0;
   out_6723424744671385946[23] = 0.0;
   out_6723424744671385946[24] = 0.0;
   out_6723424744671385946[25] = 0.0;
   out_6723424744671385946[26] = 0.0;
   out_6723424744671385946[27] = 0.0;
   out_6723424744671385946[28] = 0.0;
   out_6723424744671385946[29] = 0.0;
   out_6723424744671385946[30] = 1.0;
   out_6723424744671385946[31] = 0.0;
   out_6723424744671385946[32] = 0.0;
   out_6723424744671385946[33] = 0.0;
   out_6723424744671385946[34] = 0.0;
   out_6723424744671385946[35] = 0.0;
   out_6723424744671385946[36] = 0.0;
   out_6723424744671385946[37] = 0.0;
   out_6723424744671385946[38] = 0.0;
   out_6723424744671385946[39] = 0.0;
   out_6723424744671385946[40] = 1.0;
   out_6723424744671385946[41] = 0.0;
   out_6723424744671385946[42] = 0.0;
   out_6723424744671385946[43] = 0.0;
   out_6723424744671385946[44] = 0.0;
   out_6723424744671385946[45] = 0.0;
   out_6723424744671385946[46] = 0.0;
   out_6723424744671385946[47] = 0.0;
   out_6723424744671385946[48] = 0.0;
   out_6723424744671385946[49] = 0.0;
   out_6723424744671385946[50] = 1.0;
   out_6723424744671385946[51] = 0.0;
   out_6723424744671385946[52] = 0.0;
   out_6723424744671385946[53] = 0.0;
   out_6723424744671385946[54] = 0.0;
   out_6723424744671385946[55] = 0.0;
   out_6723424744671385946[56] = 0.0;
   out_6723424744671385946[57] = 0.0;
   out_6723424744671385946[58] = 0.0;
   out_6723424744671385946[59] = 0.0;
   out_6723424744671385946[60] = 1.0;
   out_6723424744671385946[61] = 0.0;
   out_6723424744671385946[62] = 0.0;
   out_6723424744671385946[63] = 0.0;
   out_6723424744671385946[64] = 0.0;
   out_6723424744671385946[65] = 0.0;
   out_6723424744671385946[66] = 0.0;
   out_6723424744671385946[67] = 0.0;
   out_6723424744671385946[68] = 0.0;
   out_6723424744671385946[69] = 0.0;
   out_6723424744671385946[70] = 1.0;
   out_6723424744671385946[71] = 0.0;
   out_6723424744671385946[72] = 0.0;
   out_6723424744671385946[73] = 0.0;
   out_6723424744671385946[74] = 0.0;
   out_6723424744671385946[75] = 0.0;
   out_6723424744671385946[76] = 0.0;
   out_6723424744671385946[77] = 0.0;
   out_6723424744671385946[78] = 0.0;
   out_6723424744671385946[79] = 0.0;
   out_6723424744671385946[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7052750295249063858) {
   out_7052750295249063858[0] = state[0];
   out_7052750295249063858[1] = state[1];
   out_7052750295249063858[2] = state[2];
   out_7052750295249063858[3] = state[3];
   out_7052750295249063858[4] = state[4];
   out_7052750295249063858[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7052750295249063858[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7052750295249063858[7] = state[7];
   out_7052750295249063858[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5411021809798479586) {
   out_5411021809798479586[0] = 1;
   out_5411021809798479586[1] = 0;
   out_5411021809798479586[2] = 0;
   out_5411021809798479586[3] = 0;
   out_5411021809798479586[4] = 0;
   out_5411021809798479586[5] = 0;
   out_5411021809798479586[6] = 0;
   out_5411021809798479586[7] = 0;
   out_5411021809798479586[8] = 0;
   out_5411021809798479586[9] = 0;
   out_5411021809798479586[10] = 1;
   out_5411021809798479586[11] = 0;
   out_5411021809798479586[12] = 0;
   out_5411021809798479586[13] = 0;
   out_5411021809798479586[14] = 0;
   out_5411021809798479586[15] = 0;
   out_5411021809798479586[16] = 0;
   out_5411021809798479586[17] = 0;
   out_5411021809798479586[18] = 0;
   out_5411021809798479586[19] = 0;
   out_5411021809798479586[20] = 1;
   out_5411021809798479586[21] = 0;
   out_5411021809798479586[22] = 0;
   out_5411021809798479586[23] = 0;
   out_5411021809798479586[24] = 0;
   out_5411021809798479586[25] = 0;
   out_5411021809798479586[26] = 0;
   out_5411021809798479586[27] = 0;
   out_5411021809798479586[28] = 0;
   out_5411021809798479586[29] = 0;
   out_5411021809798479586[30] = 1;
   out_5411021809798479586[31] = 0;
   out_5411021809798479586[32] = 0;
   out_5411021809798479586[33] = 0;
   out_5411021809798479586[34] = 0;
   out_5411021809798479586[35] = 0;
   out_5411021809798479586[36] = 0;
   out_5411021809798479586[37] = 0;
   out_5411021809798479586[38] = 0;
   out_5411021809798479586[39] = 0;
   out_5411021809798479586[40] = 1;
   out_5411021809798479586[41] = 0;
   out_5411021809798479586[42] = 0;
   out_5411021809798479586[43] = 0;
   out_5411021809798479586[44] = 0;
   out_5411021809798479586[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5411021809798479586[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5411021809798479586[47] = -dt*stiffness_front*state[0]/state[1];
   out_5411021809798479586[48] = -dt*stiffness_front*state[0]/state[1];
   out_5411021809798479586[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5411021809798479586[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5411021809798479586[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5411021809798479586[52] = dt*stiffness_front*state[0]/state[1];
   out_5411021809798479586[53] = -9.8100000000000005*dt;
   out_5411021809798479586[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5411021809798479586[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5411021809798479586[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5411021809798479586[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5411021809798479586[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5411021809798479586[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5411021809798479586[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5411021809798479586[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5411021809798479586[62] = 0;
   out_5411021809798479586[63] = 0;
   out_5411021809798479586[64] = 0;
   out_5411021809798479586[65] = 0;
   out_5411021809798479586[66] = 0;
   out_5411021809798479586[67] = 0;
   out_5411021809798479586[68] = 0;
   out_5411021809798479586[69] = 0;
   out_5411021809798479586[70] = 1;
   out_5411021809798479586[71] = 0;
   out_5411021809798479586[72] = 0;
   out_5411021809798479586[73] = 0;
   out_5411021809798479586[74] = 0;
   out_5411021809798479586[75] = 0;
   out_5411021809798479586[76] = 0;
   out_5411021809798479586[77] = 0;
   out_5411021809798479586[78] = 0;
   out_5411021809798479586[79] = 0;
   out_5411021809798479586[80] = 1;
}
void h_25(double *state, double *unused, double *out_2675893073503092242) {
   out_2675893073503092242[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6928488486110296561) {
   out_6928488486110296561[0] = 0;
   out_6928488486110296561[1] = 0;
   out_6928488486110296561[2] = 0;
   out_6928488486110296561[3] = 0;
   out_6928488486110296561[4] = 0;
   out_6928488486110296561[5] = 0;
   out_6928488486110296561[6] = 1;
   out_6928488486110296561[7] = 0;
   out_6928488486110296561[8] = 0;
}
void h_24(double *state, double *unused, double *out_6504838463002006648) {
   out_6504838463002006648[0] = state[4];
   out_6504838463002006648[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4755838887104796995) {
   out_4755838887104796995[0] = 0;
   out_4755838887104796995[1] = 0;
   out_4755838887104796995[2] = 0;
   out_4755838887104796995[3] = 0;
   out_4755838887104796995[4] = 1;
   out_4755838887104796995[5] = 0;
   out_4755838887104796995[6] = 0;
   out_4755838887104796995[7] = 0;
   out_4755838887104796995[8] = 0;
   out_4755838887104796995[9] = 0;
   out_4755838887104796995[10] = 0;
   out_4755838887104796995[11] = 0;
   out_4755838887104796995[12] = 0;
   out_4755838887104796995[13] = 0;
   out_4755838887104796995[14] = 1;
   out_4755838887104796995[15] = 0;
   out_4755838887104796995[16] = 0;
   out_4755838887104796995[17] = 0;
}
void h_30(double *state, double *unused, double *out_5623619063858577203) {
   out_5623619063858577203[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8999922629092006428) {
   out_8999922629092006428[0] = 0;
   out_8999922629092006428[1] = 0;
   out_8999922629092006428[2] = 0;
   out_8999922629092006428[3] = 0;
   out_8999922629092006428[4] = 1;
   out_8999922629092006428[5] = 0;
   out_8999922629092006428[6] = 0;
   out_8999922629092006428[7] = 0;
   out_8999922629092006428[8] = 0;
}
void h_26(double *state, double *unused, double *out_3841155837844133648) {
   out_3841155837844133648[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3186985167236240337) {
   out_3186985167236240337[0] = 0;
   out_3186985167236240337[1] = 0;
   out_3186985167236240337[2] = 0;
   out_3186985167236240337[3] = 0;
   out_3186985167236240337[4] = 0;
   out_3186985167236240337[5] = 0;
   out_3186985167236240337[6] = 0;
   out_3186985167236240337[7] = 1;
   out_3186985167236240337[8] = 0;
}
void h_27(double *state, double *unused, double *out_71487752694394591) {
   out_71487752694394591[0] = state[3];
}
void H_27(double *state, double *unused, double *out_226028844182263452) {
   out_226028844182263452[0] = 0;
   out_226028844182263452[1] = 0;
   out_226028844182263452[2] = 0;
   out_226028844182263452[3] = 1;
   out_226028844182263452[4] = 0;
   out_226028844182263452[5] = 0;
   out_226028844182263452[6] = 0;
   out_226028844182263452[7] = 0;
   out_226028844182263452[8] = 0;
}
void h_29(double *state, double *unused, double *out_7821451742190128768) {
   out_7821451742190128768[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2911023500297080547) {
   out_2911023500297080547[0] = 0;
   out_2911023500297080547[1] = 1;
   out_2911023500297080547[2] = 0;
   out_2911023500297080547[3] = 0;
   out_2911023500297080547[4] = 0;
   out_2911023500297080547[5] = 0;
   out_2911023500297080547[6] = 0;
   out_2911023500297080547[7] = 0;
   out_2911023500297080547[8] = 0;
}
void h_28(double *state, double *unused, double *out_2965298298749938094) {
   out_2965298298749938094[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4874653771862406798) {
   out_4874653771862406798[0] = 1;
   out_4874653771862406798[1] = 0;
   out_4874653771862406798[2] = 0;
   out_4874653771862406798[3] = 0;
   out_4874653771862406798[4] = 0;
   out_4874653771862406798[5] = 0;
   out_4874653771862406798[6] = 0;
   out_4874653771862406798[7] = 0;
   out_4874653771862406798[8] = 0;
}
void h_31(double *state, double *unused, double *out_2833079741854221387) {
   out_2833079741854221387[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2560777065002888861) {
   out_2560777065002888861[0] = 0;
   out_2560777065002888861[1] = 0;
   out_2560777065002888861[2] = 0;
   out_2560777065002888861[3] = 0;
   out_2560777065002888861[4] = 0;
   out_2560777065002888861[5] = 0;
   out_2560777065002888861[6] = 0;
   out_2560777065002888861[7] = 0;
   out_2560777065002888861[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6990808875644713926) {
  err_fun(nom_x, delta_x, out_6990808875644713926);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8061406972888295755) {
  inv_err_fun(nom_x, true_x, out_8061406972888295755);
}
void car_H_mod_fun(double *state, double *out_6723424744671385946) {
  H_mod_fun(state, out_6723424744671385946);
}
void car_f_fun(double *state, double dt, double *out_7052750295249063858) {
  f_fun(state,  dt, out_7052750295249063858);
}
void car_F_fun(double *state, double dt, double *out_5411021809798479586) {
  F_fun(state,  dt, out_5411021809798479586);
}
void car_h_25(double *state, double *unused, double *out_2675893073503092242) {
  h_25(state, unused, out_2675893073503092242);
}
void car_H_25(double *state, double *unused, double *out_6928488486110296561) {
  H_25(state, unused, out_6928488486110296561);
}
void car_h_24(double *state, double *unused, double *out_6504838463002006648) {
  h_24(state, unused, out_6504838463002006648);
}
void car_H_24(double *state, double *unused, double *out_4755838887104796995) {
  H_24(state, unused, out_4755838887104796995);
}
void car_h_30(double *state, double *unused, double *out_5623619063858577203) {
  h_30(state, unused, out_5623619063858577203);
}
void car_H_30(double *state, double *unused, double *out_8999922629092006428) {
  H_30(state, unused, out_8999922629092006428);
}
void car_h_26(double *state, double *unused, double *out_3841155837844133648) {
  h_26(state, unused, out_3841155837844133648);
}
void car_H_26(double *state, double *unused, double *out_3186985167236240337) {
  H_26(state, unused, out_3186985167236240337);
}
void car_h_27(double *state, double *unused, double *out_71487752694394591) {
  h_27(state, unused, out_71487752694394591);
}
void car_H_27(double *state, double *unused, double *out_226028844182263452) {
  H_27(state, unused, out_226028844182263452);
}
void car_h_29(double *state, double *unused, double *out_7821451742190128768) {
  h_29(state, unused, out_7821451742190128768);
}
void car_H_29(double *state, double *unused, double *out_2911023500297080547) {
  H_29(state, unused, out_2911023500297080547);
}
void car_h_28(double *state, double *unused, double *out_2965298298749938094) {
  h_28(state, unused, out_2965298298749938094);
}
void car_H_28(double *state, double *unused, double *out_4874653771862406798) {
  H_28(state, unused, out_4874653771862406798);
}
void car_h_31(double *state, double *unused, double *out_2833079741854221387) {
  h_31(state, unused, out_2833079741854221387);
}
void car_H_31(double *state, double *unused, double *out_2560777065002888861) {
  H_31(state, unused, out_2560777065002888861);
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
