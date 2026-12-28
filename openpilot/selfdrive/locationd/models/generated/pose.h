#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2043414364683072017);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_80121272565006798);
void pose_H_mod_fun(double *state, double *out_2988299417341232858);
void pose_f_fun(double *state, double dt, double *out_265308954414231447);
void pose_F_fun(double *state, double dt, double *out_991196366611732438);
void pose_h_4(double *state, double *unused, double *out_266957885314239472);
void pose_H_4(double *state, double *unused, double *out_783507792502674714);
void pose_h_10(double *state, double *unused, double *out_855950883351616434);
void pose_H_10(double *state, double *unused, double *out_2937371190214589252);
void pose_h_13(double *state, double *unused, double *out_4008961713645120831);
void pose_H_13(double *state, double *unused, double *out_3995781617835007515);
void pose_h_14(double *state, double *unused, double *out_1349514513743311848);
void pose_H_14(double *state, double *unused, double *out_2299280639792697582);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}