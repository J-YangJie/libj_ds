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
| hashmap_reserve \| STL |   0.662 \|   0.347          |   0.303   \|   0.378      |   6.176   \|   5.986        |   0.191 \|   0.107         |
| hashmap         \| STL |   0.843 \|   0.614          |   0.305   \|   0.341      |   6.634   \|   6.150        |   0.179 \|   0.111         |
|                        | **Insert    10^7 Times(s)** | **Find 2\*10^7 Times(s)** | **Remove 2\*10^7 Times(s)** | **Clear    10^7 Times(s)** |
| map             \| STL |   2.912 \|   3.875          |   3.607   \|   5.740      |   4.753   \|   5.276        |   0.148 \|   0.148         |
| set             \| STL |   3.154 \|   2.975          |   3.839   \|   4.880      |   4.547   \|   4.390        |   0.143 \|   0.120         |
| multimap        \| STL |   3.116 \|   3.941          |   3.554   \|   6.639      |   4.760   \|   7.126        |   0.151 \|   0.149         |
| multiset        \| STL |   3.037 \|   2.997          |   3.625   \|   4.763      |   4.555   \|   5.423        |   0.145 \|   0.119         |
|                        | **Insert    10^7 Times(s)** | **Find    10^2 Times(s)** | **Remove    10^2 Times(s)** | **Clear    10^7 Times(s)** |
| vector          \| STL |   0.037 \|   0.077          |   0.000   \|   0.000      |   1.155   \|   0.467        |   0.000 \|   0.000         |
| deque           \| STL |   0.042 \|   0.041          |   0.000   \|   0.000      |   1.402   \|   0.607        |   0.005 \|   0.002         |
| list            \| STL |   0.175 \|   0.170          |   0.000   \|   0.000      |   2.805   \|   2.658        |   0.057 \|   0.055         |

</div>

<div align="center">

| Model                  | Push Elements(s)          | Top/Front Times(s)             | Pop Times(s)             | Clear Elements(s)          |
|------------------------|---------------------------|--------------------------------|--------------------------|----------------------------|
|                        | **Push 1\*10^7 Times(s)** | **Top/Front 1\*10^8 Times(s)** | **Pop 1\*10^7 Times(s)** | **Clear 1\*10^7 Times(s)** |
| stack vector    \| STL |   0.043 \|   0.075        |   0.047   \|   0.023           |   0.007   \|   0.001     |   0.003 \|   0.003         |
| stack deque     \| STL |   0.052 \|   0.045        |   0.074   \|   0.030           |   0.010   \|   0.006     |   0.006 \|   0.003         |
| stack list      \| STL |   0.173 \|   0.170        |   0.033   \|   0.024           |   0.068   \|   0.059     |   0.056 \|   0.049         |
| queue deque     \| STL |   0.044 \|   0.049        |   0.031   \|   0.023           |   0.012   \|   0.005     |   0.006 \|   0.003         |
| queue list      \| STL |   0.171 \|   0.168        |   0.038   \|   0.025           |   0.065   \|   0.056     |   0.063 \|   0.053         |
| pqueue vector   \| STL |   0.170 \|   0.248        |   0.027   \|   0.021           |   0.468   \|   0.392     |   0.002 \|   0.001         |
| pqueue deque    \| STL |   0.308 \|   0.465        |   0.041   \|   0.024           |   0.507   \|   0.768     |   0.002 \|   0.006         |

</div>

### 4.2 Random numbers

<div align="center">

| Model                  | Insert Elements(s)          | Find Times(s)             | Remove Times(s)             | Clear Elements(s)          |
|------------------------|-----------------------------|---------------------------|-----------------------------|----------------------------|
|                        | **Insert 2\*10^7 Times(s)** | **Find 1\*10^8 Times(s)** | **Remove 1\*10^8 Times(s)** | **Clear 2\*10^7 Times(s)** |
| hashmap_reserve \| STL |   2.639 \|   2.425          |   7.176   \|   7.207      |   6.416   \|   6.793        |   0.420 \|   0.256         |
| hashmap         \| STL |   3.899 \|   6.732          |   7.179   \|   8.584      |   6.435   \|   8.126        |   0.417 \|   0.634         |
|                        | **Insert    10^7 Times(s)** | **Find 2\*10^7 Times(s)** | **Remove 2\*10^7 Times(s)** | **Clear    10^7 Times(s)** |
| map             \| STL |  11.549 \|  11.061          |  27.195   \|  27.384      |  27.549   \|  27.734        |   0.598 \|   0.599         |
| set             \| STL |  11.442 \|  10.576          |  26.675   \|  26.087      |  26.973   \|  27.307        |   0.587 \|   0.650         |
| multimap        \| STL |  11.850 \|  11.621          |  28.251   \|  28.443      |  28.657   \|  28.396        |   0.587 \|   0.681         |
| multiset        \| STL |  11.752 \|  11.102          |  27.716   \|  26.912      |  28.438   \|  27.965        |   0.610 \|   0.667         |
|                        | **Insert    10^7 Times(s)** | **Find    10^2 Times(s)** | **Remove    10^2 Times(s)** | **Clear    10^7 Times(s)** |
| vector          \| STL |   0.135 \|   0.178          |   0.727   \|   0.416      |   1.060   \|   0.457        |   0.000 \|   0.000         |
| deque           \| STL |   0.148 \|   0.143          |   0.935   \|   0.553      |   1.301   \|   0.547        |   0.002 \|   0.002         |
| list            \| STL |   0.286 \|   0.259          |   2.522   \|   3.248      |   2.602   \|   2.870        |   0.067 \|   0.058         |

