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
void car_err_fun(double *nom_x, double *delta_x, double *out_1455805802511580723);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1507331338890953354);
void car_H_mod_fun(double *state, double *out_5068292044818270949);
void car_f_fun(double *state, double dt, double *out_458421514566064662);
void car_F_fun(double *state, double dt, double *out_2278626240045202058);
void car_h_25(double *state, double *unused, double *out_5335166774452207932);
void car_H_25(double *state, double *unused, double *out_4185263802979043430);
void car_h_24(double *state, double *unused, double *out_5294939379846732942);
void car_H_24(double *state, double *unused, double *out_635057701676944833);
void car_h_30(double *state, double *unused, double *out_5059972712167702043);
void car_H_30(double *state, double *unused, double *out_4055924855835803360);
void car_h_26(double *state, double *unused, double *out_4614302667231348906);
void car_H_26(double *state, double *unused, double *out_443760484104987206);
void car_h_27(double *state, double *unused, double *out_333493506791362287);
void car_H_27(double *state, double *unused, double *out_1881161544035378449);
void car_h_29(double *state, double *unused, double *out_58299444506856398);
void car_H_29(double *state, double *unused, double *out_4566156200150195544);
void car_h_28(double *state, double *unused, double *out_5769025928941832103);
void car_H_28(double *state, double *unused, double *out_2131429088731153667);
void car_h_31(double *state, double *unused, double *out_1236863476172836068);
void car_H_31(double *state, double *unused, double *out_4215909764856003858);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}