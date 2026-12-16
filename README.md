# Bank Management System

A console application built in C++ to practice file handling, structures, vectors, enums, and string parsing. It manages bank clients and basic account transactions through a menu-driven interface, with a login system and per-user permissions.

## Features

### Login
* Users log in with a username and password.
* Each user has a permission value that decides which menu options they can use.
* If a user lacks permission, an "Access Denied" message is shown.
* Logout returns to the login screen.

### Client Operations
* **Show Client List:** displays all clients in a formatted table.
* **Add New Client:** checks that the account number isn't already used.
* **Delete Client:** asks for confirmation before deleting.
* **Update Client Info:** asks for confirmation, then replaces the client's data.
* **Find Client:** searches by account number.

### Transactions
* **Deposit:** adds an amount to a client's balance.
* **Withdraw:** refuses amounts larger than the current balance.
* **Total Balance:** lists every client's balance and the total across all accounts.

### Manage Users
* List users
* Add a user (checks that the username isn't already used)
* Delete a user
* Update a user
* Find a user

## Permissions

Each permission is a bit value. A user's permission is the sum of the options they are given. `-1` means full access.

| Permission | Value |
|---|---|
| Show Client List | 1 |
| Add New Client | 2 |
| Delete Client | 4 |
| Update Client | 8 |
| Find Client | 16 |
| Transactions | 32 |
| Manage Users | 64 |
| Full access | -1 |


## Data Persistence

Data is saved automatically to text files, with fields separated by `\\`.

**Clients** are saved in `Client.text`:
```
A101\\1234\\Hla Alwadi\\0501234567\\1500.500000
```
Format: `AccountNumber\\PinCode\\Name\\Phone\\Balance`

**Users** are saved in `Users.txt`:
```
Hla\\1234\\-1
```
Format: `UserName\\Password\\Permissions`

## Getting Started

1. Create a `Users.txt` file next to the executable with a first admin user, for example:
   ```
   Admin\\1234\\-1
   ```
2. Build and run the project in Visual Studio (`Bank_01_07.sln`).
3. Log in with that user. Further users can be added from the **Manage Users** menu.


## Project Structure
* `main.cpp`: the application (clients, transactions, users, login, menus)

