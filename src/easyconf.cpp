#include <easyconf.hpp>

namespace easyconf {

void ParametersBase::initialize(std::weak_ptr<rclcpp::Node> pNode) {
  mNode = pNode;
  loadAll();
  setParamsCallback();
}

void ParametersBase::registerCallback(const ConfigCallback& callback) {
  mCallbacks.push_back(callback);
}

void ParametersBase::notifyCallbacks() {
  for (const auto& callback : mCallbacks) {
    callback();
  }
}

void ParametersBase::reloadAll() {
  if (mNewParams.empty()) {
    return;
  }

  for (const auto& param : mNewParams) {
    setParameter(param);
  }

  mNewParams.clear();
  RCLCPP_INFO(rclcpp::get_logger("ParametersBase"),
              "Reloading all parameters...");
  loadAll();
  notifyCallbacks();
}

void ParametersBase::setParamsCallback() {
  if (mNode.expired()) {
    RCLCPP_WARN(rclcpp::get_logger("ParametersBase"), "Node is expired");
    return;
  }

  if (auto node = mNode.lock()) {
    mOnSetParamsHandler = node->add_on_set_parameters_callback(
        [this](const std::vector<rclcpp::Parameter>& params)
            -> rcl_interfaces::msg::SetParametersResult {
          mNewParams = params;
          rcl_interfaces::msg::SetParametersResult result;
          result.successful = true;
          result.reason = "success";
          RCLCPP_INFO(
              rclcpp::get_logger("ParametersBase"),
              "Parameters changed, will reload on next check. Parameter: %s",
              params.front().get_name().c_str());
          return result;
        });
  }
}

Eigen::Vector3d ParametersBase::loadVector3Parameter(
    const std::string& key, const Eigen::Vector3d& defaultValue) const {
  if (mNode.expired()) {
    RCLCPP_WARN(rclcpp::get_logger("Parameters"), "Node is expired");
    return defaultValue;
  }

  std::vector<double> defaultAsVec;
  defaultAsVec.assign(defaultValue.data(),
                      defaultValue.data() + defaultValue.size());

  if (auto node = mNode.lock()) {
    auto val = defaultAsVec;
    if (not node->has_parameter(key)) {
      val = node->declare_parameter(key, defaultAsVec);
    } else {
      val = node->get_parameter(key).template get_value<std::vector<double>>();
    }
    if (val.size() != 3) {
      RCLCPP_ERROR(node->get_logger(),
                   "Parameter '%s' must be a vector of size 3", key.c_str());
      return defaultValue;
    }
    std::string valStr = std::to_string(val.front());
    RCLCPP_INFO(node->get_logger(), "Loaded parameter '%s': 1st entry: %s",
                key.c_str(), valStr.c_str());
    return Eigen::Map<const Eigen::Vector3d>(val.data()).eval();
  }

  return defaultValue;
}

Matrix3d ParametersBase::loadMatrix3Parameter(
    const std::string& key, const Matrix3d& defaultValue) const {
  if (mNode.expired()) {
    RCLCPP_WARN(rclcpp::get_logger("Parameters"), "Node is expired");
    return defaultValue;
  }

  std::vector<double> defaultAsVec;
  defaultAsVec.assign(defaultValue.data(),
                      defaultValue.data() + defaultValue.size());

  if (auto node = mNode.lock()) {
    auto val = defaultAsVec;
    if (not node->has_parameter(key)) {
      val = node->declare_parameter(key, defaultAsVec);
    } else {
      val = node->get_parameter(key).template get_value<std::vector<double>>();
    }
    if (val.size() != 9) {
      RCLCPP_ERROR(node->get_logger(),
                   "Parameter '%s' must be a vector of size 9", key.c_str());
      return defaultValue;
    }
    std::string valStr = std::to_string(val.front());
    RCLCPP_INFO(node->get_logger(), "Loaded parameter '%s': 1st entry: %s",
                key.c_str(), valStr.c_str());
    return Eigen::Map<const Matrix3d>(val.data()).eval();
  }

  return defaultValue;
}

Matrix6d ParametersBase::loadMatrix6Parameter(
    const std::string& key, const Matrix6d& defaultValue) const {
  if (mNode.expired()) {
    RCLCPP_WARN(rclcpp::get_logger("Parameters"), "Node is expired");
    return defaultValue;
  }

  std::vector<double> defaultAsVec;
  defaultAsVec.assign(defaultValue.data(),
                      defaultValue.data() + defaultValue.size());

  if (auto node = mNode.lock()) {
    auto val = defaultAsVec;
    if (not node->has_parameter(key)) {
      val = node->declare_parameter(key, defaultAsVec);
    } else {
      val = node->get_parameter(key).template get_value<std::vector<double>>();
    }
    if (val.size() != 36) {
      RCLCPP_ERROR(node->get_logger(),
                   "Parameter '%s' must be a vector of size 36", key.c_str());
      return defaultValue;
    }
    std::string valStr = std::to_string(val.front());
    RCLCPP_INFO(node->get_logger(), "Loaded parameter '%s': 1st entry: %s",
                key.c_str(), valStr.c_str());
    return Eigen::Map<const Eigen::Matrix<double, 6, 6, Eigen::RowMajor>>(
        val.data());
  }

  return defaultValue;
}

}  // namespace easyconf
