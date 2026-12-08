#include <iostream>
#include "httplib.h"
#include "led.hpp"
#include <vector>
#include <thread>
#include <chrono>
#include <nlohmann/json.hpp>

int ledSize = 60;
int main(){
std::vector<Led> leds;
for(int i = 0; i < ledSize; i ++){
    leds.push_back(Led());
}
    httplib::Server svr;
std::cout<< "initialized"<< std::endl;
    svr.Get("/hi", [&leds](const httplib::Request &, httplib::Response &res) {
        //std::cout <<"request received" << std::endl;

        nlohmann::json data;

        for (const auto& led : leds) {
            data.push_back(led.json);
        }
        res.set_content(data.dump(), "application/json");
    });

    // Listens on localhost port 8080
    std::thread server_thread([&svr]() {
        svr.listen("0.0.0.0", 8080);
    });
    while(1){
        auto start = std::chrono::steady_clock::now();

        for(int i = 0; i< ledSize; i++){

            leds[i].process();
        }
        auto end = std::chrono::steady_clock::now();
    auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Elapsed: " << elapsed_ms.count() << " ms\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(66));
    }
    return 0;

}
