#include "tool_Func.h"


/*!
  \brief 将角度值限制在0~360度
*/
float wrap_0_360 (float angle){

    while (angle >= 360.0f) {
        angle -= 360.0f;
    }

    while (angle < 0.0f) {
        angle += 360.0f;
    }

    return angle;
}


/*!
  \brief 将角度误差值限制在正负180度内
*/
float wrap_lm180(float angle){

	 while (angle > 180.0f) {
        angle -= 360.0f;
    }

    while (angle < -180.0f) {
        angle += 360.0f;
    }

    return angle;
}
