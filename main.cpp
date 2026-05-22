#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <ctime>

using namespace std;

class Account
{
private:
    int accountNumber;
    string name;
    string password;
    double balance;

public:
    Account()
    {
        accountNumber = 0;
        balance = 0;
    }

    Account(int accNo, string n, string pass, double bal)
    {
        accountNumber = accNo;
        name = n;
        password = pass;
        balance = bal;
    }

    int getAccountNumber() const
    {
        return accountNumber;
    }

    string getName() const
    {
        return name;
    }

    string getPassword() const
    {
        return password;
    }

    double getBalance() const
    {
        return balance;
    }

    void deposit(double amount)
    {
        balance += amount;
    }

    bool withdraw(double amount)
    {
        if (amount > balance)
            return false;

        balance -= amount;
        return true;
    }

    void display() const
    {
        cout << "\n================================";
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : ₹" << balance;
        cout << "\n================================\n";
    }

    string toFileString() const
    {
        return to_string(accountNumber) + "|" +
               name + "|" +
               password + "|" +
               to_string(balance);
    }

    static Account fromFileString(string line)
    {
        stringstream ss(line);

        string accNo, name, pass, bal;

        getline(ss, accNo, '|');
        getline(ss, name, '|');
        getline(ss, pass, '|');
        getline(ss, bal, '|');

        return Account(
            stoi(accNo),
            name,
            pass,
            stod(bal)
        );
    }
};

class BankSystem
{
private:
    vector<Account> accounts;

    void loadAccounts()
    {
        accounts.clear();

        ifstream file("accounts.txt");

        string line;

        while (getline(file, line))
        {
            accounts.push_back(Account::fromFileString(line));
        }

        file.close();
    }

    void saveAccounts()
    {
        ofstream file("accounts.txt");

        for (const auto& acc : accounts)
        {
            file << acc.toFileString() << endl;
        }

        file.close();
    }

    int generateAccountNumber()
    {
        return 1000 + accounts.size() + 1;
    }

    Account* findAccount(int accNo)
    {
        for (auto& acc : accounts)
        {
            if (acc.getAccountNumber() == accNo)
            {
                return &acc;
            }
        }

        return nullptr;
    }

    void recordTransaction(string message)
    {
        ofstream file("transactions.txt", ios::app);

        time_t now = time(0);

        file << ctime(&now) << " : " << message << endl;

        file.close();
    }

public:
    BankSystem()
    {
        loadAccounts();
    }

    void createAccount()
    {
        string name, password;
        double balance;

        cin.ignore();

        cout << "\nEnter Customer Name: ";
        getline(cin, name);

        cout << "Create Password: ";
        getline(cin, password);

        cout << "Enter Initial Deposit: ";
        cin >> balance;

        if (balance < 0)
        {
            cout << "\nInvalid Amount.\n";
            return;
        }

        int accNo = generateAccountNumber();

        Account acc(accNo, name, password, balance);

        accounts.push_back(acc);

        saveAccounts();

        cout << "\nAccount Created Successfully!";
        cout << "\nYour Account Number is: " << accNo << endl;

        recordTransaction(
            "Account Created -> Account No: " +
            to_string(accNo)
        );
    }

    void depositMoney(Account* user)
    {
        double amount;

        cout << "\nEnter Deposit Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "\nInvalid Amount.\n";
            return;
        }

        user->deposit(amount);

        saveAccounts();

        cout << "\nDeposit Successful.\n";

        recordTransaction(
            "Deposit -> Account No: " +
            to_string(user->getAccountNumber()) +
            " Amount: " +
            to_string(amount)
        );
    }

    void withdrawMoney(Account* user)
    {
        double amount;

        cout << "\nEnter Withdrawal Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "\nInvalid Amount.\n";
            return;
        }

        if (!user->withdraw(amount))
        {
            cout << "\nInsufficient Balance.\n";
            return;
        }

        saveAccounts();

        cout << "\nWithdrawal Successful.\n";

        recordTransaction(
            "Withdraw -> Account No: " +
            to_string(user->getAccountNumber()) +
            " Amount: " +
            to_string(amount)
        );
    }

    void transferMoney(Account* user)
    {
        int receiverAccNo;
        double amount;

        cout << "\nEnter Receiver Account Number: ";
        cin >> receiverAccNo;

        Account* receiver = findAccount(receiverAccNo);

        if (receiver == nullptr)
        {
            cout << "\nReceiver Account Not Found.\n";
            return;
        }

        cout << "Enter Transfer Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "\nInvalid Amount.\n";
            return;
        }

        if (!user->withdraw(amount))
        {
            cout << "\nInsufficient Balance.\n";
            return;
        }

        receiver->deposit(amount);

        saveAccounts();

        cout << "\nTransfer Successful.\n";

        recordTransaction(
            "Transfer -> From: " +
            to_string(user->getAccountNumber()) +
            " To: " +
            to_string(receiverAccNo) +
            " Amount: " +
            to_string(amount)
        );
    }

    void showBalance(Account* user)
    {
        user->display();
    }

    void showTransactionHistory()
    {
        ifstream file("transactions.txt");

        string line;

        cout << "\n=========== TRANSACTION HISTORY ===========\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    void login()
    {
        int accNo;
        string password;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cin.ignore();

        cout << "Enter Password: ";
        getline(cin, password);

        Account* user = findAccount(accNo);

        if (user == nullptr || user->getPassword() != password)
        {
            cout << "\nInvalid Account Number or Password.\n";
            return;
        }

        cout << "\nLogin Successful!";
        cout << "\nWelcome, " << user->getName() << "!\n";

        int choice;

        do
        {
            cout << "\n=========== ACCOUNT MENU ===========";
            cout << "\n1. Deposit Money";
            cout << "\n2. Withdraw Money";
            cout << "\n3. Transfer Money";
            cout << "\n4. Check Balance";
            cout << "\n5. Logout";

            cout << "\n\nEnter Choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                depositMoney(user);
                break;

            case 2:
                withdrawMoney(user);
                break;

            case 3:
                transferMoney(user);
                break;

            case 4:
                showBalance(user);
                break;

            case 5:
                cout << "\nLogged Out Successfully.\n";
                break;

            default:
                cout << "\nInvalid Choice.\n";
            }

        } while (choice != 5);
    }
};

int main()
{
    BankSystem bank;

    int choice;

    do
    {
        cout << "\n======================================";
        cout << "\n      BANK MANAGEMENT SYSTEM";
        cout << "\n======================================";

        cout << "\n1. Create Account";
        cout << "\n2. Login";
        cout << "\n3. View Transaction History";
        cout << "\n4. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.login();
            break;

        case 3:
            bank.showTransactionHistory();
            break;

        case 4:
            cout << "\nThank You for Using the System.\n";
            break;

        default:
            cout << "\nInvalid Choice.\n";
        }

    } while (choice != 4);

    return 0;
}
