#include <SFML/Graphics.hpp>
#include <iostream>
#include <time.h>

class watersort
{
    public:
        void createWindow();
        void selectVial(int x, int y, bool release);
        void moveVial(int x, int y);
        sf::Sprite background;
        sf::Sprite fiolki[8];
        bool gameEnded = false;
        int ruchy = 0;
    private:
        sf::Color fiolkacontents[8][7];
        sf::Texture fiolka1Text;
        sf::Texture fiolka2Text;
        sf::Texture fiolka3Text;
        sf::Texture fiolka4Text;
        sf::Texture fiolka5Text;
        sf::Texture fiolka6Text;
        sf::Texture fiolka7Text;
        sf::Texture fiolka8Text;
        sf::Texture backgroundText;
        sf::Uint8* pixels = new sf::Uint8[4*16*4];
        int selectedVial = 0;
        void createTexture();
        void updateTexture(int vial);
        void transferLiquid(int fiolka1, int fiolka2);
        void randomize();
        void checkForWin();
};