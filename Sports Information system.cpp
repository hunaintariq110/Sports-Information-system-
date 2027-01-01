
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cctype>
using namespace std;

struct Sport
{
    string name;
    string description;
    string players;
    string famousPlayer;
    string equipment;
};

vector<Sport> sports;

// Admin login details
const string ADMIN_USER = "admin";
const string ADMIN_PASS = "1234";

const string FILE_NAME = "sports.txt";

// Input function
string getLine(string message)
{
    string value;

    cout << message;
    getline(cin >> ws, value);

    return value;
}

// Function to load sports from file
void loadSports()
{
    ifstream file(FILE_NAME);

    if (file)
    {
        int total;
        file >> total;

        for (int i = 0; i < total; i++)
        {
            Sport s;

            file >> quoted(s.name)
                 >> quoted(s.description)
                 >> quoted(s.players)
                 >> quoted(s.famousPlayer)
                 >> quoted(s.equipment);

            if (file)
                sports.push_back(s);
        }

        file.close();
    }

    // Default sports if file is empty
    if (sports.empty())
    {
        sports.push_back({
            "Cricket",
            "A bat and ball game played between two teams.",
            "11 players per team",
            "Babar Azam",
            "Bat and Ball"
        });

        sports.push_back({
            "Football",
            "A game in which players try to score goals.",
            "11 players per team",
            "Lionel Messi",
            "Football"
        });

        sports.push_back({
            "Basketball",
            "A game played by scoring points in a basket.",
            "5 players per team on court",
            "Michael Jordan",
            "Basketball"
        });

        sports.push_back({
            "Hockey",
            "A team game played with sticks and a ball.",
            "11 players per team on field",
            "Sohail Abbas",
            "Hockey Stick"
        });

        sports.push_back({
            "Tennis",
            "A racket sport played in singles or doubles.",
            "1 or 2 players per side",
            "Roger Federer",
            "Tennis Racket"
        });

        sports.push_back({
            "Badminton",
            "A racket sport played with a shuttlecock.",
            "1 or 2 players per side",
            "Lee Chong Wei",
            "Racket and Shuttlecock"
        });
    }
}

// Function to save sports in file
void saveSports()
{
    ofstream file(FILE_NAME);

    if (!file)
    {
        cout << "\nError! Unable to save data.\n";
        return;
    }

    file << sports.size() << endl;

    for (const Sport &s : sports)
    {
        file << quoted(s.name) << " "
             << quoted(s.description) << " "
             << quoted(s.players) << " "
             << quoted(s.famousPlayer) << " "
             << quoted(s.equipment) << endl;
    }

    file.close();

    cout << "\nData saved successfully!\n";
}

// Welcome screen
void welcome()
{
    cout << "\n";
    cout << "****************************************\n";
    cout << "*                                      *\n";
    cout << "*            SPORTS WORLD              *\n";
    cout << "*                                      *\n";
    cout << "*     SMART SPORTS INFORMATION APP     *\n";
    cout << "*                                      *\n";
    cout << "****************************************\n";

    cout << "\n Welcome! Explore the World of Sports.\n";
}

// Display sports categories
void showSports()
{
    cout << "\n========== SPORTS CATEGORIES ==========\n";

    if (sports.empty())
    {
        cout << "No sports available!\n";
        return;
    }

    for (int i = 0; i < sports.size(); i++)
    {
        cout << i + 1 << ". "
             << sports[i].name << endl;
    }
}

// Display sport details
void sportDetails()
{
    showSports();

    if (sports.empty())
        return;

    int choice;

    cout << "\nSelect sport number: ";

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    if (choice >= 1 && choice <= sports.size())
    {
        Sport s = sports[choice - 1];

        cout << "\n========== SPORT DETAILS ==========\n";

        cout << "Sport Name: " << s.name << endl;
        cout << "Description: " << s.description << endl;
        cout << "Players: " << s.players << endl;
        cout << "Famous Player: " << s.famousPlayer << endl;
        cout << "Equipment: " << s.equipment << endl;
    }
    else
    {
        cout << "\nInvalid selection!\n";
    }
}

// Famous players
void famousPlayers()
{
    cout << "\n========== FAMOUS PLAYERS ==========\n";

    for (int i = 0; i < sports.size(); i++)
    {
        cout << i + 1 << ". "
             << sports[i].famousPlayer
             << " - " << sports[i].name << endl;
    }
}

