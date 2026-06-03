#pragma once
#include <iostream>
#include <string>
#include <termios.h> 
#include <unistd.h>
#include <sys/ioctl.h>

#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define WHITE   "\033[1;37m"
#define GRAY    "\033[1;30m"

using namespace std;

class TerminalUtils {
public:
    static inline void setareTastaturaLive(bool activare) {
        static struct termios oldt, newt;
        if (activare) {
            tcgetattr(STDIN_FILENO, &oldt); newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO); newt.c_cc[VMIN] = 0; newt.c_cc[VTIME] = 0; 
            tcsetattr(STDIN_FILENO, TCSANOW, &newt); cout << "\033[?25l"; 
        } else {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt); cout << "\033[?25h"; 
        }
    }

    static inline void inlocuiesteCuloare(string& text, const string& cauta, const string& inlocuieste) {
        size_t pos = 0;
        while ((pos = text.find(cauta, pos)) != string::npos) {
            text.replace(pos, cauta.length(), inlocuieste);
            pos += inlocuieste.length();
        }
    }

    static inline string obtinePadding(int latimeContinut) {
        struct winsize w;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
            int spatii = (w.ws_col - latimeContinut) / 2;
            if (spatii > 0) return string(spatii, ' ');
        }
        return ""; 
    }
};