#include "UI.h"

    UI::UI(std::string text)
    {
        name = text;
        font.loadFromFile("./texture/font.ttf");
    }

    void UI::animate(sf::Time time)
    {
        for (auto i = 0; i < animations.size(); ++i)
        {
            shapes[animations[i].index].setPosition(sf::Vector2f(animations[i].x(time.asSeconds()), animations[i].y(time.asSeconds())));
            shapes[animations[i].index].setRotation(animations[i].r(time.asSeconds()));
            shapes[animations[i].index].setScale(animations[i].s(time.asSeconds()));
            if (animations[i].a(time.asSeconds()) > 255) shapes[animations[i].index].setColor(sf::Color(255, 255, 255, 255));
            else if (animations[i].a(time.asSeconds()) < 0) shapes[animations[i].index].setColor(sf::Color(255, 255, 255, 0));
            else shapes[animations[i].index].setColor(sf::Color(255, 255, 255, (int)animations[i].a(time.asSeconds())));
        }
    }

    void UI::add(sf::Vector2f pos, sf::Vector2f size, sf::Texture *text)
    {
        sf::Sprite shape;
        shape.setPosition(pos);
        shape.setTexture(*text);
        shape.setScale(size.x/shape.getTexture()->getSize().x, size.y/shape.getTexture()->getSize().y);
        shape.setOrigin((float)shape.getTexture()->getSize().x/2, (float)shape.getTexture()->getSize().y/2);
        shapes.push_back(shape);
    }

    void UI::addButton(sf::Vector2f pos, sf::Vector2f size, sf::Texture *text, std::function<void()> p_func)
    {
        sf::Sprite shape;
        shape.setPosition(pos);
        shape.setTexture(*text);
        shape.setScale(size.x/shape.getTexture()->getSize().x, size.y/shape.getTexture()->getSize().y);
        shape.setOrigin((float)shape.getTexture()->getSize().x/2, (float)shape.getTexture()->getSize().y/2);
        buttons.push_back(shape);
        buttonsFunction.push_back(p_func);
    }

    void UI::addAnim(int index, float (*p_func_x)(float), float (*p_func_y)(float), float (*p_func_r)(float), sf::Vector2f (*p_func_s)(float), int (*p_func_a)(float))
    {
        Animation anim;
        anim.index = index;
        anim.x = *p_func_x;
        anim.y = *p_func_y;
        anim.r = *p_func_r;
        anim.s = *p_func_s;
        anim.a = *p_func_a;
        animations.push_back(anim);
    }

    void UI::addText(std::string text, int size, sf::Vector2f pos)
    {
        sf::Text temp;
        temp.setFont(font);
        temp.setString(text);
        temp.setCharacterSize(size);
        temp.setFillColor(sf::Color::Black);
        temp.setPosition(pos);
        texts.push_back(temp);
    }
    
    void UI::remove(int index)
    {
        shapes.erase(shapes.begin()+index);
        int i = 0;
        while (i<animations.size())
        {
            if(animations[i].index == index)
            { 
                animations.erase(animations.begin()+i);
                continue;
            }
            ++i;
        }
    }

    void UI::removeButton(int index)
    {
        buttons.erase(buttons.begin()+index);
        buttonsFunction.erase(buttonsFunction.begin()+index);
    }

    void UI::removeText(int index)
    {
        texts.erase(texts.begin()+index);
    }