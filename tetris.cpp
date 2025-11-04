#include "tetris.h"

void tetris::forceUpdate()
{
    tick = 0;
    tetrominos.clear();
    for(int i=0; i<24; i++)
    {
        for(int j=0; j<15; j++)
        {
            if(plansza[i][j] == 0)
            {
                temp.setTextureRect(sf::IntRect(8,0,8,8));
                temp.setPosition(560+j*32,66+i*32);
                tetrominos.push_back(temp);
            }else if(plansza[i][j] == 1)
            {
                temp.setTextureRect(sf::IntRect(0,0,8,8));
                temp.setPosition(560+j*32,66+i*32);
                tetrominos.push_back(temp);
            }
        }
    }
    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            if(tetromino[i][j] == 0)
            {
                temp.setTextureRect(sf::IntRect(8,0,8,8));
                temp.setPosition(560+(j+currentTetrominoPos.x)*32,66+(i+currentTetrominoPos.y)*32);
                tetrominos.push_back(temp);
            }else if(tetromino[i][j] == 1)
            {
                temp.setTextureRect(sf::IntRect(0,0,8,8));
                temp.setPosition(560+(j+currentTetrominoPos.x)*32,66+(i+currentTetrominoPos.y)*32);
                tetrominos.push_back(temp);
            }
        }
    }
}

void tetris::update()
{
    tick++;
    if(tick%10 == 0)
    {
        currentTetrominoPos.y += 1;
        checkCollisionPlace();
        tetrominos.clear();
        for(int i=0; i<24; i++)
        {
            for(int j=0; j<15; j++)
            {
                if(plansza[i][j] == 0)
                {
                    temp.setTextureRect(sf::IntRect(8,0,8,8));
                    temp.setPosition(560+j*32,66+i*32);
                    tetrominos.push_back(temp);
                }else if(plansza[i][j] == 1)
                {
                    temp.setTextureRect(sf::IntRect(0,0,8,8));
                    temp.setPosition(560+j*32,66+i*32);
                    tetrominos.push_back(temp);
                }
            }
        }
        for(int i=0; i<3; i++)
        {
            for(int j=0; j<3; j++)
            {
                if(tetromino[i][j] == 0)
                {
                    temp.setTextureRect(sf::IntRect(8,0,8,8));
                    temp.setPosition(560+(j+currentTetrominoPos.x)*32,66+(i+currentTetrominoPos.y)*32);
                    tetrominos.push_back(temp);
                }else if(tetromino[i][j] == 1)
                {
                    temp.setTextureRect(sf::IntRect(0,0,8,8));
                    temp.setPosition(560+(j+currentTetrominoPos.x)*32,66+(i+currentTetrominoPos.y)*32);
                    tetrominos.push_back(temp);
                }
            }
        }
    }
}

void tetris::rotate()
{
    int savedTetromino[3][3];
    sf::Vector2f savedPos = currentTetrominoPos;
    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            savedTetromino[i][j] = tetromino[i][j];
        }
    }

    int transposed[3][3];
    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            transposed[i][j] = tetromino[j][i];
        }
    }
    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            tetromino[i][j] = transposed[i][2-j];
        }
    }
    checkCollisionWall();

    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            if(plansza[(int)currentTetrominoPos.y+i][(int)currentTetrominoPos.x+j] != -1 && tetromino[i][j] != -1)
            {
                currentTetrominoPos = savedPos;
                for(int k=0; k<3; k++)
                {
                    for(int l=0; l<3; l++)
                    {
                        tetromino[k][l] = savedTetromino[k][l];
                    }
                }
                goto afterRotate;
            }
        }
    }
    afterRotate:
    forceUpdate();
}

void tetris::fall()
{
    while(!checkCollisionPlace())
    {
        currentTetrominoPos.y += 1;
    }
}

