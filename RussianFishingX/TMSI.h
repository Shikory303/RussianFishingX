#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

using namespace std;
using namespace sf;

//Класс для упрощщения работы  текстом
class Txt
{
private:
    Text text;
    Font font;
public:
    Txt() {}

    Txt(float x, float y, string name, Color col, float width, float height, string fontmem)
    {
        text.setPosition(x, y);
        text.setString(name);
        text.setFillColor(col);
        text.setScale(width, height);
        font.loadFromFile(fontmem);
        text.setFont(font);
    }

    void setText(float x, float y, string name, Color col, float width, float height, string fontmem) //метод для полной настройки текста
    {
        text.setPosition(x, y);
        text.setString(name);
        text.setFillColor(col);
        text.setScale(width, height);
        font.loadFromFile(fontmem);
        text.setFont(font);
    }

    void setPos(float x, float y) //метод, задающий положение объекту
    {
        text.setPosition(x, y);
    }

    void setName(string n) //метод, задающий текст
    {
        text.setString(n);
    }

    void setCol(Color c) //метод, задающий цвет текста
    {
        text.setFillColor(c);
    }

    void setScale(float x, float y) // метод, задающий размер текста
    {
        text.setScale(x, y);
    }

    void setOutlines(Color col, float w) // метод, задающий контур тексту
    {
        text.setOutlineColor(col);
        text.setOutlineThickness(w);
    }

    void loadfile_setFont(string s) //метод загрузки шрифта
    {
        font.loadFromFile(s);
        text.setFont(font);
    }

    void setBold() //метод, делающий текст жирным
    {
        text.setStyle(Text::Bold);
    }

    void Draw(RenderWindow& window) //метод отрисовки текста
    {
        window.draw(text);
    }
};

//Класс Меню
class Menu
{
    Texture texBack;

    RectangleShape BackGround;
    RectangleShape Start;
    RectangleShape Management;
    RectangleShape Author;
    RectangleShape Exit;

    Txt StartText;
    Txt ManageText;
    Txt AuthorText;
    Txt ExitText;
    Txt GameName;

    bool isMenu;
public:
    Menu()
    {
        texBack.loadFromFile("Image/menuBack.jpg");
        BackGround.setSize(Vector2f(1280, 720));
        BackGround.setTexture(&texBack);

        Start.setSize(Vector2f(300, 50));
        Start.setFillColor(Color::White);
        Start.setPosition(500, 250);
        Start.setOutlineColor(Color::Black);
        Start.setOutlineThickness(3);

        Management.setSize(Vector2f(300, 50));
        Management.setFillColor(Color::White);
        Management.setPosition(500, 320);
        Management.setOutlineColor(Color::Black);
        Management.setOutlineThickness(3);

        Author.setSize(Vector2f(300, 50));
        Author.setFillColor(Color::White);
        Author.setPosition(500, 390);
        Author.setOutlineColor(Color::Black);
        Author.setOutlineThickness(3);

        Exit.setSize(Vector2f(300, 50));
        Exit.setFillColor(Color::White);
        Exit.setPosition(500, 460);
        Exit.setOutlineColor(Color::Black);
        Exit.setOutlineThickness(3);

        StartText.setText(600, 250, "Начать", Color::Black, 1, 1, "CyrilicOld.ttf");
        ManageText.setText(575, 320, "Управление", Color::Black, 1, 1, "CyrilicOld.ttf");
        AuthorText.setText(610, 390, "Автор", Color::Black, 1, 1, "CyrilicOld.ttf");
        ExitText.setText(610, 460, "Выйти", Color::Black, 1, 1, "CyrilicOld.ttf");
        GameName.setText(400, 100, "Русская рыбалка Х", Color::White, 2, 2, "CyrilicOld.ttf");
        GameName.setOutlines(Color::Black, 2);
        GameName.setBold();

        isMenu = true;
    }

