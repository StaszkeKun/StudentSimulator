#include "chromedino.h"

void chromedino::createWindow()
{
    backgroundText.loadFromFile("./texture/placeholder.png");
    dinoText.loadFromFile("./texture/dino.png");
    cactusText.loadFromFile("./texture/cactus.png");
    background.setPosition(800,450);
    background.setOrigin(0.5,0.5);
    background.setTexture(backgroundText);
    background.setScale(800,800);

    dino.setPosition(450,700);
    dino.setOrigin(8,16);
    dino.setTexture(dinoText);
    dino.setScale(4,4);

    cactus.setPosition(1150,700);
    cactus.setOrigin(4,8);
    cactus.setTexture(cactusText);
    cactus.setScale(4,4);

    speed = 1;
    dinoy = 0;
}

void chromedino::tickPass()
{
    if(dino.getPosition().y-dinoy < 700)
    {
        dinoy -= 1.5;
    }else if(dino.getPosition().y-dinoy == 700)
    {
    }else{
        dinoy = 0;
        dino.setPosition(450,700);
    }
    dino.move(0,-dinoy);
    speed *= 1.0005;

    cactus.move(-speed*7-3,0);
    if(cactus.getPosition().x <= 400) cactus.setPosition(1200,700);

    if(dino.getGlobalBounds().intersects(cactus.getGlobalBounds()))
    {
        gameEnded = true;
        points = (int)(speed*7);
    }
}

void chromedino::jump()
{
    if(dino.getPosition().y >= 700) dinoy = 15;
}

void chromedino::fall()
{
    dinoy = -15;
}