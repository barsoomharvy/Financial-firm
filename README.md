# Financial Firm Transaction Processor

A C++ simulation of a small investment firm's back office. It loads client accounts into a **binary search tree**, reads a day's transactions into a **queue**, processes them in order, and prints each client's transaction history and an end-of-day balance report.

Each client has 10 funds:

| # | Fund | # | Fund |
|---|---|---|---|
| 0 | Money Market | 5 | Capital Value Fund |
| 1 | Prime Money Market | 6 | Growth Equity Fund |
| 2 | Long-Term Bond | 7 | Growth Index Fund |
| 3 | Short-Term Bond | 8 | Value Fund |
| 4 | 500 Index Fund | 9 | Value Stock Index |

A withdrawal that would overdraw a Money Market fund (0 or 1) is covered from the paired fund when possible. Bond funds (2 and 3) work the same way.

## Build and run

```sh
make          # builds ./firm
./firm        # runs with the sample data in data/
./firm my-accounts.txt my-transactions.txt
```

## Input formats

**Accounts** (`data/accounts.txt`): one client per line, with last name, first name, 4-digit client ID, and the 10 starting fund balances.

```
mouse mickey    1234 20500 1000 0 0 0 0 500 0 0 0
```

**Transactions** (`data/transactions.txt`): an account number is the 4-digit client ID followed by the fund digit, so `12341` is client 1234, Prime Money Market.

| Command | Example | Meaning |
|---|---|---|
| `D` | `D 12341 100` | Deposit $100 into account 12341 |
| `W` | `W 12340 20` | Withdraw $20 from account 12340 |
| `M` | `M 12341 1000 30002` | Move $1000 from 12341 to 30002 (can be another client) |
| `H` | `H 1234` | Print client 1234's transaction history |

Invalid commands, unknown client IDs and insufficient funds are reported, and processing continues.

## Sample output

```
History of transactions for client mickey mouse, Client ID = 1234
Type      Amount    Detail
--------- --------- -----------------
Deposit    $    100 into Prime Money Market
Move       $   1000 from Prime Money Market to Long-Term Bond for client 30002
Withdraw   $     20 from Money Market
...
1234 mickey mouse
Initial Balances:  20500  1000     0     0     0     0   500     0     0     0
Final Balances:    20480   100   500     0     0     0   500     0     0     0
```

## Design

| Class | Role |
|---|---|
| `Manager` | Builds the tree and queue from the input files, runs the queue, prints the report |
| `BSTree` | Binary search tree of `Account*`, ordered by client ID, for O(log n) lookups |
| `Account` | Client name, ID and 10 fund balances; applies deposits, withdrawals and moves; keeps its own history |
| `Action` | One parsed transaction; finds the account(s) it needs in the tree and performs itself |
