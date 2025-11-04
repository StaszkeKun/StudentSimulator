#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <vector>
#include <math.h>
#include <iostream>
#include "UI.h"
#include "save.h"
#include "minigame.h"
#include <map>
#include <filesystem>

using namespace sf;

void updateGameWindow();
std::vector<UI> currentScenes;
Texture placeholder;
Texture mapa;
Texture buttonAccept;
Texture buttonDrink;
Texture buttonFood;
Texture buttonLoad;
Texture buttonNap;
Texture buttonPlay;
Texture buttonQuit;
Texture buttonSleep;
Texture buttonStudy;
Texture buttonTele;
Texture legit;
Texture logo;
Texture pointsBack;
Texture savebar;
Texture savebarFail;
Texture stats;
UI newStudent("new");
UI load("load");
UI mainmenu("main");
UI game("game");
UI score("score");
UI gameover("gameover");
save loadedSave("");
minigame minigra;
std::map<int, std::string> dni;
char plan[5][12] = {
{'S','S','s','s','s','a','C','s','F','S','S','S'},
{'S','S','s','s','M','s','I','M','S','S','S','S'},
{'S','S','s','s','I','F','P','s','C','S','S','S'},
{'S','S','s','s','s','P','s','a','m','m','m','m'},
{'S','S','s','s','s','C','s','A','A','S','S','S'}};
//0   2   4   6   8  10  12  14  16  18  20  22
std::map<char, std::string> przedmioty;

void checkForGameOver()
{
    if(loadedSave.day%5==3 && loadedSave.money < 0 && loadedSave.hour == 0)
    {
        gameover.texts[1].setString("Nie zaplaciles za akademik :C");
        gameover.texts[1].setOrigin(gameover.texts[1].getLocalBounds().width/2,0);
        currentScenes.clear();
        currentScenes.push_back(gameover);
        loadedSave.lost = true;
        loadedSave.saveFile();
    }
    if(loadedSave.hunger <= 0)
    {
        gameover.texts[1].setString("Umarles z glodu :C");
        gameover.texts[1].setOrigin(gameover.texts[1].getLocalBounds().width/2,0);
        currentScenes.clear();
        currentScenes.push_back(gameover);
        loadedSave.lost = true;
        loadedSave.saveFile();
    }
    if(loadedSave.sleep <= 0)
    {
        gameover.texts[1].setString("Umarles z zmeczenia :C");
        gameover.texts[1].setOrigin(gameover.texts[1].getLocalBounds().width/2,0);
        currentScenes.clear();
        currentScenes.push_back(gameover);
        loadedSave.lost = true;
        loadedSave.saveFile();
    }
}

void playMiniGame(char type)
{
    switch(type)
    {
        case 'j':
        {
            loadedSave.hunger = loadedSave.hunger+20>100 ? 100 : loadedSave.hunger+20;
            loadedSave.sleep -= 10;
            loadedSave.money -= 30;
            loadedSave.hour += 2;
            if(loadedSave.hour > 22)
            {
                loadedSave.hour = 0;
                loadedSave.day++;
                loadedSave.motherlyLove -= 2;
                if(loadedSave.day%5==3) loadedSave.money -= 450;
                if(loadedSave.day%5==0) loadedSave.money += loadedSave.motherlyLove*7;
            }
            checkForGameOver();
            loadedSave.saveFile();
        }
        break;
        case 's':
        {
            loadedSave.sleep = loadedSave.sleep+15>100 ? 100 : loadedSave.sleep+15;
            loadedSave.hour += 2;
            if(loadedSave.hour > 22)
            {
                loadedSave.hour = 0;
                loadedSave.day++;
                loadedSave.motherlyLove -= 2;
                if(loadedSave.day%5==3) loadedSave.money -= 450;
                if(loadedSave.day%5==0) loadedSave.money += loadedSave.motherlyLove*7;
            }
            loadedSave.hunger -= 5;
            checkForGameOver();
            loadedSave.saveFile();
        }
        break;
        case 'S':
        {
            int sen = 0;
            while(loadedSave.hour != 6)
            {
                loadedSave.hour += 2;
                if(loadedSave.hour > 22)
                {
                    loadedSave.hour = 0;
                    loadedSave.day++;
                    loadedSave.motherlyLove -= 2;
                    if(loadedSave.day%5==3) loadedSave.money -= 450;
                    if(loadedSave.day%5==0) loadedSave.money += loadedSave.motherlyLove*7;
                }
                sen++;
            }
            loadedSave.sleep = loadedSave.sleep+sen*20>100 ? 100 : loadedSave.sleep+sen*20;
            loadedSave.hunger -= sen*2;
            checkForGameOver();
            loadedSave.saveFile();
        }
        break;
        default:
        {
            currentScenes.push_back(score);
            minigra.setMinigameType(type);
        }
    }
    updateGameWindow();
}

