#include <iostream>
#include <stdexcept>
using namespace std;

// ‘ункци€ вычислени€ средней скорости: v = s / t
double averageSpeed(double distance, double time) {
    if (time == 0.0) {
        throw invalid_argument("¬рем€ не может быть равно 0 (деление на ноль).");
    }
    return distance / time;
}

int main() {
    setlocale(LC_ALL, "RUS");

    double distance, time;
    cout << "¬ведите общее рассто€ние (например, км): ";
    cin >> distance;
    cout << "¬ведите общее врем€ (например, ч): ";
    cin >> time;
    if (distance < 0 || time < 0)
    {
        cout << "ќшибка!" << endl;
    }
    else {
        double speed = averageSpeed(distance, time);
        cout << "—редн€€ скорость: " << speed << endl;
    }


    return 0;
}
