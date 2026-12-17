#ifndef ARMBOT_CONTROLLER__ARMBOT_INTERFACE_HPP_
#define ARMBOT_CONTROLLER__ARMBOT_INTERFACE_HPP_

#include <array>
#include <string>
#include <vector>

#include <hardware_interface/system_interface.hpp>
#include <libserial/SerialPort.h>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_lifecycle/node_interfaces/lifecycle_node_interface.hpp>
#include <rclcpp_lifecycle/state.hpp>

#include "armbot_controller/servo_mapping.hpp"

namespace armbot_controller
{

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

class ArmbotInterface : public hardware_interface::SystemInterface
{
public:
  ArmbotInterface();
  ~ArmbotInterface() override;

  // Lifecycle
  CallbackReturn on_init(const hardware_interface::HardwareInfo & hardware_info) override;
  CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state) override;
  CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state) override;

  // Interfaces offered to the controllers (position only)
  std::vector<hardware_interface::StateInterface> export_state_interfaces() override;
  std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

  hardware_interface::return_type read(
    const rclcpp::Time & time, const rclcpp::Duration & period) override;
  hardware_interface::return_type write(
    const rclcpp::Time & time, const rclcpp::Duration & period) override;

private:
  bool sendAngles(const std::array<int, kNumServos> & angles);
  std::array<int, kNumServos> anglesFromCommands() const;

  LibSerial::SerialPort arduino_;
  std::string port_;
  LibSerial::BaudRate baud_;

  // One entry per joint of the ros2_control tag (same order as info_.joints)
  std::vector<double> position_commands_;
  std::vector<double> position_states_;
  std::vector<int> servo_of_joint_;

  std::array<ServoCalibration, kNumServos> calibration_;
  std::array<int, kNumServos> last_sent_;
};

}  // namespace armbot_controller

#endif  // ARMBOT_CONTROLLER__ARMBOT_INTERFACE_HPP_