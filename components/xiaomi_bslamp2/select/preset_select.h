#pragma once

#include "../common.h"
#include "../light/presets.h"
#include "esphome/components/select/select.h"

namespace esphome {
namespace xiaomi {
namespace bslamp2 {

/**
 * A select component for choosing and activating light presets on the
 * Xiaomi Mijia Bedside Lamp 2.
 *
 * Options are formatted as "group/preset" (e.g., "rgb/red", "white/warm").
 */
class XiaomiBslamp2PresetSelect : public select::Select, public Component {
 public:
  /**
   * Set the presets container reference.
   * @param presets Pointer to the PresetsContainer holding all preset groups.
   */
  void set_presets(PresetsContainer *presets) { presets_ = presets; }

  void setup() override {
    // First pass: count total presets and build string storage
    size_t count = 0;
    for (auto *group = presets_->first_group; group != nullptr; group = group->next_group) {
      for (auto *preset = group->first_preset; preset != nullptr; preset = preset->next_preset) {
        std::string option = group->name + "/" + preset->name;
        options_.push_back(option);
        count++;
      }
    }

    // Build FixedVector of const char* for traits
    option_ptrs_.init(count);
    for (const auto &opt : options_) {
      option_ptrs_.push_back(opt.c_str());
    }
    this->traits.set_options(option_ptrs_);

    if (!options_.empty()) {
      this->publish_state(options_[0]);
    }
  }

  void dump_config() override { ESP_LOGCONFIG(TAG, "Xiaomi Bedside Lamp 2 Preset Select"); }

 protected:
  void control(const std::string &value) override {
    size_t separator_pos = value.find('/');
    if (separator_pos == std::string::npos) {
      ESP_LOGE(TAG, "Invalid preset format: %s (expected 'group/preset')", value.c_str());
      return;
    }

    std::string group_name = value.substr(0, separator_pos);
    std::string preset_name = value.substr(separator_pos + 1);

    presets_->activate_preset(group_name, preset_name);
    this->publish_state(value);
  }

  PresetsContainer *presets_{nullptr};
  std::vector<std::string> options_;              // Storage for option strings
  FixedVector<const char *> option_ptrs_;         // Pointers for traits
};

}  // namespace bslamp2
}  // namespace xiaomi
}  // namespace esphome
