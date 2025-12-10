/*
 * predict.h
 *
 *  Created on: Jun 6, 2025
 *      Author: whddn
 */

#ifndef INC_PREDICT_H_
#define INC_PREDICT_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// 속도 예측 함수
float predict_next_velocity(float v0, float slope_deg, float Cd, float Crr, float k1, float k2, float dt);

void select_params(float slope, float *Cd, float *Crr, float *k1, float *k2);
// 관성주행 시간 예측 함수
//float simulate_inertial_stop(float v0, float slope_deg, float Cd, float Crr, float k1, float k2, float dt, float threshold);
float simulate_until_threshold(
    uint16_t init_speed,
    //float Cd,
    //float Crr,
    uint16_t *out_total_distance
);

extern const float utm_east[];
extern const float utm_north[];
extern const float elevation[];
extern const float slope_deg[];
extern const int path_length;

#ifdef __cplusplus
}
#endif

#endif /* INC_PREDICT_H_ */
