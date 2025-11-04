#include "bartender.h"

void bartender::update()
{
    if(sklad[14] > 300)
    {
        effect.setTexture(effectLightningText);
        effect.setScale(8,8);
    }
    if(sklad[31] > 300 || sklad[2] > 300)
    {
        effect.setTexture(effectFireText);
        effect.setScale(8,8);
    }
    if(sklad[30] > 300)
    {
        effect.setTexture(effectUranText);
        effect.setScale(8,8);
    }

    int r = 0;
    int g = 0;
    int b = 0;
    for(int i=0; i<32; i++)
    {
        r += sklad[i]*skladnikiColor[i].r;
        g += sklad[i]*skladnikiColor[i].g;
        b += sklad[i]*skladnikiColor[i].b;
    }
    r = (int)((float)r/fill);
    g = (int)((float)g/fill);
    b = (int)((float)b/fill);

    progress.setColor(sf::Color(r,g,b,255));
    progress.setScale(31*8,9*8*((float)fill/(float)CAPACITY));

    amountText.setString(std::to_string(fill)+"/"+std::to_string(CAPACITY));

    points = 0;
    for(int i=0; i<31; i++) points += sklad[i]*skladnikiPunkty[i];
    points *= ((float)sklad[31]+10)/(float)11;

    scoreText.setString(std::to_string(points)+"pkt");
}

void bartender::pour()
{
    if(mouseHold && fill<CAPACITY)
    {
        sklad[selected]++;
        fill++;
        update();
    }
    if(mouseHold && fill==CAPACITY) gameEnded = true;
}

void bartender::selectElement(int x, int y)
{
    for(int i=0; i<32; i++)
    {
        if(skladniki[i].getGlobalBounds().contains((float)x,(float)y))
        {
            selected = i;
            break;
        }
    }
}

void bartender::createWindow()
{
    mouseHold = false;
    points = 0;
    gameEnded = false;
    currentEffect = -1;
    fill = 0;
    shelfText.loadFromFile("./texture/shelf.png");
    progressText.loadFromFile("./texture/placeholder.png");
    skladnikiText.loadFromFile("./texture/skladniki.png");
    font.loadFromFile("./texture/font.ttf");
    shelf.setTexture(shelfText);
    shelf.setOrigin(50,50);
    shelf.setScale(8,8);
    shelf.setPosition(800,450);

    progress.setTexture(progressText);
    progress.setOrigin(0.5,1);
    progress.setScale(31*8,0); //9*8-max
    progress.setPosition(820,826);

    for(int i=0; i<4; i++)
    {
        for(int j=0; j<8; j++)
        {
            skladniki[i*8+j].setTexture(skladnikiText);
            skladniki[i*8+j].setTextureRect(sf::IntRect(j*8,i*8,8,8));
            skladniki[i*8+j].setScale(8,8);
            skladniki[i*8+j].setOrigin(4,8);
            skladniki[i*8+j].setPosition(504+j*(8*10),336+i*(8*12));
            sklad[i*8+j] = 0;
        }
    }

    scoreText.setFont(font);
    amountText.setFont(font);
    scoreText.setCharacterSize(24);
    amountText.setCharacterSize(24);
    scoreText.setString("0 pkt");
    amountText.setString("0/"+std::to_string(CAPACITY));
    scoreText.setPosition(400+8*2-4,850-8*12+4);
    amountText.setPosition(400+8*2-4,850-8*8+4);
    scoreText.setFillColor(black);
    amountText.setFillColor(black);
    
    effectFireText.loadFromFile("./texture/fire.png");
    effectLightningText.loadFromFile("./texture/lightning.png");
    effectUranText.loadFromFile("./texture/uran.png");
    effect.setPosition(824,826);
    effect.setOrigin(21,11);
    effect.setScale(0,0);
}