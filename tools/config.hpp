#ifndef TOOLS__CONFIG_HPP
#define TOOLS__CONFIG_HPP

#include <yaml-cpp/yaml.h>

#include <filesystem>
#include <stdexcept>
#include <string>

namespace tools
{

struct ConfigOptions
{
  std::string resource_root;
  std::string device;
  std::string yolo_name;
};

class Config
{
public:
  explicit Config(const std::string & config_path) : Config(config_path, ConfigOptions{}) {}

  Config(const std::string & config_path, const ConfigOptions & options)
  {
    if (config_path.empty()) {
      throw std::runtime_error("Config path is empty");
    }

    yaml_ = YAML::LoadFile(config_path);
    if (!options.resource_root.empty()) {
      const auto resource_root =
        std::filesystem::absolute(options.resource_root).lexically_normal();
      resolve_path(resource_root, "classify_model");
      resolve_path(resource_root, "yolo11_model_path");
      resolve_path(resource_root, "yolov8_model_path");
      resolve_path(resource_root, "yolov5_model_path");
    }
    if (!options.device.empty()) {
      yaml_["device"] = options.device;
    }
    if (!options.yolo_name.empty()) {
      yaml_["yolo_name"] = options.yolo_name;
    }
  }

  const YAML::Node & yaml() const { return yaml_; }

private:
  void resolve_path(const std::filesystem::path & resource_root, const std::string & key)
  {
    if (!yaml_[key] || !yaml_[key].IsScalar()) {
      return;
    }

    const std::filesystem::path path(yaml_[key].as<std::string>());
    if (!path.empty() && path.is_relative()) {
      yaml_[key] = (resource_root / path).lexically_normal().string();
    }
  }

  YAML::Node yaml_;
};

}  // namespace tools

#endif  // TOOLS__CONFIG_HPP
