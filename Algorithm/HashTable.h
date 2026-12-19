#pragma once
#include <string>
#include "DynamicArray.h"
#include "SinglyLinkedList.h"

// Ham bam FNV-1a 64-bit tu cai dat cho chuoi (khong dung std::hash)
inline unsigned long long fnv1aHash(const std::string& key) {
    unsigned long long hash = 14695981039346656037ULL;
    for (unsigned char c : key) {
        hash ^= static_cast<unsigned long long>(c);
        hash *= 1099511628211ULL;
    }
    return hash;
}

// Bang bam da gia tri (Separate Chaining) tu cai dat, khong dung std::unordered_map.
// Tu dong mo rong (rehash) khi load factor > 0.75.
// Tra cuu ve theo SDT dat O(1 + m) trung binh (m la so ve cua SDT do).
template <typename V>
class HashTable {
public:
    struct Entry {
        std::string key;
        V value;
    };

private:
    SinglyLinkedList<Entry>* buckets_ = nullptr;
    int bucketCount_ = 0;
    int entryCount_ = 0;

    static int nextBucketSize(int current) {
        static const int primes[] = {
            17, 37, 79, 163, 331, 673, 1361, 2729, 5471, 10949,
            21911, 43853, 87719, 175447, 350899, 701819, 1403641
        };
        const int numPrimes = static_cast<int>(sizeof(primes) / sizeof(primes[0]));
        for (int i = 0; i < numPrimes; ++i) {
            if (primes[i] > current) return primes[i];
        }
        return current * 2 + 1;
    }

    int bucketIndex(const std::string& key, int numBuckets) const {
        return static_cast<int>(fnv1aHash(key) % static_cast<unsigned long long>(numBuckets));
    }

    void rehash(int newBucketCount) {
        SinglyLinkedList<Entry>* newBuckets = new SinglyLinkedList<Entry>[newBucketCount];
        for (int i = 0; i < bucketCount_; ++i) {
            typename SinglyLinkedList<Entry>::Node* cur = buckets_[i].head();
            while (cur) {
                int idx = bucketIndex(cur->data.key, newBucketCount);
                newBuckets[idx].pushBack(cur->data);
                cur = cur->next;
            }
        }
        delete[] buckets_;
        buckets_ = newBuckets;
        bucketCount_ = newBucketCount;
    }

public:
    explicit HashTable(int initialBuckets = 67)
        : bucketCount_(initialBuckets > 0 ? initialBuckets : 17), entryCount_(0) {
        buckets_ = new SinglyLinkedList<Entry>[bucketCount_];
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    ~HashTable() {
        delete[] buckets_;
        buckets_ = nullptr;
        bucketCount_ = 0;
        entryCount_ = 0;
    }

    void insert(const std::string& key, const V& value) {
        if (bucketCount_ > 0 && static_cast<double>(entryCount_ + 1) / bucketCount_ > 0.75) {
            rehash(nextBucketSize(bucketCount_));
        }
        int idx = bucketIndex(key, bucketCount_);
        buckets_[idx].pushBack(Entry{key, value});
        ++entryCount_;
    }

    int getAll(const std::string& key, DynamicArray<V>& outResults) const {
        if (bucketCount_ == 0) return 0;
        int idx = bucketIndex(key, bucketCount_);
        int found = 0;
        const typename SinglyLinkedList<Entry>::Node* cur = buckets_[idx].head();
        while (cur) {
            if (cur->data.key == key) {
                outResults.add(cur->data.value);
                ++found;
            }
            cur = cur->next;
        }
        return found;
    }

    template <typename Predicate>
    bool removeMatching(const std::string& key, Predicate pred) {
        if (bucketCount_ == 0) return false;
        int idx = bucketIndex(key, bucketCount_);
        bool ok = buckets_[idx].removeFirst(
            [&](const Entry& e) { return e.key == key && pred(e.value); }
        );
        if (ok) --entryCount_;
        return ok;
    }

    void clear() {
        for (int i = 0; i < bucketCount_; ++i) {
            buckets_[i].clear();
        }
        entryCount_ = 0;
    }

    int size() const { return entryCount_; }
    int bucketCount() const { return bucketCount_; }
    double loadFactor() const {
        return bucketCount_ > 0 ? static_cast<double>(entryCount_) / bucketCount_ : 0.0;
    }
    int maxChainLength() const {
        int maxLen = 0;
        for (int i = 0; i < bucketCount_; ++i) {
            if (buckets_[i].size() > maxLen) maxLen = buckets_[i].size();
        }
        return maxLen;
    }
    int nonEmptyBuckets() const {
        int c = 0;
        for (int i = 0; i < bucketCount_; ++i) {
            if (!buckets_[i].empty()) ++c;
        }
        return c;
    }
};
