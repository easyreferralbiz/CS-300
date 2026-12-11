# CS-300 Data Structures and Algorithms: Portfolio

**Student:** Rolfe H. Green  
**School:** Southern New Hampshire University, Computer Science Department  
**Course:** CS-300 Data Structures and Algorithms  
**Language:** C++

## What's in this repository

- `Green_Rolfe_CS300_ProjectOne.pdf`: Project One, my pseudocode and run-time and memory analysis of three data structures (vector, hash table, and binary search tree) for the ABCU course advising program.
- `ProjectTwo.cpp`: Project Two, the working C++ program. It loads the course data file into a binary search tree, prints every Computer Science course in alphanumeric order, and prints any course's title and prerequisites.

## Reflection

**What was the problem I was solving?**
The academic advisors at ABCU needed a program that reads a file of courses and their prerequisites. The program had to print all of the Computer Science courses in alphanumeric order and look up a single course to show its title and prerequisites. The real question behind both projects was which data structure would do that job best.

**How did I approach the problem, and why do data structures matter?**
In Project One, I wrote pseudocode for the same program three times, once each with a vector, a hash table, and a binary search tree. I then worked out the line-by-line cost of loading the file with each one. The vector loads simply but has to be sorted before printing and searched one item at a time. The hash table finds a single course fastest but has to sort its keys to print the list. The binary search tree keeps the courses in order as they go in, so printing the sorted list is a single in-order walk, and finding one course takes about log n steps on average. Because the advisors' main need was a sorted list plus quick lookups, I chose the binary search tree for Project Two. This showed me that the data structure is not a detail. It decides how fast the program is and how much work each feature takes.

**How did I overcome roadblocks?**
The sample output for the course provided didn't match the directions in two places. It listed CSCI301 before CSCI300, and it showed prerequisite numbers without their titles. I followed the written requirements, which meant true alphanumeric order with each prerequisite's number and title, and I explained that choice in a comment at the top of the code. I also made the program accept a course number typed in lowercase, such as csci400. I added a check that every prerequisite in the file is itself a course in the file. Setting up Eclipse with a C++ compiler on Windows took patience, and I worked through it step by step, compiling and testing as I went.

**How has this work expanded my approach to designing software?**
I now plan the data and its operations before writing code. Writing pseudocode first and estimating the run time of each part let me compare options on paper and pick one for clear reasons, instead of finding out late that a choice was slow. I also think about the worst case, not just the average. For example, a plain binary search tree loaded with already-sorted data turns into a long chain. A self-balancing tree such as AVL or red-black would prevent that.

**How has this work changed the way I write maintainable, readable, and adaptable programs?**
I keep each job in its own function: loading the file, inserting into the tree, printing the list, and printing one course. That way each part can be read, tested, or replaced on its own. I use clear names, check input and file errors, and leave comments that explain why I made a decision, not just what the code does. Because the loading and menu code don't depend on the tree's inner workings, the program could switch to a hash table or a balanced tree with little change to the rest of it.

## AI usage acknowledgment

I used AI tools (Grok and ChatGPT) to help review the assignments, talk through the code, and draft this README. I wrote, compiled, and tested the code myself, and the design decisions follow my Project One analysis.
