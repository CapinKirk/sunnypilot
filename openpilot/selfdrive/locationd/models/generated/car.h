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
void car_err_fun(double *nom_x, double *delta_x, double *out_1059257302644249402);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1155376963780334875);
void car_H_mod_fun(double *state, double *out_4381874176711223114);
void car_f_fun(double *state, double dt, double *out_2548029592924366710);
void car_F_fun(double *state, double dt, double *out_7362944887174718020);
void car_h_25(double *state, double *unused, double *out_5667061431869774320);
void car_H_25(double *state, double *unused, double *out_3506565432372220134);
void car_h_24(double *state, double *unused, double *out_8895907356206068134);
void car_H_24(double *state, double *unused, double *out_51360166430103002);
void car_h_30(double *state, double *unused, double *out_1793497332379114005);
void car_H_30(double *state, double *unused, double *out_988232473864971507);
void car_h_26(double *state, double *unused, double *out_7019404548214438952);
void car_H_26(double *state, double *unused, double *out_202039462611419533);
void car_h_27(double *state, double *unused, double *out_588763290089272934);
void car_H_27(double *state, double *unused, double *out_3162995785665396418);
void car_h_29(double *state, double *unused, double *out_3048686238164749416);
void car_H_29(double *state, double *unused, double *out_478001129550579323);
void car_h_28(double *state, double *unused, double *out_2119146258159414234);
void car_H_28(double *state, double *unused, double *out_5560400146620109897);
void car_h_31(double *state, double *unused, double *out_4139805165121235412);
void car_H_31(double *state, double *unused, double *out_828247564844771009);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}