#pragma once
#include "utils.hpp"
#include <vector>
#include <thread>
#include <chrono>
#include <algorithm>

class ModulIntersectie {
private:
    struct MasinaInt { int x, y; int dir; int tipRuta; int xTurn, yTurn; bool asteapta; bool eAccident; bool ePolitie; bool aOcolit; };
    vector<MasinaInt> flota;
    int cadruTimp = 0;
    int stareSemafoare = 0; 
    bool verdeNS = true, verdeEW = false;
    int stareAccident = 0, timerPolitie = 0, bandaDirijataPolitie = 1; 
    string radarMsg = "Trafic normal pe 4 benzi.";

    vector<string> hartaGoala = {
    "##########################################################|        |        |        |        |##########################################################",
    "#                                                        #|   v<   |   v>   |   ^>   |   ^<   |#                                                        #",
    "#                 [ SPITALUL MUNICIPAL ]                 #|   |    |   |    |   |    |   |    |#                 [ SECTIA DE POLITIE ]                  #",
    "#                                                        #|   |    |   |    |   |    |   |    |#                                                        #",
    "#                                                        #|   |    |   |    |   |    |   |    |#                                                        #",
    "#                                                        #|        |        |        |        |#                                                        #",
    "##########################################################|        |        |        |        |##########################################################",
    "..........................................................|        |        |        |        |..........................................................",
    "                                                          |========+========+========+========|                                                          ",
    "----------------------------------------------------------+ ||||||   ||||||   ||||||   |||||| +----------------------------------------------------------",
    "     <--  <--  <--  <--  <--  <--  <--  <v                |   --       --       --       --   |                 ^<  <--  <--  <--  <--  <--  <--       ",
    "                                                          |   --       --       --       --   |                                                          ",
    "  - - - - - - - - - - - - - - - - - - - - - - - - - - - - |   --       --       --       --   | - - - - - - - - - - - - - - - - - - - - - - - - - - - -  ",
    "     <--  <--  <--  <--  <--  <--  <--  <^                |   --       --       --       --   |                 v<  <--  <--  <--  <--  <--  <--       ",
    "==========================================================+   --       --       --       --   +==========================================================",
    "     -->  -->  -->  -->  -->  -->  -->  >v                |   --       --       --       --   |                 ^>  -->  -->  -->  -->  -->  -->       ",
    "  - - - - - - - - - - - - - - - - - - - - - - - - - - - - |   --       --       --       --   | - - - - - - - - - - - - - - - - - - - - - - - - - - - -  ",
    "                                                          |   --       --       --       --   |                                                          ",
    "     -->  -->  -->  -->  -->  -->  -->  >^                |   --       --       --       --   |                 v>  -->  -->  -->  -->  -->  -->       ",
    "----------------------------------------------------------+ ||||||   ||||||   ||||||   |||||| +----------------------------------------------------------",
    "                                                          |========+========+========+========|                                                          ",
    "..........................................................|        |        |        |        |..........................................................",
    "##########################################################|   |    |   |    |   |    |   |    |##########################################################",
    "#                                                        #|   |    |   |    |   |    |   |    |#                                                        #",
    "#                                                        #|   v>   |   v<   |   ^<   |   ^>   |#                                                        #",
    "#                 [ PARCUL CENTRAL ]                     #|        |        |        |        |#                 [ CENTRUL COMERCIAL ]                  #",
    "#                                                        #|        |        |        |        |#                                                        #",
    "#                                                        #|        |        |        |        |#                                                        #",
    "##########################################################|        |        |        |        |##########################################################"
    };

