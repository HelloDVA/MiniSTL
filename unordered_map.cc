
#include <cstddef>
#include <functional>
#include <vector>
#include <list>
#include <string>
#include <iostream>

template <typename Key, typename Value>
class UnorderedMap {
    public:
        UnorderedMap() 
            : element_nums_(0),
              buckets_(BUCKET_SIZE),
              max_load_factor_(1.0) {}
        ~UnorderedMap() = default;

        void Insert(const Key key, const Value value) {
            if (LoadFactor() > max_load_factor_) {
                ReHas(bucket_nums_ * 2);
            }               

            size_t index = Has(key);
            for (auto& num_pair : buckets_[index]) {
                if (num_pair.first == key) {
                    num_pair.second = value;
                    return;
                }
            }

            std::pair<Key, Value> new_num_pair(key, value);
            buckets_[index].emplace_back(new_num_pair);
            element_nums_++;
        }

        void Erase(const Key key) {
            size_t index = Has(key);

            for (auto it = buckets_[index].begin(); it != buckets_[index].end(); ++it) {
                if (it->first == key) {
                    buckets_[index].erase(it);
                    element_nums_--;
                    return;
                }
            }
        }

        Value Find(const Key key) {
            size_t index = Has(key);

            for (auto& num_pair : buckets_[index]) {
                if (num_pair.first == key) {
                    return num_pair.second;
                }
            }

            return Value();
        }

        size_t Size() {return element_nums_;}
        size_t Empty() {return element_nums_ == 0;} 

    private:
        static const int BUCKET_SIZE = 16;

        std::vector<std::list<std::pair<Key, Value>>> buckets_;

        int element_nums_;
        int bucket_nums_;
        double max_load_factor_;

        double LoadFactor() {
            return static_cast<double>(element_nums_) / bucket_nums_;
        } 

        size_t Has(const Key key) const {
            return std::hash<Key>{}(key) % buckets_.size();
        }

        void ReHas(size_t new_bucket_nums) {
            std::vector<std::list<std::pair<Key, Value>>> new_buckets(new_bucket_nums);

            for (auto& bucket : buckets_) {
                for(auto& num_pair : bucket) {
                    size_t new_index = std::hash<Key>{}(num_pair.first) % new_bucket_nums;
                    new_buckets[new_index].push_back(num_pair);  
                }
            }

            buckets_ = std::move(new_buckets);
            element_nums_ = new_bucket_nums;
        }
};

int main() {
    UnorderedMap<std::string, int> student_score;
    student_score.Insert("xiaoming", 87);
    std::string name;
    std::cout << "pleasse input the name\n";
    std::cin >> name;
    int score = student_score.Find(name);
    std::cout << "The score of " << name << "is: " << score << std::endl;

    return 0;
}
