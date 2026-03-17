
#include <cstddef>
#include <cstdio>
#include <new>
#include <iostream>
#include <algorithm>
#include <stdexcept>


template <typename Iterator>
class ReverseIterator {
    public:
        ReverseIterator (Iterator it) : it_(it) {} 
        ~ReverseIterator () = default;
        
        ReverseIterator& operator++() {
            --it_; 
            return *this;
        }

        ReverseIterator& operator--() {
            ++it_; 
            return *this;
        }

        auto& operator*() {
            return *(--it_);
        }

       bool operator==(const ReverseIterator& riterator) const {
            return (it_ == riterator.it_);
       }

       bool operator!=(const ReverseIterator& riterator) const {
            return (it_ != riterator.it_);
       }


    private:
        Iterator it_;
};

template<typename T>
class Vector {
    public:
        using Iterator = T*;
        using CIterator = const T*;
        using RIterator = ReverseIterator<Iterator>;

        Vector() = default;

        explicit Vector(size_t n, const T& value = T()) {
            // Get the space according T
            start_ = static_cast<T*>(::operator new(n * sizeof(T)));
            finish_ = start_;
            end_ = start_ + n;

            // Constctor 
            for (size_t i = 0; i < n; ++i) {
                new(finish_) T(value);
                finish_++;
            }
            std::cout << "Vector parameters constctor ok\n";
        }

        Vector(const Vector& other) {
            size_t n = other.Size();
            start_ = static_cast<T*>(::operator new(sizeof(T) * n));
            finish_ = start_;
            end_ = start_ + n;

            for (int i = 0; i < n; ++i) {
                new (finish_[i]) T(other.start_[i]);
                finish_++;
            } 
             
        }

        Vector& operator=(const Vector& other) {
            if (&other != this) {
                Clear();
                ::operator delete(start_);
                Vector temp(other);

                start_ = temp.start_;
                finish_ = temp.finish_;
                end_ = temp.end_;
            }
            return *this;
        }

        Vector(Vector&& other) noexcept : start_(other.start_), finish_(other.finish_), end_(other.end_) {
            other.start_ = other.finish_ = other.end_ = nullptr;
        }

        Vector& operator=(Vector&& other) noexcept {
            if (&other != this) {
               Clear(); 
               ::operator delete(start_);

               start_ = other.start_;
               finish_ = other.finish_;
               end_ = other.end_;

                other.start_ = other.finish_ = other.end_ = nullptr;
            }
            return *this;
        }

        ~Vector() {
            Clear();
            ::operator delete(start_);
            std::cout << "Vector clean\n";
        }

        void PushBack(const T& value) {
            // Check the vector length
            CheckAndGrow();
            new (finish_) T(value);
            finish_++;
        }

        void PushBack(T&& value) {
            // Check the vector length
            CheckAndGrow();
            new (finish_) T(std::move(value));
            finish_++;
        }
        
        template<typename... Args>
        void EmplaceBack(Args&& ...args) {
            // Check the vector lenght
            CheckAndGrow();
            new (finish_) T(std::forward<Args>(args)...); 
            finish_++;
        }

        // Delete
        void PopBack(){
            if (finish_ > start_) {
                finish_--;
                finish_->~T();
            }    
        }

        void Clear() {
            while (finish_ != start_) {
                --finish_;
                finish_->~T();
            }
        }

        void Reverse(size_t new_capacity) {
            if (new_capacity < Capacity()) return; 

            T* new_start = static_cast<T*>(::operator new(sizeof(T) * new_capacity));
            T* new_finish = new_start;
            
            for(T* one = start_; one != finish_; ++one) {
                new (new_finish) T(std::move(*one));
                new_finish ++;
            }

            Clear();
            ::operator delete(start_);

            start_ = new_start;
            finish_ = new_finish;
            end_ = start_ + new_capacity;
        }

        /*
         * Change the vector size
         * Bigger delete Smaller add 
         */
        void Resize(size_t new_size, const T& value = T()) {
            if (new_size > Size()) {
                if (new_size > Capacity()) {
                    Reverse(new_size);
                } 

                T* new_finish = start_ + new_size;
                while (finish_ != new_finish) {
                    new (finish_) T(value);
                    ++finish_;
                }
                
            } else {
                T* new_finish = start_ + new_size;
                while (finish_ != new_finish) {
                    --finish_;
                    finish_->~T();
                }         
            }    
        }

        T& operator[](size_t index) {
            if (index < Size()) {
                return *(start_ + index); 
            }
            else { 
                perror("outof range");
            }            
        }

        T& At(size_t index) {
            if (index >= Size()) {
                throw std::out_of_range("At operation failed");
            }
            return start_[index];
        }

        T& Front() {
            if (!Empty())
                return *start_;
            else 
                return nullptr;
        }

        T& Back() {
            if (!Empty())
                return *--finish_; 
            else 
                return nullptr;
        }

        bool Empty() {return start_ == finish_;}
        size_t Capacity() {return end_ - start_;}
        size_t Size() {return finish_ - start_;}

        Iterator Begin() {return start_;}
        Iterator End() {return finish_;}
        RIterator RBegint() {return RIterator(finish_);}
        RIterator REnd() {return RIterator(start_);}

        Iterator Insert(Iterator pos, const T& value) {
            if (pos < start_ || pos >= finish_) return finish_;
            
            CheckAndGrow();

            // Move old 
            T* old_pos = end_ - 1;
            T* new_pos = end_;

            while (old_pos >= pos) {
                new (new_pos) T(std::move(*old_pos));    
                old_pos->~T();
                old_pos--;
                new_pos--;
            }

            // Insert new
            new (pos) T(std::move(value));

            return pos;
        }
        
        Iterator Erase(Iterator pos) {
            // Test pos
            if (pos < start_ || pos >= finish_) return finish_;

            // Delete
            pos->~T(); 

            // Move
            T* old_pos = pos + 1;
            T* new_pos = pos;
            while (new_pos != finish_) {
                new (new_pos) T(std::move(old_pos));
                new_pos++;
                old_pos++;
            }

            return pos;
        }

    private:
        T* start_ = nullptr;
        T* finish_ = nullptr;
        T* end_ = nullptr;

        void CheckAndGrow() {
            // Check
            if (finish_ < end_) return;            

            // Grow
            size_t old_capacity = Capacity(); 
            size_t new_capacity = old_capacity == 0 ? 1 : old_capacity * 2;  

            T* new_start = static_cast<T*>(::operator new(new_capacity * sizeof(T)));
            T* new_finish = new_start;

            for(T* one = start_; one != finish_; ++one) {
                new (new_finish) T(std::move(*one));
                new_finish ++;
            }

            Clear();
            ::operator delete(start_);

            start_ = new_start;
            finish_ = new_finish;
            end_ = start_ + new_capacity;
        }
};

int main() {
    Vector<int> vec;
    vec.PushBack(2);
    vec.PushBack(1);
    vec.EmplaceBack(3);

    std::cout << "Vector: ";
    for (auto it = vec.Begin(); it != vec.End(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::sort(vec.Begin(), vec.End());
    std::cout << "Sort Vector: ";
    for (auto it = vec.Begin(); it != vec.End(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    return 0;
}
