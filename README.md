# AI Competitive Maze Robots: Minimax vs BFS

An advanced artificial intelligence simulation implemented in C++ that demonstrates a competitive maze-solving scenario between two distinct autonomous agents (Robots). Developed for academic evaluation in the Artificial Intelligence course within the IT Engineering curriculum.

---

## 🤖 Game Logic & Agent Architectures

The simulation takes place in a generated $20 \times 20$ grid maze. The ultimate objective for both robots is to reach and rescue a designated Patient (T). 

### 🟥 Robot A: The Strategic Adversary
* Behavior: Must first navigate the maze to collect an authorization Card (C) before it is legally allowed to proceed to the patient.
* Algorithm: Utilizes the Minimax Search Algorithm with Alpha-Beta Pruning. This allows Robot A to look 5 steps ahead into the future, dynamically anticipating the adversarial movement of Robot B and making mathematically optimal moves to secure a path to victory.

### 🟦 Robot B: The Direct Responder
* Behavior: Has direct authorization to reach the Patient (T) immediately without needing to collect the card first.
* Algorithm: Operates using BFS (Breadth-First Search) to guarantee the calculation of the absolute shortest geometric path to the target. However, Robot B is simulated with a heavier temporal latency (slower movement interval) to balance the competitive landscape.

---

## 🛠️ System Architecture & Implementation Details
* Language Standard: C++ (compatible with standard compilers like GCC/MSVC).
* Graph Search: Implementation of Queue-based Breadth-First Search for shortest-path routing and parent-tracking matrices.
* Adversarial Search: Recursive Minimax depth configuration with standard Alpha/Beta bounding constraints to eliminate unpromising game trees.
* Concurrency: Uses <thread> and <chrono> libraries to govern real-time state updates and simulation pacing.

---

## 📈 Key Takeaway
This project effectively highlights the operational trade-offs between a classic blind search strategy (BFS) executing a straightforward objective, and an adversarial decision-making framework (Minimax) navigating a multi-stage goal constraint under strict dynamic competition.
