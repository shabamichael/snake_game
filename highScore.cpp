#include "highScore.h"
#include <fstream>
#include <iostream>
#include <string>
#include <print>


HighScore::HighScore(const std::string& file): 
    fileName(file), bestScore(0) {}

void HighScore::Load() {
	// Attempt to open the file for reading
	std::ifstream inStream(fileName);
	if (inStream.is_open()) {
		inStream >> bestScore;
		inStream.close();
	}
	else {
		std::cerr << "Unable to open high score file for reading: " << fileName << std::endl;
	}

	
	//std::ifstream inFileStream;
	//inFileStream.open(fileName);
	//if (inFileStream.fail()) {
		//std::cerr << "Unable to open high score file for reading: " << fileName << std::endl;
		//exit(EXIT_FAILURE);
	//}
	//inFileStream >> bestScore;
	//inFileStream.close();
	
}
//Saves new high score to the file 
// if the current score is greater than the best score
void HighScore::Save() const {
	std::ofstream  outStream(fileName);
	if(outStream.is_open()){
		outStream << bestScore;
		outStream.close();
	}
	else
	{
		std::cerr << "Unable to save high score!\n";
	}
}
//Compare current score against the best score 
// and update if necessary
void HighScore::Update(int currentScore) {
	if (currentScore > bestScore) {
		bestScore = currentScore;
		Save();  // Save the new high score to the file
		std::println("NEW HIGH SCORE! {0}", bestScore);
	}
 }

int HighScore::GetBestScore() const {
	return bestScore;
    }
