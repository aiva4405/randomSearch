#include <iostream>
#include <random>
#include <cmath>
using namespace std;

int genRandNumber();
int genRandNumber(int);
int genRandNumber(int,int);
int randomSearch(const int&, const int&);
int randomSearchDisplay(const int&, const int&);
void randomSearchUntilFirstTry(const int&, const int&);

int main() {
    const int START = 1000;
    const int END = 600;

    randomSearchDisplay(START,END);
    randomSearchUntilFirstTry(START,END);
    return 0;
}

// Generates a random integer
int genRandNumber() {
    random_device random;
    int num = static_cast<int>(random());
    num = abs(num); // Negative numbers makes the calculation balloon to infinity
    return num;
}

// Generates a random positive integer from 0 to a(inclusive)
int genRandNumber(const int a){
    return genRandNumber() % (a + 1);
}

// Generates a random number from a to b(inclusive)
int genRandNumber(const int a, const int b){
    return genRandNumber(b-a) + a;
}

int randomSearch(const int& startValue, const int& endValue) {
    int curr = startValue;
    const int diff = startValue - endValue;

    int numTries = 0;
    while(curr != endValue){
        if(curr < endValue){
            curr += genRandNumber(1,diff);
        }
        else    {
            curr -= genRandNumber(1,diff);
        }
        numTries++;
    }
    return numTries;
}

int randomSearchDisplay(const int& startValue, const int& endValue) {
    int curr = startValue;
    const int diff = startValue - endValue;

    int numTries = 0;
    while(curr != endValue){
        if(curr < endValue){
            curr += genRandNumber(1,diff);
        }
        else    {
            curr -= genRandNumber(1,diff);
        }
        numTries++;
        cout << "Try " << numTries << ": " << curr << endl; //Uncomment to see individual tries
    }
    cout << "Found number in " << numTries << " tries" << endl; // Uncomment to see total tries in each attempt
    return numTries;
}

void randomSearchUntilFirstTry(const int& start, const int& end) {
    int bestTriesAmt = 0;
    int worstTriesAmt = 0;
    int numAttempts = 0;
    bool isFirstTry = true;
    do{
        int numTries = randomSearch(start, end);

        if(numTries < bestTriesAmt){
            bestTriesAmt = numTries;
        }
        else if(isFirstTry){
            bestTriesAmt = numTries;
            isFirstTry = false;
        }

        if (numTries > worstTriesAmt) {
            worstTriesAmt = numTries;
        }
        numAttempts++;
    }
    while(bestTriesAmt > 1);
    cout << "Reached 1 try in " << numAttempts << " attempts" << endl;
    cout << "Most tries to find: " << worstTriesAmt << endl;
}