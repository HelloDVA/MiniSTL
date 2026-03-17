
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename Iterator>
class ReverseIterator {
    public:
       ReverseIterator(Iterator iterator) : iterator_(iterator) {}   

       ReverseIterator& operator++() {
           --iterator_;
           return *this;
       }
       ReverseIterator& operator--() {
           ++iterator_;
           return *this;
       }

       auto& operator*() {
            return *(iterator_ - 1);
       }
        
       bool operator==(const ReverseIterator& riterator) const {
            return (iterator_ == riterator.iterator_);
       }

       bool operator!=(const ReverseIterator& riterator) const {
            return (iterator_ != riterator.iterator_);
       }

    private:
       Iterator iterator_; 
};


template <typename T, size_t N>
class Array {
    public:
        using Iterator = T*;
        using CIterator = const T*;
        using RIterator = ReverseIterator<Iterator>;
        
        Array() {
            for (size_t i = 0; i < N; ++i) {
                array_[i] = T();
            }
        }

        T& operator[](const size_t i) {return array_[i];}

        T& At(const size_t i) {
            if (i >= N)
                throw std::out_of_range("array out of range");
            return array_[i];
        }

        T& Front() {return array_[0];}
        T& Back() {return array_[N - 1];}

        Iterator Begin() {return Iterator(array_);}
        Iterator End() {return Iterator(array_ + N);}
        CIterator CBegin() {return CIterator(array_);}
        CIterator CEnd() {return CIterator(array_ + N);}
        RIterator RBegin() {return RIterator(array_ + N);}
        RIterator REnd() {return RIterator(array_);}


        size_t Size() {return N;}
        bool Empty() {return N == 0;}
    private:
        T array_[N]; 
};

int main() {
    Array<int, 2> nums; 
    nums[0] = 1;
    nums[1] = 2;
     
    int n = nums.Size(); 
    for (auto it = nums.Begin(); it != nums.End(); ++it) {
            std::cout << *it << std::endl;
    }

    for (auto it = nums.RBegin(); it != nums.REnd(); ++it) {
            std::cout << *it << std::endl;
    }
    return 0;
}
