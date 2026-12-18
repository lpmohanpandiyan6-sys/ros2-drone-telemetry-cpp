#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class SafetyMonitor : public rclcpp::Node {
public:
  SafetyMonitor() : Node("safety_monitor") {
    subscription_ = this->create_subscription<std_msgs::msg::String>(
      "/drone_telemetry",
      10,
      std::bind(&SafetyMonitor::telemetryCallback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "SafetyMonitor started. Listening on /drone_telemetry...");
  }

private:
  void telemetryCallback(const std_msgs::msg::String& msg) {
    const std::string& line = msg.data;

    if (line.find("CRITICAL") != std::string::npos) {
      RCLCPP_ERROR(this->get_logger(), "CRITICAL ACTION REQUIRED -> %s", line.c_str());
    } else if (line.find("ALERT") != std::string::npos) {
      RCLCPP_WARN(this->get_logger(), "LOW BATTERY WARNING -> %s", line.c_str());
    } else {
      RCLCPP_INFO(this->get_logger(), "Nominal telemetry -> %s", line.c_str());
    }
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SafetyMonitor>());
  rclcpp::shutdown();
  return 0;
}