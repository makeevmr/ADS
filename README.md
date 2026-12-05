# ADS

My implementation of widely used algorithms and data structures

## Confugire hooks
`git config core.hooksPath hooks`

## Run tests

```
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=[Release|Debug]
cmake --build . --target ${TARGET_NAME}
${EXECUTABLE_PATH}
```

For example
```
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --target test_segment_tree
./tests/ds/test_segment_tree
```

## Tests targets

### Algorithms
- `test_aho_corasick`
- `test_euclidean`
- `test_kmp`
- `test_sieve`

### Data structures
- `test_dynamic_queue`
- `test_ring_buffer_queue`
- `test_stack_queue`
- `test_heap`
- `test_map`
- `test_segment_tree`
- `test_stack`

## Executable paths

### Algorithms
- `./tests/algo/test_aho_corasick`
- `./tests/algo/test_euclidean`
- `./tests/algo/test_kmp`
- `./tests/algo/test_sieve`

### Data structures
- `./tests/ds/test_dynamic_queue`
- `./tests/ds/test_ring_buffer_queue`
- `./tests/ds/test_stack_queue`
- `./tests/ds/test_heap`
- `./tests/ds/test_map`
- `./tests/ds/test_segment_tree`
- `./tests/ds/test_stack`
