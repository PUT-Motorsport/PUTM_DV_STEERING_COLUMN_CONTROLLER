#include "odrive.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <ostream>
#include <thread>
#include "../../PUTM_VP_CAN_LIBRARY_RAII/include/can_tx.hpp"

PUTM_CAN::CanTx can_tx("can0");

using namespace std::chrono_literals;

using namespace Odrive;

constexpr float MaxSteeringAngle = 19.5;
constexpr float MaxTravelAngle = MaxSteeringAngle * 2;

constexpr float OdriveLeftboundaries = -2.1;
constexpr float OdriveRightboundaries = 2.3;

constexpr float OdriveMaxTravelAngle =
    ((-OdriveLeftboundaries) + OdriveRightboundaries) * 360;
constexpr float AngleRatio = OdriveMaxTravelAngle / MaxTravelAngle;
constexpr float DisAngleRation = MaxTravelAngle / OdriveMaxTravelAngle;

// void Node::SteeringAngleCallback(const std_msgs::Float64::ConstPtr& angle)
// {
//     if(sem1.State == Communication::semafora::AS_MODE)
//     {
//         Position = angle->data;
//     }
// }

// void Node::OdriveHeartbeatCallback(const putm_dv_can_to_ros::Node::ConstPtr& OdriveData)
// {
//     OdriveSimpleAxisError  = (Odrive_Axis_Errors)OdriveData->odriveAxisError;
//     OdriveAxisState  = (Odrive_axis_state)OdriveData->odriveAxisState;
//     EncoderEstimate  = OdriveData->encoderEstimation;

//     putm_dv_can_to_ros::Odrive odriveRepublishData = *(OdriveData);
//     odriveRepublishData.steerAngle = DiscalculateDisplacement(OdriveData->encoderEstimation);
//     timeout = ros::Time::now().toSec();
// }

void Node::set_input_pos(float desiredSteerAngle)
{   
    PUTM_CAN::Odrive_Set_Input_Position pos;   
    pos.Input_Pos = calculate_displacement(desiredSteerAngle);
    pos.Torque_FF = 0;
    pos.Vel_FF = 0;
    try{
    can_tx.transmit(pos);
    }
    catch(std::runtime_error err)
    {
        std::cout << err.what() << '\n';
    }
    //Send frame
}
void Node::startup_procedure()
{
    std::cout << "Startup" << std::endl;
    clean_error();
    std::this_thread::sleep_for(2000ms);
    set_state(Axis_state::FULL_CALIBRATION_SEQUENCE);
    std::this_thread::sleep_for(20000ms);
    set_state(Axis_state::CLOSED_LOOP_CONTROL);
    std::this_thread::sleep_for(5000ms);
    set_controller_mode();
    set_trap_traj_limits();
    // int clpTrials = 10;
    // while(axis_state != Axis_state::CLOSED_LOOP_CONTROL)
    // {
    //     clpTrials--;
    //     if(clpTrials == 0)
    //     {
    //         std::cout << "Calibration failed";
    //         can_tx.transmit_rtr<PUTM_CAN::Odrive_Get_Controller_Error>();
    //         can_tx.transmit_rtr<PUTM_CAN::Odrive_Get_Encoder_Error>();
    //         can_tx.transmit_rtr<PUTM_CAN::Odrive_Get_Motor_Error>();
    //         break;
    //     }
    // }
    // state = Odrive_axis_state::JOY_MODE;
}
void Node::fast_startup()
{
    set_state(Axis_state::ENCODER_INDEX_SEARCH);
    set_state(Axis_state::CLOSED_LOOP_CONTROL);
    set_controller_mode();
    set_input_pos(0);
}

void Node::clean_error()
{
    PUTM_CAN::Odrive_Clear_Errors errors{};
    can_tx.transmit(errors);
}

void Node::set_controller_mode()
{
    PUTM_CAN::Odrive_Set_Controller_Mode odrivecntrl {
        .Control_Mode = static_cast<uint32_t>(Control_mode::POSITION_CONTROL),
        .Input_Mode = static_cast<uint32_t>(Input_mode::TRAP_TRAJ)
    };
    can_tx.transmit(odrivecntrl);
    
}
void Node::set_state(Axis_state state)
{
    PUTM_CAN::Odrive_Set_Axis_State set_state
    {
        .Axis_Requested_State = (uint32_t)(state)
    };
    can_tx.transmit(set_state);
    //Send frame
}
void Node::set_trap_traj_limits()
{
    PUTM_CAN::Odrive_Set_Traj_Vel_Limit    tarjVelLimit = {
        .Traj_Vel_Limit = 150
    };
    PUTM_CAN::Odrive_Set_Traj_Accel_Limits trajAccelDecelLimits = {
        .Traj_Accel_Limit = 50,
        .Traj_Decel_Limit = 50
    };
    can_tx.transmit(tarjVelLimit);
    can_tx.transmit(trajAccelDecelLimits);
}

double Node::calculate_displacement(float desired_steer_angle) {
  desired_steer_angle =
      std::clamp(desired_steer_angle, -MaxSteeringAngle, MaxSteeringAngle);
  // std::cout << "Desired steer angle = " << desired_steer_angle << '\n';
  float calculatedPosition = desired_steer_angle * AngleRatio;
  // std::cout << "Calculated Position = " << calculatedPosition/360 << '\n';
  return (calculatedPosition / 360);
}

bool Node::check_for_timeout(){
    // ros::Time Ntimeout = ros::Time::now();
    // if(Ntimeout.toSec() - timeout > timeoutThreshold)
    // {
    //     return false;
    // }
    return true;
}

Node::Node() {
    // while ((axis_state != Axis_state::IDLE) &&
    //        (axis_state != Axis_state::CLOSED_LOOP_CONTROL)) {
    //   std::cout << "Odrive is not Online";
    // }
    // std::cout << "Odrive Online";
    // if (axis_state != Axis_state::CLOSED_LOOP_CONTROL) {
    //   startup_procedure();
    // }
    // std::cout << "Odrive Calibrated and ready";
  }