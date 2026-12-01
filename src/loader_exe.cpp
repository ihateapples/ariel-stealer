#include "loader_common.hpp"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    loader::run(true);
    return 0;
}
