# Liskov Substitution Principle (LSP)

## Signature Rule

> A subtype must provide methods with a compatible signature to those defined by its supertype, so that the subtype can be used wherever the supertype is expected without breaking the client code.

### Sub-rules of the Signature Rule

The Signature Rule consists of the following sub-rules:

#### 1. Method Argument Rule

> Subtype method arguments can be identical or wider than the supertype.

Java enforces this by requiring the same method signature for overrides.

#### 2. Return Type Rule

> A subtype's overridden method may return the same type or a narrower subtype of the supertype's return type, allowing the subtype to remain safely substitutable for the supertype.

#### 3. Exception Rule

> When a subclass overrides a method, it must not introduce a broader or additional checked exception than the parent method allows. It may throw the same, fewer, or narrower checked exceptions.

> Unchecked exceptions (`RuntimeException` and its subclasses) are not restricted by this overriding rule.

---

## Relationship

```text
Signature Rule
│
├── Method Argument Rule
├── Return Type Rule
└── Exception Rule