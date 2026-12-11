#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

namespace Odrive {

// ODrive v3.6, firmware 0.5.x - axis.controller.config.control_mode
enum class Control_mode : uint32_t {
  VOLTAGE_CONTROL = 0,
  TORQUE_CONTROL = 1,
  VELOCITY_CONTROL = 2,
  POSITION_CONTROL = 3,
};

// ODrive v3.6, firmware 0.5.x - axis.controller.config.input_mode
enum class Input_mode : uint32_t {
  INACTIVE = 0,
  PASSTHROUGH = 1,
  VEL_RAMP = 2,
  POS_FILTER = 3,
  MIX_CHANNELS = 4,
  TRAP_TRAJ = 5,
  TORQUE_RAMP = 6,
  MIRROR = 7,
  TUNING = 8,
};

enum class Axis_state : uint32_t {
  UNDEFINED = 0,
  IDLE = 1,
  STARTUP_SEQUENCE = 2,
  FULL_CALIBRATION_SEQUENCE = 3,
  MOTOR_CALIBRATION = 4,
  ENCODER_INDEX_SEARCH = 6,
  ENCODER_OFFSET_CALIBRATION = 7,
  CLOSED_LOOP_CONTROL = 8,
  LOCKIN_SPIN = 9,
  ENCODER_DIR_FIND = 10,
  HOMING = 11,
  ENCODER_HALL_POLARITY_CALIBRATION = 12,
  ENCODER_HALL_PHASE_CALIBRATION = 13,
};

// ODrive v3.6, firmware 0.5.x - axis.error (bit flags)
enum class Axis_error : uint32_t {
  NO_ERROR = 0x00000000,
  INVALID_STATE = 0x00000001,
  MOTOR_FAILED = 0x00000040,
  SENSORLESS_ESTIMATOR_FAILED = 0x00000080,
  ENCODER_FAILED = 0x00000100,
  CONTROLLER_FAILED = 0x00000200,
  WATCHDOG_TIMER_EXPIRED = 0x00000800,
  MIN_ENDSTOP_PRESSED = 0x00001000,
  MAX_ENDSTOP_PRESSED = 0x00002000,
  ESTOP_REQUESTED = 0x00004000,
  HOMING_WITHOUT_ENDSTOP = 0x00020000,
  OVER_TEMP = 0x00040000,
  UNKNOWN_POSITION = 0x00080000,
};

// ODrive v3.6, firmware 0.5.x - axis.motor.error (bit flags, 64-bit)
enum class Motor_error : uint64_t {
  NO_ERROR = 0x000000000,
  PHASE_RESISTANCE_OUT_OF_RANGE = 0x000000001,
  PHASE_INDUCTANCE_OUT_OF_RANGE = 0x000000002,
  DRV_FAULT = 0x000000008,
  CONTROL_DEADLINE_MISSED = 0x000000010,
  MODULATION_MAGNITUDE = 0x000000080,
  CURRENT_SENSE_SATURATION = 0x000000400,
  CURRENT_LIMIT_VIOLATION = 0x000001000,
  MODULATION_IS_NAN = 0x000010000,
  MOTOR_THERMISTOR_OVER_TEMP = 0x000020000,
  FET_THERMISTOR_OVER_TEMP = 0x000040000,
  TIMER_UPDATE_MISSED = 0x000080000,
  CURRENT_MEASUREMENT_UNAVAILABLE = 0x000100000,
  CONTROLLER_FAILED = 0x000200000,
  I_BUS_OUT_OF_RANGE = 0x000400000,
  BRAKE_RESISTOR_DISARMED = 0x000800000,
  SYSTEM_LEVEL = 0x001000000,
  BAD_TIMING = 0x002000000,
  UNKNOWN_PHASE_ESTIMATE = 0x004000000,
  UNKNOWN_PHASE_VEL = 0x008000000,
  UNKNOWN_TORQUE = 0x010000000,
  UNKNOWN_CURRENT_COMMAND = 0x020000000,
  UNKNOWN_CURRENT_MEASUREMENT = 0x040000000,
  UNKNOWN_VBUS_VOLTAGE = 0x080000000,
  UNKNOWN_VOLTAGE_COMMAND = 0x100000000,
  UNKNOWN_GAINS = 0x200000000,
  CONTROLLER_INITIALIZING = 0x400000000,
  UNBALANCED_PHASES = 0x800000000,
};

// ODrive v3.6, firmware 0.5.x - axis.encoder.error (bit flags)
enum class Encoder_error : uint32_t {
  NO_ERROR = 0x00000000,
  UNSTABLE_GAIN = 0x00000001,
  CPR_POLEPAIRS_MISMATCH = 0x00000002,
  NO_RESPONSE = 0x00000004,
  UNSUPPORTED_ENCODER_MODE = 0x00000008,
  ILLEGAL_HALL_STATE = 0x00000010,
  INDEX_NOT_FOUND_YET = 0x00000020,
  ABS_SPI_TIMEOUT = 0x00000040,
  ABS_SPI_COM_FAIL = 0x00000080,
  ABS_SPI_NOT_READY = 0x00000100,
  HALL_NOT_CALIBRATED_YET = 0x00000200,
};

// ODrive v3.6, firmware 0.5.x - axis.controller.error (bit flags)
enum class Controller_error : uint32_t {
  NO_ERROR = 0x00000000,
  OVERSPEED = 0x00000001,
  INVALID_INPUT_MODE = 0x00000002,
  UNSTABLE_GAIN = 0x00000004,
  INVALID_MIRROR_AXIS = 0x00000008,
  INVALID_LOAD_ENCODER = 0x00000010,
  INVALID_ESTIMATE = 0x00000020,
  INVALID_CIRCULAR_RANGE = 0x00000040,
  SPINOUT_DETECTED = 0x00000080,
};

// ODrive v3.6, firmware 0.5.x - odrv.error (system level, bit flags)
enum class Error : uint32_t {
  NO_ERROR = 0x00000000,
  CONTROL_ITERATION_MISSED = 0x00000001,
  DC_BUS_UNDER_VOLTAGE = 0x00000002,
  DC_BUS_OVER_VOLTAGE = 0x00000004,
  DC_BUS_OVER_REGEN_CURRENT = 0x00000008,
  DC_BUS_OVER_CURRENT = 0x00000010,
  BRAKE_DEADTIME_VIOLATION = 0x00000020,
  BRAKE_DUTY_CYCLE_NAN = 0x00000040,
  INVALID_BRAKE_RESISTANCE = 0x00000080,
};


using Error_state = std::pair<Axis_error, std::string>;

struct Error_states {
  Error_state NoError{Axis_error::NO_ERROR, "NO_ERROR"};
  Error_state InvalidState{Axis_error::INVALID_STATE, "INVALID_STATE"};
  Error_state MotorFailed{Axis_error::MOTOR_FAILED, "MOTOR_FAILED"};
  Error_state SensorlessEstimatorFailed{
      Axis_error::SENSORLESS_ESTIMATOR_FAILED, "SENSORLESS_ESTIMATOR_FAILED"};
  Error_state EncoderFailed{Axis_error::ENCODER_FAILED,
                                   "ENCODER_FAILED"};
  Error_state ControllerFailed{Axis_error::CONTROLLER_FAILED,
                                      "CONTROLLER_FAILED"};
  Error_state WatchdogTimerExpired{Axis_error::WATCHDOG_TIMER_EXPIRED,
                                          "WATCHDOG_TIMER_EXPIRED"};
  Error_state MinEndstopPressed{Axis_error::MIN_ENDSTOP_PRESSED,
                                       "MIN_ENDSTOP_PRESSED"};
  Error_state MaxEndstopPressed{Axis_error::MAX_ENDSTOP_PRESSED,
                                       "MAX_ENDSTOP_PRESSED"};
  Error_state EstopRequested{Axis_error::ESTOP_REQUESTED,
                                    "ESTOP_REQUESTED"};
  Error_state HomingWithoutEndstop{Axis_error::HOMING_WITHOUT_ENDSTOP,
                                          "HOMING_WITHOUT_ENDSTOP"};
  Error_state OverTemp{Axis_error::OVER_TEMP, "OVER_TEMP"};
  Error_state UnknownPosition{Axis_error::UNKNOWN_POSITION,
                                     "UNKNOWN_POSITION"};
};

class Node {
private:
  Axis_state axis_state{};
  Axis_error axis_error{};
  Error_state error_state{};

  float EncoderEstimate;
  uint64_t timeout;
  static constexpr const uint64_t TIMEOUT_THRESHOLD{2};
  float position;
  float steer_angle;

public: 
  Node();
  void set_controller_mode();
  double calculate_displacement(double desired_steer_angle);
  void fast_startup();
  void startup_procedure();
  void set_trap_traj_limits();
  void set_input_pos(float position);
  void set_state(Axis_state state);
  bool check_for_timeout();
  void clean_error();
};

};
