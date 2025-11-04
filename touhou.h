#include <SFML/Graphics.hpp>
#include <vector>
#include <time.h>
#include <math.h>

struct Bullet
{
    sf::Sprite sprite;
    sf::Vector2f velocity;
};

class touhou
{
    public:
        bool gameEnded;
        int points;
        std::vector<Bullet> bullets;
        sf::Sprite background;
        sf::Sprite player;
        void createWindow();
        void update();
        int controls[4];
    private:
        sf::Texture backgroundText;
        sf::Texture playerText;
        sf::Vector2f spawnerPos;
        void generateBullets();
        sf::Clock clock;
};