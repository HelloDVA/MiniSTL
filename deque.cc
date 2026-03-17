

#include <cstddef>
#include <cstdio>
#include <new>
#include <stdexcept>

template<typename T, size_t BLOCK_SIZE = 512>
class Deque {
    public:
        Deque() : map_size_(8), map_used_(0), 
        start_block_(0), start_index_(0),
        finish_block_(0), finish_index_(0) {
            map_ = static_cast<T**>(::operator new(map_size_ * sizeof(T*)));
            AllocateBlock();
        }

        ~Deque() {
            // Delete all numbers
            Clear();
            
            for(size_t i = 0; i < map_used_; ++i) {
                ::operator delete(map_[i]);
            }

            ::operator delete(map_);
        }

        void PushBack(const T& value) {
            // Current block is full or not
            if (finish_index_ == NUM_BLOCK - 1) {
                
                // No enough space
                if (finish_block_ == map_size_ - 1) {
                    ExpandMap();
                }

                finish_block_++;
                
                // Block not inivate
                if (finish_block_ >= map_used_) {
                    map_[finish_block_] = AllocateBlock();
                    map_used_++;
                }
                finish_index_ = 0;
            } else {
                finish_index_ ++;
            }
                
            new (map_[finish_block_][finish_index_]) T(value);    
        }

        void PushFront(const T& value) {
            if (start_index_ == 0) {
                if (start_block_ == 0)
                    ExpandMap();
                
                start_block_ --;
                if (start_block_ >= map_used_) {
                    map_[start_block_] = AllocateBlock();
                    map_used_++;
                }
                start_index_ = NUM_BLOCK - 1;

            } else {
                start_index_--;
            }

            new (map_[start_block_][start_index_]) T(value);
        }
        
        void PopBack() {
            // Relase the object
            if (Empty()) throw std::runtime_error("deque is empty");

            map_[finish_block_][finish_index_].~T();

            // Clean the space
            if (finish_index_ == 0) {
                DeleteBlock(map_[finish_block_]);
                finish_block_ --;
                finish_index_ = NUM_BLOCK - 1;
                map_used_--;
            } else 
                finish_index_--;
        }

        void PopFront() {
            // Relase the object
            if (Empty()) throw std::runtime_error("deque is empty");

            map_[start_block_][start_index_].~T();

            // Clean the space
            if (finish_index_ == (NUM_BLOCK - 1)) {
                DeleteBlock(map_[start_block_]);
                start_block_ ++;
                start_index_ = 0;
                map_used_--;
            } else 
                start_index_++;

        }

        T& Front() {
            return map_[start_block_][start_index_];
        }

        T& Back() {
            return map_[finish_block_][finish_index_];
        }

        T& operator[](size_t i) {
            size_t block_offset = i / NUM_BLOCK; 
            size_t element_offset = i % NUM_BLOCK;
            if ((start_block_ + block_offset) > finish_block_ && (start_index_ + element_offset > finish_index_)) {
                throw std::runtime_error("out of range"); 
            }
            return map_[start_block_ + block_offset][start_index_ + element_offset];
        }


        void Clear() {
            while (!Empty()) {
                PopBack();
            } 
        }

        bool Empty() {
            return (start_block_ == finish_block_ && start_index_ > finish_index_) || (start_block_ > finish_block_);
        }

    private:
        static constexpr size_t NUM_BLOCK = BLOCK_SIZE / sizeof(T);

        T** map_;
        size_t map_size_;
        size_t map_used_;

        // The first and last number
        size_t start_block_;
        size_t start_index_;

        size_t finish_block_;
        size_t finish_index_;

        T* AllocateBlock() {
            return static_cast<T*>(::operator new(NUM_BLOCK * sizeof(T)));
        }

        void DeleteBlock(T* block) {
            ::operator delete(block);
        }

        void ExpandMap() {
            size_t new_map_size = map_size_ * 2 + 1;
            T** new_map = static_cast<T**>(::operator new(new_map_size * sizeof(T*)));
            
            // Double direct expand
            size_t start_offet = (new_map_size - map_used_) / 2;

            for (size_t i = 0; i < map_used_; ++i) {
                new_map[start_offet + i] = map_[i];
            }

            ::operator delete(map_);
            map_ = new_map;
            map_size_ = new_map_size;

            start_block_ = start_offet;
            finish_block_ = start_offet + map_used_ - 1;
        }
};


int main() {

    return 0;
}
