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
void car_err_fun(double *nom_x, double *delta_x, double *out_4697439154677039789);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_265044357585630290);
void car_H_mod_fun(double *state, double *out_7913360047740061476);
void car_f_fun(double *state, double dt, double *out_6030098150994960762);
void car_F_fun(double *state, double dt, double *out_1288236466895105091);
void car_h_25(double *state, double *unused, double *out_7471571577268436851);
void car_H_25(double *state, double *unused, double *out_5629692200784825300);
void car_h_24(double *state, double *unused, double *out_4951598454219680181);
void car_H_24(double *state, double *unused, double *out_3452477777177675327);
void car_h_30(double *state, double *unused, double *out_8883484500392120408);
void car_H_30(double *state, double *unused, double *out_3111359242277576673);
void car_h_26(double *state, double *unused, double *out_4025742854458253841);
void car_H_26(double *state, double *unused, double *out_9075548554050670092);
void car_h_27(double *state, double *unused, double *out_2898972458592302762);
void car_H_27(double *state, double *unused, double *out_5286122554078001584);
void car_h_29(double *state, double *unused, double *out_8213580507281287969);
void car_H_29(double *state, double *unused, double *out_2601127897963184489);
void car_h_28(double *state, double *unused, double *out_2859012455401435194);
void car_H_28(double *state, double *unused, double *out_7683526915032715063);
void car_h_31(double *state, double *unused, double *out_5740150337322565233);
void car_H_31(double *state, double *unused, double *out_8449340451817318616);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}