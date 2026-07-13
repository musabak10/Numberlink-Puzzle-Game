#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct MoveNode {
    int row;
    int col;
    int old_value;
    int move_id;
    struct MoveNode *prev;
} MoveNode;

typedef struct Player {
    char username[250];
    int  total_games;
} Player;

int** allocate_matrix(int n);
void free_matrix(int **matrix, int n);
void copy_matrix_into(int **dest, int **src, int n);
int** clone_matrix(int **src, int n);
void print_matrix(int **matrix, int n);
int load_matrix_from_file(int ***matrix_ptr);
void random_placement(int **matrix, int n);
void generate_solvable_board(int **matrix, int **fixed, int **solution, int n);
int is_cell_locked(int **fixed, int row, int col);
int is_game_complete(int **matrix, int n);
int count_same_neighbors(int **matrix, int n, int r, int c, int val);
int has_2x2_block(int **matrix, int n, int r, int c, int val);
int is_placement_valid(int **matrix, int **fixed, int n,int r, int c, int val);
int validate_solution(int **matrix, int **fixed, int n);
int silent_backtrack_solve(int **matrix, int **fixed, int n);
int verify_solvable(int **matrix, int n);
MoveNode* push_move(MoveNode *top, int row, int col, int old_value, int move_id);
MoveNode* undo_move(MoveNode *top, int **matrix);
void clear_move_stack(MoveNode *top);
int calculate_score(int elapsed, int undos, int n,int source_type, int mode, int games_played);
void save_player_score(char *username, int score);
void display_scoreboard(void);
void manual_mode(int **matrix, int **fixed, int n, Player *player);
int auto_solve(int **matrix, int **fixed, int n,MoveNode **stack, int *undo_count, int *step);
void automatic_mode(int **matrix, int **fixed, int **solution, int n, Player *player);
void print_main_menu(void);
void print_mode_menu(void);

/*
 * allocate_matrix
 *
 * Purpose : Dynamically allocates an NxN integer matrix on the heap.
 * Input   : n  -- dimension of the square matrix.
 * Output  : Pointer to the allocated 2-D array (int **).
 */
int** allocate_matrix(int n){
    int i;
    int **matrix;
    matrix = (int **)malloc(sizeof(int *) * n);
    for (i = 0; i < n; i++) {
        *(matrix + i) = (int *)malloc(sizeof(int) * n);
    }
    return matrix;
}

/*
 * free_matrix
 *
 * Purpose : Releases all heap memory occupied by the NxN matrix.
 */
void free_matrix(int **matrix, int n){
    int i;
    for (i = 0; i < n; i++) {
        free(*(matrix + i));
    }
    free(matrix);
}

/*
 * copy_matrix_into
 *
 * Purpose : Copies every element of src[][] into dest[][].
 */
void copy_matrix_into(int **dest, int **src, int n){
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

/*
 * clone_matrix
 *
 * Purpose : Creates a deep copy (new allocation) of the source matrix.
 */
int** clone_matrix(int **src, int n){
    int i, j;
    int **fresh;
    fresh = allocate_matrix(n);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            fresh[i][j] = src[i][j];
        }
    }
    return fresh;
}

/*
 * print_matrix
 *
 * Purpose : Prints the NxN matrix to stdout in a formatted grid.
 */
void print_matrix(int **matrix, int n){
    int i, j;
    printf("   ");
    for (j = 0; j < n; j++) {
        printf(" %2d ", j);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%2d ", i);
        for (j = 0; j < n; j++) {
            printf("[%2d]", matrix[i][j]);
        }
        printf("\n");
    }
}
/*
 * load_matrix_from_file
 *
 * Purpose : Reads NxN integer values from a user-specified text file
 *           and fills the matrix.
 */
int load_matrix_from_file(int ***matrix_ptr){
    int i, j, value;
    FILE *f;
    char filename[100];
    int count;
    int n;
    count = 0;
    n = 0;
    printf("Enter the file name: ");
    scanf(" %[^\n]", filename);
    f = fopen(filename, "r");
    if (f == NULL) {
        printf("ERROR: Could not open the file!\n");
        return 0;
    }
    while (fscanf(f, "%d", &value) == 1) {
        count++;
    }
    while (n * n < count) {
        n++;
    }
    if (n == 0 || n * n != count) {
        printf("ERROR: File does not contain a valid square matrix!\n");
        fclose(f);
        return 0;
    }
    *matrix_ptr = allocate_matrix(n);
    rewind(f);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (fscanf(f, "%d", &value) == 1) {
                (*matrix_ptr)[i][j] = value;
            } else {
                (*matrix_ptr)[i][j] = 0;
            }
        }
    }
    fclose(f);
    printf("Matrix loaded from file successfully (Size: %dx%d).\n", n, n);
    return n;
}

/*
 * random_placement
 *
 * Purpose : Places pairs of each number 1..N into random cells of an
 *           NxN matrix.  All other cells are set to 0 (empty).
 */
