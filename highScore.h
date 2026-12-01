#pragma once
#include <string>



//This class is responsible for managing the high score functionality of the Snake game. 
//It provides methods to load, save, and update the high score, as well as retrieve the best score achieved by the player.

class HighScore

 
{
private:
    int bestScore;
      const std::string fileName;

public:
    HighScore( const std::string& file);
    void Load();
    void Save() const;
    void Update(int currentScore);

    int GetBestScore() const;
};

