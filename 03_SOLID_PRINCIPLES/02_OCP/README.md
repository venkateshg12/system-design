# Open/Closed Principle (OCP)

## Definition

> “Software entities such as classes, modules, functions, etc. should be **open for extension** but **closed for modification**.”

- **Existing code** → don't keep changing it
- **New requirement** → extend the behavior instead

## How to Achieve It

OCP is achieved by following these OOP principles:

- **Abstraction** — define a common contract (interface / abstract class)
- **Inheritance** — create new classes that implement that contract
- **Polymorphism** — client code works with the abstraction, not the concrete classes


### OCP Violated
![OCP Violated](images/ocp_violated.png)



### OCP Followed
![OCP Followed](images/ocp_followed.png)