void random_placement(int **matrix, int n){
    int i, j, num, r1, c1, r2, c2, attempts, found_empty;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            matrix[i][j] = 0;
        }
    }
    for (num = 1; num <= n; num++) {
        attempts = 0;
        do {
            r1 = rand() % n;
            c1 = rand() % n;
            attempts++;
            if (attempts > n * n * 20) {
                found_empty = 0;
                r1 = -1;
                for (i = 0; i < n && r1 == -1; i++) {
                    for (j = 0; j < n && r1 == -1; j++) {
                        if (matrix[i][j] == 0) {
                            r1 = i;
                            c1 = j;
                            found_empty = 1;
                        }
                    }
                }
                if (!found_empty) {
                    return;
                }
                attempts = 0;
            }
        } while (matrix[r1][c1] != 0);
        matrix[r1][c1] = num;
        attempts = 0;
        do {
            r2 = rand() % n;
            c2 = rand() % n;
            attempts++;
            if (attempts > n * n * 20) {
                found_empty = 0;
                r2 = -1;
                for (i = 0; i < n && r2 == -1; i++) {
                    for (j = 0; j < n && r2 == -1; j++) {
                        if (matrix[i][j] == 0) {
                            r2 = i;
                            c2 = j;
                            found_empty = 1;
                        }
                    }
                }
                if (!found_empty) {
                    return;
                }
                attempts = 0;
            }
        } while (matrix[r2][c2] != 0 || (r2 == r1 && c2 == c1));

        matrix[r2][c2] = num;
    }
}

/*
 * generate_solvable_board
 *
 * Purpose : Generates an NxN Numberlink puzzle that is GUARANTEED solvable,
 *           in O(N^2) time with no backtracking.
 * Input   : matrix, fixed -- pre-allocated NxN matrices, n -- dimension.
 * Output  : fixed[][] contains the two endpoints of each number (1..N).
 *           matrix[][] is set equal to fixed[][] (player's starting view).
 */
void generate_solvable_board(int **matrix, int **fixed, int **solution, int n){
    int path_r[900], path_c[900];
    int path_len, total;
    int sizes[100];
    int order[100];
    int i, j, idx, num, seg_start;
    int temp, remaining;
    int orientation, reverse_major, reverse_minor;
    int major, minor;
    total    = n * n;
    path_len = 0;
    orientation   = rand() % 2;
    reverse_major = rand() % 2;
    reverse_minor = rand() % 2;
    for (i = 0; i < n; i++) {
        if (reverse_major) {
            major = (n - 1 - i);
        } else {
            major = i;
        }
        for (j = 0; j < n; j++) {
            if ((i % 2) == 0) {
                if (reverse_minor) {
                    minor = (n - 1 - j);
                } else {
                    minor = j;
                }
            } else {
                if (reverse_minor) {
                    minor = j;
                } else {
                    minor = (n - 1 - j);
                }
            }
            if (orientation == 0) {
                path_r[path_len] = major;
                path_c[path_len] = minor;
            } else {
                path_r[path_len] = minor;
                path_c[path_len] = major;
            }
            path_len++;
        }
    }
    for (i = 0; i < n; i++) {
        sizes[i] = 2;
    }
    remaining = total - 2 * n;
    while (remaining > 0) {
        sizes[rand() % n]++;
        remaining--;
    }
    for (i = 0; i < n; i++) {
        order[i] = i + 1;
    }
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            matrix[i][j] = 0;
            fixed[i][j]  = 0;
        }
    }
    if (solution != NULL) {
        idx = 0;
        for (i = 0; i < n; i++) {
            num = order[i];
            for (j = 0; j < sizes[i]; j++) {
                solution[path_r[idx]][path_c[idx]] = num;
                idx++;
            }
        }
    }
    idx = 0;
    for (i = 0; i < n; i++) {
        num = order[i];
        seg_start = idx;
        idx = idx + sizes[i];
        fixed[path_r[seg_start]][path_c[seg_start]] = num;
        fixed[path_r[idx - 1]][path_c[idx - 1]]     = num;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            matrix[i][j] = fixed[i][j];
        }
    }
}

/*
 * is_cell_locked
 *
 * Purpose : Checks whether a cell is a fixed endpoint (non-zero in the
 *           original board) and cannot be overwritten.
 * Input   : fixed -- the initial matrix snapshot, row/col -- cell coords.
 * Output  : 1 if the cell is locked, 0 otherwise.
 */
int is_cell_locked(int **fixed, int row, int col){
    if (fixed[row][col] != 0) {
        return 1;
    }
    return 0;
}

/*
 * is_game_complete
 *
 * Purpose : Checks whether every cell in the matrix is filled (no zeros).
 * Input   : matrix -- the game board, n -- dimension.
 * Output  : 1 if no cell is zero, 0 otherwise.
 */
int is_game_complete(int **matrix, int n){
    int i, j;
    int complete;
    complete = 1;
    for (i = 0; i < n && complete; i++) {
        for (j = 0; j < n && complete; j++) {
            if (matrix[i][j] == 0) {
                complete = 0;
            }
        }
    }
    return complete;
}

/*
 * count_same_neighbors
 *
 * Purpose : Counts how many 4-connected neighbours of cell (r,c)
 *           contain the specified value.
 * Input   : matrix, n, r, c -- the cell, val -- the value to look for.
 * Output  : Count (0..4).
 */
int count_same_neighbors(int **matrix, int n, int r, int c, int val){
    int count;
    int dr[4], dc[4];
    int k, nr, nc;
    dr[0] = -1; 
	dr[1] = 1;
	dr[2] = 0;
	dr[3] = 0;
    dc[0] =  0; 
	dc[1] = 0; 
	dc[2] = -1; 
	dc[3] = 1;
    count = 0;
    for (k = 0; k < 4; k++) {
        nr = r + dr[k];
        nc = c + dc[k];
        if (nr >= 0 && nr < n && nc >= 0 && nc < n && matrix[nr][nc] == val) {
            count++;
        }
    }
    return count;
}

/*
 * has_2x2_block
 *
 * Purpose : Checks whether placing 'val' at cell (r,c) creates a 2x2
 *           block of identical values.  A 2x2 block indicates a branching
 *           path which is forbidden in Numberlink.
 * Input   : matrix (with val already placed at r,c), n, r, c, val.
 * Output  : 1 if any 2x2 block containing (r,c) is fully 'val', 0 otherwise.
 * Method  : There are up to four 2x2 squares that include cell (r,c).
 *           We check each one.
 */
