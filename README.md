# LRU Cache Engine (C++)

A console-based Least Recently Used (LRU) Cache implemented completely from scratch in C++ without Standard Template Library (STL) containers. By combining a custom doubly linked list with a custom separate-chaining hash map, the engine achieves $O(1)$ average-case time complexity for lookups, insertions, updates, and evictions while tracking real-time cache performance metrics.

## Features

* **$O(1)$ Average-Case Operations:** Fast key lookups via a custom hash map paired with constant-time recency updates and evictions via a doubly linked list.
* **Zero STL Containers:** Built entirely using custom pointer-based data structures, dynamic arrays, and explicit memory management (`new`/`delete`) with deleted copy constructors and assignment operators to prevent shallow-copy issues.
* **Live Cache Metrics:** Tracks total hits, misses, evictions, hit ratio, hit percentage, total `PUT` requests, and total `GET` requests.
* **Case-Insensitive CLI & Batch Execution:** Supports interactive terminal sessions as well as automated testing via standard input redirection (`< commands.txt`).
* **Input & Capacity Validation:** Enforces positive cache capacities (`std::invalid_argument` on capacity $\le 0$), strict integer parsing (`parseIntStrict`), and stream recovery on malformed inputs.

## Architecture & Project Structure

| File | Responsibility |
| :--- | :--- |
| `main.cpp` | Console interface, command menu, case-insensitive command parser, strict integer validation, and stream buffer management |
| `lruCache.h` / `lruCache.cpp` | Core `LRUCache` class orchestrating the doubly linked list, hash map, capacity enforcement, eviction policy, and metrics reporting |
| `dll.h` / `dll.cpp` | Custom `DoublyList` tracking entries from Least Recently Used (`head`) to Most Recently Used (`tail`) |
| `hashmap.h` / `hashmap.cpp` | Custom `HashMap` using prime-sized bucket arrays, integer bit-mixing hash function, and separate chaining |

### How It Works
1. **`GET <key>`:** Queries the `HashMap` in $O(1)$ average time. If found, moves the corresponding `DoublyList::Node` to the back (MRU position), increments `hits`, and returns the value. Otherwise, increments `misses` and reports `MISS`.
2. **`PUT <key> <val>`:** Checks if `<key>` already exists in the `HashMap`.
   * **Existing Key:** Updates the node's value and moves it to the MRU position.
   * **New Key:** If the cache is at full capacity, evicts the LRU node from the front of the `DoublyList`, removes its key from the `HashMap`, and increments `evictions`. Appends the new node to the MRU position and inserts its pointer into the `HashMap`.

## Prerequisites

* A C++17-compatible compiler (`g++` or `clang++`)

## Compilation

Navigate to the project directory and compile all source files together:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp lruCache.cpp hashmap.cpp dll.cpp -o lru_cache
