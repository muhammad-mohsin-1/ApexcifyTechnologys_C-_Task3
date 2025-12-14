
                              BANKING SYSTEM 


Version:   1.0 (Strict Logic Edition)
Language:  C++
Platform:  Windows (Required for Color/Sound)
Storage:   Individual Text Files (e.g., bank_ali.txt)

[ PROJECT OVERVIEW ]
--------------------------------------------------------------------------------
This is a console-based Banking System designed with a focus on data persistence
and strict input validation. Unlike basic programs, this system prevents crashes
caused by invalid inputs (like entering text where numbers are expected) and 
stores user data in formatted text files.

[ KEY FEATURES ]
--------------------------------------------------------------------------------
1. Robust Input Validation (Crash-Proof):
   - Users cannot crash the system by entering text (e.g., "1abc") in numeric fields.
   - Negative numbers are blocked for deposits/transfers.
   - Smart buffer clearing ensures smooth navigation.

2. One-User-One-File Storage:
   - Each customer has their own file (e.g., "bank_username.txt").
   - Data is saved in a human-readable format with "Keys" and "Values".
     Example:
     BALANCE  : 5000.00
     [TRANSACTION HISTORY]
     2025-12-15|Deposit|500.00

3. Full Banking Functionality:
   - Deposit & Withdraw money.
   - Fund Transfer (Send money to other registered users).
   - View Transaction History (Date | Type | Amount).

4. User Experience (UX):
   - "Back" Option: Enter '0' at any prompt to go back (never get stuck).
   - Audio/Visual Feedback: Red text + Beep for errors, Green text for success.

[ CLASS STRUCTURE ]
--------------------------------------------------------------------------------
1. Class Transaction:
   - Stores date, type (Deposit/Withdraw), and amount.
   - Formats data for file storage.

2. Class Account:
   - Manages current balance.
   - Holds a vector list of all past Transactions.

3. Class Customer:
   - Handles Authentication (Login/Register).
   - Manages File Loading and Saving logic.

[ HOW TO USE ]
--------------------------------------------------------------------------------
1. Registration:
   - Select Option 1.
   - Enter a unique username.
   - Enter a password.
   - A file is created automatically with a $0.00 balance.

2. Login:
   - Select Option 2.
   - Enter credentials to access the Dashboard.

3. Dashboard Actions:
   - Deposit: Add money to your file.
   - Withdraw: Remove money (checks for sufficient funds).
   - Transfer: Enter recipient's username. The system instantly updates 
     BOTH your file and the recipient's file.
   - History: View a log of all your actions.

[ TECHNICAL REQUIREMENTS ]
--------------------------------------------------------------------------------
* Operating System: Windows (Uses <windows.h> for Colors and Beep).
* Compiler: Any Standard C++ Compiler (Dev-C++, MinGW, Visual Studio).

[ FILE LIST ]
--------------------------------------------------------------------------------
* Task_4_Banking.cpp  : Main source code.
* Task_4_README.txt   : Documentation.
* bank_user.txt       : (Auto-generated) User data files.

Developed by [Muhammad Mohsin / Apexify Technologies]