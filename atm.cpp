#include <iostream>
using namespace std;

void inputCardType(char &cardType)
{
    cout << "Enter card type (S = Silver, G = Gold): ";
    if (!(cin >> cardType)) return;
    cardType = toupper(cardType);
    if (cardType != 'S' && cardType != 'G')
        inputCardType(cardType);   // ask again
}

void inputBalance(double &balance)
{
    cout << "Enter initial balance: ";
    if (!(cin >> balance)) return;
    if (balance < 0)
        inputBalance(balance);     // ask again
}

void inputCardDetails(long long &cardNo, char &cardType, double &balance)
{
    cout << "Enter card number: ";
    cin >> cardNo;
    inputCardType(cardType);
    inputBalance(balance);
}

void withdrawMoney(long long cardNo, char cardType, double &balance, double &amount)
{
    cout << "Enter amount to withdraw from card " << cardNo << ": ";
    if (!(cin >> amount)) return;

    if (amount <= 0)
        cout << "Invalid amount.\n";
    else if (cardType == 'S' && amount > 10000)
        cout << "Silver card limit is 10000.\n";
    else if (cardType == 'G' && amount > 25000)
        cout << "Gold card limit is 25000.\n";
    else if (amount > balance)
        cout << "Insufficient balance.\n";
    else
    {
        balance -= amount;
        cout << "Please collect your cash.\n";
    }
}

void balanceInquiry(long long cardNo, double balance)
{
    cout << "Card #: " << cardNo << "\nCurrent balance: " << balance << endl;
}

void transferMoney(double &balance, double &amount, long long &account)
{
    cout << "Enter account number to transfer to: ";
    if (!(cin >> account)) return;
    cout << "Enter amount to transfer: ";
    if (!(cin >> amount)) return;

    if (amount <= 0)
        cout << "Invalid amount.\n";
    else if (amount > balance)
        cout << "Insufficient balance. Transfer cancelled.\n";
    else
    {
        balance -= amount;
        cout << amount << " transferred to account " << account << ".\n";
    }
}

void menu(long long &cardNo, char &cardType, double &balance,
          int &choice, double &amount, long long &account)
{
    cout << "\n===== ATM MENU =====\n"
         << "1. Withdraw money\n"
         << "2. Balance inquiry\n"
         << "3. Transfer money\n"
         << "0. Exit\n"
         << "Choice: ";
    if (!(cin >> choice)) return;

    switch (choice)
    {
        case 1: withdrawMoney(cardNo, cardType, balance, amount); break;
        case 2: balanceInquiry(cardNo, balance); break;
        case 3: transferMoney(balance, amount, account); break;
        case 0: cout << "Thank you!\n"; return;
        default: cout << "Invalid choice.\n";
    }
    menu(cardNo, cardType, balance, choice, amount, account);   // show menu again
}

int main()
{
    long long cardNo = 0, account = 0;
    char cardType = 'S';
    double balance = 0, amount = 0;
    int choice = 0;

    inputCardDetails(cardNo, cardType, balance);

    cout << "\nCard number: " << cardNo
         << "\nCard type: " << (cardType == 'S' ? "Silver" : "Gold")
         << "\nBalance: " << balance << endl;

    menu(cardNo, cardType, balance, choice, amount, account);
    return 0;
}
