#include <vector>
#include <cstdint>
#include <nlohmann/json.hpp>

struct RGB {
    uint8_t r;
    uint8_t g;
    uint8_t b;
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

struct fadeStruct{
    bool direction;
    int type;
    int ramp;
};

class Led{
    public:
        RGB hex;
    Hue hue;
        int saturation;
        Luminance luminance;
        fadeStruct fade;
        void process();
        Led();
        Led(nlohmann::json input);
        Led(std::string input);

        void hueShift();
}
;
