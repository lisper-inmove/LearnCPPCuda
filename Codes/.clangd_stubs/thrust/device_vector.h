// clangd stub — 为 Thrust 类型提供简化声明以供 LSP 补全/跳转
// CUDA 13.0 CCCL 头文件模板过于复杂，clangd 无法解析其真实实现。
// 此 stub 只声明 public 接口，让 d_vec.begin()/d_vec.size() 等能够补全。
// 真实编译由 nvcc 使用 CCCL 实际头文件完成，不受此 stub 影响。

#pragma once

#include <stddef.h>  // size_t, ptrdiff_t
#include <stdint.h>  // int64_t

// __host__/__device__ 由 CUDA 头文件定义，stub 可能先于它们被 include
#ifndef __host__
#define __host__
#endif
#ifndef __device__
#define __device__
#endif

namespace std {
template <typename> class allocator;
template <typename> class initializer_list;
}

namespace thrust {

// ─── execution policies ──────────────────────────────────────────────────

struct host_execution_policy {};
struct device_execution_policy {};

constexpr device_execution_policy device{};
constexpr host_execution_policy host{};

namespace detail {

// ─── device_ptr ───────────────────────────────────────────────────────────

template <typename T>
class device_ptr {
public:
  using value_type = T;

  device_ptr() = default;
  explicit device_ptr(T* ptr);

  T* get() const;

  T& operator*() const;
  T* operator->() const;
  T& operator[](ptrdiff_t i) const;

  device_ptr& operator++();
  device_ptr  operator++(int);
  device_ptr& operator--();
  device_ptr  operator--(int);
  device_ptr& operator+=(ptrdiff_t n);
  device_ptr& operator-=(ptrdiff_t n);
  device_ptr  operator+(ptrdiff_t n) const;
  device_ptr  operator-(ptrdiff_t n) const;
  ptrdiff_t operator-(const device_ptr& other) const;
};

template <typename T>
device_ptr<T> operator+(ptrdiff_t n, const device_ptr<T>& p);

template <typename T>
bool operator==(const device_ptr<T>& a, const device_ptr<T>& b);
template <typename T>
bool operator!=(const device_ptr<T>& a, const device_ptr<T>& b);
template <typename T>
bool operator<(const device_ptr<T>& a, const device_ptr<T>& b);
template <typename T>
bool operator>(const device_ptr<T>& a, const device_ptr<T>& b);
template <typename T>
bool operator<=(const device_ptr<T>& a, const device_ptr<T>& b);
template <typename T>
bool operator>=(const device_ptr<T>& a, const device_ptr<T>& b);

// ─── device_reference ─────────────────────────────────────────────────────

template <typename T>
class device_reference {
public:
  using value_type = T;
  operator T() const;
  device_reference& operator=(const T& other);
};

// ─── device_allocator ─────────────────────────────────────────────────────

template <typename T>
class device_allocator {
public:
  using value_type = T;
  using pointer = device_ptr<T>;
  using const_pointer = device_ptr<const T>;
  using reference = device_reference<T>;
  using const_reference = device_reference<const T>;
  using size_type = size_t;
  using difference_type = ptrdiff_t;

  device_allocator() = default;
  pointer allocate(size_type n);
  void deallocate(pointer p, size_type n);
};

} // namespace detail

// ─── device_vector ────────────────────────────────────────────────────────

template <typename T, typename Alloc = detail::device_allocator<T>>
class device_vector {
public:
  using value_type      = T;
  using allocator_type  = Alloc;
  using size_type       = size_t;
  using difference_type = ptrdiff_t;
  using reference       = detail::device_reference<T>;
  using const_reference = detail::device_reference<const T>;
  using pointer         = detail::device_ptr<T>;
  using const_pointer   = detail::device_ptr<const T>;
  using iterator        = pointer;
  using const_iterator  = const_pointer;
  using reverse_iterator       = pointer;
  using const_reverse_iterator = const_pointer;

  // constructors
  device_vector() = default;
  explicit device_vector(size_type n);
  device_vector(size_type n, const T& value);
  device_vector(const device_vector& other);
  device_vector(device_vector&& other) noexcept;
  template <typename InputIt>
  device_vector(InputIt first, InputIt last);
  device_vector(std::initializer_list<T> il);

  ~device_vector();

  // assignment
  device_vector& operator=(const device_vector& other);
  device_vector& operator=(device_vector&& other) noexcept;

  // element access
  reference       operator[](size_type n);
  const_reference operator[](size_type n) const;
  reference       front();
  const_reference front() const;
  reference       back();
  const_reference back() const;

