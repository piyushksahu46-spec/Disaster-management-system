
#include <iostream>
#include <fstream>
using namespace std;

// Base Class
class Disaster
{
protected:
    char name[30];
    char severity[20];

public:
    Disaster(const char n[])
    {
        int i = 0;
        while (n[i] != '\0')
        {
            name[i] = n[i];
            i++;
        }
        name[i] = '\0';
    }

    void setSeverity(const char s[])
    {
        int i = 0;
        while (s[i] != '\0')
        {
            severity[i] = s[i];
            i++;
        }
        severity[i] = '\0';
    }

    virtual void warning() = 0;

    virtual ~Disaster() {}
};

// Dashboard Function
void showDashboard(double intensity, const char unit[],
                   const char disaster[], const char risk[])
{
    cout << "\n====================================\n";
    cout << "       DISASTER WARNING DASHBOARD\n";
    cout << "====================================\n";
    cout << "Disaster Type : " << disaster << endl;
    cout << "Intensity     : " << intensity << " " << unit << endl;
    cout << "Risk Level    : " << risk << endl;
    cout << "Alert Status  : ACTIVE\n";
    cout << "====================================\n";
}

// Save Warning History
void saveHistory(const char name[], double intensity,
                 const char unit[], const char severity[])
{
    ofstream file("warning_history.txt", ios::app);

    if (file.is_open())
    {
        file << "\n----------------------------------------\n";
        file << "Warning Record: Saved Successfully" << endl;
        file << "Disaster: " << name << endl;
        file << "Intensity: " << intensity << " " << unit << endl;
        file << "Risk Level: " << severity << endl;
        file << "----------------------------------------\n";

        file.close();
        cout << "\nWarning history saved successfully!\n";
    }
    else
    {
        cout << "\nUnable to save warning history.\n";
    }
}

// View Warning History
void viewHistory()
{
    ifstream file("warning_history.txt");
    char line[200];

    cout << "\n========== WARNING HISTORY ==========\n";

    if (file.is_open())
    {
        while (file.getline(line, 200))
        {
            cout << line << endl;
        }

        file.close();
    }
    else
    {
        cout << "No warning history found.\n";
    }

    cout << "=====================================\n";
}

// Input Validation Function
double getInput(const char message[])
{
    double value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (!cin.fail() && value >= 0)
        {
            cin.ignore(1000, '\n');
            return value;
        }

        cout << "Invalid input! Enter a valid positive number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Cyclone Class
class Cyclone : public Disaster
{
public:
    Cyclone() : Disaster("Cyclone") {}

    void warning() override
    {
        double speed = getInput("Enter wind speed (km/h): ");

        if (speed < 61)
            setSeverity("Low");
        else if (speed < 91)
            setSeverity("Moderate");
        else if (speed < 121)
            setSeverity("High");
        else
            setSeverity("Critical");

        showDashboard(speed, "km/h", name, severity);

        cout << "\nSAFETY INSTRUCTIONS:\n";
        cout << "1. Stay indoors.\n";
        cout << "2. Keep emergency supplies ready.\n";
        cout << "3. Follow official weather updates.\n";

        saveHistory(name, speed, "km/h", severity);
    }
};

// Flood Class
class Flood : public Disaster
{
public:
    Flood() : Disaster("Flood") {}

    void warning() override
    {
        double depth = getInput("Enter water depth (metres): ");

        if (depth < 0.3)
            setSeverity("Low");
        else if (depth < 0.6)
            setSeverity("Moderate");
        else if (depth < 1.0)
            setSeverity("High");
        else
            setSeverity("Critical");

        showDashboard(depth, "metres", name, severity);

        cout << "\nSAFETY INSTRUCTIONS:\n";
        cout << "1. Move to higher ground.\n";
        cout << "2. Avoid walking through floodwater.\n";
        cout << "3. Switch off electricity if safe.\n";

        saveHistory(name, depth, "metres", severity);
    }
};

// Earthquake Class
class Earthquake : public Disaster
{
public:
    Earthquake() : Disaster("Earthquake") {}

    void warning() override
    {
        double magnitude = getInput("Enter earthquake magnitude: ");

        if (magnitude < 3.0)
            setSeverity("Low");
        else if (magnitude < 5.0)
            setSeverity("Moderate");
        else if (magnitude < 6.0)
            setSeverity("High");
        else
            setSeverity("Critical");

        showDashboard(magnitude, "Magnitude", name, severity);

        cout << "\nSAFETY INSTRUCTIONS:\n";
        cout << "1. Drop, Cover and Hold On.\n";
        cout << "2. Stay away from windows.\n";
        cout << "3. Move to an open area after shaking stops.\n";

        saveHistory(name, magnitude, "Magnitude", severity);
    }
};

// Main Function
int main()
{
    Cyclone c;
    Flood f;
    Earthquake e;

    Disaster* selected = NULL;
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "     DISASTER WARNING SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Cyclone Warning\n";
        cout << "2. Flood Warning\n";
        cout << "3. Earthquake Warning\n";
        cout << "4. Exit\n";
        cout << "5. View Warning History\n";
        cout << "====================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        cin.ignore(1000, '\n');

        switch (choice)
        {
        case 1:
            selected = &c;
            break;

        case 2:
            selected = &f;
            break;

        case 3:
            selected = &e;
            break;

        case 4:
            cout << "\nThank you for using the system!\n";
            break;

        case 5:
            viewHistory();
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

        if (selected != NULL && choice >= 1 && choice <= 3)
        {
            selected->warning();
        }

        selected = NULL;

    } while (choice != 4);

    return 0;
}

