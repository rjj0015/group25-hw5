#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

//constants for hit probabilities
const int AARON_PROB = 33;
const int BOB_PROB = 50;
const int CHARLIE_PROB = 100;
const int TOTAL_DUELS = 10000;

//prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

//test driver prototypes
void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

int main() {
    //initialize random number generator
    srand(time(0));

    cout << "*** Welcome to Puzzlevania's Duel Simulator ***\n";

    //unit tests
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    //strategy 1
    for (int i = 1; i <= 10; i++) {
        cout << "Iteration " << i << ":\n";
    
    cout << "Ready to test strategy 1 (run " << TOTAL_DUELS << " times):\n";

    int aaronWins1 = 0;
    int bobWins1 = 0;
    int charlieWins1 = 0;

    for (int i = 0; i < TOTAL_DUELS; i++) {
        bool aaronAlive = true;
        bool bobAlive = true;
        bool charlieAlive = true;

        while (at_least_two_alive(aaronAlive, bobAlive, charlieAlive)) {
            if (aaronAlive) {
                Aaron_shoots1(bobAlive, charlieAlive);
            }
            if (bobAlive) {
                Bob_shoots(aaronAlive, charlieAlive);
            }
            if (charlieAlive) {
                Charlie_shoots(aaronAlive, bobAlive);
            }
        }

        if (aaronAlive) {aaronWins1++;}
        else if (bobAlive) {bobWins1++;}
        else if (charlieAlive) {charlieWins1++;}
    }

    //output of wins for each player for strategy 1
    cout << "Aaron won " << aaronWins1 << "/" << TOTAL_DUELS << " duels or "
         << (aaronWins1 * 100.0 / TOTAL_DUELS) << "%\n";
    cout << "Bob won " << bobWins1 << "/" << TOTAL_DUELS << " duels or "
         << (bobWins1 * 100.0 / TOTAL_DUELS) << "%\n";
    cout << "Charlie won " << charlieWins1 << "/" << TOTAL_DUELS << " duels or "
         << (charlieWins1 * 100.0 / TOTAL_DUELS) << "%\n\n";

    //strategy 2
    cout << "Ready to test strategy 2 (run " << TOTAL_DUELS << " times):\n";

    int aaronWins2 = 0, bobWins2 = 0, charlieWins2 = 0;

    for (int i = 0; i < TOTAL_DUELS; i++) {
        bool aaronAlive = true;
        bool bobAlive = true;
        bool charlieAlive = true;

        while (at_least_two_alive(aaronAlive, bobAlive, charlieAlive)) {
            if (aaronAlive) {
                Aaron_shoots2(bobAlive, charlieAlive);
            }
            if (bobAlive) {
                Bob_shoots(aaronAlive, charlieAlive);
            }
            if (charlieAlive) {
                Charlie_shoots(aaronAlive, bobAlive);
            }
        }

        if (aaronAlive) {aaronWins2++;}
        else if (bobAlive) {bobWins2++;}
        else if (charlieAlive) {charlieWins2++;}
    }

    //output of wins for each player for strategy 2
    cout << "Aaron won " << aaronWins2 << "/" << TOTAL_DUELS << " duels or "
         << (aaronWins2 * 100.0 / TOTAL_DUELS) << "%\n";
    cout << "Bob won " << bobWins2 << "/" << TOTAL_DUELS << " duels or "
         << (bobWins2 * 100.0 / TOTAL_DUELS) << "%\n";
    cout << "Charlie won " << charlieWins2 << "/" << TOTAL_DUELS << " duels or "
         << (charlieWins2 * 100.0 / TOTAL_DUELS) << "%\n\n";

    // Compare Strategies
    if (aaronWins2 > aaronWins1) {
        cout << "Strategy 2 is better than strategy 1.\n\n";
    } else {
        cout << "Strategy 1 is better than strategy 2.\n\n";
    }
}

    return 0;
}

//implementations of prototypes

//returns true when two players are still alive 
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    int count = 0;
    if (A_alive) count++;
    if (B_alive) count++;
    if (C_alive) count++;
    return (count >= 2);
}