  // iterators
  iterator       begin();
  const_iterator begin() const;
  iterator       end();
  const_iterator end() const;
  const_iterator cbegin() const;
  const_iterator cend() const;
  reverse_iterator       rbegin();
  const_reverse_iterator rbegin() const;
  reverse_iterator       rend();
  const_reverse_iterator rend() const;
  const_reverse_iterator crbegin() const;
  const_reverse_iterator crend() const;

  // capacity
  bool      empty() const;
  size_type size() const;
  size_type max_size() const;
  size_type capacity() const;
  void      resize(size_type n);
  void      resize(size_type n, const T& value);
  void      reserve(size_type n);
  void      shrink_to_fit();

  // modifiers
  void                      clear();
  iterator                  erase(const_iterator pos);
  iterator                  erase(const_iterator first, const_iterator last);
  void                      push_back(const T& value);
  void                      pop_back();
  reference                 emplace_back();
  iterator                  insert(const_iterator pos, const T& value);
  iterator                  insert(const_iterator pos, T&& value);
  iterator                  insert(const_iterator pos, size_type n, const T& value);
  void                      swap(device_vector& other);

  // data access
  pointer       data();
  const_pointer data() const;
};

// ─── host_vector ──────────────────────────────────────────────────────────

template <typename T, typename Alloc = std::allocator<T>>
class host_vector {
public:
  using value_type      = T;
  using allocator_type  = Alloc;
  using size_type       = typename Alloc::size_type;
  using difference_type = typename Alloc::difference_type;
  using reference       = T&;
  using const_reference = const T&;
  using pointer         = T*;
  using const_pointer   = const T*;
  using iterator        = pointer;
  using const_iterator  = const_pointer;
  using reverse_iterator       = pointer;
  using const_reverse_iterator = const_pointer;

  host_vector() = default;
  explicit host_vector(size_type n);
  host_vector(size_type n, const T& value);
  host_vector(const host_vector& other);
  host_vector(host_vector&& other) noexcept;
  template <typename InputIt>
  host_vector(InputIt first, InputIt last);
  host_vector(std::initializer_list<T> il);
  template <typename OtherAlloc>
  host_vector(const device_vector<T, OtherAlloc>& dv);

  ~host_vector();

  host_vector& operator=(const host_vector& other);
  host_vector& operator=(host_vector&& other) noexcept;
  template <typename OtherAlloc>
  host_vector& operator=(const device_vector<T, OtherAlloc>& dv);

  reference       operator[](size_type n);
  const_reference operator[](size_type n) const;
  reference       front();
  const_reference front() const;
  reference       back();
  const_reference back() const;
  T*       data();
  const T* data() const;

  iterator       begin();
  const_iterator begin() const;
  iterator       end();
  const_iterator end() const;
  const_iterator cbegin() const;
  const_iterator cend() const;
  reverse_iterator       rbegin();
  const_reverse_iterator rbegin() const;
  reverse_iterator       rend();
  const_reverse_iterator rend() const;
  const_reverse_iterator crbegin() const;
  const_reverse_iterator crend() const;

  bool      empty() const;
  size_type size() const;
  size_type max_size() const;
  size_type capacity() const;
  void      resize(size_type n);
  void      resize(size_type n, const T& value);
  void      reserve(size_type n);
  void      shrink_to_fit();

