// Copyright (C) 2024 Miguel Ángel González Santamarta
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <memory>
#include <vector>

#include "piper_ros/piper_node.hpp"
#include "rclcpp/rclcpp.hpp"

using namespace piper_ros;

int main(int argc, char *argv[]) {

  rclcpp::init(argc, argv);

  using CallbackReturn =
      rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

  auto node = std::make_shared<PiperNode>();

  CallbackReturn cb_return_code = CallbackReturn::FAILURE;

  node->configure(cb_return_code);
  if (cb_return_code != CallbackReturn::SUCCESS) {
    RCLCPP_FATAL(rclcpp::get_logger("piper_main"),
                 "Failed to configure piper_node");
    rclcpp::shutdown();
    return 1;
  }

  node->activate(cb_return_code);
  if (cb_return_code != CallbackReturn::SUCCESS) {
    RCLCPP_FATAL(rclcpp::get_logger("piper_main"),
                 "Failed to activate piper_node");
    rclcpp::shutdown();
    return 1;
  }

  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node->get_node_base_interface());

  executor.spin();

  executor.remove_node(node->get_node_base_interface());
  node.reset();

  rclcpp::shutdown();

  return 0;
}