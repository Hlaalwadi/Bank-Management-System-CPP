# Bank Management System

A console application I built in C++ to practice file handling, structures, vectors, and string parsing. It allows you to manage bank clients and handle basic account transactions through a simple menu interface.

## Features

* **Client Operations:**
  * View a list of all bank clients in a formatted table
  * Add a new client (checks if the account number is already taken)
  * Search for a client by account number
  * Update client details
  * Delete a client

* **Transaction Menu:**
  * Deposit money into an account
  * Withdraw money (prevents withdrawing more than the current balance)
  * View total balances across all accounts

## Data Persistence

All client data is automatically saved to a local text file (`Clients.txt`) using `\\` to separate fields, like this:
`A101\\1234\\Hla Alwadi\\0501234567\\1500.5`
