# CIS277-Assignment5-Park

## Student
Nathan Park

## Design
Turning a pair into two neighbor entries: The graph is a vector with one row per building. For a walkway pair (u, v) I do graph[u].push_back(v) and graph[v].push_back(u), so one two-way walkway becomes two neighbor entries. After all pairs are added I sort each row ascending and remove duplicates, so repeated or reversed input edges appear once.

BFS queue: The std::queue<Vertex> holds building IDs that have been discovered but not yet processed. It starts with just the start vertex. Each loop takes the vertex at the front, returns the route if it is the goal, and otherwise checks its neighbors in ascending order.

When a parent is recorded: A vertex is marked visited and its parent is saved at the moment it is first discovered, which is the same moment it enters the queue. The start is marked when it is pushed and is its own parent. Later attempts to reach an already marked vertex are ignored, so the parent is never overwritten. The route is rebuilt by following parents from the goal back to the start and reversing.

Where DFS returns: DFS is a recursive helper. It marks the current vertex and records it on first entry, then loops over its neighbors in ascending order and recurses into each unvisited one. When a call has no unvisited neighbors left, its loop ends and it returns to the call that invoked it. That caller then resumes its own neighbor loop at the next neighbor.

Campus graph. 
B ── A ── C. 
|         |. 
D ─────── E ── F. 

Buildings A B C D E F have IDs 0 to 5. Walkways: A-B, A-C, B-D, C-E, D-E, E-F.


Predictions (before running the program)

BFS, A to F: A -> C -> E -> F (3 walkways).

BFS queue trace:

| After processing | Queue (front on left) | Parents recorded |
|---|---|---|
| start | A | A is its own parent |
| A | B, C | B <- A, C <- A |
| B | C, D | D <- B |
| C | D, E | E <- C |

DFS from A: A, B, D, E, C, F.

DFS trace:

The first call to finish is C. When C is entered, its neighbors A and E are both already marked, so it returns immediately.
The call that resumes is E. It continues its neighbor loop, skips D (visited), and calls F.

## How to Run
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
./campus_search

## Tests and Results

Graph construction

| Case (input) | Expected | Actual | Pass/Fail |
|---|---|---|---|
| Original campus adjacency lists | `A:{B, C} B:{A, D} C:{A, E} D:{B, E} E:{C, D, F} F:{E}` | `A:{B, C} B:{A, D} C:{A, E} D:{B, E} E:{C, D, F} F:{E}` | PASS |
| Walkways are two-way (single edge A-B) | `A:{B} B:{A}` | `A:{B} B:{A}` | PASS |
| Neighbors sorted ascending (edges given out of order) | `A:{B, C, D} B:{A} C:{A} D:{A}` | `A:{B, C, D} B:{A} C:{A} D:{A}` | PASS |
| Repeated edge listed once | `A:{B} B:{A}` | `A:{B} B:{A}` | PASS |
| Reversed duplicate edge listed once | `A:{B} B:{A}` | `A:{B} B:{A}` | PASS |
| Isolated vertices keep an empty row | `A:{B} B:{A} C:{} D:{}` | `A:{B} B:{A} C:{} D:{}` | PASS |
| Empty graph (0 vertices) | `(no rows)` | `(no rows)` | PASS |

BFS

| Case (input) | Expected | Actual | Pass/Fail |
|---|---|---|---|
| BFS original campus, A to F | `{A, C, E, F}` | `{A, C, E, F}` | PASS |
| BFS C-E closed, A to F | `{A, B, D, E, F}` | `{A, B, D, E, F}` | PASS |
| BFS E-F closed, A to F (unreachable) | `{}` | `{}` | PASS |
| BFS original campus, A to A | `{A}` | `{A}` | PASS |
| BFS reverse direction, F to A | `{F, E, C, A}` | `{F, E, C, A}` | PASS |
| BFS adjacent vertices, A to B | `{A, B}` | `{A, B}` | PASS |
| BFS single-vertex graph, A to A | `{A}` | `{A}` | PASS |
| BFS isolated vertex as start, G to A | `{}` | `{}` | PASS |

DFS

| Case (input) | Expected | Actual | Pass/Fail |
|---|---|---|---|
| DFS original campus from A | `{A, B, D, E, C, F}` | `{A, B, D, E, C, F}` | PASS |
| DFS C-E closed from A | `{A, B, D, E, F, C}` | `{A, B, D, E, F, C}` | PASS |
| DFS E-F closed from A (F unreachable) | `{A, B, D, E, C}` | `{A, B, D, E, C}` | PASS |
| DFS original campus from F | `{F, E, C, A, B, D}` | `{F, E, C, A, B, D}` | PASS |
| DFS single-vertex graph | `{A}` | `{A}` | PASS |
| DFS only reaches start's component (G isolated) | `{A, B, D, E, C, F}` | `{A, B, D, E, C, F}` | PASS |

Required cases (BFS path / DFS order)

