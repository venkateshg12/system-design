# LSP Rules

These rules are guidelines used to check whether a subclass truly follows the **Liskov Substitution Principle**.

## 📑 Table of Contents

| Rule | What it protects |
| --- | --- |
| [Signature Rule](#1-signature-rule) | The **interface** (method signatures) |
| [Property Rule](#2-property-rule) | The **state** (properties, constraints, invariants) |
| [Method Rule](#3-method-rule) | The **behavior** (method contracts) |

---

## 1. Signature Rule

> A subtype must provide methods with a compatible signature to those defined by its supertype, so that the subtype can be used wherever the supertype is expected without breaking the client code.

It mainly covers:

| Aspect | Meaning |
| --- | --- |
| **Method arguments** | What the method accepts |
| **Return type** | What the method returns |
| **Exceptions** | What exceptions the method may throw |

---

## 2. Property Rule

> Any property or condition that is guaranteed to be true for objects of the parent class must also remain true when a subclass object is used in place of the parent.

---

## 3. Method Rule

> A subclass's overridden method must not require more than the parent method requires (preconditions) and must not guarantee less than the parent method guarantees (postconditions).

---


