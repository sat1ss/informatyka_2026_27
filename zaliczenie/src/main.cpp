#include "Window.h"
#include <cstdlib>
#include <ctime>

int main() {
    Window window;
    std::srand(std::time(nullptr));
    window.run();
    return 0;
}