//method for aaron's shot in strategy 1
void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    //produces value for whether aaron will hit or miss
    int shoot_target_result = rand() % 100;
    if (C_alive) {
        if (shoot_target_result < AARON_PROB) {
            C_alive = false;
        }
    } else if (B_alive) {
        if (shoot_target_result < AARON_PROB) {
            B_alive = false;
        }
    }
}

//method for bob's shot
void Bob_shoots(bool& A_alive, bool& C_alive) {
    int shoot_target_result = rand() % 100;
    if (C_alive) {
        if (shoot_target_result < BOB_PROB) {
            C_alive = false;
        }
    } else if (A_alive) {
        if (shoot_target_result < BOB_PROB) {
            A_alive = false;
        }
    }
}

//method for charlies shot
void Charlie_shoots(bool& A_alive, bool& B_alive) {
    // Charlie never misses
    if (B_alive) {
        B_alive = false;
    } else if (A_alive) {
        A_alive = false;
    }
}

//method for aaron's shot in strategy 2
void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    //intentionally miss on the first shot when bob and charlie are alive
    if (B_alive && C_alive) {
        return; 
    }
    //if one player is dead, then shoot regularly using previous method
    Aaron_shoots1(B_alive, C_alive);
}

//implementation of test drivers

void test_at_least_two_alive(void) {
    cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "\tCase passed ...\n";
}

void test_Aaron_shoots1(void) {
    cout << "Unit Testing 2: Function - Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    bool b, c;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    b = true; c = true;
    Aaron_shoots1(b, c);
    assert(true == b); // Aaron targets Charlie, so Bob must remain alive
    cout << "\t\tAaron is shooting at Charlie\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    b = false; c = true;
    Aaron_shoots1(b, c);
    assert(false == b);
    cout << "\t\tAaron is shooting at Charlie\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    b = true; c = false;
    Aaron_shoots1(b, c);
    assert(false == c);
    cout << "\t\tAaron is shooting at Bob\n";
}

void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function - Bob_shoots(Aaron_alive, Charlie_alive)\n";
    bool a, c;

    cout << "\tCase 1: Aaron alive, Charlie alive\n";
    a = true; c = true;
    Bob_shoots(a, c);
    assert(true == a); // Bob targets Charlie, so Aaron must remain alive
    cout << "\t\tBob is shooting at Charlie\n";

    cout << "\tCase 2: Aaron dead, Charlie alive\n";
    a = false; c = true;
    Bob_shoots(a, c);
    assert(false == a);
    cout << "\t\tBob is shooting at Charlie\n";

    cout << "\tCase 3: Aaron alive, Charlie dead\n";
    a = true; c = false;
    Bob_shoots(a, c);
    assert(false == c);
    cout << "\t\tBob is shooting at Aaron\n";
}

void test_Charlie_shoots(void) {
    cout << "Unit Testing 4: Function - Charlie_shoots(Aaron_alive, Bob_alive)\n";
    bool a, b;

    cout << "\tCase 1: Aaron alive, Bob alive\n";
    a = true; b = true;
    Charlie_shoots(a, b);
    assert(true == a && false == b); // Charlie always hits Bob
    cout << "\t\tCharlie is shooting at Bob\n";

    cout << "\tCase 2: Aaron dead, Bob alive\n";
    a = false; b = true;
    Charlie_shoots(a, b);
    assert(false == a && false == b);
    cout << "\t\tCharlie is shooting at Bob\n";

    cout << "\tCase 3: Aaron alive, Bob dead\n";
    a = true; b = false;
    Charlie_shoots(a, b);
    assert(false == a && false == b);
    cout << "\t\tCharlie is shooting at Aaron\n";
}

void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function - Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    bool b, c;
    cout << "\tCase 1: Bob alive, Charlie alive\n";
    b = true; c = true;
    Aaron_shoots2(b, c);
    assert(true == b && true == c); // Intentionally misses both
    cout << "\t\tAaron intentionally misses his first shot\n";
    cout << "\t\tBoth Bob and Charlie are alive.\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    b = false; c = true;
    Aaron_shoots2(b, c);
    assert(false == b);
    cout << "\t\tAaron is shooting at Charlie\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    b = true; c = false;
    Aaron_shoots2(b, c);
    assert(false == c);
    cout << "\t\tAaron is shooting at Bob\n";
}