#ifdef _WIN32
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#pragma comment(linker, "/ENTRY:mainCRTStartup")
#endif

#include <SFML/Window.hpp>
using namespace sf;
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <cstdlib>
#include <random>
#include <string>
#include <sstream>
#include <fstream>
#include "game1.h"
#include "menu.h"

#include <random>
#include <type_traits> 

template<typename T>
T random_range(T min, T max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    if constexpr (std::is_integral_v<T>) {
        std::uniform_int_distribution<T> dis(min, max);
        return dis(gen);
    }
    else {
        std::uniform_real_distribution<T> dis(min, max);
        return dis(gen);
    }
}
void loadFont2(Font& font, std::string str) {
    font.openFromFile(str);
}
void PollEvents2(RenderWindow& window) {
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
void runGame2()
{
    float MaxV = 50.f;
    int MaxWin = 20;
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
    unsigned int width1 = 300;
    unsigned int height1 = 300;
    int summa = 0;
    int SmechenieOkna = 2;
    float Skor = 240.0f;

    const float windowV = 420.0f;

    float radii[80] = {};
    float positions[80][2] = {};
    float timeCounter = 0;
    float timeYabloko = 0;
    int activeCircles = 0;

    RenderWindow* window = new RenderWindow(VideoMode({ width1, height1 }), "main", Style::None);
    RenderWindow* window3 = new RenderWindow(VideoMode({ width1, height1 }), "view2", Style::None);
    RenderWindow* window2 = new RenderWindow(VideoMode({ 450, 50 }), "Schet", Style::None);

    Font font;
    loadFont2(font, "Fonts/arial.ttf");

    Text text1(font);
    text1.setFillColor(Color::White);
    text1.setOutlineThickness(0.1f);
    text1.setOutlineColor(Color::White);

    window->setFramerateLimit(60);
    window3->setFramerateLimit(60);
    window2->setFramerateLimit(60);

    window->setVerticalSyncEnabled(true);

    Texture textureDef, textureYabloko, textureDota, textureBilet;
    Texture textureRV, textureRL;

    textureRV.loadFromFile("images/Vpravo.png");
    textureRL.loadFromFile("images/Vlevo.png");
    textureDef.loadFromFile("images/NewHer.png");
    textureYabloko.loadFromFile("images/Matan2.png");
    textureDota.loadFromFile("images/Dota.png");
    textureBilet.loadFromFile("images/Bilet19.png");

    Sprite mainsp(textureDef);
    mainsp.setOrigin({ 350 / 2, 670 / 2 });
    mainsp.setTextureRect(IntRect(Vector2i(0, 0), Vector2i(350, 670)));

    Sprite Yabloko(textureYabloko);
    Yabloko.setOrigin({ textureYabloko.getSize().x / 2.f, textureYabloko.getSize().y / 2.f });
    Yabloko.setScale({ 0.1f, 0.1f });

    Sprite Bilet(textureBilet);
    Bilet.setOrigin({ textureBilet.getSize().x / 2.f, textureBilet.getSize().y / 2.f });
    Bilet.setScale({ 0.15f, 0.15f });

    Sprite Dota(textureDota);
    Dota.setOrigin({ textureDota.getSize().x / 2.f, textureDota.getSize().y / 2.f });
    Dota.setScale({ 0.15f, 0.15f });

    window->setPosition({ 50, 100 });
    window3->setPosition({ 800, 200 });
    window2->setPosition({ (1920 - 450) / 2, 5 });

    sf::CircleShape circles[80];

    for (int i = 0; i < 80; i++) {
        radii[i] = 0.0f;
        positions[i][0] = YablokoX;
        positions[i][1] = YablokoY;
    }

    sf::Clock timer;
    sf::Clock animClock;

    int animFrame = 0;
    float animSpeed = 0.1f;
    mainsp.setScale({ 0.4f, 0.4f });
    int WindowDirX = random_range(-1, 1);
    if (WindowDirX == 0) WindowDirX = 1;
    int WindowDirY = random_range(-1, 1);
    if (WindowDirY == 0) WindowDirY = 1;
    int WindowDirX3 = random_range(-1, 1);
    if (WindowDirX3 == 0) WindowDirX3 = -1;
    int WindowDirY3 = random_range(-1, 1);
    if (WindowDirY3 == 0) WindowDirY3 = 1;
    while (window->isOpen())
    {
        float deltaTime = timer.restart().asSeconds();
        timeCounter += deltaTime;
        timeYabloko += deltaTime;
        Vector2i pos1 = window->getPosition();
        pos1.x += static_cast<int>(WindowDirX * windowV * deltaTime);
        pos1.y += static_cast<int>(WindowDirY * windowV * deltaTime);
        window->setPosition(pos1);
        Vector2i pos3 = window3->getPosition();
        pos3.x += static_cast<int>(WindowDirX3 * windowV * deltaTime);
        pos3.y += static_cast<int>(WindowDirY3 * windowV * deltaTime);
        window3->setPosition(pos3);
        if (pos1.x <= 2 || pos1.x >= 1918 - width1) {
            WindowDirX = -WindowDirX;
        }
        if (pos1.y <= 2 || pos1.y >= 1020 - height1) {
            WindowDirY = -WindowDirY;
        }
        if (pos3.x <= 2 || pos3.x >= 1918 - width1) {
            WindowDirX3 = -WindowDirX3;
        }
        if (pos3.y <= 2 || pos3.y >= 1020 - height1) {
            WindowDirY3 = -WindowDirY3;
        }
        mainsp.setPosition({ mainAbsX - window->getPosition().x, mainAbsY - window->getPosition().y });
        Yabloko.setPosition({ YablokoX - window->getPosition().x, YablokoY - window->getPosition().y });
        Bilet.setPosition({ BiletX - window->getPosition().x, BiletY - window->getPosition().y });
        Dota.setPosition({ DotaX - window->getPosition().x, DotaY - window->getPosition().y });
        PollEvents2(*window);
        PollEvents2(*window2);
        PollEvents2(*window3);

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
        window->clear(Color(147, 150, 60, 255));
        window->draw(mainsp);
        window->draw(Yabloko);
        window->draw(Bilet);
        window->draw(Dota);
        for (int i = 0; i < activeCircles; i++) {
            window->draw(circles[i]);
        }
        window->display();
        window3->clear(Color(147, 150, 60, 255));
        mainsp.setPosition({ mainAbsX - window3->getPosition().x, mainAbsY - window3->getPosition().y });
        Yabloko.setPosition({ YablokoX - window3->getPosition().x, YablokoY - window3->getPosition().y });
        Bilet.setPosition({ BiletX - window3->getPosition().x, BiletY - window3->getPosition().y });
        Dota.setPosition({ DotaX - window3->getPosition().x, DotaY - window3->getPosition().y });
        window3->draw(mainsp);
        window3->draw(Yabloko);
        window3->draw(Bilet);
        window3->draw(Dota);
        for (int i = 0; i < activeCircles; i++) {
            circles[i].setPosition({ positions[i][0] - window3->getPosition().x, positions[i][1] - window3->getPosition().y });
            window3->draw(circles[i]);
        }
        window3->display();

        if (activeCircles == 80) {
            activeCircles = 0;
        }

        if ((abs(mainsp.getPosition().x - Yabloko.getPosition().x) < 150.f / 2) && (abs(mainsp.getPosition().y - Yabloko.getPosition().y) < 290.f / 2)) {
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
        BiletX += BiletVx * deltaTime;
        BiletY += BiletVy * deltaTime;
        DotaX += DotaVx * deltaTime;
        DotaY += DotaVy * deltaTime;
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
        text1.setPosition({ window2->getSize().x / 2.f, window2->getSize().y / 2.f });

        window2->clear(Color::Black);
        window2->draw(text1);
        window2->display();

        if (summa >= 4 || summa == -9999) {
            if (summa == 4) {
                std::ofstream out("results.txt", std::ios::app);
                if (out.is_open()) {
                    out << 2 << "\n";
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
            sf::sleep(sf::seconds(3.0f));
            window->close();
            window2->close();
            window3->close();
        }
    }

    delete window;
    delete window2;
    delete window3;
}