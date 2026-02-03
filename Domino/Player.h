#pragma once

#include "Card.h"
#include <vector>

class Player
{
private:
	string name;
	int points, cardsCount;
	vector<Card> dominoSet;
	bool turn;
public:
	Player(string name) :
		name(name), points(0), cardsCount(0), turn(false) {}
	void setName(string name) {
		this->name = name;
	}
	void setCardsCount(int cardsCount) {
		this->cardsCount = cardsCount;
	}
	void setPoints(int points) {
		this->points = points;
	}
	void incrementPoints(int claimedPoints) {
		points += claimedPoints;
	}
	void setDominoSet(vector<Card> dominoSet) {
		this->dominoSet = dominoSet;
	}
	void setTurn(bool turn) {
		this->turn = turn;
	}
	void addDominoCard(Card dominoCard) {
		dominoSet.push_back(dominoCard);
		cardsCount++;
	}
	bool removeDominoCard(Card dominoCard) {
		vector<Card>::iterator dIt;
		for (auto dIt = dominoSet.begin(); dIt != dominoSet.end(); ++dIt) {
			if ((dIt->getNum1() == dominoCard.getNum1() &&
				dIt->getNum2() == dominoCard.getNum2()) ||
				(dIt->getNum1() == dominoCard.getNum2() &&
					dIt->getNum2() == dominoCard.getNum1())) {
				dominoSet.erase(dIt);
				cardsCount--;
				return true;
			}
		}
		return false;
	}
	string getName() {
		return name;
	}
	int getCardsCount() {
		return cardsCount;
	}
	int getpoints() {
		return points;
	}
	bool getTurn() {
		return turn;
	}
	int getGamePoints() {
		int gamePoints = 0;
		vector<Card>::iterator dIt;
		for (auto dIt = dominoSet.begin(); dIt != dominoSet.end(); ++dIt) {
			int cardPoints = dIt->getNum1() + dIt->getNum2();
			gamePoints += cardPoints;
		}
		return gamePoints;
	}
	vector<Card> getDominoSet() {
		return dominoSet;
	}
	void drawDominoSet() {
		cout << "\n\nPLayer Name: " << name << endl;
		if (!dominoSet.size()) {
			cout << "\nNO CARDS LEFT\n";
			return;
		}
		for (int i = 0; i < cardsCount; i++) {
			cout << i + 1 << "- ";
			dominoSet.at(i).draw();
			cout << endl;
		}
	}

};

