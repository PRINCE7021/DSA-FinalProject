#include "assettrack.h"
#include <iostream>

// ------------------------------------------------------------
// ClientAccount
// ------------------------------------------------------------
double ClientAccount::totalCapital() const {
    // For this project we approximate total capital as cash balance
    // plus the amount invested across all BUY transactions minus SELLs.
    // (A real system would multiply quantity by live market price.)
    double total = cashBalance;
    for (const auto& t : history) {
        if (t.type == "BUY") total += t.amount;   // value held in this asset
        else if (t.type == "SELL") total -= t.amount;
    }
    return total;
}

// ------------------------------------------------------------
// AssetBalanceLedger
// ------------------------------------------------------------
void AssetBalanceLedger::addAccount(const std::string& accountId, const std::string& clientName, double openingBalance) {
    ClientAccount acc;
    acc.accountId = accountId;
    acc.clientName = clientName;
    acc.cashBalance = openingBalance;
    accounts[accountId] = acc; // unordered_map -> O(1) average insert
}

void AssetBalanceLedger::recordTransaction(const std::string& accountId, const Transaction& txn) {
    auto it = accounts.find(accountId);
    if (it == accounts.end()) {
        std::cout << "  [Error] Account " << accountId << " not found.\n";
        return;
    }
    it->second.history.push_back(txn);

    if (txn.type == "BUY") {
        it->second.cashBalance -= txn.amount;
    } else if (txn.type == "SELL") {
        it->second.cashBalance += txn.amount;
    }
}

ClientAccount* AssetBalanceLedger::getAccount(const std::string& accountId) {
    auto it = accounts.find(accountId); // average O(1) hash lookup
    if (it == accounts.end()) return nullptr;
    return &(it->second);
}

void AssetBalanceLedger::printAccount(const std::string& accountId) const {
    auto it = accounts.find(accountId);
    if (it == accounts.end()) {
        std::cout << "  Account " << accountId << " not found.\n";
        return;
    }
    const ClientAccount& acc = it->second;
    std::cout << "  Account: " << acc.accountId << " (" << acc.clientName << ")\n";
    std::cout << "  Cash Balance     : " << acc.cashBalance << "\n";
    std::cout << "  Total Capital    : " << acc.totalCapital() << "\n";
    std::cout << "  Transaction Count: " << acc.history.size() << "\n";
}

std::unordered_map<std::string, ClientAccount>& AssetBalanceLedger::getAllAccounts() {
    return accounts;
}

// ------------------------------------------------------------
// DividendLog (stack based undo)
// ------------------------------------------------------------
void DividendLog::distributeDividend(AssetBalanceLedger& ledger,
                                      const std::string& accountId,
                                      const std::string& ticker,
                                      double amount) {
    ClientAccount* acc = ledger.getAccount(accountId);
    if (!acc) {
        std::cout << "  [Error] Cannot pay dividend, account " << accountId << " missing.\n";
        return;
    }

    DividendStep step;
    step.accountId = accountId;
    step.ticker = ticker;
    step.amountCredited = amount;
    step.balanceBeforeOp = acc->cashBalance; // snapshot before change

    acc->cashBalance += amount;
    opStack.push(step); // push onto stack so it can be undone later
}

bool DividendLog::rollbackLast(AssetBalanceLedger& ledger) {
    if (opStack.empty()) {
        std::cout << "  Nothing to rollback.\n";
        return false;
    }

    DividendStep last = opStack.top();
    opStack.pop();

    ClientAccount* acc = ledger.getAccount(last.accountId);
    if (acc) {
        acc->cashBalance = last.balanceBeforeOp; // restore pre-dividend balance
        std::cout << "  Rolled back dividend of " << last.amountCredited
                  << " for account " << last.accountId
                  << " (ticker " << last.ticker << ")\n";
    }
    return true;
}

int DividendLog::pendingSteps() const {
    return static_cast<int>(opStack.size());
}
