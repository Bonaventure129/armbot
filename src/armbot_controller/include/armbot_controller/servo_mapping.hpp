#ifndef ARMBOT_CONTROLLER__SERVO_MAPPING_HPP_
#define ARMBOT_CONTROLLER__SERVO_MAPPING_HPP_

// Pure helper code (no ROS here) so it is easy to test:
// joint angle (radians) <-> servo angle (degrees) and the serial message for the Arduino.

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <sstream>
#include <string>
#include <vector>

namespace armbot_controller
{

constexpr std::size_t kNumServos = 6;
constexpr double kPi = 3.14159265358979323846;

// Fixed servo order. Every list parameter ("servo_zero", ...) follows this order.
inline constexpr const char * kJointNames[kNumServos] = {
  "joint_1", "joint_2", "joint_3", "joint_4", "joint_5", "centre_gear_joint"};

// Letter used for each servo in the serial message (must match the Arduino sketch)
inline constexpr char kServoIds[kNumServos] = {'b', 's', 'e', 'r', 'w', 'g'};

struct ServoCalibration
{
  double zero_deg = 90.0;   // servo angle when the joint is at 0 rad (URDF zero pose)
  double direction = 1.0;   // +1 or -1: sign between joint rotation and servo rotation
  double min_deg = 0.0;     // never command below this servo angle
  double max_deg = 180.0;   // never command above this servo angle
};

// Index (0..5) of a joint in the servo order, or -1 if unknown.
inline int servoIndexOfJoint(const std::string & joint_name)
{
  for (std::size_t i = 0; i < kNumServos; ++i) {
    if (joint_name == kJointNames[i]) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

// "90, 90,0" -> {90, 90, 0}. False if a number is bad or the count is not `expected`.
inline bool parseList(const std::string & text, std::size_t expected, std::vector<double> & out)
{
  out.clear();
  std::stringstream stream(text);
  std::string item;
  while (std::getline(stream, item, ',')) {
    try {
      std::size_t used = 0;
      const double value = std::stod(item, &used);
      while (used < item.size() && std::isspace(static_cast<unsigned char>(item[used]))) {
        ++used;
      }
      if (used != item.size()) {
        return false;
      }
      out.push_back(value);
    } catch (...) {
      return false;
    }
  }
  return out.size() == expected;
}

// joint angle in radians -> whole servo degrees, limited to [min_deg, max_deg]
inline int radiansToServoDegrees(double radians, const ServoCalibration & c)
{
  const double degrees = c.zero_deg + c.direction * radians * 180.0 / kPi;
  return static_cast<int>(std::lround(std::clamp(degrees, c.min_deg, c.max_deg)));
}

// "b090,s090,e090,r090,w090,g000\n"
inline std::string formatCommand(const std::array<int, kNumServos> & angles)
{
  std::string message;
  for (std::size_t i = 0; i < kNumServos; ++i) {
    char part[16];
    std::snprintf(part, sizeof(part), "%c%03d%s", kServoIds[i],
                  std::clamp(angles[i], 0, 180), i + 1 < kNumServos ? "," : "\n");
    message += part;
  }
  return message;
}

}  // namespace armbot_controller

#endif  // ARMBOT_CONTROLLER__SERVO_MAPPING_HPP_