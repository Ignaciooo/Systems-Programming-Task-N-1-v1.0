# Student Grade Calculation System

A C++ program that splits students into **failed** (final grade < 5) and **passed**, using `vector`, `list` and `deque`, and measures which way is the fastest.

Final grade = 0.4 * HW + 0.6 * Exam (HW = average or median of homework).

## Strategies

* **Strategy 1:** copy students into two new containers (failed and passed).
* **Strategy 2:** move failed students into a new container and erase them from the original.

## Results

Time in seconds for 1 000 000 students:

| Container | Strategy 1 (loops) | Strategy 1 (algorithms) | Strategy 2 (loops) | Strategy 2 (algorithms) |
|-----------|--------------------|-------------------------|--------------------|-------------------------|
| vector    | 0.159              | 0.118                   | too slow           | **0.041**
| list      | 0.104              | 0.112                   | **0.035**          | 0.058
| deque     | 0.065              | 0.089                   | too slow           | 0.051

* Strategy 2 is faster than Strategy 1.
* Fastest: `list` with Strategy 2 (loops). `vector` with Strategy 2 (algorithms) is almost the same.
* Strategy 2 with loops is very slow for `vector` and `deque` (12 s and 8 s for 100 000 students), because erasing moves all the following students.
* Strategy 1 uses more memory (352 MB vs 252 MB with `vector`).
