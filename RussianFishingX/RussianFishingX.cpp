#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>

#include "CatchObjects.h"
#include "Player.h"
#include "TMSI.h" 

using namespace sf;
using namespace std;

//Класс Облаков
class Clouds 
{
    Texture clouds_texture;
    RectangleShape clouds1;
    RectangleShape clouds2;
    float timeClouds;
public:
    Clouds() 
    {
        clouds_texture.loadFromFile("Image/clouds.png");

        clouds1.setSize(Vector2f(1280, 720));
        clouds2.setSize(Vector2f(1280, 720));

        clouds1.setTexture(&clouds_texture);
        clouds2.setTexture(&clouds_texture);

        clouds2.setPosition(Vector2f(1280, 0));
    }

    void set_timeClouds(float time) //метод, задающий время для объекта
    {
        timeClouds = time / 12000;
    }

    void CloudsMove(Vector2f& pos) // Метод движения объекта
    {
        clouds1.move(-0.2 * timeClouds, 0);
        pos = clouds1.getPosition();
        if (pos.x < -1280) clouds1.setPosition(1280, pos.y);

        clouds2.move(-0.2 * timeClouds, 0);
        pos = clouds2.getPosition();
        if (pos.x < -1280) clouds2.setPosition(1280, pos.y);
    }

    void CloudsDraw(RenderWindow& win) //метод отрисовки объекта
    {
        win.draw(clouds1);
        win.draw(clouds2);
    }
};

//функция для создания случайного объъекта для ловли
unique_ptr<CatchObj> CreateRandom(bool flag, float time);

