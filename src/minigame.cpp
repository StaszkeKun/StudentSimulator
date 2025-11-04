#include "minigame.h"

void minigame::createGame()
{
    switch(gameType)
    {
        case 'F':
            wormsWindText.loadFromFile("./texture/windmeter.png");
            wormsy.windMeter.setTexture(wormsWindText);
            wormsy.createWindow();
            shapes.push_back(wormsy.map);
            shapes.push_back(wormsy.p1);
            shapes.push_back(wormsy.p2);
            shapes.push_back(wormsy.missile);
            shapes.push_back(wormsy.crosshair);
            shapes.push_back(wormsy.windMeter);
            texts.push_back(wormsy.h1Text);
            texts.push_back(wormsy.h2Text);
            texts.push_back(wormsy.windText);
            break;
        case 't':
            mamaBoxText.loadFromFile("./texture/maindialogbox.png");
            mamaDialogText.loadFromFile("./texture/responsebox.png");
            mamaSMS.dialogBox1.setTexture(mamaDialogText);
            mamaSMS.dialogBox2.setTexture(mamaDialogText);
            mamaSMS.dialogBox3.setTexture(mamaDialogText);
            mamaSMS.dialogBox4.setTexture(mamaDialogText);
            mamaSMS.responseBox1.setTexture(mamaDialogText);
            mamaSMS.responseBox2.setTexture(mamaDialogText);
            mamaSMS.responseBox3.setTexture(mamaDialogText);
            mamaSMS.responseBox4.setTexture(mamaDialogText);
            mamaSMS.mainBox.setTexture(mamaBoxText);
            mamaSMS.createWindow();
            shapes.push_back(mamaSMS.mainBox);
            shapes.push_back(mamaSMS.dialogBox1);
            shapes.push_back(mamaSMS.dialogBox2);
            shapes.push_back(mamaSMS.dialogBox3);
            shapes.push_back(mamaSMS.dialogBox4);
            shapes.push_back(mamaSMS.responseBox1);
            shapes.push_back(mamaSMS.responseBox2);
            shapes.push_back(mamaSMS.responseBox3);
            shapes.push_back(mamaSMS.responseBox4);
            texts.push_back(mamaSMS.dialog1);
            texts.push_back(mamaSMS.dialog2);
            texts.push_back(mamaSMS.dialog3);
            texts.push_back(mamaSMS.dialog4);
            texts.push_back(mamaSMS.response1);
            texts.push_back(mamaSMS.response2);
            texts.push_back(mamaSMS.response3);
            texts.push_back(mamaSMS.response4);
            break;
        case 'C':
            watersortgra.createWindow();
            shapes.push_back(watersortgra.background);
            shapes.push_back(watersortgra.background);
            shapes.push_back(watersortgra.fiolki[0]);
            shapes.push_back(watersortgra.fiolki[1]);
            shapes.push_back(watersortgra.fiolki[2]);
            shapes.push_back(watersortgra.fiolki[3]);
            shapes.push_back(watersortgra.fiolki[4]);
            shapes.push_back(watersortgra.fiolki[5]);
            shapes.push_back(watersortgra.fiolki[6]);
            shapes.push_back(watersortgra.fiolki[7]);
            break;
        case 'P':
            snakegra.createWindow();
            shapes.push_back(snakegra.plansza);
            break;
        case 'I':
            dinogra.createWindow();
            shapes.push_back(dinogra.background);
            shapes.push_back(dinogra.dino);
            shapes.push_back(dinogra.cactus);
            break;
        case 'M':
            bartendergra.createWindow();
            shapes.push_back(bartendergra.progress);
            shapes.push_back(bartendergra.shelf);
            for(int i=0; i<32; i++) shapes.push_back(bartendergra.skladniki[i]);
            texts.push_back(bartendergra.amountText);
            texts.push_back(bartendergra.scoreText);
            shapes.push_back(bartendergra.effect);
            break;
        case 'm':
            peglingra.createWindow();
            shapes.push_back(peglingra.background);
            shapes.push_back(peglingra.ball);
            for(int i=0; i<peglingra.obstacles.size(); i++) shapes.push_back(peglingra.obstacles[i]);
            break;
        case 'A':
            tetrisgra.createWindow();
            shapes.push_back(tetrisgra.background);
            for(int i=0; i<tetrisgra.tetrominos.size(); i++) shapes.push_back(tetrisgra.tetrominos[i]);
            break;
        case 'a':
            touhougra.createWindow();
            shapes.push_back(touhougra.background);
            shapes.push_back(touhougra.player);
            for(int i=0; i<touhougra.bullets.size(); i++) shapes.push_back(touhougra.bullets[i].sprite);
            break;
    }
}

