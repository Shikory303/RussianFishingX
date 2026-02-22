#include <SFML/Graphics.hpp>

using namespace sf;

//класс управляемого объекта
class Player 
{
    Vector2f moveRec;
    Vector2f hookmove;
    RectangleShape boat;
    RectangleShape hook;

    VertexArray line;

    Texture texPlayerR;//текстура для правого состояния лодки
    Texture texPlayerL;//текстура для левого состояния лодки
    Texture texHookR;//текстура для правого состояния крючка
    Texture texHookL;//текстура для левого состояния крючка

    float timePlayer;
    bool left, right, hook_on_place;
    bool start_pos;

public:
    Player()
    {
        texPlayerR.loadFromFile("Image/boatR_no_hook.png");
        texPlayerL.loadFromFile("Image/boatL_no_hook.png");
        texHookR.loadFromFile("Image/hookR.png");
        texHookL.loadFromFile("Image/hookL.png");
        hook.setSize(Vector2f(20, 34));

        boat.setSize(Vector2f(100, 70));
        boat.setPosition(640, 220);

        hook_on_place = true;
        left = false;
        right = true;
        start_pos = true;

        line = VertexArray(Lines, 2);
        line[0].color = Color::Black;
        line[1].color = Color::Black;
    }

    void set_timePlayer(float time) //метод, задающий время для объекта
    {
        timePlayer = time / 6000;
    }

    void PlayerControl(RenderWindow& win, Event& event) //метод управления объектом
    {
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                win.close();
            // Управление лодкой и крючком
            switch (event.type) {
            case Event::KeyPressed:
                if ((event.key.code == Keyboard::W) && !hook_on_place)
                    hookmove.y = -1 * timePlayer;
                if ((event.key.code == Keyboard::S))
                {
                    hookmove.y = 1 * timePlayer;
                    hook_on_place = false;
                }
                if ((event.key.code == Keyboard::A) && hook_on_place)
                {
                    moveRec.x = -1 * timePlayer;
                    hookmove.x = -1 * timePlayer;
                    left = true;
                    right = false;
                    start_pos = true;
                }
                if ((event.key.code == Keyboard::D) && hook_on_place)
                {
                    moveRec.x = 1 * timePlayer;
                    hookmove.x = 1 * timePlayer;
                    left = false;
                    right = true;
                    start_pos = true;
                }
                break;
            case Event::KeyReleased:
                if ((event.key.code == Keyboard::W))
                    hookmove.y = 0;
                if ((event.key.code == Keyboard::S))
                    hookmove.y = 0;
                if ((event.key.code == Keyboard::A))
                {
                    moveRec.x = 0;
                    hookmove.x = 0;
                }
                if ((event.key.code == Keyboard::D))
                {
                    moveRec.x = 0;
                    hookmove.x = 0;
                }
                break;
            }
        }
    }

    void PlayerMove(Vector2f& pos) //метод движения объекта
    {
        if (left)//если объект в левом состоянии
        {
            //задаем левую текстуру крючку и лодке
            boat.setTexture(&texPlayerL);
            hook.setTexture(&texHookL);
            if (start_pos)//перемещаем крюк при стартовой позиции
            {
                hook.setPosition(boat.getPosition().x - 1, boat.getPosition().y - 1);
                start_pos = false;
            }
            //Задаем положение лески
            line[0].position.x = boat.getPosition().x + 8;
            line[0].position.y = boat.getPosition().y + 10;
            line[1].position.x = hook.getPosition().x + 9;
            line[1].position.y = hook.getPosition().y + 10;
        }
        if (right)//если объект в правом состоянии
        {
            //задаем правую текстуру крючку и лодке
            boat.setTexture(&texPlayerR);
            hook.setTexture(&texHookR);
            if (start_pos)//перемещаем крюк при стартовой позиции
            {
                hook.setPosition(boat.getPosition().x + 83, boat.getPosition().y - 1);
                start_pos = false;
            }
            //Задаем положение лески
            line[0].position.x = boat.getPosition().x + 92;
            line[0].position.y = boat.getPosition().y + 10;
            line[1].position.x = hook.getPosition().x + 9;
            line[1].position.y = hook.getPosition().y + 10;
        }

        boat.move(moveRec);
        hook.move(hookmove);

        //Задаем ограничения для передвижения лодки
        pos = boat.getPosition();
        if (pos.x < 50) boat.setPosition(50, pos.y);
        if (pos.x > 1150) boat.setPosition(1150, pos.y);

        //Задаем ограничения для передвижения крючка
        pos = hook.getPosition();
        if (pos.y < boat.getPosition().y - 1)
        {
            hook.setPosition(pos.x, boat.getPosition().y - 1);
            hook_on_place = true;
        }
        if (pos.y > 650) hook.setPosition(pos.x, 650);
        if (pos.x < 50) hook.setPosition(50, pos.y);
        if (pos.x > 1233) hook.setPosition(1233, pos.y);
    }

    void PlayerDraw(RenderWindow& win) //метод отрисовки объекта
    {
        //Отрисовка лодки и крючка
        win.draw(boat);
        win.draw(hook);

        // Отрисовка лески, если крюк не на лодке
        if (!hook_on_place)
        {
            win.draw(line);
        }
    }

    Vector2f getHMove()//метод для получения вектора передвижения крючка
    {
        return hookmove;
    }

    RectangleShape& getHook() //метод, дающий доступ к крючку
    {
        return hook;
    }

    void resetHook()  // Метод возврата крючка в начальное положение
    {
        if (left) hook.setPosition(boat.getPosition().x - 1, 219);
        if (right) hook.setPosition(boat.getPosition().x + 83, 219);
        hook_on_place = true;
    }
};