int main() {
    srand(static_cast<unsigned>(time(0)));

    int i;//вспомогательная переменная для циклов
 
    //Задаем название окна
    RenderWindow win(VideoMode(1280, 720), L"Русская рыбалка X");

    //Создаем объект класса звуки
    Sounds sounds;

    //Начинаем проигрывать фоновую музыку
    sounds.MusicPlay();

    //Логотип игры
    Image icon;
    if (!icon.loadFromFile("Image/clownfish.png")) 
    {
        return 1;
    }
    win.setIcon(32, 32, icon.getPixelsPtr());

    //Фон
    Texture texture_fon;
    texture_fon.loadFromFile("Image/background.png");
    RectangleShape Background(Vector2f(1280, 720));
    Background.setTexture(&texture_fon);

    //Создаем объект класса меню
    Menu menu;

    Interface interface;

    //Облака
    Clouds clouds;

    //Создание игрового объекта
    Player boat;

    //создаем контейнер для хранения объектов для ловли
    vector<unique_ptr<CatchObj>> catchObj;

    //вспомагательныый указатель на класс рыб
    Fish* fish = nullptr;

    Vector2f pos;
    Clock clock, clockAnim;
    float time;
    float newObjectTime = 0;
    const float spawnInterval = 3000000;
    bool hooked = false;
    bool collision = false;
    bool GameStarted = false;

    while (win.isOpen())
    {
        if (!GameStarted || interface.get_RemHealth() == 3)//проверяем на то запущена ли игра или остались ли жизни
        {
            if (interface.get_RemHealth() == 3)//если жизней не осталось
            {
                while (!Keyboard::isKeyPressed(Keyboard::Escape))//выводим результаты 
                    interface.ShowResults(win);
                menu.inMenu();
                interface.ResetHealth();
            }
            menu.Draw(win);//выводим на экран меню
            GameStarted = true;
            interface.reset_score();
        }
        else
        {
            Event event;
            time = clock.getElapsedTime().asMicroseconds();
            clouds.set_timeClouds(time);//задаем время для облаков
            boat.set_timePlayer(time);//задаем время для лодки
            newObjectTime += time;

            //с определенным интервалов создаются объекты в двух линиях
            if (newObjectTime >= spawnInterval)
            {
                catchObj.push_back(CreateRandom(true, time));  // Верхняя линия
                catchObj.push_back(CreateRandom(false, time)); // Нижняя линия
                newObjectTime = 0;
            }

            clock.restart();

            // Управление лодкой
            boat.PlayerControl(win, event);

            // Движение облаков
            clouds.CloudsMove(pos);

            // Движение Игрока
            boat.PlayerMove(pos);

            //Проверяем поймана ли рыба
            if (hooked == true)
                fish->FishCatched(boat.getHMove(), boat.getHook());

            // Проверка столкновений
            for (auto it = catchObj.begin(); it != catchObj.end(); )
            {
                if (boat.getHook().getGlobalBounds().intersects((*it)->getShape().getGlobalBounds())) //если что-то поймали
                {
                    if (dynamic_cast<Fish*>(it->get()) == nullptr)  // Если объект не является рыбой
                    {
                        if (hooked) // если рыба уже поймана, меняем флаг столкновения на true
                            collision = true;
                        if (dynamic_cast<Bomb*>(it->get()) != nullptr)// Если объект является миной
                        {
                            sounds.BombSoundPlay();//включаем звук столкновения с миной
                            interface.lostHealth();
                        }
                        else if (dynamic_cast<Aquaman*>(it->get()) != nullptr)// Если объект является аквалангистом
                        {
                            sounds.AquaManSoundPlay();//включаем звук столкновения с аквалангистом
                            interface.changeScore(-1000);
                        }
                        boat.resetHook();//возвращаем крючок в изначальное положение
                        it = catchObj.erase(it); // Удалить объект из вектора и обновить итератор
                        continue; // Перейти к следующей итерации цикла, чтобы избежать увеличения итератора
                    }
                    if (!hooked)//если рыба еще не поймана
                    {
                        fish = dynamic_cast<Fish*>(it->get());
                        fish->Catch();//обозначаем в объекте, что он пойман
                        fish->set_clockAnim(clockAnim);//передаем время для анимации
                        hooked = true;
                        sounds.FishSoundPlay();//проигрываем звук столкновения крючка и рыбы
                    }
                }
                ++it; // Увеличить итератор только если объект не был удален
            }


            // Отрисовка
            win.clear();
            win.draw(Background);//отрисовываем задний фон
            clouds.CloudsDraw(win);//отрисовываем облака
            boat.PlayerDraw(win);//отрисовываем лодку

            //Отрисовка и передвижение объектов для ловли
            for (auto it = catchObj.begin(); it != catchObj.end();) 
            {
                if ((*it)->Move(pos, time) == 1)
                {
                    it = catchObj.erase(it); // Удаляем объект, если он вышел за границы
                }
                else if ((*it)->Move(pos, time) == 2)//если рыба поймана
                {
                    it = catchObj.erase(it);//удаляем объект
                    if (!collision)//проверяем столкновение с миной или аквалангистом
                    {
                        sounds.PointsPlay();//проигрываем звук засчитывания очков
                        interface.changeScore(1000);
                    }
                    hooked = false;
                    collision = false;
                }
                else
                {
                    (*it)->Draw(win);//отрисовываем объект
                    ++it;//переходим к следющему объекту
                }
            }

            interface.Draw(win);

            win.display();
        }
    }
    return 0;
}

unique_ptr<CatchObj> CreateRandom(bool flag, float time) //функция для создания случайного объъекта для ловли
{
    int choice = rand() % 4;
    switch (choice) 
    {
    case 0:
    {
        auto fish = make_unique<Fish>();
        fish->setStart(flag);
        return fish;
    }
    case 1: 
    {
        auto fish = make_unique<Fish>();
        fish->setStart(flag);
        return fish;
    }
    case 2: 
    {
        auto bomb = make_unique<Bomb>();
        bomb->setStart(flag);
        return bomb;
    }
    case 3: 
    {
        auto aquaman = make_unique<Aquaman>();
        aquaman->setStart(flag);
        return aquaman;

    }
    }
    return nullptr;
}