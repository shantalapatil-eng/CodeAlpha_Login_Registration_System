#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Check if username already exists
bool usernameExists(string username)
{
    ifstream file("users.txt");
    string user, pass;

    while (file >> user >> pass)
    {
        if (user == username)
        {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Register User
void registerUser()
{
    string username, password;

    cout << "\n----- Registration -----\n";

    cout << "Enter Username: ";
    cin >> username;

    if (usernameExists(username))
    {
        cout << "Username already exists!\n";
        return;
    }

    cout << "Enter Password: ";
    cin >> password;

    if (password.length() < 6)
    {
        cout << "Password must be at least 6 characters long.\n";
        return;
    }

    ofstream file("users.txt", ios::app);

    file << username << " " << password << endl;

    file.close();

    cout << "Registration Successful!\n";
}

// Login User
void loginUser()
{
    string username, password;
    string user, pass;

    cout << "\n----- Login -----\n";

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    ifstream file("users.txt");

    while (file >> user >> pass)
    {
        if (username == user && password == pass)
        {
            cout << "\nLogin Successful!\n";
            file.close();
            return;
        }
    }

    file.close();

    cout << "\nInvalid Username or Password!\n";
}

// Change Password
void changePassword()
{
    string username, oldPass, newPass;
    string user, pass;

    ifstream file("users.txt");
    ofstream temp("temp.txt");

    bool found = false;

    cout << "\n----- Change Password -----\n";

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Old Password: ";
    cin >> oldPass;

    while (file >> user >> pass)
    {
        if (user == username && pass == oldPass)
        {
            found = true;

            cout << "Enter New Password: ";
            cin >> newPass;

            temp << user << " " << newPass << endl;
        }
        else
        {
            temp << user << " " << pass << endl;
        }
    }

    file.close();
    temp.close();

    remove("users.txt");
    rename("temp.txt", "users.txt");

    if (found)
        cout << "Password Changed Successfully!\n";
    else
        cout << "Invalid Username or Password!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n==============================";
        cout << "\n Login & Registration System";
        cout << "\n==============================";
        cout << "\n1. Register";
        cout << "\n2. Login";
        cout << "\n3. Change Password";
        cout << "\n4. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            registerUser();
            break;

        case 2:
            loginUser();
            break;

        case 3:
            changePassword();
            break;

        case 4:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}
