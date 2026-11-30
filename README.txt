# CSCE-2110-400-218-Project2
Project 2: Smart Campus Navigation and Facility Analytic System

This is a program that reads the campus information from the text files and enable users to locate facilities, build connections, find routes and be able to view summary reports.The program uses three main data structures:
-A custom hash table for facility lookup by ID.
-An undirected graph for campus buildings and walkways, including Breadth-First Search (BFS).
-A general tree for the academic department hierarchy.

The project implements a custom hash table with the collision handling to allow efficient data searching. It uses both the undirected graph and BFS to explore connections, and find the short path.

Team Members

Brenda Cheruiyot
Michael Oke
Fernando Rodriguez

Features Implemented
Facility Management
-Facility Search-ID
-Name
-Category
-Facility Viewing
-Category reports

Hash Table
-Custom hash function
-Collision handling
-Facility ID lookup

Graph
-Building and work connections
-Shotest path searching
-Connectivity functions

Department Hierarchy
-Tree structure
-Tree Preorder Traversal
-Department Loading and adding
-Department search
-Preorder, postorder and level-order traversals
-Department statistics

File management
-Reading the campus data from the text files
-Validating records

Files in the project
Main.cpp-Has the main menu and controls the whole program
CampusGraph.h-Handles graph connections and BFS
CampusGraph.cpp - Implements the campus graph, loads buildings and connections, calculates building degrees, performs BFS, and handles shortest paths and connectivity reports.
DepartmentTree.h-handles the department hierarchy and traversals
DepartmentNode.h - defines data structure for a single department(node) in the department tree
DepartmentMenu.h - neatly organizes Main menu loop functions for a cleaner and less cluttered main.
Facility.h/cpp-Declares the facility class and functions
Text files- Store campus facility routes and the data (buildings, connectinos, facilities, and departments)
.gitignore - Prevents unnecessary files such as compiled programs and temporary files from being added to GitHub.
CONTRIBUTIONS.txt - Lists team members and their individual contributions to the project.
design_document.txt - Explains the data structures, algorithms, and design decisions used in the project.


The program loads campus information and displays a menu where users select different options. These include serch for facilities, explore building connections, finding shotest routes and generate reports.





