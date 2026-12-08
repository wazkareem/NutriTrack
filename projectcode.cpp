// project final

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

const int DAYS = 7;

// asking for a number and checking if the input is valid
double readNumber(string prompt, double low, double high, bool whole)
{
    double value = 0;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            if (value >= low && value <= high)
            {
                if (!whole || value == static_cast<int>(value))
                {
                    // reject extra non space characters on the same line.
                    string rest = "";
                    getline(cin, rest);
                    bool valid = true;
                    for (int i = 0; i < static_cast<int>(rest.length()); i++)
                        if (rest[i] != ' ' && rest[i] != '\t' && rest[i] != '\r')
                            valid = false;
                    if (valid)
                        return value;
                }
                else
                    cin.ignore(10000, '\n');
            }
            else
                cin.ignore(10000, '\n');
        }
        else
        {
            if (cin.eof())
                return -1;
            cin.clear();
            cin.ignore(10000, '\n');
        }
        if (cin.eof())
            return -1;
        cout << "Invalid input. Try again.\n";
    }
}

double calculateTDEE(double weight, double height, int age, int sex, int activity)
{
    double bmr = 10 * (weight / 2.20462) + 6.25 * (height * 2.54) - 5 * age;
    double factor = 1.2;
    if (sex == 1)
        bmr += 5;
    else
        bmr -= 161;
    if (activity == 2)
        factor = 1.55;
    else if (activity == 3)
        factor = 1.725;
    else if (activity == 4)
        factor = 1.9;
    return bmr * factor;
}

bool getProfile(double &weight, double &height, int &age, int &sex, int &activity)
{
    weight = readNumber("Weight in pounds (80-500): ", 80, 500, false);
    height = readNumber("Height in inches (48-90): ", 48, 90, false);
    age = static_cast<int>(readNumber("Age (18-100): ", 18, 100, true));
    sex = static_cast<int>(readNumber("BMR equation: 1. Male  2. Female: ", 1, 2, true));
    cout << "1. Sedentary  2. Moderate  3. Active  4. Athlete\n";
    activity = static_cast<int>(readNumber("Activity: ", 1, 4, true));
    return weight > 0 && height > 0 && age > 0 && sex > 0 && activity > 0;
}

bool loadData(double &weight, double &height, int &age, int &sex,
              int &activity, double intake[][2], int &logged)
{
    ifstream inFile;
    inFile.open("nutrition.txt");
    if (!inFile.is_open())
        return false;
    bool valid = true;
    if (!(inFile >> weight >> height >> age >> sex >> activity >> logged))
        valid = false;
    if (!(weight >= 80 && weight <= 500 && height >= 48 && height <= 90 &&
          age >= 18 && age <= 100 && sex >= 1 && sex <= 2 &&
          activity >= 1 && activity <= 4 && logged >= 0 && logged <= DAYS))
        valid = false;
    if (valid)
    {
        for (int i = 0; i < logged && valid; i++)
        {
            if (!(inFile >> intake[i][0] >> intake[i][1]))
                valid = false;
            if (!(intake[i][0] >= 0 && intake[i][0] <= 20000 &&
                  intake[i][1] >= 0 && intake[i][1] <= 1000))
                valid = false;
        }
        string extra = "";
        if (valid && inFile >> extra)
            valid = false;
        if (inFile.bad())
            valid = false;
    }
    inFile.clear();
    inFile.close();
    if (inFile.fail())
        valid = false;
    if (!valid)
        cout << "Invalid saved file. Starting a new profile.\n";
    return valid;
}

bool saveData(double weight, double height, int age, int sex,
              int activity, double intake[][2], int logged)
{
    ofstream outFile;
    outFile.open("nutrition.txt");
    if (!outFile.is_open())
        return false;
    outFile << setprecision(15) << weight << ' ' << height << ' ' << age << ' '
            << sex << ' ' << activity << ' ' << logged << '\n';
    for (int i = 0; i < logged; i++)
        outFile << intake[i][0] << ' ' << intake[i][1] << '\n';
    outFile.close();
    return !outFile.fail();
}

