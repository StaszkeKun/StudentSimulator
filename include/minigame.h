#include <vector>
#include <SFML/Graphics.hpp>
#include "worms.h"
#include "mama.h"
#include "watersort.h"
#include "snake.h"
#include "chromedino.h"
#include "bartender.h"
#include "peglin.h"
#include "tetris.h"
#include "touhou.h"

struct lastPoints
{
    int points;
    char type;
};

class minigame
{
    public:
        void setMinigameType(char type);
        void progressGame();
        void processInput(char key);
        void processMouseClick(bool hold);
        void processMousePosition(float x, float y);
        std::vector<sf::Sprite> shapes;
        std::vector<sf::Text> texts;
        bool playing = false;
        lastPoints points;
        char gameType;
    private:
        worms wormsy;
        mama mamaSMS;
        watersort watersortgra;
        snake snakegra;
        chromedino dinogra;
        bartender bartendergra;
        peglin peglingra;
        tetris tetrisgra;
        touhou touhougra;
        sf::Texture wormsWindText;
        sf::Texture mamaBoxText;
        sf::Texture mamaDialogText;
        sf::Clock tick;
        float mousePosX;
        float mousePosY;
        void createGame();
        bool mouseHeld = false;
        void endGame();
};