void minigame::setMinigameType(char type)
{
    gameType = type;
    playing = true;
    shapes.clear();
    texts.clear();
    createGame();
}

void minigame::endGame()
{
    gameType = '0';
    shapes.clear();
    texts.clear();
}

void minigame::progressGame()
{
    switch(gameType)
    {
        case 'F':
            if(mouseHeld) wormsy.shoot(sf::Vector2f(mousePosX, mousePosY), tick.getElapsedTime().asSeconds(), false);
            wormsy.updatePhysics();
            shapes.clear();
            texts.clear();
            shapes.push_back(wormsy.map);
            shapes.push_back(wormsy.p1);
            shapes.push_back(wormsy.p2);
            shapes.push_back(wormsy.missile);
            shapes.push_back(wormsy.crosshair);
            shapes.push_back(wormsy.windMeter);
            texts.push_back(wormsy.h1Text);
            texts.push_back(wormsy.h2Text);
            texts.push_back(wormsy.windText);
            if(wormsy.gameEnded)
            {
                points.points = wormsy.points;
                points.type = 'F';
                wormsy.gameEnded = false;
                endGame();
            }
            break;
        case 't':
            mamaSMS.tickPass();
            shapes.clear();
            texts.clear();
            shapes.push_back(mamaSMS.mainBox);
            shapes.push_back(mamaSMS.dialogBox1);
            shapes.push_back(mamaSMS.dialogBox2);
            shapes.push_back(mamaSMS.dialogBox3);
            shapes.push_back(mamaSMS.dialogBox4);
            shapes.push_back(mamaSMS.responseBox1);
            shapes.push_back(mamaSMS.responseBox2);
            shapes.push_back(mamaSMS.responseBox3);
            shapes.push_back(mamaSMS.responseBox4);
            texts.push_back(mamaSMS.dialog1);
            texts.push_back(mamaSMS.dialog2);
            texts.push_back(mamaSMS.dialog3);
            texts.push_back(mamaSMS.dialog4);
            texts.push_back(mamaSMS.response1);
            texts.push_back(mamaSMS.response2);
            texts.push_back(mamaSMS.response3);
            texts.push_back(mamaSMS.response4);
            if(mamaSMS.gameEnded)
            {
                mamaSMS.gameEnded = false;
                points.points = 0;
                points.type = 't';
                endGame();
            }
            break;
        case 'C':
            if(watersortgra.gameEnded)
            {
                watersortgra.gameEnded = false;
                points.points = (int)(10000/watersortgra.ruchy);
                points.type = 'C';
                endGame();
            }
            break;
        case 'P':
            snakegra.tick();
            shapes.clear();
            shapes.push_back(snakegra.plansza);
            if(snakegra.gameEnded)
            {
                snakegra.gameEnded = false;
                points.points = snakegra.points;
                points.type = 'P';
                endGame();
            }
            break;
        case 'I':
            dinogra.tickPass();
            texts.clear();
            shapes.clear();
            shapes.push_back(dinogra.background);
            shapes.push_back(dinogra.dino);
            shapes.push_back(dinogra.cactus);
            if(dinogra.gameEnded)
            {
                dinogra.gameEnded = false;
                points.points = dinogra.points;
                points.type = 'I';
                endGame();
            }
            break;
        case 'M':
            bartendergra.pour();
            shapes.clear();
            texts.clear();
            shapes.push_back(bartendergra.progress);
            shapes.push_back(bartendergra.shelf);
            for(int i=0; i<32; i++) shapes.push_back(bartendergra.skladniki[i]);
            texts.push_back(bartendergra.amountText);
            texts.push_back(bartendergra.scoreText);
            shapes.push_back(bartendergra.effect);
            if(bartendergra.gameEnded)
            {
                bartendergra.gameEnded = false;
                points.points = bartendergra.points;
                points.type = 'M';
                endGame();
            }
            break;
        case 'm':
            peglingra.update();
            shapes.clear();
            shapes.push_back(peglingra.background);
            shapes.push_back(peglingra.ball);
            for(int i=0; i<peglingra.obstacles.size(); i++) shapes.push_back(peglingra.obstacles[i]);
            if(peglingra.gameEnded)
            {
                peglingra.gameEnded = false;
                points.points = peglingra.points;
                points.type = 'm';
                endGame();
            }
            break;
        case 'A':
            tetrisgra.update();
            shapes.clear();
            shapes.push_back(tetrisgra.background);
            for(int i=0; i<tetrisgra.tetrominos.size(); i++) shapes.push_back(tetrisgra.tetrominos[i]);
            if(tetrisgra.gameEnded)
            {
                tetrisgra.gameEnded = false;
                points.points = tetrisgra.points;
                points.type = 'A';
                endGame();
            }
            break;
        case 'a':
            touhougra.update();
            shapes.clear();
            shapes.push_back(touhougra.background);
            shapes.push_back(touhougra.player);
            for(int i=0; i<touhougra.bullets.size(); i++) shapes.push_back(touhougra.bullets[i].sprite);
            if(touhougra.gameEnded)
            {
                touhougra.gameEnded = false;
                points.points = touhougra.points;
                points.type = 'a';
                endGame();
            }
            break;
    }
}

