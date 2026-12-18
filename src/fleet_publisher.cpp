#include <chrono>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

struct Drone {
  std::string id;
  double battery_pct;
  double altitude_m;
  double x;
  double y;

  double distanceFromBase() const {
    return std::sqrt(x * x + y * y);
  }

  double max_range() const {
    return battery_pct * 15.0;
  }
};

class FleetPublisher : public rclcpp::Node {
public:
  FleetPublisher() : Node("fleet_publisher") {
    publisher_ = this->create_publisher<std_msgs::msg::String>("/drone_telemetry", 10);
    timer_ = this->create_wall_timer(
      1000ms, std::bind(&FleetPublisher::publishTelemetry, this));

    fleet_ = {
      {"UAV-01", 88.5, 120.0, 300.0, 400.0},
      {"UAV-02", 18.2,  95.0, 100.0, 200.0},
      {"UAV-03", 64.0, 150.0, 350.0, 450.0}
    };
  }

private:
  void publishTelemetry() {
    for (const auto& d : fleet_) {
      std_msgs::msg::String msg;
      std::string status = d.id + " | Battery: " + std::to_string(d.battery_pct) +
                           "% | Dist: " + std::to_string(d.distanceFromBase()) +
                           "m | MaxRange: " + std::to_string(d.max_range()) + "m";

      if (d.battery_pct < 20.0) {
        status += " <-- [ALERT: RETURN TO LAUNCH]";
      }
      if (d.distanceFromBase() > d.max_range()) {
        status += " <-- [CRITICAL: OUT OF RANGE TO RETURN!]";
      }

      msg.data = status;
      RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", msg.data.c_str());
      publisher_->publish(msg);
    }
  }

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::vector<Drone> fleet_;
};

int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<FleetPublisher>());
  rclcpp::shutdown();
  return 0;
}
