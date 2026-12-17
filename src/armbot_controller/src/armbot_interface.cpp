#include "armbot_controller/armbot_interface.hpp"

#include <chrono>
#include <cmath>
#include <stdexcept>

#include <hardware_interface/types/hardware_interface_type_values.hpp>
#include <pluginlib/class_list_macros.hpp>

namespace armbot_controller
{

namespace
{
rclcpp::Logger logger()
{
  return rclcpp::get_logger("ArmbotInterface");
}

// Reads an optional "a,b,c,d,e,f" hardware parameter, one value per servo.
bool loadList(
  const hardware_interface::HardwareInfo & info, const std::string & name,
  const std::array<double, kNumServos> & defaults, std::array<double, kNumServos> & out)
{
  out = defaults;
  const auto it = info.hardware_parameters.find(name);
  if (it == info.hardware_parameters.end()) {
    return true;
  }
  std::vector<double> values;
  if (!parseList(it->second, kNumServos, values)) {
    RCLCPP_FATAL_STREAM(
      logger(), "Parameter '" << name << "' must be " << kNumServos
                              << " comma separated numbers, got '" << it->second << "'");
    return false;
  }
  std::copy(values.begin(), values.end(), out.begin());
  return true;
}
}  // namespace

ArmbotInterface::ArmbotInterface()
: baud_(LibSerial::BaudRate::BAUD_115200)
{
  last_sent_.fill(0);
}

ArmbotInterface::~ArmbotInterface()
{
  if (arduino_.IsOpen()) {
    try {
      arduino_.Close();
    } catch (...) {
      RCLCPP_ERROR_STREAM(logger(), "Could not close port " << port_);
    }
  }
}

CallbackReturn ArmbotInterface::on_init(const hardware_interface::HardwareInfo & hardware_info)
{
  const CallbackReturn result = hardware_interface::SystemInterface::on_init(hardware_info);
  if (result != CallbackReturn::SUCCESS) {
    return result;
  }

  // ---- serial port -------------------------------------------------------------------
  const auto port_it = info_.hardware_parameters.find("port");
  if (port_it == info_.hardware_parameters.end()) {
    RCLCPP_FATAL(logger(), "No 'port' parameter provided (e.g. /dev/ttyACM0). Aborting");
    return CallbackReturn::FAILURE;
  }
  port_ = port_it->second;

  const auto baud_it = info_.hardware_parameters.find("baud");
  const std::string baud = baud_it == info_.hardware_parameters.end() ? "115200" : baud_it->second;
  if (baud == "9600") {
    baud_ = LibSerial::BaudRate::BAUD_9600;
  } else if (baud == "57600") {
    baud_ = LibSerial::BaudRate::BAUD_57600;
  } else if (baud == "115200") {
    baud_ = LibSerial::BaudRate::BAUD_115200;
  } else {
    RCLCPP_FATAL_STREAM(logger(), "Unsupported baud rate '" << baud << "' (use 9600, 57600 or 115200)");
    return CallbackReturn::FAILURE;
  }

  // ---- joints: all six must be present, with a position command interface -------------
  servo_of_joint_.assign(info_.joints.size(), -1);
  std::array<bool, kNumServos> found{};
  for (std::size_t i = 0; i < info_.joints.size(); ++i) {
    const auto & joint = info_.joints[i];
    const int servo = servoIndexOfJoint(joint.name);
    if (servo < 0) {
      RCLCPP_FATAL_STREAM(logger(), "Unknown joint '" << joint.name << "' in ros2_control");
      return CallbackReturn::FAILURE;
    }
    if (joint.command_interfaces.size() != 1 ||
      joint.command_interfaces[0].name != hardware_interface::HW_IF_POSITION)
    {
      RCLCPP_FATAL_STREAM(logger(), "Joint '" << joint.name << "' needs exactly one position command interface");
      return CallbackReturn::FAILURE;
    }
    servo_of_joint_[i] = servo;
    found[servo] = true;
  }
  for (std::size_t s = 0; s < kNumServos; ++s) {
    if (!found[s]) {
      RCLCPP_FATAL_STREAM(logger(), "Joint '" << kJointNames[s] << "' is missing in ros2_control");
      return CallbackReturn::FAILURE;
    }
  }

  // ---- calibration (one value per servo, in the order of kJointNames) -----------------
  std::array<double, kNumServos> zero, direction, min_deg, max_deg;
  if (!loadList(info_, "servo_zero", {90, 90, 90, 90, 90, 0}, zero) ||
    !loadList(info_, "servo_direction", {1, 1, 1, 1, 1, 1}, direction) ||
    !loadList(info_, "servo_min", {0, 0, 0, 0, 0, 0}, min_deg) ||
    !loadList(info_, "servo_max", {180, 180, 180, 180, 180, 180}, max_deg))
  {
    return CallbackReturn::FAILURE;
  }
  for (std::size_t s = 0; s < kNumServos; ++s) {
    if (std::abs(direction[s]) != 1.0 || min_deg[s] >= max_deg[s] || min_deg[s] < 0 || max_deg[s] > 180) {
      RCLCPP_FATAL_STREAM(
        logger(), "Bad calibration for " << kJointNames[s]
                                         << ": direction must be 1 or -1 and 0 <= min < max <= 180");
      return CallbackReturn::FAILURE;
    }
    calibration_[s] = ServoCalibration{zero[s], direction[s], min_deg[s], max_deg[s]};
  }

  position_commands_.assign(info_.joints.size(), 0.0);
  position_states_.assign(info_.joints.size(), 0.0);
  return CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> ArmbotInterface::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> state_interfaces;
  for (std::size_t i = 0; i < info_.joints.size(); ++i) {
    state_interfaces.emplace_back(
      info_.joints[i].name, hardware_interface::HW_IF_POSITION, &position_states_[i]);
  }
  return state_interfaces;
}

std::vector<hardware_interface::CommandInterface> ArmbotInterface::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> command_interfaces;
  for (std::size_t i = 0; i < info_.joints.size(); ++i) {
    command_interfaces.emplace_back(
      info_.joints[i].name, hardware_interface::HW_IF_POSITION, &position_commands_[i]);
  }
  return command_interfaces;
}

