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
void err_fun(double *nom_x, double *delta_x, double *out_4697439154677039789) {
   out_4697439154677039789[0] = delta_x[0] + nom_x[0];
   out_4697439154677039789[1] = delta_x[1] + nom_x[1];
   out_4697439154677039789[2] = delta_x[2] + nom_x[2];
   out_4697439154677039789[3] = delta_x[3] + nom_x[3];
   out_4697439154677039789[4] = delta_x[4] + nom_x[4];
   out_4697439154677039789[5] = delta_x[5] + nom_x[5];
   out_4697439154677039789[6] = delta_x[6] + nom_x[6];
   out_4697439154677039789[7] = delta_x[7] + nom_x[7];
   out_4697439154677039789[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_265044357585630290) {
   out_265044357585630290[0] = -nom_x[0] + true_x[0];
   out_265044357585630290[1] = -nom_x[1] + true_x[1];
   out_265044357585630290[2] = -nom_x[2] + true_x[2];
   out_265044357585630290[3] = -nom_x[3] + true_x[3];
   out_265044357585630290[4] = -nom_x[4] + true_x[4];
   out_265044357585630290[5] = -nom_x[5] + true_x[5];
   out_265044357585630290[6] = -nom_x[6] + true_x[6];
   out_265044357585630290[7] = -nom_x[7] + true_x[7];
   out_265044357585630290[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7913360047740061476) {
   out_7913360047740061476[0] = 1.0;
   out_7913360047740061476[1] = 0.0;
   out_7913360047740061476[2] = 0.0;
   out_7913360047740061476[3] = 0.0;
   out_7913360047740061476[4] = 0.0;
   out_7913360047740061476[5] = 0.0;
   out_7913360047740061476[6] = 0.0;
   out_7913360047740061476[7] = 0.0;
   out_7913360047740061476[8] = 0.0;
   out_7913360047740061476[9] = 0.0;
   out_7913360047740061476[10] = 1.0;
   out_7913360047740061476[11] = 0.0;
   out_7913360047740061476[12] = 0.0;
   out_7913360047740061476[13] = 0.0;
   out_7913360047740061476[14] = 0.0;
   out_7913360047740061476[15] = 0.0;
   out_7913360047740061476[16] = 0.0;
   out_7913360047740061476[17] = 0.0;
   out_7913360047740061476[18] = 0.0;
   out_7913360047740061476[19] = 0.0;
   out_7913360047740061476[20] = 1.0;
   out_7913360047740061476[21] = 0.0;
   out_7913360047740061476[22] = 0.0;
   out_7913360047740061476[23] = 0.0;
   out_7913360047740061476[24] = 0.0;
   out_7913360047740061476[25] = 0.0;
   out_7913360047740061476[26] = 0.0;
   out_7913360047740061476[27] = 0.0;
   out_7913360047740061476[28] = 0.0;
   out_7913360047740061476[29] = 0.0;
   out_7913360047740061476[30] = 1.0;
   out_7913360047740061476[31] = 0.0;
   out_7913360047740061476[32] = 0.0;
   out_7913360047740061476[33] = 0.0;
   out_7913360047740061476[34] = 0.0;
   out_7913360047740061476[35] = 0.0;
   out_7913360047740061476[36] = 0.0;
   out_7913360047740061476[37] = 0.0;
   out_7913360047740061476[38] = 0.0;
   out_7913360047740061476[39] = 0.0;
   out_7913360047740061476[40] = 1.0;
   out_7913360047740061476[41] = 0.0;
   out_7913360047740061476[42] = 0.0;
   out_7913360047740061476[43] = 0.0;
   out_7913360047740061476[44] = 0.0;
   out_7913360047740061476[45] = 0.0;
   out_7913360047740061476[46] = 0.0;
   out_7913360047740061476[47] = 0.0;
   out_7913360047740061476[48] = 0.0;
   out_7913360047740061476[49] = 0.0;
   out_7913360047740061476[50] = 1.0;
   out_7913360047740061476[51] = 0.0;
   out_7913360047740061476[52] = 0.0;
   out_7913360047740061476[53] = 0.0;
   out_7913360047740061476[54] = 0.0;
   out_7913360047740061476[55] = 0.0;
   out_7913360047740061476[56] = 0.0;
   out_7913360047740061476[57] = 0.0;
   out_7913360047740061476[58] = 0.0;
   out_7913360047740061476[59] = 0.0;
   out_7913360047740061476[60] = 1.0;
   out_7913360047740061476[61] = 0.0;
   out_7913360047740061476[62] = 0.0;
   out_7913360047740061476[63] = 0.0;
   out_7913360047740061476[64] = 0.0;
   out_7913360047740061476[65] = 0.0;
   out_7913360047740061476[66] = 0.0;
   out_7913360047740061476[67] = 0.0;
   out_7913360047740061476[68] = 0.0;
   out_7913360047740061476[69] = 0.0;
   out_7913360047740061476[70] = 1.0;
   out_7913360047740061476[71] = 0.0;
   out_7913360047740061476[72] = 0.0;
   out_7913360047740061476[73] = 0.0;
   out_7913360047740061476[74] = 0.0;
   out_7913360047740061476[75] = 0.0;
   out_7913360047740061476[76] = 0.0;
   out_7913360047740061476[77] = 0.0;
   out_7913360047740061476[78] = 0.0;
   out_7913360047740061476[79] = 0.0;
   out_7913360047740061476[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6030098150994960762) {
   out_6030098150994960762[0] = state[0];
   out_6030098150994960762[1] = state[1];
   out_6030098150994960762[2] = state[2];
   out_6030098150994960762[3] = state[3];
   out_6030098150994960762[4] = state[4];
   out_6030098150994960762[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6030098150994960762[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6030098150994960762[7] = state[7];
   out_6030098150994960762[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1288236466895105091) {
   out_1288236466895105091[0] = 1;
   out_1288236466895105091[1] = 0;
   out_1288236466895105091[2] = 0;
   out_1288236466895105091[3] = 0;
   out_1288236466895105091[4] = 0;
   out_1288236466895105091[5] = 0;
   out_1288236466895105091[6] = 0;
   out_1288236466895105091[7] = 0;
   out_1288236466895105091[8] = 0;
   out_1288236466895105091[9] = 0;
   out_1288236466895105091[10] = 1;
   out_1288236466895105091[11] = 0;
   out_1288236466895105091[12] = 0;
   out_1288236466895105091[13] = 0;
   out_1288236466895105091[14] = 0;
   out_1288236466895105091[15] = 0;
   out_1288236466895105091[16] = 0;
   out_1288236466895105091[17] = 0;
   out_1288236466895105091[18] = 0;
   out_1288236466895105091[19] = 0;
   out_1288236466895105091[20] = 1;
   out_1288236466895105091[21] = 0;
   out_1288236466895105091[22] = 0;
   out_1288236466895105091[23] = 0;
   out_1288236466895105091[24] = 0;
   out_1288236466895105091[25] = 0;
   out_1288236466895105091[26] = 0;
   out_1288236466895105091[27] = 0;
   out_1288236466895105091[28] = 0;
   out_1288236466895105091[29] = 0;
   out_1288236466895105091[30] = 1;
   out_1288236466895105091[31] = 0;
   out_1288236466895105091[32] = 0;
   out_1288236466895105091[33] = 0;
   out_1288236466895105091[34] = 0;
   out_1288236466895105091[35] = 0;
   out_1288236466895105091[36] = 0;
   out_1288236466895105091[37] = 0;
   out_1288236466895105091[38] = 0;
   out_1288236466895105091[39] = 0;
   out_1288236466895105091[40] = 1;
   out_1288236466895105091[41] = 0;
   out_1288236466895105091[42] = 0;
   out_1288236466895105091[43] = 0;
   out_1288236466895105091[44] = 0;
   out_1288236466895105091[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1288236466895105091[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1288236466895105091[47] = -dt*stiffness_front*state[0]/state[1];
   out_1288236466895105091[48] = -dt*stiffness_front*state[0]/state[1];
   out_1288236466895105091[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1288236466895105091[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1288236466895105091[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1288236466895105091[52] = dt*stiffness_front*state[0]/state[1];
   out_1288236466895105091[53] = -9.8100000000000005*dt;
   out_1288236466895105091[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1288236466895105091[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1288236466895105091[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1288236466895105091[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1288236466895105091[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1288236466895105091[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1288236466895105091[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1288236466895105091[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1288236466895105091[62] = 0;
   out_1288236466895105091[63] = 0;
   out_1288236466895105091[64] = 0;
   out_1288236466895105091[65] = 0;
   out_1288236466895105091[66] = 0;
   out_1288236466895105091[67] = 0;
   out_1288236466895105091[68] = 0;
   out_1288236466895105091[69] = 0;
   out_1288236466895105091[70] = 1;
   out_1288236466895105091[71] = 0;
   out_1288236466895105091[72] = 0;
   out_1288236466895105091[73] = 0;
   out_1288236466895105091[74] = 0;
   out_1288236466895105091[75] = 0;
   out_1288236466895105091[76] = 0;
   out_1288236466895105091[77] = 0;
   out_1288236466895105091[78] = 0;
   out_1288236466895105091[79] = 0;
   out_1288236466895105091[80] = 1;
}
void h_25(double *state, double *unused, double *out_7471571577268436851) {
   out_7471571577268436851[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5629692200784825300) {
   out_5629692200784825300[0] = 0;
   out_5629692200784825300[1] = 0;
   out_5629692200784825300[2] = 0;
   out_5629692200784825300[3] = 0;
   out_5629692200784825300[4] = 0;
   out_5629692200784825300[5] = 0;
   out_5629692200784825300[6] = 1;
   out_5629692200784825300[7] = 0;
   out_5629692200784825300[8] = 0;
}
void h_24(double *state, double *unused, double *out_4951598454219680181) {
   out_4951598454219680181[0] = state[4];
   out_4951598454219680181[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3452477777177675327) {
   out_3452477777177675327[0] = 0;
   out_3452477777177675327[1] = 0;
   out_3452477777177675327[2] = 0;
   out_3452477777177675327[3] = 0;
   out_3452477777177675327[4] = 1;
   out_3452477777177675327[5] = 0;
   out_3452477777177675327[6] = 0;
   out_3452477777177675327[7] = 0;
   out_3452477777177675327[8] = 0;
   out_3452477777177675327[9] = 0;
   out_3452477777177675327[10] = 0;
   out_3452477777177675327[11] = 0;
   out_3452477777177675327[12] = 0;
   out_3452477777177675327[13] = 0;
   out_3452477777177675327[14] = 1;
   out_3452477777177675327[15] = 0;
   out_3452477777177675327[16] = 0;
   out_3452477777177675327[17] = 0;
}
void h_30(double *state, double *unused, double *out_8883484500392120408) {
   out_8883484500392120408[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3111359242277576673) {
   out_3111359242277576673[0] = 0;
   out_3111359242277576673[1] = 0;
   out_3111359242277576673[2] = 0;
   out_3111359242277576673[3] = 0;
   out_3111359242277576673[4] = 1;
   out_3111359242277576673[5] = 0;
   out_3111359242277576673[6] = 0;
   out_3111359242277576673[7] = 0;
   out_3111359242277576673[8] = 0;
}
void h_26(double *state, double *unused, double *out_4025742854458253841) {
   out_4025742854458253841[0] = state[7];
}
void H_26(double *state, double *unused, double *out_9075548554050670092) {
   out_9075548554050670092[0] = 0;
   out_9075548554050670092[1] = 0;
   out_9075548554050670092[2] = 0;
   out_9075548554050670092[3] = 0;
   out_9075548554050670092[4] = 0;
   out_9075548554050670092[5] = 0;
   out_9075548554050670092[6] = 0;
   out_9075548554050670092[7] = 1;
   out_9075548554050670092[8] = 0;
}
void h_27(double *state, double *unused, double *out_2898972458592302762) {
   out_2898972458592302762[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5286122554078001584) {
   out_5286122554078001584[0] = 0;
   out_5286122554078001584[1] = 0;
   out_5286122554078001584[2] = 0;
   out_5286122554078001584[3] = 1;
   out_5286122554078001584[4] = 0;
   out_5286122554078001584[5] = 0;
   out_5286122554078001584[6] = 0;
   out_5286122554078001584[7] = 0;
   out_5286122554078001584[8] = 0;
}
void h_29(double *state, double *unused, double *out_8213580507281287969) {
   out_8213580507281287969[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2601127897963184489) {
   out_2601127897963184489[0] = 0;
   out_2601127897963184489[1] = 1;
   out_2601127897963184489[2] = 0;
   out_2601127897963184489[3] = 0;
   out_2601127897963184489[4] = 0;
   out_2601127897963184489[5] = 0;
   out_2601127897963184489[6] = 0;
   out_2601127897963184489[7] = 0;
   out_2601127897963184489[8] = 0;
}
void h_28(double *state, double *unused, double *out_2859012455401435194) {
   out_2859012455401435194[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7683526915032715063) {
   out_7683526915032715063[0] = 1;
   out_7683526915032715063[1] = 0;
   out_7683526915032715063[2] = 0;
   out_7683526915032715063[3] = 0;
   out_7683526915032715063[4] = 0;
   out_7683526915032715063[5] = 0;
   out_7683526915032715063[6] = 0;
   out_7683526915032715063[7] = 0;
   out_7683526915032715063[8] = 0;
}
void h_31(double *state, double *unused, double *out_5740150337322565233) {
   out_5740150337322565233[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8449340451817318616) {
   out_8449340451817318616[0] = 0;
   out_8449340451817318616[1] = 0;
   out_8449340451817318616[2] = 0;
   out_8449340451817318616[3] = 0;
   out_8449340451817318616[4] = 0;
   out_8449340451817318616[5] = 0;
   out_8449340451817318616[6] = 0;
   out_8449340451817318616[7] = 0;
   out_8449340451817318616[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4697439154677039789) {
  err_fun(nom_x, delta_x, out_4697439154677039789);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_265044357585630290) {
  inv_err_fun(nom_x, true_x, out_265044357585630290);
}
void car_H_mod_fun(double *state, double *out_7913360047740061476) {
  H_mod_fun(state, out_7913360047740061476);
}
void car_f_fun(double *state, double dt, double *out_6030098150994960762) {
  f_fun(state,  dt, out_6030098150994960762);
}
void car_F_fun(double *state, double dt, double *out_1288236466895105091) {
  F_fun(state,  dt, out_1288236466895105091);
}
void car_h_25(double *state, double *unused, double *out_7471571577268436851) {
  h_25(state, unused, out_7471571577268436851);
}
void car_H_25(double *state, double *unused, double *out_5629692200784825300) {
  H_25(state, unused, out_5629692200784825300);
}
void car_h_24(double *state, double *unused, double *out_4951598454219680181) {
  h_24(state, unused, out_4951598454219680181);
}
void car_H_24(double *state, double *unused, double *out_3452477777177675327) {
  H_24(state, unused, out_3452477777177675327);
}
void car_h_30(double *state, double *unused, double *out_8883484500392120408) {
  h_30(state, unused, out_8883484500392120408);
}
void car_H_30(double *state, double *unused, double *out_3111359242277576673) {
  H_30(state, unused, out_3111359242277576673);
}
void car_h_26(double *state, double *unused, double *out_4025742854458253841) {
  h_26(state, unused, out_4025742854458253841);
}
void car_H_26(double *state, double *unused, double *out_9075548554050670092) {
  H_26(state, unused, out_9075548554050670092);
}
void car_h_27(double *state, double *unused, double *out_2898972458592302762) {
  h_27(state, unused, out_2898972458592302762);
}
void car_H_27(double *state, double *unused, double *out_5286122554078001584) {
  H_27(state, unused, out_5286122554078001584);
}
void car_h_29(double *state, double *unused, double *out_8213580507281287969) {
  h_29(state, unused, out_8213580507281287969);
}
void car_H_29(double *state, double *unused, double *out_2601127897963184489) {
  H_29(state, unused, out_2601127897963184489);
}
void car_h_28(double *state, double *unused, double *out_2859012455401435194) {
  h_28(state, unused, out_2859012455401435194);
}
void car_H_28(double *state, double *unused, double *out_7683526915032715063) {
  H_28(state, unused, out_7683526915032715063);
}
void car_h_31(double *state, double *unused, double *out_5740150337322565233) {
  h_31(state, unused, out_5740150337322565233);
}
void car_H_31(double *state, double *unused, double *out_8449340451817318616) {
  H_31(state, unused, out_8449340451817318616);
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
