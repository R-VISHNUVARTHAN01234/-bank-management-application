#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// ─────────────────────────────────────────
//  BankAccount Class (OOP)
// ─────────────────────────────────────────
class BankAccount {
private:
    int    accountNumber;
    string holderName;
    string accountType;   // Savings / Current
    double balance;
    string password;

public:
    // ── Constructors ──
    BankAccount() {}
    BankAccount(int accNo, string name, string type, double bal, string pwd)
        : accountNumber(accNo), holderName(name), accountType(type),
          balance(bal), password(pwd) {}

    // ── Getters ──
    int    getAccNo()    const { return accountNumber; }
    string getName()     const { return holderName; }
    string getType()     const { return accountType; }
    double getBalance()  const { return balance; }
    string getPassword() const { return password; }

    // ── Setters ──
    void setBalance(double bal) { balance = bal; }

    // ── Core Banking Operations ──
    void deposit(double amount) {
        if (amount <= 0) { cout << "\n[ERROR] Deposit amount must be positive.\n"; return; }
        balance += amount;
        cout << "\n[SUCCESS] Rs." << fixed << setprecision(2) << amount
             << " deposited. New Balance: Rs." << balance << "\n";
    }

    bool withdraw(double amount) {
        if (amount <= 0)        { cout << "\n[ERROR] Amount must be positive.\n";        return false; }
        if (amount > balance)   { cout << "\n[ERROR] Insufficient balance.\n";           return false; }
        balance -= amount;
        cout << "\n[SUCCESS] Rs." << fixed << setprecision(2) << amount
             << " withdrawn. New Balance: Rs." << balance << "\n";
        return true;
    }

    void checkBalance() const {
        cout << "\n--- Balance Inquiry ---\n"
             << "Account No  : " << accountNumber  << "\n"
             << "Holder Name : " << holderName     << "\n"
             << "Type        : " << accountType    << "\n"
             << "Balance     : Rs." << fixed << setprecision(2) << balance << "\n";
    }

    void display() const {
        cout << left
             << setw(10) << accountNumber
             << setw(20) << holderName
             << setw(10) << accountType
             << "Rs." << fixed << setprecision(2) << balance << "\n";
    }

    // ── File I/O ──
    void writeToFile(ofstream& fout) const {
        fout << accountNumber << "\n"
             << holderName    << "\n"
             << accountType   << "\n"
             << balance       << "\n"
             << password      << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> accountNumber)) return false;
        fin.ignore();
        getline(fin, holderName);
        getline(fin, accountType);
        fin >> balance;
        fin.ignore();
        getline(fin, password);
        return true;
    }
};

// ─────────────────────────────────────────
//  BankSystem Class
// ─────────────────────────────────────────
class BankSystem {
private:
    const string FILENAME = "bank_records.txt";

    void printLine() const { cout << string(60, '-') << "\n"; }

    // Load all accounts from file
    bool findAccount(int accNo, BankAccount& result) {
        ifstream fin(FILENAME);
        if (!fin) return false;
        BankAccount temp;
        while (temp.readFromFile(fin)) {
            if (temp.getAccNo() == accNo) { result = temp; fin.close(); return true; }
        }
        fin.close();
        return false;
    }

    // Save updated account back to file
    void updateAccount(const BankAccount& updated) {
        ifstream fin(FILENAME);
        ofstream fout("temp_bank.txt");
        BankAccount temp;
        while (temp.readFromFile(fin)) {
            if (temp.getAccNo() == updated.getAccNo())
                updated.writeToFile(fout);
            else
                temp.writeToFile(fout);
        }
        fin.close(); fout.close();
        remove(FILENAME.c_str());
        rename("temp_bank.txt", FILENAME.c_str());
    }

    int generateAccNo() {
        ifstream fin(FILENAME);
        int last = 1000, cur;
        string tmp;
        while (fin >> cur) {
            last = cur;
            fin.ignore();
            getline(fin, tmp); // name
            getline(fin, tmp); // type
            double b; fin >> b; fin.ignore();
            getline(fin, tmp); // password
        }
        fin.close();
        return last + 1;
    }

public:
    // ── 1. Create Account ──
    void createAccount() {
        string name, type, pwd;
        double initialDeposit;

        cout << "\n--- Create New Account ---\n";
        cin.ignore();
        cout << "Enter Full Name         : "; getline(cin, name);
        cout << "Account Type (Savings/Current): "; getline(cin, type);
        cout << "Initial Deposit (Rs.)   : "; cin >> initialDeposit;
        if (initialDeposit < 500) {
            cout << "\n[ERROR] Minimum initial deposit is Rs.500.\n"; return;
        }
        cin.ignore();
        cout << "Set Password            : "; getline(cin, pwd);

        int accNo = generateAccNo();
        BankAccount acc(accNo, name, type, initialDeposit, pwd);

        ofstream fout(FILENAME, ios::app);
        if (!fout) { cout << "[ERROR] Cannot open file!\n"; return; }
        acc.writeToFile(fout);
        fout.close();

        cout << "\n[SUCCESS] Account created!\n";
        cout << "Your Account Number     : " << accNo << "  (Save this!)\n";
    }

    // ── 2. Deposit ──
    void deposit() {
        int accNo; double amount; string pwd;
        cout << "\n--- Deposit Money ---\n";
        cout << "Enter Account Number : "; cin >> accNo;
        cout << "Enter Password       : "; cin >> pwd;

        BankAccount acc;
        if (!findAccount(accNo, acc)) { cout << "\n[ERROR] Account not found.\n"; return; }
        if (acc.getPassword() != pwd) { cout << "\n[ERROR] Wrong password.\n";    return; }

        cout << "Enter Deposit Amount : "; cin >> amount;
        acc.deposit(amount);
        updateAccount(acc);
    }

