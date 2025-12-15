#ifdef _WIN32
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#pragma comment(linker, "/ENTRY:mainCRTStartup")
#endif

#include "game1.h"
#include "game2.h"
#include "menu.h"
#include <fstream>
int main()
{
    std::ofstream out("results.txt", std::ios::trunc);
    while (true) {
        int result = runMenu();
        if (result == 1) {
            runGame1();
        }
        else if (result == 2) {
            runGame2();
        }
        else if (result == -1) {
            break;
        }
        else {
            break;
        }
    }
    return 0;
}