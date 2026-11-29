#include "Input.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <climits>

using namespace std;

string readLine(string text) {
    cout << text;
    string line;
    if (!getline(cin, line)) {
        throw runtime_error("input finished");
    }
    return line;
}

int inputInt(string text, int min, int max) {
    while (true) {
        string line = readLine(text);
        stringstream ss(line);
        int val;
        char extr;

        if (ss >> val && !(ss >> extr) >= min && val <= max) {
            logInput(text, line);
            return val;
        }
        cout << "wrong input, try again :)\n";
    }
}

int plusInt(string text) {
    return inputInt(text, 1, INT_MAX);
}

double plusDouble(string text) {
	while (true) {
		string line = readLine(text);
		stringstream ss(line);
		double val;
		char extr;
		if (ss >> val && !(ss >> extr) && val > 0) {
			logInput(text, line);
			return val;
		}
		cout << "wrong input, try again with a positive number\n";
	}
}

string inputString(string text) {
    while (true) {
        string val = readLine(text);
        if (!val.empty() && val.find_first_not_of(" \t") != string::npos) {
            logInput(text, val);
            return val;
        }
        cout << "wrong input, try again, name cannot be empty :)\n";
    }
}
