#pragma once
#include "utils.hpp"
#include <vector>
#include <thread>
#include <chrono>
#include <algorithm> // Adaugat pentru remove_if
#include <cstdlib>   // Adaugat pentru rand()

class ModulFermoar {
private:
    struct MasinaFermoar { int x, y; string culoare; bool aFacutMerge; };
    vector<MasinaFermoar> flota;
    int cadruTimp = 0;
    bool randulBandei1 = true;

public:
    void run() {
        cout << "\033[2J\033[1;1H"; 
        TerminalUtils::setareTastaturaLive(true);
        
        while (true) {
            char tasta; if (read(STDIN_FILENO, &tasta, 1) > 0) { if (tasta == 'q' || tasta == 'Q') break; }
            cadruTimp++;
            
            if (cadruTimp % 7 == 0) {
                bool locB1 = true, locB2 = true;
                for(auto& m : flota) { if (m.y == 3 && m.x < 6) locB1 = false; if (m.y == 5 && m.x < 6) locB2 = false; }
                if (locB1 && rand()%100 < 60) flota.push_back({0, 3, CYAN, false});
                if (locB2 && rand()%100 < 80) flota.push_back({0, 5, MAGENTA, false});
            }
            
            for (size_t i = 0; i < flota.size(); i++) {
                MasinaFermoar& m = flota[i]; bool poateAvansa = true;
                for (size_t j = 0; j < flota.size(); j++) {
                    if (i == j) continue;
                    if (m.y == flota[j].y && flota[j].x > m.x && flota[j].x - m.x <= 4) poateAvansa = false;
                }
                if (m.y == 3 && m.x == 40 && !m.aFacutMerge) {
                    poateAvansa = false; bool spatiuJos = true;
                    for (auto& a : flota) if (a.y == 5 && a.x >= 37 && a.x <= 43) spatiuJos = false;
                    if (spatiuJos && randulBandei1) { m.y = 5; m.aFacutMerge = true; randulBandei1 = false; poateAvansa = true; }
                }
                if (m.y == 5 && m.x == 40 && !randulBandei1) randulBandei1 = true;
                if (poateAvansa) m.x++;
            }
            flota.erase(remove_if(flota.begin(), flota.end(), [](const MasinaFermoar& m) { return m.x > 85; }), flota.end());

            string pad = TerminalUtils::obtinePadding(94);
            string cadru = "\033[1;1H\n\n\n"; 
            cadru += pad + string(BLUE) + "==============================================================================================\n" + string(RESET);
            cadru += pad + string(GREEN) + "  MODUL 1: OPTIMIZAREA TRAFICULUI - REGULA FERMOARULUI (ZIPPER MERGE)\n" + string(RESET);
            cadru += pad + string(BLUE) + "==============================================================================================\n\n" + string(RESET);
            
            for (int y = 0; y < 8; y++) {
                string linie = string(92, ' ');
                if (y == 2 || y == 6) linie = string(92, '=');
                if (y == 4) { for(int i=0; i<42; i+=2) linie[i] = '-'; }
                if (y == 3) { linie.replace(45, 23, "[!!! ZONA IN LUCRU !!!]"); }
                if (y == 4) { linie.replace(45, 25, " /\\  /\\  /\\  /\\  /\\  /\\  "); }
                
                for (auto& m : flota) {
                    if (m.y == y && m.x >= 0 && m.x + 3 < 92) {
                        if (m.culoare == CYAN) linie.replace(m.x, 3, "[C]");
                        else linie.replace(m.x, 3, "[M]");
                    }
                }
                
                TerminalUtils::inlocuiesteCuloare(linie, "[!!! ZONA IN LUCRU !!!]", string(RED) + "[!!! ZONA IN LUCRU !!!]" + string(RESET));
                TerminalUtils::inlocuiesteCuloare(linie, " /\\  /\\  /\\  /\\  /\\  /\\  ", string(YELLOW) + " /\\  /\\  /\\  /\\  /\\  /\\  " + string(RESET));
                TerminalUtils::inlocuiesteCuloare(linie, "[C]", string(CYAN) + "[>]" + string(RESET));
                TerminalUtils::inlocuiesteCuloare(linie, "[M]", string(MAGENTA) + "[>]" + string(RESET));
                
                cadru += pad + linie + "\n";
            }
            cadru += "\n" + pad + string(BLUE) + "==============================================================================================\n" + string(RESET);
            cadru += pad + string(RED) + " Apasati tasta [q] pentru a opri simularea si a va intoarce in MENIUL PRINCIPAL.\n" + string(RESET);
            cout << cadru << flush; this_thread::sleep_for(chrono::milliseconds(60));
        }
        TerminalUtils::setareTastaturaLive(false);
    }
};