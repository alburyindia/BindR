#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

// Store individual transactions
struct Transaction {
    string type;
    double amount;
    string category;
    string description;
};

filesystem::path transactionFilePath() {
    filesystem::path sourcePath(__FILE__);
    if (sourcePath.is_relative()) {
        sourcePath = filesystem::absolute(sourcePath);
    }
    return sourcePath.parent_path() / "budget.txt";
}

// Get a valid positive amount
double getAmount() {
    double amount;
    string input;

    while (true) {
        std::getline(cin, input);
        stringstream ss(input);
        char extra;

        if (ss >> amount && !(ss >> extra) && amount > 0) {
            return amount;
        } else {
            cout << "Enter a valid amount greater than 0: $";
        }
    }
}

// Save transactions to a file
bool saveTransaction(const Transaction& t) {
    ofstream file(transactionFilePath(), ios::app);

    if (!file) {
        return false;
    }

    file << t.type << "|"
         << fixed << setprecision(2) << t.amount << "|"
         << t.category << "|"
         << t.description << '\n';
    file.flush();

    return file.good();
}

// Load previous transactions
void loadTransactions(vector<Transaction>& transactions) {
    ifstream file(transactionFilePath());
    string line;

    while (std::getline(file, line)) {
        stringstream ss(line);
        Transaction t;
        string amountText;

        std::getline(ss, t.type, '|');
        std::getline(ss, amountText, '|');
        std::getline(ss, t.category, '|');
        std::getline(ss, t.description);

        try {
            t.amount = stod(amountText);
            transactions.push_back(t);
        } catch (const invalid_argument& e) {
            cerr << "Error parsing transaction amount: " << amountText << endl;
        } catch (...) {
            continue;
        }
    }
}

// Calculate and display the total balance
void viewbalance(const vector<Transaction>& transactions) {
    double income = 0;
    double expenses = 0;

    for (const auto& t : transactions) {
        if (t.type == "income") {
            income += t.amount;
        } else if (t.type == "expense") {
            expenses += t.amount;
        }
    }

    cout << fixed << setprecision(2);
    cout << "\n======= ACCOUNT SUMMARY =======\n";
    cout << "\nTotal Income: $" << income << endl;
    cout << "Total Expenses: $" << expenses << endl;
    cout << "Current Balance: $" << (income - expenses) << endl;
    cout << "===============================\n";
}

// Display transaction history
void viewTransactions(const vector<Transaction>& transactions) {
    cout << "\n======= TRANSACTION HISTORY =======\n";
    if (transactions.empty()) {
        cout << "No transactions found.\n";
        cout << "===================================\n";
        return;
    }

    cout << left << setw(10) << "Type"
         << setw(10) << "Amount"
         << setw(15) << "Category"
         << "Description\n";
    cout << "-----------------------------------\n";

    for (const auto& t : transactions) {
        cout << left << setw(10) << t.type
             << "$" << setw(9) << fixed << setprecision(2) << t.amount
             << setw(15) << t.category
             << t.description << endl;
    }
    cout << "===================================\n";
}

int main() {
    vector<Transaction> transactions;
    loadTransactions(transactions);

    cout << "\n=============== BindR ===============\n";
    cout << transactions.size() << " previous transactions loaded.\n";

    while (true) {
        cout << "\n1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Balance\n";
        cout << "4. View Transaction History\n";
        cout << "5. Exit\n";
        cout << "Select an option: ";

        int choice;
        cin >> choice;
        if (cin.fail()) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid option. Please try again." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1 || choice == 2) {
            Transaction t;
            t.type = (choice == 1) ? "income" : "expense";

            cout << "Enter amount: $";
            t.amount = getAmount();

            cout << "Enter category: ";
            std::getline(cin, t.category);

            cout << "Enter description: ";
            std::getline(cin, t.description);

            if (!saveTransaction(t)) {
                cerr << "Error saving transaction to "
                     << transactionFilePath().string() << endl;
            } else {
                transactions.push_back(t);
                cout << "Transaction added successfully!" << endl;
            }
        } else if (choice == 3) {
            viewbalance(transactions);
        } else if (choice == 4) {
            viewTransactions(transactions);
        } else if (choice == 5) {
            break;
        } else {
            cout << "Invalid option. Please try again." << endl;
        }
    }

    return 0;
}

