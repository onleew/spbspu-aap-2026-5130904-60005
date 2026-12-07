#include <iostream>
#include <fstream>
#include <cstddef>
#include <limits>
#include <new>

namespace kirillin
{
  const int ret_ok = 0;
  const int ret_args_error = 1;
  const int ret_data_error = 2;
  const int mode_fixed = 1;
  const int mode_dynamic = 2;
  const size_t max_capacity = 10000;
  const int expected_argc = 4;

  size_t min(size_t a, size_t b)
  {
    if (a < b)
    {
      return a;
    }
    return b;
  }

  bool parseMode(const char *arg, int &mode)
  {
    if (arg == nullptr || arg[0] == '\0' || arg[1] != '\0')
    {
      return false;
    }
    if (arg[0] == '1')
    {
      mode = mode_fixed;
      return true;
    }
    if (arg[0] == '2')
    {
      mode = mode_dynamic;
      return true;
    }
    return false;
  }

  bool isNumber(const char *str)
  {
    if (str == nullptr || str[0] == '\0')
    {
      return false;
    }
    for (const char *p = str; *p; ++p)
    {
      if (*p < '0' || *p > '9')
      {
        return false;
      }
    }
    return true;
  }

  bool safeSub(int &val, int step)
  {
    if (val < std::numeric_limits< int >::min() + step)
    {
      return false;
    }
    val -= step;
    return true;
  }

  bool safeAdd(int &val, int step)
  {
    if (val > std::numeric_limits< int >::max() - step)
    {
      return false;
    }
    val += step;
    return true;
  }

