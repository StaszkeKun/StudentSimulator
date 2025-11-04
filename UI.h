#include <vector>
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>
#include <math.h>

struct Animation
{
    int index;
    float (*x)(float);
    float (*y)(float);
    float (*r)(float);
    int (*a)(float);
    sf::Vector2f (*s)(float);
};

class UI 
{
    public:
        typedef std::function<void()> p_func;
        std::vector<sf::Sprite> shapes;
        std::vector<sf::Sprite> buttons;
        std::vector<p_func> buttonsFunction;
        std::vector<Animation> animations;
        std::vector<sf::Text> texts;
        sf::Font font;
        std::string name;
        UI(std::string text);
        void animate(sf::Time time);
        void add(sf::Vector2f pos, sf::Vector2f size, sf::Texture *text);
        void addButton(sf::Vector2f pos, sf::Vector2f size, sf::Texture *text, std::function<void()> p_func);
        void addAnim(int index, float (*p_func_x)(float), float (*p_func_y)(float), float (*p_func_r)(float), sf::Vector2f (*p_func_s)(float), int (*p_func_a)(float));
        void remove(int index);
        void removeButton(int index);
        void addText(std::string text, int size, sf::Vector2f pos);
        void removeText(int index);
};