#include "grtest.h"
#include "preferance.hpp"


bool operator==(const PlayerScoreUpdate& lhs, const PlayerScoreUpdate& rhs) {
	return lhs.mount == rhs.mount && lhs.pool == rhs.pool && lhs.whists == rhs.whists;
};

void checkScore(const RoundResult& roundResult, const ScoreUpdate& expected) {
	auto actual = updateScore(roundResult);
	assert(actual == expected);
}


TEST_CASE(all_pass) {
	checkScore(
        { PlayerBid::PASS, {DefenderBid::PASS, DefenderBid::PASS}, {2, 3, 5} },
		{{{ 4, 0, 0 }, { 6, 0, 0 }, { 10, 0, 0 }}}
	);
}


// Misere
TEST_CASE(misere_good) {
	checkScore(
        { PlayerBid::MISERE, {DefenderBid::PASS, DefenderBid::PASS}, {0, 3, 6} },
		{ {{ 0, 10, 0}, { 0, 0, 0 }, { 0, 0 ,0 }} }
	);
}

TEST_CASE(misere_bad) {
	checkScore(
		{ PlayerBid::MISERE, {DefenderBid::PASS, DefenderBid::PASS}, {2, 3, 4} },
		{{{ 20, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }}}
	);
}

// Six Good
TEST_CASE(six_good_all_pass) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::PASS, DefenderBid::PASS}, {6, 2, 2} },
	    {{{ 0, 2, 0 }, { 0, 0, 0 }, { 0, 0, 0 }}}
	);
}

TEST_CASE(six_good_first_whist) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::PASS}, {6, 2, 2} },
	    {{{ 0, 2, 0 }, { 0, 0, 8 }, { 0, 0, 0 }}}
	);
}

TEST_CASE(six_good_second_whist) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::PASS, DefenderBid::WHIST}, {6, 1, 3} },
	    {{{ 0, 2, 0 }, { 0, 0, 0 }, { 0, 0, 8 }}}
	);
}

TEST_CASE(six_good_two_whists) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::WHIST}, {6, 3, 1} },
	    {{{ 0, 2, 0 }, { 0, 0, 6 }, { 0, 0, 2 }}}
	);
}

// Six Bad
TEST_CASE(six_bad_first_whist) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::PASS, DefenderBid::WHIST}, {4, 2, 4} },
	    {{{ 4, 0, 0 }, { 0, 0, 4 }, { 0, 0, 16 }}}
	);
}

TEST_CASE(six_bad_second_whist) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::PASS}, {4, 2, 4} },
		{ {{ 4, 0, 0} , { 0, 0, 16 }, { 0, 0, 4 }} }
	);
}

TEST_CASE(six_bad_two_whists) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::WHIST}, {4, 4, 2} },
	    {{{ 4, 0, 0 }, { 0, 0, 12 }, { 0, 0, 8 }}}
	);
}

// Six Over
TEST_CASE(six_over_all_pass) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::PASS, DefenderBid::PASS}, {8, 0, 2} },
	    {{{ 0, 2, 0 }, { 0, 0, 0 }, { 0, 0, 0 }}}
	);
}

TEST_CASE(six_over_first_whist) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::PASS}, {8, 0, 2} },
	    {{{ 0, 2, 0 }, { 4, 0, 4 }, { 0, 0, 0 }}}
	);
}

TEST_CASE(six_over_second_whist) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::PASS, DefenderBid::WHIST}, {8, 1, 1} },
	    {{{ 0, 2, 0 }, { 0, 0, 0 }, { 4, 0, 4 }}}
	);
}

TEST_CASE(six_over_two_whists) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::WHIST}, {8, 1, 1} },
	    {{{ 0, 2, 0 }, { 2, 0, 2 }, { 2, 0, 2 }}}
	);
}

TEST_CASE(six_over_two_whists_2) {
	checkScore(
        { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::WHIST}, {8, 2, 0} },
		{{{ 0, 2, 0 }, { 0, 0, 4 }, { 4, 0, 0 }}}
	);
}

// Seven Good
TEST_CASE(seven_good_all_pass) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::PASS, DefenderBid::PASS}, {7, 1, 2} },
		{ {{ 0, 4, 0 }, { 0, 0, 0 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(seven_good_first_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::PASS}, {7, 2, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 12 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(seven_good_second_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::PASS, DefenderBid::WHIST}, {7, 2, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 0 }, { 0, 0, 12 }} }
	);
}

