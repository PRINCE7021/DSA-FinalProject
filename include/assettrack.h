#ifndef ASSETTRACK_H
#define ASSETTRACK_H

#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <stack>
#include <queue>
#include <list>

// ------------------------------------------------------------
// Basic data records
// ------------------------------------------------------------

// One transaction made by a client (buy/sell of some asset)
struct Transaction {
    std::string ticker;
    std::string type;      // "BUY" or "SELL"
    double quantity;
    double price;
    double amount;         // quantity * price
};

// A client account holding cash + a transaction history
struct ClientAccount {
    std::string accountId;
    std::string clientName;
    double cashBalance;
    std::vector<Transaction> history;

    double totalCapital() const; // cash + value of all current holdings (approx)
};

// Details of a single asset / stock
struct AssetDetails {
    std::string ticker;
    std::string companyName;
    double currentPrice;
    double sharesOutstanding;
    std::string sector;
};

// A single step in a dividend distribution (used for rollback)
struct DividendStep {
    std::string accountId;
    std::string ticker;
    double amountCredited;
    double balanceBeforeOp; // account balance before this step, for restore
};

// A capital allocation request waiting to be processed
struct AllocationRequest {
    std::string requestId;
    std::string accountId;
    std::string ticker;
    double amount;
};

// ------------------------------------------------------------
// 1. Asset Balance Ledger  (hash map of accounts)
// ------------------------------------------------------------
class AssetBalanceLedger {
private:
    std::unordered_map<std::string, ClientAccount> accounts;

public:
    void addAccount(const std::string& accountId, const std::string& clientName, double openingBalance);
    void recordTransaction(const std::string& accountId, const Transaction& txn);
    ClientAccount* getAccount(const std::string& accountId); // O(1) lookup
    void printAccount(const std::string& accountId) const;
    std::unordered_map<std::string, ClientAccount>& getAllAccounts();
};

// ------------------------------------------------------------
// 2. Dividend Log (stack based, supports rollback)
// ------------------------------------------------------------
class DividendLog {
private:
    std::stack<DividendStep> opStack;

public:
    void distributeDividend(AssetBalanceLedger& ledger,
                             const std::string& accountId,
                             const std::string& ticker,
                             double amount);

    bool rollbackLast(AssetBalanceLedger& ledger); // undo most recent dividend step
    int pendingSteps() const;
};

// ------------------------------------------------------------
// 3. Allocation Line (FIFO queue of allocation requests)
// ------------------------------------------------------------
class AllocationLine {
private:
    std::queue<AllocationRequest> requestQueue;

public:
    void submitRequest(const AllocationRequest& req);
    void processAll(AssetBalanceLedger& ledger);
    bool empty() const;
};

// ------------------------------------------------------------
// 4. Ticket Lookup (hash map ticker -> AssetDetails)
// ------------------------------------------------------------
class TicketLookup {
private:
    std::unordered_map<std::string, AssetDetails> catalog;

public:
    void addAsset(const AssetDetails& asset);
    AssetDetails* lookup(const std::string& ticker); // O(1)
    void printAsset(const std::string& ticker) const;
    const std::unordered_map<std::string, AssetDetails>& getCatalog() const;
};

// ------------------------------------------------------------
// 5. Account Sorter (sort accounts by total capital - merge sort)
// ------------------------------------------------------------
class AccountSorter {
public:
    // Returns accounts sorted descending by totalCapital()
    static std::vector<ClientAccount> sortByCapital(AssetBalanceLedger& ledger);

private:
    static void mergeSort(std::vector<ClientAccount>& accs, int left, int right);
    static void merge(std::vector<ClientAccount>& accs, int left, int mid, int right);
};

// ------------------------------------------------------------
// 6. Swap Network (graph of institutions, weighted edges = risk)
// ------------------------------------------------------------
class SwapNetwork {
private:
    // adjacency list: institution -> list of (neighbor, riskWeight)
    std::unordered_map<std::string, std::list<std::pair<std::string, double>>> adjList;

public:
    void addInstitution(const std::string& name);
    void addSwapAgreement(const std::string& instA, const std::string& instB, double riskWeight);
    void printNetwork() const;
    const std::unordered_map<std::string, std::list<std::pair<std::string, double>>>& getAdjList() const;
};

// ------------------------------------------------------------
// 7. Settlement Path (Dijkstra over SwapNetwork)
// ------------------------------------------------------------
class SettlementPath {
public:
    // returns the lowest-risk path and total risk score
    static std::pair<std::vector<std::string>, double> findLowestRiskPath(
        const SwapNetwork& network,
        const std::string& source,
        const std::string& destination);
};

// ------------------------------------------------------------
// 8. Diversification Index (greedy allocation suggestion)
// ------------------------------------------------------------
class DiversificationIndex {
public:
    // Given current holdings (ticker -> invested amount) and available assets,
    // greedily picks the asset/sector that least overlaps with current holdings.
    static std::string suggestAllocation(
        const std::unordered_map<std::string, double>& currentHoldings,
        const TicketLookup& catalog,
        double newCapital);
};

#endif // ASSETTRACK_H
