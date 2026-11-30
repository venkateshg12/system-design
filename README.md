# 🏗️ System Design

> A structured collection of notes, architectural blueprints, and implementations covering System Design.

---

## 📌 Overview

This repository documents my learning journey, mental models, and hands-on implementations in System Design. Topics and modules are added progressively as I learn.

---

## 📚 Topics

### 🔹 [01_Oops](./01_Oops/)
Focusing on Object-Oriented Programming (OOP) fundamentals for Low-Level Design:
- **[Definitions](./01_Oops/Definitions/README.md)** (Object, Class, Interface)
- **The 4 Pillars of OOP** ([Encapsulation](./01_Oops/Encapsulation/), [Abstraction](./01_Oops/Abstraction/), [Inheritance](./01_Oops/Inheritance/), [Polymorphism](./01_Oops/Polymorphism/))
- Each pillar includes notes plus examples in **Java** and **C++**

### 🔹 [02_UML](./02_UML/README.md)
Visualizing system design with the Unified Modeling Language:
- **Classification Map** of structural vs. behavioral UML diagrams
- **Class Diagram** — access modifiers, types of classes, and associations
- **Object Association** with Java & C++ code: [Simple Association](./02_UML/Object_Association/Simple_Association/), [Aggregation](./02_UML/Object_Association/Aggregation/), [Composition](./02_UML/Object_Association/Composition/)
- **Sequence Diagram** — lifelines, activation bars, and messages (sync, async, create, destroy, found, lost)

### 🔹 [03_SOLID_PRINCIPLES](./03_SOLID_PRINCIPLES/README.md)
The five principles for maintainable object-oriented design, each with *violated* vs. *followed* examples in Java & C++:
- **[S — Single Responsibility Principle](./03_SOLID_PRINCIPLES/01_SRP/README.md)**
- **[O — Open/Closed Principle](./03_SOLID_PRINCIPLES/02_OCP/README.md)**
- **[L — Liskov Substitution Principle](./03_SOLID_PRINCIPLES/03_LSP/README.md)**, including its [rules](./03_SOLID_PRINCIPLES/03_LSP/Rules/README.md):
  - [Signature Rule](./03_SOLID_PRINCIPLES/03_LSP/Rules/Signature_Rule/README.md) — method arguments, return types, exceptions
  - [Property Rule](./03_SOLID_PRINCIPLES/03_LSP/Rules/Property_Rule/README.md) — class invariants, history constraint
  - [Method Rule](./03_SOLID_PRINCIPLES/03_LSP/Rules/Method_Rule/README.md) — pre-conditions, post-conditions
- **[I — Interface Segregation Principle](./03_SOLID_PRINCIPLES/04_ISP/README.md)**
- **[D — Dependency Inversion Principle](./03_SOLID_PRINCIPLES/05_DIP/README.md)**

---

## 📂 Repository Structure

```text
system-design/
├── 01_Oops/
│   ├── Abstraction/
│   ├── Definitions/
│   ├── Encapsulation/
│   ├── Inheritance/
│   ├── Polymorphism/
│   └── README.md
├── 02_UML/
│   ├── Object_Association/
│   │   ├── Aggregation/
│   │   ├── Composition/
│   │   └── Simple_Association/
│   ├── images/
│   └── README.md
├── 03_SOLID_PRINCIPLES/
│   ├── 01_SRP/
│   │   ├── Code/
│   │   ├── images/
│   │   └── README.md
│   ├── 02_OCP/
│   │   ├── Code/
│   │   ├── images/
│   │   └── README.md
│   ├── 03_LSP/
│   │   ├── Code/
│   │   ├── Rules/
│   │   │   ├── Method_Rule/
│   │   │   ├── Property_Rule/
│   │   │   ├── Signature_Rule/
│   │   │   └── README.md
│   │   ├── images/
│   │   └── README.md
│   ├── 04_ISP/
│   │   ├── Code/
│   │   ├── images/
│   │   └── README.md
│   ├── 05_DIP/
│   │   ├── Code/
│   │   ├── images/
│   │   └── README.md
│   └── README.md
└── README.md
```
