#include "snake.h"

void snake::updateTexture()
{
    for(int i=0;i<100; i++)
    {
        for(int j=0;j<100; j++)
        {
            pixels[4*i+400*j] = 0;
            pixels[4*i+400*j+1] = 0;
            pixels[4*i+400*j+2] = 0;
            pixels[4*i+400*j+3] = 255;
        }
    }

    for(int i=0; i<player.size(); i++)
    {
        pixels[4*(int)player[i].x+400*(int)player[i].y] = 255;
        pixels[4*(int)player[i].x+400*(int)player[i].y+1] = 255;
        pixels[4*(int)player[i].x+400*(int)player[i].y+2] = 255;
    }

    pixels[4*(int)food.x+400*(int)food.y] = 255;

    planszaText.update(pixels);
}

void snake::spawnFood()
{
    srand(time(NULL));

    for(int i=0; i<100; i++)
    {
        for(int j=0; j<100; j++)
        {
            foodPossible.push_back(sf::Vector2f(i,j));
        }
    }

    for(int i=0; i<player.size(); i++)
    {
        for(int j=0; j<foodPossible.size(); j++)
        {
            if(foodPossible[j] == player[i])
            {
                foodPossible.erase(foodPossible.begin()+j);
            }
        }
    }

    if(foodPossible.size() == 0)
    {
        endGame();
        return;
    }
    int temp = rand()%foodPossible.size();

    food = foodPossible[temp];
}

void snake::createWindow()
{
    gameEnded = false;
    player.clear();
    player.push_back(sf::Vector2f(50,50));
    planszaText.create(100,100);
    plansza.setOrigin(50,50);
    plansza.setPosition(800,450);
    plansza.setScale(8,8);
    plansza.setTexture(planszaText);
    spawnFood();
    updateTexture();
    ticks = 0;
}

void snake::tick()
{
    if(ticks%2 == 0)
    {
        ticks = 0;
        
        switch(dir)
        {
             case 0:
                if(player[0].y-1 < 0 || player[0].y-1 == player[1].y)
                {
                    endGame();
                    return;
                }
                if(player[0] + sf::Vector2f(0, -1) == food)
                {
                    player.insert(player.begin(), food);
                    spawnFood();
                }else
                {
                    for(int i=player.size()-1; i>0; i--)
                    {
                        player[i] = player[i-1];
                    }
                    player[0] += sf::Vector2f(0,-1);
                }
                break;
            case 1:
                if(player[0].x+1 > 99 || player[0].x+1 == player[1].x)
                {
                    endGame();
                    return;
                }
                if(player[0] + sf::Vector2f(1, 0) == food)
                {
                    player.insert(player.begin(), food);
                    spawnFood();
                }else
                {
                    for(int i=player.size()-1; i>0; i--)
                    {
                        player[i] = player[i-1];
                    }
                    player[0] += sf::Vector2f(1,0);
                }
                break;
            case 2:
                if(player[0].y+1 > 99 || player[0].y+1 == player[1].y)
                {
                    endGame();
                    return;
                }
                if(player[0] + sf::Vector2f(0, 1) == food)
                {
                    player.insert(player.begin(), food);
                    spawnFood();
                }else
                {
                    for(int i=player.size()-1; i>0; i--)
                    {
                        player[i] = player[i-1];
                    }
                    player[0] += sf::Vector2f(0,1);
                }
                break;
            case 3:
                if(player[0].x-1 < 0 || player[0].x-1 == player[1].x)
                {
                    endGame();
                    return;
                }
                if(player[0] + sf::Vector2f(-1, 0) == food)
                {
                    player.insert(player.begin(), food);
                    spawnFood();
                }else
                {
                    for(int i=player.size()-1; i>0; i--)
                    {
                        player[i] = player[i-1];
                    }
                    player[0] += sf::Vector2f(-1,0);
                }
                break;
        }
        updateTexture();

        for(int i=1; i<player.size(); i++)
        {
            if(player[0] == player[i]) endGame();
        }
    }
    ticks++;
}

void snake::endGame()
{
    gameEnded = true;
    points = player.size();
}