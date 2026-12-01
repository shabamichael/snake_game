#include "snakeGame.h"
#include <cstdlib>
#include <iostream>
#include "utils.h"
#include <conio.h>
#include <string>

using namespace std;
using namespace snakeGame;

 const std::string HIGHSCORE_FILE = "highscore.txt";  // File to store the high score 

 Game::Game() :
	 score(0), // Initialize score to 0
	 highScore(HIGHSCORE_FILE)  // Initialize the HighScore object with the filename
{
	highScore.Load();
	utils::Loading();
}

//Initializing the game variables
void Game::Setup()
{
	gameOver = false;
	paused = false;
	dir = snakeDirection::STOP;
	snakeTailLen = 0;
	//To start the game at  the center of the screen
	xPosition = WIDTH/2;  //position when the game initializes , the mid position of the width
	yPosition = HEIGHT/2; //position when the game initializes , the mid position of the height

	//Use random generator to generate the position of fruits coordinates
	fruitX = utils::randomGenerator(0, WIDTH - 1); //generates a random horizontal position for the fruit
	fruitY = utils::randomGenerator(0, HEIGHT - 1); //generates a random vertical position for the fruit
	score = 0;
}

// Function for creating the game board & rendering
void Game::Draw(std::string playerName)
{
	utils::ClearScreen(); //clear the console

	// Draw the board border in cyan.
	utils::SetColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	for(int i=0; i< WIDTH+2 ; i++)
		std::cout << "-";
	utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	cout<<endl;

	for(int i=0; i<HEIGHT; i++){
		for (int j = 0; j <= WIDTH ; j++){
			// Creating side walls with '|'
			if (j == 0 || j==WIDTH ) {
				utils::SetColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
				cout << "|";
				utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			}

			if (i == yPosition && j == xPosition) {
				utils::SetColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
				cout << "O";
				utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			}
			else if (i == fruitY && j == fruitX) {
				utils::SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
				cout << "#";
				utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			}
			else {
				bool prTail = false;
				for (int k = 0; k < snakeTailLen; k++) {
					if (tailX[k] == j && tailY[k] == i) {
						utils::SetColor(FOREGROUND_GREEN);
						cout << "o";
						utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
						prTail = true;
					}
				}
				if (!prTail)
					cout << " ";
			}
			
		}
		cout << endl;
	}
	// Creating bottom walls with '-'
	utils::SetColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	for (int i = 0; i < WIDTH+2; i++)
		std::cout << "-";
	utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	cout << endl;

	// Display player's score and game status
	utils::SetColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << playerName << " Score: " << score << endl;
	
	// Display the high score during gameplay
	cout << "Highest Score: " << highScore.GetBestScore() << endl;

	if (paused)
		cout << "PAUSED - press P to resume" << endl;
	else
		cout << "Press P to pause" << endl;
	utils::SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void Game::setGameOver(bool over){
	if (over && !gameOver) {
		highScore.Update(score);
		std::cout << "\nGame Over!\n";
		std::cout << "Your Score: " << score << '\n';
		std::cout << "High Score: "
				  << highScore.GetBestScore() << '\n';
	}

	gameOver = over;
}

bool Game::IsGameOver() const
{
	return gameOver;
}

// Function to handle user UserInput
void Game::Input() {
	// Checks if a key is pressed or not
	if (_kbhit())
	{
		switch (_getch()) {
		case 'p':
		case 'P':
			paused = !paused;
			break;
		case 'a':
		case 'A':
			if (!paused) dir = snakeDirection::LEFT;
			break;
		case 'd':
		case 'D':
			if (!paused) dir = snakeDirection::RIGHT;
			break;
		case 'w':
		case 'W':
			if (!paused) dir = snakeDirection::UP;
			break;
		case 's':
		case 'S':
			if (!paused) dir = snakeDirection::DOWN;
			break;
		case 'x':
		case 'X':
			setGameOver(true);
			break;
		default:
			break;
		}
	}
}

//Updating the Game State after each move
void Game::Logic()
{
	if (paused || gameOver)
	{
		return;
	}

	int prevX = tailX[0];
	int prevY = tailY[0];
	int prev2X, prev2Y;
	tailX[0] = xPosition;
	tailY[0] = yPosition;
	
	for (int i = 1; i < snakeTailLen; i++) {
		prev2X = tailX[i];
		prev2Y = tailY[i];
		tailX[i] = prevX;
		tailY[i] = prevY;
		prevX = prev2X;
		prevY = prev2Y;
	}

	switch (dir)
	{
	case snakeDirection::LEFT:
		xPosition--;
		break;
	case snakeDirection::RIGHT:
		xPosition++;
		break;
	case snakeDirection::UP:
		yPosition--;
		break;
	case snakeDirection::DOWN:
		yPosition++;
		break;
	}
	// Checks for snake's collision with the wall (|)
	/*
	if (xPosition == 0 || xPosition >= WIDTH || yPosition == 0 || yPosition == HEIGHT) {
		cout << "\nGame Over! Your score is: " << score << endl;
		gameOver = true;
	}
	*/

	//Wall wrapping logic instead of game over
	// 
	// Horizontal wrapping
	if (xPosition < 0)
		xPosition = WIDTH - 1;
	else if (xPosition > WIDTH)
		xPosition = 0;

	// Vertical wrapping
	if (yPosition < 0)
		yPosition = HEIGHT -1;
	else if (yPosition > HEIGHT)
		yPosition = 0;



	// Checks for collision with the tail (o)
	for (int i = 0; i < snakeTailLen; i++) {
		if (tailX[i] == xPosition && tailY[i] == yPosition) {
			setGameOver(true);
			return;
		}
	}
	// Checks for snake's collision with the food (#)
	if (xPosition == fruitX && yPosition == fruitY){
		score += 10;
		if (snakeTailLen < 100)
			snakeTailLen++;
		
		fruitX = utils::randomGenerator(0, WIDTH - 1);
		fruitY = utils::randomGenerator(0, HEIGHT - 1);
	}


}

int Game::setDifficuty() {
	int dfc, choice;
	cout << "\n\nSET DIFFICULTY\n1: Easy\n2: Medium\n3: hard "
		"\n\nNOTE: if not chosen or pressed any other "
		"key, the difficulty will be automatically set "
		"to medium\nChoose difficulty level: ";
	cin >> choice;
	switch (choice) {
	case 1:
		dfc = 300;
		break;
	case 2:
		dfc = 150;
		break;
	case 3:
		dfc = 75;
		break;
	default:
		dfc = 250;
	}
	return dfc;
}