#include "assettrack.h"
#include <iostream>
#include <iomanip>

// ------------------------------------------------------------
// AssetTrack - Quantitative Asset Valuation Index Engine
// B.Tech CSE 2025-29 | DSA-I with C++ | Semester II
//
// This program is a console-based simulation of a portfolio
// tracking system. It demonstrates how core data structures
// (hash maps, stacks, queues, graphs) solve the problems
// described in the project's problem statement.
// ------------------------------------------------------------

void seedDemoData(AssetBalanceLedger& ledger, TicketLookup& catalog, SwapNetwork& network) {
    // --- Client accounts (Asset Balance Ledger) ---
    ledger.addAccount("ACC001", "Riya Mehta", 500000);
    ledger.addAccount("ACC002", "Karan Shah", 750000);
    ledger.addAccount("ACC003", "Aditi Rao", 300000);

    // --- Asset catalog (Ticket Lookup) ---
    catalog.addAsset({"INFY", "Infosys Ltd.", 1450.50, 4.2e9, "Technology"});
    catalog.addAsset({"RELIANCE", "Reliance Industries", 2890.75, 6.7e9, "Energy"});
    catalog.addAsset({"HDFCBANK", "HDFC Bank Ltd.", 1620.10, 5.5e9, "Banking"});
    catalog.addAsset({"TCS", "Tata Consultancy Services", 3550.00, 3.7e9, "Technology"});
    catalog.addAsset({"SUNPHARMA", "Sun Pharma", 1180.25, 2.4e9, "Pharma"});

    // --- Swap network (institutions) ---
    network.addSwapAgreement("HDFC", "ICICI", 2.0);
    network.addSwapAgreement("ICICI", "AXIS", 1.5);
    network.addSwapAgreement("HDFC", "SBI", 4.0);
    network.addSwapAgreement("SBI", "AXIS", 1.0);
    network.addSwapAgreement("AXIS", "KOTAK", 3.0);
    network.addSwapAgreement("ICICI", "KOTAK", 0.5);

    // --- Some opening transactions ---
    Transaction t1{"INFY", "BUY", 100, 1450.50, 145050};
    Transaction t2{"HDFCBANK", "BUY", 50, 1620.10, 81005};
    ledger.recordTransaction("ACC001", t1);
    ledger.recordTransaction("ACC002", t2);
}

void printMenu() {
    std::cout << "\n========== AssetTrack Menu ==========\n";
    std::cout << " 1. View account (Asset Balance)\n";
    std::cout << " 2. Record a transaction\n";
    std::cout << " 3. Distribute dividend\n";
    std::cout << " 4. Rollback last dividend\n";
    std::cout << " 5. Submit capital allocation request\n";
    std::cout << " 6. Process allocation queue\n";
    std::cout << " 7. Look up asset by ticker\n";
    std::cout << " 8. Show accounts sorted by total capital\n";
    std::cout << " 9. Show swap network\n";
    std::cout << "10. Find lowest-risk settlement path\n";
    std::cout << "11. Suggest diversification allocation\n";
    std::cout << " 0. Exit\n";
    std::cout << "======================================\n";
    std::cout << "Choice: ";
}

