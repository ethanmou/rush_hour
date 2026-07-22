#ifndef HEAP_H
#define HEAP_H
#include <functional>
#include <stdexcept>
#include <vector>

template <typename T, typename PComparator = std::less<T> >
class Heap
{
public:
  /**
   * @brief Construct a new Heap object
   * 
   * @param m ary-ness of heap tree (default to 2)
   * @param c binary predicate function/functor that takes two items
   *          as an argument and returns a bool if the first argument has
   *          priority over the second.
   */
  Heap(int m=2, PComparator c = PComparator());

  /**
  * @brief Destroy the Heap object
  * 
  */
  ~Heap();

  /**
   * @brief Push an item to the heap
   * 
   * @param item item to heap
   */
  void push(const T& item);

  /**
   * @brief Returns the top (priority) item
   * 
   * @return T const& top priority item
   * @throw std::underflow_error if the heap is empty
   */
  T const & top() const;

  /**
   * @brief Remove the top priority item
   * 
   * @throw std::underflow_error if the heap is empty
   */
  void pop();

  /**
   * @brief Returns true if the heap is empty
   * 
   */
  bool empty() const;

private:
  void trickleUp(size_t idx);
  void heapify(size_t idx);

  int m_;
  PComparator comp_;
  std::vector<T> store_;
};

template <typename T, typename PComparator>
Heap<T,PComparator>::Heap(int m, PComparator c)
  : m_(m), comp_(c), store_()
{
  if(m_ < 2) {
    throw std::invalid_argument("");
  }
}

template <typename T, typename PComparator>
Heap<T,PComparator>::~Heap()
{
}

template <typename T, typename PComparator>
bool Heap<T,PComparator>::empty() const
{
  return store_.empty();
}

template <typename T, typename PComparator>
void Heap<T,PComparator>::push(const T& item)
{
  store_.push_back(item);
  trickleUp(store_.size() - 1);
}

template <typename T, typename PComparator>
void Heap<T,PComparator>::trickleUp(size_t idx)
{
  while(idx > 0) {
    size_t parent = (idx - 1) / m_;

    if(comp_(store_[idx], store_[parent])) {
      T temp = store_[idx];
      store_[idx] = store_[parent];
      store_[parent] = temp;
      idx = parent;
    }
    else {
      break;
    }
  }
}

template <typename T, typename PComparator>
void Heap<T,PComparator>::heapify(size_t idx)
{
  while(true) {
    size_t best = idx;
    size_t firstChild = idx * m_ + 1;

    for(int i = 0; i < m_; i++) {
      size_t child = firstChild + i;
      if(child < store_.size() && comp_(store_[child], store_[best])) {
        best = child;
      }
    }

    if(best == idx) {
      break;
    }

    T temp = store_[idx];
    store_[idx] = store_[best];
    store_[best] = temp;

    idx = best;
  }
}

template <typename T, typename PComparator>
T const & Heap<T,PComparator>::top() const
{
  if(empty()){
    throw std::underflow_error("");
  }
  return store_[0];

}


template <typename T, typename PComparator>
void Heap<T,PComparator>::pop()
{
  if(empty()){
    throw std::underflow_error("");
  }

  if(store_.size() == 1) {
    store_.pop_back();
    return;
  }

  store_[0] = store_.back();
  store_.pop_back();
  heapify(0);
}



#endif
