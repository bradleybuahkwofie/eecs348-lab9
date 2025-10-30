#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <cstdlib>   // std::abs

// ----- Types -----
using Matrix = std::vector<std::vector<int>>;

struct DiagSums {
    long long mainSum;
    long long secondarySum;
};

// ----- Prototypes -----
bool readSquareMatrices(const std::string& filename, Matrix& A, Matrix& B, int& N);
void printMatrix(const Matrix& M, const std::string& title = "");
Matrix addMatrices(const Matrix& A, const Matrix& B);
Matrix multiplyMatrices(const Matrix& A, const Matrix& B);
DiagSums diagonalSums(const Matrix& M);
bool swapRows(Matrix& M, int r1, int r2);
bool swapCols(Matrix& M, int c1, int c2);
bool updateCell(Matrix& M, int r, int c, int value);

// ----- Helpers -----
static int colWidth(const Matrix& M) {
    int mx = 0;
    for (const auto& row : M)
        for (int v : row)
            mx = std::max(mx, std::abs(v)); // <cstdlib> abs for int
    int w = (mx == 0 ? 1 : static_cast<int>(std::to_string(mx).size()));
    return std::max(2, w) + 1;
}

// ----- I/O & Core Ops -----
bool readSquareMatrices(const std::string& filename, Matrix& A, Matrix& B, int& N) {
    std::ifstream file(filename);
    if (!file) return false;

    if (!(file >> N) || N <= 0) return false;

    A.assign(N, std::vector<int>(N));
    B.assign(N, std::vector<int>(N));

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (!(file >> A[i][j])) return false;

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (!(file >> B[i][j])) return false;

    return true;
}

void printMatrix(const Matrix& M, const std::string& title) {
    if (!title.empty()) std::cout << title << "\n";
    if (M.empty()) { std::cout << "(empty)\n"; return; }
    int w = colWidth(M);
    for (const auto& row : M) {
        for (int v : row) std::cout << std::setw(w) << v;
        std::cout << '\n';
    }
}

Matrix addMatrices(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    Matrix C(n, std::vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix multiplyMatrices(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    Matrix C(n, std::vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            int aik = A[i][k];
            for (int j = 0; j < n; ++j)
                C[i][j] += aik * B[k][j];
        }
    return C;
}

DiagSums diagonalSums(const Matrix& M) {
    int n = static_cast<int>(M.size());
    long long mainSum = 0, secondarySum = 0;
    for (int i = 0; i < n; ++i) {
        mainSum      += M[i][i];
        secondarySum += M[i][n - 1 - i];
    }
    return {mainSum, secondarySum};
}

bool swapRows(Matrix& M, int r1, int r2) {
    int n = static_cast<int>(M.size());
    if (r1 < 0 || r2 < 0 || r1 >= n || r2 >= n) return false;
    std::swap(M[r1], M[r2]);
    return true;
}

bool swapCols(Matrix& M, int c1, int c2) {
    int n = static_cast<int>(M.size());
    if (n == 0) return false;
    if (c1 < 0 || c2 < 0 || c1 >= n || c2 >= n) return false;
    for (int i = 0; i < n; ++i) std::swap(M[i][c1], M[i][c2]);
    return true;
}

bool updateCell(Matrix& M, int r, int c, int value) {
    int n = static_cast<int>(M.size());
    if (r < 0 || c < 0 || r >= n || c >= n) return false;
    M[r][c] = value;
    return true;
}

// ----- Menu -----
static void showMenu() {
    std::cout << "\n=== Matrix Operations ===\n"
              << "1) Print matrices A and B\n"
              << "2) Add A + B\n"
              << "3) Multiply A * B\n"
              << "4) Diagonal sums of A (main & secondary)\n"
              << "5) Swap rows in A\n"
              << "6) Swap columns in A\n"
              << "7) Update element in A\n"
              << "0) Exit\n"
              << "Choose: ";
}

int main() {

    std::string filename;
    std::cout << "Enter input file name: "<< std::flush;
    std::cin >> filename;

    Matrix A, B;
    int N = 0;
    if (!readSquareMatrices(filename, A, B, N)) {
        std::cout << "Error: failed to read matrices from \"" << filename << "\".\n";
        return 1;
    }

    int choice;
    while (true) {
        showMenu();
        if (!(std::cin >> choice)) return 0;
        if (choice == 0) break;

        switch (choice) {
            case 1:
                printMatrix(A, "\nMatrix A:");
                printMatrix(B, "\nMatrix B:");
                break;
            case 2: {
                Matrix C = addMatrices(A, B);
                printMatrix(C, "\nA + B:");
                break;
            }
            case 3: {
                Matrix C = multiplyMatrices(A, B);
                printMatrix(C, "\nA * B:");
                break;
            }
            case 4: {
                DiagSums ds = diagonalSums(A);
                std::cout << "\nDiagonal sums of A\n";
                std::cout << "Main diagonal sum: " << ds.mainSum << '\n';
                std::cout << "Secondary diagonal sum: " << ds.secondarySum << '\n';
                break;
            }
            case 5: {
                int r1, r2;
                std::cout << "Enter two row indices to swap (0-based): ";
                std::cin >> r1 >> r2;
                if (swapRows(A, r1, r2))
                    printMatrix(A, "\nA after swapping rows:");
                else
                    std::cout << "Invalid row indices.\n";
                break;
            }
            case 6: {
                int c1, c2;
                std::cout << "Enter two column indices to swap (0-based): ";
                std::cin >> c1 >> c2;
                if (swapCols(A, c1, c2))
                    printMatrix(A, "\nA after swapping columns:");
                else
                    std::cout << "Invalid column indices.\n";
                break;
            }
            case 7: {
                int r, c, val;
                std::cout << "Enter row, column, and new value (0-based r c val): ";
                std::cin >> r >> c >> val;
                if (updateCell(A, r, c, val))
                    printMatrix(A, "\nA after update:");
                else
                    std::cout << "Invalid indices.\n";
                break;
            }
            default:
                std::cout << "Unknown choice.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
