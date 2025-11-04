#include <string>
#include <fstream>
#include "save.h"
#include <iostream>

    void save::saveFile()
    {
        std::ofstream file("saves/"+name+".agh");
        file<<name<<'\n'
        <<pkt_analiza<<'\n'
        <<pkt_fizyka<<'\n'
        <<pkt_informatyka<<'\n'
        <<pkt_metale<<'\n'
        <<pkt_programowanie<<'\n'
        <<pkt_algebra<<'\n'
        <<pkt_chemia<<'\n'
        <<motherlyLove<<'\n'
        <<money<<'\n'
        <<hunger<<'\n'
        <<sleep<<'\n'
        <<day<<'\n'
        <<hour<<'\n'
        <<lost;
        file.close();
    }

    void save::loadFile(std::string filename)
    {
        std::ifstream file("saves/"+filename);
        file>>name
        >>pkt_analiza
        >>pkt_fizyka
        >>pkt_informatyka
        >>pkt_metale
        >>pkt_programowanie
        >>pkt_algebra
        >>pkt_chemia
        >>motherlyLove
        >>money
        >>hunger
        >>sleep
        >>day
        >>hour
        >>lost;
        file.close();
    }

    save::save(std::string input)
    {
        name = input;
        pkt_analiza = 0;
        pkt_fizyka = 0;
        pkt_informatyka = 0;
        pkt_metale = 0;
        pkt_programowanie = 0;
        pkt_algebra = 0;
        pkt_chemia = 0;
        motherlyLove = 100;
        money = 1500;
        hunger = 100;
        sleep = 100;
        day = 0;
        hour = 6;
        lost = false;
    }