#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Account {
    string accountNumber;
    string pin;
    double balance;
};

Account accounts[200];
int Acount = 0;

void SaveAccounts() {
    ofstream fout("Accounts.txt");
    if (!fout) return;
    for (int i = 0; i < Acount; i++) {
        fout << accounts[i].accountNumber << "\t" << accounts[i].pin << "\t" << accounts[i].balance << endl;
    }
    fout.close();
}

void LoadAccounts() {
    ifstream fin("Accounts.txt");
    if (!fin) return;
    Acount = 0;
    while (Acount < 200 && fin >> accounts[Acount].accountNumber) {
        if (!(fin >> accounts[Acount].pin >> accounts[Acount].balance)) {
            break;
        }
        Acount++;
    }
    fin.close();
}

void CreateAccount() {
    if (Acount >= 200) {
        cout << "Maximum account limit reached. Cannot create more accounts." << endl;
        return;
    }

    cout << "\n- Create Account -" << endl;
    cout << "Enter Account Number :";
    string accNum;
    cin >> accNum;

    for (int i = 0; i < Acount; i++) {
        if (accounts[i].accountNumber == accNum) {
            cout << "Account Number already exists!" << endl;
            return;
        }
    }

    accounts[Acount].accountNumber = accNum;
    cout << "Enter 4-digit PIN :";
    cin >> accounts[Acount].pin;
    cout << "Enter Initial Deposit Amount :";
    cin >> accounts[Acount].balance;

    if (accounts[Acount].balance < 0) {
        cout << "Invalid amount. Initial deposit cannot be negative." << endl;
        return;
    }

    Acount++;
    SaveAccounts();
    cout << "Account Add Successfully." << endl;
}

void CheckBalance(int loggedInIndex) {
    cout << "\n----------------------------------------" << endl;
    cout << "Current Balance: " << accounts[loggedInIndex].balance << endl;
    cout << "----------------------------------------" << endl;
}

void DepositMoney(int loggedInIndex) {
    double amount;
    cout << "\nEnter Amount to Deposit :";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid deposit amount." << endl;
        return;
    }

    accounts[loggedInIndex].balance += amount;
    SaveAccounts();
    cout << "Successfully deposited " << amount << ". New Balance: " << accounts[loggedInIndex].balance << endl;
}

void WithdrawMoney(int loggedInIndex) {
    double amount;
    cout << "\nEnter Amount to Withdraw :";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid withdrawal amount." << endl;
        return;
    }

    if (accounts[loggedInIndex].balance < amount) {
        cout << "Insufficient Balance!" << endl;
        return;
    }

    accounts[loggedInIndex].balance -= amount;
    SaveAccounts();
    cout << "Successfully withdrew " << amount << ". Remaining Balance: " << accounts[loggedInIndex].balance << endl;
}

void TransferMoney(int loggedInIndex) {
    string receiverAccNum;
    double amount;

    cout << "\nEnter Receiver Account Number :";
    cin >> receiverAccNum;

    if (receiverAccNum == accounts[loggedInIndex].accountNumber) {
        cout << "Cannot transfer money to the same account." << endl;
        return;
    }

    cout << "Enter Amount to Transfer :";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid transfer amount." << endl;
        return;
    }

    if (accounts[loggedInIndex].balance < amount) {
        cout << "Insufficient balance for transfer!" << endl;
        return;
    }

    int receiverIndex = -1;
    for (int i = 0; i < Acount; i++) {
        if (accounts[i].accountNumber == receiverAccNum) {
            receiverIndex = i;
            break;
        }
    }

    if (receiverIndex == -1) {
        cout << "Receiver account does not exist!" << endl;
        return;
    }

    accounts[loggedInIndex].balance -= amount;
    accounts[receiverIndex].balance += amount;
    SaveAccounts();

    cout << "Successfully transferred " << amount << " to account " << receiverAccNum << "!" << endl;
}

void DeleteAccount(int &loggedInIndex, bool &isDeleted) {
    char confirm;
    cout << "\nAre you sure you want to delete your account? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = loggedInIndex; i < Acount - 1; i++) {
            accounts[i] = accounts[i + 1];
        }
        Acount--;
        SaveAccounts();
        cout << "Account successfully deleted permanently!" << endl;
        isDeleted = true;
    } else {
        cout << "Account deletion cancelled." << endl;
        isDeleted = false;
    }
}

int main() {
    LoadAccounts();

    int mainChoice;
    do {
        cout << "\n ----------------------------------------" << endl;
        cout << "           SMART ATM SYSTEM             " << endl;
        cout << "-------------------------------------------" << endl;
        cout << "1.\t Create Account" << endl;
        cout << "2.\t Login" << endl;
        cout << "0.\t Exit" << endl;
        cout << "Enter your choice :";

        if (!(cin >> mainChoice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (mainChoice) {
            case 1:
                CreateAccount();
                break;
            case 2: {
                string accNum, pin;
                cout << "\n--- Login System ---" << endl;
                cout << "Enter Account Number :";
                cin >> accNum;
                cout << "Enter PIN :";
                cin >> pin;

                int loggedInIndex = -1;
                for (int i = 0; i < Acount; i++) {
                    if (accounts[i].accountNumber == accNum && accounts[i].pin == pin) {
                        loggedInIndex = i;
                        break;
                    }
                }

                if (loggedInIndex != -1) {
                    cout << "Login Successful!" << endl;
                    int atmChoice;
                    bool accountDeleted = false;
                    do {
                        cout << "\n----------------------------------------" << endl;
                        cout << "               ATM MENU                 " << endl;
                        cout << "-----------------------------------------" << endl;
                        cout << "1.\t Check Balance" << endl;
                        cout << "2.\t Deposit Money" << endl;
                        cout << "3.\t Withdraw Money" << endl;
                        cout << "4.\t Transfer Money" << endl;
                        cout << "5.\t Delete Account" << endl;
                        cout << "0.\t Logout" << endl;
                        cout << "Enter your choice :";

                        if (!(cin >> atmChoice)) {
                            cin.clear();
                            cin.ignore(10000, '\n');
                            cout << "Invalid input." << endl;
                            continue;
                        }

                        switch (atmChoice) {
                            case 1:
                                CheckBalance(loggedInIndex);
                                break;
                            case 2:
                                DepositMoney(loggedInIndex);
                                break;
                            case 3:
                                WithdrawMoney(loggedInIndex);
                                break;
                            case 4:
                                TransferMoney(loggedInIndex);
                                break;
                            case 5:
                                DeleteAccount(loggedInIndex, accountDeleted);
                                if (accountDeleted) {
                                    atmChoice = 0;
                                }
                                break;
                            case 0:
                                cout << "System Logout." << endl;
                                break;
                            default:
                                cout << "Invalid Input." << endl;
                                break;
                        }
                    } while (atmChoice != 0);
                } else {
                    cout << "Account Number or PIN is Incorrect." << endl;
                }
                break;
            }
            case 0:
                cout << "Thank you for using Smart ATM System. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid Input" << endl;
                break;
        }
    } while (mainChoice != 0);

    return 0;
}
