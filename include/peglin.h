#include <vector>
#include <SFML/Graphics.hpp>
#include <math.h>
#include <iostream>

class peglin{
    public:
        void createWindow();
        void shoot(int x, int y);
        void update();
        std::vector<sf::Sprite> obstacles;
        sf::Sprite background;
        sf::Sprite ball;
        bool gameEnded;
        int points;
    private:
        sf::Texture backgroundText;
        sf::Texture ballText;
        sf::Sprite temp;
        sf::Vector2f ballV;
        bool shot;
};