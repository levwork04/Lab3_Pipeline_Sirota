# Lab3_Pipeline_Sirota

Lab2 + gas transport network: connect CS with pipes, topological sort.

Connection flow: user enters inlet CS id, outlet CS id, diameter (500/700/1000/1400).
Program finds a free pipe of that diameter or creates a new one.

## Build

```bash
cmake -S . -B build && cmake --build build
./build/pipeline_app
```

## Author

Sirota L.L.