  void                      clear();
  iterator                  erase(const_iterator pos);
  iterator                  erase(const_iterator first, const_iterator last);
  void                      push_back(const T& value);
  void                      pop_back();
  void                      emplace_back();
  iterator                  insert(const_iterator pos, const T& value);
  iterator                  insert(const_iterator pos, T&& value);
  iterator                  insert(const_iterator pos, size_type n, const T& value);
  void                      swap(host_vector& other);
};

// ─── free functions ───────────────────────────────────────────────────────

// sort
template <typename RandomIt>
void sort(RandomIt first, RandomIt last);
template <typename RandomIt, typename Compare>
void sort(RandomIt first, RandomIt last, Compare comp);

// stable_sort
template <typename RandomIt>
void stable_sort(RandomIt first, RandomIt last);
template <typename RandomIt, typename Compare>
void stable_sort(RandomIt first, RandomIt last, Compare comp);

// reduce
template <typename InputIt, typename T>
T reduce(InputIt first, InputIt last, T init);
template <typename InputIt, typename T, typename BinaryOp>
T reduce(InputIt first, InputIt last, T init, BinaryOp binary_op);

// inner_product
template <typename InputIt1, typename InputIt2, typename T>
T inner_product(InputIt1 first1, InputIt1 last1, InputIt2 first2, T init);
template <typename InputIt1, typename InputIt2, typename T, typename BinaryOp1, typename BinaryOp2>
T inner_product(InputIt1 first1, InputIt1 last1, InputIt2 first2, T init, BinaryOp1 binary_op1, BinaryOp2 binary_op2);

// transform
template <typename InputIt, typename OutputIt, typename UnaryOp>
OutputIt transform(InputIt first, InputIt last, OutputIt result, UnaryOp op);
template <typename InputIt1, typename InputIt2, typename OutputIt, typename BinaryOp>
OutputIt transform(InputIt1 first1, InputIt1 last1, InputIt2 first2, OutputIt result, BinaryOp op);

// copy
template <typename InputIt, typename OutputIt>
OutputIt copy(InputIt first, InputIt last, OutputIt result);

// fill
template <typename ForwardIt, typename T>
void fill(ForwardIt first, ForwardIt last, const T& value);

// sequence
template <typename ForwardIt>
void sequence(ForwardIt first, ForwardIt last);
template <typename ForwardIt, typename T>
void sequence(ForwardIt first, ForwardIt last, T init);
template <typename ForwardIt, typename T>
void sequence(ForwardIt first, ForwardIt last, T init, T step);

// count
template <typename InputIt, typename T>
typename detail::device_ptr<T>::value_type count(InputIt first, InputIt last, const T& value);
template <typename InputIt, typename UnaryPredicate>
typename detail::device_ptr<typename InputIt::value_type>::value_type count_if(InputIt first, InputIt last, UnaryPredicate pred);

// for_each
template <typename InputIt, typename UnaryFunction>
UnaryFunction for_each(InputIt first, InputIt last, UnaryFunction f);

// inclusive_scan / exclusive_scan
template <typename InputIt, typename OutputIt>
OutputIt inclusive_scan(InputIt first, InputIt last, OutputIt result);
template <typename InputIt, typename OutputIt, typename AssociativeOp>
OutputIt inclusive_scan(InputIt first, InputIt last, OutputIt result, AssociativeOp binary_op);
template <typename InputIt, typename OutputIt, typename T>
OutputIt exclusive_scan(InputIt first, InputIt last, OutputIt result, T init);
template <typename InputIt, typename OutputIt, typename T, typename AssociativeOp>
OutputIt exclusive_scan(InputIt first, InputIt last, OutputIt result, T init, AssociativeOp binary_op);

// upper_bound / lower_bound / binary_search
template <typename ForwardIt, typename T>
ForwardIt lower_bound(ForwardIt first, ForwardIt last, const T& value);
template <typename ForwardIt, typename T, typename Compare>
ForwardIt lower_bound(ForwardIt first, ForwardIt last, const T& value, Compare comp);
template <typename ForwardIt, typename T>
ForwardIt upper_bound(ForwardIt first, ForwardIt last, const T& value);
template <typename ForwardIt, typename T, typename Compare>
ForwardIt upper_bound(ForwardIt first, ForwardIt last, const T& value, Compare comp);
template <typename ForwardIt, typename T>
bool binary_search(ForwardIt first, ForwardIt last, const T& value);
template <typename ForwardIt, typename T, typename Compare>
bool binary_search(ForwardIt first, ForwardIt last, const T& value, Compare comp);

// swap
template <typename T, typename A1, typename A2>
void swap(device_vector<T, A1>& a, device_vector<T, A2>& b);
template <typename T, typename A1, typename A2>
void swap(host_vector<T, A1>& a, host_vector<T, A2>& b);

// comparison operators for vectors
template <typename T, typename A1, typename A2>
bool operator==(const device_vector<T, A1>& a, const device_vector<T, A2>& b);
template <typename T, typename A1, typename A2>
bool operator!=(const device_vector<T, A1>& a, const device_vector<T, A2>& b);
template <typename T, typename A1, typename A2>
bool operator==(const host_vector<T, A1>& a, const host_vector<T, A2>& b);
template <typename T, typename A1, typename A2>
bool operator!=(const host_vector<T, A1>& a, const host_vector<T, A2>& b);

// ─── functors ─────────────────────────────────────────────────────────────

template <typename T = void>
struct plus {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct minus {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct multiplies {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct divides {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct modulus {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct maximum {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct minimum {
  __host__ __device__ T operator()(const T& a, const T& b) const;
};
template <typename T = void>
struct negate {
  __host__ __device__ T operator()(const T& a) const;
};
template <typename T = void>
struct identity {
  __host__ __device__ const T& operator()(const T& a) const;
};

} // namespace thrust
