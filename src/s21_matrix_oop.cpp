#include "s21_matrix_oop.h"

#include <cmath>

S21Matrix::S21Matrix(S21Matrix &&other)
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.matrix_ = nullptr;
  other.rows_ = 0;
  other.cols_ = 0;
}

S21Matrix::S21Matrix(const S21Matrix &other) {
  this->cols_ = other.cols_;
  this->rows_ = other.rows_;
  if (rows_ > 0 && cols_ > 0) {
    matrix_ = new double *[rows_] {};
  }
  for (int i = 0; i < rows_; i++) {
    matrix_[i] = new double[cols_]{};
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
};

double &S21Matrix::operator()(int i, int j) {
  if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
    throw std::out_of_range("Индексы выходят за пределы матрицы");
  }
  return matrix_[i][j];
}

S21Matrix::S21Matrix() : rows_(0), cols_(0), matrix_(nullptr){};

S21Matrix::S21Matrix(int rows, int cols)
    : rows_(rows), cols_(cols), matrix_(nullptr) {
  matrix_ = new double *[rows];
  for (int i = 0; i < rows; i++) matrix_[i] = new double[cols]{};
};

S21Matrix::~S21Matrix() {
  for (int i = 0; i < this->rows_; i++) {
    delete[] this->matrix_[i];
  }
  delete[] this->matrix_;
}

bool S21Matrix::CheckSize(const S21Matrix &other) {
  int flag = true;
  if (this->rows_ != other.rows_ || this->cols_ != other.cols_) flag = false;
  return flag;
}

bool S21Matrix::EqMatrix(const S21Matrix &other) {
  bool flag = true;
  if (!CheckSize(other))
    flag = false;
  else {
    for (int i = 0; i < this->rows_; i++) {
      for (int j = 0; j < this->cols_; j++) {
        if (this->matrix_[i][j] != other.matrix_[i][j]) flag = false;
      }
    }
  }
  return flag;
}

void S21Matrix::SumMatrix(const S21Matrix &other) {
  if (!CheckSize(other))
    throw std::logic_error("Некорректная размерность матриц");
  else {
    for (int i = 0; i < this->rows_; i++) {
      for (int j = 0; j < this->cols_; j++) {
        this->matrix_[i][j] += other.matrix_[i][j];
      }
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix &other) {
  if (!CheckSize(other))
    throw std::logic_error("Некорректная размерность матриц");
  else {
    for (int i = 0; i < this->rows_; i++) {
      for (int j = 0; j < this->cols_; j++) {
        this->matrix_[i][j] -= other.matrix_[i][j];
      }
    }
  }
}

void S21Matrix::MulNumber(const double num) {
  for (int i = 0; i < this->rows_; i++) {
    for (int j = 0; j < this->cols_; j++) {
      this->matrix_[i][j] *= num;
    }
  }
}

S21Matrix &S21Matrix::operator=(const S21Matrix &other) {
  if (this != &other) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }
    delete[] matrix_;

    rows_ = other.rows_;
    cols_ = other.cols_;
    matrix_ = new double *[rows_];
    for (int i = 0; i < rows_; ++i) {
      matrix_[i] = new double[cols_];
      for (int j = 0; j < cols_; ++j) {
        matrix_[i][j] = other.matrix_[i][j];
      }
    }
  }
  return *this;
}
void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (this->rows_ != other.cols_)
    throw std::logic_error("Некорректная размерность матриц");
  else {
    S21Matrix result(this->rows_, other.cols_);
    for (int i = 0; i < this->rows_; i++) {
      for (int j = 0; j < other.rows_; j++) {
        for (int k = 0; k < this->cols_; k++) {
          result.matrix_[i][j] += this->matrix_[i][k] * other.matrix_[k][j];
        }
      }
    }
    *this = result;
  }
}

S21Matrix S21Matrix::Transpose() {
  S21Matrix transponse(this->cols_, this->rows_);
  for (int i = 0; i < this->rows_; i++) {
    for (int j = 0; j < this->cols_; j++) {
      transponse.matrix_[j][i] = this->matrix_[i][j];
    }
  }
  return transponse;
}

S21Matrix S21Matrix::Minor(int row, int col) {
  S21Matrix Minor(this->rows_ - 1, this->cols_ - 1);
  int now_row = 0;
  for (int i = 0; i < rows_; i++) {
    int now_col = 0;
    if (i != row) {
      for (int j = 0; j < cols_; j++) {
        if (j != col) {
          Minor.matrix_[now_row][now_col] = this->matrix_[i][j];
          now_col += 1;
        }
      }
      now_row += 1;
    }
  }
  return Minor;
}

double S21Matrix::Determinant() {
  if (rows_ != cols_) {
    throw std::logic_error("Матрица должна быть квадратной");
  }
  if (rows_ == 0) {
    throw std::invalid_argument("Детерминант пустой матрицы неопределён");
  }
  double det = 0.0;
  if (rows_ == 1) {
    det = matrix_[0][0];
  } else if (rows_ == 2) {
    det = (matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0]);
  } else {
    for (int x = 0; x < cols_; ++x) {
      S21Matrix submatrix = Minor(0, x);
      det += pow(-1, x) * matrix_[0][x] * submatrix.Determinant();
    }
  }
  return det;
}

S21Matrix S21Matrix::CalcComplements() {
  if (this->rows_ != this->cols_) {
    throw std::invalid_argument("Матрица должна быть квадратной");
  }
  S21Matrix result(this->rows_, this->cols_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      S21Matrix MinorMatrix(this->rows_ - 1, this->cols_ - 1);
      MinorMatrix = this->Minor(i, j);
      result.matrix_[i][j] = MinorMatrix.Determinant() * pow(-1, (i + j));
    }
  }
  return result;
}

S21Matrix S21Matrix::InverseMatrix() {
  if (rows_ != cols_) {
    throw std::logic_error("Матрица должна быть квадратной");
  }

  double determinant = this->Determinant();

  if (std::fabs(determinant) < 1e-7) {
    throw std::logic_error(
        "Определитель матрицы равен нулю, обратной матрицы не существует");
  }

  S21Matrix complementsMatrix = this->CalcComplements();

  S21Matrix adjugateMatrix = complementsMatrix.Transpose();

  S21Matrix inverseMatrix(rows_, cols_);
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      inverseMatrix(i, j) = adjugateMatrix(i, j) / determinant;
    }
  }

  return inverseMatrix;
}

S21Matrix S21Matrix::operator+(const S21Matrix &other) {
  S21Matrix result = S21Matrix(*this);
  result.SumMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix &other) {
  S21Matrix result = S21Matrix(*this);
  result.SubMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const S21Matrix &other) {
  S21Matrix result = S21Matrix(*this);
  result.MulMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const double num) {
  S21Matrix result = S21Matrix(*this);
  result.MulNumber(num);
  return result;
}

bool S21Matrix::operator==(const S21Matrix &other) {
  return (this->EqMatrix(other));
}

S21Matrix &S21Matrix::operator+=(const S21Matrix &other) {
  S21Matrix::SumMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator-=(const S21Matrix &other) {
  S21Matrix::SubMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const S21Matrix &other) {
  S21Matrix::MulMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const double num) {
  S21Matrix::MulNumber(num);
  return *this;
}
