
#include <iostream>
#include <fstream>
#include <cstddef>
#include <new>

namespace laptev {

  const std::size_t max_fixed_elements = 10000;
  const std::size_t expected_args = 4;

  const int exit_ok = 0;
  const int exit_bad_args = 1;
  const int exit_io_error = 2;

  enum Mode { mode_fixed = 1, mode_dynamic = 2 };

  bool parseMode(const char* arg, Mode& out)
  {
    if (arg == nullptr || arg[0] == '\0' || arg[1] != '\0') {
      return false;
    }
    if (arg[0] == '1') {
      out = mode_fixed;
      return true;
    }
    if (arg[0] == '2') {
      out = mode_dynamic;
      return true;
    }
    return false;
  }

  bool readMatrix(std::ifstream& input, int* a, std::size_t total)
  {
    for (std::size_t k = 0; k < total; ++k) {
      if (!(input >> a[k])) {
        std::cerr << "Cannot read matrix element\n";
        return false;
      }
    }
    return true;
  }

  std::size_t numRowLsr(const int* a, std::size_t rows, std::size_t cols)
  {
    std::size_t best_row = 0;
    std::size_t best_len = 0;

    for (std::size_t i = 0; i < rows; ++i) {
      std::size_t cur_len = 1;
      std::size_t row_best = (cols > 0) ? 1 : 0;

      for (std::size_t j = 1; j < cols; ++j) {
        if (a[i * cols + j] == a[i * cols + j - 1]) {
          ++cur_len;
        } else {
          cur_len = 1;
        }

        if (cur_len > row_best) {
          row_best = cur_len;
        }
      }

      if (row_best > best_len) {
        best_len = row_best;
        best_row = i + 1;
      }
    }

    return best_row;
  }

  std::size_t cntNzrDig(const int* a, std::size_t rows, std::size_t cols)
  {
    std::size_t count = 0;

    for (std::size_t d = 1; d < cols; ++d) {
      bool has_zero = false;
      bool has_elem = false;

      for (std::size_t i = 0; i < rows; ++i) {
        const std::size_t j = i + d;

        if (j >= cols) {
          break;
        }

        has_elem = true;

        if (a[i * cols + j] == 0) {
          has_zero = true;
          break;
        }
      }

      if (has_elem && !has_zero) {
        ++count;
      }
    }

    for (std::size_t d = 1; d < rows; ++d) {
      bool has_zero = false;
      bool has_elem = false;

      for (std::size_t j = 0; j < cols; ++j) {
        const std::size_t i = j + d;

        if (i >= rows) {
          break;
        }

        has_elem = true;

        if (a[i * cols + j] == 0) {
          has_zero = true;
          break;
        }
      }

      if (has_elem && !has_zero) {
        ++count;
      }
    }

    return count;
  }

  void writeResults(std::ofstream& output, const int* data, std::size_t rows, std::size_t cols)
  {
    const std::size_t r12 = numRowLsr(data, rows, cols);
    const std::size_t r18 = cntNzrDig(data, rows, cols);

    output << r12 << '\n';
    output << r18 << '\n';
  }
}

int main(int argc, char** argv)
{
  if (argc != static_cast< int >(laptev::expected_args)) {
    std::cerr << "Usage: ./lab num input output\n";
    return laptev::exit_bad_args;
  }

  laptev::Mode mode = laptev::mode_fixed;

  if (!laptev::parseMode(argv[1], mode)) {
    std::cerr << "First parameter must be 1 or 2\n";
    return laptev::exit_bad_args;
  }

  std::ifstream input(argv[2]);

  if (!input) {
    std::cerr << "Cannot open input file\n";
    return laptev::exit_io_error;
  }

  std::ofstream output(argv[3]);

  if (!output) {
    std::cerr << "Cannot open output file\n";
    return laptev::exit_io_error;
  }

  std::size_t input_rows = 0;
  std::size_t input_cols = 0;

  if (!(input >> input_rows >> input_cols)) {
    std::cerr << "Cannot read matrix sizes\n";
    return laptev::exit_io_error;
  }

  const std::size_t rows = input_rows;
  const std::size_t cols = input_cols;

  int* data = nullptr;

  const std::size_t total = rows * cols;

  if (mode == laptev::mode_fixed) {
    int fixed_buf[laptev::max_fixed_elements];

    if (total > laptev::max_fixed_elements) {
      std::cerr << "Matrix too large for fixed mode\n";
      return laptev::exit_io_error;
    }

    if (!laptev::readMatrix(input, fixed_buf, total)) {
      return laptev::exit_io_error;
    }

    data = fixed_buf;

    laptev::writeResults(output, data, rows, cols);

  } else {
    if (total > 0) {
      data = new (std::nothrow) int[total];

      if (data == nullptr) {
        std::cerr << "Cannot allocate memory\n";
        return laptev::exit_io_error;
      }

      if (!laptev::readMatrix(input, data, total)) {
        delete[] data;
        return laptev::exit_io_error;
      }
    }

    laptev::writeResults(output, data, rows, cols);

    delete[] data;
  }

  return output.good() ? laptev::exit_ok : laptev::exit_io_error;
}
