#include "../include/led.hpp"
#include "./ws2812.cpp"
#include "httplib.h"
#include <chrono>
#include <csignal>
#include <iostream>
#include <linux/spi/spidev.h>
#include <nlohmann/json.hpp>
#include <thread>
#include <vector>

static volatile bool running = true;

void sig_handler(int) { running = false; }
int ledSize = 60;
int main() {
  std::signal(SIGINT, sig_handler);
  std::signal(SIGTERM, sig_handler);

  const size_t LED_COUNT = 10;
  Pi5WS2812 strip("/dev/spidev0.0", LED_COUNT);

  std::vector<Led> leds;

  httplib::Server svr;

  using clock = std::chrono::steady_clock;
  const auto frame_duration = std::chrono::milliseconds(16);
  auto next_tick = clock::now();

  for (int i = 0; i < 1; i++) {
    leds.push_back(Led());
  }

  svr.Get("/hi", [&leds](const httplib::Request &, httplib::Response &res) {
    std::string out;
    // Pre-allocate ~55 bytes per LED so the string only allocates once
    out.reserve(leds.size() * 55 + 2);
    out.push_back('[');

    char buf[128];
    for (size_t i = 0; i < leds.size(); ++i) {
      if (i > 0)
        out.push_back(',');

      const auto &led = leds[i];
      // Adjust %d / %.2f / %s depending on whether your fields are int, float,
      // or std::string
      int len = std::snprintf(buf, sizeof(buf),
                              R"({"hue":%d,"saturation":%d,"luminance":%d})",
                              led.hue.colors[led.hue.currentColor],
                              led.saturation, led.luminance.current);
      if (len > 0) {
        out.append(buf, len);
      }
    }

    out.push_back(']');
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_content(std::move(out), "application/json");
  });
  svr.Post("/update",
           [&leds](const httplib::Request &req, httplib::Response &res) {
             std::string received_data = req.body;
             nlohmann::json data = nlohmann::json::parse(received_data);
             leds.clear();
             for (int i = 0; i < data.size(); i++) {
               leds.emplace_back(Led(data[i]));
             }
             // std::cout<< data.dump() <<std::endl;
             res.set_content(R"({"status": "created"})", "application/json");
             res.status = 201;
           });
  svr.Post("/preset",
           [&leds](const httplib::Request &req, httplib::Response &res) {
             std::string received_data = req.body;
             leds.clear();

               leds.emplace_back(Led(received_data));


             // std::cout<< data.dump() <<std::endl;
             res.set_content(R"({"status": "created"})", "application/json");
             res.status = 201;
           });
  // Listens on localhost port 8080
  std::thread server_thread([&svr]() { svr.listen("0.0.0.0", 8080); });
  while (1) {
    next_tick += frame_duration;
    for (int i = 0; i < leds.size(); i++) {

      leds[i].process();
    }
    for (size_t i = 0; i < LED_COUNT; ++i) {
      strip.setPixel(i,
                     leds[i % leds.size()].hex.r,
                     leds[i % leds.size()].hex.g,
                     leds[i % leds.size()].hex.b);
    }
    strip.show();

    std::this_thread::sleep_until(next_tick);
  }
  return 0;
}