int has_2x2_block(int **matrix, int n, int r, int c, int val){
    int found;
    int or_arr[4], oc_arr[4];
    int t, tr, tc;
    or_arr[0] = r - 1; 
	oc_arr[0] = c - 1;
    or_arr[1] = r - 1; 
	oc_arr[1] = c;
    or_arr[2] = r;     
	oc_arr[2] = c - 1;
    or_arr[3] = r;     
	oc_arr[3] = c;
    found = 0;
    t = 0;
    while (t < 4 && !found) {
        tr = or_arr[t];
        tc = oc_arr[t];
        if (tr >= 0 && tr + 1 < n && tc >= 0 && tc + 1 < n) {
            if (matrix[tr][tc] == val && matrix[tr][tc + 1] == val && matrix[tr + 1][tc] == val && matrix[tr + 1][tc + 1] == val) {
                found = 1;
            }
        }
        t++;
    }
    return found;
}

/*
 * is_placement_valid
 *
 * Purpose : Determines whether placing value 'val' into cell (r,c) obeys
 *           all Numberlink path constraints.
 * Input   : matrix (with val already written at r,c), fixed (initial board),
 *           n (dimension), r, c (cell), val (placed value).
 * Output  : 1 if placement is valid, 0 otherwise.
 */
int is_placement_valid(int **matrix, int **fixed, int n,int r, int c, int val){
    int my_count, nb_count, max_allowed;
    int dr[4], dc[4];
    int k, nr, nc;
    int valid;
    dr[0] = -1; 
	dr[1] = 1; 
	dr[2] = 0; 
	dr[3] = 0;
    dc[0] =  0; 
	dc[1] = 0; 
	dc[2] = -1; 
	dc[3] = 1;
    valid = 1;
    my_count = count_same_neighbors(matrix, n, r, c, val);
    if (my_count == 0) {
        valid = 0;
    }
    if (valid) {
        if (fixed[r][c] == val) {
            if (my_count > 1) {
                valid = 0;
            }
        } else {
            if (my_count > 2) {
                valid = 0;
            }
        }
    }
    k = 0;
    while (k < 4 && valid) {
        nr = r + dr[k];
        nc = c + dc[k];
        if (nr >= 0 && nr < n && nc >= 0 && nc < n && matrix[nr][nc] == val) {
            nb_count = count_same_neighbors(matrix, n, nr, nc, val);
            if (fixed[nr][nc] == val) {
                max_allowed = 1; 
            } else {
                max_allowed = 2; 
            }
            if (nb_count > max_allowed) {
                valid = 0;
            }
        }
        k++;
    }
    if (valid) {
        if (has_2x2_block(matrix, n, r, c, val)) {
            valid = 0;
        }
    }
    return valid;
}
/*
 * validate_solution
 *
 * Purpose : After all cells are filled, verify that the board is a valid
 *           Numberlink solution.  For each number 1..N.
 * Input   : matrix -- the filled board, fixed -- original endpoints,
 *           n -- dimension.
 * Output  : 1 if every number forms a single connected path through
 *           both endpoints, 0 otherwise.
 */
int validate_solution(int **matrix, int **fixed, int n){
    int i, j, num;
    int ep1_r, ep1_c, ep2_r, ep2_c;
    int **visited;
    int queue_r[900], queue_c[900];
    int front, rear;
    int dr[4], dc[4];
    int k, nr, nc, cr, cc;
    int component_size, total_count;
    int valid;
    dr[0] = -1; 
	dr[1] = 1; 
	dr[2] = 0; 
	dr[3] = 0;
    dc[0] =  0; 
	dc[1] = 0; 
	dc[2] = -1; 
	dc[3] = 1;
    valid = 1;
    for (num = 1; num <= n && valid; num++) {
        ep1_r = -1; ep1_c = -1;
        ep2_r = -1; ep2_c = -1;
        total_count = 0;
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (fixed[i][j] == num) {
                    if (ep1_r == -1) {
                        ep1_r = i;
                        ep1_c = j;
                    } else {
                        ep2_r = i;
                        ep2_c = j;
                    }
                }
                if (matrix[i][j] == num) {
                    total_count++;
                }
            }
        }
        if (ep1_r == -1 || ep2_r == -1) {
            valid = 0;
        }

        if (valid) {
            visited = allocate_matrix(n);
            for (i = 0; i < n; i++) {
                for (j = 0; j < n; j++) {
                    visited[i][j] = 0;
                }
            }
            front = 0;
            rear  = 0;
            queue_r[rear] = ep1_r;
            queue_c[rear] = ep1_c;
            rear++;
            visited[ep1_r][ep1_c] = 1;
            component_size = 1;
            while (front < rear) {
                cr = queue_r[front];
                cc = queue_c[front];
                front++;
                for (k = 0; k < 4; k++) {
                    nr = cr + dr[k];
                    nc = cc + dc[k];
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n && !visited[nr][nc] && matrix[nr][nc] == num) {
                        visited[nr][nc] = 1;
                        queue_r[rear] = nr;
                        queue_c[rear] = nc;
                        rear++;
                        component_size++;
                    }
                }
            }
            if (!visited[ep2_r][ep2_c] || component_size != total_count) {
                valid = 0;
            }

            free_matrix(visited, n);
        }
    }

    return valid;
}

/*
 * silent_backtrack_solve
 *
 * Purpose : Recursive backtracking Numberlink solver (no console output).
 *           Fills empty cells by trying each candidate value that is
 *           adjacent, validating Numberlink constraints, and recursing.
 * Input   : matrix -- board to solve IN PLACE,
 *           fixed  -- the initial board (read-only, for endpoint detection),
 *           n      -- dimension.
 * Output  : 1 if fully solved, 0 otherwise.
 */
