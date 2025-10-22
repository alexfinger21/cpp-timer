#include <iostream>
#include <fstream>
#include <string.h>
#include <ctime>
#include <string>
#include <time.h>
#include <chrono>

typedef std::chrono::seconds sec;


std::string get_time(clock_t t_diff) {
    int hrs = t_diff/3600;
    int mins = t_diff%3600/60;
    int secs = t_diff%60;

    std::string h = std::to_string(hrs);
    std::string m = (mins < 10 ? '0' : '\0')  + std::to_string(mins);
    std::string s = (secs < 10 ? '0' : '\0')  + std::to_string(secs);

    return h + ":" + m + ":" + s;
}


int main(int argc, char* argv[]) {
    --argc;
    if (!argc) {
        std::cout << "To use:\n start to start a timer\n stop to stop and get output for a timer\n time to get timer time" << std::endl;
        return 0;
    }
    const auto now = std::chrono::system_clock::now();
    clock_t secs = std::chrono::duration_cast<sec>(now.time_since_epoch()).count();

    if (!strcmp(argv[1], "start")) {
        std::ifstream t_inp("t.tm");
        if (!t_inp.is_open()) {
            std::ofstream t_of("t.tm");
            std::cout << "success\n";

            t_of << std::to_string(secs);
            t_of.close();
        } else {
            std::string line;
            std::getline(t_inp, line);
            clock_t og = std::stoll(line);


            std::cout << "timer already running for " + get_time(secs - og) << '\n';
        }
    } else if (!strcmp(argv[1], "stop")) {
        std::ifstream t_inp("t.tm");
        if (t_inp.is_open()) {
            std::string line;
            std::getline(t_inp, line);
            clock_t og = std::stoll(line);

            std::cout << "timer ran for " + get_time(secs - og) << '\n';

            std::remove("t.tm");
        } else {
            std::cout << "nothing to stop\n";
        }
    } else {
        std::ifstream t_inp("t.tm");
        if (t_inp.is_open()) {
            std::string line;
            std::getline(t_inp, line);
            clock_t og = std::stoll(line);

            std::cout << "timer ran for " + get_time(secs - og) << '\n';
        } else {
            std::cout << "timer isn't running\n";
        }
    }

    return 0;
}
