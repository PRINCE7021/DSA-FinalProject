# AssetTrack — Quantitative Asset Valuation Index Engine

**B.Tech CSE 2025-29 | Data Structure & Algorithms with C++ | Semester II**
**Problem Statement #74**

## 1. Project Title

AssetTrack: A console-based financial portfolio tracking system that demonstrates
core Data Structures and Algorithms concepts through a realistic investment
firm use case.

## 2. Problem Statement

AssetTrack is built for an investment firm that needs to log client balances,
verify stock trading histories, and calculate total portfolio values in real
time. The original pain points were:

- Tracking investment transactions was slow and inconsistent.
- Dividend distribution calculations could not be reversed if errors were found.
- Capital allocation requests piled up randomly with no fairness guarantee.
- Finding a specific stock by its alphanumeric ticker took too long.
- There was no map of institutional equity swap connections, so finding
  the lowest-risk settlement path between two institutions was impossible.

## 3. Objectives

1. Maintain a fast, reliable ledger of client accounts and transactions.
2. Allow dividend payouts to be **rolled back** if an error is found.
3. Process capital allocation requests strictly in the order received (fairness).
4. Provide instant lookup of any asset using its ticker symbol.
5. Rank client accounts by total capital for risk monitoring.
6. Model institutional swap relationships as a graph.
7. Compute the lowest-risk settlement path between two institutions.
8. Suggest a smart allocation for new capital to improve portfolio diversification.

## 4. System Overview / Architecture

The project is split into independent modules, each backed by a specific
data structure, and tied together by a single menu-driven `main.cpp`.

```
AssetTrack/
├── include/
│   └── assettrack.h        # All class & struct declarations
├── src/
│   ├── ledger.cpp           # AssetBalanceLedger + DividendLog
│   ├── allocation_ticket.cpp# AllocationLine + TicketLookup
│   ├── sorter.cpp            # AccountSorter (merge sort)
│   ├── swap_network.cpp      # SwapNetwork + SettlementPath (Dijkstra)
│   ├── diversification.cpp   # DiversificationIndex (greedy)
│   └── main.cpp              # Menu-driven driver program
├── data/
│   └── sample_run.txt        # Sample input/output transcript
└── README.md
```

## 5. Data Structures and Algorithms Used

| Feature (from problem statement) | Data Structure / Algorithm | Why |
|---|---|---|
| Asset Balance | `unordered_map<string, ClientAccount>` (hash map) | O(1) average lookup of any account by ID, fast even with hundreds of clients |
| Dividend Log | `stack<DividendStep>` | LIFO order naturally matches "undo the most recent operation" |
| Allocation Line | `queue<AllocationRequest>` | FIFO guarantees requests are processed in the exact order submitted |
| Ticket Lookup | `unordered_map<string, AssetDetails>` (hash map) | O(1) average lookup of an asset by its alphanumeric ticker |
| Account Sorter | Merge Sort (custom, on `vector<ClientAccount>`) | Stable O(n log n) sort by total capital, descending |
| Swap Network | Graph (adjacency list, `unordered_map<string, list<pair<string,double>>>`) | Natural representation of institutions (nodes) and swap agreements (weighted edges) |
| Settlement Path | Dijkstra's Algorithm (with `priority_queue`) | Finds the lowest total-risk path between two institutions in a weighted graph |
| Diversification Index | Greedy Algorithm | At each step picks the sector/asset that most improves diversification right now, without re-evaluating the whole portfolio |

## 6. Implementation Approach

- **AssetBalanceLedger** stores every `ClientAccount` in a hash map keyed by
  account ID. Each account keeps a `vector<Transaction>` as its history.
  `totalCapital()` walks this history once to compute current capital
  (cash + net invested amount).

- **DividendLog** pushes a `DividendStep` (snapshot of the balance *before*
  the dividend was applied) onto a stack every time `distributeDividend()`
  runs. `rollbackLast()` pops the most recent step and restores that exact
  balance — giving a true undo, not just a reverse-calculation.

- **AllocationLine** is a plain `queue`. `submitRequest()` enqueues; 
  `processAll()` dequeues and applies requests one at a time, so the
  *first* request submitted is always the *first* one applied.

- **TicketLookup** is a hash map from ticker symbol (e.g. `"INFY"`) to
  `AssetDetails`. Both insertion and lookup are O(1) on average — no
  scanning of the full catalog.

