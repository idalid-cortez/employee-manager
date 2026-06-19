================================================================================
EMPLOYEE MANAGEMENT SYSTEM (C++)
================================================================================
--------------------------------------------------------------------------------
AUTHORS: Ada Idalid Cortez Cota
DATE: 14/06/2026
================================================================================

DESCRIPTION
-----------
This project is an Object-Oriented C++ application designed to manage an 
employee database. It demonstrates advanced programming concepts, including 
polymorphism, custom exception handling, and robust memory management using 
heap allocation.

KEY FEATURES
------------
* Polymorphic Architecture: Uses a base Employee class with virtual methods, 
  allowing the system to handle different employee types (Contract vs 
  Project-based) seamlessly through a vector of pointers.
* Robust Exception Handling: Implements a custom ErrorValidation class to 
  ensure data integrity (e.g., preventing negative salaries or invalid work 
  hours) without crashing the application.
* Dynamic Memory Management: Utilizes the heap (new/delete) to store objects, 
  ensuring efficient memory usage and proper resource cleanup.
* Interactive CLI: Features a user-friendly menu system driven by enum class 
  and validated std::cin input to prevent runtime errors.

PROJECT STRUCTURE
-----------------
* Classes:
    - Employee (Abstract Base Class)
    - ContractEmployee & ProjectEmployee (Derived Classes)
    - ErrorValidation (Custom Exception)
* Controller:
    - main.cpp: Orchestrates the system loop, memory allocation, and user 
      interaction.

WHY THIS ARCHITECTURE?
----------------------
The choice of std::vector<Employee*> is intentional. It solves two critical 
C++ challenges:
1. Slicing Prevention: Storing base class objects by value would "slice" the 
   derived class data. Pointers preserve the full object identity.
2. Extensibility: New employee types can be added in the future without 
   modifying the core displayAllEmployees logic, adhering to the Open/Closed 
   Principle.
