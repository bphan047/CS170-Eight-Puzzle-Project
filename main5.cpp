#include <vector>
#include <iostream>
#include <algorithm>
#include <queue>
#include <utility>

using namespace std;

void display(vector<int> board) {  // Function for displaying the board (either option 1 or 2)
    for (int i = 0; i < 9; i++) {
        cout << board.at(i);

        if (i % 3 == 2) {  // This basically tells us when we've reached 3 values and have to go to a new row
            cout << endl;
        }
        else {
            cout << " ";
        }
    }
}

int find_zero(vector<int> board) {  // Have to find zero since we treat it like an open slot which let's us move the other pieces
    for (int i = 0; i < 9; i++) {
        if (board.at(i) == 0) {
            return i;  // Returns the index of 0 which we use later to determine what numbers can move in what direction
        }
    }
    return -1;  // If we can't find it at all then it's not a valid board
}

bool is_solution(vector<int> board) {  // If the board we have matches the solution then we make this bool true
    vector<int> solution = {1,2,3,4,5,6,7,8,0};
    if (board == solution) {
        return true;
    }
    return false;
}

vector<vector<int>> check_movement(vector<int> board) {  // Function to check who are next to the zero and can move down, left, right, up
    vector<vector<int>> movement_values;
    int zero = find_zero(board);
    if (zero >= 3) {  // This means that if the zero is at index 3 or greater, it is in the 2nd or 3rd row which means there is a value above it which can move down
        vector<int> newBoard = board;
        swap(newBoard.at(zero), newBoard.at(zero - 3));
        movement_values.push_back(newBoard);
    }
    if (zero <= 5) {  // This means that if the zero is at index 5 or less, it is in the 1st or 2nd row which means there is a value below it which can move up
        vector<int> newBoard = board;
        swap(newBoard.at(zero), newBoard.at(zero + 3));
        movement_values.push_back(newBoard);
    }
    if (zero % 3 != 0) {  // This means that there is a value to the left of the zero which can be moved right
        vector<int> newBoard = board;
        swap(newBoard.at(zero), newBoard.at(zero - 1));
        movement_values.push_back(newBoard);
    }
    if (zero % 3 != 2) {  // This means that there is a value to the right of the zero which can be moved left
        vector<int> newBoard = board;
        swap(newBoard.at(zero), newBoard.at(zero + 1));
        movement_values.push_back(newBoard);
    }
    return movement_values;
}

bool already_seen(vector<vector<int>> visited, vector<int> board) {  // We have to note which boards we've seen
    for (int i = 0; i < visited.size(); i++) {
        if (visited.at(i) == board) {  // Visited stores all the boards and then we compare it with our current board to see if we've already seen it before
            return true;
        }
    }
    return false;
}

struct node {  // Created a struct for each of the nodes because we have to remember the board, their cost, and the heuristic
    vector<int> board;
    int cost;
    int heuristic;
};

struct compare {  // This is going to be used for the priority queue. It is a struct because priority queues have to accept data types
    bool operator() (node value1, node value2) {  // Implement operator overloading to make it a function
        return (value1.cost + value1.heuristic) > (value2.cost + value2.heuristic);  // If value 1 has a biggest cost (g(n)) + heuristic than value 2, then value 1 has less priority
    }
};

void uniform_cost_search(vector<int> board) {
    int nodes_expanded = 0;  //  One of the outputs in the example provided to us displayed total number of nodes expanded
    size_t max_size = 0;  // One of the outputs in the example provided to us displayed max queue size. If not size_t then you get mismatched types error
    vector<vector<int>> already_expanded;
    priority_queue<node, vector<node>, compare> prio;
    prio.push({board, 0, 0});  // Going to hardcode everything to be zero for uniform cost search since UCS doesn't have heuristics

    while (!prio.empty()) {
        max_size = max(max_size, prio.size());  // It is going to compare which has a higher size and then keep track of whichever is larger
        node top = prio.top();  // I'm going to take the first board from the priority queue and look at it
        prio.pop();
        vector<int> current_board = top.board;
        int cost = top.cost;  // Getting the cost associated with the board we just got from the priority queue

        if (!already_seen(already_expanded, current_board)) {  // If we haven't seen this board yet then we push it to the already expanded vector and then note it's cost
            already_expanded.push_back(current_board);
            cout << "The best state to expand with a g(n) = " << cost << " is..." << endl;
            display(current_board);
            cout << endl;

            if (is_solution(current_board)) {  // If the current board we're looking at is the solution then display the end messages shown in the example report
                cout << "Goal state!" << endl << endl;
                cout << "Solution depth was " << cost << endl;
                cout << "Number of nodes expanded: " << nodes_expanded << endl;
                cout << "Max queue size: " << max_size << endl;
                return;
            }

            nodes_expanded++;  // If it's not the solution we keep expanding nodes
            vector<vector<int>> next_to = check_movement(current_board);  // This allows us to get the neighbors to see the next choice we should make

            for (int i = 0; i < next_to.size(); i ++) {
                if (!already_seen(already_expanded, next_to.at(i))) {  // If the potential boards haven't been explored yet then we explore them. This is so we don't repeat boards
                    int new_cost = cost + 1;
                    prio.push({next_to.at(i), new_cost, 0});
                }
            }
        }
    }
    cout << "Not solvable" << endl;  // If nothing worked then the puzzle was just not solvable 
}

int misplaced_tiles(vector<int> board) {
    int counter = 0;
    for (int i = 0; i < 9; i++) {
        if (board.at(i) != 0 && board.at(i) != i + 1) {  // If the value we're checking is not the blank and is not equal to what it should be (for example i = 0 we should see 1 there). Then increase counter if it's misplaced
            counter++;
        }
    }
    return counter;
}