void displayReport(string days[], double intake[][2], int logged, double tdee, double goal)
{
    double calories = 0, protein = 0;
    int met = 0;
    cout << "\nWEEKLY REPORT\n";
    cout << left << setw(12) << "Day" << setw(12) << "Calories" << setw(12) << "Protein(g)" << "Status\n";
    for (int i = 0; i < logged; i++)
    {
        calories += intake[i][0];
        protein += intake[i][1];
        cout << setw(12) << days[i] << setw(12) << intake[i][0] << setw(12) << intake[i][1];
        if (intake[i][1] >= goal)
        {
            cout << "GREEN\n";
            met++;
        }
        else
            cout << "RED\n";
    }
    cout << "Days logged: " << logged << "/7\n";
    cout << "Total calories: " << calories << "\nWeekly maintenance: " << tdee * DAYS << '\n';
    cout << "Total protein: " << protein << " g\nProtein goal met: " << met << '/' << logged << " days\n";
    if (logged > 0)
        cout << "Average protein: " << protein / logged << " g\nMaintenance for logged days: " << tdee * logged << '\n';
    if (logged == DAYS)
    {
        double difference = calories - tdee * DAYS;
        cout << "Calorie difference: " << difference << '\n';
        if (difference > 0)
            cout << "RED: Above maintenance.\n";
        else if (difference < -2000)
            cout << "RED: Below selected weekly target.\n";
        else
            cout << "GREEN: Within selected weekly target.\n";
    }
    else
        cout << "Weekly status pending until seven days are logged.\n";
}

int main()
{
    double weight = 0, height = 0, intake[DAYS][2] = {{0}};
    int age = 0, sex = 0, activity = 0, logged = 0, choice = 0;
    string days[DAYS] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    cout << "NUTRITRACK\n" << fixed << setprecision(1);
    if (!loadData(weight, height, age, sex, activity, intake, logged))
    {
        logged = 0;
        if (!getProfile(weight, height, age, sex, activity))
            return 1;
    }
    double tdee = calculateTDEE(weight, height, age, sex, activity);
    double goal = weight * 0.7;
    cout << "Estimated daily maintenance: " << tdee << "\nWeekly maintenance: " << tdee * DAYS
         << "\nDaily protein goal: " << goal << " g\n";
    while (choice != 5)
    {
        cout << "\n1. Log next day\n2. Edit logged day\n3. View report\n4. Start new week\n5. Save and exit\n";
        choice = static_cast<int>(readNumber("Choice: ", 1, 5, true));
        if (choice == -1)
            return 0;
        if (choice == 1 || choice == 2)
        {
            int day = logged;
            if (choice == 1 && logged == DAYS)
                cout << "Week is full. Edit a day or start a new week.\n";
            else if (choice == 2 && logged == 0)
                cout << "No days to edit.\n";
            else
            {
                if (choice == 2)
                    day = static_cast<int>(readNumber("Day number (Monday = 1): ", 1, logged, true)) - 1;
                if (day < 0)
                    return 0;
                cout << days[day] << '\n';
                double calories = readNumber("Calories (0-20000): ", 0, 20000, false);
                double protein = readNumber("Protein grams (0-1000): ", 0, 1000, false);
                if (calories < 0 || protein < 0)
                    return 0;
                intake[day][0] = calories;
                intake[day][1] = protein;
                if (choice == 1)
                    logged++;
                if (protein >= goal)
                    cout << "GREEN: protein goal met.\n";
                else
                    cout << "RED: Below protein goal.\n";
            }
        }
        else if (choice == 3)
            displayReport(days, intake, logged, tdee, goal);
        else if (choice == 4)
        {
            if (readNumber("Replace current week? (1 = yes, 2 = no): ", 1, 2, true) == 1)
                logged = 0;
        }
        if (!saveData(weight, height, age, sex, activity, intake, logged))
            cout << "Error: nutrition.txt could not be saved.\n";
        else if (choice == 5)
            cout << "Saved. Goodbye!\n";
    }
    return 0;
}