void updateGameWindow()
{
    if(currentScenes[0].name == "game")
    {
        currentScenes[0].texts[1].setString(dni[loadedSave.day%5]);
        currentScenes[0].texts[1].setOrigin(currentScenes[0].texts[1].getLocalBounds().width,0);
        currentScenes[0].texts[2].setString(std::to_string(loadedSave.hour) + ":00");
        currentScenes[0].texts[2].setOrigin(currentScenes[0].texts[2].getLocalBounds().width,0);
        currentScenes[0].texts[3].setString(std::to_string(loadedSave.money) + "zl");
        currentScenes[0].texts[4].setString("Najedzenie:" + std::to_string(loadedSave.hunger));
        currentScenes[0].texts[5].setString("Energia:" + std::to_string(loadedSave.sleep));
        char zajecia = plan[loadedSave.day%5][loadedSave.hour/2];

        currentScenes[0].buttons.clear();
        currentScenes[0].buttonsFunction.clear();
        currentScenes[0].addButton(Vector2f(148, 244), Vector2f(56,56), &buttonTele, []() -> void{playMiniGame('t');}); //mama
        currentScenes[0].addButton(Vector2f(148, 308), Vector2f(56,56), &buttonFood, []() -> void{playMiniGame('j');}); //jedzenie
        currentScenes[0].addButton(Vector2f(148, 372), Vector2f(56,56), &buttonNap, []() -> void{playMiniGame('s');}); //drzemka
        switch (zajecia)
        {
            case 'm':
            {
                currentScenes[0].addButton(Vector2f(596, 468), Vector2f(56,56), &buttonDrink, []() -> void{playMiniGame('m');}); //miasteczko
            }
            case 'S':
            {
                currentScenes[0].addButton(Vector2f(148, 436), Vector2f(56,56), &buttonSleep, []() -> void{playMiniGame('S');}); //sen
            }
            break;
            case 's':
            break;
            default:
            {
                currentScenes[0].addButton(Vector2f(1316, 372), Vector2f(56,56), &buttonStudy, []() -> void{playMiniGame(plan[loadedSave.day%5][loadedSave.hour/2]);}); //zajecia
            }
        }

        int i = loadedSave.hour/2;
        int d = loadedSave.day%5;
        while(zajecia == 'S' || zajecia == 's' || zajecia == 'm')
        {
            i++;
            if(i>11){i=0;d++;}
            zajecia = plan[d][i];
        }
        currentScenes[0].texts[7].setString(std::to_string(i*2) + ":00 " + przedmioty[zajecia]);
    }
}

void createGameWindow()
{
    game.add(Vector2f(800,450), Vector2f(1600,900), &mapa); //tlo
    game.add(Vector2f(200,100), Vector2f(410,200), &stats); //statystyki
    game.addText(loadedSave.name, 20, Vector2f(5,5)); //nazwa
    game.addText("", 18, Vector2f(390,35)); //dzien
    game.addText("", 18, Vector2f(390,55)); //godzina
    game.addText("", 18, Vector2f(5,35)); //kasa
    game.addText("", 18, Vector2f(5,55)); //najedzenie
    game.addText("", 18, Vector2f(5,75)); //energia
    game.addText("Nastepne zajecia: ", 18, Vector2f(5,145));
    game.addText("", 18, Vector2f(5,165)); //zajecia

    currentScenes.clear();
    currentScenes.push_back(game);
    updateGameWindow();
}

