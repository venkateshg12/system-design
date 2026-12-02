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

### Side-by-side comparison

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

### LSP violated, ISP fine: refunds in a food-delivery app

When a customer cancels an order, the app refunds the money. Every refund method has one job, so the interface has a single method:

```java
interface RefundProcessor {
    // Promise: refunds EXACTLY `amount` to the customer's original payment method.
    void refund(String orderId, double amount);
}

class CardRefundProcessor implements RefundProcessor {
    public void refund(String orderId, double amount) {
        System.out.println("Refunded Rs " + amount + " to card for " + orderId);
    }
}

class UpiRefundProcessor implements RefundProcessor {
    public void refund(String orderId, double amount) {
        System.out.println("Refunded Rs " + amount + " to UPI for " + orderId);
    }
}

// A new developer adds wallet refunds and silently deducts a 5% "processing fee".
class WalletRefundProcessor implements RefundProcessor {
    public void refund(String orderId, double amount) {
        double fee = amount * 0.05;
        System.out.println("Refunded Rs " + (amount - fee) + " to wallet for " + orderId);
    }
}
```

The cancellation code was written long ago and trusts the `RefundProcessor` promise:

```java
class OrderCancellationService {
    private final RefundProcessor refundProcessor;

    OrderCancellationService(RefundProcessor refundProcessor) {
        this.refundProcessor = refundProcessor;
    }

    void cancel(String orderId, double amountPaid) {
        refundProcessor.refund(orderId, amountPaid);
        System.out.println("SMS: Your full refund of Rs " + amountPaid + " has been processed.");
    }
}
```

Output with a wallet refund:

```
Refunded Rs 1900.0 to wallet for ORD-2
SMS: Your full refund of Rs 2000.0 has been processed.
```

The customer is told they got Rs 2000 back but actually got Rs 1900. Nothing crashes and the compiler is happy, but the result is **wrong**.

- **ISP: fine.** The interface has one method and every class needs it, so nothing is unused.
- **LSP: violated.** `WalletRefundProcessor` breaks the parent's promise ("refund exactly `amount`"), so code written for `RefundProcessor` gives wrong results when it gets this child.
- **Fix:** keep the promise (refund the full amount), or, if a fee is a real business rule, make it part of the contract (e.g. `refund()` returns the amount actually refunded, and the caller uses that in the SMS).

### ISP violated, LSP fine: checkout and a payment gateway

An e-commerce app uses one large interface for everything related to payments:

```java
interface PaymentGateway {
    String collectPayment(String orderId, double amount);
    void refund(String paymentId, double amount);
    String generateInvoice(String paymentId);
    String getSettlementReport(String date);
}

// Razorpay supports all of these, and every method works correctly.
class RazorpayGateway implements PaymentGateway { /* all 4 methods work correctly */ }
```

The checkout page only needs to collect money:

```java
class CheckoutService {
    private final PaymentGateway gateway;

    CheckoutService(PaymentGateway gateway) {
        this.gateway = gateway;
    }

    void checkout(String orderId, double amount) {
        String paymentId = gateway.collectPayment(orderId, amount);   // the ONLY method it uses
        System.out.println("Order " + orderId + " paid. Payment ID: " + paymentId);
    }
}
```

Nothing is broken at runtime, but `CheckoutService` depends on 4 methods while it uses only 1. In practice this means:
- **Testing:** a fake gateway for checkout tests must implement `refund()`, `generateInvoice()` and `getSettlementReport()` too, even though checkout never calls them.
- **Unrelated changes:** if the finance team changes `getSettlementReport()`, checkout code that depends on `PaymentGateway` is affected and has to be rebuilt and retested.
- **New providers:** a simple pay-only provider (for example a basic UPI collector with no settlement reports) **can't** be used for checkout without faking the other 3 methods. Faking them with `throw new UnsupportedOperationException()` would turn this ISP problem into an LSP problem.

Fix by splitting the interface by **who uses it**:

```java
interface PaymentCollector   { String collectPayment(String orderId, double amount); }  // checkout
interface RefundHandler      { void refund(String paymentId, double amount); }          // cancellations
interface InvoiceGenerator   { String generateInvoice(String paymentId); }              // billing
interface SettlementReporter { String getSettlementReport(String date); }               // finance team

// Razorpay can still implement all of them.
class RazorpayGateway implements PaymentCollector, RefundHandler, InvoiceGenerator, SettlementReporter { /* ... */ }

class CheckoutService {
    private final PaymentCollector collector;   // depends ONLY on what it uses

    CheckoutService(PaymentCollector collector) {
        this.collector = collector;
    }
}
```

- **LSP: fine.** Every implementation keeps every promise; nothing throws or misbehaves.
- **ISP: violated** in the first version, because `CheckoutService` depends on 4 methods while it uses only 1. Fixed by the split.

### Summary

- If a child **can't honour** something its parent promises, think **LSP** and fix the hierarchy.
- If someone is **forced to depend on** methods it doesn't need, think **ISP** and split the interface.
- When a child throws "not supported", **both** are usually broken, and the fix is usually the same.
