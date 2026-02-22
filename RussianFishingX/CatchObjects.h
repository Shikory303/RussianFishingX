#include <SFML/Graphics.hpp>

using namespace sf;

class CatchObj //Родительский виртуальный класс для объектов для ловли
{
protected:
    Texture textureR;//правая текстура объекта
    Texture textureL;//левая текстура объекта
    RectangleShape obj;

    float moveSpeed; //переменная, задающая скорость объекту
    bool left, right;
public:
    virtual ~CatchObj() = default;
    virtual void setStart(bool flag) = 0; //метод, задающий начальное положение объекту
    virtual int Move(Vector2f& pos, float globalTime) = 0; //метод движения объекта
    virtual void Draw(RenderWindow& win) = 0; //метод отрисовки объекта
    RectangleShape& getShape() { return obj; } // метод для доступа к объекту
};

class Fish : public CatchObj //класс рыбок
{
    Vector2f fish_catching;
    bool caught;

    Texture FishAnimTexL;//текстура анимации для левого состояния рыбы
    Texture FishAnimTexR;//текстура анимации для правого состояния рыбы
    Sprite FishSprite;
    int anim[3];
    int Frame, stepAnim;
    Clock clockAnim;
public:
    Fish() 
    {
        textureR.loadFromFile("Image/fishR.png");//задаем текстуру для правого состоянии объекта
        textureL.loadFromFile("Image/fishL.png");//задаем текстуру для левого состоянии объекта

        FishAnimTexL.loadFromFile("Image/animFishL.png");//задаем текстуру анимации для левого состоянии объекта
        FishAnimTexR.loadFromFile("Image/animFishR.png");//задаем текстуру анимации для правого состоянии объекта

        obj.setSize(Vector2f(55, 32));
        caught = false;
        anim[0] = 3;
        anim[1] = 61;
        anim[2] = 111;
        Frame = 3;
        stepAnim = -1;
    }

    void setStart(bool flag) override  //метод, задающий начальное положение объекту
    {
        if (flag) //объект будет в верхней линии (левое состояние)
        {
            obj.setPosition(1280, 400);
            obj.setTexture(&textureL);
            left = true;
            right = false;
        }
        else //объект будет в нижней линии (правое состояние)
        {
            obj.setPosition(0, 550);
            obj.setTexture(&textureR);
            left = false;
            right = true;
        }
    }

    void FishCatched(Vector2f hookmove, RectangleShape& hook) //метод движения пойманной рыбы
    {
        obj.setPosition(hook.getPosition());
        fish_catching = hookmove;
    }

    void set_clockAnim(Clock clock) //метод, задающий время анимации для рыбы
    {
        clockAnim = clock;
    }


    int Move(Vector2f& pos, float globalTime) override //метод движения объекта
    {
        pos = obj.getPosition();
        moveSpeed = 0.5 * globalTime / 12000;//задаем скорость объекта
        if (caught) //если рыба поймана
        {
            if (clockAnim.getElapsedTime() > milliseconds(200))//задаем работу анимации
            {
                clockAnim.restart();
                Frame += stepAnim;
                FishSprite.setTextureRect(IntRect(0, anim[Frame], 85, 43));
                if (Frame == 0) stepAnim = 1;
                if (Frame == 2) stepAnim = -1;
            }
            FishSprite.setPosition(Vector2f(obj.getPosition().x, obj.getPosition().y));
            obj.move(fish_catching);//прикрепляем движении рыбы к крбчку
            if (pos.y < 220) return 2; // Удалить объект, если он достиг лодки
        }
        else 
        {
            if (left) //задаем движение в левом состоянии объекта
            {
                obj.move(-moveSpeed, 0);
                if (pos.x < -10) return 1;
            }
            if (right) //задаем движение в правом состоянии объекта
            {
                obj.move(moveSpeed, 0);
                if (pos.x > 1300) return 1;
            }
        }
        return 0;
    }

    void Draw(RenderWindow& win) override //метод отрисовки объекта
    {
        if (caught)//если рыба поймана, вместо объекта отрисовываем анимацию
            win.draw(FishSprite);
        else
            win.draw(obj);//отрисовываем объект
    }

    void Catch() //метод ловли рыбы, включает анимацию
    {
        caught = true;
        if (left)
        {
            FishSprite.setTexture(FishAnimTexL);
            FishSprite.setTextureRect(IntRect(0, 111, 85, 43));
        }
        if (right)
        {
            FishSprite.setTexture(FishAnimTexR);
            FishSprite.setTextureRect(IntRect(0, 111, 85, 43));
        }
    }
};

class Bomb : public CatchObj //класс мин
{
public:
    Bomb() 
    {
        textureR.loadFromFile("Image/bomb.png");//задаем текстуру для правого состоянии объекта
        textureL.loadFromFile("Image/bomb.png");//задаем текстуру для левого состоянии объекта
        obj.setSize(Vector2f(70, 70));
    }

    void setStart(bool flag) override //метод, задающий начальное положение объекту
    {
        if (flag) //объект будет в верхней линии (левое состояние)
        {
            obj.setPosition(1280, 400);
            obj.setTexture(&textureL);
            left = true;
            right = false;
        }
        else //объект будет в нижней линии (правое состояние)
        {
            obj.setPosition(0, 550);
            obj.setTexture(&textureR);
            left = false;
            right = true;
        }
    }

    int Move(Vector2f& pos, float globalTime) override //метод движения объекта
    {
        pos = obj.getPosition();
        moveSpeed = 0.5 * globalTime / 12000; //задаем скорость объекта
        if (left) //задаем движение в левом состоянии объекта
        {
            obj.move(-moveSpeed, 0);
            if (pos.x < -10) return 1;
        }
        if (right) //задаем движение в правом состоянии объекта
        {
            obj.move(moveSpeed, 0);
            if (pos.x > 1300) return 1;
        }
        return 0;
    }

    void Draw(RenderWindow& win) override //метод отрисовки объекта
    {
        win.draw(obj);
    }
};

class Aquaman : public CatchObj //класс аквалангистов
{
public:
    Aquaman() 
    {
        textureR.loadFromFile("Image/aquamanR.png"); //задаем текстуру для правого состоянии объекта
        textureL.loadFromFile("Image/aquamanL.png"); //задаем текстуру для левого состоянии объекта
        obj.setSize(Vector2f(70, 50));
    }

    void setStart(bool flag) override //метод, задающий начальное положение объекту
    {
        if (flag) //объект будет в верхней линии (левое состояние)
        {
            obj.setPosition(1280, 400);
            obj.setTexture(&textureL);
            left = true;
            right = false;
        }
        else //объект будет в нижней линии (правое состояние)
        {
            obj.setPosition(0, 550);
            obj.setTexture(&textureR);
            left = false;
            right = true;
        }
    }

    int Move(Vector2f& pos, float globalTime) override //метод движения объекта
    {
        pos = obj.getPosition();
        moveSpeed = 0.5 * globalTime / 12000; //задаем скорость объекта
        if (left) //задаем движение в левом состоянии объекта
        {
            obj.move(-moveSpeed, 0);
            if (pos.x < -10) return 1;
        }
        if (right) //задаем движение в правом состоянии объекта
        {
            obj.move(moveSpeed, 0);
            if (pos.x > 1300) return 1;
        }
        return 0;
    }

    void Draw(RenderWindow& win) override //метод отрисовки объекта
    {
        win.draw(obj);
    }
};