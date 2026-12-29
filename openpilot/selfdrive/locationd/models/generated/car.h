#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_1911574708693994093);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5692637457714093050);
void car_H_mod_fun(double *state, double *out_8970178949354078484);
void car_f_fun(double *state, double dt, double *out_8864488101438252309);
void car_F_fun(double *state, double dt, double *out_4335778383470612079);
void car_h_25(double *state, double *unused, double *out_6285727429793600952);
void car_H_25(double *state, double *unused, double *out_5953516485710107984);
void car_h_24(double *state, double *unused, double *out_2751230080221533844);
void car_H_24(double *state, double *unused, double *out_3780866886704608418);
void car_h_30(double *state, double *unused, double *out_6010533367509095063);
void car_H_30(double *state, double *unused, double *out_8471849444217356611);
void car_h_26(double *state, double *unused, double *out_992229336283970716);
void car_H_26(double *state, double *unused, double *out_2212013166836051760);
void car_h_27(double *state, double *unused, double *out_4904872926822498955);
void car_H_27(double *state, double *unused, double *out_7751300558308251788);
void car_h_29(double *state, double *unused, double *out_7473830708519163321);
void car_H_29(double *state, double *unused, double *out_8982080788531748795);
void car_h_28(double *state, double *unused, double *out_5508188811498976472);
void car_H_28(double *state, double *unused, double *out_3899681771462218221);
void car_h_31(double *state, double *unused, double *out_2354150046924940932);
void car_H_31(double *state, double *unused, double *out_5984162447587068412);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}