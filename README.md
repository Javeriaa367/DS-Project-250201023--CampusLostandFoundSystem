# Campus Lost and Found Item Tracking System
Compares a sorted array, singly linked list and hash table (chaining), written from scratch in C++.
A circular queue handles claim requests.

## Build and run (from this folder, MinGW g++)
    g++ -O2 data_scripts/dataset_generator.cpp -o generator
    g++ -O2 src/main.cpp -o app
    g++ -O2 src/benchmark.cpp -o benchmark -lpsapi
    .\generator
    .\app
    .\benchmark 1 10000

In the benchmark, the first number is 1=array, 2=list, 3=hash. Repeat for 25000, 50000, 100000.
Results are appended to benchmarks/results.csv with columns:
structure, N, time_ms, peak_MB, hits
For the same N, hits must be equal for all three structures.
Items added in the app are kept in memory only.

## Results
Add your own measured table here.
