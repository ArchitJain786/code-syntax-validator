#include <iostream>
#include <stack>
#include <windows.h> // for colors
using namespace std;

// Color function
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Clear screen
void clearScreen() {
    system("cls");
}

// Check balance
bool isBalanced(string s) {
    stack<char> st;

    for (char ch : s) {
        if (ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
        } else {
            if (st.empty()) return false;

            char top = st.top();
            st.pop();

            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '['))
                return false;
        }
    }
    return st.empty();
}

// Simulation
void simulate(string s) {
    stack<char> st;

    setColor(11);
    cout << "\n--- Step-by-Step Simulation ---\n";

    for (char ch : s) {
        cout << "\nReading: " << ch << endl;

        if (ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
            cout << "Action: PUSH " << ch << endl;
        } else {
            if (st.empty()) {
                setColor(12);
                cout << "Error: Stack Empty\n";
                return;
            }

            char top = st.top();
            st.pop();
            cout << "Action: POP " << top << endl;
        }

        cout << "Stack Size: " << st.size() << endl;
    }

    if (st.empty()) {
        setColor(10);
        cout << "\nBalanced [OK]\n";
    } else {
        setColor(12);
        cout << "\nNot Balanced [ERROR]\n";
    }
}

// UI Menu
void menu() {
    setColor(14);
    cout << "\n====================================\n";
    cout << "     CODE SYNTAX VALIDATOR (C++)\n";
    cout << "====================================\n";

    setColor(11);
    cout << "1. Check Expression\n";
    cout << "2. Step-by-Step Simulation\n";
    cout << "3. Exit\n";

    cout << "====================================\n";
    setColor(7);
    cout << "Enter choice: ";
}

int main() {
    int choice;
    string input;

    while (true) {
        clearScreen();
        menu();
        cin >> choice;

        if (choice == 1) {
            cout << "\nEnter Expression: ";
            cin >> input;

            if (isBalanced(input)) {
                setColor(10);
                cout << "\nBalanced Expression [OK]\n";
            } else {
                setColor(12);
                cout << "\nNot Balanced [ERROR]\n";
            }

            system("pause");
        }
        else if (choice == 2) {
            cout << "\nEnter Expression: ";
            cin >> input;
            simulate(input);
            system("pause");
        }
        else if (choice == 3) {
            break;
        }
        else {
            setColor(12);
            cout << "\nInvalid Choice!\n";
            system("pause");
        }
    }

    return 0;
}