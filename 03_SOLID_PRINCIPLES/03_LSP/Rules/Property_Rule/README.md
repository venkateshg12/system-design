## Property Rule

> Any property or condition that is guaranteed to be true for objects of the parent class must also remain true when a subclass object is used in place of the parent.

### Sub-rules of the Property Rule

The Property Rule consists of the following two sub-rules:

#### 1. Class Invariants

> A subclass must preserve all invariants of its parent class; it may maintain them or add stronger invariants, but it must never violate or weaken the parent's invariants.

**Invariant:**

> An invariant is a condition that must always remain true for an object throughout its lifetime.

**Key Principle:**

> A child can maintain or strengthen the parent's invariant, but it must never weaken or violate it.

#### 2. History Constraints

> A subtype must not allow state changes that would be impossible or forbidden for the supertype.

In other words:

> The subtype must preserve the kinds of state changes allowed by the parent's object history.

---

### Relationship

```text
Property Rule
│
├── Class Invariants
└── History Constraints