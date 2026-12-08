#include <vector>
#include <nlohmann/json.hpp>

struct Fade{
    bool state;
    bool ramp;
};
struct Luminance{
    int current;
    int min;
    int max;
};
struct Hue{
    std::vector<int> colors;
    int currentColor;

};
class Led{
    public:
    Hue hue;
    nlohmann::json json;
        int saturation;
        Luminance luminance;
        Fade fade;
        void process();
        Led();
}
;
