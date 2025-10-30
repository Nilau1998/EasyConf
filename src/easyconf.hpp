#pragma once

#include <eigen3/Eigen/Dense>
#include <list>
#include <memory>
#include <rclcpp/rclcpp.hpp>

namespace easyconf {

using Matrix3d = Eigen::Matrix<double, 3, 3>;
using Matrix6d = Eigen::Matrix<double, 6, 6>;
using ConfigCallback = std::function<void()>;

class ParametersBase {
 public:
  ParametersBase() = default;

  void initialize(std::weak_ptr<rclcpp::Node> pNode);
  void registerCallback(const ConfigCallback& callback);

  virtual void loadAll() = 0;

 protected:
  template <typename T>
  T loadParameter(const std::string& key, const T& defaultValue) const {
    if (mNode.expired()) {
      RCLCPP_WARN(rclcpp::get_logger("Parameters"), "Node is expired");
      return defaultValue;
    }

    if (auto node = mNode.lock()) {
      auto val = defaultValue;
      if (not node->has_parameter(key)) {
        val = node->declare_parameter(key, defaultValue);
      } else {
        val = node->get_parameter(key).template get_value<T>();
      }
      std::string valStr = std::to_string(val);
      RCLCPP_INFO(node->get_logger(), "Loaded parameter '%s': %s", key.c_str(),
                  valStr.c_str());
      return val;
    }

    return defaultValue;
  }

  Eigen::Vector3d loadVector3Parameter(
      const std::string& key, const Eigen::Vector3d& defaultValue) const;

  Matrix3d loadMatrix3Parameter(const std::string& key,
                                const Matrix3d& defaultValue) const;

  Matrix6d loadMatrix6Parameter(const std::string& key,
                                const Matrix6d& defaultValue) const;

 private:
  void setParameter(const rclcpp::Parameter& param) const {
    if (mNode.expired()) {
      RCLCPP_WARN(rclcpp::get_logger("Parameters"), "Node is expired");
      return;
    }

    if (auto node = mNode.lock()) {
      node->set_parameter(param);
      RCLCPP_INFO(node->get_logger(), "Reset parameter '%s': %s",
                  param.get_name().c_str(), param.value_to_string().c_str());
    }
  }
  void setParamsCallback();
  void notifyCallbacks();

  // Don't call me manually
  void reloadAll();

  std::weak_ptr<rclcpp::Node> mNode;
  rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr
      mOnSetParamsHandler;
  std::vector<rclcpp::Parameter> mNewParams;
  std::list<ConfigCallback> mCallbacks;
};

template <typename T>
class Config {
 public:
  static void initialize(std::weak_ptr<rclcpp::Node> pNode) {
    if (mInitialized) {
      RCLCPP_WARN(rclcpp::get_logger("Config"), "Config already initialized.");
      return;
    }

    mParams = std::make_unique<T>();
    mParams->initialize(pNode);
    mInitialized = true;
  }

  static T& getParameters() {
    if (not mInitialized) {
      RCLCPP_ERROR(rclcpp::get_logger("Config"), "Config not initialized.");
      throw std::runtime_error("Config not initialized.");
    }
    return *mParams;
  }

  static void checkForUpdates() {
    if (not mInitialized) {
      return;
    }
    mParams->reloadAll();
  }

  static void registerCallback(const ConfigCallback& callback) {
    if (not mInitialized) {
      RCLCPP_ERROR(rclcpp::get_logger("Config"), "Config not initialized.");
      throw std::runtime_error("Config not initialized.");
    }
    mParams->registerCallback(callback);
  }

 private:
  static inline bool mInitialized = false;
  static inline std::unique_ptr<T> mParams = nullptr;
};

}  // namespace easyconf
