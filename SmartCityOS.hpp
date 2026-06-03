#pragma once
#include "utils.hpp"
#include "ModulFermoar.hpp"
#include "ModulIntersectie.hpp"
#include "ModulParcare.hpp"
#include <cstdlib> // Adaugat pt srand
#include <ctime>   // Adaugat pt time(0)

class SmartCityOS {
public:
    void afiseazaMeniu() {
        cout << "\033[2J\033[1;1H"; 
        string pad = TerminalUtils::obtinePadding(84);
        
        cout << "\n\n\n\n\n\n\n\n"; 
        cout << pad << BLUE << "====================================================================================\n" << RESET;
        cout << pad << GREEN << "                 ███████╗███╗   ███╗ █████╗ ██████╗ ████████╗\n" << RESET;
        cout << pad << GREEN << "                 ██╔════╝████╗ ████║██╔══██╗██╔══██╗╚══██╔══╝\n" << RESET;
        cout << pad << GREEN << "                 ███████╗██╔████╔██║███████║██████╔╝   ██║   \n" << RESET;
        cout << pad << GREEN << "                 ╚════██║██║╚██╔╝██║██╔══██║██╔══██╗   ██║   \n" << RESET;
        cout << pad << GREEN << "                 ███████║██║ ╚═╝ ██║██║  ██║██║  ██║   ██║   \n" << RESET;
        cout << pad << GREEN << "                 ╚══════╝╚═╝     ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   \n" << RESET;
        cout << pad << GREEN << "                            C I T Y   O S   v39.0 OOP        \n" << RESET;
        cout << pad << BLUE << "====================================================================================\n\n" << RESET;
        
        cout << pad << YELLOW << " Alegeti un modul activ pentru a rula simularea:\n\n" << RESET;
        cout << pad << CYAN << "   [1] " << RESET << "Optimizare Flux: Regula Fermoarului (Zipper Merge)           " << GREEN << "[ACTIV]\n" << RESET;
        cout << pad << CYAN << "   [2] " << RESET << "Mega-Intersectie (Ocoliri, Hitbox-uri Absolute, Politie)     " << GREEN << "[ACTIV]\n" << RESET;
        cout << pad << CYAN << "   [3] " << RESET << "Management Parcare Inteligenta cu Senzori si Bariere         " << GREEN << "[ACTIV]\n" << RESET;
        
        cout << "\n" << pad << "------------------------------------------------------------------------------------\n";
        cout << pad << RED << "   [0] " << RESET << "Inchidere Sistem (Exit Application)\n";
        cout << pad << BLUE << "====================================================================================\n" << RESET;
        cout << "\n" << pad << " Selectia dvs: ";
    }

    void start() {
        srand(time(0));
        string optiune;
        
        ModulFermoar modul1;
        ModulIntersectie modul2;
        ModulParcare modul3;
        
        while (true) {
            afiseazaMeniu();
            cin >> optiune;
            
            cin.clear(); cin.ignore(10000, '\n');

            if (optiune == "1") modul1.run();
            else if (optiune == "2") modul2.run();
            else if (optiune == "3") modul3.run();
            else if (optiune == "0") {
                string pad = TerminalUtils::obtinePadding(40);
                cout << "\033[2J\033[1;1H\n\n\n\n" << pad << GREEN << "Sistem inchis corect. Prezentare cu succes!\n\n" << RESET;
                break;
            } else {
                 string pad = TerminalUtils::obtinePadding(60);
                 cout << "\n" << pad << RED << "Eroare: Optiune invalida sau inactiva. Apasa [ENTER] pentru a continua." << RESET;
                 cin.get();
            }
        }
    }
};