void commitNewPlayer(std::string input)
{
    save newSave(input);
    newSave.saveFile();
    loadedSave = newSave;
    createGameWindow();
}

void newGame()
{
    newStudent.add(Vector2f(800,450),Vector2f(800,500), &legit); //legitymacja
    newStudent.addText("Imie:", 18, Vector2f(440, 430)); //imie:
    newStudent.addText("", 14, Vector2f(440, 480)); //wpis nazwy
    newStudent.addButton(Vector2f(1100,600), Vector2f(100,30), &buttonAccept, []() -> void{commitNewPlayer(currentScenes[0].texts[1].getString());}); //przycisk zatwierdz
    newStudent.buttons[0].setColor(Color(0,255,0));
    currentScenes.clear();
    currentScenes.push_back(newStudent);
}

void loadGame()
{
    int i = 0;
    save temp("");
    int maxAlgebra = 0;
    int maxAnaliza = 0;
    int maxChemia = 0;
    int maxFizyka = 0;
    int maxInformatyka = 0;
    int maxMetale = 0;
    int maxProgramowanie = 0;
    load.addText("Najlepsi Studenci", 25, Vector2f(5,5));
    load.addText("Algebra: ", 20, Vector2f(5,45));
    load.addText("Analiza: ", 20, Vector2f(5,65));
    load.addText("Chemia: ", 20, Vector2f(5,85));
    load.addText("Fizyka: ", 20, Vector2f(5,105));
    load.addText("Informatyka: ", 20, Vector2f(5,125));
    load.addText("Metale: ", 20, Vector2f(5,145));
    load.addText("Programowanie: ", 20, Vector2f(5,165));
    load.texts[0].setFillColor(Color::White);
    load.texts[1].setFillColor(Color::White);
    load.texts[2].setFillColor(Color::White);
    load.texts[3].setFillColor(Color::White);
    load.texts[4].setFillColor(Color::White);
    load.texts[5].setFillColor(Color::White);
    load.texts[6].setFillColor(Color::White);
    load.texts[7].setFillColor(Color::White);
    for (const auto& plik : std::filesystem::directory_iterator("./saves"))
    {
        std::string filename = plik.path().filename().generic_string();
        temp.loadFile(filename);
        load.addText(filename, 20, Vector2f(405, 190+5+60*i)); //8
        load.addText("Dzien:" + std::to_string(temp.day+1) + " " + dni[temp.day%5], 20, Vector2f(1195, 190+5+60*i)); //9
        load.texts[8+1+4*i].setOrigin(load.texts[8+1+4*i].getLocalBounds().width, 0);
        load.addText(std::to_string(temp.hour) + ":00", 20, Vector2f(1195, 190+25+60*i)); //10
        load.texts[8+2+4*i].setOrigin(load.texts[8+2+4*i].getLocalBounds().width, 0);
        load.addText(std::to_string(temp.money) + "zl", 20, Vector2f(405, 190+25+60*i)); //11
        if(temp.lost)
        {
            load.addButton(Vector2f(800, 190+30+60*i), Vector2f(800, 50), &savebarFail, [filename]() -> void{});
        }else
        {
            load.addButton(Vector2f(800, 190+30+60*i), Vector2f(800, 50), &savebar, [filename]() -> void{loadedSave.loadFile(filename); createGameWindow();});
        }
        if(temp.pkt_algebra > maxAlgebra)
        {
            maxAlgebra = temp.pkt_algebra;
            load.texts[1].setString("Algebra: "+temp.name+" "+std::to_string(temp.pkt_algebra));
        }
        if(temp.pkt_analiza > maxAnaliza)
        {
            maxAnaliza = temp.pkt_analiza;
            load.texts[2].setString("Analiza: "+temp.name+" "+std::to_string(temp.pkt_analiza));
        }
        if(temp.pkt_chemia > maxChemia)
        {
            maxChemia = temp.pkt_chemia;
            load.texts[3].setString("Chemia: "+temp.name+" "+std::to_string(temp.pkt_chemia));
        }
        if(temp.pkt_fizyka > maxFizyka)
        {
            maxFizyka = temp.pkt_fizyka;
            load.texts[4].setString("Fizyka: "+temp.name+" "+std::to_string(temp.pkt_fizyka));
        }
        if(temp.pkt_informatyka > maxInformatyka)
        {
            maxInformatyka = temp.pkt_informatyka;
            load.texts[5].setString("Informatyka: "+temp.name+" "+std::to_string(temp.pkt_informatyka));
        }
        if(temp.pkt_metale > maxMetale)
        {
            maxMetale = temp.pkt_metale;
            load.texts[6].setString("Metale: "+temp.name+" "+std::to_string(temp.pkt_metale));
        }
        if(temp.pkt_programowanie > maxProgramowanie)
        {
            maxProgramowanie = temp.pkt_programowanie;
            load.texts[7].setString("Programowanie: "+temp.name+" "+std::to_string(temp.pkt_programowanie));
        }
        i++;
    }
    currentScenes.clear();
    currentScenes.push_back(load);
}

