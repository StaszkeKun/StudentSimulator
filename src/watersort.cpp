#include "watersort.h"

void watersort::createTexture()
{
    for(int i=0; i<=4*4*14; i+=16)
    {
        pixels[i] = 255;
        pixels[i+1] = 255;
        pixels[i+2] = 255;
        pixels[i+3] = 255;

        pixels[i+4] = 0;
        pixels[i+5] = 0;
        pixels[i+6] = 0;
        pixels[i+7] = 0;

        pixels[i+8] = 0;
        pixels[i+9] = 0;
        pixels[i+10] = 0;
        pixels[i+11] = 0;

        pixels[i+12] = 255;
        pixels[i+13] = 255;
        pixels[i+14] = 255;
        pixels[i+15] = 255;
    }

    pixels[4*4*16-16] = 0;
    pixels[4*4*16-15] = 0;
    pixels[4*4*16-14] = 0;
    pixels[4*4*16-13] = 0;

    pixels[4*4*16-12] = 255;
    pixels[4*4*16-11] = 255;
    pixels[4*4*16-10] = 255;
    pixels[4*4*16-9] = 255;

    pixels[4*4*16-8] = 255;
    pixels[4*4*16-7] = 255;
    pixels[4*4*16-6] = 255;
    pixels[4*4*16-5] = 255;

    pixels[4*4*16-4] = 0;
    pixels[4*4*16-3] = 0;
    pixels[4*4*16-2] = 0;
    pixels[4*4*16-1] = 0;
}

void watersort::updateTexture(int vial)
{
    for(int k=0; k<7; k++)
    {
        for(int i=1; i<3; i++)
        {
            for(int j=1; j<3; j++)
            {
                pixels[4*(i+4*j+4*k*2)] = fiolkacontents[vial-1][6-k].r;
                pixels[4*(i+4*j+4*k*2)+1] = fiolkacontents[vial-1][6-k].g;
                pixels[4*(i+4*j+4*k*2)+2] = fiolkacontents[vial-1][6-k].b;
                pixels[4*(i+4*j+4*k*2)+3] = fiolkacontents[vial-1][6-k].a;
            }
        }
    }

    switch(vial)
    {
        case 1:
            fiolka1Text.update(pixels);
            break;
        case 2:
            fiolka2Text.update(pixels);
            break;
        case 3:
            fiolka3Text.update(pixels);
            break;
        case 4:
            fiolka4Text.update(pixels);
            break;
        case 5:
            fiolka5Text.update(pixels);
            break;
        case 6:
            fiolka6Text.update(pixels);
            break;
        case 7:
            fiolka7Text.update(pixels);
            break;
        case 8:
            fiolka8Text.update(pixels);
            break;
    }
}

