# Liskov Substitution Principle (LSP)

## Definition

> “Objects of a **superclass** should be replaceable with objects of its **subclasses** without affecting the correctness of the program.”

- **Subclass** → must honor everything the parent's contract promises
- **Client code** → should never need to check the concrete type or catch "not supported" errors

## Signs of an LSP Violation

- A subclass throws `UnsupportedOperationException` (or similar) for an inherited method
- A subclass overrides a method to do nothing
- Client code uses `instanceof` / type checks or `try/catch` to handle specific subclasses

## Example: Bank Accounts

> **Naming note:** The images use older names. `FixedDepositAccount` in the images is `FixedTermAccount` in the code, and `NonWithdrawableAccount` is `DepositableAccount`. The base type describes what every account **can** do (deposit), so `WithdrawableAccount extends DepositableAccount` reads correctly.

### LSP Violated

![LSP Violated](images/lsp_violated.png)

- A single `Account` interface declares both `deposit()` and `withdraw()`.
- `FixedTermAccount` can't support withdrawals, so it throws an exception.
- `BankClient` assumes every `Account` can withdraw, so it breaks (or has to catch the exception).



### LSP Followed

![LSP Followed](images/lsp_followed.png)

- The contract is split into two interfaces:
  - `DepositableAccount` → `deposit()`
  - `WithdrawableAccount extends DepositableAccount` → adds `withdraw()`
- `SavingAccount` and `CurrentAccount` implement `WithdrawableAccount`.
- `FixedTermAccount` implements only `DepositableAccount`.
- `BankClient` only calls `withdraw()` on accounts that actually support it, so any subclass can be substituted safely.


