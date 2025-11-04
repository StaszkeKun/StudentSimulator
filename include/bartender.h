#include <SFML/Graphics.hpp>
#include <iostream>

class bartender
{
    public:
        void createWindow();
        void pour();
        void selectElement(int x, int y);
        sf::Sprite skladniki[32];
        sf::Sprite shelf;
        sf::Sprite progress;
        sf::Sprite effect;
        sf::Text amountText;
        sf::Text scoreText;
        bool mouseHold;
        int points;
        int gameEnded;
    private:
        void update();
        int selected;
        sf::Texture shelfText;
        sf::Texture progressText;
        sf::Texture effectUranText;
        sf::Texture effectLightningText;
        sf::Texture effectFireText;
        sf::Texture skladnikiText;
        sf::Font font;
        int sklad[32];
        int fill;
        const int CAPACITY = 500;
        int currentEffect = -1;
        sf::Color gold = sf::Color(219,172,52,255);
        sf::Color silver = sf::Color(165,169,180,255);
        sf::Color iron = sf::Color(161,157,148,255);
        sf::Color green = sf::Color::Green;
        sf::Color black = sf::Color::Black;
        sf::Color braz = sf::Color(184,115,51,255);
        sf::Color white = sf::Color::White;
        sf::Color blue = sf::Color::Blue;
        sf::Color red = sf::Color::Red;
      /*"Li", "Be", "C", "Na", "Mg", "Al", "K", "Ca",
        "Ti", "Cr", "Mn", "Fe", "Co", "Ni", "Cu", "Zn",
        "Ga", "Pd", "Ag", "Sn", "Ba", "W", "Os", "Ir",
        "Pt", "Au", "Hg", "Tl", "Pb", "Bi", "U", "Koks"*/
        const sf::Color skladnikiColor[32] = {silver, iron, black, white, silver, silver, iron, iron,
        silver, silver, iron, iron, blue, silver, braz, iron,
        silver, red, silver, silver, iron, silver, silver, silver,
        silver, gold, red, iron, black, iron, green, black};
        const int skladnikiPunkty[31] = {10,10,1,1,5,10,5,5,
        50,5,5,20,30,10,15,10,
        5,25,23,5,5,20,10,10,
        25,27,5,10,15,15,20};
};