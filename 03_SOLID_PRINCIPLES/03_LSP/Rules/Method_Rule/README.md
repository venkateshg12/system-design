## Method Rule

> A subclass's overridden method must not require more than the parent method requires (preconditions) and must not guarantee less than the parent method guarantees (postconditions).

### Sub-rules of the Method Rule

#### 1. Preconditions

> A precondition is a condition that must be satisfied before a method can be executed.

**Rule:**

> Subclasses can weaken the precondition but cannot strengthen it.

#### 2. Postconditions

> A postcondition is a condition that must be satisfied after a method is executed.

**Rule:**

> Subclasses can strengthen the postcondition but cannot weaken it.

---

### Relationship

```text
Method Rule
│
├── Preconditions
│   └── Can be weakened, but cannot be strengthened
│
└── Postconditions
    └── Can be strengthened, but cannot be weakened