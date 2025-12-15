#ifdef _WIN32
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#pragma comment(linker, "/ENTRY:mainCRTStartup")
#endif

#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <cstdlib>
#include <random>
#include <string>
#include <sstream>
#include <fstream>
#include "game1.h"
#include "menu.h"
using namespace sf;

template<typename T>
T random_range(T min, T max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<T> dis(min, max);
    return dis(gen);
}
void loadFont(Font& font, std::string str) {
    font.openFromFile(str);
}
void PollEvents(RenderWindow& window) {
    while (const std::optional event = window.pollEvent())
    {
        if (event->is< Event::Closed>()) {
            window.close();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->scancode == sf::Keyboard::Scan::Escape)
            {
                window.close();
            }
        }
    }
}
void runGame1()
{
    float MaxV = 50.f;
    float YablokoX = random_range(100.f, 1800.f);
    float YablokoY = random_range(100.f, 900.f);
    float YablokoVx = random_range(-MaxV, MaxV);
    float YablokoVy = random_range(-MaxV, MaxV);
    float BiletX = random_range(100.f, 1800.f);
    float BiletY = random_range(100.f, 900.f);
    float BiletVx = random_range(-MaxV, MaxV);
    float BiletVy = random_range(-MaxV, MaxV);
    float DotaX = random_range(100.f, 1800.f);
    float DotaY = random_range(100.f, 900.f);
    float DotaVx = random_range(-MaxV, MaxV);
    float DotaVy = random_range(-MaxV, MaxV);
    float mainAbsX = 100.f;
    float mainAbsY = 350.f;
    unsigned int width1 = 400;
    int summa = 0;
    unsigned int height1 = 500;
    int SmechenieOkna = 2;
    float Skor = 120.0f;
    float radii[80];
    float positions[80][2] = {};
    float timeCounter = 0;
    float timeYabloko = 0;
    int activeCircles = 0;
    RenderWindow* window = new RenderWindow(VideoMode({ width1, height1 }), "main", Style::None);
    RenderWindow* window2 = new RenderWindow(VideoMode({ 450, 50 }), "Schet", Style::None);
    Font font;
    loadFont(font, "Fonts/arial.ttf");
    Text text1(font);
    text1.setFillColor(Color::White);
    text1.setOutlineThickness(0.1f);
    text1.setOutlineColor(Color::White);
    window->setFramerateLimit(60);
    window2->setFramerateLimit(60);
    window->setVerticalSyncEnabled(true);
    Texture textureDef, textureYabloko, textureDota, textureBilet;
    Texture textureRV, textureRL;
    textureRV.loadFromFile("images/Vpravo.png");
    textureRL.loadFromFile("images/Vlevo.png");
    textureDef.loadFromFile("images/NewHer.png");
    textureYabloko.loadFromFile("images/Matan.png");
    textureDota.loadFromFile("images/Dota.png");
    textureBilet.loadFromFile("images/Bilet19.png");
    Sprite mainsp(textureDef);
    mainsp.setOrigin({ 350 / 2,670 / 2 });
    mainsp.setTextureRect(IntRect(
        Vector2i(0, 0),
        Vector2i(350, 670)
    ));
    Sprite Yabloko(textureYabloko);
    Yabloko.setOrigin({ textureYabloko.getSize().x / 2.f, textureYabloko.getSize().y / 2.f });
    Yabloko.setScale({ .1f,.1f });
    Sprite Bilet(textureBilet);
    Bilet.setOrigin({ textureBilet.getSize().x / 2.f, textureBilet.getSize().y / 2.f });
    Bilet.setScale({ .15f,.15f });
    Sprite Dota(textureDota);
    Dota.setOrigin({ textureDota.getSize().x / 2.f, textureDota.getSize().y / 2.f });
    Dota.setScale({ .15f,.15f });
    window->setPosition({ 0,0 });
    window2->setPosition({ (1920 - 450) / 2,5 });
    sf::CircleShape circles[80];
    sf::Color colors[80];
    for (int i = 0; i < 80; i++) {
        radii[i] = 0.0;
        positions[i][0] = YablokoX;
        positions[i][1] = YablokoY;
        colors[i] = sf::Color::Red;
    }
    sf::Clock timer;
    sf::Clock animClock;
    int animFrame = 0;
    float animSpeed = 0.1f;
    mainsp.setScale({ 0.4f,0.4f });
    while (window->isOpen())
    {
        float deltaTime = timer.restart().asSeconds();
        timeCounter += deltaTime;
        timeYabloko += deltaTime;
        mainsp.setPosition({ mainAbsX - window->getPosition().x, mainAbsY - window->getPosition().y });
        Yabloko.setPosition({ YablokoX - window->getPosition().x,YablokoY - window->getPosition().y });
        Bilet.setPosition({ BiletX - window->getPosition().x,BiletY - window->getPosition().y });
        Dota.setPosition({ DotaX - window->getPosition().x,DotaY - window->getPosition().y });
        Yabloko.setTexture(textureYabloko);
        Bilet.setTexture(textureBilet);
        Dota.setTexture(textureDota);
        PollEvents(*window);
        PollEvents(*window2);
        mainsp.setTexture(textureDef);
        if (timeCounter >= 0.4f) {
            int index = activeCircles % 80;
            positions[index][0] = YablokoX;
            positions[index][1] = YablokoY;
            radii[index] = 0.0f;
            circles[index].setFillColor(Color::Transparent);
            circles[index].setOutlineColor(Color::Red);
            circles[index].setOutlineThickness(5);
            if (activeCircles < 80)
                activeCircles++;
            timeCounter = 0.f;
        }
        for (int i = 0; i < activeCircles; i++) {
            radii[i] += 250.0f * deltaTime;
            circles[i].setRadius(radii[i]);
            circles[i].setOrigin({ radii[i], radii[i] });
            circles[i].setPosition({
            positions[i][0] - window->getPosition().x,
            positions[i][1] - window->getPosition().y
                });
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        {
            mainAbsX += Skor * deltaTime;
            mainsp.setTexture(textureRV);
            if (animClock.getElapsedTime().asSeconds() > animSpeed) {
                animFrame = (animFrame + 1) % 11;
                mainsp.setTextureRect(IntRect(
                    Vector2i(animFrame * 350, 0),
                    Vector2i(350, 670)
                ));

                animClock.restart();
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        {
            mainAbsX -= Skor * deltaTime;
            mainsp.setTexture(textureRL);
            if (animClock.getElapsedTime().asSeconds() > animSpeed) {
                if (animFrame == 0) {
                    animFrame = 11;
                }
                animFrame = (animFrame - 1) % 11;
                mainsp.setTextureRect(IntRect(
                    Vector2i(animFrame * 350, 0),
                    Vector2i(350, 670)
                ));

                animClock.restart();
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        {
            mainAbsY -= Skor * deltaTime;
            mainsp.setTextureRect(IntRect(
                Vector2i(0, 0),
                Vector2i(350, 670)
            ));
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        {
            mainAbsY += Skor * deltaTime;
            mainsp.setTextureRect(IntRect(
                Vector2i(0, 0),
                Vector2i(350, 670)
            ));
        }
        if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            mainsp.setTexture(textureDef);
            mainsp.setTextureRect(IntRect(
                Vector2i(0, 0),
                Vector2i(350, 670)
            ));

            animFrame = 0;
        }
        if (mainsp.getPosition().x - 150 / 2 < 00.0) {
            window->setPosition({ window->getPosition().x - SmechenieOkna,window->getPosition().y });
            mainsp.move({ .3f,0 });
        }
        if (mainsp.getPosition().x + 150 / 2 > width1) {
            window->setPosition({ window->getPosition().x + SmechenieOkna,window->getPosition().y });
            mainsp.move({ -.3f,0 });
        }
        if (mainsp.getPosition().y + 280 / 2 > height1) {
            window->setPosition({ window->getPosition().x,window->getPosition().y + SmechenieOkna });
            mainsp.move({ 0,-.3f });
        }
        if (mainsp.getPosition().y - 280 / 2 < 0.0) {
            window->setPosition({ window->getPosition().x,window->getPosition().y - SmechenieOkna });
            mainsp.move({ 0,.3f });
        }
        window->clear(Color(147, 150, 60, 255));
        window2->clear(Color::Black);
        window->draw(mainsp);
        window->draw(Yabloko);
        window->draw(Bilet);
        window->draw(Dota);
        for (int i = 0; i < activeCircles; i++) {
            window->draw(circles[i]);
        }
        if (activeCircles == 80) {
            activeCircles = 0;
        }
        if ((abs(mainsp.getPosition().x - Yabloko.getPosition().x) < 130.f / 2) && (abs(mainsp.getPosition().y - Yabloko.getPosition().y) < 240.f / 2)) {
            summa++;
            YablokoX = random_range(100.f, 1800.f);
            YablokoY = random_range(100.f, 900.f);
            MaxV *= 2;
            YablokoVx = random_range(-MaxV, MaxV);
            YablokoVy = random_range(-MaxV, MaxV);
            BiletVx = random_range(-MaxV, MaxV);
            BiletVy = random_range(-MaxV, MaxV);
            DotaVx = random_range(-MaxV, MaxV);
            DotaVy = random_range(-MaxV, MaxV);
            activeCircles = 0;
        }
        if ((abs(mainsp.getPosition().x - Dota.getPosition().x) < 130.f / 2) && (abs(mainsp.getPosition().y - Dota.getPosition().y) < 240.f / 2)) {
            DotaX = random_range(100.f, 1800.f);
            DotaY = random_range(100.f, 900.f);
            summa--;
        }
        YablokoX += YablokoVx * deltaTime;
        YablokoY += YablokoVy * deltaTime;
        if (YablokoX > 1890 || YablokoX < 0) {
            YablokoVx = -YablokoVx;
        }
        if (YablokoY > 1050 || YablokoY < 0) {
            YablokoVy = -YablokoVy;
        }
        BiletX += BiletVx * deltaTime;
        BiletY += BiletVy * deltaTime;
        if (BiletX > 1890 || BiletX < 0) {
            BiletVx = -BiletVx;
        }
        if (BiletY > 1050 || BiletY < 0) {
            BiletVy = -BiletVy;
        }
        DotaX += DotaVx * deltaTime;
        DotaY += DotaVy * deltaTime;
        if (DotaX > 1890 || DotaX < 0) {
            DotaVx = -DotaVx;
        }
        if (DotaY > 1050 || DotaY < 0) {
            DotaVy = -DotaVy;
        }

        std::wstringstream sStream;
        if (summa == 4) {
            sStream << "WINWINWIN";
        }
        else if ((abs(mainsp.getPosition().x - Bilet.getPosition().x) < 130.f / 2) && (abs(mainsp.getPosition().y - Bilet.getPosition().y) < 240.f / 2)) {
            summa = -9999;
            sStream << L"Вы словили билет №19";
        }
        else {
            sStream << L"Ваше понимание матана: " << summa * 25 << "%";
        }
        text1.setString(sStream.str());
        text1.setOrigin(text1.getGlobalBounds().size / 2.0f);
        text1.setPosition({ window2->getSize().x / 2.f,window2->getSize().y / 2.f });
        window2->draw(text1);
        window->display();
        window2->display();
        if (summa >= 4 || summa == -9999) {
            if (summa == 4) {
                std::ofstream out("results.txt", std::ios::app);
                if (out.is_open()) {
                    out << 1 << "\n";
                    out.close();
                }
            }
            if (summa == -9999) {
                std::ofstream out("results.txt", std::ios::app);
                if (out.is_open()) {
                    out << -1 << "\n";
                    out.close();
                }
            }
            sleep(seconds(3));
            window->close();
            window2->close();
        }
    }
    delete window;
    delete window2;
}