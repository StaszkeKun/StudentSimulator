#include "mama.h"

void mama::createWindow()
{
    gameEnded = false;
    font.loadFromFile("./texture/font.ttf");
    mainBox.setOrigin(50, 50);
    mainBox.setScale(8,8);
    mainBox.setPosition(800,450);
    dialogBox1.setScale(8,8);
    dialogBox1.setOrigin(dialogBox1.getTexture()->getSize().x, dialogBox1.getTexture()->getSize().y/2);
    dialogBox1.setPosition(-200,-200);
    dialogBox1.setColor(sf::Color(70,150,240,255));
    dialogBox2.setScale(22,8);
    dialogBox2.setOrigin(dialogBox2.getTexture()->getSize().x, dialogBox2.getTexture()->getSize().y/2);
    dialogBox2.setPosition(-200,-200);
    dialogBox2.setColor(sf::Color(70,150,240,255));
    dialogBox3.setScale(44,8);
    dialogBox3.setOrigin(dialogBox3.getTexture()->getSize().x, dialogBox3.getTexture()->getSize().y/2);
    dialogBox3.setPosition(-200,-200);
    dialogBox3.setColor(sf::Color(70,150,240,255));
    dialogBox4.setScale(17,8);
    dialogBox4.setOrigin(dialogBox4.getTexture()->getSize().x, dialogBox4.getTexture()->getSize().y/2);
    dialogBox4.setPosition(-200,-200);
    dialogBox4.setColor(sf::Color(70,150,240,255));
    responseBox1.setScale(16,8);
    responseBox1.setOrigin(0, responseBox1.getTexture()->getSize().y/2);
    responseBox1.setPosition(-200,-200);
    responseBox1.setColor(sf::Color(220,100,225,255));
    responseBox2.setScale(45,8);
    responseBox2.setOrigin(0, responseBox2.getTexture()->getSize().y/2);
    responseBox2.setPosition(-200,-200);
    responseBox2.setColor(sf::Color(220,100,225,255));
    responseBox3.setScale(17,8);
    responseBox3.setOrigin(0, responseBox3.getTexture()->getSize().y/2);
    responseBox3.setPosition(-200,-200);
    responseBox3.setColor(sf::Color(220,100,225,255));
    responseBox4.setScale(8,8);
    responseBox4.setOrigin(0, responseBox4.getTexture()->getSize().y/2);
    responseBox4.setPosition(-200,-200);
    responseBox4.setColor(sf::Color(220,100,225,255));
    dialog1.setFont(font);
    dialog1.setCharacterSize(18);
    dialog1.setString("Hej!");
    dialog1.setPosition(-200,-200);
    dialog1.setFillColor(sf::Color::Black);
    dialog2.setFont(font);
    dialog2.setCharacterSize(18);
    dialog2.setString("w sumie nic, a tam?");
    dialog2.setPosition(-200,-200);
    dialog2.setFillColor(sf::Color::Black);
    dialog3.setFont(font);
    dialog3.setCharacterSize(18);
    dialog3.setString("aha, no to chyba tyle. Czy jeszcze cos?");
    dialog3.setPosition(-200,-200);
    dialog3.setFillColor(sf::Color::Black);
    dialog4.setFont(font);
    dialog4.setCharacterSize(18);
    dialog4.setString("no to chyba pa!");
    dialog4.setPosition(-200,-200);
    dialog4.setFillColor(sf::Color::Black);
    response1.setFont(font);
    response1.setCharacterSize(18);
    response1.setString("Hej co tam?");
    response1.setPosition(-200,-200);
    response1.setFillColor(sf::Color::Black);
    response2.setFont(font);
    response2.setCharacterSize(18);
    response2.setString("no w sumie tu tez nic sie nie dzieje");
    response2.setPosition(-200,-200);
    response2.setFillColor(sf::Color::Black);
    response3.setFont(font);
    response3.setCharacterSize(18);
    response3.setString("nie chyba nic");
    response3.setPosition(-200,-200);
    response3.setFillColor(sf::Color::Black);
    response4.setFont(font);
    response4.setCharacterSize(18);
    response4.setString("pa");
    response4.setPosition(-200,-200);
    response4.setFillColor(sf::Color::Black);
}

