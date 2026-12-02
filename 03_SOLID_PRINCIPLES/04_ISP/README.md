# Interface Segregation Principle (ISP)

> **Clients should not be forced to depend on or implement methods they do not need**; therefore, many small, client-specific interfaces are better than one large, general-purpose interface.

- **Question ISP asks:** Is this interface **too big** for the classes and code that use it?
- **Signs of a violation:** classes implementing methods that throw `UnsupportedOperationException` or do nothing; a client depending on a large interface when it only calls one or two methods.
- **Fix:** split the large interface into smaller, focused interfaces.

## Example 1: Shapes

### ISP Violated
![ISP Violated](./images/isp_violated.png)

- A single `Shape` interface declares both `area()` and `volume()`.
- `Square` and `Rectangle` are 2D shapes, but they are **forced** to implement `volume()`, so they throw an exception.

### ISP Followed
![ISP Followed](./images/isp_followed.png)

- `Shape` holds only what **every** shape has: `area()`.
- `TwoDimensionalShape extends Shape` adds nothing (2D shapes need only `area()`).
- `ThreeDimensionalShape extends Shape` adds `volume()`.
- `Square` and `Rectangle` implement `TwoDimensionalShape`; `Cube` implements `ThreeDimensionalShape`.
- No class implements a method it doesn't need, and all shapes can still be handled together as `Shape` (e.g. calculating the total area in one loop).

## Example 2: A Client Depending on Too Much

ISP is not only about the classes that **implement** an interface; it is also about the code that **uses** one.

### ISP Violated

```java
interface Database {
    String read(String key);
    void write(String key, String value);
    void delete(String key);
    void migrate();
}

class ReportGenerator {
    private final Database db;

    ReportGenerator(Database db) { this.db = db; }

    void generate() {
        System.out.println(db.read("sales"));   // only ever calls read()
    }
}
```

Every `Database` implementation may work perfectly, but `ReportGenerator`:
- depends on 4 methods while it needs only 1;
- needs a test mock that implements all 4 methods;
- can be affected when `write()`, `delete()` or `migrate()` changes.

### ISP Followed

```java
interface DataReader {
    String read(String key);
}

interface DataWriter {
    void write(String key, String value);
    void delete(String key);
}

interface DataMigrator {
    void migrate();
}

// A real database can still implement all of them.
class MySQLDatabase implements DataReader, DataWriter, DataMigrator { /* ... */ }

class ReportGenerator {
    private final DataReader db;   // depends ONLY on what it uses

    ReportGenerator(DataReader db) { this.db = db; }

    void generate() {
        System.out.println(db.read("sales"));
    }
}
```

## Difference Between LSP and ISP

### In one line

- **LSP:** "Don't **lie** about what you can do." A child must keep every promise its parent makes.
- **ISP:** "Don't **ask for** more than you need." No class or client should be forced to depend on methods it doesn't use.

### The two questions

**LSP asks:** "Does the child **keep the promises** of its parent?"
- It's about **behaviour**: will code that uses the parent type still work correctly if you give it a child?

**ISP asks:** "Is this interface **too big** for the classes and code that use it?"
- It's about **interface size**: is anyone forced to implement or depend on methods they don't need?

### The question each principle asks

| | LSP (Liskov Substitution) | ISP (Interface Segregation) |
|---|---|---|
| Question | Does the child **keep the parent's promises**? | Is the interface **too big** for the classes and code that use it? |
| Focus | **Behaviour**: does the program stay correct when a child replaces the parent? | **Size and shape** of the interface |
| Looks at | The relationship between **parent and child** | The relationship between an **interface and its users** (implementers and clients) |
| Typical sign | Child throws `UnsupportedOperationException`, does nothing, or behaves differently than the parent promised | Classes implement methods they don't need; clients depend on methods they never call |
| Can happen with a 1-method interface? | **Yes** | **No** (nothing to split) |
| Can happen when every class works correctly? | **No** | **Yes** |
| Typical fix | Fix the hierarchy: don't let a child extend a parent whose promises it can't keep | Split the large interface into smaller, focused ones |

### Why the two look the same in most examples

In the Shape example (and the LSP bank example), both principles are broken **by the same code**, so they're easy to confuse. The same `Square.volume()` can be judged in two ways:

- **ISP view:** `Square` is **forced to implement** `volume()`, which it doesn't need. The interface is too big.
- **LSP view:** code that works with `Shape` calls `shape.volume()`, and when it gets a `Square` it **crashes**. The child broke the parent's promise.

A fat interface often **causes** an LSP violation:

```
Fat interface (ISP problem)  →  child forced to implement a method it can't support
                             →  child throws / does nothing
                             →  code using the parent breaks (LSP problem)
```

So ISP is usually the **design mistake** and LSP is the **runtime damage** it leads to. The fix is often the same (split the interface), which is why they look identical. To really see the difference, look at cases where only one of them is broken.

### LSP violated, ISP fine

```java
interface Account {
    void deposit(double amount);   // promise: adds money to the balance
}

class BuggyAccount implements Account {
    private double balance;

    public void deposit(double amount) {
        balance -= amount;         // subtracts money!
    }
}
```

- **ISP:** fine. The interface has a single method and `BuggyAccount` needs it, so nothing is unused.
- **LSP:** violated. Code that calls `account.deposit(1000)` expects the balance to go **up**; with `BuggyAccount` it goes **down**.

### ISP violated, LSP fine

This is Example 2 above:

```java
interface Database { read(); write(); delete(); migrate(); }

class MySQLDatabase implements Database { /* all 4 methods work correctly */ }

class ReportGenerator {
    ReportGenerator(Database db) { ... }   // only ever calls db.read()
}
```

- **LSP:** fine. Every implementation keeps every promise; nothing throws or misbehaves.
- **ISP:** violated. `ReportGenerator` depends on 4 methods while it uses only 1.

### Summary

- If a child **can't honour** something its parent promises, think **LSP** and fix the hierarchy.
- If someone is **forced to depend on** methods it doesn't need, think **ISP** and split the interface.
- When a child throws "not supported", **both** are usually broken, and the fix is usually the same.
