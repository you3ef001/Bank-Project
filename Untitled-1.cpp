#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Account {
    int accId, historyCount;
    string Name, pinCode;
    double Balance, transHistory[20];
    bool isLocked;
};

int readNumber() {
    int number;
    while (!(cin >> number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid number: ";
    }
    return number;
}

double readAmount() {
    double amount;
    while (!(cin >> amount)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid amount: ";
    }
    return amount;
}

void AddHistory(Account &acc, double amount) {
    if (acc.historyCount < 20) {
        acc.transHistory[acc.historyCount] = amount;
        acc.historyCount++;
    }
    else {
        cout << "History is full" << endl;
    }
}

void AddAccount(Account arr[50], int &numOfAccs) {
    if (numOfAccs >= 50) {
        cout << "No empty space" << endl;
        return;
    }

    cout << "Enter your initial deposit: ";
    double initialDeposit = readAmount();
    while (initialDeposit < 500) {
        cout << "You should deposit at least 500 LE" << endl;
        cout << "Enter your initial deposit: ";
        initialDeposit = readAmount();
    }

    arr[numOfAccs].Balance = initialDeposit;
    arr[numOfAccs].accId = 1001 + numOfAccs;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your name: ";
    getline(cin, arr[numOfAccs].Name);
    cout << "Enter Pin Code: ";
    cin >> arr[numOfAccs].pinCode;
    arr[numOfAccs].isLocked = false;
    arr[numOfAccs].historyCount = 0;

    cout << "Account created successfully!" << endl;
    cout << "Your Account ID: " << arr[numOfAccs].accId << endl;
    numOfAccs++;
}

bool Login(Account arr[50], int numOfAccs, int &current) {
    cout << "Account ID: ";
    int enteredID = readNumber();
    int attempts = 3;

    for (int i = 0; i < numOfAccs; i++) {
        if (enteredID == arr[i].accId) {
            if (arr[i].isLocked) {
                cout << "This account is locked" << endl;
                return false;
            }
            while (attempts > 0) {
                string enteredPin;
                cout << "Pin: ";
                cin >> enteredPin;
                if (enteredPin == arr[i].pinCode) {
                    current = i;
                    cout << "Login Successful!" << endl;
                    return true;
                }
                attempts--;
                cout << "Wrong pin. Attempts left: " << attempts << endl;
            }
            arr[i].isLocked = true;
            cout << "Account is locked" << endl;
            return false;
        }
    }
    cout << "Account not found" << endl;
    return false;
}

void Deposit(Account arr[50], int current) {
    cout << "Enter the amount you want to deposit: ";
    double depositedAmount = readAmount();
    while (depositedAmount <= 0) {
        cout << "Enter a positive amount: ";
        depositedAmount = readAmount();
    }
    arr[current].Balance += depositedAmount;
    AddHistory(arr[current], depositedAmount);
    cout << "Deposit successful!" << endl;
    cout << "Balance: " << arr[current].Balance << endl;
}

void Withdraw(Account arr[50], int current) {
    cout << "Enter the amount you want to withdraw: ";
    double withdrawedAmount = readAmount();
    while (withdrawedAmount <= 0) {
        cout << "Enter a positive amount: ";
        withdrawedAmount = readAmount();
    }
    if (withdrawedAmount <= arr[current].Balance) {
        arr[current].Balance -= withdrawedAmount;
        AddHistory(arr[current], -withdrawedAmount);
        cout << "Withdrawal successful!" << endl;
        cout << "Balance: " << arr[current].Balance << endl;
    }
    else {
        cout << "Insufficient balance" << endl;
    }
}

void Transfer(Account arr[50], int numOfAccs, int current) {
    cout << "Enter receiver ID: ";
    int receiverId = readNumber();
    int receiverBox = -1;

    for (int i = 0; i < numOfAccs; i++) {
        if (arr[i].accId == receiverId) {
            receiverBox = i;
            break;
        }
    }
    if (receiverBox == -1) {
        cout << "Account not found!" << endl;
        return;
    }
    if (receiverBox == current) {
        cout << "You can't transfer to the same account" << endl;
        return;
    }
    cout << "Enter the amount you want to send: ";
    double transferedMoney = readAmount();
    if (transferedMoney <= 0) {
        cout << "Invalid amount" << endl;
        return;
    }
    if (transferedMoney > arr[current].Balance) {
        cout << "Insufficient balance" << endl;
        return;
    }
    arr[current].Balance -= transferedMoney;
    arr[receiverBox].Balance += transferedMoney;
    AddHistory(arr[current], -transferedMoney);
    AddHistory(arr[receiverBox], transferedMoney);
    cout << "Transfer successful!" << endl;
}

void TransactionHistory(Account arr[50], int current) {
    if (arr[current].historyCount == 0) {
        cout << "No transactions yet" << endl;
        return;
    }
    cout << "Transaction History:" << endl;
    for (int j = 0; j < arr[current].historyCount; j++) {
        cout << j + 1 << ". ";
        if (arr[current].transHistory[j] > 0) {
            cout << "+";
        }
        cout << arr[current].transHistory[j] << endl;
    }
}

void AdminReport(Account arr[50], int numOfAccs) {
    double totalBalance = 0;
    for (int i = 0; i < numOfAccs; i++) {
        totalBalance += arr[i].Balance;
    }
    cout << "Number of accounts: " << numOfAccs << endl;
    cout << "Total Balance: " << totalBalance << endl;
}

void AccountMenu(Account arr[50], int numOfAccs, int current) {
    int choice;
    do {
        cout << "\n--- Account Menu ---" << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Withdraw" << endl;
        cout << "3. Transfer" << endl;
        cout << "4. Check Balance" << endl;
        cout << "5. Transaction History" << endl;
        cout << "6. Logout" << endl;
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            Deposit(arr, current);
            break;
        case 2:
            Withdraw(arr, current);
            break;
        case 3:
            Transfer(arr, numOfAccs, current);
            break;
        case 4:
            cout << "Balance: " << arr[current].Balance << endl;
            break;
        case 5:
            TransactionHistory(arr, current);
            break;
        case 6:
            cout << "Logged out" << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }
    } while (choice != 6);
}

int main() {
    Account accounts[50];
    int numOfAccs = 0;
    int choice, current;
    do {
        cout << "\n--- Bank System ---" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Admin Report" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            AddAccount(accounts, numOfAccs);
            break;
        case 2:
            if (Login(accounts, numOfAccs, current)) {
                AccountMenu(accounts, numOfAccs, current);
            }
            break;
        case 3:
            AdminReport(accounts, numOfAccs);
            break;
        case 4:
            cout << "Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }
    } while (choice != 4);
    return 0;
}
