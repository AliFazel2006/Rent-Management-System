#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <conio.h> // برای تابع _getch()
#include <algorithm> //برای تابع find
#include <cstdlib> // برای تابع system

using namespace std;

class user {
private:
    array <string , 3> username, password;
public:
    user(){
        username[0] = "ahmadi";
        password[0] = "Ah-1365";
        username[1] = "asadi";
        password[1] = "As-1234";
    }

    string getusername() {
        string username;
        char ch;
        cout << "Enter username: ";

        while ((ch = _getch()) != '\r') { // تا زمانی که Enter زده نشده
            if (ch == '\b') { // اگر کلید Backspace زده شد
                if (!username.empty()) {
                    username.pop_back();
                    cout << "\b \b"; // کاراکتر قبلی را پاک کن
                }
            } else {
                username.push_back(ch);
                cout << ch; // نمایشی کاراکتر واقعی
            }
        }
        cout << endl;
        return username;
    }

    string getpassword() {
        string password;
        char ch;
        cout << "Enter password: ";

        while ((ch = _getch()) != '\r') { // تا زمانی که Enter زده نشده
            if (ch == '\b') { // اگر کلید Backspace زده شد
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b"; // کاراکتر قبلی را پاک کن
                }
            } else {
                password.push_back(ch);
                cout << '*'; // نمایش * به جای کاراکتر واقعی
            }
        }
        cout << endl;
        return password;
    }

    int login (){
        for ( int i = 2 ; i >= 0 ; i-- ){
            string us = getusername();
            string pas = getpassword();

            auto u = find(username.begin(), username.end(), us);
            auto p = find(password.begin(), password.end(), pas);

            if ( u != username.end() && p != password.end() && u - username.begin() == p - password.begin() ) {
                cout << "Login successful!" << endl;
                return 1;
            } else if ( i > 0 ){
                cout << "Wrong username or password\nPlease enter your info again\nYou have " << i << " more try" << endl;
            }
            else {
                cout << "Wrong username or password\nYou don't have any more try" << endl;
                exit(0);
            }
        }
    }

    void signup (){
        username[2] = getusername();
        password[2] = getpassword();
    }
};

class rental_info {
private:
    vector <string> choice;
    vector <int> day, cost;
    int debt;
public:
    rental (){
        debt = 0;
    }

    void factor ( string model , int sal_tolid , int rent_cost , int d ){
        cout << "You want to rent " << model << " (model: " << sal_tolid << ") for " << d << " days." << endl;
        cout << "You have to pay " << rent_cost*d << " Tooman." << endl;

        choice.push_back( model );
        day.push_back( d );
        cost.push_back( rent_cost*d );
    }

    void final_factor (){
        cout << "\t\tYour final factor" << endl;
        cout << "Vehicle Name\t\tDays You want\t\tCost" << endl;
        for ( int i = 0 ; i < day.size() ; i++ ){
            cout << choice[i] << "\t\t" << day[i] << "\t\t\t" << cost[i] << " Tooman" << endl;
            debt += cost[i];
        }
        cout << "Total Debt: " << debt << "Tooman" << endl;
    }
};

class Vehicle {
protected:
    vector <string> model;
    vector <int> sal_tolid, rent_cost;
public:
    void add( string v){
        string m;
        int s_tolid, price;
        cout << "Enter your " << v << " model: " << endl;
        cin >> m;
        cout << "Enter your " << v << " sale tolid: " << endl;
        cin >> s_tolid;
        cout << "Enter your " << v << " price: " << endl;
        cin >> price;
        model.push_back(m);
        sal_tolid.push_back(s_tolid);
        rent_cost.push_back((price/1000)-(s_tolid*100));
    }

    int chooseModel (){
        cout << "What model do you want?\nPlease enter the code" << endl;
        for ( int i = 0 ; i < model.size() ; i++ ){
            cout << i+1 << ") " << model[i] << "\t";
        }
        cout << endl;
        int x;
        cin >> x;
        return x;
    }

    int days (){
        cout << "How many days do you want?" << endl;
        int d;
        cin >> d;
        return d;
    }

    void factor (rental_info& r, int modelIndex, int days) {
        r.factor(model[modelIndex], sal_tolid[modelIndex], rent_cost[modelIndex], days);
    }
};

class car: public Vehicle {
public:
    car(){
        model = {"Pezho 405", "Pride", "Benz"};
        sal_tolid = {1394, 1390, 1386};
        rent_cost = {400000, 250000, 600000};
    }
};

class motor: public Vehicle {
public:
    motor (){
        model = {"SPORT", "DUAL-PURPOSE", "STREET"};
        sal_tolid = {1397, 1394, 1400};
        rent_cost = {200000, 150000, 100000};
    }
};

class bike: public Vehicle {
public:
    bike (){
        model = {"Road Bike", "Mountain Bike", "Electric Bike"};
        sal_tolid = {1398, 1398, 1401};
        rent_cost = {60000, 80000, 100000};
    }
};

void clearScreen() {
    system("cls");
}

int main()
{
    user u;
    rental_info r;
    car c;
    motor m;
    bike b;

    cout << "Welcome" << endl;
    cout << "Do yuo have account?\nYes(Y)\tNo(N)" << endl;
    char x;
    cin >> x;
    switch (x){ //ورود
        case 'Y': {
            u.login();
            break;
        }
        case 'N': {
            u.signup();
            break;
        }
        default: break;
    }

    clearScreen();

    while ( true ){
        cout << "What do you want to do?\nRent Vehicle(R)\tLend Vehicle(L)\tExit(E)" << endl;
        cin >> x;
        switch (x){
            case 'R': {
                clearScreen();
                cout << "What do you want to rent?\nCar(C)\tMotor(M)\tBike(B)" << endl;
                cin >> x;
                switch (x){
                    case 'C': {
                        int selectedModel = c.chooseModel() - 1;
                        int days = c.days();
                        c.factor( r , selectedModel , days );
                        break;
                    }
                    case 'M': {
                        int selectedModel = m.chooseModel() - 1;
                        int days = m.days();
                        m.factor( r , selectedModel , days );
                        break;
                    }
                    case 'B': {
                        int selectedModel = b.chooseModel() - 1;
                        int days = b.days();
                        b.factor( r , selectedModel , days );
                        break;
                    }
                    default: break;
                }
                break;
            }
            case 'L': {
                clearScreen();
                cout << "What do you want to lend?\nCar(C)\tMotor(M)\tBike(B)" << endl;
                cin >> x;
                switch (x){
                    case 'C': {
                        c.add ( "car" );
                        break;
                    }
                    case 'M': {
                        m.add ( "motor" );
                        break;
                    }
                    case 'B': {
                        b.add ( "bike" );
                        break;
                    }
                    default: break;
                }
                break;
            }
            case 'E': {
                clearScreen();
                r.final_factor();
                exit(0);
            }
            default: break;
        }
    }
    return 0;
}
