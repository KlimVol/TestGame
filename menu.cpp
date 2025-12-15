#ifdef _WIN32
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#pragma comment(linker, "/ENTRY:mainCRTStartup")
#endif

#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <fstream>
#include "menu.h"
using namespace sf;

int runMenu()
{
    std::ifstream in("results.txt");

    if (!in.is_open()) {
        return -1;
    }

    bool victory1 = false;
    bool victory2 = false;
    int value;

    while (in >> value) {
        if (value == 1) {
            victory1 = true;
        }
        else if (value == 2) {
            victory2 = true;;
        }
    }

    in.close();
    sf::Clock timer;
    int Curr = 2;
    float timeCounter = 0;
    bool flagDvizh = 0;
    float speed = 100.0f;
    Clock clockMess;
    RenderWindow window(VideoMode({ 1920, 420 }), L"我不好", Style::None);
    window.setPosition({ 0,300 });
    RenderWindow* krasotaNiz[2];
    RenderWindow* krasotaVerh[2];
    Texture textureMatan, textureMatan2, textureDota, textureBilet, textureMatanVic, textureMatan2Vic;
    textureMatan.loadFromFile("images/Matan.png");
    textureMatanVic.loadFromFile("images/MatanVic.png");
    textureMatan2.loadFromFile("images/Matan2.png");
    textureMatan2Vic.loadFromFile("images/Matan2Vic.png");
    textureDota.loadFromFile("images/Dota.png");
    textureBilet.loadFromFile("images/Bilet19.png");
    Sprite matan(textureMatan);
    Sprite matan2(textureMatan2);
    if (victory1) {
        matan.setTexture(textureMatanVic);
    }
    if (victory2) {
        matan2.setTexture(textureMatan2Vic);
    }
    matan.setScale({ 0.25f,0.25f });
    matan.setOrigin({ textureMatan.getSize().x / 2.f,textureMatan.getSize().y / 2.f });
    matan.setPosition({ 75,75 });
    matan2.setScale({ 0.25f,0.25f });
    matan2.setOrigin({ textureMatan2.getSize().x / 2.f,textureMatan.getSize().y / 2.f });
    matan2.setPosition({ 75,75 });
    Sprite dota(textureDota);
    dota.setScale({ 0.25f,0.25f });
    dota.setOrigin({ textureDota.getSize().x / 2.f,textureDota.getSize().y / 2.f });
    dota.setPosition({ 75,75 });
    Sprite bilet(textureBilet);
    bilet.setScale({ 0.25f,0.25f });
    bilet.setOrigin({ textureBilet.getSize().x / 2.f,textureBilet.getSize().y / 2.f });
    bilet.setPosition({ 75,75 });
    krasotaVerh[0] = new RenderWindow(VideoMode({ 150,150 }), "1", Style::None);
    krasotaVerh[1] = new RenderWindow(VideoMode({ 150,150 }), "1", Style::None);
    krasotaVerh[0]->setPosition({ 150, 0 });
    krasotaVerh[1]->setPosition({ 1620, 150 });
    krasotaNiz[0] = new RenderWindow(VideoMode({ 150,150 }), "1", Style::None);
    krasotaNiz[1] = new RenderWindow(VideoMode({ 150,150 }), "1", Style::None);
    krasotaNiz[0]->setPosition({ 150, 720 });
    krasotaNiz[1]->setPosition({ 1620, 870 });
    Font font;
    Font font1;
    if (!font.openFromFile("Fonts/arial.ttf")) {
        //А я хз че тут писать, даже вывести ошибку ведь некуда толком
    }
    if (!font1.openFromFile("Fonts/Bodega.ttf")) {
        //А я хз че тут писать, даже вывести ошибку ведь некуда толком
    }
    Text playText(font);
    Text game1(font);
    Text game2(font);
    Text Vvedenie(font);
    Text Instruct(font);
    Text Message(font);
    window.setVerticalSyncEnabled(true);
    if (font1.getInfo().family != "") {
        Message.setFont(font1);
        Message.setString(L"границы - есть иллюзия творцов");
        Message.setCharacterSize(100);
        Message.setFillColor(Color::White);

        FloatRect MessBounds = Message.getGlobalBounds();
        Message.setPosition({ 1920 / 2 - MessBounds.size.x / 2, -10.0f });
    }
    float MessWidth = Message.getGlobalBounds().size.x;
    if (font.getInfo().family != "") {
        playText.setFont(font);
        playText.setString(L"ВЫХОД");
        playText.setCharacterSize(60);
        playText.setFillColor(Color::White);

        FloatRect playBounds = playText.getGlobalBounds();
        playText.setOrigin({ playBounds.size.x / 2.0f, playBounds.size.y / 2.0f });
        playText.setPosition({ 1920 / 2, 200.0f });
    }
    if (font.getInfo().family != "") {
        game1.setFont(font);
        game1.setString(L"Часть 1");
        game1.setCharacterSize(60);
        game1.setFillColor(Color::White);

        FloatRect game1Bounds = game1.getGlobalBounds();
        game1.setOrigin({ game1Bounds.size.x / 2.0f, game1Bounds.size.y / 2.0f });
        game1.setPosition({ 1920 / 3 - 80, 330.0f });
    }
    if (font.getInfo().family != "") {
        game2.setFont(font);
        game2.setString(L"Часть 2");
        game2.setCharacterSize(60);
        game2.setFillColor(Color::White);

        FloatRect game2Bounds = game2.getGlobalBounds();
        game2.setOrigin({ game2Bounds.size.x / 2.0f, game2Bounds.size.y / 2.0f });
        game2.setPosition({ 1920 / 3 * 2 + 80, 330.0f });
    }
    if (font.getInfo().family != "") {
        Vvedenie.setFont(font);
        Vvedenie.setString(L"                Вы – студент первого курса МФТИ\nВаша задача - подготовиться к экзамену по матану\n На вашем пути встретяться проблемы. Первая –\n                 управление WASD я не добавил");
        Vvedenie.setCharacterSize(25);
        Vvedenie.setFillColor(Color::White);

        FloatRect VvedenieBounds = Vvedenie.getGlobalBounds();
        Vvedenie.setOrigin({ 0, 0 });
        Vvedenie.setPosition({ 70, 160.f });
    }
    if (font.getInfo().family != "") {
        Instruct.setFont(font);
        Instruct.setString(L"Собирайте знания\nОстерегайесь опасных увлечений\nСтарайтесь не вытянуть плохой билет\nДота– -25% от знаний. Билет №19 – смерть");
        Instruct.setCharacterSize(25);
        Instruct.setFillColor(Color::White);

        FloatRect InstructBounds = Instruct.getGlobalBounds();
        Instruct.setOrigin({ InstructBounds.size.x / 2.0f, InstructBounds.size.y / 2.0f });
        Instruct.setPosition({ 1470, 210.f });
    }
    RectangleShape buttonVih({ 300.0f, 110.0f });
    RectangleShape button1({ 300.0f, 110.0f });
    RectangleShape button2({ 300.0f, 110.0f });
    buttonVih.setFillColor(Color(255, 36, 3));
    buttonVih.setOrigin({ 150.0f, 40.0f });
    buttonVih.setPosition({ 1920 / 2, 200.0f });
    button1.setFillColor(Color(14, 201, 192));
    button1.setOrigin({ 150.0f, 40.0f });
    button1.setPosition({ 1920 / 3 - 80, 330.0f });
    button2.setFillColor(Color(14, 201, 192));
    button2.setOrigin({ 150.0f, 40.0f });
    button2.setPosition({ 1920 / 3 * 2 + 80, 330.0f });
    while (window.isOpen())
    {
        float deltaTime = timer.restart().asSeconds();
        timeCounter += deltaTime;
        if (Message.getPosition().x + MessWidth < 0) {
            Message.setPosition({ float(window.getSize().x), Message.getPosition().y });
        }
        if (timeCounter >= 0.05f) {
            timeCounter = 0.f;
            //Message.move({-3, 0});
            krasotaVerh[0]->setPosition({ (krasotaVerh[0]->getPosition().x + Curr),krasotaVerh[0]->getPosition().y });
            krasotaVerh[1]->setPosition({ (krasotaVerh[1]->getPosition().x - Curr),krasotaVerh[1]->getPosition().y });
            krasotaNiz[0]->setPosition({ (krasotaNiz[0]->getPosition().x + Curr),krasotaNiz[0]->getPosition().y });
            krasotaNiz[1]->setPosition({ (krasotaNiz[1]->getPosition().x - Curr),krasotaNiz[1]->getPosition().y });
            if (krasotaNiz[1]->getPosition().x < 0 || krasotaNiz[1]->getPosition().x > 1770) {
                Curr = -Curr;
            }
        }

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>()) {
                for (int i = 0; i < 2; ++i) {
                    krasotaNiz[i]->close();
                    delete krasotaNiz[i];
                    krasotaVerh[i]->close();
                    delete krasotaVerh[i];
                }
                window.close();
            }

            if (const auto* mousePressed = event->getIf<Event::MouseButtonPressed>())
            {
                if (mousePressed->button == Mouse::Button::Left)
                {
                    Vector2i pixelPos = Mouse::getPosition(window);
                    Vector2f worldPos = window.mapPixelToCoords(pixelPos);
                    if (buttonVih.getGlobalBounds().contains(worldPos))
                    {
                        for (int i = 0; i < 2; ++i) {
                            krasotaNiz[i]->close();
                            delete krasotaNiz[i];
                            krasotaNiz[i] = nullptr;
                            krasotaVerh[i]->close();
                            delete krasotaVerh[i];
                            krasotaVerh[i] = nullptr;
                        }
                        return -1;
                    }
                    else if (button1.getGlobalBounds().contains(worldPos))
                    {
                        for (int i = 0; i < 2; ++i) {
                            krasotaNiz[i]->close();
                            delete krasotaNiz[i];
                            krasotaNiz[i] = nullptr;
                            krasotaVerh[i]->close();
                            delete krasotaVerh[i];
                            krasotaVerh[i] = nullptr;
                        }
                        return 1;
                    }
                    else if (button2.getGlobalBounds().contains(worldPos))
                    {
                        for (int i = 0; i < 2; ++i) {
                            krasotaNiz[i]->close();
                            delete krasotaNiz[i];
                            krasotaNiz[i] = nullptr;
                            krasotaVerh[i]->close();
                            delete krasotaVerh[i];
                            krasotaVerh[i] = nullptr;
                        }
                        return 2;
                    }
                }
            }

            if (const auto* keyPressed = event->getIf<Event::KeyPressed>())
            {
                if (keyPressed->scancode == Keyboard::Scan::Escape)
                {
                    window.close();
                }
            }
        }

        window.clear(Color::Black);
        window.draw(buttonVih);
        window.draw(button1);
        window.draw(button2);
        window.draw(Message);
        if (font.getInfo().family != "") {
            window.draw(playText);
            window.draw(Vvedenie);
            window.draw(Instruct);
            window.draw(game1);
            window.draw(game2);
        }
        for (int i = 0; i < 2; ++i) {
            krasotaNiz[i]->clear(Color::Black);
            krasotaVerh[i]->clear(Color::Black);
            krasotaVerh[0]->draw(matan);
            krasotaVerh[1]->draw(matan2);
            krasotaNiz[1]->draw(dota);
            krasotaNiz[0]->draw(bilet);
            krasotaNiz[i]->display();
            krasotaVerh[i]->display();
        }
        window.display();
    }

    return 0;
}