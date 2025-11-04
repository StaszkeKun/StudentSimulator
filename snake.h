#include <SFML/Graphics.hpp>
#include <vector>
#include <time.h>

class snake
{
    public:
        sf::Sprite plansza;
        void createWindow();
        void tick();
        bool gameEnded = false;
        int dir = 0;
        void endGame();
        int points = 0;
    private:
        std::vector<sf::Vector2f> player;
        std::vector<sf::Vector2f> foodPossible;
        sf::Vector2f food;
        sf::Texture planszaText;
        sf::Uint8* pixels = new sf::Uint8[4*100*100];
        void updateTexture();
        void spawnFood();
        int ticks = 0;
};