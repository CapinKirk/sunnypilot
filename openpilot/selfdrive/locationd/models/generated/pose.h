#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4153450809637949048);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3920225329573756939);
void pose_H_mod_fun(double *state, double *out_1734163484153979033);
void pose_f_fun(double *state, double dt, double *out_4129075083206218658);
void pose_F_fun(double *state, double dt, double *out_5849962425370722905);
void pose_h_4(double *state, double *unused, double *out_2798398422249191644);
void pose_H_4(double *state, double *unused, double *out_2488324486208691640);
void pose_h_10(double *state, double *unused, double *out_5154817749545346840);
void pose_H_10(double *state, double *unused, double *out_4494985562179339775);
void pose_h_13(double *state, double *unused, double *out_3828396387790183361);
void pose_H_13(double *state, double *unused, double *out_5700598311541024441);
void pose_h_14(double *state, double *unused, double *out_2549556538212962436);
void pose_H_14(double *state, double *unused, double *out_6451565342548176169);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}