#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;


const int EXAM_ACCESS = 1 << 0;
const int FORUM_POST = 1 << 1;
const int CERTIFICATE = 1 << 2;


bool is_strong_password(long long pass) {
    if (pass <= 1) return false;

    set<int> s;
    long long x = pass;


    for (int j = 2; j * j <= x; j++) {
        while (x % j == 0) {
            s.insert(j);
            x /= j;
        }
    }
    if (x > 1) {
        s.insert(x);
    }


    return (s.size() == 2);
}



int main() {

    int status = EXAM_ACCESS | FORUM_POST | CERTIFICATE;

    vector<int> scores = { 90, 45, 75, 85, 60 };

    while (true) {
        cout << "\n Anti-Cheat & Data Analytics System \n";
        cout << "1. Test Password Strength\n";
        cout << "2. Try to Enter the Exam\n";
        cout << "3. Report Cheating (Restrict Exam Access)\n";
        cout << "4. Search for a Student Score\n";
        cout << "5. Exit Program\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        switch (choice) {
        case 1:
            cout << "Enter your password (numbers only): ";
            long long pass;
            cin >> pass;
            if (is_strong_password(pass)) {
                cout << "[Success] Strong secure password accepted!\n";
            }
            else {
                cout << "[Failed] Weak password! Must have exactly 2 prime factors.\n";

            }
            break;

        case 2:
            if ((status & EXAM_ACCESS) != 0) {
                cout << "[Access Granted] Welcome to the exam screen.\n";
            }
            else {
                cout << "[Access Denied] You are blocked from entering the exam due to cheating!\n";
            }
            break;

        case 3:

            status = status & ~EXAM_ACCESS;
            cout << "[Restricted] Flagged for cheating. Exam access has been revoked.\n";

            break;

        case 4:
            cout << "Enter the score to search for: ";
            int target;
            cin >> target;

            sort(scores.begin(), scores.end());

            if (binary_search(scores.begin(), scores.end(), target)) {
                cout << "[Found] Yes, this score exists in our records.\n";
            }
            else {
                cout << "[Not Found] No student achieved this score.\n";
            }
            break;
        case 5:
            cout << "Exiting system. Goodbye!\n";
            return 0;

        default:
            cout << "Invalid choice! Please try again.\n";

        }

    }
    return 0;

}