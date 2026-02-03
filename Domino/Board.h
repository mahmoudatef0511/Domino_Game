#pragma once

#include "Card.h"
#include <vector>

class Board
{
private:
	vector<Card> boardCards;
	vector<Card>::iterator left, right;
	int cardsCount, numbersCount[7]{};
public:
	Board() :boardCards({}), left(boardCards.begin()),
		right(boardCards.end()), cardsCount(0) {}
	void emptyBoard() {
		boardCards = {};
	}
	void setLeft(vector<Card>::iterator left) {
		this->left = left;
	}
	void setRight(vector<Card>::iterator right) {
		this->right = right;
	}
	vector<Card>::iterator getLeft() {
		return left;
	}
	vector<Card>::iterator getRight() {
		return right;
	}
	int* getNumbersCount() {
		return numbersCount;
	}
	bool addBoardCard(Card dominoCard, string direction) {
		int num1 = dominoCard.getNum1(),
			num2 = dominoCard.getNum2();
		bool flag = false;
		if (cardsCount == 0) {
			boardCards.push_back(dominoCard);
			flag = true;
		}
		else {
			if ((dominoCard.getNum1() == right->getNum2() &&
				dominoCard.getNum2() == left->getNum1()) ||
				(dominoCard.getNum1() == left->getNum1() &&
					dominoCard.getNum2() == right->getNum2())) {
				if (dominoCard.getNum1() == right->getNum2() &&
					dominoCard.getNum2() == left->getNum1()) {
					if (direction == "right") {
						boardCards.push_back(dominoCard);
					}
					else if (direction == "left") {
						boardCards.insert(boardCards.begin(), dominoCard);
					}
				}
				else if (dominoCard.getNum1() == left->getNum1() &&
					dominoCard.getNum2() == right->getNum2()) {
					dominoCard.swap();
					if (direction == "right") {
						boardCards.push_back(dominoCard);
					}
					else if (direction == "left") {
						boardCards.insert(boardCards.begin(), dominoCard);
					}
				}
				flag = true;
			}
			else if (dominoCard.getNum1() == right->getNum2()) {
				boardCards.push_back(dominoCard);
				flag = true;
			}
			else if (dominoCard.getNum2() == left->getNum1()) {
				boardCards.insert(boardCards.begin(), dominoCard);
				flag = true;
			}
			else if (dominoCard.getNum1() == left->getNum1()) {
				dominoCard.swap();
				boardCards.insert(boardCards.begin(), dominoCard);
				flag = true;
			}
			else if (dominoCard.getNum2() == right->getNum2()) {
				dominoCard.swap();
				boardCards.push_back(dominoCard);
				flag = true;
			}
		}
		if (flag) {
			setLeft(boardCards.begin());
			setRight(boardCards.end() - 1);
			cardsCount++;
			if (num1 == num2) {
				numbersCount[num1]++;
			}
			else {
				numbersCount[num1]++;
				numbersCount[num2]++;
			}
		}
		return flag;
	}
	void draw() {
		int boardCardsCount = boardCards.size();
		cout << "\n\n\t\t\t";
		for (int i = 0; i < boardCardsCount; i++) {
			boardCards.at(i).draw();
			cout << " ";
		}
	}
};

