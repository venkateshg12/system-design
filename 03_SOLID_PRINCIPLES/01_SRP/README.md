# Single Responsibility Principle (SRP)

## Definition

The Single Responsibility Principle states that a class should have one and only one responsibility, meaning it should have only one reason to change.

## Example

When we take up the example of a shopping cart, it actually contains `printInvoice`, `saveToDB`, all of that in a single class only — which violates the Single Responsibility Principle.

### SRP Violated

![SRP Violated](images/srp_violated.png)

### SRP Followed

![SRP Followed](images/srp_follow.png)

## Why Does It Matter?

What will happen if it violates SRP? What is the problem of having multiple responsibilities in a single class?

### ❌ SRP Violated — Consequences

If you don't follow SRP and keep adding unrelated responsibilities, you tend to get:

```mermaid
flowchart TD
    A["1. High coupling"] --> B["2. Changes ripple into unrelated functionality"]
    B --> C["3. Testing becomes harder"]
    C --> D["4. Changes become riskier"]
    D --> E["5. Classes become large and difficult to understand"]
    E --> F["6. Code reviews become harder"]
    F --> G["7. Multiple developers conflict on the same class"]
    G --> H["8. Reuse becomes harder"]
    H --> I["9. Maintenance becomes harder"]

    style A fill:#ea4335,color:#fff,stroke:#a52714
    style B fill:#ea4335,color:#fff,stroke:#a52714
    style C fill:#fb8c00,color:#fff,stroke:#c25e00
    style D fill:#fb8c00,color:#fff,stroke:#c25e00
    style E fill:#fb8c00,color:#fff,stroke:#c25e00
    style F fill:#fb8c00,color:#fff,stroke:#c25e00
    style G fill:#fb8c00,color:#fff,stroke:#c25e00
    style H fill:#fb8c00,color:#fff,stroke:#c25e00
    style I fill:#a52714,color:#fff,stroke:#6c1a0d
```

- **1. High coupling** — High coupling means one class/module depends heavily on the internal details or implementation of another class/module, so changes in one can require changes in or affect the other.
- **2. Changes ripple into unrelated functionality** — A small change in one part of the system causes changes or possible breakage in other parts of the system.

### ✅ SRP Followed — The Real Purpose

When each class has a single responsibility:

```mermaid
flowchart TD
    A[ONE requirement changes] --> B[MINIMUM necessary code changes]
    B --> C[MINIMUM unintended side effects]
    C --> D[Easier testing]
    D --> E[Easier maintenance]

    style A fill:#4c8bf5,color:#fff,stroke:#2f5db3
    style B fill:#4c8bf5,color:#fff,stroke:#2f5db3
    style C fill:#4c8bf5,color:#fff,stroke:#2f5db3
    style D fill:#34a853,color:#fff,stroke:#1e7e34
    style E fill:#34a853,color:#fff,stroke:#1e7e34
```
