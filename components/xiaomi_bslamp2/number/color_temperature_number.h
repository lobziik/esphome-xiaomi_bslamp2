#pragma once

#include "../common.h"
#include "../light/light_output.h"
#include "esphome/components/number/number.h"

namespace esphome {
namespace xiaomi {
namespace bslamp2 {

/**
 * A number component for controlling the color temperature of the
 * Xiaomi Mijia Bedside Lamp 2.
 *
 * Value is in mireds (153-588). Setting a value automatically
 * switches the light to white/color temperature mode.
 */
class XiaomiBslamp2ColorTemperatureNumber : public number::Number, public Component {
 public:
  /**
   * Set the light output reference for subscribing to state changes.
   * @param output Pointer to the XiaomiBslamp2LightOutput.
   */
  void set_output(XiaomiBslamp2LightOutput *output) { output_ = output; }

  /**
   * Set the light state reference for making calls.
   * @param light Pointer to the light::LightState.
   */
  void set_light_state(light::LightState *light_state) { light_state_ = light_state; }

  void setup() override {
    output_->add_on_state_callback([this](light::LightColorValues values) {
      // Only update if the light is in color temperature mode
      if (values.get_color_mode() == light::ColorMode::COLOR_TEMPERATURE) {
        float mireds = values.get_color_temperature();
        if (mireds != last_value_ && mireds >= this->traits.get_min_value() &&
            mireds <= this->traits.get_max_value()) {
          this->publish_state(mireds);
          last_value_ = mireds;
        }
      }
    });
  }

  void dump_config() override { ESP_LOGCONFIG(TAG, "Xiaomi Bedside Lamp 2 Color Temperature Number"); }

 protected:
  void control(float value) override {
    auto call = light_state_->make_call();
    call.set_state(true);
    call.set_color_temperature(value);
    call.perform();

    this->publish_state(value);
    last_value_ = value;
  }

  XiaomiBslamp2LightOutput *output_{nullptr};
  light::LightState *light_state_{nullptr};
  float last_value_{0};
};

}  // namespace bslamp2
}  // namespace xiaomi
}  // namespace esphome
