#include <iostream>
#include <cctype>
#include <sstream>

#include "dyArr.h"

using namespace std;

bool presenceOfAccents(const string& word) {
    int accentCount = 0;
    for (char c : word) {
        if (isalpha(c) && isupper(c)) {
            accentCount++;
        }
    }
    return accentCount == 1;
}

bool checkInDictionary(Array* dictionary, const string& word) {
    string dictionaryWord, word1;
    int c = 0;
    for (int i = 0; i < dictionary->length; i++) {
        if (dictionary->data[i] == word) return true;
        for (char ch: dictionary->data[i]) dictionaryWord += tolower(ch);
        for (char ch : word) word1 += tolower(ch);
        if (word1 == dictionaryWord) c++;
    }
    if (c > 0) return false;
    return true;
}

int checkCorrect(Array* dictionary, const string& word) {
    if (!presenceOfAccents(word)) return 1;
    if (!checkInDictionary(dictionary, word)) return 1;
    return 0;
}


int main() {
    auto dictionary = createArray();
    int countWord, countMiss = 0;
    string word, line;
    cout << "Введите словарь количество слов в словаре: ";
    cin >> countWord;
    cin.ignore();
    cout << "Введите слова в словарь:" << endl;
    for (int i = 0; i < countWord; i++) {
        cin >> word;
        addToEnd(dictionary, word);
    }
    cin.ignore();
    cout << "Введите строчку текста, которую нужно проверить:" << endl;
    getline(cin, line);
    stringstream ss(line);
    while (ss >> word) {
        countMiss += checkCorrect(dictionary, word);
    }
    cout << countMiss << endl;
    return 0;
}