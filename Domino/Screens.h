#pragma once
#include "Player.h"

class Screens
{
public:
	
	static void displayPlayersData(vector<Player> players) {
		for (int i = 0; i < players.size(); i++) {
			players[i].drawDominoSet();
		}
	}
	
	static void printPlayersPoints(vector<Player> players) {
		for (int i = 0; i < players.size(); i++) {
			cout << endl << endl << players[i].getName() <<
				" points = " << players[i].getpoints() << endl << endl;
		}
	}

};

