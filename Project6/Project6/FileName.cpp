#include <iostream>
#include <string>
#include <sstream> 
#include <cctype>  

using namespace std;

class StringAnalyzer {
private:
    string str;

public:

    StringAnalyzer() : str("") {}

    StringAnalyzer(string s) : str(s) {}

    void setString(string s) {
        str = s;
    }

    int countVowels() {
        int count = 0;

        string vowels = "aeiouAEIOU";

        for (char c : str) {
            if (vowels.find(c) != string::npos) {
                count++;
            }
        }
        return count;
    }

    int countConsonants() {
        int count = 0;
        string vowels = "aeiouAEIOU";

        for (char c : str) {
            if (isalpha(static_cast<unsigned char>(c))) {
                if (vowels.find(c) == string::npos) {
                    count++;
                }
            }
        }
        return count;
    }

    int countWords() {
        if (str.empty()) return 0;

        stringstream ss(str);
        string word;
        int count = 0;

        while (ss >> word) {
            count++;
        }
        return count;
    }

    string getString() {
        return str;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    StringAnalyzer analyzer;
    analyzer.setString("Hello my name is German");

    cout << "--- Анализ строки 1 ---" << endl;
    cout << "Строка: " << analyzer.getString() << endl;
    cout << "Гласных: " << analyzer.countVowels() << endl;
    cout << "Согласных: " << analyzer.countConsonants() << endl;
    cout << "Слов: " << analyzer.countWords() << endl;

    cout << endl;

    return 0;
}
