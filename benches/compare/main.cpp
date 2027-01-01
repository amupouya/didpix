#include "driver.hpp"

int main(int argc, char **argv) try {
    if (argc != 4) {
        throw std::invalid_argument("Expected task, input and output");
    }
    const std::string_view task = argv[1];
    if (task == "direct_flip") {
        comparison::direct_flip(argv[2], argv[3]);
    } else if (task == "cast" || task == "iou" || task == "mask") {
        comparison::arrays(task, argv[2], argv[3]);
    } else if (task == "conflicts" || task == "duplicates" || task == "coco") {
        comparison::catalog(task, argv[2], argv[3]);
    } else {
        comparison::images(task, argv[2], argv[3]);
    }
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
