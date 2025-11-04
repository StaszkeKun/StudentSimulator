#include "worms.h"

void worms::endGame(int value)
{
    gameEnded = true;
    points = value;
}

sf::Vector2f worms::random(int ix, int iy)
{
    const unsigned w = 8 * sizeof(unsigned);
    const unsigned s = w/2;
    unsigned a = ix;
    unsigned b = iy;
    a *= 328415743;

    b ^= a<<s | a>>w-s;
    b *= 1911520717;

    a ^= b<<s|b>>w-s;
    a *= 2048419325;
    float random = a * (3.14159265 / ~(~0u >> 1));

    return(sf::Vector2f(sin(random), cos(random)));
}

float worms::dot(sf::Vector2f i, sf::Vector2f xy)
{
    sf::Vector2f gradient = random(i.x, i.y);

    float dx = xy.x - (float)i.x;
    float dy = xy.y - (float)i.y;

    return (dx * gradient.x + dy * gradient.y);
}

float worms::clamp(float v, float point)
{
    return v > point ? 1.0 : 0.0;
}

float worms::grad(float v, float start, float stop)
{
    float x = (v-start)/(stop-start);
    if(x<0) return 0;
    else if(x>1) return 1;
    return x;
}

float worms::noise(sf::Vector2f xy)
{
    sf::Vector2f xy0 = sf::Vector2f((int)xy.x, (int)xy.y);
    sf::Vector2f xy1 = xy0+sf::Vector2f(1,1);

    float sx = xy.x - (float)xy0.x;
    float sy = xy.y - (float)xy0.y;

    float n0 = dot(xy0, xy);
    float n1 = dot(sf::Vector2f(xy1.x,xy0.y), xy);
    float ix0 = (n0-n1)*(3.0-sx*2.0)*sx*sx+n0;

    n0 = dot(sf::Vector2f(xy0.x,xy1.y), xy);
    n1 = dot(xy1, xy);
    float ix1 = (n0-n1)*(3.0-sx*2.0)*sx*sx+n0;

    return (ix0-ix1)*(3.0-sy*2.0)*sy*sy+ix0;
}

void worms::generateMap()
{
    int seed;
    float scale = 70;
    float gradStart = 0.4;
    float gradStop = 0.7;
    float gradStrength = 0.1;
    srand(time(NULL));
    seed = rand();

    for(int i=0; i<100; ++i)
    {
        for(int j=0; j<100; ++j)
        {
            float val = 0;
            float freq = 1;
            float amp = 1;

            for(int k=0; k<2; ++k)
            {
                val += noise(sf::Vector2f(i*freq/scale+seed, j*freq/scale+seed))*amp;
                freq *= 2;
                amp /= 2;
            }
            if(val>1)val=1;
            else if(val<-1)val=-1;

            float value = (val+1)*0.5;
            value *= grad((float)j/100, gradStart, gradStop);
            value = clamp(value, gradStrength);

            positions[i][j]= value;

            pixels[4*i+400*j] = (int)(value*255);
            pixels[4*i+400*j+1] = (int)(value*255);
            pixels[4*i+400*j+2] = (int)(value*255);
            pixels[4*i+400*j+3] = 255;
        }
    }
}

void worms::spawnPlayers()
{
    for(int i=1; i<99; i++)
    {
        for(int j=0; j<99; j++)
        {
            if(positions[i][j+1] == 1) 
            {
                player1position = sf::Vector2f(i,j);
                goto player2spawn;
            }
        }
    }
    player2spawn:
    for(int i=1; i<99; i++)
    {
        for(int j=0; j<99; j++)
        {
            if(positions[99-i][j+1] == 1)
            {
                player2position = sf::Vector2f(99-i,j);
                return;
            }
        }
    }
}

void worms::demagePlayer(int player, int amount)
{
    if(player == 1)
    {
        player1health -= amount;
        h1Text.setString(std::to_string(player1health));
    }
    else
    {
        player2health -= amount;
        h2Text.setString(std::to_string(player2health));
    }
    checkForDeath();
}

void worms::checkForDeath()
{
    if(player1health <= 0) endGame(100-player2health);
    else if(player2health <= 0) endGame((int)((100+(1000-missilesFired))*player1health/100));
}

