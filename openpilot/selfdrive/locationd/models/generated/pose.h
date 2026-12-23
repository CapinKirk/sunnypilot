#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5277084205385902144);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1508525882803924963);
void pose_H_mod_fun(double *state, double *out_6800340807580627386);
void pose_f_fun(double *state, double dt, double *out_1867933193051537359);
void pose_F_fun(double *state, double dt, double *out_3916029550870332888);
void pose_h_4(double *state, double *unused, double *out_8695930862519892421);
void pose_H_4(double *state, double *unused, double *out_3457495974933814983);
void pose_h_10(double *state, double *unused, double *out_2695508887601855845);
void pose_H_10(double *state, double *unused, double *out_3149697195053271315);
void pose_h_13(double *state, double *unused, double *out_5896173861970806851);
void pose_H_13(double *state, double *unused, double *out_7291251438236339007);
void pose_h_14(double *state, double *unused, double *out_5387906978077947085);
void pose_H_14(double *state, double *unused, double *out_6540284407229187279);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}