#ifndef PID_H

#define PID_H                       // 防止头文件重复包含





// PID状态与参数结构体定义 (一行注释)

typedef struct {

    float p_gain;                   // 比例增益 (Kp) (对应分析中的 p_value_pro)

    float i_gain;                   // 积分增益 (Ki) (对应分析中的 i_value_pro)

    float d_gain;                   // 微分增益 (Kd) (对应分析中的 d_value)

    float i_max;                    // 积分项最大绝对值 (对应分析中的 i_value_max)

    float out_max;                  // 输出最大绝对值 (对应分析中的 out_max)

    float integral;                 // 积分累加值 (对应分析中的 i_value)

    float last_error;               // 上一次的误差 (对应分析中的 p_value_last)

    float output;                   // PID计算输出值 (对应分析中的 p_value)

} pid_value_struct;                 // 结构体类型名称 (统一命名风格)





void Akebi_pid_init(void);

void pid_calculate(pid_value_struct *pid, float target, float actual);



#endif // PID_H