</div>

<div align="center">

| Model                  | Push Elements(s)          | Top/Front Times(s)             | Pop Times(s)             | Clear Elements(s)          |
|------------------------|---------------------------|--------------------------------|--------------------------|----------------------------|
|                        | **Push 1\*10^7 Times(s)** | **Top/Front 1\*10^8 Times(s)** | **Pop 1\*10^7 Times(s)** | **Clear 1\*10^7 Times(s)** |
| stack vector    \| STL |   0.160 \|   0.186        |   0.046   \|   0.024           |   0.007   \|   0.001     |   0.002 \|   0.002         |
| stack deque     \| STL |   0.148 \|   0.150        |   0.073   \|   0.028           |   0.009   \|   0.023     |   0.002 \|   0.005         |
| stack list      \| STL |   0.278 \|   0.252        |   0.034   \|   0.021           |   0.065   \|   0.067     |   0.055 \|   0.049         |
| queue deque     \| STL |   0.163 \|   0.144        |   0.030   \|   0.022           |   0.017   \|   0.009     |   0.009 \|   0.003         |
| queue list      \| STL |   0.250 \|   0.245        |   0.033   \|   0.021           |   0.065   \|   0.060     |   0.063 \|   0.058         |
| pqueue vector   \| STL |   0.245 \|   0.237        |   0.029   \|   0.025           |   1.565   \|   1.505     |   0.002 \|   0.001         |
| pqueue deque    \| STL |   0.303 \|   0.253        |   0.037   \|   0.023           |   2.241   \|   2.523     |   0.005 \|   0.005         |

</div>

### 4.3 Random strings of variable lengths

<div align="center">

| Model                  | Insert Elements(s)          | Find Times(s)             | Remove Times(s)             | Clear Elements(s)          |
|------------------------|-----------------------------|---------------------------|-----------------------------|----------------------------|
|                        | **Insert 2\*10^7 Times(s)** | **Find 1\*10^8 Times(s)** | **Remove 1\*10^8 Times(s)** | **Clear 2\*10^7 Times(s)** |
| hashmap_reserve \| STL |   6.515 \|   6.034          |  29.669   \|  31.707      |  26.953   \|  29.847        |   0.970 \|   0.647         |
| hashmap         \| STL |   8.362 \|  12.225          |  29.940   \|  35.842      |  27.121   \|  32.820        |   0.963 \|   1.195         |
|                        | **Insert    10^7 Times(s)** | **Find 2\*10^7 Times(s)** | **Remove 2\*10^7 Times(s)** | **Clear    10^7 Times(s)** |
| map             \| STL |  14.707 \|  14.508          |  32.305   \|  33.631      |  34.368   \|  33.963        |   0.586 \|   0.725         |
| set             \| STL |  14.564 \|  14.837          |  32.140   \|  32.972      |  34.142   \|  34.041        |   0.622 \|   0.715         |
| multimap        \| STL |  16.839 \|  16.123          |  36.127   \|  36.871      |  35.670   \|  34.959        |   0.601 \|   0.759         |
| multiset        \| STL |  16.902 \|  16.191          |  36.966   \|  36.786      |  35.350   \|  35.044        |   0.648 \|   0.753         |
|                        | **Insert    10^7 Times(s)** | **Find    10^2 Times(s)** | **Remove    10^2 Times(s)** | **Clear    10^7 Times(s)** |
| vector          \| STL |   0.500 \|   0.688          |   1.726   \|   1.595      |   2.449   \|   2.698        |   0.046 \|   0.045         |
| deque           \| STL |   0.483 \|   0.490          |   1.944   \|   1.978      |   3.202   \|   3.258        |   0.069 \|   0.079         |
| list            \| STL |   0.590 \|   0.583          |   5.438   \|   5.577      |   5.966   \|   6.704        |   0.107 \|   0.112         |

</div>

<div align="center">

| Model                  | Push Elements(s)          | Top/Front Times(s)             | Pop Times(s)             | Clear Elements(s)          |
|------------------------|---------------------------|--------------------------------|--------------------------|----------------------------|
|                        | **Push 1\*10^7 Times(s)** | **Top/Front 1\*10^8 Times(s)** | **Pop 1\*10^7 Times(s)** | **Clear 1\*10^7 Times(s)** |
| stack vector    \| STL |   0.501 \|   0.595        |   0.048   \|   0.021           |   0.058   \|   0.044     |   0.049 \|   0.048         |
| stack deque     \| STL |   0.454 \|   0.463        |   0.075   \|   0.026           |   0.069   \|   0.052     |   0.123 \|   0.085         |
| stack list      \| STL |   0.583 \|   0.580        |   0.033   \|   0.021           |   0.106   \|   0.117     |   0.141 \|   0.126         |
| queue deque     \| STL |   0.450 \|   0.409        |   0.026   \|   0.036           |   0.069   \|   0.053     |   0.106 \|   0.085         |
| queue list      \| STL |   0.632 \|   0.562        |   0.037   \|   0.020           |   0.119   \|   0.106     |   0.123 \|   0.122         |
| pqueue vector   \| STL |   0.947 \|   1.051        |   0.033   \|   0.022           |   8.424   \|  12.845     |   0.099 \|   0.080         |
| pqueue deque    \| STL |   0.917 \|   0.952        |   0.034   \|   0.023           |   9.704   \|  15.448     |   0.344 \|   0.113         |

</div>
