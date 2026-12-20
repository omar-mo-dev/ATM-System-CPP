# ATM System – C++

A console-based ATM simulation developed using C++. The application provides account authentication and essential banking operations, allowing clients to manage their balances, perform transactions, and update their PIN codes.

## Features

- Client Authentication: Allows clients to log in using their account numbers and PIN codes.
- Quick Withdraw: Provides predefined withdrawal amounts ranging from 20 to 1000.
- Normal Withdraw: Allows clients to withdraw custom amounts in multiples of 5.
- Deposit: Enables clients to add funds to their accounts.
- Money Transfer: Supports transferring funds between existing client accounts.
- Balance Inquiry: Displays the current account balance.
- PIN Code Management: Allows clients to change their PIN codes after verifying the current one.
- Account Locking: Blocks access after five consecutive failed login attempts or incorrect PIN attempts during PIN changes.
- Data Persistence: Saves updated client records to a text file.
- Transaction Confirmation: Requires user confirmation before executing financial transactions.

## Edge Cases & Validation

- Numeric Input Validation: Handles non-numeric input and requests valid numeric values.
- Menu Selection Validation: Ensures menu selections fall within the available options.
- Amount Validation: Prevents zero and negative transaction amounts.
- Balance Validation: Prevents withdrawals and transfers that exceed the available account balance.
- Account Validation: Rejects transfers to nonexistent accounts or the currently logged-in account.
- Withdrawal Validation: Requires normal withdrawal amounts to be multiples of 5.
- Authentication Attempts: Locks access after five failed login attempts.
- Transaction Cancellation: Allows clients to cancel transactions before execution.
- PIN Verification: Requires the current PIN code to be entered correctly before changing it.

## Code Organization & Architecture

The project is implemented in a single C++ source file, with functionality organized into separate functions and data structures.

### Main

- ATMSystem.cpp: Contains the main entry point, authentication process, ATM menu, banking operations, and file handling logic.

### Core Components

- enMenuOptions: Enumeration representing the available ATM menu operations.
- stClient: Structure storing client account information, including account number, PIN code, name, phone number, and account balance.
- Authentication Functions: Handle client login, account lookup, PIN verification, and failed login attempts.
- Transaction Functions: Manage deposits, withdrawals, quick withdrawals, and money transfers.
- File Handling Functions: Load client records from a text file and save updated account information.
- Input Validation Functions: Validate numeric input, menu selections, and transaction amounts.
- Screen Functions: Display ATM menus, transaction screens, and account-related messages.

## Implementation Details

- Uses structures to organize client account information.
- Uses enumerations to represent ATM menu options.
- Uses std::vector to store and manage client records in memory.
- Uses separate functions to handle authentication, account management, and financial transactions.
- Uses file streams (fstream) to read and write client records.
- Implements custom string serialization and parsing using delimiter-based records.
- Uses account number lookup to identify clients and locate transfer destinations.
- Updates both sender and recipient balances during money transfers.
- Uses confirmation prompts before committing financial transactions.
- Uses Windows console commands to clear the screen, change console colors, and provide navigation controls.

## Data Storage

- ClientRecords.txt: Stores client account records, including account numbers, PIN codes, client names, phone numbers, and account balances.
- Uses a custom delimiter (#//#) to separate client record fields.
- Loads client records into a vector when the application starts.
- Saves updated records to the file after successful transactions and PIN changes.

## Technologies & Tools

- C++
- C++ Standard Library
- Console-Based Application
- Windows Console Commands

## Requirements

- Windows operating system.
- A compatible C++ compiler.
- A console environment that supports the Windows commands used by the application.
- A ClientRecords.txt file containing valid client records in the expected format.

## Installation & How to Run

1. Clone or download the repository.
2. Open the project in a compatible C++ development environment.
3. Ensure that ClientRecords.txt is available in the application's working directory and contains valid client records.
4. Compile the ATMSystem.cpp source file.
5. Run the generated executable.
6. Log in using an existing account number and PIN code.

## Usage

1. Launch the application.
2. Enter your account number and PIN code to log in.
3. Select an operation from the ATM main menu.
4. Follow the instructions for the selected transaction.
5. Confirm or cancel transactions when prompted.
6. Return to the main menu to perform additional operations.
7. Select Logout to end the current session and return to the login screen.

