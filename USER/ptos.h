#ifndef PTOS_H
#define PTOS_H

#include <stddef.h>  /* 定义 NULL，供调用方跳过可选的调试输出。 */

/*
 * 经典 PTOS 位置外环。按位置环周期调用，返回 q 轴电流给定 iq_ref，单位 A。
 *
 * theta_ref      目标机械角度，单位 rad。
 * theta          实测机械角度，单位 rad。多圈定位时使用累计角度。
 * omega          实测机械角速度，单位 rad/s。正方向与机械角度一致。
 * 返回值直接接到 q 轴电流环。内部速度参考用于调试 PTOS。
 */
 
 
float classic_ptos_outer(float theta_ref, float theta, float omega);

#endif