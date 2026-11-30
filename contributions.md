# Project 2: Smart Campus Navigation and Facility Analytics System
Team Contributions Statement (Milestone 1)

--------------------------------------------------------------------------------
# 1. Team Member: Jared (Group Leader)
   - Modules Owned / Responsibilities: (Member 1)
* Facility records, custom hash table, ID search, and hash table diagnostics.
* Coordinated team tasks and organized the GitHub repository and branches.
* Assisted with integrating the facility and hash table modules into main.cpp.

--------------------------------------------------------------------------------
# 2. Team Member: Oscar
   - Modules Owned / Responsibilities: (Member 2)
* Campus Graphs, bfs, and diagnostics.
* Developed and tested code within main.cpp to coordinate program initialization, file loading, and the menu loop.
* Assisted with the implementation and integration of source files across the src/ module.

--------------------------------------------------------------------------------
# 3. Team Member: Isaac
   - Modules Owned / Responsibilities: (Member 3)
* Department tree, add and search department, hierarchy display, and preorder traversal.
* Developed and tested the departments.txt loading and validation (warnings, load summary).
* Created the tree test data in testdata/ and recorded the department tree tests in test_results.txt.

--------------------------------------------------------------------------------
# Shared Work (Contributed by All Members):
- File-loading utilities, error handling, and line validation logic
- Interactive menu loop implementation and input sanitization
- Collaborative testing, debugging, and test case execution
- Project documentation (README.txt, design_document.txt, test_results.txt)

--------------------------------------------------------------------------------
# Reflections
Jared:

Oscar: 

Isaac: I built the department general tree, including the traversals and statistics, and the shared file
     loader that checks every record. When merging everyone's work into my branch, I reviewed
     CampusGraph.cpp, DepartmentTree.cpp, and main.cpp. One bug I found was that the merged versions of
     those files had lost their Milestone 1 functions (a placeholder comment had replaced them), so the
     project no longer compiled. I rebuilt them and also fixed a graph lookup that did not ignore
     capitalization, which would have made shortest path report "Library" as unknown. After that I
     retested every menu option and ran Valgrind to make sure there were no memory leaks.
