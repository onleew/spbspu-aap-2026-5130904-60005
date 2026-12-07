#include <cstddef>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace tanriverdikivanc {
  const int argument_error = 1;
  const int input_error = 2;
  const int expected_argc = 4;
  const std::size_t max_fixed_elements = 10000;

  bool readDimension(std::istream& input, std::size_t& value)
  {
    if ((input >> std::ws).peek() == '-') {
      return false;
    }

    return static_cast< bool >(input >> value);
  }

  bool readMatrix(std::istream& input, long long* matrix, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      if (!(input >> matrix[i])) {
        return false;
      }
    }

    char extra = '\0';
    if (input >> extra) {
      return false;
    }

    return true;
  }

  void transformMatrix(long long* matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t top = 0;
    std::size_t bottom = rows;
    std::size_t left = 0;
    std::size_t right = cols;
    long long step = 1;

    while (top < bottom && left < right) {
      for (std::size_t col = left; col < right; ++col) {
        matrix[top * cols + col] -= step++;
      }
      ++top;

      for (std::size_t row = top; row < bottom; ++row) {
        matrix[row * cols + right - 1] -= step++;
      }
      --right;

      if (top < bottom) {
        for (std::size_t col = right; col > left; --col) {
          matrix[(bottom - 1) * cols + col - 1] -= step++;
        }
        --bottom;
      }

      if (left < right) {
        for (std::size_t row = bottom; row > top; --row) {
          matrix[(row - 1) * cols + left] -= step++;
        }
        ++left;
      }
    }
  }

  long long minSecondaryParallelSum(const long long* matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0) {
      return 0;
    }

    bool has_result = false;
    long long minimum = 0;

    for (std::size_t diagonal = 0; diagonal < rows + cols - 1; ++diagonal) {
      if (diagonal == cols - 1) {
        continue;
      }

      long long sum = 0;

      for (std::size_t row = 0; row < rows; ++row) {
        if (diagonal >= row && diagonal - row < cols) {
          sum += matrix[row * cols + diagonal - row];
        }
      }

      if (!has_result || sum < minimum) {
        minimum = sum;
        has_result = true;
      }
    }

    return has_result ? minimum : 0;
  }

  bool writeResults(
      std::ostream& output, const long long* original, std::size_t rows, std::size_t cols, long long* transformed)
  {
    const std::size_t count = rows * cols;

    for (std::size_t i = 0; i < count; ++i) {
      transformed[i] = original[i];
    }

    transformMatrix(transformed, rows, cols);

    output << rows << ' ' << cols;

    for (std::size_t i = 0; i < count; ++i) {
      output << ' ' << transformed[i];
    }

    output << '\n';
    output << minSecondaryParallelSum(original, rows, cols) << '\n';

    return output.good();
  }

  int run(int argc, char** argv)
  {
    if (argc != expected_argc) {
      std::cerr << "Error: expected num, input and output arguments\n";
      return argument_error;
    }

    if (std::strcmp(argv[1], "1") != 0 && std::strcmp(argv[1], "2") != 0) {
      std::cerr << "Error: num must be 1 or 2\n";
      return argument_error;
    }

    const bool fixed_mode = std::strcmp(argv[1], "1") == 0;

    std::ifstream input(argv[2]);
    if (!input) {
      std::cerr << "Error: cannot open input file\n";
      return argument_error;
    }

    std::ofstream output(argv[3]);
    if (!output) {
      std::cerr << "Error: cannot open output file\n";
      return argument_error;
    }

    std::size_t rows = 0;
    std::size_t cols = 0;

    if (!readDimension(input, rows) || !readDimension(input, cols) || ((rows == 0) != (cols == 0))
        || (cols != 0 && rows > std::numeric_limits< std::size_t >::max() / cols)) {
      std::cerr << "Error: invalid matrix dimensions\n";
      return input_error;
    }

    const std::size_t count = rows * cols;

    if (fixed_mode && count > max_fixed_elements) {
      std::cerr << "Error: matrix is too large for fixed mode\n";
      return input_error;
    }

    if (fixed_mode) {
      long long matrix[max_fixed_elements];
      long long transformed[max_fixed_elements];

      if (!readMatrix(input, matrix, count)) {
        std::cerr << "Error: invalid matrix data\n";
        return input_error;
      }

      if (!writeResults(output, matrix, rows, cols, transformed)) {
        std::cerr << "Error: cannot write output\n";
        return argument_error;
      }
    } else {
      long long* const matrix = new (std::nothrow) long long[count];
      long long* const transformed = new (std::nothrow) long long[count];

      if (count > 0 && (matrix == nullptr || transformed == nullptr)) {
        delete[] matrix;
        delete[] transformed;
        std::cerr << "Error: memory allocation failed\n";
        return input_error;
      }

      if (!readMatrix(input, matrix, count)) {
        delete[] matrix;
        delete[] transformed;
        std::cerr << "Error: invalid matrix data\n";
        return input_error;
      }

      const bool written = writeResults(output, matrix, rows, cols, transformed);

      delete[] matrix;
      delete[] transformed;

      if (!written) {
        std::cerr << "Error: cannot write output\n";
        return argument_error;
      }
    }

    return 0;
  }
}

int main(int argc, char** argv)
{
  return tanriverdikivanc::run(argc, argv);
}
