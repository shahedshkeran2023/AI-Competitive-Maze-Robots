#include <iostream> 
#include <cstdlib> 
#include <ctime> 
#include <queue> 
#include <vector> 
#include <thread> 
#include <chrono> 
#include <climits> 
using namespace std;

const int N = 20;
int maze[N][N];

struct Position { int x, y; };

Position robotA, robotB, cardPos, patient;
bool A_hasCard = false;

// ======================== دوال مساعدة ======================== 
bool isEqual(Position a, Position b) {
	return a.x == b.x && a.y == b.y;
}
bool isValid(Position p) {
	return p.x >= 0 && p.x < N && p.y >= 0 && p.y < N && maze[p.x][p.y] != 1;
}
int manhattan(Position a, Position b) {
	return abs(a.x - b.x) + abs(a.y - b.y);
}


// ======================== توليد الخريطة ======================== 
void generateMaze() {
	for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) maze[i][j] = 0;
	robotA = { 0, 0 }; robotB = { 0, 1 }; maze[0][0] = 2; maze[0][1] = 2;
	do { cardPos = { rand() % N, rand() % N }; } while (isEqual(cardPos, robotA) || isEqual(cardPos, robotB));
	maze[cardPos.x][cardPos.y] = 3;
	do { patient = { rand() % N, rand() % N }; } while (isEqual(patient, robotA) || isEqual(patient, robotB)||  isEqual(patient, cardPos));
	maze[patient.x][patient.y] = 4;
	for (int i = 0; i < N * N * 0.3; i++) {
		int x = rand() % N, y = rand() % N;
		if (maze[x][y] == 0) maze[x][y] = 1;
	}
}

// ======================== طباعة الخريطة ======================== 
void printMaze() {
	system("cls");
	cout << "Robot A Card: " << (A_hasCard ? "Yes" : "No") << "\n";
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			Position c = { i, j };
			if (isEqual(c, robotA)) cout << "A ";
			else if (isEqual(c, robotB)) cout << "B ";
			else if (maze[i][j] == 1) cout << "[]";
			else if (maze[i][j] == 3) cout << " C";
			else if (maze[i][j] == 4) cout << " T";
			else cout << ". ";
		}
		cout << "\n";
	}
}


// ======================== BFS ======================== 
vector<Position> BFS(Position start, Position target) {
	queue<Position> q;
	Position parent[N][N];
	bool visited[N][N] = { false };
	q.push(start); visited[start.x][start.y] = true; parent[start.x][start.y] = { -1, -1 };
	int dx[4] = { -1, 1, 0, 0 }, dy[4] = { 0, 0, -1, 1 };

	while (!q.empty()) {
		Position cur = q.front(); q.pop();
		if (isEqual(cur, target)) break;
		for (int i = 0; i < 4; i++) {
			Position next = { cur.x + dx[i], cur.y + dy[i] };
			if (isValid(next) && !visited[next.x][next.y]) {
				visited[next.x][next.y] = true;
				parent[next.x][next.y] = cur;
				q.push(next);
			}
		}
	}

	vector<Position> path;
	Position p = target;
	if (!visited[p.x][p.y]) return path;
	while (!isEqual(p, start)) { path.push_back(p); p = parent[p.x][p.y]; }
	reverse(path.begin(), path.end());
	return path;
}


// ======================== Alpha-Beta ======================== 
void AlphaBeta(int& alpha, int& beta, int val, bool maximizing) {
	if (maximizing) alpha = max(alpha, val); else beta = min(beta, val);
}

// ======================== Minimax ======================== 
int minimax(Position A, Position B, int depth, bool maximizing, int alpha, int beta, bool A_card) {
	if (A_card && isEqual(A, patient)) return 1000 - depth;
	if (!A_card && isEqual(B, patient)) return -1000 + depth;
	if (!A_card && isEqual(A, cardPos)) A_card = true;
	if (depth == 0) return -manhattan(A, A_card ? patient : cardPos);

	int dx[4] = { -1, 1, 0, 0 }, dy[4] = { 0, 0, -1, 1 };
	if (maximizing) {
		int best = INT_MIN;
		for (int i = 0; i < 4; i++) {
			Position next = { A.x + dx[i], A.y + dy[i] };
			if (!isValid(next)) continue;
			int val = minimax(next, B, depth - 1, false, alpha, beta, A_card);
			best = max(best, val);
			AlphaBeta(alpha, beta, best, true);
			if (beta <= alpha) break;
		}
		return best;
	}
	else {
		int best = INT_MAX;
		for (int i = 0; i < 4; i++) {
			Position next = { B.x + dx[i], B.y + dy[i] };
			if (!isValid(next)) continue;
			int val = minimax(A, next, depth - 1, true, alpha, beta, A_card);
			best = min(best, val);
			AlphaBeta(alpha, beta, best, false);
			if (beta <= alpha) break;
		}
		return best;
	}
}


// ======================== أفضل خطوة A ======================== 
Position bestMoveA() {
	int dx[4] = { -1, 1, 0, 0 }, dy[4] = { 0, 0, -1, 0 };
	int bestScore = INT_MIN;
	Position bestMove = robotA;
	for (int i = 0; i < 4; i++) {
		Position next = { robotA.x + dx[i], robotA.y + dy[i] };
		if (!isValid(next)) continue;
		bool nextCard = A_hasCard;
		if (isEqual(next, cardPos)) nextCard = true;
		int score = minimax(next, robotB, 5, false, INT_MIN, INT_MAX, nextCard);
		if (score > bestScore) { bestScore = score; bestMove = next; }
	}
	return bestMove;
}

// ======================== أفضل خطوة B ======================== 
Position bestMoveB() {
	vector<Position> path = BFS(robotB, patient); // B يذهب مباشرة للمريض 
	if (path.empty()) return robotB;
	return path[0];
}



// ======================== MAIN ======================== 
int main() {
	srand(time(0)); generateMaze();
	while (true) {
		// ---- خطوة A ---- 
		Position targetA = A_hasCard ? patient : cardPos;
		system("cls");

		vector<Position> pathA = BFS(robotA, targetA);
		if (!pathA.empty()) robotA = pathA[0];

		if (!A_hasCard && isEqual(robotA, cardPos)) {
			A_hasCard = true; maze[cardPos.x][cardPos.y] = 0;
		}

		printMaze(); this_thread::sleep_for(chrono::milliseconds(200));
		if (A_hasCard && isEqual(robotA, patient)) { cout << "\n===== ROBOT A WINS =====\n"; break; }

		// ---- خطوة B ---- 
		Position targetB = patient;
		system("cls");

		vector<Position> pathB = BFS(robotB, targetB);
		if (!pathB.empty()) robotB = pathB[0];

		printMaze(); this_thread::sleep_for(chrono::milliseconds(400)); // حركة B أبطأ 
		if (isEqual(robotB, patient)) { cout << "\n===== ROBOT B WINS =====\n"; break; }
	}
	system("pause"); 
}