    vector<string> legendaIntersectie = {
        "", "",
        string(WHITE) + " ╔═════════════════════════════════════════╗" + string(RESET),
        string(WHITE) + " ║ " + string(CYAN) + "LEGENDA SIMULARE" + string(WHITE) + "                        ║" + string(RESET),
        string(WHITE) + " ╠═════════════════════════════════════════╣" + string(RESET),
        string(WHITE) + " ║ " + string(MAGENTA) + "[>] [<] [v] [^]" + string(WHITE) + " : Autoturisme           ║" + string(RESET),
        string(WHITE) + " ║ " + string(RED) + "[X]" + string(WHITE) + "             : Accident Fizic        ║" + string(RESET),
        string(WHITE) + " ║ " + string(BLUE) + "[P]" + string(WHITE) + "             : Echipaj de Politie    ║" + string(RESET),
        string(WHITE) + " ║ " + string(GREEN) + "(V)" + string(WHITE) + " " + string(RED) + "(R)" + string(WHITE) + " " + string(YELLOW) + "(G)" + string(WHITE) + "     : Semafoare Live        ║" + string(RESET),
        string(WHITE) + " ║ " + string(YELLOW) + "(!)" + string(WHITE) + "             : Semafoare Anulate     ║" + string(RESET),
        string(WHITE) + " ║                                         ║" + string(RESET),
        string(WHITE) + " ║ " + string(CYAN) + "SISTEME AI ACTIVE:" + string(WHITE) + "                      ║" + string(RESET),
        string(WHITE) + " ║ - " + string(GREEN) + "Hitbox 2D" + string(WHITE) + " (Anti-ghosting masini)      ║" + string(RESET),
        string(WHITE) + " ║ - " + string(GREEN) + "Bypass Dublu" + string(WHITE) + " (Ambele sensuri ocolesc)║" + string(RESET),
        string(WHITE) + " ║ - " + string(GREEN) + "All-Red Phase" + string(WHITE) + " (Degajare la verde)     ║" + string(RESET),
        string(WHITE) + " ╚═════════════════════════════════════════╝" + string(RESET)
    };

