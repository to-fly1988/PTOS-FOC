#include "ptos.h"
#include <math.h>

float classic_ptos_outer(float theta_ref, float theta, float omega)
{
    /* 参数与 MATLAB 原程序一致。转矩系数对应幅值不变 Park 变换。 */
    const float torquePerAmp = 3.611e-3f;    /* q 轴电流产生的转矩，N·m/A */
    const float inertia = 3.27e-8f;          /* 转子和负载的总惯量，kg·m² */
    const float maxCurrent = 1.099f;        /* q 轴电流给定的幅值上限，A */
    const float alpha = 0.99f;               /* 制动加速度折减系数，0 < alpha < 1 */
    const float naturalFrequency = 350.0f; /* 理想近端模型的自然频率，rad/s */

    /* 计算每安培产生的角加速度、近端增益以及两段曲线的误差分界。 */
    const float accelerationPerAmp = torquePerAmp / inertia;
    const float kp = naturalFrequency * naturalFrequency / accelerationPerAmp;
    const float kv = sqrtf(2.0f * kp / (alpha * accelerationPerAmp));
    const float linearError = maxCurrent / kp;

    /* 连续机械角度直接相减，保留点对点运动的方向和多圈距离。 */
    const float positionError = theta_ref - theta;
    const float distance = fabsf(positionError);
    float omega_ref;
    float iqCommand;
    float iq_ref;
    int mode;

    if (distance <= linearError) {
        /* 近端为直线。代入后得到 iqCommand = kp * positionError - kv * omega。 */
        omega_ref = (kp / kv) * positionError;
        mode = 0;
    } else {
        /* 远端按误差幅值计算制动速度曲线，再减去速度偏置。 */
        const float brakeSpeed =
            sqrtf(2.0f * alpha * accelerationPerAmp * maxCurrent * distance);

        /* 速度偏置使近端和远端曲线在分界处的值与斜率连续。 */
        omega_ref = brakeSpeed - maxCurrent / kv;

        /* 恢复位置误差的符号，负误差对应反向运动的速度参考。 */
        if (positionError < 0.0f) {
            omega_ref = -omega_ref;
        }
        mode = 2;
    }

    /* 用内部速度参考和实测速度的差值计算电流，再执行对称限幅。 */
    iqCommand = kv * (omega_ref - omega);
    if (iqCommand > maxCurrent) {
        iq_ref = maxCurrent;
    } else if (iqCommand < -maxCurrent) {
        iq_ref = -maxCurrent;
    } else {
        iq_ref = iqCommand;
    }

    return iq_ref;
}