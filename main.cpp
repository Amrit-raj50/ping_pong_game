#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>

float clamp(float v, float min, float max)
{
    return std::max(min, std::min(v, max));
}

int main()
{
    sf::SoundBuffer goalBuffer;
    if (!goalBuffer.loadFromFile("fonts/so.wav"))
    {
        std::cout << "Sound not found" << std::endl;
        return -1;
    }
    sf::Sound goalSound;
    goalSound.setBuffer(goalBuffer);

    int score1 = 0;
    int score2 = 0;

    sf::Font font;
    if (!font.loadFromFile("fonts/Gixel.ttf"))
    {
        std::cout << "file not found" << std::endl;
        return -1;
    }

    sf::Text scoreText1, scoreText2;
    scoreText1.setFont(font);
    scoreText2.setFont(font);
    scoreText1.setCharacterSize(30);
    scoreText2.setCharacterSize(30);
    scoreText1.setFillColor(sf::Color::Blue);
    scoreText2.setFillColor(sf::Color::Red);
    scoreText1.setPosition(600.f, 20.f);
    scoreText2.setPosition(760.f, 20.f);
    scoreText1.setString("0");
    scoreText2.setString("0");

    sf::RenderWindow window(sf::VideoMode(1440, 700), "ball");

    sf::CircleShape circle(10.f);
    circle.setFillColor(sf::Color::Green);
    float p_x = 0.f;
    float p_y = 0.f;
    circle.setPosition(p_x, p_y);

    sf::RectangleShape player1({15.f, 120.f});
    player1.setFillColor(sf::Color::Blue);
    player1.setPosition(20.f, 350.f);

    sf::RectangleShape player2({15.f, 120.f});
    player2.setFillColor(sf::Color::Red);
    player2.setPosition(1400.f, 350.f);

    float speed = 2.f;
    sf::Vector2f velocity(1.f, 1.f);

    sf::Clock gameclock;
    float totaltime = 10.f;
    bool gameOver = false;

    sf::Text timerText;
    timerText.setFont(font);
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(680.f, 20.f);

    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(50);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setString("GAME OVER\n");
    gameOverText.setPosition(470.f, 300.f);

    

    sf::Text winner;
    winner.setCharacterSize(50);
    winner.setFillColor(sf::Color::Blue);
    winner.setString("WINNER : BLUE");
    winner.setPosition(520.f, 350.f); 
    winner.setFont(font);

    sf::Text winner1;
    winner1.setCharacterSize(50);
    winner1.setFillColor(sf::Color::Red);
    winner1.setString("WINNER : RED");
    winner1.setPosition(520.f, 350.f); 
    winner1.setFont(font);

    sf::Text winner2;
    winner2.setCharacterSize(50);
    winner2.setFillColor(sf::Color::White);
    winner2.setString("TIED");
    winner2.setPosition(520.f, 350.f); 
    winner2.setFont(font);


    sf::Text OverText;
    OverText.setCharacterSize(50);
    OverText.setFillColor(sf::Color::Yellow);
    OverText.setString("PRESS ENTER to RESTART\n");
    OverText.setPosition(400.f, 400.f);
    OverText.setFont(font);
    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = gameclock.restart().asSeconds();

        if (!gameOver)
        {
            totaltime -= deltaTime;
            if (totaltime <= 0.f)
            {
                totaltime = 0.f;
                gameOver = true;
            }
            timerText.setString(std::to_string(static_cast<int>(totaltime)));
        }

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        if (!gameOver)
        {
            circle.move(velocity);

            sf::Vector2f pos = circle.getPosition();
            float diameter = circle.getRadius() * 2;

            if (pos.x <= 0 || pos.x + diameter >= window.getSize().x)
                velocity.x = -velocity.x;

            if (pos.y <= 0 || pos.y + diameter >= window.getSize().y)
                velocity.y = -velocity.y;

            sf::Vector2f pos1 = player1.getPosition();
            sf::Vector2f pos2 = player2.getPosition();

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
                pos1.y -= speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
                pos1.y += speed;

            pos1.y = clamp(pos1.y, 0.f, window.getSize().y - player1.getSize().y);

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
                pos2.y -= speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
                pos2.y += speed;

            pos2.y = clamp(pos2.y, 0.f, window.getSize().y - player2.getSize().y);

            if (velocity.x < 0 && circle.getGlobalBounds().intersects(player1.getGlobalBounds()))
            {
                float circleCenter = circle.getPosition().y + circle.getRadius();
                float player1Center = player1.getPosition().y + player1.getSize().y / 2;
                float normalized = clamp((circleCenter - player1Center) / (player1.getSize().y / 2), -1.f, 1.f);
                float angle = normalized * 75.f * 3.14159f / 180.f;
                float speedCir = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);

                velocity.x = speedCir * std::cos(angle);
                velocity.y = speedCir * std::sin(angle);

                circle.setPosition(player1.getPosition().x + player1.getSize().x + 1.f, circle.getPosition().y);
            }

            if (velocity.x > 0 && circle.getGlobalBounds().intersects(player2.getGlobalBounds()))
            {
                float circleCenter = circle.getPosition().y + circle.getRadius();
                float player2Center = player2.getPosition().y + player2.getSize().y / 2;
                float normalized = clamp((circleCenter - player2Center) / (player2.getSize().y / 2), -1.f, 1.f);
                float angle = normalized * 75.f * 3.14159f / 180.f;
                float speedCir = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);

                velocity.x = -speedCir * std::cos(angle);
                velocity.y = speedCir * std::sin(angle);

                circle.setPosition(player2.getPosition().x - circle.getRadius() * 2 - 1.f, circle.getPosition().y);
            }

            if (circle.getPosition().x <= 0.f)
            {
                score2++;
                scoreText2.setString(std::to_string(score2));
                circle.setPosition(720.f, 350.f);
                velocity = {1.f, 0.5f};
                goalSound.play();
            }

            if (circle.getPosition().x + circle.getRadius() * 2 >= window.getSize().x)
            {
                score1++;
                scoreText1.setString(std::to_string(score1));
                circle.setPosition(720.f, 350.f);
                velocity = {-1.f, 0.5f};
                goalSound.play();
            }

            player1.setPosition(pos1);
            player2.setPosition(pos2);
        }

        window.clear();

        if (gameOver)
        {
            window.draw(gameOverText);
            window.draw(OverText);
            if(score1 > score2){
                window.draw(winner);
            }
            else if(score1 == score2){
                window.draw(winner2);
            }
            else{
                window.draw(winner1);
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
            {
                gameOver = false; // Resume the game
                totaltime = 20.f; // Reset timer
                score1 = 0;       // Reset scores
                score2 = 0;
                scoreText1.setString("0");
                scoreText2.setString("0");
                circle.setPosition(720.f, 350.f); // Reset ball position
                velocity = {1.f, 1.f};            // Reset ball velocity
                player1.setPosition(20.f, 350.f); // Reset paddles
                player2.setPosition(1400.f, 350.f);
            }
        }

        else
        {
            window.draw(timerText);
            window.draw(circle);
            window.draw(player1);
            window.draw(player2);
            window.draw(scoreText1);
            window.draw(scoreText2);
        }

        window.display();
    }

    return 0;
}
