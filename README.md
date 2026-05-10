# Stack-Processor
C++ Stack Processor. Built with extreme constraints: zero STL and pure recursion logic (max one loop).

It’s an exercise in extreme programming constraints. The goal was to build a fully working interpreter that handles complex logic, arithmetic, and conditional jumps while following these "painful" rules:

No STL allowed: No std::vector, std::string, or std::stack. Everything—from the stack itself to the way strings are handled—is built from scratch using raw pointers and manual memory management.

The Recursion Rule: You can only use one loop in the entire program (usually for initial input). Every other repetitive action—processing instructions, performing math, or navigating the stack—is handled through recursion.

No Arrays: Aside from the program buffer, you can't use standard arrays for data storage, forcing a custom linked-structure approach.

The processor doesn't work with standard integers. It operates on linked lists of characters.

Reverse Logic: Numbers are stored in reverse. For example, the number -1234 is represented as the list 4321-.

Manual Arithmetic: Because these aren't standard types, operations like addition (+) had to be implemented manually, digit by digit, across linked lists, all while staying recursive.

Stack-Based: Every instruction (:, ;, @, ?, etc.) manipulates a stack of these character lists.


HOW TO RUN

g++ main.cpp -o processor
./processor