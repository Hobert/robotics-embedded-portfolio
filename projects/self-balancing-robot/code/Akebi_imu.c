/*

 * Akebi_imu.c

 *

 *  Created on: 2025年2月12日

 *      Author: Akebi

 */



#include "Akebi_imu.h"



float dt = 0.01f;  // 假设时间增量为 10ms





float Akebi_roll ,Akebi_pitch,Akebi_yaw = 0.00f;



int16 Encoder_Left,Encoder_Right = 0;





void Akebi_imu_init(void)

{



        while(1)

        {

           if(imu660ra_init())

               printf("\r\n IMU660RA init error.");                                 // IMU660RA 初始化失败

           else

               break;

        }



}



void Akebi_imu_Pose_solve_proc(void)

{

//    printf("\r\n IMU660RA acc data:  x=%5d, y=%5d, z=%5d\r\n", imu660ra_acc_x,  imu660ra_acc_y,  imu660ra_acc_z);

//    printf("\r\n IMU660RA gyro data: x=%5d, y=%5d, z=%5d\r\n", imu660ra_gyro_x, imu660ra_gyro_y, imu660ra_gyro_z);





    // 转换加速度数据单位：mg -> g

    Axis3f acc = {

            imu660ra_acc_x / 1000.0f,  // 加速度 x，单位：g

            imu660ra_acc_y / 1000.0f,  // 加速度 y，单位：g

            imu660ra_acc_z / 1000.0f   // 加速度 z，单位：g

        };





    // 转换角速度数据单位：°/s -> rad/s

        Axis3f gyro = {

            (imu660ra_gyro_x - offset_x) * DEG2RAD,  // 角速度 x，单位：rad/s

            (imu660ra_gyro_y - offset_y) * DEG2RAD,  // 角速度 y，单位：rad/s

            (imu660ra_gyro_z - offset_z) * DEG2RAD   // 角速度 z，单位：rad/s

        };



        // 更新 IMU 数据，解算物体的姿态

            imuUpdate(acc, gyro, dt);



//            // 你可以在这里输出四元数或旋转矩阵等结果

//            // 打印四元数（q0, q1, q2, q3）

//            printf("q0: %f, q1: %f, q2: %f, q3: %f\n", q0, q1, q2, q3);

//

//            // 打印旋转矩阵（rMat[3][3]）

//            printf("rMat:\n");

//            for (int i = 0; i < 3; i++) {

//                for (int j = 0; j < 3; j++) {

//                    printf("%f ", rMat[i][j]);

//                }

//                printf("\n");

//            }

            EulerAngles angles = calculateEulerAngles();





            angles = calculateEulerAnglesWithKalman(angles);//卡尔曼lvbo



//            Akebi_roll = angles.roll*100;

//            Akebi_pitch = angles.pitch*100;

//            Akebi_yaw = angles.yaw*100;

//

            Akebi_roll = angles.roll*100;

            Akebi_pitch = angles.pitch*100;

            Akebi_yaw = angles.yaw*100;



//            //2.将数据压入闭环控制中，计算出控制输出量。

//            int16 PWM_out;

//            Vertical_out=Vertical(Med_Angle,Akebi_roll,imu660ra_gyro_x);               //直立环

//            Velocity_out=Velocity(Encoder_Left,Encoder_Right);  //速度环

//            Turn_out=Turn(imu660ra_gyro_z,target_turn);                                                               //转向环

//

//            PWM_out=Vertical_out-Vertical_Kp*Velocity_out;//最终输出

//

//            //3.把控制输出量加载到电机上，完成最终的的控制。

//            MOTO1=PWM_out-Turn_out;//左电机

//            MOTO2=PWM_out+Turn_out;//右电机

//            Akebi_Limit(&MOTO1,&MOTO2);//PWM限幅

//            Akebi_Load(MOTO1,MOTO2);//加载到电机上。





            // 打印欧拉角（Roll, Pitch, Yaw）

//            printf("Roll: %.2f, Pitch: %.2f, Yaw: %.2f\n", angles.roll*100, angles.pitch*100, angles.yaw*100);



}
