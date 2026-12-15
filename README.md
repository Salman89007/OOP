<div align="center">
  <h1>C++ OOP | Learning Archive</h1>
  <p><strong>Concepts, coursework, experiments, and projects in C++.</strong></p>
  <p>
    <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
    <img src="https://img.shields.io/badge/Focus-Object--Oriented%20Programming-6C5CE7?style=for-the-badge" alt="Object-oriented programming">
    <img src="https://img.shields.io/badge/Repository-Learning%20Archive-2D8A66?style=for-the-badge" alt="Learning archive">
  </p>
  <p>
    <a href="#start-here">Explore the topics</a> ·
    <a href="#coursework">Coursework</a> ·
    <a href="#projects">Projects</a>
  </p>
</div>

---

## About this repository

This is my working archive of C++ learning: small programs for understanding individual concepts, lab tasks, practice assignments, problem-solving exercises, and larger OOP projects.

The goal is to keep the learning journey in one place, with the important ideas easy to find and revisit.

## Start here

The root of the repository contains focused examples. These are useful when revisiting a particular concept without digging through a full assignment.

| Topic | Explore |
|---|---|
| **Constructors & copying** | [Copy constructor](copyConstructor.cpp) · [Deep vs. shallow copy](deepcopy_and_shallowcopy.cpp) · [Further copy-constructor practice](further_on_copyConstructor1.cpp) |
| **Pointers & dynamic memory** | [Array of pointers](arrayOf_Pointers.cpp) · [Dynamic pointer array](dynamicallyCreating_arrayOFpointers.cpp) · [Dynamic 2D array](pointer_single_making2Darray_DMA.cpp) |
| **Inheritance** | [Inheritance and polymorphism](polymorphism_inheritance.cpp) · [Diamond problem](diamond_problem.cpp) |
| **Polymorphism** | [Virtual functions](Virtual_functions.cpp) · [Abstract classes and pure virtual functions](abstract_pureVirtual.cpp) |
| **Class relationships** | [Association and composition](association_composition.cpp) |
| **Operator overloading** | [Operator overloading](Operator_overloading.cpp) · [More operator practice](operator_manymore.cpp) |
| **Friends & static members** | [Friend functions](friendsFunction.cpp) · [Friend examples](friends2.cpp) · [Static variables](staticVar.cpp) · [Static functions](staticFunc.cpp) |
| **Exception handling** | [Exception handling](exceptionHandling1.cpp) |
| **Object interaction** | [Passing objects](passingObjects.cpp) · [Live object counter](live_Object_counter.cpp) |

## Coursework

A collection of lab tasks and practice work, kept close to its original coursework structure.

| Collection | Contents |
|---|---|
| **Lab tasks** | [Lab 2](labtask2/) · [Lab 3](labtask3/) · [Lab 4](labtask4/) · [Lab 5](labtask5/) · [Lab 6](labtask6/) |
| **More lab tasks** | [Lab 7](labtask7/) · [Lab 8](labtask8/) · [Lab 9](labtask9/) · [Lab 10](labtask10/) · [Lab 11](labtask11/) |
| **Sessional practice** | [Practice sessional 1](practice_sessional_1/) · [OOP practice assignment 1](practice_oop_ass1.cpp) · [OOP practice assignment 2](practice_assignment_2.cpp) |
| **Problem solving** | [Codeforces solutions](codeforces/) |

## Projects

These are the larger pieces that bring multiple concepts together.

### 🚗 RideFlow — Peshawar
A console-based ride-hailing simulation with passenger and driver modes, vehicle categories, fare negotiation, trip management, wallets, ratings, and file-based persistence.

**Concepts in use:** inheritance, runtime polymorphism, composition, templates, dynamic memory, exception handling, and modular multi-file design.

[Open RideFlow source](OOP_assignment%203/) · [Read the project guide](OOP_assignment%203/README.md)

### 🏥 Hospital Management System
An OOP project exploring people, patients, doctors, staff, abstract classes, inheritance, and polymorphic behaviour.

[Open the hospital management source](PROJECT_hospitalManagementSystem.cpp)

## Repository map

- **Root-level .cpp files:** concept-focused examples and experiments.
- **labtask2/ to labtask11/:** lab exercises.
- **practice_sessional_1/:** sessional preparation.
- **codeforces/:** problem-solving practice.
- **OOP_assignment 3/:** the RideFlow multi-file project and its data files.

## Compiling

For a standalone example, compile the relevant source file with a C++ compiler. For example:

<pre>g++ -std=c++11 copyConstructor.cpp -o copy_constructor</pre>

RideFlow has its own source list and build instructions in its [project guide](OOP_assignment%203/README.md).

---

<div align="center">
  <sub>Built one concept, one exercise, and one project at a time.</sub>
</div>