void watersort::createWindow()
{
    backgroundText.loadFromFile("./texture/lab.png");
    background.setTexture(backgroundText);
    background.setScale(8,8);
    background.setOrigin(50,50);
    background.setPosition(800,450);

    for(int i=0; i<6; i++)
    {
        fiolkacontents[0][i] = sf::Color::Black;
        fiolkacontents[1][i] = sf::Color::Blue;
        fiolkacontents[2][i] = sf::Color::Cyan;
        fiolkacontents[3][i] = sf::Color::Green;
        fiolkacontents[4][i] = sf::Color::Magenta;
        fiolkacontents[5][i] = sf::Color::Red;
        fiolkacontents[6][i] = sf::Color(255,128,0,255);
        fiolkacontents[7][i] = sf::Color::Yellow;
    }
    fiolkacontents[0][6] = sf::Color::Transparent;
    fiolkacontents[1][6] = sf::Color::Transparent;
    fiolkacontents[2][6] = sf::Color::Transparent;
    fiolkacontents[3][6] = sf::Color::Transparent;
    fiolkacontents[4][6] = sf::Color::Transparent;
    fiolkacontents[5][6] = sf::Color::Transparent;
    fiolkacontents[6][6] = sf::Color::Transparent;
    fiolkacontents[7][6] = sf::Color::Transparent;

    fiolka1Text.create(4,16);
    fiolka2Text.create(4,16);
    fiolka3Text.create(4,16);
    fiolka4Text.create(4,16);
    fiolka5Text.create(4,16);
    fiolka6Text.create(4,16);
    fiolka7Text.create(4,16);
    fiolka8Text.create(4,16);
    createTexture();
    fiolka1Text.update(pixels);
    fiolka2Text.update(pixels);
    fiolka3Text.update(pixels);
    fiolka4Text.update(pixels);
    fiolka5Text.update(pixels);
    fiolka6Text.update(pixels);
    fiolka7Text.update(pixels);
    fiolka8Text.update(pixels);
    randomize();
    updateTexture(1);
    updateTexture(2);
    updateTexture(3);
    updateTexture(4);
    updateTexture(5);
    updateTexture(6);
    updateTexture(7);
    updateTexture(8);
    fiolki[0].setTexture(fiolka1Text);
    fiolki[0].setScale(8,8);
    fiolki[0].setOrigin(2,8);
    fiolki[0].setPosition(800-50*3-2, 450-100+2);
    fiolki[1].setTexture(fiolka2Text);
    fiolki[1].setScale(8,8);
    fiolki[1].setOrigin(2,8);
    fiolki[1].setPosition(800-50*1+2, 450-100+2);
    fiolki[2].setTexture(fiolka3Text);
    fiolki[2].setScale(8,8);
    fiolki[2].setOrigin(2,8);
    fiolki[2].setPosition(800+50*1+2, 450-100+2);
    fiolki[3].setTexture(fiolka4Text);
    fiolki[3].setScale(8,8);
    fiolki[3].setOrigin(2,8);
    fiolki[3].setPosition(800+50*3-2, 450-100+2);

    fiolki[4].setTexture(fiolka5Text);
    fiolki[4].setScale(8,8);
    fiolki[4].setOrigin(2,8);
    fiolki[4].setPosition(800-50*3-2, 450+100+2);
    fiolki[5].setTexture(fiolka6Text);
    fiolki[5].setScale(8,8);
    fiolki[5].setOrigin(2,8);
    fiolki[5].setPosition(800-50*1+2, 450+100+2);
    fiolki[6].setTexture(fiolka7Text);
    fiolki[6].setScale(8,8);
    fiolki[6].setOrigin(2,8);
    fiolki[6].setPosition(800+50*1+2, 450+100+2);
    fiolki[7].setTexture(fiolka8Text);
    fiolki[7].setScale(8,8);
    fiolki[7].setOrigin(2,8);
    fiolki[7].setPosition(800+50*3-2, 450+100+2);

    gameEnded = false;
    ruchy = 0;
}

void watersort::moveVial(int x, int y)
{
    switch(selectedVial)
    {
        case 1:
            fiolki[0].setPosition(x,y);
            break;
        case 2:
            fiolki[1].setPosition(x,y);
            break;
        case 3:
            fiolki[2].setPosition(x,y);
            break;
        case 4:
            fiolki[3].setPosition(x,y);
            break;
        case 5:
            fiolki[4].setPosition(x,y);
            break;
        case 6:
            fiolki[5].setPosition(x,y);
            break;
        case 7:
            fiolki[6].setPosition(x,y);
            break;
        case 8:
            fiolki[7].setPosition(x,y);
            break;
    }
}

