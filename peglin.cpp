#include "peglin.h"

void peglin::update()
{
    if(shot)
    {
        for(int i=0; i<obstacles.size(); i++)
        {
            int x = ball.getPosition().x - obstacles[i].getPosition().x;
            int y = ball.getPosition().y - obstacles[i].getPosition().y;
            float dist = sqrt(x*x+y*y);
            if(dist <= 24)
            {
                float newX = x/dist;
                float newY = y/dist;
                ballV = sf::Vector2f(8*newX, 8*newY);
            }
        }

        if(ball.getPosition().x < 632 || ball.getPosition().x > 632+336) ballV = sf::Vector2f(-ballV.x,ballV.y);
        if(ball.getPosition().y < 50) ballV = sf::Vector2f(ballV.x,-ballV.y);
        if(ballV.x == 0) ballV.x = 8;

        ballV.y += 1;
    }else
    {
        if(ball.getPosition().x < 616) ballV = sf::Vector2f(4,0);
        else if(ball.getPosition().x > 616+328) ballV = sf::Vector2f(-4,0);
    }
    ball.move(ballV);

    //0 616-680 830-850
    //2 702-766 830-850
    //3 770-834 830-850
    //2 836-900 830-850
    //0 920-984 830-850
    if(sf::FloatRect(616,810,64,20).intersects(ball.getGlobalBounds()) || sf::FloatRect(920,810,64,20).intersects(ball.getGlobalBounds()))
    {
        gameEnded = true;
        points = -100;
    }

    if(sf::FloatRect(702,810,64,20).intersects(ball.getGlobalBounds()) || sf::FloatRect(836,810,64,20).intersects(ball.getGlobalBounds()))
    {
        gameEnded = true;
        points = -100*-1;
    }

    if(sf::FloatRect(770,810,64,20).intersects(ball.getGlobalBounds()))
    {
        gameEnded = true;
        points = -100*-2;
    }

}

void peglin::shoot(int x, int y)
{
    if(!shot)
    {
        shot = true;
        float tempX, tempY, length;
        tempX = x-ball.getPosition().x;
        tempY = y-ball.getPosition().y;
        length = sqrt(tempX*tempX+tempY*tempY);
        tempX /= length;
        tempY /= length;
        ballV = sf::Vector2f(8*tempX,8*tempY);
    }
}

void peglin::createWindow()
{
    backgroundText.loadFromFile("./texture/peglinback.png");
    ballText.loadFromFile("./texture/ball.png");

    background.setOrigin(50,50);
    background.setPosition(800,450);
    background.setScale(8,8);
    background.setTexture(backgroundText);

    shot = false;
    gameEnded = false;
    ballV = sf::Vector2f(4,0);

    ball.setOrigin(2,2);
    ball.setTexture(ballText);
    ball.setPosition(616, 58);
    ball.setScale(4,4);
    temp.setTexture(ballText);
    temp.setScale(8,8);
    temp.setColor(sf::Color::Black);
    temp.setOrigin(2,2);
    for(int i=0; i<3; i++)
    {
        temp.setPosition(616+8+(i+1)*352/4, 200);
        obstacles.push_back(temp);
    }

    for(int i=0; i<5; i++)
    {
        temp.setPosition(616+8+(i+1)*352/6, 250);
        obstacles.push_back(temp);
    }

    for(int i=0; i<1; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(1+1), 300);
        obstacles.push_back(temp);
    }

    for(int i=0; i<2; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(2+1), 350);
        obstacles.push_back(temp);
    }

    for(int i=0; i<3; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(3+1), 400);
        obstacles.push_back(temp);
    }

    for(int i=0; i<4; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(4+1), 450);
        obstacles.push_back(temp);
    }

    for(int i=0; i<2; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(2+1), 500);
        obstacles.push_back(temp);
    }

    for(int i=0; i<3; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(3+1), 550);
        obstacles.push_back(temp);
    }

    for(int i=0; i<5; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(5+1), 600);
        obstacles.push_back(temp);
    }

    for(int i=0; i<2; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(2+1), 650);
        obstacles.push_back(temp);
    }

    for(int i=0; i<4; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(4+1), 800);
        obstacles.push_back(temp);
    }

    for(int i=0; i<4; i++)
    {
        temp.setPosition(616+8+(i+1)*352/(4+1), 832);
        obstacles.push_back(temp);
    }
}