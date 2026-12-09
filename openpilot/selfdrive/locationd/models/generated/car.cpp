#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1455805802511580723) {
   out_1455805802511580723[0] = delta_x[0] + nom_x[0];
   out_1455805802511580723[1] = delta_x[1] + nom_x[1];
   out_1455805802511580723[2] = delta_x[2] + nom_x[2];
   out_1455805802511580723[3] = delta_x[3] + nom_x[3];
   out_1455805802511580723[4] = delta_x[4] + nom_x[4];
   out_1455805802511580723[5] = delta_x[5] + nom_x[5];
   out_1455805802511580723[6] = delta_x[6] + nom_x[6];
   out_1455805802511580723[7] = delta_x[7] + nom_x[7];
   out_1455805802511580723[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1507331338890953354) {
   out_1507331338890953354[0] = -nom_x[0] + true_x[0];
   out_1507331338890953354[1] = -nom_x[1] + true_x[1];
   out_1507331338890953354[2] = -nom_x[2] + true_x[2];
   out_1507331338890953354[3] = -nom_x[3] + true_x[3];
   out_1507331338890953354[4] = -nom_x[4] + true_x[4];
   out_1507331338890953354[5] = -nom_x[5] + true_x[5];
   out_1507331338890953354[6] = -nom_x[6] + true_x[6];
   out_1507331338890953354[7] = -nom_x[7] + true_x[7];
   out_1507331338890953354[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5068292044818270949) {
   out_5068292044818270949[0] = 1.0;
   out_5068292044818270949[1] = 0.0;
   out_5068292044818270949[2] = 0.0;
   out_5068292044818270949[3] = 0.0;
   out_5068292044818270949[4] = 0.0;
   out_5068292044818270949[5] = 0.0;
   out_5068292044818270949[6] = 0.0;
   out_5068292044818270949[7] = 0.0;
   out_5068292044818270949[8] = 0.0;
   out_5068292044818270949[9] = 0.0;
   out_5068292044818270949[10] = 1.0;
   out_5068292044818270949[11] = 0.0;
   out_5068292044818270949[12] = 0.0;
   out_5068292044818270949[13] = 0.0;
   out_5068292044818270949[14] = 0.0;
   out_5068292044818270949[15] = 0.0;
   out_5068292044818270949[16] = 0.0;
   out_5068292044818270949[17] = 0.0;
   out_5068292044818270949[18] = 0.0;
   out_5068292044818270949[19] = 0.0;
   out_5068292044818270949[20] = 1.0;
   out_5068292044818270949[21] = 0.0;
   out_5068292044818270949[22] = 0.0;
   out_5068292044818270949[23] = 0.0;
   out_5068292044818270949[24] = 0.0;
   out_5068292044818270949[25] = 0.0;
   out_5068292044818270949[26] = 0.0;
   out_5068292044818270949[27] = 0.0;
   out_5068292044818270949[28] = 0.0;
   out_5068292044818270949[29] = 0.0;
   out_5068292044818270949[30] = 1.0;
   out_5068292044818270949[31] = 0.0;
   out_5068292044818270949[32] = 0.0;
   out_5068292044818270949[33] = 0.0;
   out_5068292044818270949[34] = 0.0;
   out_5068292044818270949[35] = 0.0;
   out_5068292044818270949[36] = 0.0;
   out_5068292044818270949[37] = 0.0;
   out_5068292044818270949[38] = 0.0;
   out_5068292044818270949[39] = 0.0;
   out_5068292044818270949[40] = 1.0;
   out_5068292044818270949[41] = 0.0;
   out_5068292044818270949[42] = 0.0;
   out_5068292044818270949[43] = 0.0;
   out_5068292044818270949[44] = 0.0;
   out_5068292044818270949[45] = 0.0;
   out_5068292044818270949[46] = 0.0;
   out_5068292044818270949[47] = 0.0;
   out_5068292044818270949[48] = 0.0;
   out_5068292044818270949[49] = 0.0;
   out_5068292044818270949[50] = 1.0;
   out_5068292044818270949[51] = 0.0;
   out_5068292044818270949[52] = 0.0;
   out_5068292044818270949[53] = 0.0;
   out_5068292044818270949[54] = 0.0;
   out_5068292044818270949[55] = 0.0;
   out_5068292044818270949[56] = 0.0;
   out_5068292044818270949[57] = 0.0;
   out_5068292044818270949[58] = 0.0;
   out_5068292044818270949[59] = 0.0;
   out_5068292044818270949[60] = 1.0;
   out_5068292044818270949[61] = 0.0;
   out_5068292044818270949[62] = 0.0;
   out_5068292044818270949[63] = 0.0;
   out_5068292044818270949[64] = 0.0;
   out_5068292044818270949[65] = 0.0;
   out_5068292044818270949[66] = 0.0;
   out_5068292044818270949[67] = 0.0;
   out_5068292044818270949[68] = 0.0;
   out_5068292044818270949[69] = 0.0;
   out_5068292044818270949[70] = 1.0;
   out_5068292044818270949[71] = 0.0;
   out_5068292044818270949[72] = 0.0;
   out_5068292044818270949[73] = 0.0;
   out_5068292044818270949[74] = 0.0;
   out_5068292044818270949[75] = 0.0;
   out_5068292044818270949[76] = 0.0;
   out_5068292044818270949[77] = 0.0;
   out_5068292044818270949[78] = 0.0;
   out_5068292044818270949[79] = 0.0;
   out_5068292044818270949[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_458421514566064662) {
   out_458421514566064662[0] = state[0];
   out_458421514566064662[1] = state[1];
   out_458421514566064662[2] = state[2];
   out_458421514566064662[3] = state[3];
   out_458421514566064662[4] = state[4];
   out_458421514566064662[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_458421514566064662[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_458421514566064662[7] = state[7];
   out_458421514566064662[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2278626240045202058) {
   out_2278626240045202058[0] = 1;
   out_2278626240045202058[1] = 0;
   out_2278626240045202058[2] = 0;
   out_2278626240045202058[3] = 0;
   out_2278626240045202058[4] = 0;
   out_2278626240045202058[5] = 0;
   out_2278626240045202058[6] = 0;
   out_2278626240045202058[7] = 0;
   out_2278626240045202058[8] = 0;
   out_2278626240045202058[9] = 0;
   out_2278626240045202058[10] = 1;
   out_2278626240045202058[11] = 0;
   out_2278626240045202058[12] = 0;
   out_2278626240045202058[13] = 0;
   out_2278626240045202058[14] = 0;
   out_2278626240045202058[15] = 0;
   out_2278626240045202058[16] = 0;
   out_2278626240045202058[17] = 0;
   out_2278626240045202058[18] = 0;
   out_2278626240045202058[19] = 0;
   out_2278626240045202058[20] = 1;
   out_2278626240045202058[21] = 0;
   out_2278626240045202058[22] = 0;
   out_2278626240045202058[23] = 0;
   out_2278626240045202058[24] = 0;
   out_2278626240045202058[25] = 0;
   out_2278626240045202058[26] = 0;
   out_2278626240045202058[27] = 0;
   out_2278626240045202058[28] = 0;
   out_2278626240045202058[29] = 0;
   out_2278626240045202058[30] = 1;
   out_2278626240045202058[31] = 0;
   out_2278626240045202058[32] = 0;
   out_2278626240045202058[33] = 0;
   out_2278626240045202058[34] = 0;
   out_2278626240045202058[35] = 0;
   out_2278626240045202058[36] = 0;
   out_2278626240045202058[37] = 0;
   out_2278626240045202058[38] = 0;
   out_2278626240045202058[39] = 0;
   out_2278626240045202058[40] = 1;
   out_2278626240045202058[41] = 0;
   out_2278626240045202058[42] = 0;
   out_2278626240045202058[43] = 0;
   out_2278626240045202058[44] = 0;
   out_2278626240045202058[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_2278626240045202058[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_2278626240045202058[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2278626240045202058[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2278626240045202058[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_2278626240045202058[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_2278626240045202058[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_2278626240045202058[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_2278626240045202058[53] = -9.8100000000000005*dt;
   out_2278626240045202058[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2278626240045202058[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2278626240045202058[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2278626240045202058[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2278626240045202058[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2278626240045202058[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2278626240045202058[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2278626240045202058[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2278626240045202058[62] = 0;
   out_2278626240045202058[63] = 0;
   out_2278626240045202058[64] = 0;
   out_2278626240045202058[65] = 0;
   out_2278626240045202058[66] = 0;
   out_2278626240045202058[67] = 0;
   out_2278626240045202058[68] = 0;
   out_2278626240045202058[69] = 0;
   out_2278626240045202058[70] = 1;
   out_2278626240045202058[71] = 0;
   out_2278626240045202058[72] = 0;
   out_2278626240045202058[73] = 0;
   out_2278626240045202058[74] = 0;
   out_2278626240045202058[75] = 0;
   out_2278626240045202058[76] = 0;
   out_2278626240045202058[77] = 0;
   out_2278626240045202058[78] = 0;
   out_2278626240045202058[79] = 0;
   out_2278626240045202058[80] = 1;
}
void h_25(double *state, double *unused, double *out_5335166774452207932) {
   out_5335166774452207932[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4185263802979043430) {
   out_4185263802979043430[0] = 0;
   out_4185263802979043430[1] = 0;
   out_4185263802979043430[2] = 0;
   out_4185263802979043430[3] = 0;
   out_4185263802979043430[4] = 0;
   out_4185263802979043430[5] = 0;
   out_4185263802979043430[6] = 1;
   out_4185263802979043430[7] = 0;
   out_4185263802979043430[8] = 0;
}
void h_24(double *state, double *unused, double *out_5294939379846732942) {
   out_5294939379846732942[0] = state[4];
   out_5294939379846732942[1] = state[5];
}
void H_24(double *state, double *unused, double *out_635057701676944833) {
   out_635057701676944833[0] = 0;
   out_635057701676944833[1] = 0;
   out_635057701676944833[2] = 0;
   out_635057701676944833[3] = 0;
   out_635057701676944833[4] = 1;
   out_635057701676944833[5] = 0;
   out_635057701676944833[6] = 0;
   out_635057701676944833[7] = 0;
   out_635057701676944833[8] = 0;
   out_635057701676944833[9] = 0;
   out_635057701676944833[10] = 0;
   out_635057701676944833[11] = 0;
   out_635057701676944833[12] = 0;
   out_635057701676944833[13] = 0;
   out_635057701676944833[14] = 1;
   out_635057701676944833[15] = 0;
   out_635057701676944833[16] = 0;
   out_635057701676944833[17] = 0;
}
void h_30(double *state, double *unused, double *out_5059972712167702043) {
   out_5059972712167702043[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4055924855835803360) {
   out_4055924855835803360[0] = 0;
   out_4055924855835803360[1] = 0;
   out_4055924855835803360[2] = 0;
   out_4055924855835803360[3] = 0;
   out_4055924855835803360[4] = 1;
   out_4055924855835803360[5] = 0;
   out_4055924855835803360[6] = 0;
   out_4055924855835803360[7] = 0;
   out_4055924855835803360[8] = 0;
}
void h_26(double *state, double *unused, double *out_4614302667231348906) {
   out_4614302667231348906[0] = state[7];
}
void H_26(double *state, double *unused, double *out_443760484104987206) {
   out_443760484104987206[0] = 0;
   out_443760484104987206[1] = 0;
   out_443760484104987206[2] = 0;
   out_443760484104987206[3] = 0;
   out_443760484104987206[4] = 0;
   out_443760484104987206[5] = 0;
   out_443760484104987206[6] = 0;
   out_443760484104987206[7] = 1;
   out_443760484104987206[8] = 0;
}
void h_27(double *state, double *unused, double *out_333493506791362287) {
   out_333493506791362287[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1881161544035378449) {
   out_1881161544035378449[0] = 0;
   out_1881161544035378449[1] = 0;
   out_1881161544035378449[2] = 0;
   out_1881161544035378449[3] = 1;
   out_1881161544035378449[4] = 0;
   out_1881161544035378449[5] = 0;
   out_1881161544035378449[6] = 0;
   out_1881161544035378449[7] = 0;
   out_1881161544035378449[8] = 0;
}
void h_29(double *state, double *unused, double *out_58299444506856398) {
   out_58299444506856398[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4566156200150195544) {
   out_4566156200150195544[0] = 0;
   out_4566156200150195544[1] = 1;
   out_4566156200150195544[2] = 0;
   out_4566156200150195544[3] = 0;
   out_4566156200150195544[4] = 0;
   out_4566156200150195544[5] = 0;
   out_4566156200150195544[6] = 0;
   out_4566156200150195544[7] = 0;
   out_4566156200150195544[8] = 0;
}
void h_28(double *state, double *unused, double *out_5769025928941832103) {
   out_5769025928941832103[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2131429088731153667) {
   out_2131429088731153667[0] = 1;
   out_2131429088731153667[1] = 0;
   out_2131429088731153667[2] = 0;
   out_2131429088731153667[3] = 0;
   out_2131429088731153667[4] = 0;
   out_2131429088731153667[5] = 0;
   out_2131429088731153667[6] = 0;
   out_2131429088731153667[7] = 0;
   out_2131429088731153667[8] = 0;
}
void h_31(double *state, double *unused, double *out_1236863476172836068) {
   out_1236863476172836068[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4215909764856003858) {
   out_4215909764856003858[0] = 0;
   out_4215909764856003858[1] = 0;
   out_4215909764856003858[2] = 0;
   out_4215909764856003858[3] = 0;
   out_4215909764856003858[4] = 0;
   out_4215909764856003858[5] = 0;
   out_4215909764856003858[6] = 0;
   out_4215909764856003858[7] = 0;
   out_4215909764856003858[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_1455805802511580723) {
  err_fun(nom_x, delta_x, out_1455805802511580723);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1507331338890953354) {
  inv_err_fun(nom_x, true_x, out_1507331338890953354);
}
void car_H_mod_fun(double *state, double *out_5068292044818270949) {
  H_mod_fun(state, out_5068292044818270949);
}
void car_f_fun(double *state, double dt, double *out_458421514566064662) {
  f_fun(state,  dt, out_458421514566064662);
}
void car_F_fun(double *state, double dt, double *out_2278626240045202058) {
  F_fun(state,  dt, out_2278626240045202058);
}
void car_h_25(double *state, double *unused, double *out_5335166774452207932) {
  h_25(state, unused, out_5335166774452207932);
}
void car_H_25(double *state, double *unused, double *out_4185263802979043430) {
  H_25(state, unused, out_4185263802979043430);
}
void car_h_24(double *state, double *unused, double *out_5294939379846732942) {
  h_24(state, unused, out_5294939379846732942);
}
void car_H_24(double *state, double *unused, double *out_635057701676944833) {
  H_24(state, unused, out_635057701676944833);
}
void car_h_30(double *state, double *unused, double *out_5059972712167702043) {
  h_30(state, unused, out_5059972712167702043);
}
void car_H_30(double *state, double *unused, double *out_4055924855835803360) {
  H_30(state, unused, out_4055924855835803360);
}
void car_h_26(double *state, double *unused, double *out_4614302667231348906) {
  h_26(state, unused, out_4614302667231348906);
}
void car_H_26(double *state, double *unused, double *out_443760484104987206) {
  H_26(state, unused, out_443760484104987206);
}
void car_h_27(double *state, double *unused, double *out_333493506791362287) {
  h_27(state, unused, out_333493506791362287);
}
void car_H_27(double *state, double *unused, double *out_1881161544035378449) {
  H_27(state, unused, out_1881161544035378449);
}
void car_h_29(double *state, double *unused, double *out_58299444506856398) {
  h_29(state, unused, out_58299444506856398);
}
void car_H_29(double *state, double *unused, double *out_4566156200150195544) {
  H_29(state, unused, out_4566156200150195544);
}
void car_h_28(double *state, double *unused, double *out_5769025928941832103) {
  h_28(state, unused, out_5769025928941832103);
}
void car_H_28(double *state, double *unused, double *out_2131429088731153667) {
  H_28(state, unused, out_2131429088731153667);
}
void car_h_31(double *state, double *unused, double *out_1236863476172836068) {
  h_31(state, unused, out_1236863476172836068);
}
void car_H_31(double *state, double *unused, double *out_4215909764856003858) {
  H_31(state, unused, out_4215909764856003858);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