void watersort::selectVial(int x, int y, bool release)
{
    if(release)
    {
        int temp1 = -1;
        int temp2 = -1;

        if(fiolki[0].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 1)) temp1 = 1;
        else if(fiolki[0].getGlobalBounds().contains(x,y)) temp2 = 1;

        if(fiolki[1].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 2)) temp1 = 2;
        else if(fiolki[1].getGlobalBounds().contains(x,y)) temp2 = 2;
    
        if(fiolki[2].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 3)) temp1 = 3;
        else if(fiolki[2].getGlobalBounds().contains(x,y)) temp2 = 3;

        if(fiolki[3].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 4)) temp1 = 4;
        else if(fiolki[3].getGlobalBounds().contains(x,y)) temp2 = 4;

        if(fiolki[4].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 5)) temp1 = 5;
        else if(fiolki[4].getGlobalBounds().contains(x,y)) temp2 = 5;

        if(fiolki[5].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 6)) temp1 = 6;
        else if(fiolki[5].getGlobalBounds().contains(x,y)) temp2 = 6;

        if(fiolki[6].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 7)) temp1 = 7;
        else if(fiolki[6].getGlobalBounds().contains(x,y)) temp2 = 7;

        if(fiolki[7].getGlobalBounds().contains(x,y) && (temp1 == -1 || temp1 == 8)) temp1 = 8;
        else if(fiolki[7].getGlobalBounds().contains(x,y)) temp2 = 8;

        if(selectedVial == temp1) transferLiquid(temp1,temp2);
        else transferLiquid(temp2,temp1);
        updateTexture(temp1);
        updateTexture(temp2);
        
        selectedVial = 0;
        fiolki[0].setPosition(800-50*3-2, 450-100+2);
        fiolki[1].setPosition(800-50*1+2, 450-100+2);
        fiolki[2].setPosition(800+50*1+2, 450-100+2);
        fiolki[3].setPosition(800+50*3-2, 450-100+2);
        fiolki[4].setPosition(800-50*3-2, 450+100+2);
        fiolki[5].setPosition(800-50*1+2, 450+100+2);
        fiolki[6].setPosition(800+50*1+2, 450+100+2);
        fiolki[7].setPosition(800+50*3-2, 450+100+2);
    }else{
        if(fiolki[0].getGlobalBounds().contains(x,y)) selectedVial = 1;
        else if(fiolki[1].getGlobalBounds().contains(x,y)) selectedVial = 2;
        else if(fiolki[2].getGlobalBounds().contains(x,y)) selectedVial = 3;
        else if(fiolki[3].getGlobalBounds().contains(x,y)) selectedVial = 4;
        else if(fiolki[4].getGlobalBounds().contains(x,y)) selectedVial = 5;
        else if(fiolki[5].getGlobalBounds().contains(x,y)) selectedVial = 6;
        else if(fiolki[6].getGlobalBounds().contains(x,y)) selectedVial = 7;
        else if(fiolki[7].getGlobalBounds().contains(x,y)) selectedVial = 8;
    }
}

void watersort::transferLiquid(int fiolka1, int fiolka2)
{
    if(fiolka1 == -1 || fiolka2 == -1) return;

    int size1 = 7;
    int size2 = -1;

    for(int i=6; i>=0; i--)
    {
        if(fiolkacontents[fiolka1-1][i] == sf::Color::Transparent) size1 = i;
    }
    for(int i=6; i>=0; i--)
    {
        if(fiolkacontents[fiolka2-1][i] == sf::Color::Transparent) size2 = i;
    }

    if(size2 == -1 || size1 == 0) return;

    fiolkacontents[fiolka2-1][size2] = fiolkacontents[fiolka1-1][size1-1];
    fiolkacontents[fiolka1-1][size1-1] = sf::Color::Transparent;

    ruchy++;
    checkForWin();
}

void watersort::randomize()
{
    int  f[8] = {0,0,0,0,0,0,0,0};
    int temp;

    srand(time(NULL));

    for(int i=0; i<6; i++)
    {
        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Black;
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Blue;
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Cyan;
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Green;
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Magenta;
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Red;
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color(255,128,0,255);
        f[temp]++;

        temp = rand()%8;
        while(f[temp] == 6)
        {
            temp++;
            if(temp==8) temp = 0;
        }
        fiolkacontents[temp][f[temp]] = sf::Color::Yellow;
        f[temp]++;
    }
    
}

void watersort::checkForWin()
{
    for(int i=0; i<8; i++)
    {
        sf::Color temp = fiolkacontents[i][0];
        if (sf::Color::Transparent == temp) return;
        for(int j=1; j<6; j++)
        {
            if(fiolkacontents[i][j] != temp) return;
        }
    }
    gameEnded = true;
}