int path_solve(int **matrix, int **fixed, int n, int num, int cr, int cc, int *ep2_r, int *ep2_c, int *ep1_r, int *ep1_c, MoveNode **stack, int *undo_count, int *step);
int path_solve(int **matrix, int **fixed, int n, int num, int cr, int cc, int *ep2_r, int *ep2_c, int *ep1_r, int *ep1_c, MoveNode **stack, int *undo_count, int *step){
    int k, nr, nc, next_num;
    int dr[4], dc[4];
    dr[0] = -1; 
	dr[1] = 1; 
	dr[2] = 0; 
	dr[3] = 0;
    dc[0] =  0; 
	dc[1] = 0; 
	dc[2] = -1; 
	dc[3] = 1;
    if (num > n) {
        if (is_game_complete(matrix, n)) {
            return validate_solution(matrix, fixed, n);
        } else {
            return 0;
        }
    }
    if (ep1_r[num] == -1) {
        next_num = num + 1;
        while (next_num <= n && ep1_r[next_num] == -1) {
            next_num++;
        }
        if (next_num > n) {
            if (is_game_complete(matrix, n)) {
                return validate_solution(matrix, fixed, n);
            } else {
                return 0;
            }
        }
        return path_solve(matrix, fixed, n, next_num, ep1_r[next_num], ep1_c[next_num], ep2_r, ep2_c, ep1_r, ep1_c, stack, undo_count, step);
    }
    for (k = 0; k < 4; k++) {
        nr = cr + dr[k];
        nc = cc + dc[k];
        if (nr == ep2_r[num] && nc == ep2_c[num]) {
            next_num = num + 1;
            while (next_num <= n && ep1_r[next_num] == -1) {
                next_num++;
            }
            if (step != NULL) {
                (*step)++;
                printf("Step %d: Path for %d completed!\n", *step, num);
                print_matrix(matrix, n);
            }
            if (next_num > n) {
                if (is_game_complete(matrix, n) && validate_solution(matrix, fixed, n)) return 1;
            } else {
                if (path_solve(matrix, fixed, n, next_num, ep1_r[next_num], ep1_c[next_num], ep2_r, ep2_c, ep1_r, ep1_c, stack, undo_count, step)) return 1;
            }
            if (step != NULL) {
                printf("UNDO: Path for %d reverted.\n", num);
            }
        }
    }
    for (k = 0; k < 4; k++) {
        nr = cr + dr[k];
        nc = cc + dc[k];
        if (nr >= 0 && nr < n && nc >= 0 && nc < n && matrix[nr][nc] == 0) {
            matrix[nr][nc] = num;
            if (is_placement_valid(matrix, fixed, n, nr, nc, num)) {
                if (stack != NULL) *stack = push_move(*stack, nr, nc, 0, 0);
                if (path_solve(matrix, fixed, n, num, nr, nc, ep2_r, ep2_c, ep1_r, ep1_c, stack, undo_count, step)) return 1;
                if (stack != NULL) *stack = undo_move(*stack, matrix);
                if (undo_count != NULL) (*undo_count)++;
            }
            matrix[nr][nc] = 0;
        }
    }
    return 0;
}

int path_solve_wrapper(int **matrix, int **fixed, int n, MoveNode **stack, int *undo_count, int *step) {
    int ep1_r[101], ep1_c[101], ep2_r[101], ep2_c[101];
    int i, j, v, start_num;
    for (i = 0; i <= n; i++) {
        ep1_r[i] = -1; ep1_c[i] = -1;
        ep2_r[i] = -1; ep2_c[i] = -1;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (fixed[i][j] != 0) {
                v = fixed[i][j];
                if (v <= n) {
                    if (ep1_r[v] == -1) {
                        ep1_r[v] = i; ep1_c[v] = j;
                    } else {
                        ep2_r[v] = i; ep2_c[v] = j;
                    }
                }
            }
        }
    }
    start_num = 1;
    while (start_num <= n && ep1_r[start_num] == -1) start_num++;
    if (start_num > n) {
        if (is_game_complete(matrix, n)) {
            return validate_solution(matrix, fixed, n);
        } else {
            return 0;
        }
    }
    return path_solve(matrix, fixed, n, start_num, ep1_r[start_num], ep1_c[start_num], ep2_r, ep2_c, ep1_r, ep1_c, stack, undo_count, step);
}

int silent_backtrack_solve(int **matrix, int **fixed, int n){
    return path_solve_wrapper(matrix, fixed, n, NULL, NULL, NULL);
}

/*
 * verify_solvable
 *
 * Purpose : Determines whether a matrix can actually be solved by running
 *           the full Numberlink backtracking solver on a disposable copy.
 * Input   : matrix -- the original board (NOT modified), n -- dimension.
 * Output  : 1 if the solver found a complete valid solution, 0 otherwise.
 */
int verify_solvable(int **matrix, int n){
    int **copy;
    int result;
    copy = clone_matrix(matrix, n);
    result = silent_backtrack_solve(copy, matrix, n);
    free_matrix(copy, n);
    return result;
}


/*
 * push_move
 *
 * Purpose : Records a move on the undo stack before modifying a cell.
 * Input   : top -- current stack top, row/col -- cell position,
 *           old_value -- value the cell had before the move.
 * Output  : Pointer to the new stack top.
 */
MoveNode *push_move(MoveNode *top, int row, int col, int old_value, int move_id){
    MoveNode *node;
    node = (MoveNode *)malloc(sizeof(MoveNode));
    node->row = row;
    node->col = col;
    node->old_value = old_value;
    node->move_id = move_id;
    node->prev = top;
    return node;
}

