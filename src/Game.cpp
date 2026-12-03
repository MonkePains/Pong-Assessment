#include <time.h>
#include "Game.h"
// rotate the paddles in the Data folder

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
	srand(time(NULL));
}

Game::~Game()
{

}

bool Game::init()
{
  bool in_menu = true;

  menu_text.setPosition(
    { window.getSize().x / 2 - menu_text.getGlobalBounds().size.x / 2, 50 });



  ball.setPosition({ 540, 360 });
  ball.setScale({ 0.25, 0.25 });

  paddleRed.setPosition({ 60, 300});
  paddleBlue.setPosition({ 1000, 300});
  paddleRed.setScale({ 1, 1.5 });
  paddleBlue.setScale({ 1, 1.5 });

  player1Score.setFillColor(sf::Color::Red);
  player1Score.setPosition({ 237.5, 350 });

  player2Score.setFillColor(sf::Color::Blue);
  player2Score.setPosition({712.5, 350});


	return true;
}

void Game::update(float dt)
{
  player1Score.setString("0" + std::to_string(player_1_score));

  player2Score.setString("0" + std::to_string(player_2_score));

  deltaTime = dt;
  if (in_menu == false)
  {
     
      if (
        (ball.getPosition().y >
         (window.getSize().y - ball.getGlobalBounds().size.y)) || (ball.getPosition().y < 0))
      {
        //reverseY = !reverseY;
        ball_direction.y *= -1;
      }

      //if (reverseX)
      //{
      //  ball.move({ -ballSpeed * dt * ball_direction.x, 0 });
      //}
      //else
      //{
      //  ball.move({ ballSpeed * dt * ball_direction.x, 0 });
      //}
      
      ball.move({ ballSpeed * dt * ball_direction.x, 0 });
      
      // up and down reverse
      if (
        (ball.getPosition().x >
         window.getSize().x - ball.getGlobalBounds().size.x))
      {
        //reverseY = !reverseY;
        player_1_score++;
        spawn();
        return;
      }
      else if (ball.getPosition().x < 0) // needs to rejoin above if statement
      {
        player_2_score++;
        spawn();
        return;
      }
 
      if (collisionCheck(ball, paddleRed))
      {
        ball_direction.x *= -1;
       //reverseX = !reverseX;
        std::cout << "Collided";
   
      }
      if (collisionCheck(ball, paddleBlue))
      {
        ball_direction.x *= -1;
         //reverseX = !reverseX;
        std::cout << "Collided";
      }
 
       std::cout << reverseY;
      ball.move({ 0, ballSpeed * dt * ball_direction.y });
       
       /*f (reverseY)
      {
        ball.move({ 0, ballSpeed * dt * -ball_direction.y });
      }
      else
      {
        ball.move({ 0, ballSpeed * dt * ball_direction.y });
      }*/
  }
  else
  {
   
  }
}

void Game::render()
{
    if (in_menu)
    {
      window.draw(menu_text);
    }
    else
    {
      window.draw(paddleBlue);
      window.draw(paddleRed);
      window.draw(ball);
      window.draw(player1Score);
      window.draw(player2Score);
    }
}

void Game::mouseClicked(sf::Event event)
{
	//get the click position
	sf::Vector2i click = sf::Mouse::getPosition(window);

}

void Game::keyPressed(sf::Event::KeyPressed keyPressEvent)
{
  if (keyPressEvent.scancode == sf::Keyboard::Scancode::Left)
  {
    paddleBlue.move({ 0, speed * deltaTime * -1.0f });
  }
  else if (keyPressEvent.scancode == sf::Keyboard::Scancode::Right)
  {
    paddleBlue.move({ 0, speed * deltaTime * 1.0f });

  }
  if (keyPressEvent.scancode == sf::Keyboard::Scancode::A)
  {
    paddleRed.move({ 0, speed * deltaTime * -1.0f });
  }
  else if (keyPressEvent.scancode == sf::Keyboard::Scancode::D)
  {
    paddleRed.move({ 0, speed * deltaTime * 1.0f });
  }

  else if (keyPressEvent.scancode == sf::Keyboard::Scancode::Enter)
  {
    if (play_selected)
    {
      in_menu = false;
    }
    else
    {
      window.close();
    }
  }
}

  bool Game::collisionCheck(sf::Sprite sprite, sf::Sprite sprite1)
  {
    if (
      sprite.getPosition().x < sprite1.getPosition().x + sprite1.getGlobalBounds().size.x &&
      sprite.getPosition().y <
        sprite1.getPosition().y + sprite1.getGlobalBounds().size.y &&
      sprite.getPosition().x + sprite.getGlobalBounds().size.x >
        sprite1.getPosition().x &&
      sprite.getPosition().y + sprite.getGlobalBounds().size.y >
        sprite1.getPosition().y)
    {
      if (
        sprite.getGlobalBounds().getCenter().y <
        sprite1.getGlobalBounds().getCenter().y)
      {
          ball_direction.y = -1;
      }
      else if (
        sprite.getGlobalBounds().getCenter().y >
        sprite1.getGlobalBounds().getCenter().y)
      {
        ball_direction.y = 1;
      }
        ////if (sprite.getGlobalBounds().size.y / 2 + sprite.getPosition().y <
        ////    sprite1.getGlobalBounds().size.y / 2 + sprite1.getPosition().y)
        ////{
        ////  //ball_direction.y = -1;
        ////}
        //else if (
        //    sprite.getGlobalBounds().size.y / 2 + sprite.getPosition().y >
        //    sprite1.getGlobalBounds().size.y / 2 + sprite1.getPosition().y)
        //{
        //  ball_direction.y *= -1;
        //  //ball_direction.y = -1;
        //}
        return true;
    }
     

    return false;
  }
 
   void Game::spawn()
  {
   
    ball.setPosition({ 540, 360 });
    return;
  }