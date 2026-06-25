#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;

struct playerchar
{
    char name[50];
    int health;
    int power;
    int defense;
};

void saveToFile(playerchar p[], int num)
{
    ofstream file("battle.txt");

    if(file.is_open())
    {
        file << "=====================================================================\n";
        file << setw(20) << left << "Warrior Name"
             << setw(15) << left << "| Health"
             << setw(15) << left << "| Attack"
             << setw(15) << left << "| Defense" << endl;
        file << "=====================================================================\n";

        for(int i = 0; i < num; i++)
        {
            file << setw(20) << left << p[i].name
                 << "| " << setw(13) << left << p[i].health
                 << "| " << setw(13) << left << p[i].power
                 << "| " << setw(13) << left << p[i].defense
                 << endl;
        }

        file << "=====================================================================\n\n";

        file.close();
        cout << "\nData saved successfully in battle.txt\n";
    }
}

void battle(playerchar p[])
{
    cout << "\n================ BATTLE STARTS ================\n";
    cout << p[0].name << " VS " << p[1].name << endl;

    int round = 1;

    while(p[0].health > 0 && p[1].health > 0)
    {
        cout << "\n--------------- Round " << round << " ---------------\n";

        // Warrior 1 attacks
        int damage1 = p[0].power - (p[1].defense / 2);

        if(damage1 < 1)
            damage1 = 1;

        bool critical1 = false;

        if(rand() % 100 < 15) // 15% critical chance
        {
            damage1 *= 2;
            critical1 = true;
        }

        p[1].health -= damage1;

        cout << p[0].name << " attacks " << p[1].name
             << " and deals " << damage1 << " damage";

        if(critical1)
            cout << " (CRITICAL HIT!)";

        cout << endl;

        if(p[1].health < 0)
            p[1].health = 0;

        cout << p[1].name << "'s Health = "
             << p[1].health << endl;

        if(p[1].health <= 0)
        {
            cout << "\n" << p[0].name << " WINS THE BATTLE!\n";

            ofstream file("battle.txt", ios::app);

            if(file.is_open())
            {
                file << p[0].name
                     << " wins the battle against "
                     << p[1].name << endl;

                file.close();
            }

            break;
        }

        // Warrior 2 attacks
        int damage2 = p[1].power - (p[0].defense / 2);

        if(damage2 < 1)
            damage2 = 1;

        bool critical2 = false;

        if(rand() % 100 < 15)
        {
            damage2 *= 2;
            critical2 = true;
        }

        p[0].health -= damage2;

        cout << p[1].name << " attacks " << p[0].name
             << " and deals " << damage2 << " damage";

        if(critical2)
            cout << " (CRITICAL HIT!)";

        cout << endl;

        if(p[0].health < 0)
            p[0].health = 0;

        cout << p[0].name << "'s Health = "
             << p[0].health << endl;

        if(p[0].health <= 0)
        {
            cout << "\n" << p[1].name << " WINS THE BATTLE!\n";

            ofstream file("battle.txt", ios::app);

            if(file.is_open())
            {
                file << p[1].name
                     << " wins the battle against "
                     << p[0].name << endl;

                file.close();
            }

            break;
        }

        round++;
    }

    cout << "\n================ BATTLE ENDS ================\n";
}

int main()
{
    srand(time(0)); // Random seed

    cout << "Prep by : Muhammad Taqi\n";

    int num;

    cout << "Enter number of warriors: ";
    cin >> num;

    while(num != 2)
    {
        cout << "Only 2 warriors can battle.\n";
        cout << "Enter number of warriors: ";
        cin >> num;
    }

    playerchar p[2];

    cin.ignore();

    for(int i = 0; i < num; i++)
    {
        cout << "\nEnter details of Warrior "
             << i + 1 << endl;

        cout << "Name: ";
        cin.getline(p[i].name, 50);

        cout << "Health (1-100): ";
        cin >> p[i].health;

        while(p[i].health < 1 || p[i].health > 100)
        {
            cout << "Enter health between 1 and 100: ";
            cin >> p[i].health;
        }

        cout << "Attack Power (1-100): ";
        cin >> p[i].power;

        while(p[i].power < 1 || p[i].power > 100)
        {
            cout << "Enter power between 1 and 100: ";
            cin >> p[i].power;
        }

        cout << "Defense (1-100): ";
        cin >> p[i].defense;

        while(p[i].defense < 1 || p[i].defense > 100)
        {
            cout << "Enter defense between 1 and 100: ";
            cin >> p[i].defense;
        }

        cin.ignore();
    }

    saveToFile(p, num);

    battle(p);

    return 0;
}