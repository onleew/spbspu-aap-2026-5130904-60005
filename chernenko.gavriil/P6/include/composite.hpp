#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include "../../common/shapes/shape.hpp"
#include <cstddef>
#include <limits>

namespace chernenko
{

  class Composite final
  {
  public:
    Composite();
    Composite(const Shape* const* shapes, std::size_t k);
    Composite(const Composite& other);
    Composite(Composite&& other) noexcept;

    ~Composite();

    Composite& operator=(const Composite& other);
    Composite& operator=(Composite&& other) noexcept;

    Composite& preappend(const Shape& shape);
    Composite& append(const Shape& shape);
    Composite& add(const Shape& shape, std::size_t index);
    Composite& dropFirst();
    Composite& dropLast();
    Composite& remove(std::size_t index);
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& operator[](std::size_t index) noexcept;
    const Shape& operator[](std::size_t index) const noexcept;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    void reserve(std::size_t cap);
    void shrink();
    std::size_t capacity() const noexcept;
  private:
    Shape** data_;
    std::size_t size_;
    std::size_t capacity_;

    static constexpr std::size_t capacity_v = 10;
    static constexpr std::size_t max_capacity_v = std::numeric_limits< std::size_t >::max();

    void shiftDataForward(std::size_t from);
    void shiftDataBack(std::size_t from);
    void freeCell(std::size_t index);
    void freeData();
    void deleteData();
    void extendCapacity();
    Shape** moveData(std::size_t target_cap);
    Shape** copyData(const Shape* const* from, std::size_t from_size, std::size_t target_cap);
    Shape** allocateData(std::size_t cap);
  };
}

#endif