    void ShowRules(RenderWindow& window) //метод, выводящий правила игры
    {
        window.clear();
        window.draw(BackGround);
        Txt r1(500, 100, "Правила игры", Color::White, 2, 2, "CyrilicOld.ttf");
        Txt r2(500, 250, "Наберите как можно больше очков", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt r3(500, 300, "За каждую рыбу вы получаете 1000 очков", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt r4(500, 350, "Если вы поймаете аквалангиста, вы потеряете 1000 очков", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt r5(500, 450, "У вас 3 жизни", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt r6(500, 500, "Если вы поймаете мину, вы потеряете одну жизнь", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt r7(500, 550, "Когда жизни закончаться игра будет завершена", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt En(500, 650, "Нажмите Пробел, чтобы начать", Color::White, 1, 1, "CyrilicOld.ttf");

        r1.setOutlines(Color::Black, 2);
        r2.setOutlines(Color::Black, 2);
        r3.setOutlines(Color::Black, 2);
        r4.setOutlines(Color::Black, 2);
        r5.setOutlines(Color::Black, 2);
        r6.setOutlines(Color::Black, 2);
        r7.setOutlines(Color::Black, 2);
        En.setOutlines(Color::Black, 2);

        r1.Draw(window);
        r2.Draw(window);
        r3.Draw(window);
        r4.Draw(window);
        r5.Draw(window);
        r6.Draw(window);
        r7.Draw(window);
        En.Draw(window);
    }

    void ShowManagment(RenderWindow& window) //метод, выводящий управление игры
    {
        window.clear();
        window.draw(BackGround);
        Txt m1(610, 260, "A - движение лодки влево", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt m2(610, 300, "D - движение лодки вправо", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt m3(610, 340, "S - когда лодка на месте, движение крюка вниз", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt m4(610, 380, "W - когда лодка на месте, движение крюка вверх", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt Ex(610, 640, "Чтобы вернуться в меню нажмите Esc", Color::White, 1, 1, "CyrilicOld.ttf");

        m1.setOutlines(Color::Black, 2);
        m2.setOutlines(Color::Black, 2);
        m3.setOutlines(Color::Black, 2);
        m4.setOutlines(Color::Black, 2);
        Ex.setOutlines(Color::Black, 2);

        m1.Draw(window);
        m2.Draw(window);
        m3.Draw(window);
        m4.Draw(window);
        Ex.Draw(window);
    }

    void ShowAuthor(RenderWindow& window) //метод, выводящий информацию об авторе
    {
        window.clear();
        window.draw(BackGround);
        Txt a1(610, 260, "Автор: Журавлёв И.А.", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt a2(610, 300, "Группа: О737Б", Color::White, 1, 1, "CyrilicOld.ttf");
        Txt Ex(610, 640, "Чтобы вернуться в меню нажмите Esc", Color::White, 1, 1, "CyrilicOld.ttf");

        a1.setOutlines(Color::Black, 2);
        a2.setOutlines(Color::Black, 2);
        Ex.setOutlines(Color::Black, 2);

        a1.Draw(window);
        a2.Draw(window);
        Ex.Draw(window);
    }

    void Draw(RenderWindow& window) //метод отрисовки меню
    {
        int menuNum = 0;
        window.clear();
        while (isMenu) //пока мы находимся в меню
        {
            Start.setFillColor(Color::White);
            Management.setFillColor(Color::White);
            Author.setFillColor(Color::White);
            Exit.setFillColor(Color::White);
            if (IntRect(500, 250, 300, 50).contains(Mouse::getPosition(window))) { Start.setFillColor(Color::Yellow); menuNum = 1; }
            if (IntRect(500, 320, 300, 50).contains(Mouse::getPosition(window))) { Management.setFillColor(Color::Yellow); menuNum = 2; }
            if (IntRect(500, 390, 300, 50).contains(Mouse::getPosition(window))) { Author.setFillColor(Color::Yellow); menuNum = 3; }
            if (IntRect(500, 460, 300, 50).contains(Mouse::getPosition(window))) { Exit.setFillColor(Color::Yellow); menuNum = 4; }

            if (Mouse::isButtonPressed(Mouse::Left)) // выбор объектов меню
            {
                switch (menuNum)
                {
                case 1: {ShowRules(window); window.display(); while (!Keyboard::isKeyPressed(Keyboard::Space)); isMenu = false; break;};
                case 2: {ShowManagment(window); window.display(); while (!Keyboard::isKeyPressed(Keyboard::Escape));break;}
                case 3: {ShowAuthor(window); window.display(); while (!Keyboard::isKeyPressed(Keyboard::Escape));break;}
                case 4: {window.close(); isMenu = false; break;}
                }
            }

            //Отрисовка объектов меню
            window.draw(BackGround);
            window.draw(Start);
            window.draw(Management);
            window.draw(Author);
            window.draw(Exit);

            GameName.Draw(window);
            StartText.Draw(window);
            ManageText.Draw(window);
            AuthorText.Draw(window);
            ExitText.Draw(window);

            window.display();
        }
    }

    void inMenu() //метод, задающий состояние нахождения в меню
    {
        isMenu = true;
    }
};

//Класс Звуков
class Sounds
{
    Music music;//фоновая музыка

    SoundBuffer PointsBuf;
    SoundBuffer FishBuf;
    SoundBuffer BombBuf;
    SoundBuffer AquamanBuf;

    Sound points;//звук засчитывания очков
    Sound fishSound;//звук ловли рыбы
    Sound bombSound;//звук столкновения с миной
    Sound aquamanSound;//звук столкновения с аквалангистом
public:
    Sounds()
    {
        music.openFromFile("Sound/day_of_the_fishman.ogg");
        music.setVolume(20);

        PointsBuf.loadFromFile("Sound/points.ogg");
        points.setBuffer(PointsBuf);

        FishBuf.loadFromFile("Sound/fishSound.ogg");
        fishSound.setBuffer(FishBuf);

        BombBuf.loadFromFile("Sound/bombEx.ogg");
        bombSound.setBuffer(BombBuf);

        AquamanBuf.loadFromFile("Sound/scream.ogg");
        aquamanSound.setBuffer(AquamanBuf);
    }

    void MusicPlay() //метод, проигрывающий фоновую музыку
    {
        music.play();
        music.setLoop(true);
    }

    void PointsPlay() //метод, проигрывающий звук засчитывания очков
    {
        points.play();
    }

    void FishSoundPlay() //метод, проигрывающий звук ловли рыбы
    {
        fishSound.play();
    }

    void BombSoundPlay() //метод, проигрывающий звук столкновения с миной
    {
        bombSound.play();
    }

    void AquaManSoundPlay() //метод, проигрывающий звук столкновения с аквалангистом
    {
        aquamanSound.play();
    }
};

//Класс интерфейса
class Interface
{
    //Игровая панель
    RectangleShape Board;

    //Очки
    Txt ScorePoint;
    int score;

    //Жизни
    Texture tex_heart1;
    Texture tex_heart2;
    RectangleShape heart[3];
    int RemHealt;
    Txt HealthPoint;

    //Результаты игры
    Texture ResTex;
    RectangleShape Result;
    Txt TextResult1;
    Txt TextResult2;
    Txt ReturnToMenu;
public:
    Interface()
    {
        Board.setSize(Vector2f(1280, 60));
        Board.setFillColor(Color::Blue);

        ScorePoint.setText(1100, 6, "Очки: 0", Color::Black, 1, 1, "CyrilicOld.ttf");
        score = 0;

        tex_heart1.loadFromFile("Image/heart.png");
        tex_heart2.loadFromFile("Image/no_heart.png");
        RemHealt = 0;
        for (int i = 0; i < 3; i++)
        {
            heart[i].setSize(Vector2f(50, 50));
            heart[i].setTexture(&tex_heart1);
        }
        heart[0].setPosition(200, 3);
        heart[1].setPosition(250, 3);
        heart[2].setPosition(300, 3);
        HealthPoint.setText(10, 6, "Очки здоровья:", Color::Black, 1, 1, "CyrilicOld.ttf");

        ResTex.loadFromFile("Image/menuBack.jpg");
        Result.setSize(Vector2f(1280, 720));
        Result.setTexture(&ResTex);
        TextResult1.setText(600, 250, "ИГРА ОКОНЧЕНА", Color::White, 2, 2, "CyrilicOld.ttf");
        TextResult2.setText(600, 400, "Набранное количество очков:", Color::White, 1, 1, "CyrilicOld.ttf");
        ReturnToMenu.setText(600, 450, "Нажмите Esc, чтобы вернуться в меню", Color::White, 1, 1, "CyrilicOld.ttf");
        TextResult1.setOutlines(Color::Black, 2);
        TextResult2.setOutlines(Color::Black, 2);
        ReturnToMenu.setOutlines(Color::Black, 2);
    }

    void reset_score() //метод обнуления счета
    {
        score = 0;
    }

    int get_RemHealth() //метод получения количества потеряных жизней
    {
        return RemHealt;
    }

    void ShowResults(RenderWindow& win) //метод, выводящий результат игры
    {
        win.clear();
        win.draw(Result);
        TextResult1.Draw(win);
        TextResult2.setName("Набранное колиичество очков: " + to_string(score));
        TextResult2.Draw(win);
        ReturnToMenu.Draw(win);
        win.display();
    }

    void ResetHealth() //метод восстановления жизней
    {
        for (int i = 0; i < 3; i++)//возвращаем сердца в изначальное состояние
            heart[i].setTexture(&tex_heart1);
        RemHealt = 0;
    }

    void lostHealth() //метод удаления жизни
    {
        heart[RemHealt++].setTexture(&tex_heart2);//заменяем текстуру у одной жизни, тем самым уменьшаем кол-во жизней на 1
    }

    void changeScore(int n) //метод изменения счета
    {
        score += n;
    }

    void Draw(RenderWindow& win) //метод отрисовки объекта
    {
        win.draw(Board);//отрисовываем игровую панель
        ScorePoint.setName("Очки: " + to_string(score));//добавляем очки

        HealthPoint.Draw(win);//отрисовываем текст для очков здоровья
        ScorePoint.Draw(win);//отрисовываем количество очков
        for (int i = 0; i < 3; i++)//отрисовываем жизни
            win.draw(heart[i]);
    }
};

