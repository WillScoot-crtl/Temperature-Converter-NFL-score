#include <iostream>
using namespace std;

void printCombinations(int score){
    cout << "Possible combinations of scoring plays if a team's sore is " << score;

    int count = 0;
    // td8=TD+2pt(8), td7=TD+FG(7), td6=TD(6), fg=FG(3), safety=2
    for (int td8 = 0; td8 * 8 <= score; td8++) {
        for (int td7 = 0; td8*8 + td7*7 <= score; td7++) {
            for (int td6 = 0; td8*8 + td7*7 + td6*6 <= score; td6++) {
                for (int fg = 0; td8*8 + td7*7 + td6 * 6 + fg * 3 <= score; fg++) {
                    int remaining = score - td8*8 - td7*7 - td6*6 - fg*3;
                    if (remaining % 2 == 0) {
                        int safety = remaining / 2;
                        cout << td8 << " TD + 2pt, "
                             << td7 << " TD + FG, "
                             << td6 << " TD, "
                             << fg << " 3pt FG, "
                             << safety << " Safety" << endl;
                        count++;
                        }
                    }
                }
            }
        }
        if (count == 0) cout << "NO connections possible." << endl;
    }

    int main() {
        int score;
        cout << "Enter 0 or 1 to STOP" << endl;

        while (true) {
            cout << "Enter the NFL score: ";
            cin >> score;

            if (score <= 1) {
                cout << "GOodyBye!" << endl;
                break;
            }
            printCombinations(score);
        }
        return 0;
    }
