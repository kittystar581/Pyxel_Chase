#include <SFML/Graphics.hpp>
#include<iostream>
int main() {
    sf::RenderWindow window(sf::VideoMode(800, 800), "game");

   const float speed=0.199f; //speed

   //---------pl-----------
    sf::Texture tex_pl;
    tex_pl.loadFromFile("tmps/pl.png");
    sf::Sprite pl(tex_pl);
    pl.setPosition(400,400);
    //---------------------
    
    //--------pol---------
    sf::Texture tex_pol;
    tex_pol.loadFromFile("tmps/pol.png");
    sf::Sprite pol(tex_pol);
    pol.setPosition(260,172);
    //----------------------
    int point=0;
    

    sf::Text txt;
    sf::Font font;
    font.loadFromFile("tmps/font.otf");
    txt.setFont(font);

    txt.setString("Point:"+std::to_string(point));

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
    int pol_x=rand()%600+1;
    int pol_y=rand()%600+1;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::W)){

            pl.move(0,-speed);

        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::S)){


            pl.move(0,speed);

        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::A)){

            pl.move(-speed,0);

        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::D)){

            pl.move(speed,0);
            

        }

            else if(pol,pl.getPosition().y>760.085){

                pol,pl.setPosition(400,400);

            }else if(pol,pl.getPosition().y<-19.396){

                pol,pl.setPosition(400,400);

            }else if (pol,pl.getPosition().x<-25.2503)
            {
                pol,pl.setPosition(400,400);
            }else if(pol,pl.getPosition().x>777.985){
                pol,pl.setPosition(400,400);
            }else if (pl.getGlobalBounds().intersects(pol.getGlobalBounds())){

                point++;
                speed+0.000000000010;
                pol.setPosition(pol_x,pol_y);
                txt.setString("Point:"+std::to_string(point));
                



            }
        window.clear(sf::Color::Green);
        window.draw(pl);
        window.draw(pol);
        txt.setColor(sf::Color::Black);
        window.draw(txt);
        window.display();
    }
    return 0;
}