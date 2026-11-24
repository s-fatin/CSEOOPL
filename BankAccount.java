
class BankAccount {
    // 1. Attributes (Encapsulated with private)
    private String accountHolder;
    private String accountNumber;
    private double balance;
    private boolean isActive;

    // Used to generate a different account number for each new account
    private static long nextAccountNumber = 1000001;

    // 2. Constructor
    BankAccount(String name, double initialBalance) {
        accountHolder = name;
        accountNumber = String.valueOf(nextAccountNumber++);

        // Logical check: Prevent negative starting balance
        if (initialBalance >= 0) {
            balance = initialBalance;
        } else {
            balance = 0;
            System.out.println("Invalid initial balance. Set to $0.0");
        }
        isActive = true;
    }

    // Return the generated account number
    String getAccountNumber() {
        return accountNumber;
    }

    // 3. Method with Logical Validation (Deposit)
    void deposit(double amount) {
        // Logical AND (&&): Account must be active AND amount must be positive
        if (isActive && amount > 0) {
            balance += amount;
            System.out.println("Success: Deposited $" + amount);
        } else {
            System.out.println("Error: Deposit amount must be greater than $0.");
        }
    }

    // 4. New Method with Logical Operations (Withdraw)
    void withdraw(double amount) {
        // Check multiple conditions using &&
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            System.out.println("Success: Withdrew $" + amount);
        } else if (amount > balance) {
            System.out.println("Declined: Insufficient funds! Current balance: $" + balance);
        } else {
            System.out.println("Error: Invalid withdrawal amount.");
        }
    }

    // 5. Display Method (Console + Optional GUI)
    String getDetails() {
        return "Account Number: " + accountNumber
                + " | Account Holder: " + accountHolder
                + " | Current Balance: $" + balance;
    }
}
