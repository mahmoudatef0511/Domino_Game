#pragma once
#include "Player.h"
#include "Board.h"
#include "Screens.h"
#include <cstdlib> 
#include <ctime>

class Game
{
protected:
	vector<Player> players;
	int totalCardsCount;
	vector<Card> gameDominoSet;
	Board board;

public:
	Game(vector<Player> players, Board board) :
		players(players), board(board), totalCardsCount(28) {
		gameDominoSet = {
			Card(0, 0), Card(0, 1),
			Card(0, 2), Card(0, 3), Card(0, 4), Card(0, 5),
			Card(0, 6), Card(1, 1), Card(1, 2), Card(1, 3),
			Card(1, 4), Card(1, 5), Card(1, 6), Card(2, 2),
			Card(2, 3), Card(2, 4), Card(2, 5), Card(2, 6),
			Card(3, 3), Card(3, 4), Card(3, 5), Card(3, 6),
			Card(4, 4), Card(4, 5), Card(4, 6), Card(5, 5),
			Card(5, 6), Card(6, 6)
		};
	}
	void setTotalCardsCount(int totalCardsCount) {
		this->totalCardsCount = totalCardsCount;
	}
	void setGameDominoSet(vector<Card> gameDominoSet) {
		this->gameDominoSet = gameDominoSet;
	}
	void addRandomCardsToPlayer(Player& player, int cardsCount) {
		srand(time(0));
		vector<Card>::iterator dIt;
		for (int i = 0; i < cardsCount; i++) {
			int index = (rand() % totalCardsCount);
			dIt = gameDominoSet.begin();
			for (int j = 0; j < index; j++, ++dIt);
			player.addDominoCard(*dIt);
			gameDominoSet.erase(dIt);
			totalCardsCount--;
		}
	}
	void checkWhichPlayerStarts() {
		int num = 6;
		vector<bool> startChecks;
		bool foundPlayer = false;
		while (true) {
			for (int i = 0; i < players.size(); i++) {
				startChecks.push_back(cardSearch(Card(num, num), players[i]));
			}
			for (int i = 0; i < players.size(); i++) {
				if (startChecks[i]) {
					players[i].setTurn(true);
					foundPlayer = true;
					break;
				}
			}
			if (foundPlayer) {
				break;
			}
			else {
				num--;
				startChecks = {};
				if (num == -1) {
					players[0].setTurn(true);
					break;
				}
			}
		}
		for (int i = 0; i < players.size(); i++) {
			if (players[i].getTurn()) {
				cout << "\n\n" << players[i].getName() << " will start\n";
				break;
			}
		}
	}
	void setGame() {
		int playerCardsCount;
		if (players.size() == 3) {
			gameDominoSet.erase(gameDominoSet.begin() + 1);
			playerCardsCount = 9;
		}
		else {
			playerCardsCount = 7;
		}
		setTotalCardsCount(gameDominoSet.size());
		for (int i = 0; i < players.size(); i++) {
			addRandomCardsToPlayer(players[i], playerCardsCount);
		}
		checkWhichPlayerStarts();
	}
	bool cardSearch(Card dominoCard, Player player) {
		int playerCardsCount = player.getCardsCount();
		vector<Card> playerDominoSet = player.getDominoSet();
		for (int i = 0; i < playerCardsCount; i++) {
			if ((playerDominoSet.at(i).getNum1() == dominoCard.getNum1()
				&& playerDominoSet.at(i).getNum2() == dominoCard.getNum2())
				||
				(playerDominoSet.at(i).getNum1() == dominoCard.getNum2()
					&& playerDominoSet.at(i).getNum2() == dominoCard.getNum1())) {
				return true;
			}
		}
		return false;
	}
	bool checkBoardLeft(Player& player) {
		int playerCardsCount = player.getCardsCount();
		vector<Card> playerDominoSet = player.getDominoSet();
		vector<Card>::iterator dominoCard = board.getLeft();
		for (int i = 0; i < playerCardsCount; i++) {
			if (playerDominoSet.at(i).getNum2() == dominoCard->getNum1()) {
				return true;
			}
			else if (playerDominoSet.at(i).getNum1() == dominoCard->getNum1()) {
				playerDominoSet.at(i).swap();
				return true;
			}
		}
		return false;
	}
	bool checkBoardRight(Player& player) {
		int playerCardsCount = player.getCardsCount();
		vector<Card> playerDominoSet = player.getDominoSet();
		vector<Card>::iterator dominoCard = board.getRight();
		for (int i = 0; i < playerCardsCount; i++) {
			if (playerDominoSet.at(i).getNum1() == dominoCard->getNum2()) {
				return true;
			}
			else if (playerDominoSet.at(i).getNum2() == dominoCard->getNum2()) {
				playerDominoSet.at(i).swap();
				return true;
			}
		}
		return false;
	}
	bool singleCardBoardLeftCheck(Card dominoCard) {
		vector<Card>::iterator leftDominoCard = board.getLeft();
		if (dominoCard.getNum1() == leftDominoCard->getNum1() ||
			dominoCard.getNum2() == leftDominoCard->getNum1()) {
			return true;
		}
		return false;
	}
	bool singleCardBoardRightCheck(Card dominoCard) {
		vector<Card>::iterator rightDominoCard = board.getRight();
		if (dominoCard.getNum1() == rightDominoCard->getNum2() ||
			dominoCard.getNum2() == rightDominoCard->getNum2()) {
			return true;
		}
		return false;
	}
	bool isWin(Player& player) {
		return !player.getCardsCount();
	}
	Card getPlayerChoice(Player player, int choice) {
		int playerCardsCount = player.getCardsCount();
		vector<Card> playerSet = player.getDominoSet();
		if (choice < 1 || choice > playerCardsCount) {
			return Card(-1, -1);
		}
		return playerSet.at(choice - 1);
	}
	void switchTurns() {
		for (int i = 0; i < players.size(); i++) {
			if (players[i].getTurn()) {
				players[i].setTurn(false);
				if (i == players.size() - 1) {
					players[0].setTurn(true);
				}
				else {
					players[i + 1].setTurn(true);
				}
				break;
			}
		}
	}
	bool winCheck() {
		for (int i = 0; i < players.size(); i++) {
			if (isWin(players[i])) {
				if (players.size() != 4) {
					cout << "\n\n" << players[i].getName() << " WON THE ROUND!\n\n";
				}
				else {
					int index = i < 2 ? i + 2 : i - 2;
					cout << "\n\nTEAM OF "
						<< players[i].getName()
						<< " AND " << players[index].getName()
						<< " WON THE ROUND!\n\n";
				}
				int gamePoints = 0;
				for (int j = 0; j < players.size(); j++) {
					if (j == i) {
						continue;
					}
					gamePoints += players[j].getGamePoints();
				}
				players[i].incrementPoints(gamePoints);
				//displayPlayersData();
				//printPlayersPoints();
				Screens::displayPlayersData(players);
				Screens::printPlayersPoints(players);
				return true;
			}
		}
		return false;
	}
	int getWinnerIndex(vector<int> points) {
		int minPoints = points[0], minIndex = 0;
		bool drawFlag = true;
		for (int i = 1; i < points.size(); i++) {
			if (minPoints != points[i]) {
				drawFlag = false;
			}
			if (minPoints > points[i]) {
				minPoints = points[i];
				minIndex = i;
			}
		}
		return drawFlag ? -1 : minIndex;
	}
	int getWinnerPoints(vector<int> points) {
		int winnerIndex = getWinnerIndex(points);
		if (winnerIndex == -1) {
			return -1;
		}
		int winnerPoints = 0;
		for (int i = 0; i < points.size(); i++) {
			if (i == winnerIndex) {
				continue;
			}
			winnerPoints += points[i];
		}
		return winnerPoints;
	}
	bool blockCheck() {
		bool boardChecks = !totalCardsCount;
		for (int i = 0; i < players.size(); i++) {
			boardChecks = boardChecks &&
				!checkBoardLeft(players[i]) &&
				!checkBoardRight(players[i]);
		}
		if (boardChecks) {
			vector<int> playersPoints;
			Screens::displayPlayersData(players);
			cout << "\n\n2AFLA\n\n";
			for (int i = 0; i < players.size(); i++) {
				playersPoints.push_back(players[i].getGamePoints());
			}
			int winnerIndex = getWinnerIndex(playersPoints);
			if (winnerIndex == -1) {
				cout << "\n\nDRAW\n\n";
			}
			else {
				int winnerPoints = getWinnerPoints(playersPoints);
				if (players.size() != 4) {
					cout << "\n\n" << players[winnerIndex].getName() <<
						" WON THE ROUND!\n\n";
				}
				else {
					int index = winnerIndex < 2 ?
						winnerIndex + 2 : winnerIndex - 2;
					cout << "\n\nTEAM OF "
						<< players[winnerIndex].getName()
						<< " AND " << players[index].getName()
						<< " WON THE ROUND!\n\n";
				}
				players[winnerIndex].incrementPoints(winnerPoints);
				Screens::printPlayersPoints(players);
			}
			return true;
		}
		return false;
	}
	void startGame() {
		setGame();
		int choice, directionChoice;
		bool flag = true, loopFlag = true;
		string direction;
		Card dominoCardChoice;
		for (int i = 0; i < players.size(); i++) {
			loopFlag = loopFlag && players[i].getCardsCount();
		}
		while (loopFlag) {
			for (int i = 0; i < players.size(); i++) {
				if (players[i].getTurn()) {
					while (true) {
						if (flag) {
							flag = false;
							char show;
							cout << "\n\nEnter any letter to show Card set: ";
							cin >> show;
							if (show) {
								system("cls");
								board.draw();
								players[i].drawDominoSet();
								cout << endl << "Your choice: ";
								cin >> choice;
								dominoCardChoice = getPlayerChoice(players[i], choice);
								if (dominoCardChoice.getNum1() == -1) {
									cout << "INVALID CHOICE!\n\n";
									flag = true;
									continue;
								}
								else {
									cout << "Player choice is: ";
									dominoCardChoice.draw();
									board.addBoardCard(dominoCardChoice, direction);
									players[i].removeDominoCard(dominoCardChoice);
									break;
								}
							}
						}
						else {
							if (!checkBoardLeft(players[i]) &&
								!checkBoardRight(players[i])) {
								if (!totalCardsCount) {
									cout << "\n\nSKIP " << players[i].getName() << " TURN\n\n";
									break;
								}
								else {
									if (players.size() == 2) {
										addRandomCardsToPlayer(players[i], 1);
										continue;
									}
								}
							}
							cout << "\n\n" << players[i].getName() << "'s turn\n";
							char show;
							cout << "\n\nEnter any letter to show Card set: ";
							cin >> show;
							if (show) {
								system("cls");
								board.draw();
								players[i].drawDominoSet();
								cout << endl << "Your choice: ";
								cin >> choice;
								dominoCardChoice = getPlayerChoice(players[i], choice);
								if (dominoCardChoice.getNum1() == -1) {
									cout << "INVALID CHOICE!\n\n";
									continue;
								}
								else if (!(singleCardBoardLeftCheck(dominoCardChoice) ||
									singleCardBoardRightCheck(dominoCardChoice))) {
									cout << "\n\nWRONG CHOICE! CHOOSE ANOTHER CARD!\n\n";
									continue;
								}
								else {
									cout << "Player choice is: ";
									dominoCardChoice.draw();
									if (singleCardBoardLeftCheck(dominoCardChoice) &&
										singleCardBoardRightCheck(dominoCardChoice)) {
										cout << "\n\nChoose direction to put the Card card:\n\n";
										cout << "1- Left\n";
										cout << "2- Right\n\n\n";
										cout << "Your choice: ";
										cin >> directionChoice;
										if (directionChoice == 1) {
											direction = "left";
										}
										else if (directionChoice == 2) {
											direction = "right";
										}
										else {
											cout << "INVALID CHOICE!\n\n";
											continue;
										}
									}
									board.addBoardCard(dominoCardChoice, direction);
									players[i].removeDominoCard(dominoCardChoice);
									break;
								}
							}
						}
					}
				}
			}
			system("cls");
			switchTurns();
			if (winCheck()) {
				return;
			}
			if (blockCheck()) {
				return;
			}
			for (int i = 0; i < players.size(); i++) {
				loopFlag = loopFlag && players[i].getCardsCount();
			}
		}
	}
};

