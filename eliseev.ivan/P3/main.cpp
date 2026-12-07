#include <iostream>
#include <fstream>
#include <new>

namespace eliseev
{
  const int ERROR_INVALID_INPUT = 1;
  const int ERROR_CALCULATION_FAILED = 2;

  const int EXPECTED_ARGC = 4;
  const int MODE_FIXED = 1;
  const size_t MAX_FIXED_SIZE = 10000;

  int* createMatrix(size_t rows, size_t cols)
  {
    const size_t total = rows * cols;
    int* const matrix = new (std::nothrow) int[total];
    if (matrix == nullptr)
    {
      throw ERROR_CALCULATION_FAILED;
    }
    return matrix;
  }

  void readSizes(std::ifstream& in, size_t& rows, size_t& cols)
  {
    if (!(in >> rows >> cols))
    {
      throw ERROR_INVALID_INPUT;
    }
  }

  void readMatrix(std::ifstream& in, int* matrix, size_t rows, size_t cols)
  {
    for (size_t i = 0; i < rows; ++i)
    {
      for (size_t j = 0; j < cols; ++j)
      {
        if (!(in >> matrix[i * cols + j]))
        {
          throw ERROR_INVALID_INPUT;
        }
      }
    }

    char c = '\0';
    if (in >> c)
    {
      throw ERROR_INVALID_INPUT;
    }
  }

  size_t countColsNoSame(const int* matrix, size_t rows, size_t cols)
  {
    size_t count = 0;
    for (size_t j = 0; j < cols; ++j)
    {
      bool has_same = false;
      for (size_t i = 1; i < rows; ++i)
      {
        if (matrix[i * cols + j] == matrix[(i - 1) * cols + j])
        {
          has_same = true;
          break;
        }
      }
      if (!has_same)
      {
        ++count;
      }
    }
    return count;
  }

  size_t countNonZeroDiagonals(const int* matrix, size_t rows, size_t cols)
  {
    size_t count = 0;

    for (size_t k = 0; k < rows + cols - 1; ++k)
    {
      bool has_zero = false;
      for (size_t i = 0; i < rows; ++i)
      {
        if (k >= i && (k - i) < cols)
        {
          if (matrix[i * cols + (k - i)] == 0)
          {
            has_zero = true;
            break;
          }
        }
      }
      if (!has_zero)
      {
        ++count;
      }
    }
    return count;
  }

  void processMatrix(const int* matrix, size_t rows, size_t cols, std::ofstream& out)
  {
    const size_t var9 = countColsNoSame(matrix, rows, cols);
    const size_t var18 = countNonZeroDiagonals(matrix, rows, cols);

    out << var9 << '\n';
    out << var18 << '\n';
  }

  void runFixed(std::ifstream& in, std::ofstream& out)
  {
    static int flat[MAX_FIXED_SIZE];

    size_t rows = 0, cols = 0;
    readSizes(in, rows, cols);

    if (rows == 0 || cols == 0)
    {
      return;
    }

    if (rows > MAX_FIXED_SIZE / cols)
    {
      throw ERROR_INVALID_INPUT;
    }

    readMatrix(in, flat, rows, cols);
    processMatrix(flat, rows, cols, out);
  }

  void runDynamic(std::ifstream& in, std::ofstream& out)
  {
    size_t rows = 0, cols = 0;
    readSizes(in, rows, cols);

    if (rows == 0 || cols == 0)
    {
      return;
    }

    int* const matrix = createMatrix(rows, cols);

    try
    {
      readMatrix(in, matrix, rows, cols);
    }
    catch (int e)
    {
      delete[] matrix;
      throw e;
    }

    processMatrix(matrix, rows, cols, out);

    delete[] matrix;
  }

  int parseNum(const char* const s)
  {
    if (!s || !*s)
    {
      throw ERROR_INVALID_INPUT;
    }
    if (s[0] != '1' && s[0] != '2')
    {
      throw ERROR_INVALID_INPUT;
    }
    if (s[1] != '\0')
    {
      throw ERROR_INVALID_INPUT;
    }
    return s[0] - '0';
  }
}

int main(int argc, char* argv[])
{
  using namespace eliseev;

  try
  {
    if (argc != EXPECTED_ARGC)
    {
      throw ERROR_INVALID_INPUT;
    }

    const int num = parseNum(argv[1]);

    std::ifstream in(argv[2]);
    if (!in.is_open())
    {
      throw ERROR_INVALID_INPUT;
    }
    std::ofstream out(argv[3]);
    if (!out.is_open())
    {
      throw ERROR_INVALID_INPUT;
    }

    if (num == MODE_FIXED)
    {
      runFixed(in, out);
    }
    else
    {
      runDynamic(in, out);
    }
  }
  catch (int e)
  {
    std::cerr << "Error " << e << '\n';
    return e;
  }

  return 0;
}
