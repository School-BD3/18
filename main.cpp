#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

double normalCDF(double x)
{
    return 0.5 * (1.0 + erf(x / sqrt(2.0)));
}

double getPositiveNumber(const string& message)
{
    double value;

    while (true)
    {
        cout << message;

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (value <= 0)
        {
            cout << "Value must be greater than 0.\n";
            continue;
        }

        return value;
    }
}

int getPositiveInteger(const string& message)
{
    int value;

    while (true)
    {
        cout << message;

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (value <= 0 || value > 100)
        {
            cout << "Value must be between 1 and 100.\n";
            continue;
        }

        return value;
    }
}

int main()
{
    cout << fixed << setprecision(6);

    double sigma = getPositiveNumber("Enter standard deviation: ");

    int count = getPositiveInteger("Enter number of absolute error values: ");

    cout << "\n--- Results ---\n";

    for (int i = 0; i < count; i++)
    {
        double a = getPositiveNumber("\nEnter absolute error value: ");

        double z = a / sigma;

        double probability = 2.0 * normalCDF(z) - 1.0;

        if (probability < 0.0)
        {
            probability = 0.0;
        }

        if (probability > 1.0)
        {
            probability = 1.0;
        }

        cout << "P(|X| <= " << a << ") = " << probability << endl;
    }

    return 0;
}