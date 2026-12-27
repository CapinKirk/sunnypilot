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
void car_err_fun(double *nom_x, double *delta_x, double *out_6990808875644713926);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8061406972888295755);
void car_H_mod_fun(double *state, double *out_6723424744671385946);
void car_f_fun(double *state, double dt, double *out_7052750295249063858);
void car_F_fun(double *state, double dt, double *out_5411021809798479586);
void car_h_25(double *state, double *unused, double *out_2675893073503092242);
void car_H_25(double *state, double *unused, double *out_6928488486110296561);
void car_h_24(double *state, double *unused, double *out_6504838463002006648);
void car_H_24(double *state, double *unused, double *out_4755838887104796995);
void car_h_30(double *state, double *unused, double *out_5623619063858577203);
void car_H_30(double *state, double *unused, double *out_8999922629092006428);
void car_h_26(double *state, double *unused, double *out_3841155837844133648);
void car_H_26(double *state, double *unused, double *out_3186985167236240337);
void car_h_27(double *state, double *unused, double *out_71487752694394591);
void car_H_27(double *state, double *unused, double *out_226028844182263452);
void car_h_29(double *state, double *unused, double *out_7821451742190128768);
void car_H_29(double *state, double *unused, double *out_2911023500297080547);
void car_h_28(double *state, double *unused, double *out_2965298298749938094);
void car_H_28(double *state, double *unused, double *out_4874653771862406798);
void car_h_31(double *state, double *unused, double *out_2833079741854221387);
void car_H_31(double *state, double *unused, double *out_2560777065002888861);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}