/*
 * undo_move
 *
 * Purpose : Reverts the most recent move by restoring the saved cell value.
 * Input   : top -- current stack top, matrix -- the game board.
 * Output  : Pointer to the new stack top (previous node).
 */
MoveNode *undo_move(MoveNode *top, int **matrix){
    MoveNode *temp;
    int target_id;
    if (top == NULL) {
        printf("No move to undo!\n");
        return NULL;
    }
    target_id = top->move_id;
    while (top != NULL && top->move_id == target_id) {
        matrix[top->row][top->col] = top->old_value;
        temp = top->prev;
        free(top);
        top = temp;
    }
    return top;
}

/*
 * clear_move_stack
 *
 * Purpose : Frees every node remaining on the undo stack.
 */
void clear_move_stack(MoveNode *top){
    MoveNode *temp;
    while (top != NULL) {
        temp = top->prev;
        free(top);
        top = temp;
    }
}
/*
 * calculate_score
 *
 * Purpose : Computes a numeric score based on game performance.
 * Formula :score = 1000 + (n*20) + mode_bonus + source_bonus + (games*2) - (elapsed*4) - (undos*20)
 */
int calculate_score(int elapsed, int undos, int n,int source_type, int mode, int games_played){
    int time_penalty, undo_penalty, experience;
    int mode_bonus, source_bonus, size_bonus, result;
    time_penalty = elapsed * 4;
    undo_penalty = undos * 20;
    size_bonus = n * 20;
    experience = games_played * 2;
    if (mode == 0) {
        mode_bonus = 50;
    } else {
        mode_bonus = 0;
    }
    if (source_type == 0) {
        source_bonus = 50;
    } else {
        source_bonus = -50;
    }
    result = 1000 + size_bonus + mode_bonus + source_bonus + experience - time_penalty - undo_penalty;
    if (result < 0) {
        result = 0;
    }
    return result;
}

/*
 * save_player_score
 *
 * Purpose : Appends a player's score to the SCORE.txt file.
 */
void save_player_score(char *username, int score){
    FILE *f;
    char usernames[500][250];
    int scores[500];
    int count;
    char line[300];
    char temp_user[250];
    int temp_score;
    int found_read, found_save;
    int i;
    count = 0;
    f = fopen("SCORE.txt", "r");
    if (f != NULL) {
        while (count < 500 && fgets(line, sizeof(line), f)) {
            if (line[0] != '\n' && line[0] != '\r') {
                if (sscanf(line, "%[^,],%d", temp_user, &temp_score) == 2) {
                    found_read = 0;
                    for (i = 0; i < count && !found_read; i++) {
                        if (strcmp(usernames[i], temp_user) == 0) {
                            found_read = 1;
                            if (temp_score > scores[i]) {
                                scores[i] = temp_score;
                            }
                        }
                    }
                    if (!found_read) {
                        strcpy(usernames[count], temp_user);
                        scores[count] = temp_score;
                        count++;
                    }
                }
            }
        }
        fclose(f);
    }
    found_save = 0;
    for (i = 0; i < count && !found_save; i++) {
        if (strcmp(usernames[i], username) == 0) {
            found_save = 1;
            if (score > scores[i]) {
                scores[i] = score; 
            }
        }
    }
    if (!found_save && count < 500) {
        strcpy(usernames[count], username);
        scores[count] = score;
        count++;
    }
    f = fopen("SCORE.txt", "w");
    if (f == NULL) {
        printf("ERROR: Could not open the score file for writing!\n");
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(f, "%s,%d\n", usernames[i], scores[i]);
    }
    fclose(f);
}

/*
 * display_scoreboard
 *
 * Purpose : Reads SCORE.txt and prints all recorded scores to stdout.
 */
void display_scoreboard(void){
    FILE *f;
    char usernames[500][250];
    int scores[500];
    int count;
    char line[300];
    char temp_user[250];
    int temp_score;
    int found;
    int i, j;
    count = 0;
    f = fopen("SCORE.txt", "r");
    if (f == NULL) {
        printf("ERROR: Could not open the score file!\n");
        return;
    }
    while (count < 500 && fgets(line, sizeof(line), f)) {
        if (line[0] != '\n' && line[0] != '\r') {
            if (sscanf(line, "%[^,],%d", temp_user, &temp_score) == 2) {
                found = 0;
                for (i = 0; i < count && !found; i++) {
                    if (strcmp(usernames[i], temp_user) == 0) {
                        found = 1;
                        if (temp_score > scores[i]) {
                            scores[i] = temp_score;
                        }
                    }
                }
                if (!found) {
                    strcpy(usernames[count], temp_user);
                    scores[count] = temp_score;
                    count++;
                }
            }
        }
    }
    fclose(f);
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            if (scores[j] > scores[i]) {
                temp_score = scores[i];
                scores[i] = scores[j];
                scores[j] = temp_score;
                strcpy(temp_user, usernames[i]);
                strcpy(usernames[i], usernames[j]);
                strcpy(usernames[j], temp_user);
            }
        }
    }
    printf("\n============================\n");
    printf("   USERNAME      |  SCORE\n");
    printf("============================\n");
    for (i = 0; i < count; i++) {
        printf("  %-14s  |  %d\n", usernames[i], scores[i]);
    }
    printf("============================\n\n");
}
/*
 * manual_mode
 *
 * Purpose : Interactive mode where the player extends paths by selecting
 *           a source cell (non-zero, at the tip of a path) and an adjacent
 *           empty target cell.  The source value is COPIED to the target
 *           (the source keeps its value), effectively extending the path.
 * Input   :
 *   matrix -- the current game board (modified in place)
 *   fixed  -- the original fixed cell map (read-only reference)
 *   n      -- board dimension
 *   player -- current player info (games count is incremented)
 * Rules   :
 *   - Target must be an EMPTY cell (0).
 *   - Source must be NON-ZERO.
 *   - Source and target must be 4-adjacent.
 *   - The placement must satisfy Numberlink constraints (no branching,no 2x2 blocks, endpoint limits).
 */
