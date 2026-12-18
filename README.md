# Autonomous UAV Fleet Telemetry & Safety Monitor (ROS 2 Jazzy / C++17)

Multi-node ROS 2 C++ package built on Ubuntu 24.04 (`ament_cmake`, `rclcpp`, `colcon`).

## Nodes
- `fleet_publisher`: Periodically publishes UAV telemetry (`UAV-01`, `UAV-02`, `UAV-03`) to `/drone_telemetry`.
- `safety_monitor`: Subscribes to `/drone_telemetry` and classifies nominal, low-battery (`WARN`), and critical range states.

## Build & Run
Terminal 1:
`cd ~/ros2_ws && colcon build --symlink-install && source install/setup.bash && ros2 run drone_telemetry_cpp fleet_publisher`

Terminal 2:
`source ~/ros2_ws/install/setup.bash && ros2 run drone_telemetry_cpp safety_monitor`
