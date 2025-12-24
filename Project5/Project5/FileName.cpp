#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void setConsoleColor(const string& color) {
    if (color == "blue") {
        system("color 01");
    }
    else if (color == "green") {
        system("color 02");
    }
    else if (color == "yellow") {
        system("color 06");
    }
    else {
        system("color 07");
    }
}


void saveSettings(const string& constellation, const string& color) {
    ofstream fout("settings.txt");
    fout << constellation << "\n" << color;
    fout.close();
}

int main() {
    setlocale(0, "");

    string constellation;
    string color;

    ifstream fin("settings.txt");

    if (fin.is_open()) {

        getline(fin, constellation);
        getline(fin, color);
        fin.close();

        setConsoleColor(color);

        cout << "Сохраненные настройки:\n";
        cout << "Любимое созвездие: " << constellation << endl;
        cout << "Цвет текста: " << color << endl;

        char choice;
        cout << "\nХотите изменить настройки? (y/n): ";
        cin >> choice;
        cin.ignore();

        if (choice == 'y' || choice == 'Y') {
            cout << "Введите новое любимое созвездие: ";
            getline(cin, constellation);

            cout << "Введите цвет текста (blue, green, yellow): ";
            cin >> color;

            saveSettings(constellation, color);
            setConsoleColor(color);

            cout << "Настройки обновлены!\n";
        }
    }
    else {

        cout << "Введите любимое созвездие: ";
        getline(cin, constellation);

        cout << "Введите цвет текста (blue, green, yellow): ";
        cin >> color;

        saveSettings(constellation, color);
        setConsoleColor(color);

        cout << "Настройки сохранены!\n";
    }

    cout << "\nИтог:\n";
    cout << "Любимое созвездие: " << constellation << endl;
    cout << "Цвет текста: " << color << endl;

    return 0;
}