TEST_CASE(seven_good_two_whists) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::WHIST}, {7, 2, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 8 }, { 0, 0, 4 }} }
	);
}

// Seven Bad
TEST_CASE(seven_bad_first_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::PASS, DefenderBid::WHIST}, {5, 2, 3} },
		{ {{ 8, 0, 0 }, { 0, 0, 8 }, { 0, 0, 28 }} }
	);
}

TEST_CASE(seven_bad_second_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::PASS}, {6, 2, 2} },
		{ {{ 4, 0, 0} , { 0, 0, 20 }, { 0, 0, 4 }} }
	);
}

TEST_CASE(seven_bad_two_whists) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::WHIST}, {6, 3, 1} },
		{ {{ 4, 0, 0 }, { 0, 0, 16 }, { 0, 0, 8 }} }
	);
}

// Seven Over
TEST_CASE(seven_over_all_pass) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::PASS, DefenderBid::PASS}, {9, 0, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 0 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(seven_over_by_1_first_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::PASS}, {8, 0, 2} },
		{ {{ 0, 4, 0 }, { 0, 0, 8 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(seven_over_by_2_first_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::PASS}, {9, 0, 1} },
		{ {{ 0, 4, 0 }, { 4, 0, 4 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(seven_over_by_1_second_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::PASS, DefenderBid::WHIST}, {8, 1, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 0 }, { 0, 0, 8 }} }
	);
}

TEST_CASE(seven_over_by_2_second_whist) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::PASS, DefenderBid::WHIST}, {9, 0, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 0 }, { 4, 0, 4 }} }
	);
}

TEST_CASE(seven_over_by_1_two_whists) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::WHIST}, {8, 1, 1} },
		{ {{ 0, 4, 0 }, { 0, 0, 4 }, { 0, 0, 4 }} }
	);
}

TEST_CASE(seven_over_by_2_two_whists) {
	checkScore(
		{ PlayerBid::SEVEN, {DefenderBid::WHIST, DefenderBid::WHIST}, {9, 0, 1} },
		{ {{ 0, 4, 0 }, { 4, 0, 0 }, { 0, 0, 4 }} }
	);
}

