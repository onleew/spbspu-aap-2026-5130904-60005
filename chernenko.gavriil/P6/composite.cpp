#include "include/composite.hpp"
#include "../common/shapes/shape.hpp"
#include <cstddef>
#include <stdexcept>

void chernenko::Composite::shiftDataForward(std::size_t from)
{
  for (std::size_t i = size_; i > from; i--)
  {
    data_[i] = data_[i - 1];
  }
  size_++;
  data_[from] = nullptr;
}

void chernenko::Composite::shiftDataBack(std::size_t from)
{
  freeCell(from);
  for (std::size_t i = from + 1; i < size_; i++)
  {
    data_[i - 1] = data_[i];
  }
  data_[size_ - 1] = nullptr;
  size_--;
}

void chernenko::Composite::freeCell(std::size_t index)
{
  delete data_[index];
  data_[index] = nullptr;
}

void chernenko::Composite::freeData()
{
  for (std::size_t i = 0; i < size_; i++)
  {
    freeCell(i);
  }
}

void chernenko::Composite::deleteData()
{
  for (std::size_t i = 0; i < size_; i++)
  {
    delete data_[i];
  }
}

void chernenko::Composite::extendCapacity()
{
  if (capacity_ > max_capacity_v / 2)
  {
    throw std::overflow_error("Capacity overflow");
  }
  std::size_t tmp_cap = capacity_ * 2;
  if (tmp_cap == 0)
  {
    tmp_cap = capacity_v;
  }
  Shape** const new_data = allocateData(tmp_cap);
  for (std::size_t i = 0; i < size_; i++)
  {
    new_data[i] = data_[i];
  }
  delete[] data_;
  data_ = new_data;
  capacity_ = tmp_cap;
}

chernenko::Shape** chernenko::Composite::moveData(std::size_t target_cap)
{
  Shape** const res = allocateData(target_cap);
  for (std::size_t i = 0; i < size_; i++)
  {
    res[i] = data_[i];
  }
  return res;
}

chernenko::Shape** chernenko::Composite::copyData(
    const Shape* const* from, std::size_t from_size, std::size_t target_cap)
{
  Shape** const res = allocateData(target_cap);
  for (std::size_t i = 0; i < from_size; i++)
  {
    try
    {
      res[i] = from[i]->clone();
    }
    catch (...)
    {
      for (std::size_t j = 0; j < i; j++)
      {
        delete res[j];
      }
      delete[] res;
      throw;
    }
  }
  return res;
}

chernenko::Shape** chernenko::Composite::allocateData(std::size_t cap)
{
  return new Shape* [cap]
  {
    nullptr
  };
}

chernenko::Composite::Composite():
  data_(allocateData(capacity_v)),
  size_(0),
  capacity_(capacity_v)
{}

chernenko::Composite::Composite(const Shape* const* shapes, std::size_t k):
  data_(copyData(shapes, k, k)),
  size_(k),
  capacity_(size_)
{}

chernenko::Composite::Composite(const Composite& other):
  data_(copyData(other.data_, other.size_, other.capacity_)),
  size_(other.size_),
  capacity_(other.capacity_)
{}

chernenko::Composite::Composite(Composite&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

chernenko::Composite::~Composite()
{
  deleteData();
  delete[] data_;
}

chernenko::Composite& chernenko::Composite::operator=(const Composite& other)
{
  Shape** const tmp_data = copyData(other.data_, other.size_, other.capacity_);
  deleteData();
  delete[] data_;
  data_ = tmp_data;
  size_ = other.size_;
  capacity_ = other.capacity_;
  return *this;
}

chernenko::Composite& chernenko::Composite::operator=(Composite&& other) noexcept
{
  if (other.data_ == data_)
  {
    return *this;
  }
  deleteData();
  delete[] data_;
  data_ = other.data_;
  other.data_ = nullptr;
  size_ = other.size_;
  other.size_ = 0;
  capacity_ = other.capacity_;
  other.capacity_ = 0;
  return *this;
}

chernenko::Composite& chernenko::Composite::preappend(const Shape& shape)
{
  return add(shape, 0);
}

chernenko::Composite& chernenko::Composite::append(const Shape& shape)
{
  if (size_ == capacity_)
  {
    extendCapacity();
  }
  data_[size_] = shape.clone();
  size_++;
  return *this;
}

chernenko::Composite& chernenko::Composite::add(const Shape& shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Index is out of range of composite shape");
  }
  if (size_ == capacity_)
  {
    extendCapacity();
  }
  Shape* const tmp_shape = shape.clone();
  shiftDataForward(index);
  data_[index] = tmp_shape;
  return *this;
}

chernenko::Composite& chernenko::Composite::dropFirst()
{
  return remove(0);
}

chernenko::Composite& chernenko::Composite::dropLast()
{
  if (size_ == 0)
  {
    throw std::out_of_range("Empty composite shape");
  }
  delete data_[size_ - 1];
  data_[size_ - 1] = nullptr;
  size_--;
  return *this;
}

chernenko::Composite& chernenko::Composite::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range of composite shape");
  }
  shiftDataBack(index);
  return *this;
}

void chernenko::Composite::clear() noexcept
{
  freeData();
  size_ = 0;
}

std::size_t chernenko::Composite::size() const noexcept
{
  return size_;
}

bool chernenko::Composite::empty() const noexcept
{
  return size_ == 0;
}

chernenko::Shape& chernenko::Composite::first()
{
  if (size_ == 0)
  {
    throw std::out_of_range("Empty composite shape");
  }
  return *data_[0];
}

const chernenko::Shape& chernenko::Composite::first() const
{
  if (size_ == 0)
  {
    throw std::out_of_range("Empty composite shape");
  }
  return *data_[0];
}

chernenko::Shape& chernenko::Composite::last()
{
  if (size_ == 0)
  {
    throw std::out_of_range("Empty composite shape");
  }
  return *data_[size_ - 1];
}

const chernenko::Shape& chernenko::Composite::last() const
{
  if (size_ == 0)
  {
    throw std::out_of_range("Empty composite shape");
  }
  return *data_[size_ - 1];
}

chernenko::Shape& chernenko::Composite::operator[](std::size_t index) noexcept
{
  return *data_[index];
}

const chernenko::Shape& chernenko::Composite::operator[](std::size_t index) const noexcept
{
  return *data_[index];
}

chernenko::Shape& chernenko::Composite::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  return *data_[index];
}

const chernenko::Shape& chernenko::Composite::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  return *data_[index];
}

void chernenko::Composite::reserve(std::size_t cap)
{
  if (capacity_ > cap)
  {
    throw std::invalid_argument("New capacity less then old");
  }
  Shape** const tmp_data = moveData(cap);
  delete[] data_;
  capacity_ = cap;
  data_ = tmp_data;
}

void chernenko::Composite::shrink()
{
  Shape** const tmp_data = moveData(size_);
  delete[] data_;
  capacity_ = size_;
  data_ = tmp_data;
}

std::size_t chernenko::Composite::capacity() const noexcept
{
  return capacity_;
}