    string aplicaCuloriInt(string linie, bool girofarAlbastru) {
        TerminalUtils::inlocuiesteCuloare(linie, "#", string(GRAY) + "#" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, ".", string(YELLOW) + "." + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "||||||", string(WHITE) + "||||||" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "--", string(WHITE) + "--" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "========+========+========+========", string(WHITE) + "========+========+========+========" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "==========================================================", string(WHITE) + "==========================================================" + string(WHITE));

        TerminalUtils::inlocuiesteCuloare(linie, "[ SPITALUL MUNICIPAL ]", string(CYAN) + "[ SPITALUL MUNICIPAL ]" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "[ SECTIA DE POLITIE ]", string(BLUE) + "[ SECTIA DE POLITIE ]" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "[ PARCUL CENTRAL ]", string(GREEN) + "[ PARCUL CENTRAL ]" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "[ CENTRUL COMERCIAL ]", string(MAGENTA) + "[ CENTRUL COMERCIAL ]" + string(WHITE));
        
        TerminalUtils::inlocuiesteCuloare(linie, "(V)", string(GREEN) + "(V)" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "(R)", string(RED) + "(R)" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "(G)", string(YELLOW) + "(G)" + string(WHITE)); 
        TerminalUtils::inlocuiesteCuloare(linie, "(!)", string(YELLOW) + "(!)" + string(WHITE)); 
        TerminalUtils::inlocuiesteCuloare(linie, "[X]", string(RED) + "[X]" + string(WHITE));
        TerminalUtils::inlocuiesteCuloare(linie, "[P]", (girofarAlbastru ? string(BLUE) : string(RED)) + "[P]" + string(WHITE));       
        
        TerminalUtils::inlocuiesteCuloare(linie, "[>]", string(CYAN) + "[>]" + string(WHITE));       
        TerminalUtils::inlocuiesteCuloare(linie, "[v]", string(MAGENTA) + "[v]" + string(WHITE));    
        TerminalUtils::inlocuiesteCuloare(linie, "[<]", string(YELLOW) + "[<]" + string(WHITE));     
        TerminalUtils::inlocuiesteCuloare(linie, "[^]", string(GREEN) + "[^]" + string(WHITE));       
        return string(WHITE) + linie + string(RESET);
    }

public:
    void run() {
        cout << "\033[2J\033[1;1H"; 
        TerminalUtils::setareTastaturaLive(true);
        flota.clear();
        cadruTimp = 0; stareSemafoare = 0; verdeNS = true; verdeEW = false;
        stareAccident = 0; timerPolitie = 0; bandaDirijataPolitie = 1; 

        while (true) {
            char tasta;
            if (read(STDIN_FILENO, &tasta, 1) > 0) {
                if (stareAccident == 0) { 
                    if (tasta == '1' && stareSemafoare == 1) { stareSemafoare = 2; radarMsg = "Semafor: GALBEN. Se asteapta degajarea intersectiei..."; }
                    else if (tasta == '2' && stareSemafoare == 0) { stareSemafoare = 3; radarMsg = "Semafor: GALBEN. Se asteapta degajarea intersectiei..."; }
                    else if (tasta == '3') { 
                        stareAccident = 1; timerPolitie = 0; verdeNS = false; verdeEW = false; 
                        radarMsg = "ALERTA MAJORĂ! Accident generat. Politia este pe drum..."; 
                        bool gasit = false;
                        for (auto& m : flota) { if (m.dir == 2 && m.x == 68 && m.y >= 5 && m.y <= 13) { m.eAccident = true; m.tipRuta = 0; gasit = true; break; } }
                        if (!gasit) { 
                            MasinaInt acc; acc.x=68; acc.y=10; acc.dir=2; acc.tipRuta=0; acc.xTurn=0; acc.yTurn=0; 
                            acc.asteapta=false; acc.eAccident=true; acc.ePolitie=false; acc.aOcolit=false; flota.push_back(acc); 
                        }
                        MasinaInt pol; pol.x=77; pol.y=28; pol.dir=4; pol.tipRuta=0; pol.xTurn=0; pol.yTurn=0; 
                        pol.asteapta=false; pol.eAccident=false; pol.ePolitie=true; pol.aOcolit=false; flota.push_back(pol); 
                    }
                }
                if (tasta == '4' && stareAccident == 2) { 
                    stareAccident = 3; stareSemafoare = 4; verdeNS = false; verdeEW = false;
                    flota.erase(remove_if(flota.begin(), flota.end(), [](const MasinaInt& m) { return m.eAccident; }), flota.end());
                    radarMsg = "INTERVENTIE INCHEIATA. Echipajul demareaza! Asteptam degajarea finala..."; 
                }
                if (tasta == 'q' || tasta == 'Q') break;
            }

            cadruTimp++;

            // --- DEGAJARE SEMAFOARE ---
            if (stareSemafoare == 2 || stareSemafoare == 3) {
                verdeNS = false; verdeEW = false; bool intersectieLibera = true;
                for (auto& m : flota) {
                    if (m.eAccident || m.ePolitie) continue;
                    if (m.x > 50 && m.x < 97 && m.y > 6 && m.y < 21) { intersectieLibera = false; break; }
                }
                if (intersectieLibera) {
                    if (stareSemafoare == 2) { stareSemafoare = 0; verdeNS = true; radarMsg = "Intersectie degajata. Semafor: VERDE pe Nord-Sud."; } 
                    else if (stareSemafoare == 3) { stareSemafoare = 1; verdeEW = true; radarMsg = "Intersectie degajata. Semafor: VERDE pe Est-Vest."; }
                }
            }

            // --- MASINA DE POLITIE AI ---
            if (stareAccident == 1) {
                bool politieAjuns = false;
                for(auto& m : flota) { if (m.ePolitie && m.y <= 11) { politieAjuns = true; } }
                if (politieAjuns) { stareAccident = 2; timerPolitie = 0; radarMsg = "POLITIA DIRIJEAZA! Ambele sensuri ocolesc zona blocata."; }
            } else if (stareAccident == 2) {
                timerPolitie++; if (timerPolitie > 35) { timerPolitie = 0; bandaDirijataPolitie++; if (bandaDirijataPolitie > 4) bandaDirijataPolitie = 1; }
            } else if (stareAccident == 3) {
                bool politieDusa = true;
                for (auto& m : flota) { if (m.ePolitie && m.y > 2) politieDusa = false; }
                if (politieDusa) {
                    bool intersectieLibera = true;
                    for (auto& m : flota) {
                        if (m.ePolitie) continue;
                        if (m.x > 50 && m.x < 97 && m.y > 6 && m.y < 21) { intersectieLibera = false; break; }
                    }
                    if (intersectieLibera) {
                        stareAccident = 0; stareSemafoare = 0; verdeNS = true; verdeEW = false;
                        radarMsg = "Trafic complet reluat pe Verde NS.";
                        flota.erase(remove_if(flota.begin(), flota.end(), [](const MasinaInt& m) { return m.ePolitie; }), flota.end());
                    }
                }
            }

            // --- SPAWNER ---
            if (cadruTimp % 7 == 0) {
                int dirIntrare = rand() % 4 + 1; int banda = rand() % 2; int intentie = rand() % 3 - 1; 
                if (banda == 0 && intentie == -1) intentie = 0;
                if (banda == 1 && intentie == 1) intentie = 0;
                
                // Am sters interdictiile care opreau generarea masinilor cand semaforul era rosu.
                bool locLiber = true;

                MasinaInt n; n.asteapta = false; n.eAccident = false; n.ePolitie = false; n.aOcolit = false; n.tipRuta = intentie;
                if (dirIntrare == 1) { 
                    n.dir = 1; n.x = 0;
                    if (banda == 0) { n.y = 18; if (intentie == 1) { n.xTurn = 59; n.yTurn = 18; } } else { n.y = 15; if (intentie == -1){ n.xTurn = 77; n.yTurn = 15; } }
                } else if (dirIntrare == 2) { 
                    n.dir = 2; n.y = 0;
                    if (banda == 0) { n.x = 59; if (intentie == 1) { n.xTurn = 59; n.yTurn = 10; } } else { n.x = 68; if (intentie == -1){ n.xTurn = 68; n.yTurn = 15; } }
                } else if (dirIntrare == 3) { 
                    n.dir = 3; n.x = 150;
                    if (banda == 0) { n.y = 10; if (intentie == 1) { n.xTurn = 86; n.yTurn = 10; } } else { n.y = 13; if (intentie == -1){ n.xTurn = 68; n.yTurn = 13; } }
                } else if (dirIntrare == 4) { 
                    n.dir = 4; n.y = 27; 
                    if (banda == 0) { n.x = 86; if (intentie == 1) { n.xTurn = 86; n.yTurn = 18; } } else { n.x = 77; if (intentie == -1){ n.xTurn = 77; n.yTurn = 13; } }
                }
                
                // Verificam doar sa nu se suprapuna in locul exact de spawn!
                for (auto& m : flota) { if (abs(m.x - n.x) <= 4 && abs(m.y - n.y) <= 1) locLiber = false; }
                if (locLiber) flota.push_back(n);
            }

            int accY = -1; int polY = -1;
            for (auto& m : flota) { if (m.eAccident) accY = m.y; if (m.ePolitie) polY = m.y; }

            // --- LOGICA ---
            for (size_t i = 0; i < flota.size(); i++) {
                MasinaInt& m = flota[i]; bool poateAvansa = true;
                if (m.eAccident) continue; 
                
                if (m.ePolitie) {
                    if (stareAccident == 1) { if (m.y <= 11) poateAvansa = false; else poateAvansa = true; } 
                    else if (stareAccident == 2) poateAvansa = false;
                    else if (stareAccident == 3) { m.dir = 4; poateAvansa = true; }
                }

                int dirInitiala = (m.dir == 1 && m.y>=15 && m.y<=18) ? 1 : (m.dir == 2 && m.x>=59 && m.x<=68) ? 2 : 
                                  (m.dir == 3 && m.y>=10 && m.y<=13) ? 3 : (m.dir == 4 && m.x>=77 && m.x<=86) ? 4 : m.dir;

                if (!m.ePolitie) {
                    bool areVerdeLocal = false;
                    if (stareAccident == 0) {
                        if ((dirInitiala == 2 || dirInitiala == 4) && verdeNS) areVerdeLocal = true;
                        if ((dirInitiala == 1 || dirInitiala == 3) && verdeEW) areVerdeLocal = true;
                        if (dirInitiala == 1 && m.x > 50) areVerdeLocal = true;
                        if (dirInitiala == 2 && m.y > 6)  areVerdeLocal = true;
                        if (dirInitiala == 3 && m.x < 97) areVerdeLocal = true;
                        if (dirInitiala == 4 && m.y < 21) areVerdeLocal = true;
                    } else if (stareAccident == 2) {
                        if (dirInitiala == bandaDirijataPolitie) areVerdeLocal = true; 
                        if (m.x > 54 && m.x < 96 && m.y > 7 && m.y < 20) areVerdeLocal = true; 
                    } else if (stareAccident == 3 || stareAccident == 4) {
                        if (m.x > 54 && m.x < 96 && m.y > 7 && m.y < 20) areVerdeLocal = true; 
                    }

                    if (m.dir == 1 && m.x == 50 && !areVerdeLocal) poateAvansa = false; 
                    if (m.dir == 2 && m.y == 6  && !areVerdeLocal) poateAvansa = false; 
                    if (m.dir == 3 && m.x == 97 && !areVerdeLocal) poateAvansa = false; 
                    if (m.dir == 4 && m.y == 21 && !areVerdeLocal) poateAvansa = false; 

                    if (m.dir == 2 && stareAccident == 2 && m.x == 68 && accY != -1 && m.y == accY - 2) {
                        bool bandaLibera = true;
                        for(auto& alta : flota) { if (&alta != &m && alta.x == 59 && abs(alta.y - m.y) <= 3) bandaLibera = false; }
                        if (bandaLibera) { m.x = 59; m.aOcolit = true; } else { poateAvansa = false; }
                    }
                    if (m.dir == 2 && m.aOcolit && m.x == 59 && accY != -1 && m.y == accY + 3 && m.tipRuta == 0) {
                        bool bandaLibera = true;
                        for(auto& alta : flota) { if (&alta != &m && alta.x == 68 && abs(alta.y - m.y) <= 3) bandaLibera = false; }
                        if (bandaLibera) { m.x = 68; m.aOcolit = false; }
                    }
                    if (m.dir == 4 && stareAccident == 2 && m.x == 77 && polY != -1 && m.y == polY + 2) {
                        bool bandaLibera = true;
                        for(auto& alta : flota) { if (&alta != &m && alta.x == 86 && abs(alta.y - m.y) <= 3) bandaLibera = false; }
                        if (bandaLibera) { m.x = 86; m.aOcolit = true; } else { poateAvansa = false; }
                    }
                    if (m.dir == 4 && m.aOcolit && m.x == 86 && polY != -1 && m.y == polY - 3 && m.tipRuta == 0) {
                        bool bandaLibera = true;
                        for(auto& alta : flota) { if (&alta != &m && alta.x == 77 && abs(alta.y - m.y) <= 3) bandaLibera = false; }
                        if (bandaLibera) { m.x = 77; m.aOcolit = false; }
                    }
                }

                int nx = m.x, ny = m.y;
                if(m.dir == 1) nx++; else if(m.dir == 2) ny++; else if(m.dir == 3) nx--; else if(m.dir == 4) ny--;
                
                for (size_t j = 0; j < flota.size(); j++) {
                    if (i == j) continue;
                    if (!m.ePolitie) { 
                        if (flota[j].eAccident || (stareAccident == 2 && flota[j].ePolitie)) {
                            if (ny == flota[j].y && abs(nx - flota[j].x) <= 3) poateAvansa = false;
                            if (nx == flota[j].x && abs(ny - flota[j].y) <= 1) poateAvansa = false;
                        } else {
                            if (m.dir == flota[j].dir) {
                                if (m.dir == 1 && ny == flota[j].y && flota[j].x >= nx && flota[j].x - nx <= 4) poateAvansa = false;
                                if (m.dir == 2 && nx == flota[j].x && flota[j].y >= ny && flota[j].y - ny <= 2) poateAvansa = false;
                                if (m.dir == 3 && ny == flota[j].y && nx >= flota[j].x && nx - flota[j].x <= 4) poateAvansa = false;
                                if (m.dir == 4 && nx == flota[j].x && ny >= flota[j].y && ny - flota[j].y <= 2) poateAvansa = false;
                            } else {
                                if (ny == flota[j].y && abs(nx - flota[j].x) < 3) { poateAvansa = false; }
                            }
                        }
                    }
                }
                m.asteapta = !poateAvansa;

                if (poateAvansa) {
                    if (m.tipRuta != 0 && m.x == m.xTurn && m.y == m.yTurn) {
                        if (m.dir == 1) { m.dir = (m.tipRuta == 1) ? 2 : 4; }
                        else if (m.dir == 2) { m.dir = (m.tipRuta == 1) ? 3 : 1; }
                        else if (m.dir == 3) { m.dir = (m.tipRuta == 1) ? 4 : 2; }
                        else if (m.dir == 4) { m.dir = (m.tipRuta == 1) ? 1 : 3; }
                        m.tipRuta = 0; 
                    }
                    if (m.dir == 1) m.x++; else if (m.dir == 2) m.y++; else if (m.dir == 3) m.x--; else if (m.dir == 4) m.y--;
                }
            }
            flota.erase(remove_if(flota.begin(), flota.end(), [](const MasinaInt& m) { return m.x < -3 || m.x > 155 || m.y < -1 || m.y > 32; }), flota.end());

            // --- RANDARE ---
            string pad = TerminalUtils::obtinePadding(153); 
            string cadru = "\033[1;1H\n\n"; 
            
            cadru += pad + string(BLUE) + "=========================================================================================================================================================\n" + string(RESET);
            cadru += pad + string(GREEN) + "   MODUL 2: MEGA INTERSECTIE - OCOLIRI INTELIGENTE SI POLITIE CINEMATOGRAFICA \n" + string(RESET);
            cadru += pad + string(BLUE) + "=========================================================================================================================================================\n" + string(RESET);

            string semNS = (stareAccident > 0) ? "(!)" : ((stareSemafoare==2 || stareSemafoare==3) ? "(G)" : (verdeNS ? "(V)" : "(R)"));
            string semEW = (stareAccident > 0) ? "(!)" : ((stareSemafoare==2 || stareSemafoare==3) ? "(G)" : (verdeEW ? "(V)" : "(R)"));

            for (int y = 0; y < hartaGoala.size(); y++) {
                string l = hartaGoala[y];
                if (y == 7)  l.replace(70, 3, semNS); 
                if (y == 21) l.replace(70, 3, semNS); 
                if (y == 16) l.replace(50, 3, semEW); 
                if (y == 11) l.replace(100, 3, semEW); 
                for (auto& m : flota) {
                    if (y == m.y && m.x >= 0 && m.x + 3 <= l.length()) {
                        string f = m.eAccident ? "[X]" : (m.ePolitie ? "[P]" : (m.dir == 1 ? "[>]" : (m.dir == 2 ? "[v]" : (m.dir == 3 ? "[<]" : "[^]"))));
                        l.replace(m.x, 3, f);
                    }
                }
                l = aplicaCuloriInt(l, cadruTimp % 4 < 2);
                cadru += pad + l + "\n"; 
            }
            
            cadru += pad + "---------------------------------------------------------------------------------------------------------------------------------------------------------\n";
            cadru += pad + " LEGENDA: " + string(MAGENTA) + "[>] [<] [v] [^]" + RESET + " Auto | " + string(RED) + "[X]" + RESET + " Accident | " + string(BLUE) + "[P]" + RESET + " Politie | " + string(GREEN) + "(V)" + string(RED) + "(R)" + string(YELLOW) + "(G)" + RESET + " Semafoare Live | " + string(YELLOW) + "(!)" + RESET + " Semafoare Anulate\n";
            cadru += pad + " SISTEME: " + string(CYAN) + "Hitbox 2D" + RESET + " (Anti-ghosting) | " + string(CYAN) + "Bypass Dublu" + RESET + " (Ambele sensuri ocolesc) | " + string(CYAN) + "All-Red Phase" + RESET + " (Degajare la verde)\n";
            cadru += pad + "---------------------------------------------------------------------------------------------------------------------------------------------------------\n";
            cadru += pad + " COMENZI: [1] Verde N-S  [2] Verde E-V  [3] Genereaza Accident Realist  [4] Elibereaza Intersectia (Politia pleaca)\n";
            cadru += pad + "---------------------------------------------------------------------------------------------------------------------------------------------------------\n";
            
            string sageataPolitie = "";
            if (stareAccident == 2) {
                if (bandaDirijataPolitie == 1) sageataPolitie = string(CYAN) + " [Dirijare: Lasa Vestul]" + string(RESET);
                if (bandaDirijataPolitie == 2) sageataPolitie = string(MAGENTA) + " [Dirijare: Lasa Nordul sa ocoleasca]" + string(RESET);
                if (bandaDirijataPolitie == 3) sageataPolitie = string(YELLOW) + " [Dirijare: Lasa Estul]" + string(RESET);
                if (bandaDirijataPolitie == 4) sageataPolitie = string(GREEN) + " [Dirijare: Lasa Sudul sa ocoleasca]" + string(RESET);
            }
            cadru += pad + " RADAR: " + string(YELLOW) + radarMsg + string(RESET) + sageataPolitie + "\033[K\n";
            int op = 0; for(auto& m : flota) if(m.asteapta && !m.ePolitie) op++;
            string statusMsg = (op > 0 ? string(RED) + to_string(op) + " masini in coloana." : string(GREEN) + "Trafic fluid.");
            cadru += pad + " STATUS: " + statusMsg + string(RESET) + "\033[K\n";
            cadru += pad + string(RED) + " Apasati [q] pentru intoarcere in MENIUL PRINCIPAL." + string(RESET) + "\033[K\n";
            cout << cadru << flush; this_thread::sleep_for(chrono::milliseconds(60));
        }
        TerminalUtils::setareTastaturaLive(false);
    }
};