void tetris::createWindow()
{
    gameEnded = false;
    points = 0;
    for(int i=0; i<24; i++)
    {
        for(int j=0; j<15; j++)
        {
            plansza[i][j] = -1;
        }
    }
    backgroundText.loadFromFile("./texture/tetris.png");
    tetrominoText.loadFromFile("./texture/tetromino.png");
    background.setTexture(backgroundText);
    temp.setTexture(tetrominoText);
    temp.setScale(4,4);
    background.setOrigin(50,50);
    background.setPosition(800,450);
    background.setScale(8,8);
    tetrominos.clear();
    generateTetromino();
    currentTetrominoPos = sf::Vector2f(0,0);
    tick = 9;
    update();
}

void tetris::generateTetromino()
{
    srand(time(NULL));
    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            tetromino[i][j] = -1+rand()%3;
        }
    }
    currentTetrominoPos = sf::Vector2f(6,0);
    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            if(plansza[(int)currentTetrominoPos.y+i][(int)currentTetrominoPos.x+j] != -1 && tetromino[i][j] != -1)
            {
                gameEnded = true;
            }
        }
    }
}

void tetris::move(bool right)
{
    sf::Vector2f savedPos = currentTetrominoPos;

    if(right) currentTetrominoPos += sf::Vector2f(1,0);
    else currentTetrominoPos += sf::Vector2f(-1,0);

    checkCollisionWall();

    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            if(plansza[(int)currentTetrominoPos.y+i][(int)currentTetrominoPos.x+j] != -1 && tetromino[i][j] != -1)
            {
                currentTetrominoPos = savedPos;
                goto afterMove;
            }
        }
    }
    afterMove:
    forceUpdate();
}

void tetris::checkCollisionWall()
{
    int BoundaryL = 0;
    int BoundaryLen = 2;

    for(int i=2; i>=0; i--)
    {
        if(tetromino[0][i] != -1 || tetromino[1][i] != -1 || tetromino[2][i] != -1) BoundaryL = i;
    }

    for(int i=0; i<3; i++)
    {
        if(tetromino[0][i] != -1 || tetromino[1][i] != -1 || tetromino[2][i] != -1) BoundaryLen = i+1;
    }

    if(currentTetrominoPos.x+BoundaryL<0) currentTetrominoPos.x = BoundaryL;
    if(currentTetrominoPos.x+BoundaryLen>15) currentTetrominoPos.x = 15-BoundaryLen;
}

bool tetris::checkCollisionPlace()
{
    int L=0;
    int M=0;
    int R=0;

    for(int i=0; i<3; i++)
    {
        if(tetromino[i][0] != -1) L=i;
        if(tetromino[i][1] != -1) M=i;
        if(tetromino[i][2] != -1) R=i;
    }

    if(currentTetrominoPos.y+L > 24 || currentTetrominoPos.y+M > 24 || currentTetrominoPos.y+R > 24) goto place;

    if(plansza[(int)currentTetrominoPos.y+L][(int)currentTetrominoPos.x+0] != -1) goto place;
    if(plansza[(int)currentTetrominoPos.y+M][(int)currentTetrominoPos.x+1] != -1) goto place;
    if(plansza[(int)currentTetrominoPos.y+R][(int)currentTetrominoPos.x+2] != -1) goto place;

    return false;
    place:

    for(int i=0; i<3; i++)
    {
        for(int j=0; j<3; j++)
        {
            if(tetromino[i][j] != -1) plansza[(int)currentTetrominoPos.y+i-1][(int)currentTetrominoPos.x+j] = tetromino[i][j];
        }
    }
    checkRows();
    generateTetromino();
    return true;
}

void tetris::checkRows()
{
    int ilosc = 0;
    for(int i=0; i<24; i++)
    {
        if(checkRow(i))
        {
            for(int j=0; j<15; j++)
            {
                plansza[i][j] = -1;
            }
            ilosc++;
        }
    }
    points += ilosc*ilosc*100;
}

bool tetris::checkRow(int i)
{
    for(int j=0; j<15; j++)
    {
        if(plansza[i][j] == -1) return false;
    }
    return true;
}