#include <SFML/Graphics.hpp>
#include <iostream>

class mama{
    public:
        sf::Text dialog1;
        sf::Text dialog2;
        sf::Text dialog3;
        sf::Text dialog4;
        sf::Text response1;
        sf::Text response2;
        sf::Text response3;
        sf::Text response4;
        sf::Sprite mainBox;
        sf::Sprite dialogBox1;
        sf::Sprite responseBox1;
        sf::Sprite dialogBox2;
        sf::Sprite responseBox2;
        sf::Sprite dialogBox3;
        sf::Sprite responseBox3;
        sf::Sprite dialogBox4;
        sf::Sprite responseBox4;
        void createWindow();
        void tickPass();
        bool gameEnded;
    private:
        int tick = 0;
        int talkProgress = 0;
        sf::Font font;
        void endGame();
};