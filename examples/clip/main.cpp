#include <didpix/geo/boxes.hpp>
#include <iostream>

int main() {
    const didpix::geo::XYXY box{-2, 1, 6, 5};
    const didpix::geo::XYXY image{0, 0, 10, 10};
    const auto result = didpix::geo::clip(box, image);
    if (!result.box || result.visibility != 0.75) {
        return 1;
    }
    std::cout << "Visible fraction: " << result.visibility << '\n';
}
