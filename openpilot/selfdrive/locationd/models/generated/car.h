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
void car_err_fun(double *nom_x, double *delta_x, double *out_2906032771743880508);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1442465243045756182);
void car_H_mod_fun(double *state, double *out_5470207029434387312);
void car_f_fun(double *state, double dt, double *out_5568615598470480643);
void car_F_fun(double *state, double dt, double *out_4806880737361349091);
void car_h_25(double *state, double *unused, double *out_7415324277418408034);
void car_H_25(double *state, double *unused, double *out_626701337171987304);
void car_h_24(double *state, double *unused, double *out_6090124549548177745);
void car_H_24(double *state, double *unused, double *out_2931224261630335832);
void car_h_30(double *state, double *unused, double *out_465948373335641151);
void car_H_30(double *state, double *unused, double *out_1891631621335261323);
void car_h_26(double *state, double *unused, double *out_4930488563051625085);
void car_H_26(double *state, double *unused, double *out_4368204656046043528);
void car_h_27(double *state, double *unused, double *out_8999890733740181659);
void car_H_27(double *state, double *unused, double *out_283131690465163588);
void car_h_29(double *state, double *unused, double *out_950192658705629965);
void car_H_29(double *state, double *unused, double *out_2401862965649653507);
void car_h_28(double *state, double *unused, double *out_3357160862659224824);
void car_H_28(double *state, double *unused, double *out_2680536051419877067);
void car_h_31(double *state, double *unused, double *out_583496595880022660);
void car_H_31(double *state, double *unused, double *out_4994412758279395004);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}