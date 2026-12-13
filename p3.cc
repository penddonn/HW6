#ifndef CS100_HW6_P3_CC
#define CS100_HW6_P3_CC

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T> class Dynarray {
  static_assert(!std::is_reference_v<T>, "Dynarray cannot store references");
  static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>,
                "Dynarray elements cannot be const or volatile");

public:
  using size_type = std::size_t;
  using value_type = T;
  using pointer = T *;
  using reference = T &;
  using const_pointer = const T *;
  using const_reference = const T &;
  using iterator = pointer;
  using const_iterator = const_pointer;
  using difference_type = std::ptrdiff_t;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
  size_type mSize = 0;
  pointer mData = nullptr;

  template <typename Initialize>
  static pointer allocateAndInitialize(size_type size, Initialize initialize) {
    if (size == 0)
      return nullptr;

    std::allocator<value_type> allocator;
    pointer data = allocator.allocate(size);
    try {
      initialize(data);
    } catch (...) {
      allocator.deallocate(data, size);
      throw;
    }
    return data;
  }

public:
  Dynarray() noexcept = default;

  explicit Dynarray(size_type size)
      : mSize{size}, mData{allocateAndInitialize(size, [size](pointer data) {
          std::uninitialized_value_construct_n(data, size);
        })} {}

  Dynarray(size_type size, const_reference value) : Dynarray(size) {
    std::fill_n(begin(), size, value);
  }

  template <typename ForwardIter,
            typename = std::enable_if_t<std::is_base_of_v<
                std::forward_iterator_tag,
                typename std::iterator_traits<ForwardIter>::iterator_category>>>
  Dynarray(ForwardIter first, ForwardIter last)
      : Dynarray(first == last
                     ? size_type{0}
                     : static_cast<size_type>(std::distance(first, last))) {
    if (!empty())
      std::copy(first, last, begin());
  }

  Dynarray(const Dynarray &other)
      : mSize{other.mSize},
        mData{allocateAndInitialize(other.mSize, [&other](pointer data) {
          std::uninitialized_copy_n(other.begin(), other.size(), data);
        })} {}

  Dynarray(Dynarray &&other) noexcept
      : mSize{std::exchange(other.mSize, 0)},
        mData{std::exchange(other.mData, nullptr)} {}

  Dynarray &operator=(const Dynarray &other) {
    if (this != &other) {
      Dynarray copy{other};
      std::swap(mSize, copy.mSize);
      std::swap(mData, copy.mData);
    }
    return *this;
  }

  Dynarray &operator=(Dynarray &&other) noexcept {
    if (this != &other) {
      Dynarray moved{std::move(other)};
      std::swap(mSize, moved.mSize);
      std::swap(mData, moved.mData);
    }
    return *this;
  }

  ~Dynarray() {
    if (mData != nullptr) {
      std::destroy_n(mData, mSize);
      std::allocator<value_type>{}.deallocate(mData, mSize);
    }
  }

  size_type size() const noexcept { return mSize; }
  bool empty() const noexcept { return mSize == 0; }

  reference at(size_type index) {
    if (index >= mSize)
      throw std::out_of_range{"Dynarray index out of range!"};
    return mData[index];
  }

  const_reference at(size_type index) const {
    if (index >= mSize)
      throw std::out_of_range{"Dynarray index out of range!"};
    return mData[index];
  }

  reference operator[](size_type index) noexcept { return mData[index]; }
  const_reference operator[](size_type index) const noexcept {
    return mData[index];
  }

  iterator begin() noexcept { return mData; }
  const_iterator begin() const noexcept { return mData; }
  const_iterator cbegin() const noexcept { return begin(); }

  iterator end() noexcept { return empty() ? mData : mData + mSize; }
  const_iterator end() const noexcept {
    return empty() ? mData : mData + mSize;
  }
  const_iterator cend() const noexcept { return end(); }

  reverse_iterator rbegin() noexcept { return reverse_iterator{end()}; }
  const_reverse_iterator rbegin() const noexcept {
    return const_reverse_iterator{end()};
  }
  const_reverse_iterator crbegin() const noexcept { return rbegin(); }

  reverse_iterator rend() noexcept { return reverse_iterator{begin()}; }
  const_reverse_iterator rend() const noexcept {
    return const_reverse_iterator{begin()};
  }
  const_reverse_iterator crend() const noexcept { return rend(); }

  friend bool operator==(const Dynarray &left, const Dynarray &right) {
    return left.size() == right.size() &&
           std::equal(left.begin(), left.end(), right.begin());
  }

  friend bool operator!=(const Dynarray &left, const Dynarray &right) {
    return !(left == right);
  }

  friend bool operator<(const Dynarray &left, const Dynarray &right) {
    return std::lexicographical_compare(left.begin(), left.end(),
                                        right.begin(), right.end());
  }

  friend bool operator>(const Dynarray &left, const Dynarray &right) {
    return right < left;
  }

  friend bool operator<=(const Dynarray &left, const Dynarray &right) {
    return !(right < left);
  }

  friend bool operator>=(const Dynarray &left, const Dynarray &right) {
    return !(left < right);
  }

  friend std::ostream &operator<<(std::ostream &out, const Dynarray &array) {
    out << '[';
    for (size_type index = 0; index < array.size(); ++index) {
      if (index != 0)
        out << ", ";
      out << array[index];
    }
    return out << ']';
  }
};

template <typename ForwardIter>
Dynarray(ForwardIter, ForwardIter)
    -> Dynarray<typename std::iterator_traits<ForwardIter>::value_type>;

#endif
