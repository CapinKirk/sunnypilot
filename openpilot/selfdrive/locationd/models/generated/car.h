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
void car_err_fun(double *nom_x, double *delta_x, double *out_1348220037315147136);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5552992276021813562);
void car_H_mod_fun(double *state, double *out_4544075273206306896);
void car_f_fun(double *state, double dt, double *out_1906916083157030211);
void car_F_fun(double *state, double dt, double *out_2875102749599902576);
void car_h_25(double *state, double *unused, double *out_2891050418657843274);
void car_H_25(double *state, double *unused, double *out_1552833093400067720);
void car_h_24(double *state, double *unused, double *out_4075847739101454410);
void car_H_24(double *state, double *unused, double *out_672874690578800842);
void car_h_30(double *state, double *unused, double *out_2016731378391574219);
void car_H_30(double *state, double *unused, double *out_5363857248091549035);
void car_h_26(double *state, double *unused, double *out_2984941889269271426);
void car_H_26(double *state, double *unused, double *out_5294336412274123944);
void car_h_27(double *state, double *unused, double *out_2866934495335894682);
void car_H_27(double *state, double *unused, double *out_3189093936291124124);
void car_h_29(double *state, double *unused, double *out_6442092293689805752);
void car_H_29(double *state, double *unused, double *out_5874088592405941219);
void car_h_28(double *state, double *unused, double *out_2134738772324950963);
void car_H_28(double *state, double *unused, double *out_3606667807647957483);
void car_h_31(double *state, double *unused, double *out_105342506176067886);
void car_H_31(double *state, double *unused, double *out_1522187131523107292);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}