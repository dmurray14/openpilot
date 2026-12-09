#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void live_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_9(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_12(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_35(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_32(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_33(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_H(double *in_vec, double *out_3420422050518885026);
void live_err_fun(double *nom_x, double *delta_x, double *out_3839081370642435069);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_1017246631209857113);
void live_H_mod_fun(double *state, double *out_7438054704052949899);
void live_f_fun(double *state, double dt, double *out_4808390819297640217);
void live_F_fun(double *state, double dt, double *out_5107847620211876278);
void live_h_4(double *state, double *unused, double *out_4764586418278647006);
void live_H_4(double *state, double *unused, double *out_7441484431306548018);
void live_h_9(double *state, double *unused, double *out_4701472751329192422);
void live_H_9(double *state, double *unused, double *out_7682674077936138663);
void live_h_10(double *state, double *unused, double *out_526899512589757291);
void live_H_10(double *state, double *unused, double *out_5409900213371595834);
void live_h_12(double *state, double *unused, double *out_3311587573930823388);
void live_H_12(double *state, double *unused, double *out_5985803234371041803);
void live_h_35(double *state, double *unused, double *out_4241886107870334916);
void live_H_35(double *state, double *unused, double *out_3240240202046028094);
void live_h_32(double *state, double *unused, double *out_8309747141726539725);
void live_H_32(double *state, double *unused, double *out_1299401864713019293);
void live_h_13(double *state, double *unused, double *out_6445850652587005136);
void live_H_13(double *state, double *unused, double *out_7501514293223745173);
void live_h_14(double *state, double *unused, double *out_4701472751329192422);
void live_H_14(double *state, double *unused, double *out_7682674077936138663);
void live_h_33(double *state, double *unused, double *out_5082864825149378167);
void live_H_33(double *state, double *unused, double *out_4488040580391538618);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}