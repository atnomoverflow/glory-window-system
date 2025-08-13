  #pragma once
  #include <cstddef>
  #include <memory>

  namespace GloryWindowSystem {
  template <typename T> class LinkedList;
  template <typename T> class Node {
  public:
    Node(T value) : m_value(std::move(value)), next(nullptr) {}

    Node<T> *GetNext() const { return next; }
    const T &GetValue() const { return m_value; }

  private:
    T m_value;
    Node<T> *next;

    friend class LinkedList<T>;
  };

  template <typename T> class LinkedList {
  public:
    LinkedList() : size_(0),head_(nullptr),tail_(nullptr) {}
    ~LinkedList() { Clear(); }

    void PushFront(T value) {
      Node<T> *newNode = new Node<T>(std::move(value));
      newNode->next = head_;
      head_ = newNode;
      size_++;
    }
    void PushBack(T value) {
      Node<T> *newNode = new Node<T>(std::move(value));
      if (!head_) {
        head_ = tail_ = newNode;
      } else {
        tail_->next = newNode;
        tail_ = newNode;
      }
      size_++;
    }
    void Delete(const T &value) {
      Node<T> *current = head_;
      Node<T> *prev = nullptr;

      while (current) {
        if (current->m_value == value) {
          if (prev) {
            prev->next = current->next;
          } else {
            head_ = current->next;
          }
          delete current;
          size_--;
          return;
        }
        prev = current;
        current = current->next;
      }
    }

    void Clear() {
      Node<T> *current = head_;
      while (current) {
        Node<T> *next = current->next;
        delete current;
        current = next;
      }
      size_ = 0;
      head_ = nullptr;
      tail_ = nullptr;
    }
    // ======================
    // Iterator implementation
    // ======================
    class Iterator {
    public:
      using iterator_category = std::forward_iterator_tag;
      using value_type = T;
      using difference_type = std::ptrdiff_t;
      using pointer = T *;
      using reference = T &;

      Iterator(Node<T> *ptr) : m_node(ptr) {}

      T &operator*() const { return m_node->m_value; }
      T *operator->() const { return &m_node->m_value; }

      Iterator &operator++() {
        if (m_node)
          m_node = m_node->next;
        return *this;
      }

      Iterator operator++(int) {
        Iterator temp = *this;
        ++(*this);
        return temp;
      }

      bool operator==(const Iterator &other) const {
        return m_node == other.m_node;
      }
      bool operator!=(const Iterator &other) const {
        return m_node != other.m_node;
      }

    private:
      Node<T> *m_node;
    };

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
    Node<T> *GetHead() const { return head_; }
    std::size_t Size() const { return size_; }

  private:
    std::size_t size_;
    Node<T> *head_;
    Node<T> *tail_;
  };
  template <typename T> using MonitorNode = LinkedList<T *>;
  template <typename T> using WindowNode = LinkedList<T>;

  } // namespace GloryWindowSystem