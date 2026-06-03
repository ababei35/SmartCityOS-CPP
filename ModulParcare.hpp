#pragma once
#include "utils.hpp"
#include <vector>
#include <thread>
#include <chrono>
#include <algorithm>

class ModulParcare {
private:
    struct LocParcare { bool ocupat; int timpRamas; string graficMasina; };
    vector<LocParcare> parcare;

public:
    ModulParcare() {
        parcare.resize(16, {false, 0, ""});
    }

    void run() {
        cout << "\033[2J\033[1;1H"; 
        TerminalUtils::setareTastaturaLive(true);
        
        int coadaIntrare = 0, coadaIesire = 0;
        int barieraIn = 0, barieraOut = 0; 
        int timerBarieraIn = 0, timerBarieraOut = 0;
        int cadruTimp = 0, incasari = 0;
        string panouMsg = "Sistem Parcare functional. Asteptam clienti...";
        string culoriMasini[] = {CYAN, MAGENTA, YELLOW, BLUE, WHITE};
        string formeMasini[] = {"[>]", "[<]", "[v]", "[^]"};

        while (true) {
            char tasta;
            if (read(STDIN_FILENO, &tasta, 1) > 0) {
                if (tasta == '1') { coadaIntrare++; panouMsg = "Senzor: O masina a sosit la bariera de INTRARE."; }
                if (tasta == '2') {
                    bool gasit = false;
                    for(int i=0; i<16; i++) { if (parcare[i].ocupat) { parcare[i].timpRamas = 1; gasit = true; break; } }
                    if(gasit) panouMsg = "Comanda Manuala: Eliberare loc fortata.";
                    else panouMsg = "Eroare: Parcarea este deja complet goala!";
                }
                if (tasta == 'q' || tasta == 'Q') break;
            }

            cadruTimp++;
            if (cadruTimp % 30 == 0 && rand() % 100 < 60) { coadaIntrare++; panouMsg = "Senzor: Masina noua inregistrata la coada."; }

            int locuriLibere = 0;
            for (int i = 0; i < 16; i++) {
                if (parcare[i].ocupat) {
                    parcare[i].timpRamas--;
                    if (parcare[i].timpRamas <= 0) {
                        parcare[i].ocupat = false; coadaIesire++; 
                        panouMsg = "Senzor: Un client a eliberat locul " + to_string(i+1) + " si merge spre IESIRE.";
                    }
                } else { locuriLibere++; }
            }

            if (barieraIn > 0) { timerBarieraIn++; if (timerBarieraIn > 10) { barieraIn = 0; timerBarieraIn = 0; } } 
            else if (coadaIntrare > 0 && locuriLibere > 0) {
                barieraIn = 1; coadaIntrare--; incasari += 15; 
                for(int i=0; i<16; i++) {
                    if (!parcare[i].ocupat) {
                        parcare[i].ocupat = true; parcare[i].timpRamas = 50 + rand() % 100; 
                        parcare[i].graficMasina = culoriMasini[rand()%5] + formeMasini[rand()%4] + RESET;
                        panouMsg = "Tichet eliberat. Masina a parcat pe locul " + to_string(i+1) + "."; break;
                    }
                }
            } else if (coadaIntrare > 0 && locuriLibere == 0) { panouMsg = "PARCARE PLINA! Clientii asteapta la bariera."; }

            if (barieraOut > 0) { timerBarieraOut++; if (timerBarieraOut > 10) { barieraOut = 0; timerBarieraOut = 0; } } 
            else if (coadaIesire > 0) { barieraOut = 1; coadaIesire--; panouMsg = "Senzor: Masina a achitat si a parasit incinta."; }

            string pad = TerminalUtils::obtinePadding(106); 
            string cadru = "\033[1;1H\n\n\n";
            
            cadru += pad + string(BLUE) + "==========================================================================================================\n" + RESET;
            cadru += pad + string(GREEN) + "         MODUL 3: MANAGEMENT PARCARE SUBTERANA - BARIERE AUTOMATE & SENZORI DE OCUPARE \n" + RESET;
            cadru += pad + string(BLUE) + "==========================================================================================================\n\n" + RESET;

            string graficCoadaIn = "";
            for(int i=0; i<min(coadaIntrare, 5); i++) graficCoadaIn += string(CYAN) + "[>] " + RESET;
            if(coadaIntrare > 5) graficCoadaIn += "+ " + to_string(coadaIntrare - 5) + " auto";
            
            string graficBarieraIn = (barieraIn == 1) ? (string(GREEN) + " [ / ] " + RESET) : (string(RED) + " [===] " + RESET);
            
            int lenVizualIn = min(coadaIntrare, 5) * 4 + (coadaIntrare > 5 ? to_string(coadaIntrare - 5).length() + 7 : 0);
            int padIn = max(1, 60 - lenVizualIn);
            
            cadru += pad + " " + string(YELLOW) + "STRADA" + RESET + " ---> " + graficCoadaIn;
            cadru += string(padIn, ' ') + graficBarieraIn + " ===> " + string(GREEN) + "INTRARE PARCARE\n\n" + RESET;

            cadru += pad + string(GRAY) + "  +--------------------------------------------------------------------------------------------------+\n" + RESET;
            for (int randMatrix = 0; randMatrix < 4; randMatrix++) {
                cadru += pad + string(GRAY) + "  | " + RESET;
                for (int col = 0; col < 4; col++) {
                    int index = randMatrix * 4 + col;
                    string nrLoc = (index + 1 < 10) ? "0" + to_string(index + 1) : to_string(index + 1);
                    if (parcare[index].ocupat) cadru += "  [ P" + nrLoc + " : " + parcare[index].graficMasina + " ]   ";
                    else cadru += "  [ P" + nrLoc + " : " + string(GREEN) + "LIBER" + RESET + " ]   ";
                }
                cadru += string(GRAY) + " |\n" + RESET;
                if (randMatrix < 3) cadru += pad + string(GRAY) + "  |                                                                                                  |\n" + RESET;
            }
            cadru += pad + string(GRAY) + "  +--------------------------------------------------------------------------------------------------+\n\n" + RESET;

            string graficCoadaOut = "";
            for(int i=0; i<min(coadaIesire, 5); i++) graficCoadaOut += string(MAGENTA) + "[>] " + RESET;
            if(coadaIesire > 5) graficCoadaOut += "+ " + to_string(coadaIesire - 5) + " auto";
            
            string graficBarieraOut = (barieraOut == 1) ? (string(GREEN) + " [ / ] " + RESET) : (string(RED) + " [===] " + RESET);
            
            int lenVizualOut = min(coadaIesire, 5) * 4 + (coadaIesire > 5 ? to_string(coadaIesire - 5).length() + 7 : 0);
            int padOut = max(1, 55 - lenVizualOut);

            cadru += pad + " " + string(GREEN) + "IESIRE PARCARE" + RESET + " ===> " + graficCoadaOut;
            cadru += string(padOut, ' ') + graficBarieraOut + " ---> " + string(YELLOW) + "STRADA\n\n" + RESET;

            cadru += pad + "----------------------------------------------------------------------------------------------------------\n";
            cadru += pad + " LEGENDA: " + string(CYAN) + "[>]" + RESET + " Autoturisme  |  " + string(GREEN) + "[ / ]" + RESET + " Bariera Deschisa  |  " + string(RED) + "[===]" + RESET + " Bariera Inchisa  |  " + string(GREEN) + "LIBER" + RESET + " Loc Disponibil\n";
            cadru += pad + "----------------------------------------------------------------------------------------------------------\n";
            cadru += pad + " PANOU CONTROL: [1] Forteaza intrare client   [2] Elibereaza un loc random   [q] Inapoi la Meniu\n";
            cadru += pad + "----------------------------------------------------------------------------------------------------------\n";
            cadru += pad + " JURNAL EVENIMENTE: " + string(YELLOW) + panouMsg + RESET + "\033[K\n";
            cadru += pad + " STATUS PARCARE   : " + to_string(16 - locuriLibere) + "/16 Ocupate | " + string(GREEN) + to_string(locuriLibere) + " Libere" + RESET + "\033[K\n";
            cadru += pad + " INCASARI ZI      : " + string(GREEN) + to_string(incasari) + " RON" + RESET + "\033[K\n";

            cout << cadru << flush; this_thread::sleep_for(chrono::milliseconds(90));
        }
        TerminalUtils::setareTastaturaLive(false);
    }
};