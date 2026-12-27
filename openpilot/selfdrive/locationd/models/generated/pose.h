#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2063992147343621786);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8755895648315935860);
void pose_H_mod_fun(double *state, double *out_9119506009058905095);
void pose_f_fun(double *state, double dt, double *out_2299314545460828252);
void pose_F_fun(double *state, double dt, double *out_1733031574991507381);
void pose_h_4(double *state, double *unused, double *out_6497617231031009672);
void pose_H_4(double *state, double *unused, double *out_6319617030375480085);
void pose_h_10(double *state, double *unused, double *out_7039697979854687836);
void pose_H_10(double *state, double *unused, double *out_590878536969366591);
void pose_h_13(double *state, double *unused, double *out_5128002508018824492);
void pose_H_13(double *state, double *unused, double *out_3107343205043147284);
void pose_h_14(double *state, double *unused, double *out_6010518412612493369);
void pose_H_14(double *state, double *unused, double *out_9044338611038699235);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}