# Campus Lost and Found Item Tracking System

Individual Data Structures project (209111, Fall 2026) by Javeria Amjad Malik, 250201023, CS6A.

## Problem
Store lost and found item records and support insert, find by ID, delete by ID and count by name.
Three structures are written from scratch in C++ (no STL containers) and compared on the same data
and the same 10,000 mixed operations:

1. Sorted array (binary search)
2. Singly linked list
3. Hash table with chaining (an array of linked lists)

A circular queue stores pending claim requests (first in, first out). It is not part of the comparison.

## Folders
- `src/` structures, CLI (`main.cpp`) and benchmark (`benchmark.cpp`)
- `data_scripts/` synthetic dataset generator
- `benchmarks/` `results.csv` and `graphs.html` (graph viewer)
- `report/` technical report (PDF)

## Build and run (Windows, MinGW g++, run from the project folder)
```
g++ -O2 data_scripts/dataset_generator.cpp -o generator
g++ -O2 src/main.cpp -o app
g++ -O2 src/benchmark.cpp -o benchmark -lpsapi
.\generator
.\app
.\benchmark 1 10000
```
`app` first asks which dataset to load. Menu option 11 runs the benchmark for all three structures on a
chosen size (build `benchmark` first). `datasets/sample.csv` shows the input format (first 100 records).
For `benchmark`, the first number is the structure (1 = sorted array, 2 = linked list, 3 = hash table)
and the second is the dataset size (10000, 25000, 50000 or 100000). Results are added to
`benchmarks/results.csv`. Open `benchmarks/graphs.html` in a browser and choose that file to see the graphs.

The full datasets (`datasets/items_*.csv`) are not uploaded. `generator` recreates them with a fixed seed.

## Summary of results (time in ms for 10,000 operations)
| N | Sorted array | Linked list | Hash table |
|---|---|---|---|
| 10,000 | 6405.4 | 491.1 | 370.8 |
| 25,000 | 18556.1 | 1240.8 | 582.0 |
| 50,000 | 54887.8 | 6496.4 | 1031.8 |
| 100,000 | 115827.0 | 26346.6 | 2036.8 |

Measured on an HP EliteBook x360 1030 G7 (Intel Core i7-10610U, 32 GB RAM, Windows 11 Pro),
g++ 6.3.0 with -O2. The hash table was the fastest and the sorted array the slowest at every size.
See the report in `report/` for the full analysis, including memory use.
