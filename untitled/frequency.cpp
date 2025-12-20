#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

int main() {
    string inputLine;
    vector<string> words;

    vector<string> uniqueWords;
    vector<int> counts;

    cout << "Enter a sentence: ";

    try {
        getline(cin, inputLine);

        if (inputLine.empty()) {
            throw runtime_error("Input string is empty. Please enter text.");
        }

        stringstream ss(inputLine);
        string tempWord;

        while (ss >> tempWord) {
            words.push_back(tempWord);
        }

        if (words.empty()) {
            throw runtime_error("Input contained only whitespace.");
        }

        sort(words.begin(), words.end());

        vector<string>::iterator it = words.begin();

        string currentWord = *it;
        int currentCount = 0;

        for (; it != words.end(); ++it) {
            if (*it == currentWord) {
                currentCount++;
            } else {
                uniqueWords.push_back(currentWord);
                counts.push_back(currentCount);

                currentWord = *it;
                currentCount = 1;
            }
        }

        uniqueWords.push_back(currentWord);
        counts.push_back(currentCount);

        cout << "\nWord Frequencies (Sorted):" << endl;
        cout << "--------------------------" << endl;

        for (size_t i = 0; i < uniqueWords.size(); ++i) {
            cout << uniqueWords[i] << ": " << counts[i] << endl;
        }

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