int main()
{
    RenderWindow window(VideoMode(1600, 900), "AGH symulator");
    window.setFramerateLimit(60);
    Clock clock;
    int lastTick = 0;
    dni[0] = "Poniedzialek"; dni[1] = "Wtorek"; dni[2] = "Sroda"; dni[3] = "Czwartek"; dni[4] = "Piatek";
    przedmioty['a'] = "Analiza Matematyczna"; przedmioty['C'] = "Chemia"; przedmioty['F'] = "Fizyka";
    przedmioty['M'] = "Metale i stopy"; przedmioty['I'] = "Informatyka"; przedmioty['P'] = "Programowanie"; przedmioty['A'] = "Algebra";
    placeholder.loadFromFile("./texture/placeholder.png");
    mapa.loadFromFile("./texture/map.png");
    buttonAccept.loadFromFile("./texture/buttonAccept.png");
    buttonDrink.loadFromFile("./texture/buttonDrink.png");
    buttonFood.loadFromFile("./texture/buttonFood.png");
    buttonLoad.loadFromFile("./texture/buttonLoad.png");
    buttonNap.loadFromFile("./texture/buttonNap.png");
    buttonPlay.loadFromFile("./texture/buttonPlay.png");
    buttonQuit.loadFromFile("./texture/buttonQuit.png");
    buttonSleep.loadFromFile("./texture/buttonSleep.png");
    buttonStudy.loadFromFile("./texture/buttonStudy.png");
    buttonTele.loadFromFile("./texture/buttonTele.png");
    legit.loadFromFile("./texture/legit.png");
    logo.loadFromFile("./texture/logo.png");
    pointsBack.loadFromFile("./texture/pointsBack.png");
    savebar.loadFromFile("./texture/savebar.png");
    savebarFail.loadFromFile("./texture/savebarFail.png");
    stats.loadFromFile("./texture/stats.png");


    mainmenu.add(Vector2f(800,200),Vector2f(600,300),&logo); //title
    mainmenu.addAnim(0, [](float) -> float{return 800;}, [](float a) -> float{return 200 + cos(a)*20;}, [](float a) -> float{return cos(a)*5;}, [](float) -> Vector2f{return Vector2f(9.375, 9.375);}, [](float) -> int{return 255;});
    mainmenu.addButton(Vector2f(800, 600), Vector2f(150, 50), &buttonPlay, []() -> void{newGame();});
    mainmenu.addButton(Vector2f(800, 700), Vector2f(150, 50), &buttonLoad, []() -> void{loadGame();});
    mainmenu.addButton(Vector2f(800, 800), Vector2f(150, 50), &buttonQuit, [&window]() -> void{window.close();});
    currentScenes.push_back(mainmenu);

    score.add(Vector2f(800,450),Vector2f(816,816),&pointsBack);
    score.addText("Punkty: ", 25, Vector2f(725,450));
    score.addButton(Vector2f(800,600), Vector2f(128,64), &buttonAccept, []() -> void{currentScenes.pop_back();});

    gameover.add(Vector2f(800,450),Vector2f(1600,900),&placeholder);
    gameover.shapes[0].setColor(Color::Red);
    gameover.addText("Przegrywasz!",100,Vector2f(800,200));
    gameover.texts[0].setOrigin(gameover.texts[0].getLocalBounds().width/2,0);
    gameover.addText("",50,Vector2f(800,350));
    gameover.addButton(Vector2f(800,450), Vector2f(100,50), &buttonQuit, [&window]() -> void{window.close();});

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
                case Event::Closed:
                    window.close();
                    break;

                case Event::MouseButtonPressed:
                    if (event.mouseButton.button == Mouse::Left)
                    {
                        Vector2i localPosition = Mouse::getPosition(window);
                        if(minigra.playing)
                        {
                            minigra.processMouseClick(1);
                        }else
                        {
                            int i = currentScenes.size()-1;
                            for (int j=0; j<currentScenes[i].buttons.size(); ++j)
                            {
                                if(currentScenes[i].buttons[j].getGlobalBounds().contains(localPosition.x, localPosition.y))
                                {
                                    currentScenes[i].buttonsFunction[j]();
                                }
                            }
                        }
                    }
                    break;
                case Event::MouseButtonReleased:
                    if (event.mouseButton.button == Mouse::Left)
                    {
                        if(minigra.playing)
                        {
                            minigra.processMouseClick(0);
                        }
                    }
                    break;
                case Event::MouseMoved:
                    if(minigra.playing)
                    {
                        minigra.processMousePosition(Mouse::getPosition(window).x, Mouse::getPosition(window).y);
                    }
                    break;
                case Event::TextEntered:
                    if(currentScenes[0].name == "new")
                    {
                        std::string temp = currentScenes[0].texts[1].getString();
                        if(event.text.unicode == '\b')
                        {
                            if(!temp.empty()) temp.pop_back();
                            currentScenes[0].texts[1].setString(temp);
                        }else
                        currentScenes[0].texts[1].setString(currentScenes[0].texts[1].getString() + event.text.unicode);
                    }
                    break;
                case Event::KeyReleased:
                    if(minigra.playing)
                    {
                        switch(event.key.scancode)
                        {
                            case Keyboard::Scan::D:
                            case Keyboard::Scan::Right:
                                minigra.processInput('D');
                                break;
                            case Keyboard::Scan::A:
                            case Keyboard::Scan::Left:
                                minigra.processInput('A');
                                break;
                            case Keyboard::Scan::W:
                            case Keyboard::Scan::Up:
                                minigra.processInput('W');
                                break;
                            case Keyboard::Scan::S:
                            case Keyboard::Scan::Down:
                                minigra.processInput('S');
                                break;
                        }
                    }
                    break;
                case Event::KeyPressed:
                    if(currentScenes[0].name == "new")
                    {
                        if(event.key.scancode == Keyboard::Scan::Enter) commitNewPlayer(currentScenes[0].texts[1].getString());
                    }
                    if(minigra.playing)
                    {
                        switch(event.key.scancode)
                        {
                            case Keyboard::Scan::D:
                            case Keyboard::Scan::Right:
                                minigra.processInput('d');
                                break;
                            case Keyboard::Scan::A:
                            case Keyboard::Scan::Left:
                                minigra.processInput('a');
                                break;
                            case Keyboard::Scan::W:
                            case Keyboard::Scan::Up:
                                minigra.processInput('w');
                                break;
                            case Keyboard::Scan::S:
                            case Keyboard::Scan::Down:
                                minigra.processInput('s');
                                break;
                            case Keyboard::Scan::R:
                                minigra.processInput('r');
                                break;
                        }
                    }
                    break;
                case Event::MouseWheelScrolled:
                    if(currentScenes[0].name == "load")
                    {
                        int speed = 15;
                        for(int i=0; i<currentScenes[0].shapes.size(); ++i)
                        {
                            currentScenes[0].shapes[i].move(0, event.mouseWheelScroll.delta*speed);
                        }

                        for(int i=8; i<currentScenes[0].texts.size(); ++i)
                        {
                            currentScenes[0].texts[i].move(0, event.mouseWheelScroll.delta*speed);
                        }

                        for(int i=0; i<currentScenes[0].buttons.size(); ++i)
                        {
                            currentScenes[0].buttons[i].move(0, event.mouseWheelScroll.delta*speed);
                        }
                    }
                    break;
            }
        }

        if(clock.getElapsedTime().asMilliseconds() > lastTick + 50 && minigra.playing)
        {
            minigra.progressGame();
            lastTick = clock.getElapsedTime().asMilliseconds();
        }

        if(minigra.playing && minigra.gameType == '0' )
        {
            minigra.playing = false;
            currentScenes[1].texts[0].setString("Punkty: " + std::to_string(minigra.points.points));
            switch(minigra.points.type)
            {
                case 'F':
                    if(minigra.points.points > loadedSave.pkt_fizyka) loadedSave.pkt_fizyka = minigra.points.points;
                    break;
                case 't':
                    loadedSave.motherlyLove += 15;
                    break;
                case 'C':
                    if(minigra.points.points > loadedSave.pkt_chemia) loadedSave.pkt_chemia = minigra.points.points;
                    break;
                case 'P':
                    if(minigra.points.points > loadedSave.pkt_programowanie) loadedSave.pkt_programowanie = minigra.points.points;
                    break;
                case 'I':
                    if(minigra.points.points > loadedSave.pkt_informatyka) loadedSave.pkt_informatyka = minigra.points.points;
                    break;
                case 'M':
                    if(minigra.points.points > loadedSave.pkt_metale) loadedSave.pkt_metale = minigra.points.points;
                    break;
                case 'm':
                    loadedSave.money += minigra.points.points;
                    break;
                case 'A':
                    if(minigra.points.points > loadedSave.pkt_algebra) loadedSave.pkt_algebra = minigra.points.points;
                    break;
                case 'a':
                    if(minigra.points.points > loadedSave.pkt_analiza) loadedSave.pkt_analiza = minigra.points.points;
                    break;
            }
            loadedSave.hour += 2;
            if(loadedSave.hour > 22)
            {
                loadedSave.hour = 0;
                loadedSave.day++;
                loadedSave.motherlyLove -= 2;
                if(loadedSave.day%5==3) loadedSave.money -= 450;
                if(loadedSave.day%5==0) loadedSave.money += loadedSave.motherlyLove*7;
            }
            loadedSave.sleep -= 15;
            loadedSave.hunger -= 15;
            checkForGameOver();
            updateGameWindow();
            loadedSave.saveFile();
        }

        window.clear(Color::Black);
        
        for (int i=0; i<currentScenes.size(); ++i)
        {
            currentScenes[i].animate(clock.getElapsedTime());
            for (int j=0; j<currentScenes[i].shapes.size(); ++j)
            {
                window.draw(currentScenes[i].shapes[j]);
            }

            for (int j=0; j<currentScenes[i].buttons.size(); ++j)
            {
                window.draw(currentScenes[i].buttons[j]);
            }

            for (int j=0; j<currentScenes[i].texts.size(); ++j)
            {
                window.draw(currentScenes[i].texts[j]);
            }
        }

        for (int j=0; j<minigra.shapes.size(); ++j)
        {
            window.draw(minigra.shapes[j]);
        }

        for (int j=0; j<minigra.texts.size(); ++j)
        {
            window.draw(minigra.texts[j]);
        }

        window.display();
    }

    return 0;
}