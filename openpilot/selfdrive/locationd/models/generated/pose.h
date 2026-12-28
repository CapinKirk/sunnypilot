#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6103243799897504957);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_146478526661214515);
void pose_H_mod_fun(double *state, double *out_3155272913315083552);
void pose_f_fun(double *state, double dt, double *out_6984065049060951868);
void pose_F_fun(double *state, double dt, double *out_4809547188899896300);
void pose_h_4(double *state, double *unused, double *out_3814137673664087011);
void pose_H_4(double *state, double *unused, double *out_2401111911260370945);
void pose_h_10(double *state, double *unused, double *out_2572691970782342090);
void pose_H_10(double *state, double *unused, double *out_169383072553636072);
void pose_h_13(double *state, double *unused, double *out_3286679813593366769);
void pose_H_13(double *state, double *unused, double *out_5209519297056329984);
void pose_h_14(double *state, double *unused, double *out_8175136687489823188);
void pose_H_14(double *state, double *unused, double *out_1562128945079113584);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}