int main() {
    AssetBalanceLedger ledger;
    DividendLog divLog;
    AllocationLine allocLine;
    TicketLookup catalog;
    SwapNetwork swapNetwork;

    seedDemoData(ledger, catalog, swapNetwork);

    std::cout << "===========================================\n";
    std::cout << " AssetTrack - Asset Valuation Index Engine\n";
    std::cout << " (Demo data has been pre-loaded)\n";
    std::cout << "===========================================\n";

    int choice = -1;
    while (choice != 0) {
        printMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string id;
                std::cout << "Enter account ID (e.g., ACC001): ";
                std::cin >> id;
                ledger.printAccount(id);
                break;
            }
            case 2: {
                std::string id, ticker, type;
                double qty, price;
                std::cout << "Account ID: "; std::cin >> id;
                std::cout << "Ticker: "; std::cin >> ticker;
                std::cout << "Type (BUY/SELL): "; std::cin >> type;
                std::cout << "Quantity: "; std::cin >> qty;
                std::cout << "Price per unit: "; std::cin >> price;

                Transaction t{ticker, type, qty, price, qty * price};
                ledger.recordTransaction(id, t);
                std::cout << "  Transaction recorded.\n";
                break;
            }
            case 3: {
                std::string id, ticker;
                double amount;
                std::cout << "Account ID: "; std::cin >> id;
                std::cout << "Ticker: "; std::cin >> ticker;
                std::cout << "Dividend amount: "; std::cin >> amount;
                divLog.distributeDividend(ledger, id, ticker, amount);
                std::cout << "  Dividend distributed.\n";
                break;
            }
            case 4: {
                divLog.rollbackLast(ledger);
                break;
            }
            case 5: {
                AllocationRequest req;
                std::cout << "Request ID: "; std::cin >> req.requestId;
                std::cout << "Account ID: "; std::cin >> req.accountId;
                std::cout << "Ticker: "; std::cin >> req.ticker;
                std::cout << "Amount: "; std::cin >> req.amount;
                allocLine.submitRequest(req);
                std::cout << "  Request queued.\n";
                break;
            }
            case 6: {
                allocLine.processAll(ledger);
                break;
            }
            case 7: {
                std::string ticker;
                std::cout << "Enter ticker (e.g., INFY): ";
                std::cin >> ticker;
                catalog.printAsset(ticker);
                break;
            }
            case 8: {
                std::vector<ClientAccount> sorted = AccountSorter::sortByCapital(ledger);
                std::cout << "\n  Rank  AccountID   Client          TotalCapital\n";
                std::cout << "  ----  ----------  ---------------  ------------\n";
                int rank = 1;
                for (const auto& acc : sorted) {
                    std::cout << "  " << std::setw(4) << rank++ << "  "
                              << std::setw(10) << acc.accountId << "  "
                              << std::setw(15) << acc.clientName << "  "
                              << std::fixed << std::setprecision(2) << acc.totalCapital() << "\n";
                }
                break;
            }
            case 9: {
                std::cout << "\n  Institutional Swap Network:\n";
                swapNetwork.printNetwork();
                break;
            }
            case 10: {
                std::string src, dst;
                std::cout << "Source institution: "; std::cin >> src;
                std::cout << "Destination institution: "; std::cin >> dst;

                auto result = SettlementPath::findLowestRiskPath(swapNetwork, src, dst);
                if (result.second < 0) {
                    std::cout << "  No settlement path found between " << src << " and " << dst << ".\n";
                } else {
                    std::cout << "  Lowest risk score: " << result.second << "\n";
                    std::cout << "  Path: ";
                    for (size_t i = 0; i < result.first.size(); i++) {
                        std::cout << result.first[i];
                        if (i != result.first.size() - 1) std::cout << " -> ";
                    }
                    std::cout << "\n";
                }
                break;
            }
            case 11: {
                // Build a simple holdings map from ACC001's history for the demo
                std::unordered_map<std::string, double> holdings;
                ClientAccount* acc = ledger.getAccount("ACC001");
                if (acc) {
                    for (const auto& t : acc->history) {
                        if (t.type == "BUY") holdings[t.ticker] += t.amount;
                        else if (t.type == "SELL") holdings[t.ticker] -= t.amount;
                    }
                }

                double newCapital;
                std::cout << "New capital to allocate (for ACC001): ";
                std::cin >> newCapital;

                std::string suggestion = DiversificationIndex::suggestAllocation(holdings, catalog, newCapital);
                std::cout << "  Suggested allocation: " << suggestion;
                AssetDetails* details = catalog.lookup(suggestion);
                if (details) {
                    std::cout << " (" << details->companyName << ", sector: " << details->sector << ")";
                }
                std::cout << "\n";
                break;
            }
            case 0:
                std::cout << "Exiting AssetTrack. Goodbye!\n";
                break;
            default:
                std::cout << "  Invalid choice, try again.\n";
        }
    }

    return 0;
}
