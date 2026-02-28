cmake_minimum_required(VERSION 3.8)
project(robocup_bt)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(behaviortree_cpp REQUIRED)
find_package(ament_index_cpp REQUIRED)

# 1. Define the executable
add_executable(bt_executor src/main.cpp)

# 2. Use ament_target_dependencies (THIS FIXES THE FATAL ERROR)
# This automatically handles the include directories for the headers
ament_target_dependencies(bt_executor
  rclcpp
  behaviortree_cpp
  ament_index_cpp
)

# 3. Install the executable
install(TARGETS
  bt_executor
  DESTINATION lib/${PROJECT_NAME}
)

# 4. Install your XML trees
install(DIRECTORY trees/
  DESTINATION share/${PROJECT_NAME}/trees
)

ament_package()