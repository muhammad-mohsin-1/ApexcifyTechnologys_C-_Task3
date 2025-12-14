#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <windows.h>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;

const int COLOR_RED = 12;
const int COLOR_WHITE = 7;
const int COLOR_GREEN = 10;

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void showErrorMessage(string message) {
    setColor(COLOR_RED);
    cout << "  [!] Error: " << message << endl;
    Beep(500, 300);
    setColor(COLOR_WHITE);
}

void showSuccessMessage(string message) {
    setColor(COLOR_GREEN);
    cout << "  [OK] " << message << endl;
    Beep(1000, 100);
    setColor(COLOR_WHITE);
}


int getValidInt(string prompt, int min, int max) {
    string input;
    int value;
    while (true) {
        cout << prompt;
        cin >> input;

        bool isNumber = true;
        for (size_t i = 0; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                isNumber = false;
                break;
            }
        }

        if (isNumber) {
            stringstream ss(input);
            ss >> value;
            if (value >= min && value <= max) {
                return value; // Success
            }
        }

       
        showErrorMessage("Invalid Input! Enter a number between " + to_string(min) + " and " + to_string(max));
       
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// 2. Get Valid Double (For Money)
double getValidAmount(string prompt) {
    string input;
    double value;
    while (true) {
        cout << prompt;
        cin >> input;

        bool hasDecimal = false;
        bool isNumber = true;

        for (size_t i = 0; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                if (input[i] == '.' && !hasDecimal) {
                    hasDecimal = true;
                } else {
                    isNumber = false;
                    break;
                }
            }
        }

        if (isNumber) {
            stringstream ss(input);
            ss >> value;
            if (value > 0) return value;
        }

        showErrorMessage("Invalid Amount! Enter a positive number (e.g. 500 or 10.50)");
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getCurrentDate() {
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
    return string(buf);
}

string getFileName(string username) {
    return "bank_" + username + ".txt";
}

bool userExists(string username) {
    ifstream file(getFileName(username).c_str());
    bool exists = file.good();
    file.close();
    return exists;
}


class Transaction {
public:
    string type;
    double amount;
    string date;

    Transaction(string t, double a, string d) : type(t), amount(a), date(d) {}
    
    string toFileString() {
        stringstream ss;
        ss << date << "|" << type << "|" << fixed << setprecision(2) << amount;
        return ss.str();
    }
};

class Account {
public:
    double balance;
    vector<Transaction> history;

    Account() { balance = 0.0; }

    void addTransaction(string type, double amount) {
        Transaction t(type, amount, getCurrentDate());
        history.push_back(t);
    }
};

class Customer {
public:
    string username;
    string password;
    Account account;

    bool loadData(string u) {
        username = u;
        string filename = getFileName(u);
        ifstream file(filename.c_str());
        
        if (!file.is_open()) return false;

        string line;
        bool historySection = false;
        
        account.balance = 0.0;
        account.history.clear();

        while (getline(file, line)) {
            if (line.empty()) continue;

            if (line.find("PASSWORD : ") == 0) {
                password = line.substr(11);
            }
            else if (line.find("BALANCE  : ") == 0) {
                string balStr = line.substr(11);
                stringstream ss(balStr);
                ss >> account.balance;
            }
            else if (line == "[TRANSACTION HISTORY]") {
                historySection = true;
                continue;
            }
            
            if (historySection) {
                stringstream ss(line);
                string date, type, amtStr;
                if(getline(ss, date, '|') && getline(ss, type, '|') && getline(ss, amtStr, '|')) {
                    double amt = 0.0;
                    stringstream ssAmt(amtStr);
                    ssAmt >> amt;
                    account.history.push_back(Transaction(type, amt, date));
                }
            }
        }
        file.close();
        return true;
    }

    void saveData() {
        string filename = getFileName(username);
        ofstream file(filename.c_str());
        
        if (!file.is_open()) return;

        file << "========================================" << endl;
        file << "           BANKING USER RECORD          " << endl;
        file << "========================================" << endl;
        file << "USERNAME : " << username << endl;
        file << "PASSWORD : " << password << endl;
        file << "BALANCE  : " << fixed << setprecision(2) << account.balance << endl;
        file << "========================================" << endl;
        file << "[TRANSACTION HISTORY]" << endl;
        
        for (size_t i = 0; i < account.history.size(); i++) {
            file << account.history[i].toFileString() << endl;
        }
        file.close();
    }
};


void updateRecipientFile(string recipientUser, double amount) {
    Customer recipient;
    if (recipient.loadData(recipientUser)) {
        recipient.account.balance += amount;
        recipient.account.addTransaction("Transfer_Received", amount);
        recipient.saveData();
    }
}



void bankingMenu(Customer &currentCustomer) {
    while (true) {
      
        currentCustomer.loadData(currentCustomer.username);

        cout << "\n========================================\n";
        cout << "   BANKING DASHBOARD: " << currentCustomer.username << "\n";
        cout << "========================================\n";
        cout << "   Current Balance: $" << fixed << setprecision(2) << currentCustomer.account.balance << "\n";
        cout << "----------------------------------------\n";
        cout << "1. Deposit Money\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Transfer Funds\n";
        cout << "4. View Transaction History\n";
        cout << "5. Logout\n";
        
        
        int choice = getValidInt("Select Option: ", 1, 5);

        if (choice == 1) { 
            double amount = getValidAmount("Enter Deposit Amount: ");
            currentCustomer.account.balance += amount;
            currentCustomer.account.addTransaction("Deposit", amount);
            currentCustomer.saveData();
            showSuccessMessage("Deposit Successful!");
        }
        else if (choice == 2) {
            while(true) {
                cout << "Enter Withdrawal Amount (0 to Back): ";
                string input; cin >> input;
                
               
                if(input == "0") break;

               
                double amount = 0;
                try { amount = stod(input); } catch(...) { amount = -1; }

                if (amount <= 0) {
                     showErrorMessage("Invalid Amount!");
                }
                else if (amount > currentCustomer.account.balance) {
                    showErrorMessage("Insufficient Funds! Your balance is low.");
                } 
                else {
                    currentCustomer.account.balance -= amount;
                    currentCustomer.account.addTransaction("Withdrawal", amount);
                    currentCustomer.saveData();
                    showSuccessMessage("Withdrawal Successful!");
                    break;
                }
            }
        }
        else if (choice == 3) {
            string targetUser;
            while(true) {
                cout << "Enter Recipient Username (0 to Back): ";
                cin >> targetUser;
                
                if(targetUser == "0") break; 

                if(targetUser == currentCustomer.username) {
                    showErrorMessage("You cannot transfer to yourself!");
                }
                else if(!userExists(targetUser)) {
                    showErrorMessage("User does not exist!");
                } 
                else {
                    
                    double amount = getValidAmount("Enter Transfer Amount: ");
                    
                    if (amount > currentCustomer.account.balance) {
                        showErrorMessage("Insufficient Funds!");
                    } else {
                       
                        currentCustomer.account.balance -= amount;
                        currentCustomer.account.addTransaction("Sent_To_" + targetUser, amount);
                        currentCustomer.saveData();

                        updateRecipientFile(targetUser, amount);
                        showSuccessMessage("Transfer Successful!");
                        break;
                    }
                }
            }
        }
        else if (choice == 4) {
            cout << "\n--- TRANSACTION HISTORY ---\n";
            cout << "DATE       | TYPE                | AMOUNT\n";
            cout << "------------------------------------------\n";
            
            if(currentCustomer.account.history.empty()) {
                cout << "No transactions yet.\n";
            }
            
            for(size_t i=0; i<currentCustomer.account.history.size(); i++) {
                Transaction t = currentCustomer.account.history[i];
                cout << t.date << " | " << t.type << " | $" << fixed << setprecision(2) << t.amount << endl;
            }
            cout << "------------------------------------------\n";
            cout << "Press Any Key to Return...";
            char k; cin >> k;
        }
        else if (choice == 5) {
            cout << "Logging out...\n";
            return;
        }
    }
}


void registerUser() {
    string username, password;
    cout << "\n--- REGISTER NEW ACCOUNT ---\n";
    
    while(true) {
        cout << "Enter New Username (0 to Back): ";
        cin >> username;
        
        if (username == "0") return; 

        if(userExists(username)) {
            showErrorMessage("Username taken! Please try another.");
        } else {
            break;
        }
    }

    cout << "Enter Password: ";
    cin >> password;

    Customer newC;
    newC.username = username;
    newC.password = password;
    newC.account.balance = 0.0; 
    newC.saveData(); 

    showSuccessMessage("Account Created Successfully!");
}

void loginUser() {
    string username, password;
    cout << "\n--- LOGIN ---\n";

    while(true) {
        cout << "Enter Username (0 to Back): ";
        cin >> username;

        if (username == "0") return; 

        if(!userExists(username)) {
            showErrorMessage("User not found.");
        } else {
            break;
        }
    }

    Customer temp;
    if(!temp.loadData(username)) {
        showErrorMessage("Critical Error: File corrupted.");
        return;
    }

    while(true) {
        cout << "Enter Password (0 to Back): ";
        cin >> password;

        if (password == "0") return; 

        if(temp.password == password) {
            showSuccessMessage("Login Verified!");
            bankingMenu(temp); 
            return;
        } else {
            showErrorMessage("Wrong Password.");
        }
    }
}


int main() {
    while (true) {
        cout << "\n========================================\n";
        cout << "       BANKING SYSTEM   \n";
        cout << "========================================\n";
        cout << "1. Register New Account\n";
        cout << "2. Login to Account\n";
        cout << "3. Exit\n";
        
        
        int choice = getValidInt("Select Option: ", 1, 3);

        if (choice == 1) registerUser();
        else if (choice == 2) loginUser();
        else if (choice == 3) {
            cout << "Exiting...\n";
            break;
        }
    }
    return 0;
}