std::array<int, kNumServos> ArmbotInterface::anglesFromCommands() const
{
  std::array<int, kNumServos> angles = last_sent_;      // keep the old angle if a command is invalid
  for (std::size_t i = 0; i < position_commands_.size(); ++i) {
    if (!std::isfinite(position_commands_[i])) {
      continue;
    }
    const int servo = servo_of_joint_[i];
    angles[servo] = radiansToServoDegrees(position_commands_[i], calibration_[servo]);
  }
  return angles;
}

bool ArmbotInterface::sendAngles(const std::array<int, kNumServos> & angles)
{
  const std::string message = formatCommand(angles);
  try {
    RCLCPP_DEBUG_STREAM(logger(), "Sending " << message);
    arduino_.Write(message);
  } catch (...) {
    RCLCPP_ERROR_STREAM(logger(), "Could not send '" << message << "' to " << port_);
    return false;
  }
  return true;
}

CallbackReturn ArmbotInterface::on_activate(const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(logger(), "Starting robot hardware ...");

  std::fill(position_commands_.begin(), position_commands_.end(), 0.0);
  std::fill(position_states_.begin(), position_states_.end(), 0.0);

  try {
    arduino_.Open(port_);
    arduino_.SetBaudRate(baud_);
  } catch (...) {
    RCLCPP_FATAL_STREAM(
      logger(), "Could not open " << port_ << " (is the Arduino plugged in, is the Serial "
                                  << "Monitor closed, and are you in the 'dialout' group?)");
    return CallbackReturn::FAILURE;
  }

  // Opening the port resets an Arduino Uno: wait for its "READY" line before talking to it.
  bool ready = false;
  for (int attempt = 0; attempt < 5 && !ready; ++attempt) {
    try {
      std::string line;
      arduino_.ReadLine(line, '\n', 3000);
      ready = line.find("READY") != std::string::npos;
    } catch (const LibSerial::ReadTimeout &) {
      break;
    } catch (...) {
      break;
    }
  }
  if (!ready) {
    RCLCPP_WARN(logger(), "No READY message from the Arduino (wrong sketch or wrong port?). Continuing anyway");
  }

  // Tell the Arduino the zero pose, so ROS and the robot start in agreement.
  last_sent_.fill(0);
  const auto home = anglesFromCommands();
  if (!sendAngles(home)) {
    return CallbackReturn::FAILURE;
  }
  last_sent_ = home;

  RCLCPP_INFO(logger(), "Hardware started, ready to take commands");
  return CallbackReturn::SUCCESS;
}

CallbackReturn ArmbotInterface::on_deactivate(const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(logger(), "Stopping robot hardware ...");
  if (arduino_.IsOpen()) {
    try {
      arduino_.Close();     // the servos simply hold their last position
    } catch (...) {
      RCLCPP_ERROR_STREAM(logger(), "Could not close port " << port_);
    }
  }
  RCLCPP_INFO(logger(), "Hardware stopped");
  return CallbackReturn::SUCCESS;
}

hardware_interface::return_type ArmbotInterface::read(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  // Open loop: hobby servos have no feedback, so assume the robot is where it was commanded.
  position_states_ = position_commands_;
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type ArmbotInterface::write(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  const auto angles = anglesFromCommands();
  if (angles == last_sent_) {
    return hardware_interface::return_type::OK;      // nothing changed, send nothing
  }
  if (!sendAngles(angles)) {
    return hardware_interface::return_type::ERROR;
  }
  last_sent_ = angles;
  return hardware_interface::return_type::OK;
}

}  // namespace armbot_controller

PLUGINLIB_EXPORT_CLASS(armbot_controller::ArmbotInterface, hardware_interface::SystemInterface)