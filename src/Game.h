
#ifndef WHACKAMOLESFML_GAME_H
#define WHACKAMOLESFML_GAME_H
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Vector.h"

class Game
{
  public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();
	void mouseClicked(sf::Event event);
	void keyPressed(sf::Event::KeyPressed keypressevent);
    void keyReleased(sf::Event::KeyReleased keyreleasedevent);
    void spawn();

	Vector ball_direction = Vector(1, 1);

	float deltaTime;
    int player_1_score = 0;
    int player_2_score = 0;

  private:
    bool collisionCheck(sf::Sprite sprite, sf::Sprite sprite1);
	sf::RenderWindow& window;

	sf::Texture paddleBlue_texture{ "../Data/Images/paddleBlue.png" };
	sf::Sprite paddleBlue{ paddleBlue_texture };
    sf::Texture paddleRed_texture{ "../Data/Images/paddleRed.png" };
    sf::Sprite paddleRed{ paddleRed_texture };
    sf::Texture ball_texture{ "../Data/Images/ball.png" };
    sf::Sprite ball{ ball_texture };
    sf::Font font{ "../Data/Fonts/OpenSans-Bold.ttf" };
    sf::Text player1Score { font, "0" , 50};
    sf::Text player2Score{ font, "0", 50 };
    sf::Text quitGuide{ font, "Press ESC to quit", 30 };
    sf::Text p1Win{ font, "Player 1 Wins", 50 };
    sf::Text p2Win{ font, "Player 2 Wins", 50 };

	bool in_menu;
    sf::Text menu_text{ font, "PONG", 50 };
    sf::Text play_option{ font, "Play", 30 };
    sf::Text quit_option{ font, "Quit", 30 };


	bool play_selected = true;

	bool reverseX = false;
    bool reverseY = false;

	float ballSpeed = 400;
	float speed = 500;
 
};

#endif // WHACKAMOLESFML_GAME_H
