#include <SFML/Graphics.hpp>
#include <math.h>
#include <time.h>
#include <iostream>

class worms
{
    public:
        int positions[100][100] = {0};
        sf::Sprite map;
        sf::Sprite p1;
        sf::Sprite p2;
        sf::Sprite missile;
        void createWindow();
        void updatePhysics();
        void move(int side);
        void shoot(sf::Vector2f target, float time, bool release);
        sf::Sprite windMeter;
        sf::Sprite crosshair;
        bool gameEnded = false;
        sf::Text h1Text;
        sf::Text h2Text;
        sf::Text windText;
        int points = -1;
    private:
        void endGame(int value);
        void generateMap();
        void spawnPlayers();
        float clamp(float v, float point);
        float noise(sf::Vector2f st);
        float grad(float v, float start, float stop);
        float dot(sf::Vector2f i, sf::Vector2f xy);
        void demagePlayer(int player, int amount);
        void checkForDeath();
        void nextTurn();
        sf::Vector2f random(int ix, int iy);
        sf::Texture texture;
        sf::Texture playertext;
        sf::Uint8* playerpixels = new sf::Uint8[4];
        sf::Uint8* pixels = new sf::Uint8[100 * 100 * 4];
        sf::Vector2f player1position;
        sf::Vector2f player2position;
        int player1health = 100;
        int player2health = 100;
        bool playerturn = true;
        sf::Vector2f missilepos = sf::Vector2f(-200,-200);
        sf::Vector2f missilespeed;
        sf::Vector2f wind;
        int fallCounter1 = 0;
        int fallCounter2 = 0;
        bool missileFly = false;
        int missilesFired = 0;
        sf::Font font;
};