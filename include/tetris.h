#include <time.h>
#include <math.h>
#include <SFML/Graphics.hpp>
#include <vector>

class tetris
{
    public:
        void createWindow();
        void move(bool right);
        void update();
        void rotate();
        void fall();
        sf::Sprite background;
        std::vector<sf::Sprite> tetrominos;
        bool gameEnded;
        int points;
    private:
        int plansza[24][15];
        int tetromino[3][3];
        sf::Texture backgroundText;
        sf::Texture tetrominoText;
        sf::Sprite temp;
        void generateTetromino();
        void checkCollisionWall();
        bool checkCollisionPlace();
        void forceUpdate();
        void checkRows();
        bool checkRow(int i);
        sf::Vector2f currentTetrominoPos;
        int tick;
};