    // ── 3. Withdraw ──
    void withdraw() {
        int accNo; double amount; string pwd;
        cout << "\n--- Withdraw Money ---\n";
        cout << "Enter Account Number : "; cin >> accNo;
        cout << "Enter Password       : "; cin >> pwd;

        BankAccount acc;
        if (!findAccount(accNo, acc)) { cout << "\n[ERROR] Account not found.\n"; return; }
        if (acc.getPassword() != pwd) { cout << "\n[ERROR] Wrong password.\n";    return; }

        cout << "Enter Withdrawal Amount : "; cin >> amount;
        if (acc.withdraw(amount)) updateAccount(acc);
    }

    // ── 4. Balance Check ──
    void checkBalance() {
        int accNo; string pwd;
        cout << "\n--- Balance Inquiry ---\n";
        cout << "Enter Account Number : "; cin >> accNo;
        cout << "Enter Password       : "; cin >> pwd;

        BankAccount acc;
        if (!findAccount(accNo, acc)) { cout << "\n[ERROR] Account not found.\n"; return; }
        if (acc.getPassword() != pwd) { cout << "\n[ERROR] Wrong password.\n";    return; }

        acc.checkBalance();
    }

    // ── 5. Transfer Funds ──
    void transfer() {
        int fromAcc, toAcc; double amount; string pwd;
        cout << "\n--- Fund Transfer ---\n";
        cout << "Enter YOUR Account Number    : "; cin >> fromAcc;
        cout << "Enter Password               : "; cin >> pwd;
        cout << "Enter RECIPIENT Account No   : "; cin >> toAcc;
        cout << "Enter Transfer Amount        : "; cin >> amount;

        BankAccount sender, receiver;
        if (!findAccount(fromAcc, sender))   { cout << "\n[ERROR] Sender account not found.\n";   return; }
        if (!findAccount(toAcc,   receiver)) { cout << "\n[ERROR] Receiver account not found.\n"; return; }
        if (sender.getPassword() != pwd)     { cout << "\n[ERROR] Wrong password.\n";             return; }

        if (sender.withdraw(amount)) {
            receiver.deposit(amount);
            updateAccount(sender);
            updateAccount(receiver);
            cout << "[SUCCESS] Rs." << fixed << setprecision(2) << amount
                 << " transferred to Account " << toAcc << "\n";
        }
    }

    // ── 6. Display All Accounts ──
    void displayAll() {
        ifstream fin(FILENAME);
        if (!fin) { cout << "\n[INFO] No accounts found.\n"; return; }

        cout << "\n--- All Accounts ---\n";
        printLine();
        cout << left
             << setw(10) << "Acc No"
             << setw(20) << "Holder Name"
             << setw(10) << "Type"
             << "Balance\n";
        printLine();

        BankAccount acc;
        int count = 0;
        while (acc.readFromFile(fin)) { acc.display(); count++; }
        fin.close();
        printLine();
        cout << "Total Accounts: " << count << "\n";
    }

    // ── 7. Delete Account ──
    void deleteAccount() {
        int accNo; string pwd;
        cout << "\n--- Delete Account ---\n";
        cout << "Enter Account Number : "; cin >> accNo;
        cout << "Enter Password       : "; cin >> pwd;

        BankAccount acc;
        if (!findAccount(accNo, acc)) { cout << "\n[ERROR] Account not found.\n"; return; }
        if (acc.getPassword() != pwd) { cout << "\n[ERROR] Wrong password.\n";    return; }

        ifstream fin(FILENAME);
        ofstream fout("temp_bank.txt");
        BankAccount temp;
        bool found = false;
        while (temp.readFromFile(fin)) {
            if (temp.getAccNo() == accNo) { found = true; continue; }
            temp.writeToFile(fout);
        }
        fin.close(); fout.close();
        remove(FILENAME.c_str());
        rename("temp_bank.txt", FILENAME.c_str());

        if (found) cout << "\n[SUCCESS] Account " << accNo << " deleted.\n";
    }

    // ── Menu ──
    void showMenu() {
        cout << "\n";
        printLine();
        cout << "         BANK MANAGEMENT APPLICATION\n";
        printLine();
        cout << "  1. Create New Account\n"
             << "  2. Deposit Money\n"
             << "  3. Withdraw Money\n"
             << "  4. Check Balance\n"
             << "  5. Transfer Funds\n"
             << "  6. Display All Accounts\n"
             << "  7. Delete Account\n"
             << "  8. Exit\n";
        printLine();
        cout << "  Enter your choice: ";
    }

    void run() {
        int choice;
        do {
            showMenu();
            cin >> choice;
            switch (choice) {
                case 1: createAccount(); break;
                case 2: deposit();       break;
                case 3: withdraw();      break;
                case 4: checkBalance();  break;
                case 5: transfer();      break;
                case 6: displayAll();    break;
                case 7: deleteAccount(); break;
                case 8: cout << "\nThank you for banking with us!\n"; break;
                default: cout << "\n[ERROR] Invalid choice. Try again.\n";
            }
        } while (choice != 8);
    }
};

// ─────────────────────────────────────────
//  Entry Point
// ─────────────────────────────────────────
int main() {
    BankSystem bank;
    bank.run();
    return 0;
}
