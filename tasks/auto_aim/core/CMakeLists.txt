cmake_minimum_required(VERSION 3.0.2)

if(NOT TARGET Eigen3::Eigen)
  find_package(Eigen3 REQUIRED)
endif()
if(NOT TARGET fmt::fmt)
  find_package(fmt REQUIRED)
endif()
if(NOT OpenCV_FOUND)
  find_package(OpenCV REQUIRED)
endif()
if(NOT TARGET openvino::runtime)
  find_package(OpenVINO REQUIRED COMPONENTS Runtime)
endif()
if(NOT TARGET spdlog::spdlog)
  find_package(spdlog REQUIRED)
endif()
if(NOT TARGET yaml-cpp::yaml-cpp AND NOT TARGET yaml-cpp)
  find_package(yaml-cpp REQUIRED)
endif()

if(TARGET yaml-cpp::yaml-cpp)
  set(SP_VISION_25_YAML_CPP_TARGET yaml-cpp::yaml-cpp)
else()
  set(SP_VISION_25_YAML_CPP_TARGET yaml-cpp)
endif()

get_filename_component(SP_VISION_25_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)

add_library(sp_vision_25_auto_aim_core STATIC
  ${SP_VISION_25_ROOT}/tools/logger.cpp
  ${SP_VISION_25_ROOT}/tools/img_tools.cpp
  ${SP_VISION_25_ROOT}/tools/math_tools.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/armor.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/classifier.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/detector.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/solver.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/yolo.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/yolos/yolov5.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/yolos/yolov8.cpp
  ${SP_VISION_25_ROOT}/tasks/auto_aim/yolos/yolo11.cpp
)
add_library(sp_vision_25::auto_aim_core ALIAS sp_vision_25_auto_aim_core)

target_compile_features(sp_vision_25_auto_aim_core PUBLIC cxx_std_17)
target_compile_definitions(sp_vision_25_auto_aim_core PUBLIC SPDLOG_FMT_EXTERNAL)
target_include_directories(sp_vision_25_auto_aim_core PUBLIC
  ${SP_VISION_25_ROOT}
  ${SP_VISION_25_ROOT}/tasks/auto_aim
  ${SP_VISION_25_ROOT}/tools
  ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(sp_vision_25_auto_aim_core PUBLIC
  ${OpenCV_LIBS}
  Eigen3::Eigen
  fmt::fmt
  openvino::runtime
  spdlog::spdlog
  ${SP_VISION_25_YAML_CPP_TARGET}
  ${SP_VISION_25_AUTO_AIM_EXTRA_LIBRARIES}
)
