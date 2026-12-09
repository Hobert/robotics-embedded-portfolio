#include "PID.h"                    // 包含头文件

// 限制浮点数绝对值宏 (一行注释)
#define ABS_LIMIT(val, lim) (((val) > (lim)) ? (lim) : (((val) < -(lim)) ? -(lim) : (val))) // 将val限制在[-lim, lim]区间内


extern pid_value_struct angular_speed_cycle;
extern pid_value_struct angular_cycle;
extern pid_value_struct speed_cycle;
void Akebi_pid_init(void)
{

    angular_speed_cycle.p_gain = 1.0f;         // 或自定义Kp
    angular_speed_cycle.i_gain = 0.0f;         // 或自定义Ki
    angular_speed_cycle.d_gain = 0.0f;         // 或自定义Kd
    angular_speed_cycle.i_max = 0.0f;       // 或自定义积分限幅
    angular_speed_cycle.out_max = 10000.0f;   // 或自定义输出限幅
    angular_speed_cycle.integral = 0.0f;                 // 积分初值清零
    angular_speed_cycle.last_error = 0.0f;               // 上次误差初值清零
    angular_speed_cycle.output = 0.0f;                   // 输出初值清零

    angular_cycle.p_gain = 10.0f;         // 或自定义Kp
    angular_cycle.i_gain = 0.0f;         // 或自定义Ki
    angular_cycle.d_gain = 0.0f;         // 或自定义Kd
    angular_cycle.i_max = 0.0f;       // 或自定义积分限幅
    angular_cycle.out_max = 10000.0f;   // 或自定义输出限幅
    angular_cycle.integral = 0.0f;                 // 积分初值清零
    angular_cycle.last_error = 0.0f;               // 上次误差初值清零
    angular_cycle.output = 0.0f;                   // 输出初值清零


    speed_cycle.p_gain = 5.0f;         // 或自定义Kp
    speed_cycle.i_gain = 0.0f;         // 或自定义Ki
    speed_cycle.d_gain = 0.0f;         // 或自定义Kd
    speed_cycle.i_max = 0.0f;       // 或自定义积分限幅
    speed_cycle.out_max = 10000.0f;   // 或自定义输出限幅
    speed_cycle.integral = 0.0f;                 // 积分初值清零
    speed_cycle.last_error = 0.0f;               // 上次误差初值清零
    speed_cycle.output = 0.0f;                   // 输出初值清零

}


// 位置式PID计算实现 (一行注释)
void pid_calculate(pid_value_struct *pid, float target, float actual) {
    float error = target - actual;                                  // 计算当前误差 e(k)
    pid->integral += error * pid->i_gain;                           // 计算积分项 integral += Ki * e(k)
    pid->integral = ABS_LIMIT(pid->integral, pid->i_max);           // 积分限幅
    float derivative = error - pid->last_error;                     // 计算微分项 e(k) - e(k-1)
    // integral already includes the integral gain.
    pid->output = error * pid->p_gain + pid->integral + derivative * pid->d_gain;
    pid->output = ABS_LIMIT(pid->output, pid->out_max);             // 输出限幅
    pid->last_error = error;                                        // 更新上次误差 e(k-1) = e(k)
}                                                                   // 函数结束
