#include "../include/led.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>

#include <cstdio>
#include <iostream>
#include <string>
uint32_t rgbToHexInt(RGB color) {
  return (static_cast<uint32_t>(color.r) << 16) |
         (static_cast<uint32_t>(color.g) << 8) | static_cast<uint32_t>(color.b);
}


float hueToRgb(float p, float q, float t) {
  if (t < 0.0f)
    t += 1.0f;
  if (t > 1.0f)
    t -= 1.0f;
  if (t < 1.0f / 6.0f)
    return p + (q - p) * 6.0f * t;
  if (t < 1.0f / 2.0f)
    return q;
  if (t < 2.0f / 3.0f)
    return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
  return p;
}
RGB hslToRgb(float h, float s, float l) {
  // Normalize inputs to [0.0, 1.0]
  h = std::fmod(std::fmod(h, 360.0f) + 360.0f, 360.0f) / 360.0f;
  s = std::clamp(s, 0.0f, 100.0f) / 100.0f;
  l = std::clamp(l, 0.0f, 100.0f) / 100.0f;

  float r, g, b;

  if (s == 0.0f) {
    r = g = b = l; // Achromatic (gray)
  } else {
    float q = (l < 0.5f) ? (l * (1.0f + s)) : (l + s - l * s);
    float p = 2.0f * l - q;
    r = hueToRgb(p, q, h + 1.0f / 3.0f);
    g = hueToRgb(p, q, h);
    b = hueToRgb(p, q, h - 1.0f / 3.0f);
  }

  return {static_cast<uint8_t>(std::round(r * 255.0f)),
          static_cast<uint8_t>(std::round(g * 255.0f)),
          static_cast<uint8_t>(std::round(b * 255.0f))};
}

Led::Led() {
  this->hue.colors = {0};
  this->hue.currentColor = 0;
  this->saturation = 255;
  this->luminance = {0, 0, 50};
  this->fade = {true, 1, 1};
  this->hex = {0x00000000};
};

Led::Led(nlohmann::json input){
    //hue
    for (int i = 0; i < input["hue"].size(); i++) {
      this->hue.colors.emplace_back(input["hue"][i]);
    }
    this->hue.currentColor = 0;
    //luminance
    this->luminance.current = input["luminance"]["current"];
    this->luminance.min = input["luminance"]["min"];
    this->luminance.max = input["luminance"]["max"];
    this->saturation = 255;
    //fade
  this->fade.type = input["fade"]["type"];
  this->fade.ramp = 1;
  this->fade.direction = false;
  this->hex = {0x00000000};


};
Led::Led(std::string input){
if(input == "rainbow"){
    for (int i = 0; i < 360; i++) {

      this->hue.colors.emplace_back(i);
    }
    this->hue.currentColor = 0;
    this->saturation = 255;
    this->luminance = {0, 0, 50};
    this->fade = {true, 1, 1};
    this->hex = {0x00000000};
}
}
void Led::process() {

  switch (fade.type) {
  case 0:
    // no fade
    hueShift();
    break;
  case 1:
    // fade up

    luminance.current += fade.ramp;
    if (luminance.current >= luminance.max) {
      luminance.current = luminance.min;
      hueShift();
    };
    break;
  case 2:
    // fade down
    luminance.current -= fade.ramp;
    if (luminance.current <= luminance.min) {
      hueShift();
      luminance.current = luminance.max;
    };
    break;
  case 3:
    // up then down
    int add = 1;
    if (fade.direction) {
      add = add * -1;
    }
    luminance.current += add;
    if (luminance.current >= luminance.max) {

      fade.direction = true;
    }
    if (luminance.current <= luminance.min) {
      hueShift();

      fade.direction = false;
    }
  }

  hex = hslToRgb(hue.colors[hue.currentColor], saturation, luminance.current);
};

void Led::hueShift() {
  hue.currentColor += 1;
  if (hue.currentColor >= hue.colors.size()) {
    hue.currentColor = 0;
  }
}