void minigame::processInput(char key)
{
    switch(gameType)
    {
        case 'F':
            switch(key)
            {
                case 'a':
                    wormsy.move(-1);
                    break;
                case 'd':
                    wormsy.move(1);
                    break;
            }
            shapes.clear();
            texts.clear();
            shapes.push_back(wormsy.map);
            shapes.push_back(wormsy.p1);
            shapes.push_back(wormsy.p2);
            shapes.push_back(wormsy.missile);
            shapes.push_back(wormsy.crosshair);
            shapes.push_back(wormsy.windMeter);
            texts.push_back(wormsy.h1Text);
            texts.push_back(wormsy.h2Text);
            texts.push_back(wormsy.windText);
            break;
        case 'P':
            switch(key)
            {
                case 'w':
                    snakegra.dir = 0;
                    break;
                case 'd':
                    snakegra.dir = 1;
                    break;
                case 's':
                    snakegra.dir = 2;
                    break;
                case 'a':
                    snakegra.dir = 3;
                    break;
            }
            break;
        case 'I':
            switch(key)
            {
                case 'w':
                    dinogra.jump();
                    break;
                case 's':
                    dinogra.fall();
                    break;
            }
            break;
        case 'A':
            switch(key)
            {
                case 'r':
                case 'w':
                    tetrisgra.rotate();
                    break;
                case 'a':
                    tetrisgra.move(false);
                    break;
                case 'd':
                    tetrisgra.move(true);
                    break;
                case 's':
                    tetrisgra.fall();
                    break;
            }
            shapes.clear();
            shapes.push_back(tetrisgra.background);
            for(int i=0; i<tetrisgra.tetrominos.size(); i++) shapes.push_back(tetrisgra.tetrominos[i]);
            break;
        case 'a':
            switch(key)
            {
                case 'w':
                    touhougra.controls[0] = 1;
                    break;
                case 'W':
                    touhougra.controls[0] = 0;
                    break;
                case 'a':
                    touhougra.controls[2] = 1;
                    break;
                case 'A':
                    touhougra.controls[2] = 0;
                    break;
                case 'd':
                    touhougra.controls[3] = 1;
                    break;
                case 'D':
                    touhougra.controls[3] = 0;
                    break;
                case 's':
                    touhougra.controls[1] = 1;
                    break;
                case 'S':
                    touhougra.controls[1] = 0;
                    break;
                break;
            }
            break;
    }
}

void minigame::processMouseClick(bool hold)
{
    if(hold) mouseHeld = true;
    else mouseHeld = false;
    switch(gameType)
    {
        case 'F':
            if(hold) tick.restart();
            else wormsy.shoot(sf::Vector2f(mousePosX, mousePosY), tick.restart().asSeconds(), true);
            break;
        case 'C':
            if(hold) watersortgra.selectVial(mousePosX+400, mousePosY+50, false);
            else watersortgra.selectVial(mousePosX+400, mousePosY+50, true);
            break;
        case 'M':
            if(hold)
            {
                bartendergra.mouseHold = true;
                bartendergra.selectElement(mousePosX+400,mousePosY+50);
            }else bartendergra.mouseHold = false;
            break;
        case 'm':
            if(hold) peglingra.shoot(mousePosX+400, mousePosY+50);
            break;
    }
}

void minigame::processMousePosition(float x, float y)
{
    mousePosX = x-400;
    mousePosY = y-50;
    switch(gameType)
    {
        case 'C':
            watersortgra.moveVial(x,y);
            shapes.clear();
            shapes.push_back(watersortgra.background);
            shapes.push_back(watersortgra.fiolki[0]);
            shapes.push_back(watersortgra.fiolki[1]);
            shapes.push_back(watersortgra.fiolki[2]);
            shapes.push_back(watersortgra.fiolki[3]);
            shapes.push_back(watersortgra.fiolki[4]);
            shapes.push_back(watersortgra.fiolki[5]);
            shapes.push_back(watersortgra.fiolki[6]);
            shapes.push_back(watersortgra.fiolki[7]);
            break;
    }
}