void worms::move(int side)
{
    if(!missileFly)
    {
        if(playerturn)
        {
            if(side == 1)
            {
                if(player1position.x+1 > 99)
                {

                }
                else if(positions[(int)player1position.x+1][(int)player1position.y] != 1) 
                {
                    player1position.x += 1;
                    p1.move(8,0);
                }else if(positions[(int)player1position.x+1][(int)player1position.y-1] != 1)
                {
                    player1position.x += 1;
                    player1position.y -= 1;
                    p1.move(8,-8);
                }
            }else if(side == -1)
            {
                if(player1position.x-1 < 0)
                {

                }
                else if(positions[(int)player1position.x-1][(int)player1position.y] != 1) 
                {
                    player1position.x -= 1;
                    p1.move(-8,0);
                }else if(positions[(int)player1position.x-1][(int)player1position.y-1] != 1)
                {
                    player1position.x -= 1;
                    player1position.y -= 1;
                    p1.move(-8,-8);
                }
            }
            h1Text.setPosition(sf::Vector2f(400+player1position.x*8, 50+player1position.y*8-30));
        }else
        {
            if(side == 1)
            {
                if(player2position.x+1 > 99)
                {

                }
                else if(positions[(int)player2position.x+1][(int)player2position.y] != 1) 
                {
                    player2position.x += 1;
                    p2.move(8,0);
                }else if(positions[(int)player2position.x+1][(int)player2position.y-1] != 1)
                {
                    player2position.x += 1;
                    player2position.y -= 1;
                    p2.move(8,-8);
                }
            }else if(side == -1)
            {
                if(player2position.x-1 < 0)
                {

                }
                else if(positions[(int)player2position.x-1][(int)player2position.y] != 1) 
                {
                    player2position.x -= 1;
                    p2.move(-8,0);
                }else if(positions[(int)player2position.x-1][(int)player2position.y-1] != 1)
                {
                    player2position.x -= 1;
                    player2position.y -= 1;
                    p2.move(-8,-8);
                }
            }
            h2Text.setPosition(sf::Vector2f(400+player2position.x*8, 50+player2position.y*8-30));
        }
    }
}

void worms::shoot(sf::Vector2f target, float time, bool release)
{
    if(release)
    {
        crosshair.setScale(8,8);
        crosshair.setPosition(-20,-20);
    }
    
    if(!missileFly)
    {
        if(playerturn)
        {
            sf::Vector2f playerToMouseV = sf::Vector2f(target.x/8,target.y/8) - player1position;
            if(!release)
            {
                crosshair.setPosition(404+player1position.x*8, 54+player1position.y*8);
                crosshair.setScale(8*(1+time*5),8);
                float rotation = atan2f(playerToMouseV.y, playerToMouseV.x) * (180/M_PI);
                crosshair.setRotation(rotation);
            }
            if(target.x > 0 && target.x < 800 && target.y > 0 && target.y < 800 && release)
            {
                missilepos = player1position;
                float Vlength = sqrt(playerToMouseV.x*playerToMouseV.x+playerToMouseV.y*playerToMouseV.y);
                if (Vlength != 0)
                missilespeed = sf::Vector2f((playerToMouseV.x/Vlength)*(time+0.5), (playerToMouseV.y/Vlength)*(time+0.5));
                missileFly = true;
                missilesFired++;
            }
        }else
        {
            sf::Vector2f playerToMouseV = sf::Vector2f(target.x/8,target.y/8) - player2position;
            if(!release)
            {
                crosshair.setPosition(404+player2position.x*8, 54+player2position.y*8);
                crosshair.setScale(8*(1+time*5),8);
                float rotation = atan2f(playerToMouseV.y, playerToMouseV.x) * (180/M_PI);
                crosshair.setRotation(rotation);
            }
            if(target.x > 0 && target.x < 800 && target.y > 0 && target.y < 800 && release)
            {
                missilepos = player2position;
                float Vlength = sqrt(playerToMouseV.x*playerToMouseV.x+playerToMouseV.y*playerToMouseV.y);
                if (Vlength != 0)
                missilespeed = sf::Vector2f((playerToMouseV.x/Vlength)*(time+0.5), (playerToMouseV.y/Vlength)*(time+0.5));
                missileFly = true;
            }
        }
    }
}

