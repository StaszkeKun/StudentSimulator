#include <string>
#include <fstream>
#include <iostream>

class save
{
    public:
        std::string name;

        int pkt_analiza;
        int pkt_fizyka;
        int pkt_informatyka;
        int pkt_metale;
        int pkt_programowanie;
        int pkt_algebra;
        int pkt_chemia;

        int motherlyLove;
        int money;
        int hunger;
        int sleep;
        int day;
        int hour;
        void saveFile();
        void loadFile(std::string name);
        save(std::string name);

        bool lost;
};