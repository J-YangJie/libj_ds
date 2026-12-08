# J's Data Structures Library

## Table of Contents

1. [Introduction](#1-introduction)
2. [Features](#2-features)
3. [How to use](#3-how-to-use)
4. [Performance -O2 - For reference only](#4-performance-\-o2-\--for-reference-only)


## 1. Introduction

`JDSL(J's Data Structures Library)` is a data structures library written in `C`, featuring interfaces that closely resemble those of the `STL(Standard Template Library)`.


## 2. Features

1. **Object Oriented**
2. **Have the concept of iterator**
3. **Be able to interface with the memory pool(malloc, calloc, realloc)**
4. **Optional over-aligned memory support** (since `2.0.0`) for element types that need stricter alignment (`WITH_ALIGNMEM=y`)


## 3. How to use

1. **Performance testing**: Enable option `WITH_PERFORMANCE` in the `Makefile`

```pip-requirements
WITH_PERFORMANCE=y
```

2. **Demo testing**: Enable option `WITH_DEMO` in the `Makefile`

```pip-requirements
WITH_DEMO=y
```

3. **Over-aligned memory** (since `2.0.0`): Enable option `WITH_ALIGNMEM` in the `Makefile` when the element type needs stricter alignment than the default allocator provides (default: `n`).

```pip-requirements
WITH_ALIGNMEM=y
```

4. **Select and compile**: Select the data structures you need in the `Makefile` and compile them.

```pip-requirements
WITH_VECTOR=y
WITH_DEQUE=y
WITH_LIST=y
WITH_STACK=y
WITH_QUEUE=y
WITH_PRIORITY_QUEUE=y
WITH_HASHMAP=y
WITH_MAP=y
WITH_MULTIMAP=y
WITH_SET=y
WITH_MULTISET=y
```

5. **Code**: Write code by referring to the `demo`.

```pip-requirements
demo/demo_hashmap.c
demo/demo_list.c
demo/...
```


## 4. Performance -O2 - For reference only

### 4.1 Ordered numbers

<div align="center">

| Model                  | Insert Elements(s)          | Find Times(s)             | Remove Times(s)             | Clear Elements(s)          |
|------------------------|-----------------------------|---------------------------|-----------------------------|----------------------------|
|                        | **Insert 2\*10^7 Times(s)** | **Find 1\*10^8 Times(s)** | **Remove 1\*10^8 Times(s)** | **Clear 2\*10^7 Times(s)** |
| hashmap_reserve \| STL |   0.663 \|   0.350          |   0.342   \|   0.342      |   6.357   \|   5.955        |   0.169 \|   0.096         |
| hashmap         \| STL |   0.843 \|   0.676          |   0.298   \|   0.370      |   6.817   \|   6.258        |   0.182 \|   0.111         |
|                        | **Insert    10^7 Times(s)** | **Find 2\*10^7 Times(s)** | **Remove 2\*10^7 Times(s)** | **Clear    10^7 Times(s)** |
| map             \| STL |   2.463 \|   3.712          |   2.873   \|   5.371      |   4.086   \|   5.034        |   0.143 \|   0.142         |
| set             \| STL |   2.584 \|   2.946          |   3.176   \|   4.628      |   4.290   \|   3.985        |   0.139 \|   0.116         |
| multimap        \| STL |   2.770 \|   3.683          |   3.243   \|   6.026      |   4.328   \|   6.666        |   0.148 \|   0.141         |
| multiset        \| STL |   2.680 \|   2.837          |   3.165   \|   4.608      |   3.741   \|   3.882        |   0.144 \|   0.143         |
|                        | **Insert    10^7 Times(s)** | **Find    10^2 Times(s)** | **Remove    10^2 Times(s)** | **Clear    10^7 Times(s)** |
| vector          \| STL |   0.029 \|   0.080          |   0.000   \|   0.000      |   1.167   \|   0.504        |   0.000 \|   0.000         |
| deque           \| STL |   0.040 \|   0.034          |   0.000   \|   0.000      |   1.306   \|   0.626        |   0.002 \|   0.003         |
| list            \| STL |   0.171 \|   0.162          |   0.000   \|   0.000      |   2.811   \|   2.555        |   0.056 \|   0.050         |

</div>

<div align="center">

| Model                  | Push Elements(s)          | Top/Front Times(s)             | Pop Times(s)             | Clear Elements(s)          |
|------------------------|---------------------------|--------------------------------|--------------------------|----------------------------|
|                        | **Push 1\*10^7 Times(s)** | **Top/Front 1\*10^8 Times(s)** | **Pop 1\*10^7 Times(s)** | **Clear 1\*10^7 Times(s)** |
| stack vector    \| STL |   0.040 \|   0.077        |   0.051   \|   0.026           |   0.007   \|   0.001     |   0.003 \|   0.002         |
| stack deque     \| STL |   0.047 \|   0.043        |   0.077   \|   0.030           |   0.011   \|   0.009     |   0.003 \|   0.002         |
| stack list      \| STL |   0.183 \|   0.173        |   0.036   \|   0.020           |   0.059   \|   0.062     |   0.059 \|   0.072         |
| queue deque     \| STL |   0.041 \|   0.047        |   0.028   \|   0.023           |   0.019   \|   0.006     |   0.010 \|   0.003         |
| queue list      \| STL |   0.171 \|   0.173        |   0.035   \|   0.028           |   0.068   \|   0.056     |   0.065 \|   0.052         |
| pqueue vector   \| STL |   0.175 \|   0.245        |   0.028   \|   0.022           |   0.429   \|   0.396     |   0.002 \|   0.002         |
| pqueue deque    \| STL |   0.286 \|   0.475        |   0.034   \|   0.023           |   0.577   \|   0.762     |   0.006 \|   0.002         |

</div>

### 4.2 Random numbers

<div align="center">

| Model                  | Insert Elements(s)          | Find Times(s)             | Remove Times(s)             | Clear Elements(s)          |
|------------------------|-----------------------------|---------------------------|-----------------------------|----------------------------|
|                        | **Insert 2\*10^7 Times(s)** | **Find 1\*10^8 Times(s)** | **Remove 1\*10^8 Times(s)** | **Clear 2\*10^7 Times(s)** |
| hashmap_reserve \| STL |   2.654 \|   2.430          |   6.663   \|   6.974      |   6.585   \|   6.717        |   0.440 \|   0.245         |
| hashmap         \| STL |   3.973 \|   6.873          |   6.519   \|   8.760      |   6.500   \|   8.449        |   0.452 \|   0.622         |
|                        | **Insert    10^7 Times(s)** | **Find 2\*10^7 Times(s)** | **Remove 2\*10^7 Times(s)** | **Clear    10^7 Times(s)** |
| map             \| STL |   9.851 \|   9.342          |  22.304   \|  23.257      |  22.979   \|  22.810        |   0.550 \|   0.612         |
| set             \| STL |   9.724 \|   9.312          |  22.297   \|  22.813      |  22.292   \|  23.079        |   0.533 \|   0.622         |
| multimap        \| STL |  10.104 \|   9.894          |  24.217   \|  24.000      |  24.453   \|  24.083        |   0.573 \|   0.650         |
| multiset        \| STL |   9.877 \|   9.578          |  23.982   \|  23.104      |  23.996   \|  23.303        |   0.580 \|   0.629         |
|                        | **Insert    10^7 Times(s)** | **Find    10^2 Times(s)** | **Remove    10^2 Times(s)** | **Clear    10^7 Times(s)** |
| vector          \| STL |   0.141 \|   0.177          |   0.726   \|   0.440      |   1.052   \|   0.455        |   0.000 \|   0.000         |
| deque           \| STL |   0.152 \|   0.141          |   0.830   \|   0.570      |   1.249   \|   0.588        |   0.002 \|   0.002         |
| list            \| STL |   0.265 \|   0.264          |   2.379   \|   2.695      |   2.885   \|   2.861        |   0.070 \|   0.062         |

</div>

<div align="center">

| Model                  | Push Elements(s)          | Top/Front Times(s)             | Pop Times(s)             | Clear Elements(s)          |
|------------------------|---------------------------|--------------------------------|--------------------------|----------------------------|
|                        | **Push 1\*10^7 Times(s)** | **Top/Front 1\*10^8 Times(s)** | **Pop 1\*10^7 Times(s)** | **Clear 1\*10^7 Times(s)** |
| stack vector    \| STL |   0.148 \|   0.188        |   0.050   \|   0.021           |   0.007   \|   0.001     |   0.002 \|   0.002         |
| stack deque     \| STL |   0.145 \|   0.160        |   0.075   \|   0.029           |   0.014   \|   0.007     |   0.002 \|   0.006         |
| stack list      \| STL |   0.289 \|   0.264        |   0.034   \|   0.021           |   0.069   \|   0.065     |   0.052 \|   0.057         |
| queue deque     \| STL |   0.153 \|   0.151        |   0.030   \|   0.021           |   0.017   \|   0.013     |   0.005 \|   0.006         |
| queue list      \| STL |   0.251 \|   0.248        |   0.036   \|   0.020           |   0.065   \|   0.060     |   0.064 \|   0.058         |
| pqueue vector   \| STL |   0.244 \|   0.232        |   0.028   \|   0.023           |   1.570   \|   1.661     |   0.002 \|   0.002         |
| pqueue deque    \| STL |   0.315 \|   0.258        |   0.040   \|   0.023           |   2.288   \|   2.545     |   0.002 \|   0.002         |

</div>

### 4.3 Random strings of variable lengths

<div align="center">

| Model                  | Insert Elements(s)          | Find Times(s)             | Remove Times(s)             | Clear Elements(s)          |
|------------------------|-----------------------------|---------------------------|-----------------------------|----------------------------|
|                        | **Insert 2\*10^7 Times(s)** | **Find 1\*10^8 Times(s)** | **Remove 1\*10^8 Times(s)** | **Clear 2\*10^7 Times(s)** |
| hashmap_reserve \| STL |   6.547 \|   5.580          |  26.400   \|  29.084      |  24.891   \|  28.489        |   1.281 \|   0.770         |
| hashmap         \| STL |   8.547 \|  11.961          |  26.280   \|  34.642      |  24.727   \|  33.309        |   1.273 \|   1.553         |
|                        | **Insert    10^7 Times(s)** | **Find 2\*10^7 Times(s)** | **Remove 2\*10^7 Times(s)** | **Clear    10^7 Times(s)** |
| map             \| STL |  14.406 \|  14.285          |  32.433   \|  33.073      |  32.347   \|  32.330        |   0.746 \|   1.005         |
| set             \| STL |  14.028 \|  14.402          |  32.099   \|  32.370      |  31.426   \|  32.388        |   0.741 \|   1.009         |
| multimap        \| STL |  14.269 \|  14.095          |  32.475   \|  32.859      |  32.294   \|  33.620        |   0.768 \|   1.052         |
| multiset        \| STL |  14.216 \|  14.032          |  32.479   \|  32.948      |  31.998   \|  32.679        |   0.758 \|   1.011         |
|                        | **Insert    10^7 Times(s)** | **Find    10^2 Times(s)** | **Remove    10^2 Times(s)** | **Clear    10^7 Times(s)** |
| vector          \| STL |   0.650 \|   0.753          |   2.035   \|   1.914      |   2.420   \|   1.974        |   0.092 \|   0.083         |
| deque           \| STL |   0.594 \|   0.515          |   2.614   \|   2.745      |   3.229   \|   2.754        |   0.109 \|   0.124         |
| list            \| STL |   0.695 \|   0.684          |   8.026   \|   8.119      |   8.182   \|   8.064        |   0.148 \|   0.157         |

</div>

<div align="center">

| Model                  | Push Elements(s)          | Top/Front Times(s)             | Pop Times(s)             | Clear Elements(s)          |
|------------------------|---------------------------|--------------------------------|--------------------------|----------------------------|
|                        | **Push 1\*10^7 Times(s)** | **Top/Front 1\*10^8 Times(s)** | **Pop 1\*10^7 Times(s)** | **Clear 1\*10^7 Times(s)** |
| stack vector    \| STL |   0.674 \|   0.768        |   0.049   \|   0.021           |   0.097   \|   0.084     |   0.099 \|   0.088         |
| stack deque     \| STL |   0.594 \|   0.520        |   0.081   \|   0.030           |   0.125   \|   0.100     |   0.144 \|   0.161         |
| stack list      \| STL |   0.736 \|   0.680        |   0.034   \|   0.022           |   0.166   \|   0.143     |   0.217 \|   0.215         |
| queue deque     \| STL |   0.591 \|   0.557        |   0.029   \|   0.025           |   0.114   \|   0.096     |   0.120 \|   0.214         |
| queue list      \| STL |   0.680 \|   0.644        |   0.037   \|   0.022           |   0.173   \|   0.166     |   0.233 \|   0.235         |
| pqueue vector   \| STL |   1.117 \|   1.193        |   0.029   \|   0.022           |  10.963   \|  19.764     |   0.245 \|   0.220         |
| pqueue deque    \| STL |   1.088 \|   1.017        |   0.038   \|   0.022           |  12.625   \|  22.809     |   0.277 \|   0.264         |

</div>
