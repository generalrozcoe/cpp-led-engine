#include "led.hpp"
#include <iostream>
#include <nlohmann/json.hpp>
Led::Led() {
  this->hue.colors = {0};
  this->hue.currentColor = 0;
  this->saturation = 255;
  this->luminance = {0, 0, 50};
  this->fade = {true, false};
  this->json = {
    {"hue", this->hue.colors[this->hue.currentColor]},
    {"saturation", this->saturation},
    {"luminance", this->luminance.current},
  };
};
void Led::process() {
  int add = -1;
  if (this->fade.ramp) {
    add = add * -1;
  }
  this->luminance.current += add;
  if (this->luminance.current >= this->luminance.max) {
    this->fade.ramp = false;
  }
  if (this->luminance.current <= this->luminance.min) {
    this->fade.ramp = true;
    this->hue.currentColor += 1;
    if (this->hue.currentColor >= this->hue.colors.size() - 1) {
      this->hue.currentColor = 0;
    }
  }
  this->json = {
    {"hue", this->hue.colors[this->hue.currentColor]},
    {"saturation", this->saturation},
    {"luminance", this->luminance.current},
  };
};
