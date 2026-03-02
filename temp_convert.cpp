#include <iostream>
#include <limits>
using namespace std;

// converting functions 
float celsius_to_fahrenheit(float c) { return (9.0f/5.0f) * c + 32; }
float fahrenheit_to_celsius(float f) { return (5.0f/9.0f) * (f - 32); }
float celsius_to_kelvin(float c)     { return c + 273.15f; }
float kelvin_to_celsius(float k)     { return k - 273.15f; }
float fahrenheit_to_kelvin(float f)  { return celsius_to_kelvin(fahrenheit_to_celsius(f)); }
float kelvin_to_fahrenheit(float k)  { return celsius_to_fahrenheit(kelvin_to_celsius(k)); }



// categorization
void categorize_temperature(float celsius) {
    if (celsius < 0) cout << "Category: Freezing | Advisory: Stay inside and bundle up!" << endl;
    else if (celsius < 10) cout << "Category: cold | advisory: wear a jacket." << endl;
    else if (celsius < 25) cout << "Category: comfortable | Advisory: Enjoy the weather!" << endl;
    else if (celsius <= 35) cout << "Category: Hot | Advisory: stay hydrated." << endl;
    else cout << "Category: extreme heat | Advisory: stay indoors and avoid sun." << endl;
}

// --- Get scale choice from user ---
char getScale(const string& prompt) {
    char scale;
    while (true) {
        cout << prompt << " (F/C/K): ";
        cin >> scale;
        scale = toupper(scale);
        if (scale == 'F' || scale == 'C' || scale == 'K') return scale;
        cout << "Invalid choice. Please enter F, C, or K." << endl;
    }
}

int main() {
    float temp;
    char fromScale, toScale;

    while (true) {
        // Get input scale
        fromScale = getScale("Enter the scale of your temperature");

        // Get temperature value
        cout << "Enter the temperature value: ";
        while (!(cin >> temp)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // Validate Kelvin can't be negative
        if (fromScale == 'K' && temp < 0) {
            cout << "Error: Kelvin cannot be negative. Please try again." << endl;
            continue;
        }

        // Get target scale
        toScale = getScale("Enter the target scale");

        // Can't convert to same scale
        if (fromScale == toScale) {
            cout << "Error: Input and target scales are the same." << endl;
            continue;
        }

        // --- Perform conversion ---
        float result;
        if      (fromScale == 'C' && toScale == 'F') result = celsius_to_fahrenheit(temp);
        else if (fromScale == 'F' && toScale == 'C') result = fahrenheit_to_celsius(temp);
        else if (fromScale == 'C' && toScale == 'K') result = celsius_to_kelvin(temp);
        else if (fromScale == 'K' && toScale == 'C') result = kelvin_to_celsius(temp);
        else if (fromScale == 'F' && toScale == 'K') result = fahrenheit_to_kelvin(temp);
        else                                          result = kelvin_to_fahrenheit(temp);

        // --- Output ---
        cout << "\n" << temp << " " << fromScale << " = " << result << " " << toScale << endl;

        // Convert to Celsius for categorization
        float celsius;
        if      (toScale == 'C') celsius = result;
        else if (toScale == 'F') celsius = fahrenheit_to_celsius(result);
        else                     celsius = kelvin_to_celsius(result);

        categorize_temperature(celsius);

        // Ask to go again
        char again;
        cout << "\nConvert another temperature? (Y/N): ";
        cin >> again;
        if (toupper(again) != 'Y') break;
    }

    return 0;
}