// Search sport
void searchSport()
{
    string searchName;

    searchName = getLine("\nEnter sport name: ");

    for (char &c : searchName)
        c = tolower(static_cast<unsigned char>(c));

    bool found = false;

    for (const Sport &s : sports)
    {
        string temp = s.name;

        for (char &c : temp)
            c = tolower(static_cast<unsigned char>(c));

        if (temp == searchName)
        {
            cout << "\nSPORT FOUND!\n";

            cout << "Name: " << s.name << endl;
            cout << "Description: " << s.description << endl;
            cout << "Players: " << s.players << endl;
            cout << "Famous Player: " << s.famousPlayer << endl;
            cout << "Equipment: " << s.equipment << endl;

            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nSport not found!\n";
}

// Sports quiz
void sportsQuiz()
{
    string questions[5] =
    {
        "How many players are in a cricket team?",
        "Which sport uses a shuttlecock?",
        "How many players are on a basketball court per team?",
        "Which sport uses a goalpost and football?",
        "Which equipment is used in tennis?"
    };

    string options[5][3] =
    {
        {"A. 10", "B. 11", "C. 12"},
        {"A. Tennis", "B. Cricket", "C. Badminton"},
        {"A. 5", "B. 7", "C. 11"},
        {"A. Football", "B. Hockey", "C. Tennis"},
        {"A. Bat", "B. Racket", "C. Stick"}
    };

    char answers[5] = {'B', 'C', 'A', 'A', 'B'};

    int score = 0;
    char answer;

    cout << "\n========== SPORTS QUIZ ==========\n";

    for (int i = 0; i < 5; i++)
    {
        cout << "\nQ" << i + 1 << ". "
             << questions[i] << endl;

        for (int j = 0; j < 3; j++)
            cout << options[i][j] << endl;

        cout << "Your answer: ";
        cin >> answer;

        answer = toupper(answer);

        while (answer != 'A' &&
               answer != 'B' &&
               answer != 'C')
        {
            cout << "Enter A, B or C: ";
            cin >> answer;
            answer = toupper(answer);
        }

        if (answer == answers[i])
        {
            cout << "Correct answer!\n";
            score++;
        }
        else
        {
            cout << "Wrong answer!\n";
        }
    }

    cout << "\nYour final score: "
         << score << "/5\n";
}

// Sports facts
void sportsFacts()
{
    cout << "\n========== SPORTS FACTS ==========\n";

    cout << "1. Cricket has Test, ODI and T20 formats.\n";
    cout << "2. Football is played worldwide.\n";
    cout << "3. Basketball was invented in 1891.\n";
    cout << "4. Tennis has four Grand Slam tournaments.\n";
    cout << "5. Badminton uses a shuttlecock.\n";
    cout << "6. Hockey is played using a hockey stick.\n";
}

// About project
void aboutProject()
{
    cout << "\n========== ABOUT PROJECT ==========\n";

    cout << "Project: Sports World\n";
    cout << "Language: C++\n";
    cout << "Type: Console Based Application\n";
    cout << "Level: Medium\n";

    cout << "\nDeveloped for educational purposes.\n";
}

// Admin login
bool adminLogin()
{
    string username, password;

    cout << "\n========== ADMIN LOGIN ==========\n";

    username = getLine("Enter Username: ");
    password = getLine("Enter Password: ");

    if (username == ADMIN_USER &&
        password == ADMIN_PASS)
    {
        cout << "\nLogin Successful!\n";
        return true;
    }

    cout << "\nInvalid Username or Password!\n";
    return false;
}

// Add new sport
void addSport()
{
    Sport s;

    cout << "\n========== ADD NEW SPORT ==========\n";

    s.name = getLine("Enter Sport Name: ");

    if (s.name.empty())
    {
        cout << "Sport name cannot be empty!\n";
        return;
    }

    for (const Sport &old : sports)
    {
        string a = old.name;
        string b = s.name;

        for (char &c : a)
            c = tolower(static_cast<unsigned char>(c));

        for (char &c : b)
            c = tolower(static_cast<unsigned char>(c));

        if (a == b)
        {
            cout << "This sport already exists!\n";
            return;
        }
    }

    s.description = getLine("Enter Description: ");
    s.players = getLine("Enter Number of Players: ");
    s.famousPlayer = getLine("Enter Famous Player: ");
    s.equipment = getLine("Enter Equipment: ");

    sports.push_back(s);

    saveSports();

    cout << "\nNew Sport Added Successfully!\n";
}

// Delete sport
void deleteSport()
{
    cout << "\n========== DELETE SPORT ==========\n";

    showSports();

    if (sports.empty())
        return;

    int choice;

    cout << "\nEnter sport number to delete: ";

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    if (choice >= 1 && choice <= sports.size())
    {
        cout << sports[choice - 1].name
             << " deleted successfully!\n";

        sports.erase(sports.begin() + choice - 1);

        saveSports();
    }
    else
    {
        cout << "Invalid sport number!\n";
    }
}

// Admin panel
void adminPanel()
{
    if (!adminLogin())
        return;

    int choice;

    do
    {
        cout << "\n================================\n";
        cout << "          ADMIN PANEL\n";
        cout << "================================\n";

        cout << "1. View All Sports\n";
        cout << "2. Add New Sport\n";
        cout << "3. Delete Sport\n";
        cout << "4. Save Information\n";
        cout << "5. Logout\n";

        cout << "\nEnter Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                showSports();
                break;

            case 2:
                addSport();
                break;

            case 3:
                deleteSport();
                break;

            case 4:
                saveSports();
                break;

            case 5:
                cout << "\nAdmin Logged Out!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);
}

// Main function
int main()
{
    int choice;

    // Load saved data at startup
    loadSports();

    welcome();

    do
    {
        cout << "\n====================================\n";
        cout << "           SPORTS WORLD MENU\n";
        cout << "====================================\n";

        cout << "1. Sports Categories\n";
        cout << "2. Sports Information\n";
        cout << "3. Famous Players\n";
        cout << "4. Search a Sport\n";
        cout << "5. Sports Quiz\n";
        cout << "6. Interesting Sports Facts\n";
        cout << "7. Admin Login\n";
        cout << "8. About Project\n";
        cout << "9. Exit\n";

        cout << "====================================\n";

        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                showSports();
                break;

            case 2:
                sportDetails();
                break;

            case 3:
                famousPlayers();
                break;

            case 4:
                searchSport();
                break;

            case 5:
                sportsQuiz();
                break;

            case 6:
                sportsFacts();
                break;

            case 7:
                adminPanel();
                break;

            case 8:
                aboutProject();
                break;

            case 9:
                cout << "\nThank you for using SPORTS WORLD!\n";
                cout << "Keep Playing, Keep Learning!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 9);

    return 0;
}
