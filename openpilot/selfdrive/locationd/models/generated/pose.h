#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_902704809138907944);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1884585609075614097);
void pose_H_mod_fun(double *state, double *out_4337469236373317019);
void pose_f_fun(double *state, double dt, double *out_8334173169282629657);
void pose_F_fun(double *state, double dt, double *out_7420973140814345372);
void pose_h_4(double *state, double *unused, double *out_2299227798890197401);
void pose_H_4(double *state, double *unused, double *out_4606892429684504323);
void pose_h_10(double *state, double *unused, double *out_8556390318111408851);
void pose_H_10(double *state, double *unused, double *out_1878938083645657374);
void pose_h_13(double *state, double *unused, double *out_1005149291602220627);
void pose_H_13(double *state, double *unused, double *out_3003738778632196606);
void pose_h_14(double *state, double *unused, double *out_6111458129808176317);
void pose_H_14(double *state, double *unused, double *out_643651573345019794);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}