// Eight Over
TEST_CASE(eight_over_by_1_two_whists) {
	checkScore(
		{ PlayerBid::EIGHT, {DefenderBid::WHIST, DefenderBid::WHIST}, {9, 1, 0} },
		{ {{ 0, 6, 0 }, { 0, 0, 6 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(eight_over_by_2_two_whists) {
	checkScore(
		{ PlayerBid::EIGHT, {DefenderBid::WHIST, DefenderBid::WHIST}, {10, 0, 0} },
		{ {{ 0, 6, 0 }, { 0, 0, 0 }, { 6, 0, 0 }} }
	);
}

// Nine Over
TEST_CASE(nine_over_by_1_two_whists) {
	checkScore(
		{ PlayerBid::NINE, {DefenderBid::WHIST, DefenderBid::WHIST}, {10, 0, 0} },
		{ {{ 0, 8, 0 }, { 0, 0, 0 }, { 8, 0, 0 }} }
	);
}

// Ten Good
TEST_CASE(ten_good_first_whist) {
	checkScore(
		{ PlayerBid::TEN, {DefenderBid::WHIST, DefenderBid::PASS}, {10, 0, 0} },
		{ {{ 0, 10, 0 }, { 10, 0, 0 }, { 0, 0, 0 }} }
	);
}

TEST_CASE(ten_good_second_whist) {
	checkScore(
		{ PlayerBid::TEN, {DefenderBid::PASS, DefenderBid::WHIST}, {10, 0, 0} },
		{ {{ 0, 10, 0 }, { 0, 0, 0 }, { 10, 0, 0 }} }
	);
}

TEST_CASE(ten_good_two_whists) {
	checkScore(
		{ PlayerBid::TEN, {DefenderBid::WHIST, DefenderBid::WHIST}, {10, 0, 0} },
		{ {{ 0, 10, 0 }, { 0, 0, 0 }, { 10, 0, 0 }} }
	);
}

// Round Score
TEST_CASE(round_score) {
	assert((roundScore({ {{ 4, 0, 0 }, { 0, 0, 16 }, { 0, 0, 8 }} }, 3) == RoundScore{ {-80-32-16, 40+32, 40+16} }));
	assert((roundScore({ {{ 0, 2, 0 }, { 0, 0, 6 }, { 0, 0, 2 }} }, 4) == RoundScore{ {60-18-6, 18-20, 6-20} }));
}

// Card stuff
TEST_CASE(card_suit) {
	for (Card card = 0; card < 8; ++card) {
		assert(cardSuit(card) == CardSet(255));
	}
	for (Card card = 8; card < 16; ++card) {
		assert(cardSuit(card) == CardSet(255 << 8));
	}
	for (Card card = 16; card < 24; ++card) {
		assert(cardSuit(card) == CardSet(255 << 16));
	}
	for (Card card = 24; card < 32; ++card) {
		assert(cardSuit(card) == CardSet(255 << 24));
	}
}

TEST_CASE(cardset_literals) {
	assert("A7"_spades == CardSet(129));
	assert(("A"_clubs | "8"_spades) == CardSet((128 << 8) | 2));
	assert(("A"_diamonds | "A"_hearts) == CardSet((128 << 16) | (128 << 24)));
}

TEST_CASE(first_card) {
	assert(firstCard(CardSet(3)) == 0);
	assert(firstCard(CardSet(5)) == 0);
	assert(firstCard(CardSet(6)) == 1);
	assert(firstCard(CardSet(10)) == 1);
	assert(firstCard(CardSet(12)) == 2);
	assert(firstCard(CardSet(20)) == 2);
	assert(firstCard(CardSet(127)) == 0);
	assert(firstCard(CardSet(128)) == 7);
	assert(firstCard(CardSet(21 << 20)) == 20);
}

TEST_CASE(next_card) {
	assert(nextCard(0, CardSet(3)) == 1);
	assert(nextCard(0, CardSet(5)) == 2);
	assert(nextCard(1, CardSet(6)) == 2);
	assert(nextCard(2, CardSet(6)) >= 32);
}

TEST_CASE(compare_cards) {
	assert(cmpCards(5, 5, CardSet(255 << 16)) == 0);
	assert(cmpCards(4, 5, CardSet(255 << 16)) < 0);
	assert(cmpCards(5, 4, CardSet(255 << 16)) > 0);
	assert(cmpCards(5, 14, CardSet(255 << 16)) > 0);
	assert(cmpCards(5, 16, CardSet(255 << 16)) < 0);
}

TEST_CASE(legal_plays) {
}

TEST_CASE(find_winner) {
	assert(findWinner({ 3, 4, 5 }, CardSet(255 << 16), 1) == 2);
	assert(findWinner({ 3, 4, 13 }, CardSet(255 << 16), 1) == 1);
	assert(findWinner({ 19, 4, 13 }, CardSet(255 << 16), 1) == 0);
}

TEST_CASE(find_play_simple) {
	std::array<CardSet, 3> hands = {
		"A7"_spades,
		"A"_clubs | "8"_spades,
		"A"_diamonds | "A"_hearts };
	RoundResult bids = { PlayerBid::TEN, {DefenderBid::PASS, DefenderBid::WHIST}, {0, 0, 0} };
	auto scoreFunc = [&bids](RoundResult result) { return roundScore(updateScore(result), 3); };
	std::array<Round, 10> rounds = {};
	std::array<int, 3> tricks = { 8, 0, 0 };
	RoundScore score = findPlayFirst(
		hands,
		bids,
		CardSet(255),
		0,
		scoreFunc,
		rounds,
		tricks,
		8);
	assert((score == RoundScore{ 300, 0, -300 }));
}

// TEST_CASE(find_play_full) {
//		std::array<CardSet, 3> hands = {
//			"AKJ0"_spades | "AK"_clubs | "J0"_diamonds | "K0"_hearts,
//			"Q9"_spades | "QJ09"_clubs | "A987"_diamonds,
//			"87"_spades | "87"_clubs | "QK"_diamonds | "A987"_hearts,
//		};
//		RoundResult bids = { PlayerBid::SIX, {DefenderBid::WHIST, DefenderBid::WHIST}, {0, 0, 0} };
//		auto scoreFunc = [&bids](RoundResult result) { return roundScore(updateScore(result), 3); };
//		auto play = findPlay(
//			hands,
//			bids,
//			CardSet(255),
//			0,
//			scoreFunc);
//	}
