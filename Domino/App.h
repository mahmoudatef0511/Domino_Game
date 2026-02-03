#pragma once
#include "Game.h"

class App
{
public:

	static void runApp() {
		Board board;
		vector<Player> players;
		int playersCount;
		cout << "How many players?\n";
		cout << "Answer: ";
		cin >> playersCount;
		for (int i = 0; i < playersCount; i++) {
			string playerName;
			cout << "Enter player " << i + 1 << " name: ";
			cin >> playerName;
			Player player(playerName);
			players.push_back(player);
		}
		Game game(players, board);
		game.startGame();
	}
};