| Case (input) | Expected | Actual | Pass/Fail |
|---|---|---|---|
| Original campus, A to F [BFS] | `{A, C, E, F}` | `{A, C, E, F}` | PASS |
| Original campus, A to F [DFS] | `{A, B, D, E, C, F}` | `{A, B, D, E, C, F}` | PASS |
| Close C-E, A to F [BFS] | `{A, B, D, E, F}` | `{A, B, D, E, F}` | PASS |
| Close C-E, A to F [DFS] | `{A, B, D, E, F, C}` | `{A, B, D, E, F, C}` | PASS |
| Close E-F, A to F [BFS] | `{}` | `{}` | PASS |
| Close E-F, A to F [DFS] | `{A, B, D, E, C}` | `{A, B, D, E, C}` | PASS |
| Original campus, A to A [BFS] | `{A}` | `{A}` | PASS |
| Original campus, A to A [DFS] | `{A, B, D, E, C, F}` | `{A, B, D, E, C, F}` | PASS |

Changed-input cases (my own)

| Case (input) | Expected | Actual | Pass/Fail |
|---|---|---|---|
| Added A-E shortcut, BFS A to F | `{A, E, F}` | `{A, E, F}` | PASS |
| Added A-E shortcut, DFS from A | `{A, B, D, E, C, F}` | `{A, B, D, E, C, F}` | PASS |
| Split map (A-B apart from C-D-E-F), BFS A to F | `{}` | `{}` | PASS |
| Split map, DFS from A reaches only A and B | `{A, B}` | `{A, B}` | PASS |
| Split map, DFS from C | `{C, E, D, F}` | `{C, E, D, F}` | PASS |

Graph unchanged / fresh state

| Case (input) | Expected | Actual | Pass/Fail |
|---|---|---|---|
| Calling DFS twice gives the same order (fresh visited state) | `{A, B, D, E, C, F}` | `{A, B, D, E, C, F}` | PASS |
| Searches leave the graph unchanged | `A:{B, C} B:{A, D} C:{A, E} D:{B, E} E:{C, D, F} F:{E}` | `A:{B, C} B:{A, D} C:{A, E} D:{B, E} E:{C, D, F} F:{E}` | PASS |
| DFS from F after a DFS from A is unaffected | `{F, E, C, A, B, D}` | `{F, E, C, A, B, D}` | PASS |

Validator

PASS campus adjacency lists
PASS BFS campus path
PASS DFS campus visit order
PASS BFS detour
PASS DFS detour
PASS sort, deduplicate, and retain isolated vertices
PASS unreachable goal
PASS start equals goal
PASS DFS from isolated vertex
PASS changed start and goal
PASS empty graph construction


## Analysis Questions
Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?
C was added to the queue while A was being processed, and D was not added until B was processed. A was dequeued before B, so C was already in the queue before D existed. The queue is first in, first out, so after B is processed the queue is C, D and C is dequeued first.
C therefore looks at its neighbors before D does. C finds E unvisited, marks it, and records C as E's parent. When D is processed afterward, E is already marked, so D skips it and E's parent is not overwritten. This is why BFS returns A → C → E → F (3 walkways) rather than A → B → D → E → F (4 walkways). Marking a vertex when it is enqueued, not when it is dequeued, is what keeps E from being queued twice with D as a competing parent.

What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?
On the original map, C's neighbors are A and E, and both are already visited when C is entered. Its loop skips both, makes no recursive call, and the function returns. C was already recorded in the order when it was entered, so returning adds nothing new.
The call that resumes is E, the call that invoked C. E was paused in its neighbor loop right after C. It continues, skips D (already visited), then calls F. The DFS order is A, B, D, E, C, F.

Time and auxiliary space bounds
BFS

Time: O(V + E). Each vertex is enqueued and dequeued at most once, and each adjacency entry is examined at most once. Each walkway appears in two lists, which is 2E entries and still O(E).
Auxiliary space: O(V).
The visited vector holds V flags, which is O(V).
The parent vector holds V entries, which is O(V).
The queue holds each vertex at most once, so at most V entries, which is O(V).
The returned route is at most V vertices, which is O(V).
Together these add up to O(V).

DFS

Time: O(V + E). Each vertex is entered once, and each adjacency entry is checked once.
Auxiliary space: O(V).
The visited vector holds V flags, which is O(V).
The recursive call stack is as deep as the longest chain of calls, up to V frames on a path-shaped graph, which is O(V).
The returned order holds at most V vertices, which is O(V).
Together these add up to O(V).

Excluding the returned vector, both are still O(V) auxiliary space. These bounds are for the search calls only. Building the graph is a separate step that takes O(V + E) space and O(V + E log V) time because of the sorting.

## AI Use
I used Claude for help. I had Claude help with creating the student_tests.cpp file, as it was quite tedious to test every edge case. I also used Claude to help make a .clangd file to make it recognize the c++23 standard as opposed to the c++17 standard. I checked the result of student_tests.cpp by compiling it with `-std=c++23 -Wall -Wextra -pedantic` and making sure no errors popped up. I also ran the student_tests and it passed all tests. 