void manual_mode(int **matrix, int **fixed, int n, Player *player){
    MoveNode *stack;
    int r1, c1, r2, c2, choice, undo_count, step_count;
    int dr_val, dc_val, score;
    time_t start_time, end_time;
    int elapsed;
    int running;
    int step_r, step_c, dist, val, curr_r, curr_c;
    int can_draw, d, valid_line, cells_drawn, current_move_id;
    MoveNode *temp;

    stack      = NULL;
    undo_count = 0;
    step_count = 0;
    running    = 1;
    current_move_id = 0;
	printf("\n--- MANUAL MODE STARTED ---\n");
    printf("Select a source cell (with a value) and an adjacent empty target.\n");
    printf("The value will be COPIED to extend the path.\n\n");
    print_matrix(matrix, n);
    start_time = time(NULL);
    while (!is_game_complete(matrix, n) && running) {
        printf("\n1-Make a move  2-UNDO  3-Quit\nYour choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Source (row col): ");
            scanf("%d %d", &r1, &c1);
            printf("Target (row col): ");
            scanf("%d %d", &r2, &c2);
            if (r1 < 0 || r1 >= n || c1 < 0 || c1 >= n ||r2 < 0 || r2 >= n || c2 < 0 || c2 >= n) {
                printf("INVALID COORDINATES!\n");
            } else if (matrix[r1][c1] == 0) {
                printf("INVALID MOVE: The source cell is empty!\n");
                undo_count++;
            } else {
                dr_val = r2 - r1;
                dc_val = c2 - c1;
                if ((dr_val == 0 && dc_val != 0) || (dc_val == 0 && dr_val != 0)) {
                    step_r = (dr_val == 0) ? 0 : ((dr_val > 0) ? 1 : -1);
                    step_c = (dc_val == 0) ? 0 : ((dc_val > 0) ? 1 : -1);
                    dist = (dr_val == 0) ? ((dc_val > 0) ? dc_val : -dc_val) : ((dr_val > 0) ? dr_val : -dr_val);
                    val = matrix[r1][c1];
                    curr_r = r1;
                    curr_c = c1;
                    can_draw = 1;
                    for (d = 1; d < dist && can_draw; d++) {
                        curr_r += step_r;
                        curr_c += step_c;
                        if (matrix[curr_r][curr_c] != 0) {
                            can_draw = 0;
                        }
                    }
					if (can_draw) {
                        curr_r += step_r;
                        curr_c += step_c;
                        if (matrix[curr_r][curr_c] != 0 && matrix[curr_r][curr_c] != val) {
                            can_draw = 0; 
                        }
                    }

                    if (!can_draw) {
                        printf("INVALID MOVE: The path is blocked or target is invalid!\n");
                        undo_count++;
                    } else {
                        valid_line = 1;
                        cells_drawn = 0;
                        curr_r = r1;
                        curr_c = c1;
                        current_move_id++;
                        for (d = 1; d <= dist && valid_line; d++) {
                            curr_r += step_r;
                            curr_c += step_c;
                            if (d == dist && matrix[curr_r][curr_c] == val) {
                                printf("Connected to endpoint!\n");
                            } else {
                                matrix[curr_r][curr_c] = val;
                                stack = push_move(stack, curr_r, curr_c, 0, current_move_id);
                                cells_drawn++;
                            }
                        }

                        if (valid_line) {
                            step_count++;
                            printf("Move %d completed (Line drawn).\n", step_count);
                            print_matrix(matrix, n);
                        } else {
                            for (d = 0; d < cells_drawn; d++) {
                                if (stack != NULL) {
                                    matrix[stack->row][stack->col] = stack->old_value;
                                    temp = stack;
                                    stack = stack->prev;
                                    free(temp);
                                }
                            }
                            printf("INVALID MOVE: Violates path rules while drawing!\n");
                            undo_count++;
                        }
                    }
                } else if (dr_val == 0 && dc_val == 0) {
                    printf("INVALID MOVE: Source and target are the same!\n");
                    undo_count++;
                } else {
                    printf("INVALID MOVE: Only straight movement is allowed!\n");
                    undo_count++;
                }
            }
        } else if (choice == 2) {
            stack = undo_move(stack, matrix);
            undo_count++;
            printf("Last move has been undone.\n");
            print_matrix(matrix, n);
        } else if (choice == 3) {
            printf("Leaving the game...\n");
            clear_move_stack(stack);
            running = 0;
        } else {
            printf("Invalid choice!\n");
        }
    }
    if (is_game_complete(matrix, n) && validate_solution(matrix, fixed, n)) {
        end_time = time(NULL);
        elapsed  = (int)(end_time - start_time);

        printf("\n*** GAME COMPLETED! ***\n");
        printf("Time: %d seconds | UNDO: %d\n", elapsed, undo_count);
        print_matrix(matrix, n);

        player->total_games++;
        score = calculate_score(elapsed, undo_count, n, 0, 0,
                                player->total_games);
        printf("Score: %d\n", score);
        save_player_score(player->username, score);

        clear_move_stack(stack);
    }
}