void astar_misplaced_search(vector<int> board) {  // Exact same code as UCS but with some additions
    int nodes_expanded = 0;
    size_t max_size = 0;
    vector<vector<int>> already_expanded;
    priority_queue<node, vector<node>, compare> prio;
    prio.push({board, 0, misplaced_tiles(board)});  // A* misplaced has a heuristic so we add it in instead of hardcoding it to 0 like in UCS

    while (!prio.empty()) {
        max_size = max(max_size, prio.size());
        node top = prio.top();
        prio.pop();
        vector<int> current_board = top.board;
        int cost = top.cost;
        int heuristic = top.heuristic;  // Now we also grab the heuristic from the board we just got

        if (!already_seen(already_expanded, current_board)) {
            already_expanded.push_back(current_board);
            cout << "The best state to expand with a g(n) = " << cost << " and h(n) = " << heuristic << " is... " << endl;
            display(current_board);
            cout << endl;

            if (is_solution(current_board)) {
                cout << "Goal state!" << endl << endl;
                cout << "Solution depth was " << cost << endl;
                cout << "Number of nodes expanded: " << nodes_expanded << endl;
                cout << "Max queue size: " << max_size << endl;
                return;
            }

            nodes_expanded++;
            vector<vector<int>> next_to = check_movement(current_board);

            for (int i = 0; i < next_to.size(); i ++) {
                if (!already_seen(already_expanded, next_to.at(i))) {
                    int new_cost = cost + 1;
                    int new_heuristic = misplaced_tiles(next_to.at(i));  // Now we have to get the new heuristic
                    prio.push({next_to.at(i), new_cost, new_heuristic});
                }
            }
        }
    }
    cout << "Not solvable" << endl;
}

int manhattan_distance(vector<int> board) {
    int total_movement = 0;

    for (int i = 0; i < 9; i++) {
        int value = board.at(i);  // Get the value at the current i index and check if that value belongs in the right spot
        if (value != 0) {  // Skip over blank
            int current_row = i / 3;  // Gives us the row of the current number. For example indices 0, 1, and 2 all belong in the first row (first 3 values)
            int current_column = i % 3;  // Gives us the column of the number we're looking at. 
            int index = value - 1;  // Correct index is at value - 1 because value starts at 1 and goes to 8 while our index starts at 0
            int correct_row = index / 3;
            int correct_column = index % 3;
            total_movement = total_movement + abs(correct_row - current_row) + abs(correct_column - current_column);  // Distance can not be negative. Includes up, down, left and right movements a tile can take.
            // Say the value 2 is at row 1 column 2, its supposed to be in row 0 column 1. Which is 2 movements
        }
    }
    return total_movement;
}

void astar_manhattan_search(vector<int> board) {  // Exact same code as UCS but with some additions
    int nodes_expanded = 0;
    size_t max_size = 0;
    vector<vector<int>> already_expanded;
    priority_queue<node, vector<node>, compare> prio;
    prio.push({board, 0, manhattan_distance(board)});  // A* manhattan has a heuristic so we add it in instead of hardcoding it to 0 like in UCS

    while (!prio.empty()) {
        max_size = max(max_size, prio.size());
        node top = prio.top();
        prio.pop();
        vector<int> current_board = top.board;
        int cost = top.cost;
        int heuristic = top.heuristic;  // Now we also grab the heuristic from the board we just got

        if (!already_seen(already_expanded, current_board)) {
            already_expanded.push_back(current_board);
            cout << "The best state to expand with a g(n) = " << cost << " and h(n) = " << heuristic << " is... " << endl;
            display(current_board);
            cout << endl;

            if (is_solution(current_board)) {
                cout << "Goal state!" << endl << endl;
                cout << "Solution depth was " << cost << endl;
                cout << "Number of nodes expanded: " << nodes_expanded << endl;
                cout << "Max queue size: " << max_size << endl;
                return;
            }

            nodes_expanded++;
            vector<vector<int>> next_to = check_movement(current_board);

            for (int i = 0; i < next_to.size(); i ++) {
                if (!already_seen(already_expanded, next_to.at(i))) {
                    int new_cost = cost + 1;
                    int new_heuristic = manhattan_distance(next_to.at(i));  // Now we have to get the new heuristic
                    prio.push({next_to.at(i), new_cost, new_heuristic});
                }
            }
        }
    }
    cout << "Not solvable" << endl;
}


int main() {

    int user_input;
    int puzzle_choice;
    vector<int> user_puzzle;
    cout << "Welcome to an 8-Puzzle Solver. Enter your puzzle, using a zero to represent the blank" << endl;
    cout << "First Row: " << endl;
    for (int i = 0; i < 3; i++) {
        cin >> puzzle_choice;
        user_puzzle.push_back(puzzle_choice);
    }
    cout << "Second Row: " << endl;
    for (int i = 0; i < 3; i++) {
        cin >> puzzle_choice;
        user_puzzle.push_back(puzzle_choice);

    }
    cout << "Third Row: " << endl;
    for (int i = 0; i < 3; i++) {
        cin >> puzzle_choice;
        user_puzzle.push_back(puzzle_choice);
    }

    cout << "Select your algorithm. Choose 1 for Uniformed Cost Search, 2 for Misplaced Tile Heuristic, or 3 for Manhattan Distance Heuristic." << endl;
    int algorithmn_choice;
    cin >> algorithmn_choice;

    if (algorithmn_choice == 1) {
        uniform_cost_search(user_puzzle);
    }
    if (algorithmn_choice == 2) {
        astar_misplaced_search(user_puzzle);
    }
    if (algorithmn_choice == 3) {
        astar_manhattan_search(user_puzzle);
    }

    return 0;
}