  bool processVariant5(int *mat, size_t rows, size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return true;
    }
    size_t top = 0, bottom = rows - 1, left = 0, right = cols - 1;
    int step = 1;
    while (top <= bottom && left <= right)
    {
      for (size_t i = left; i <= right; ++i)
      {
        if (!safeSub(mat[top * cols + i], step++))
        {
          return false;
        }
      }
      ++top;
      for (size_t i = top; i <= bottom; ++i)
      {
        if (!safeSub(mat[i * cols + right], step++))
        {
          return false;
        }
      }
      if (right == 0)
      {
        break;
      }
      --right;
      if (top <= bottom)
      {
        for (size_t i = right + 1; i-- > left;)
        {
          if (!safeSub(mat[bottom * cols + i], step++))
          {
            return false;
          }
        }
        --bottom;
      }
      if (left <= right)
      {
        for (size_t i = bottom + 1; i-- > top;)
        {
          if (!safeSub(mat[i * cols + left], step++))
          {
            return false;
          }
        }
        ++left;
      }
    }
    return true;
  }

  bool processVariant8(int *mat, size_t rows, size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return true;
    }
    const size_t smaller = min(rows, cols);
    const size_t layers = smaller / 2 + smaller % 2;
    for (size_t l = 0; l < layers; ++l)
    {
      const int step = static_cast< int >(l + 1);
      for (size_t i = l; i < cols - l; ++i)
      {
        if (!safeAdd(mat[l * cols + i], step))
        {
          return false;
        }
      }
      for (size_t i = l + 1; i < rows - l; ++i)
      {
        if (!safeAdd(mat[i * cols + (cols - 1 - l)], step))
        {
          return false;
        }
      }
      if (rows - 1 - l > l)
      {
        for (size_t i = cols - 1 - l; i > l; --i)
        {
          if (!safeAdd(mat[(rows - 1 - l) * cols + (i - 1)], step))
          {
            return false;
          }
        }
      }
      if (cols - 1 - l > l)
      {
        for (size_t i = rows - 1 - l; i > l + 1; --i)
        {
          if (!safeAdd(mat[(i - 1) * cols + l], step))
          {
            return false;
          }
        }
      }
    }
    return true;
  }

  void printMatrix(std::ostream &output, const int *mat, size_t rows, size_t cols, size_t total)
  {
    output << rows << " " << cols;
    for (size_t i = 0; i < total; ++i)
    {
      output << " " << mat[i];
    }
    output << "\n";
  }

  bool readDimensions(std::istream &input, size_t &rows, size_t &cols)
  {
    long long r = 0, c = 0;
    if (!(input >> r >> c))
    {
      return false;
    }
    if (r < 0 || c < 0)
    {
      return false;
    }
    if (static_cast< unsigned long long >(r) > std::numeric_limits< size_t >::max())
    {
      return false;
    }
    if (static_cast< unsigned long long >(c) > std::numeric_limits< size_t >::max())
    {
      return false;
    }
    rows = static_cast< size_t >(r);
    cols = static_cast< size_t >(c);
    return true;
  }

  bool safeTotal(size_t rows, size_t cols, size_t &total)
  {
    if (rows != 0 && cols > std::numeric_limits< size_t >::max() / rows)
    {
      return false;
    }
    total = rows * cols;
    if (total >= static_cast< size_t >(std::numeric_limits< int >::max()))
    {
      return false;
    }
    return true;
  }

  bool processBoth(
      std::istream &input, std::ostream &output, int *mat, int *tmp, size_t rows, size_t cols, size_t total)
  {
    for (size_t i = 0; i < total; ++i)
    {
      if (!(input >> mat[i]))
      {
        return false;
      }
    }

    char extra = '\0';
    if (input >> extra)
    {
      return false;
    }

    for (size_t i = 0; i < total; ++i)
    {
      tmp[i] = mat[i];
    }
    if (!processVariant5(tmp, rows, cols))
    {
      return false;
    }
    printMatrix(output, tmp, rows, cols, total);

    for (size_t i = 0; i < total; ++i)
    {
      tmp[i] = mat[i];
    }
    if (!processVariant8(tmp, rows, cols))
    {
      return false;
    }
    printMatrix(output, tmp, rows, cols, total);

    return true;
  }

  bool processFixed(std::istream &input, std::ostream &output, size_t rows, size_t cols, size_t total)
  {
    if (total > max_capacity)
    {
      return false;
    }
    int mat_stack[max_capacity];
    int tmp_stack[max_capacity];
    return processBoth(input, output, mat_stack, tmp_stack, rows, cols, total);
  }

  bool processDynamic(std::istream &input, std::ostream &output, size_t rows, size_t cols, size_t total)
  {
    int *mat = nullptr;
    int *tmp = nullptr;
    try
    {
      mat = new int[total];
      tmp = new int[total];
    }
    catch (const std::bad_alloc &)
    {
      delete[] mat;
      return false;
    }
    const bool ok = processBoth(input, output, mat, tmp, rows, cols, total);
    delete[] mat;
    delete[] tmp;
    return ok;
  }

  bool readAndProcess(std::istream &input, std::ostream &output, int mode)
  {
    size_t rows = 0, cols = 0;
    if (!readDimensions(input, rows, cols))
    {
      return false;
    }
    size_t total = 0;
    if (!safeTotal(rows, cols, total))
    {
      return false;
    }
    if (total == 0)
    {
      output << rows << " " << cols << "\n";
      output << rows << " " << cols << "\n";
      return true;
    }
    if (mode == mode_fixed)
    {
      return processFixed(input, output, rows, cols, total);
    }
    return processDynamic(input, output, rows, cols, total);
  }
}

int main(int argc, char **argv)
{
  if (argc < kirillin::expected_argc)
  {
    std::cerr << "Not enough arguments" << std::endl;
    return kirillin::ret_args_error;
  }
  if (argc > kirillin::expected_argc)
  {
    std::cerr << "Too many arguments" << std::endl;
    return kirillin::ret_args_error;
  }

  int mode = 0;
  if (!kirillin::parseMode(argv[1], mode))
  {
    if (kirillin::isNumber(argv[1]))
    {
      std::cerr << "First parameter is out of range" << std::endl;
    }
    else
    {
      std::cerr << "First parameter is not a number" << std::endl;
    }
    return kirillin::ret_args_error;
  }

  std::ifstream input(argv[2]);
  if (!input)
  {
    std::cerr << "Cannot open input file" << std::endl;
    return kirillin::ret_args_error;
  }
  std::ofstream output(argv[3]);
  if (!output)
  {
    std::cerr << "Cannot open output file" << std::endl;
    return kirillin::ret_args_error;
  }

  if (!kirillin::readAndProcess(input, output, mode))
  {
    std::cerr << "Invalid input, overflow, or memory allocation failed" << std::endl;
    return kirillin::ret_data_error;
  }
  return kirillin::ret_ok;
}