void mama::tickPass()
{
    tick++;
    if(tick%15 == 0)
    {
        talkProgress++;
        switch (talkProgress)
        {
        case 1:
            dialogBox1.setPosition(400+800-16, 50+800-150-20);
            break;
        case 2:
            dialog1.setPosition(400+800-70, 50+800-150-30);
            break;
        case 3:
            dialogBox1.move(0, -150);
            dialog1.move(0, -150);
            responseBox1.setPosition(400+16, 50+800-150-20);
            break;
        case 4:
            response1.setPosition(400+32+16, 50+800-150-30);
            break;
        case 5:
            dialogBox1.move(0, -150);
            dialog1.move(0, -150);
            responseBox1.move(0, -150);
            response1.move(0, -150);
            dialogBox2.setPosition(400+800-16, 50+800-150-20);
            break;
        case 6:
            dialog2.setPosition(400+800-266, 50+800-150-30);
            break;
        case 7:
            dialogBox1.move(0, -150);
            dialog1.move(0, -150);
            responseBox1.move(0, -150);
            response1.move(0, -150);
            dialogBox2.move(0, -150);
            dialog2.move(0, -150);
            responseBox2.setPosition(400+16, 50+800-150-20);
            break;
        case 8:
            response2.setPosition(400+32+48, 50+800-150-30);
            break;
        case 9:
            dialogBox1.move(0, -1500);
            dialog1.move(0, -1500);
            responseBox1.move(0, -150);
            response1.move(0, -150);
            dialogBox2.move(0, -150);
            dialog2.move(0, -150);
            responseBox2.move(0, -150);
            response2.move(0, -150);
            dialogBox3.setPosition(400+800-16, 50+800-150-20);
            break;
        case 10:
            dialog3.setPosition(400+800-526, 50+800-150-30);
            break;
        case 11:
            dialogBox1.move(0, -150);
            dialog1.move(0, -150);
            responseBox1.move(0, -1500);
            response1.move(0, -1500);
            dialogBox2.move(0, -150);
            dialog2.move(0, -150);
            responseBox2.move(0, -150);
            response2.move(0, -150);
            dialogBox3.move(0, -150);
            dialog3.move(0, -150);
            responseBox3.setPosition(400+16, 50+800-150-20);
            break;
        case 12:
            response3.setPosition(400+32+16, 50+800-150-30);
            break;
        case 13:
            dialogBox1.move(0, -150);
            dialog1.move(0, -150);
            responseBox1.move(0, -150);
            response1.move(0, -150);
            dialogBox2.move(0, -1500);
            dialog2.move(0, -1500);
            responseBox2.move(0, -150);
            response2.move(0, -150);
            dialogBox3.move(0, -150);
            dialog3.move(0, -150);
            responseBox3.move(0, -150);
            response3.move(0, -150);
            dialogBox4.setPosition(400+800-16, 50+800-150-20);
            break;
        case 14:
            dialog4.setPosition(400+800-216, 50+800-150-30);
            break;
        case 15:
            dialogBox1.move(0, -150);
            dialog1.move(0, -150);
            responseBox1.move(0, -150);
            response1.move(0, -150);
            dialogBox2.move(0, -150);
            dialog2.move(0, -150);
            responseBox2.move(0, -1500);
            response2.move(0, -1500);
            dialogBox3.move(0, -150);
            dialog3.move(0, -150);
            responseBox3.move(0, -150);
            response3.move(0, -150);
            dialogBox4.move(0, -150);
            dialog4.move(0, -150);
            responseBox4.setPosition(400+16, 50+800-150-20);
            break;
        case 16:
            response4.setPosition(400+32, 50+800-150-30);
            break;
        case 17:
            endGame();
            break;
        }
    }
}

void mama::endGame()
{
    gameEnded = true;
}
