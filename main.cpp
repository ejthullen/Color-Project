#include <iostream>
#include <string>
using namespace std;

int main() {
    int redOne;
    int greenOne;
    int blueOne;
    int redTwo;
    int greenTwo;
    int blueTwo;

    do {
    cout << "please enter the rgb values for your first color seperated by spaces. ex: 112 234 121: ";
    cin >> redOne;
    cin >> greenOne;
    cin >> blueOne;
    } while (redOne > 255 || redOne < 0 || greenOne > 255 || greenOne < 0 || blueOne > 255 || blueOne < 0);

    do {
    cout << "now please enter the rgb values for your second color in the same format: ";
    cin >> redTwo;
    cin >> greenTwo;
    cin >> blueTwo;
    } while (redTwo > 255 || redTwo < 0 || greenTwo > 255 || greenTwo < 0 || blueTwo > 255 || blueTwo < 0);

    if (abs(redOne - redTwo) < 25 && abs(greenOne - greenTwo) < 25 && abs(blueOne - blueTwo) < 25) {
        cout << "These two colors are too similar to be easily distinguished";
    } else {
        cout << "these two colors are easily distinguishable";
    }


}
