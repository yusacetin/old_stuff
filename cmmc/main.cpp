#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>

#define newl "\n"

class Tools{
    public:
    static sf::Vector2f polar2cartesian(sf::Vector2f center, sf::Vector2f polar_pos){
        double dx = polar_pos.x * cos(polar_pos.y);
        double dy = polar_pos.x * sin(polar_pos.y);
        double x = center.x + dx;
        double y = center.y + dy;
        return sf::Vector2f(x, y);
    }

    static double distance(sf::Vector2f p1, sf::Vector2f p2){
        return sqrt(pow((p2.y - p1.y), 2) + pow((p2.x - p1.x), 2));
    }

    static double angle(sf::Vector2f self, sf::Vector2f con){
        double theta = atan((con.y-self.y)/(con.x-self.x));
        return theta;
    }
};

class Circle{
    public:
    sf::RenderWindow* window;
    int points = 300;
    int multiplier = 81;

    sf::Vector2f center;
    double circle_r;
    double rotation = 0;

    double line_thickness = 5.0;
    double vertex_r = 2;

    void initialize(sf::RenderWindow* setwindow){
        window = setwindow;
        center = sf::Vector2f(window->getSize().x/2, window->getSize().y/2);
        circle_r = window->getSize().y/3;
    }

    Circle(sf::RenderWindow* setwindow){
        initialize(setwindow);
    }

    Circle(){}

    void move_center(double dx, double dy){
        center.x += dx;
        center.y += dy;
    }

    void zoom(sf::Vector2f sp, double ds){ //scroll position and delta scroll
        double scroll_const = circle_r / 10;
        double scroll_amount = ds * scroll_const;

        double oldr = circle_r;
        circle_r += scroll_amount;

        double cx = sp.x; double cy = sp.y;
        double olddx = abs(cx - center.x);
        double olddy = abs(cy - center .y);

        double dx = circle_r*olddx/oldr-olddx;
        double dy = circle_r*olddy/oldr-olddy;

        if (sp.x >= center.x){
            move_center(-dx, 0);
        }else{
            move_center(dx, 0);
        }

        if (sp.y >= center.y){
            move_center(0, -dy);
        }else{
            move_center(0, dy);
        }
    }

    sf::Vector2f get_cartesian_pos(int index, double da){
        double azimuth = index * da + rotation;
        sf::Vector2f polar_pos(circle_r, azimuth);
        sf::Vector2f cart_pos = Tools::polar2cartesian(center, polar_pos);
        return cart_pos;
    }

    void draw(){
        //draw center point
        /*sf::CircleShape center_point(vertex_r);
        center_point.setPosition(center.x-vertex_r, center.y-vertex_r);
        window->draw(center_point);*/

        double da = 2*M_PI / points; //delta angle

        //draw terminal vertices and lines
        for (int i=0; i<points; i++){
            //draw line
            sf::Vector2f self_pos = get_cartesian_pos(i, da);
            int con_index = (i * multiplier) % points;
            sf::Vector2f con_pos = get_cartesian_pos(con_index, da);

            sf::VertexArray lines(sf::LinesStrip, 2);
            lines[0].position = self_pos;
            lines[1].position = con_pos;
            window->draw(lines);

            //draw vertex
            sf::CircleShape vertex(vertex_r);
            vertex.setFillColor(sf::Color(240,240,240));
            sf::Vector2f realpos = get_cartesian_pos(i, da);
            realpos.x -= vertex_r;
            realpos.y -= vertex_r;
            vertex.setPosition(realpos);
            window->draw(vertex);
        }

        //draw circumference
        sf::CircleShape circum(circle_r);
        circum.setPosition(center.x-circle_r, center.y-circle_r);
        circum.setOutlineThickness(1);
        circum.setFillColor(sf::Color::Transparent);
        circum.setPointCount(10000);
        window->draw(circum);
    }
};

Circle circle;
sf::RenderWindow window;
sf::ContextSettings settings;

bool dragging = false;
bool zooming = false;
sf::Vector2f mouse_pos;
double right_down;
void events(){
    sf::Event event;
    while (window.pollEvent(event)){
        switch (event.type){
            case sf::Event::Closed:
                window.close(); break;
            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Escape){
                    window.close();
                }
                break;
            case sf::Event::MouseButtonPressed:
                if (event.mouseButton.button == sf::Mouse::Left && !zooming){
                    dragging = true;
                    mouse_pos = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
                }else if (event.mouseButton.button == sf::Mouse::Right && !dragging){
                    zooming = true;
                    mouse_pos = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
                    right_down = event.mouseButton.y;
                }
                break;
            case sf::Event::MouseMoved:
                if (dragging){
                    double dx = event.mouseMove.x - mouse_pos.x;
                    double dy = event.mouseMove.y - mouse_pos.y;
                    circle.move_center(dx, dy);
                    mouse_pos.x = event.mouseMove.x;
                    mouse_pos.y = event.mouseMove.y;
                }else if (zooming){
                    double dy = event.mouseMove.y - right_down;
                    circle.zoom(mouse_pos, dy/10);
                    right_down = event.mouseMove.y;
                }
                break;
            case sf::Event::MouseButtonReleased:
                if (event.mouseButton.button == sf::Mouse::Left){
                    dragging = false;
                }else if (event.mouseButton.button == sf::Mouse::Right){
                    zooming = false;
                }
                break;
            case sf::Event::MouseWheelScrolled:
                if (event.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel){
                    double ds = event.mouseWheelScroll.delta;
                    double scroll_posx = event.mouseWheelScroll.x;
                    double scroll_posy = event.mouseWheelScroll.y;
                    sf::Vector2f scroll_pos(scroll_posx, scroll_posy);
                    circle.zoom(scroll_pos, ds);
                }
                break;
            case sf::Event::TextEntered:
                switch (event.text.unicode){
                    case 'q':
                        circle.multiplier += 1;
                        std::cout << "Multiplier: " << circle.multiplier << newl;
                        break;
                    case 'w':
                        circle.multiplier -= 1;
                        std::cout << "Multiplier: " << circle.multiplier << newl;
                        break;
                    case 'e': 
                        circle.points += 1;
                        std::cout << "Points: " << circle.points << newl;
                        break;
                    case 'r':
                        circle.points -= 1;
                        std::cout << "Points: " << circle.points << newl;
                        break;
                    case 'f':
                        sf::VideoMode screen = sf::VideoMode::getDesktopMode();
                        if (screen.width <= window.getSize().x && screen.height <= window.getSize().y){
                            window.create(sf::VideoMode(800, 600, 32), "Circular Modular Multiplication", sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize, settings);
                        }else{
                            window.create(sf::VideoMode(screen.width, screen.height, 32), "Circular Modular Multiplication", sf::Style::Fullscreen, settings);
                        }
                        break;
                }
                break;
            case sf::Event::Resized:
                double neww = event.size.width;
                double newh = event.size.height;
                window.create(sf::VideoMode(neww, newh, 32), "Circular Modular Multiplication", sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize, settings);
                break;
        }
    }
}

int main(){
    settings.antialiasingLevel = 10;
    window.create(sf::VideoMode(800, 600, 32), "Circular Modular Multiplication", sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize, settings);
    window.setVerticalSyncEnabled(true);
    circle.initialize(&window);

    sf::Clock clock;
    while (window.isOpen()){
        float elapsed = clock.getElapsedTime().asSeconds();
        clock.restart();
        window.clear(sf::Color(16,16,16));
        events();

        // ### Main loop Begins

        circle.draw();

        // ### Main loop ends

        window.display();
    }

    return 0;
}