void worms::createWindow()
{
    player1health = 100;
    player2health = 100;
    font.loadFromFile("./texture/font.ttf");
    generateMap();
    texture.create(100,100);
    playertext.create(1,1);
    playerpixels[0] = 255;
    playerpixels[1] = 255;
    playerpixels[2] = 255;
    playerpixels[3] = 255;
    playertext.update(playerpixels);
    texture.update(pixels);
    map.setTexture(texture);
    map.setOrigin(50,50);
    map.setScale(8,8);
    map.setPosition(800,450);
    spawnPlayers();
    p1.setScale(8,8);
    p1.setTexture(playertext);
    p1.setColor(sf::Color::Blue);
    p2.setTexture(playertext);
    p2.setColor(sf::Color::Red);
    p1.setPosition(400+player1position.x*8, 50+player1position.y*8);
    p2.setScale(8,8);
    p2.setPosition(400+player2position.x*8, 50+player2position.y*8);
    missile.setTexture(playertext);
    missile.setScale(12,12);
    missile.setPosition(-20,-20);
    wind = sf::Vector2f(rand()%15-7, rand()%15-7);
    windMeter.setScale(8,8);
    windMeter.setOrigin(windMeter.getTextureRect().width/2, windMeter.getTextureRect().height/2);
    windMeter.setPosition(400+32+8,50+32+8);
    windMeter.setRotation(atan2f(-wind.y, wind.x) * (180/M_PI));
    crosshair.setTexture(playertext);
    crosshair.setOrigin(0,0.5);
    crosshair.setScale(8,8);
    crosshair.setPosition(-20,-20);
    h1Text.setFont(font);
    h1Text.setCharacterSize(20);
    h1Text.setFillColor(sf::Color::White);
    h1Text.setString(std::to_string(player1health));
    h1Text.setOrigin(h1Text.getLocalBounds().width/2,0);
    h1Text.setPosition(sf::Vector2f(400+player1position.x*8, 50+player1position.y*8-30));
    h2Text.setFont(font);
    h2Text.setCharacterSize(20);
    h2Text.setFillColor(sf::Color::White);
    h2Text.setString(std::to_string(player2health));
    h2Text.setOrigin(h2Text.getLocalBounds().width/2,0);
    h2Text.setPosition(sf::Vector2f(400+player2position.x*8, 50+player2position.y*8-30));
    windText.setFont(font);
    windText.setCharacterSize(20);
    windText.setFillColor(sf::Color::White);
    windText.setString(std::to_string((int)(sqrt(wind.x*wind.x+wind.y*wind.y)))+"m/s");
    windText.setOrigin(h2Text.getLocalBounds().width/2,0);
    windText.setPosition(sf::Vector2f(400+32+8,50+32+64));
    points = -1;
    missilesFired = 0;
}

void worms::nextTurn()
{
    missilepos = sf::Vector2f(-200,-200);
    missile.setPosition(-200,-200);
    playerturn = !playerturn;
    wind = sf::Vector2f(rand()%15-7, rand()%15-7);
    windMeter.setRotation(atan2f(-wind.y, wind.x) * (180/M_PI));
    windText.setString(std::to_string((int)(sqrt(wind.x*wind.x+wind.y*wind.y)))+"m/s");
}

void worms::updatePhysics()
{
    if(playerturn)
    {
        if(player1position.y+1>99)
        {
            endGame(0);
            return;
        }
    }else
    {
        if(player2position.y+1>99)
        {
            endGame(0);
            return;
        }
    }

    if(positions[(int)player1position.x][(int)player1position.y+1] == 0)
    {
        fallCounter1++;
        player1position.y += 1;
        p1.move(0,8);
        h1Text.setPosition(sf::Vector2f(400+player1position.x*8, 50+player1position.y*8-30));
    }else if(fallCounter1 > 3)
    {
        demagePlayer(1, 4*(fallCounter1-2));
        fallCounter1 = 0;
    }

    if(positions[(int)player2position.x][(int)player2position.y+1] == 0)
    {
        fallCounter2++;
        player2position.y += 1;
        p2.move(0,8);
        h2Text.setPosition(sf::Vector2f(400+player2position.x*8, 50+player2position.y*8-30));
    }else if(fallCounter2 > 3)
    {
        demagePlayer(2, 4*(fallCounter2-2));
        fallCounter2 = 0;
    }

    if(missilepos != sf::Vector2f(-200,-200))
    {
        missilespeed.x += wind.x/250;
        missilespeed.y -= wind.y/250;
        missilespeed.y += 0.05;
        missilepos += missilespeed;
        missile.setPosition(sf::Vector2f(400+missilepos.x*8, 50+missilepos.y*8));
        if(missilepos.x < 0 || missilepos.x > 100 || missilepos.y < 0 || missilepos.y > 100)
        {
            missileFly = false;
            nextTurn();
        }else if(positions[(int)missilepos.x][(int)missilepos.y] == 1)
        {
            for(int i=(int)missilepos.x-4; i<=(int)missilepos.x+4; i++)
            {
                if(i >= 0 && i < 100)
                {
                    for(int j=(int)missilepos.y-4; j<=(int)missilepos.y+4; j++)
                    {
                        if(j >= 0 && j < 100)
                        {
                            if(sqrt((int)(missilepos.x-i)*(int)(missilepos.x-i)+(int)(missilepos.y-j)*(int)(missilepos.y-j)) <= 4)
                            {
                                positions[i][j] = 0;
                                pixels[4*i+400*j] = 0;
                                pixels[4*i+400*j+1] = 0;
                                pixels[4*i+400*j+2] = 0;
                                if(player1position.x == i && player1position.y == j) demagePlayer(1,25);
                                if(player2position.x == i && player2position.y == j) demagePlayer(2,25);
                            }
                        }
                    }
                }
            }
            texture.update(pixels);
            map.setTexture(texture);
            missileFly = false;
            nextTurn();
        }
    }
}