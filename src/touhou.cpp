#include "touhou.h"

void touhou::generateBullets()
{
    srand(time(NULL));

    int type = rand()%4;
    Bullet temp;
    temp.sprite.setTexture(playerText);
    temp.sprite.setColor(sf::Color::Red);
    temp.sprite.setOrigin(2,2);
    temp.sprite.setScale(4,4);
    switch (type)
    {
        case 0:
        {
            int n = 2*(1+rand()%16);
            for(int i=0; i<n; i++)
            {
                temp.sprite.setPosition(spawnerPos.x,spawnerPos.y);
                float x = cos((((float)i/n)*360)*(M_PI/180));
                float y = sin((((float)i/n)*360)*(M_PI/180));
                float len = sqrt(x*x+y*y);
                x /= len;
                y /= len;
                temp.velocity = sf::Vector2f(4*x,4*y);
                bullets.push_back(temp);
                points++;
            }
        }
        break;
        case 1:
        {
            int n = 2*(1+rand()%16);
            for(int i=0; i<n; i++)
            {
                temp.sprite.setPosition(spawnerPos.x + cos((((float)i/n)*360)*(M_PI/180)) * 64, spawnerPos.y + sin((((float)i/n)*360)*(M_PI/180)) * 64);
                
                sf::Vector2f bulletToPlayer = player.getPosition() - temp.sprite.getPosition();
                float len = sqrt(bulletToPlayer.x*bulletToPlayer.x+bulletToPlayer.y*bulletToPlayer.y);
                bulletToPlayer.x /= len;
                bulletToPlayer.y /= len;
                bulletToPlayer.x *= 4;
                bulletToPlayer.y *= 4;
                temp.velocity = bulletToPlayer;
                bullets.push_back(temp);
                points++;
            }
        }
        break;
        case 2:
        {
            int n = 2*(1+rand()%6);
            for(int i=0; i<n; i++)
            {
                temp.sprite.setPosition(564 + ((float)i/(n-1))*472 , 250);
                
                sf::Vector2f bulletToPlayer = player.getPosition() - temp.sprite.getPosition();
                float len = sqrt(bulletToPlayer.x*bulletToPlayer.x+bulletToPlayer.y*bulletToPlayer.y);
                bulletToPlayer.x /= len;
                bulletToPlayer.y /= len;
                bulletToPlayer.x *= 4;
                bulletToPlayer.y *= 4;
                temp.velocity = bulletToPlayer;
                bullets.push_back(temp);
                points++;
            }
        }
        break;
        case 3:
        {
            int n = 2*(1+rand()%16);
            for(int i=0; i<n; i++)
            {
                temp.sprite.setPosition(spawnerPos.x + cos((((float)i/n)*360)*(M_PI/180)) * 64, spawnerPos.y + sin((((float)i/n)*360)*(M_PI/180)) * 64);
                
                float x;

                if(i%2 == 0) x=1;
                else x=-1;

                float y = 4;
                float len = sqrt(x*x+y+y);
                temp.velocity = sf::Vector2f(4*(x/len), 4*(y/len));
                bullets.push_back(temp);
                points++;
            }
        }
        break;
    }
}

void touhou::createWindow()
{
    gameEnded = false;
    points = 0;

    playerText.loadFromFile("./texture/ball.png");
    backgroundText.loadFromFile("./texture/touhouback.png");

    bullets.clear();

    player.setTexture(playerText);
    player.setOrigin(2,2);
    player.setScale(2,2);
    player.setPosition(800,800);
    spawnerPos = sf::Vector2f(800,250);

    background.setTexture(backgroundText);
    background.setOrigin(50,50);
    background.setScale(8,8);
    background.setPosition(800,450);
}

void touhou::update()
{
    player.move(4*(-controls[2]+controls[3]), 4*(-controls[0]+controls[1]));
    if(player.getPosition().x > 1036) player.setPosition(1036, player.getPosition().y);
    if(player.getPosition().x < 564) player.setPosition(564, player.getPosition().y);
    if(player.getPosition().y > 830) player.setPosition(player.getPosition().x, 830);
    if(player.getPosition().y < 70) player.setPosition(player.getPosition().x, 70);

    for(int i=0; i<bullets.size(); i++)
    {
        bullets[i].sprite.move(bullets[i].velocity);
        if(!sf::FloatRect(564,70,472,760).intersects(bullets[i].sprite.getGlobalBounds()))
        {
            bullets.erase(bullets.begin()+i);
            i--;
        }
        if(player.getGlobalBounds().intersects(bullets[i].sprite.getGlobalBounds())) gameEnded = true;
    }

    if(clock.getElapsedTime().asMilliseconds() >= 1000)
    {
        generateBullets();
        clock.restart();
    }
}