#include <SFML/Graphics.hpp>
#include <iostream>

class chromedino
{
    public:
        void createWindow();
        void tickPass();
        void jump();
        void fall();
        sf::Sprite background;
        sf::Sprite dino;
        sf::Sprite cactus;
        bool gameEnded = false;
        int points;
    private:
        sf::Texture backgroundText;
        sf::Texture dinoText;
        sf::Texture cactusText;
        float speed;
        float dinoy;
};