/*
 * auto_solve
 *
 * Purpose : Solves the Numberlink puzzle automatically using recursive
 *           backtracking with constraint validation.  Prints each step.
 * Input   :
 *   matrix     -- current board state (modified in place)
 *   fixed      -- original fixed cells (for endpoint detection)
 *   n          -- board dimension
 *   stack      -- pointer to undo stack
 *   undo_count -- pointer to undo counter
 *   step       -- pointer to step counter
 * Output  : 1 if solution found, 0 otherwise.
 */
int auto_solve(int **matrix, int **fixed, int n,MoveNode **stack, int *undo_count, int *step){
    return path_solve_wrapper(matrix, fixed, n, stack, undo_count, step);
}

int find_full_path(int **actual_solution, int n, int num, int cr, int cc, int ep2_r, int ep2_c, int *path_r, int *path_c, int path_len, int target_len) {
    int k, nr, nc, v, visited;
    int dr[4], dc[4];
    dr[0] = -1; dr[1] = 1; dr[2] = 0; dr[3] = 0;
    dc[0] =  0; dc[1] = 0; dc[2] = -1; dc[3] = 1;

    path_r[path_len] = cr;
    path_c[path_len] = cc;
    path_len++;

    if (cr == ep2_r && cc == ep2_c) {
        if (path_len == target_len) return 1;
        return 0;
    }

    for (k = 0; k < 4; k++) {
        nr = cr + dr[k];
        nc = cc + dc[k];
        if (nr >= 0 && nr < n && nc >= 0 && nc < n && actual_solution[nr][nc] == num) {
            visited = 0;
            for (v = 0; v < path_len && !visited; v++) {
                if (path_r[v] == nr && path_c[v] == nc) {
                    visited = 1;
                }
            }
            if (!visited) {
                if (find_full_path(actual_solution, n, num, nr, nc, ep2_r, ep2_c, path_r, path_c, path_len, target_len)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/*
 * automatic_mode
 *
 * Purpose : Wrapper that launches the automatic Numberlink solver,
 *           measures time, computes the score, and saves it.
 */
void automatic_mode(int **matrix, int **fixed, int **solution, int n, Player *player){
    int solved, i, j, v;
    int **actual_solution;
    time_t start_time, end_time;
    int elapsed, score;
    int num, step_count;
    int ep1_r[101], ep1_c[101], ep2_r[101], ep2_c[101];
    int path_r[900], path_c[900];
    int path_len, seg_start, seg_end, dr_val, dc_val, next_dr, next_dc;
    int sr, sc, er, ec, idx, found_next, target_len, r, c;
    int matching_dir, has_zero;
    actual_solution = NULL;
    printf("\n--- AUTOMATIC MODE STARTED ---\n");
    print_matrix(matrix, n);

    start_time = time(NULL);

    if (solution != NULL) {
        actual_solution = solution;
        solved = 1;
    } else {
        if (!verify_solvable(matrix, n)) {
            printf("\n*** NO SOLUTION FOUND ***\n");
            printf("The solver determined that this matrix is unsolvable.\n");
            return;
        }
        actual_solution = clone_matrix(matrix, n);
        solved = silent_backtrack_solve(actual_solution, fixed, n);
    }

    if (solved) {
        step_count = 0;
        for (i = 0; i <= n; i++) {
            ep1_r[i] = -1; ep1_c[i] = -1;
            ep2_r[i] = -1; ep2_c[i] = -1;
        }
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (fixed[i][j] != 0) {
                    v = fixed[i][j];
                    if (v <= n) {
                        if (ep1_r[v] == -1) {
                            ep1_r[v] = i; ep1_c[v] = j;
                        } else {
                            ep2_r[v] = i; ep2_c[v] = j;
                        }
                    }
                }
            }
        }

        for (num = 1; num <= n; num++) {
            if (ep1_r[num] != -1) {
                target_len = 0;
                for (r = 0; r < n; r++) {
                    for (c = 0; c < n; c++) {
                        if (actual_solution[r][c] == num) target_len++;
                    }
                }
                
                path_len = 0;
                found_next = find_full_path(actual_solution, n, num, ep1_r[num], ep1_c[num], ep2_r[num], ep2_c[num], path_r, path_c, path_len, target_len);
                
                if (found_next) {
                    path_len = target_len;
                    
                    seg_start = 0;
                    while (seg_start < path_len - 1) {
                        dr_val = path_r[seg_start + 1] - path_r[seg_start];
                        dc_val = path_c[seg_start + 1] - path_c[seg_start];
                        
                        seg_end = seg_start + 1;
                        matching_dir = 1;
                        while (seg_end + 1 < path_len && matching_dir) {
                            next_dr = path_r[seg_end + 1] - path_r[seg_end];
                            next_dc = path_c[seg_end + 1] - path_c[seg_end];
                            if (next_dr == dr_val && next_dc == dc_val) {
                                seg_end++;
                            } else {
                                matching_dir = 0;
                            }
                        }
                        
                        sr = path_r[seg_start];
                        sc = path_c[seg_start];
                        er = path_r[seg_end];
                        ec = path_c[seg_end];
                        
                        has_zero = 0;
                        for (idx = seg_start + 1; idx <= seg_end && !has_zero; idx++) {
                            if (matrix[path_r[idx]][path_c[idx]] == 0) {
                                has_zero = 1;
                            }
                        }
                        
                        if (has_zero) {
                            step_count++;
                            printf("\nStep %d:\n", step_count);
                            printf("Source (row col): %d %d\n", sr, sc);
                            printf("Target (row col): %d %d\n", er, ec);
                            
                            for (idx = seg_start + 1; idx <= seg_end; idx++) {
                                matrix[path_r[idx]][path_c[idx]] = num;
                            }
                            
                            print_matrix(matrix, n);
                        }
                        
                        seg_start = seg_end;
                    }
                }
            }
        }
        
        end_time = time(NULL);
        elapsed  = (int)(end_time - start_time);
        printf("\n*** AUTOMATIC MODE COMPLETED! ***\n");
        printf("Time: %d seconds\n", elapsed);
        
        player->total_games++;
        score = calculate_score(elapsed, 0, n, 1, 1, player->total_games);
        printf("Score: %d\n", score);
        save_player_score(player->username, score);
        
    } else {
        printf("\n*** NO SOLUTION FOUND ***\n");
    }
    
    if (solution == NULL && actual_solution != NULL) {
        free_matrix(actual_solution, n);
    }
}
/*
 * print_main_menu
 *
 * Purpose : Displays the main menu options to the player.
 */
void print_main_menu(void){
    printf("\n---------- NUMBERLINK PUZZLE GAME ----------\n");
    printf("1 - CREATE RANDOM MATRIX\n");
    printf("2 - LOAD MATRIX FROM FILE\n");
    printf("3 - SHOW PLAYER SCORES\n");
    printf("4 - EXIT\n\n");
}

/*
 * print_mode_menu
 *
 * Purpose : Displays the game mode selection sub-menu.
 */
void print_mode_menu(void){
    printf("1 - Manual Mode\n");
    printf("2 - Automatic Mode\n");
    printf("3 - Return to Main Menu\n\n");
}
int main(){
    int n, choice, mode_choice;
    int **matrix, **fixed, **solution;
    Player player;
    int prev_n;
    int **temp_matrix;
    int loaded_n;
    choice = 0;
    n = 0;
    prev_n = 0;
    matrix = NULL;
    fixed = NULL;
    solution = NULL;
    player.total_games = 0;
    player.username[0] = '\0';
    srand((unsigned int)time(NULL));
    while (choice != 4) {
        print_main_menu();
        printf("YOUR CHOICE: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("ENTER YOUR USERNAME: ");
            scanf(" %[^\n]", player.username);
            printf("ENTER BOARD SIZE (N): ");
            scanf("%d", &n);
            if (matrix != NULL) {
                free_matrix(matrix, prev_n);
                free_matrix(fixed, prev_n);
                if (solution != NULL) {
                    free_matrix(solution, prev_n);
                    solution = NULL;
                }
            }
            matrix = allocate_matrix(n);
            fixed = allocate_matrix(n);
            solution = allocate_matrix(n);
            prev_n = n;
            generate_solvable_board(matrix, fixed, solution, n);
            printf("\nGenerated Matrix:\n");
            print_matrix(matrix, n);
            mode_choice = 0;
            while (mode_choice != 3) {
                print_mode_menu();
                printf("YOUR CHOICE: ");
                scanf("%d", &mode_choice);
                if (mode_choice == 1) {
                    manual_mode(matrix, fixed, n, &player);
                    copy_matrix_into(matrix, fixed, n);
                    printf("\nMatrix reset for new game:\n");
                    print_matrix(matrix, n);
                } else if (mode_choice == 2) {
                    automatic_mode(matrix, fixed, solution, n, &player);
                    copy_matrix_into(matrix, fixed, n);
                    printf("\nMatrix reset for new game:\n");
                    print_matrix(matrix, n);
                } else if (mode_choice == 3) {
                    printf("Returning to main menu...\n");
                } else {
                    printf("Invalid choice!\n");
                }
            }

        } else if (choice == 2) {

            printf("ENTER YOUR USERNAME: ");
            scanf(" %[^\n]", player.username);

            temp_matrix = NULL;
            loaded_n = load_matrix_from_file(&temp_matrix);

            if (loaded_n > 0) {
                if (matrix != NULL) {
                    free_matrix(matrix, prev_n);
                    free_matrix(fixed, prev_n);
                    if (solution != NULL) {
                        free_matrix(solution, prev_n);
                        solution = NULL;
                    }
                }
                n = loaded_n;
                matrix = temp_matrix;
                fixed = allocate_matrix(n);
                prev_n = n;

                copy_matrix_into(fixed, matrix, n);

                if (!verify_solvable(matrix, n)) {
                    printf("\nERROR: The loaded matrix has NO solution!\n");
                    printf("Returning to main menu...\n");
                    free_matrix(matrix, n);
                    free_matrix(fixed, n);
                    matrix = NULL;
                    fixed  = NULL;
                    prev_n = 0;
                } else {
                    printf("\nLoaded Matrix:\n");
                    print_matrix(matrix, n);

                    mode_choice = 0;
                while (mode_choice != 3) {
                    print_mode_menu();
                    printf("YOUR CHOICE: ");
                    scanf("%d", &mode_choice);
                    if (mode_choice == 1) {
                        manual_mode(matrix, fixed, n, &player);
                        copy_matrix_into(matrix, fixed, n);
                        printf("\nMatrix reset for new game:\n");
                        print_matrix(matrix, n);
                    } else if (mode_choice == 2) {
                        automatic_mode(matrix, fixed, NULL, n, &player);
                        copy_matrix_into(matrix, fixed, n);
                        printf("\nMatrix reset for new game:\n");
                        print_matrix(matrix, n);
                    } else if (mode_choice == 3) {
                        printf("Returning to main menu...\n");
                    } else {
                        printf("Invalid choice!\n");
                    }
                }
            }
            }
        } else if (choice == 3) {
            display_scoreboard();

        } else if (choice == 4) {
            printf("Exiting the program...\n");

        } else {
            printf("Invalid choice!\n");
        }
    }
    if (matrix != NULL) {
        free_matrix(matrix, prev_n);
        free_matrix(fixed, prev_n);
    }

    return 0;
}
