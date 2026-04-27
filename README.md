# CS-300-Data-Structures-and-Algorithms---ABCU-Advising-Program
Created by: Diangelo E.
4-18-2026

Reflection

The Problem
  The academic advisors at ABCU needed a system that could handle course data from a external file, provide an alphanumerically sorted list of all courses, and allow for instant lookups of specific course titles and their prerequisites. The core challenge was not just making the program work, but making it efficient. I had to determine which data structure would provide the best balance between fast loading times and near-instant search results for the users.

Approach
  I approached the problem by first performing a comparative analysis of three major data structures: Vectors, Hash Tables, and Binary Search Trees.
    
  Data structures are the foundation of efficient software. Choosing the wrong one (like using a Vector for a 1-million-record search) can make an application feel sluggish and broken.

  I ultimately chose the Binary Search Tree because it naturally maintains an alphanumeric order, allowing the "Print Course List" requirement to be handled in $O(n)$ time via an in-order traversal, while still maintaining $O(\log n)$ search speeds.

Roadblocks
  One of the major technical roadblocks was implementing the recursive logic for the BST, specifically the removeNode function and the destructor. Handling "grandchildren" pointers during a deletion requires a deep understanding of memory addresses.
  
  I also encountered environmental hurdles where the compiler (g++) was not initially recognized. I overcame these by troubleshooting path variables and learning how to use the terminal more effectively to compile and run my code manually. These moments taught me that being a developer is 50% writing code and 50% understanding the environment the code lives in.

How has this project expanded your approach to software design
  This project shifted my mindset from "Will this work?" to "Will this scale?" I now look at programming tasks through the lens of Big O complexity. Instead of just reaching for the easiest structure to code (like a Vector), I now consider how the data needs to be accessed. If the data needs to be sorted constantly, a tree is my go-to; if I need instant access and order doesn't matter, I look toward Hash Tables.

How this evolved my skills
  I’ve learned that code is read far more often than it is written. During this project, I focused on:
  Modularity: Breaking the BST logic into private recursive helpers and public API methods.
  Documentation: Using clear, in-line comments to explain why a specific traversal was chosen.
  Robustness: Adding input validation to ensure that if an advisor enters an invalid menu option or a non-existent course ID, the program handles it gracefully rather than crashing.