- **AccountSorter** copies all accounts into a vector and runs a classic
  recursive merge sort, comparing by `totalCapital()` descending. Merge
  sort was chosen for guaranteed O(n log n) performance regardless of
  input order.

- **SwapNetwork** is an adjacency list (`unordered_map` of
  `list<pair<institution, riskWeight>>`). Since swap agreements are
  bilateral, each edge is added in both directions.

- **SettlementPath** runs Dijkstra's algorithm starting from the source
  institution, using a min-heap (`priority_queue`) keyed on accumulated
  risk. It stops early once the destination is popped, and reconstructs
  the path using a `prev[]` map.

- **DiversificationIndex** groups current holdings by sector, finds the
  sector with the *lowest* current investment (the most under-represented
  one), and then greedily picks the cheapest asset in that sector — this
  is the asset that best improves diversification right now.

## 7. Time and Space Complexity Analysis

| Module | Operation | Time Complexity | Space Complexity |
|---|---|---|---|
| AssetBalanceLedger | add / lookup account | O(1) average | O(n) for n accounts |
| AssetBalanceLedger | record transaction | O(1) amortized | O(t) for t transactions |
| DividendLog | distribute dividend | O(1) | O(1) per step (O(k) for k steps on stack) |
| DividendLog | rollback | O(1) | — |
| AllocationLine | submit / process | O(1) per request | O(q) for q queued requests |
| TicketLookup | add / lookup ticker | O(1) average | O(m) for m assets |
| AccountSorter | merge sort | O(n log n) | O(n) auxiliary |
| SwapNetwork | add institution / edge | O(1) amortized | O(V + E) |
| SettlementPath | Dijkstra | O((V + E) log V) | O(V) |
| DiversificationIndex | suggest allocation | O(h + m) (h = holdings, m = catalog size) | O(s) for s sectors |

## 8. Execution Steps

### Compile

```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o assettrack
```

### Run

```bash
./assettrack
```

The program pre-loads demo data (3 client accounts, 5 assets across 4
sectors, and a 5-institution swap network) and presents a numbered menu.
Enter the number corresponding to the action you want, then follow the
prompts.

## 9. Sample Inputs and Outputs

See `data/sample_run.txt` for a full transcript. A short excerpt:

**Menu choice 8 — Accounts sorted by total capital**
```
  Rank  AccountID   Client          TotalCapital
  ----  ----------  ---------------  ------------
     1      ACC002       Karan Shah  750000.00
     2      ACC001       Riya Mehta  500000.00
     3      ACC003        Aditi Rao  300000.00
```

**Menu choice 10 — Lowest-risk settlement path (HDFC → KOTAK)**
```
  Lowest risk score: 2.50
  Path: HDFC -> ICICI -> KOTAK
```

**Menu choice 3 then 4 — Dividend distribution and rollback**
```
  Cash Balance     : 359950   (after +5000 dividend)
  Rolled back dividend of 5000 for account ACC001 (ticker INFY)
  Cash Balance     : 354950   (restored to original)
```

## 10. Results and Observations

- The hash-map-based `AssetBalanceLedger` and `TicketLookup` made account
  and ticker lookups effectively instant regardless of how many accounts
  or assets were loaded — directly solving the "finding a specific stock
  takes too long" issue.
- The stack-based `DividendLog` made dividend rollback exact and reliable,
  because it restores a real snapshot rather than recomputing a reversed
  total.
- The queue-based `AllocationLine` guaranteed that allocation requests
  were always processed in submission order, removing the "pile up
  randomly" problem.
- Dijkstra's algorithm on the `SwapNetwork` correctly found the
  lowest-risk path between institutions (e.g., HDFC → ICICI → KOTAK with
  total risk 2.50, instead of the direct but riskier HDFC → SBI route).
- The greedy `DiversificationIndex` consistently steered new capital
  toward under-represented sectors, which is conceptually similar to how
  robo-advisory features in apps like Groww suggest rebalancing.

## 11. Conclusion

AssetTrack demonstrates how classical data structures — hash maps, stacks,
queues, graphs, and sorting/greedy/shortest-path algorithms — map directly
onto real financial portfolio problems. Each module addresses one specific
pain point from the problem statement, and together they form a working
(if simplified) analogue of features found in real platforms such as
Bloomberg Terminal (instant ticker lookup, account ranking) and Groww
(diversification suggestions, transaction history).

## 12. GitHub Repository Link

> Add your repository link here after pushing, e.g.
> `https://github.com/<your-username>/AssetTrack`
