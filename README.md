# Nearest neighbour search with hashing methods: LSH & Hypercube

This is the first of 3 projects where we train hashing algorithms to optimise distance calculation in nearest neighbour algorithms and applications.

We are using [locality sensitive hashing](https://en.wikipedia.org/wiki/Locality-sensitive_hashing) and [hypercube LSH](https://en.wikipedia.org/wiki/Hypercube_(communication_pattern))

The code is C++ and works on the MNIST handwritten digit images (28x28 = 784 byte vectors, Euclidean distance). It provides three executables:

- `lsh`: approximate nearest neighbour and range search with L hash tables.
- `cube`: approximate nearest neighbour and range search with a hypercube.
- `cluster`: k-means style clustering (Lloyd, or reverse assignment through LSH / hypercube range search), with silhouette evaluation.

## Data

The programs read MNIST image files in idx3-ubyte format (16 byte header, then 784 bytes per image). Get them from http://yann.lecun.com/exdb/mnist/ (decompress the files):

- `train-images-idx3-ubyte` (60000 images) saved as `input.dat`
- `t10k-images-idx3-ubyte` (10000 images) saved as `query.dat`

The data files are not tracked in git. The header magic number (2051) and the image size (784 pixels) are checked on load.

## Build

Requires a C++11 (or later) compiler and `make`.

```
make          # builds lsh, cube and cluster
make clean
```

## Usage

Flags are given as `-name value`. If a file name flag is missing the program asks for it on stdin (answer `def` for the default). After the model is built, `lsh` and `cube` also ask on stdin how many queries to run, and then whether to run another batch. Results are written to the output file (stdout is redirected to it once it is opened).

### lsh

```
./lsh -d input.dat -q query.dat -o output.txt -k 4 -L 5 -N 1 -R 10000 [-id]
```

| flag | meaning | default |
|------|---------|---------|
| `-d` | dataset file | `input.dat` |
| `-q` | query file | `query.dat` |
| `-o` | output file | `output.txt` |
| `-k` | hash functions per table | 4 |
| `-L` | number of hash tables | 5 |
| `-N` | number of nearest neighbours to print | 1 |
| `-R` | radius for the range search | 10000 |
| `-id` | only accept candidates whose full `g` id (mod 4090) equals the query's | off |

### cube

```
./cube -d input.dat -q query.dat -o output.txt -k 14 -M 10 -PROBES 2 -N 1 -R 10000
```

| flag | meaning | default |
|------|---------|---------|
| `-d`, `-q`, `-o` | dataset, query, output files | `input.dat`, `query.dat`, asked on stdin |
| `-k` | hypercube dimension (1 to 30) | 14 |
| `-M` | maximum number of candidate points checked | 10 |
| `-PROBES` | maximum number of vertices probed | 2 |
| `-N` | number of nearest neighbours to print | 1 |
| `-R` | radius for the range search | 10000 |

(`-id` is parsed by `cube` but has no effect.)

### cluster

```
./cluster -i input.dat -c cluster.conf -o output.txt -m classic|lsh|hypercube [-complete] [-full]
```

| flag | meaning | default |
|------|---------|---------|
| `-i` | dataset file | `input.dat` |
| `-c` | configuration file | `cluster.conf` |
| `-o` | output file | asked on stdin |
| `-m` | method: `classic` (Lloyd), `lsh`, `hypercube` (case-insensitive) | `classic` |
| `-complete` | also print the image indexes of every cluster | off |
| `-full` | use the whole dataset, ignoring the count asked on stdin | off |

Unless `-full` is given, the program asks on stdin how many images to read from the start of the dataset.

`cluster.conf` has one `key: integer` pair per line; missing keys fall back to defaults:

```
number_of_clusters: 10               (default 10, must be >= 2)
number_of_vector_hash_tables: 5      (L for lsh, default 3)
number_of_vector_hash_functions: 5   (k for lsh, default 4)
max_number_M_hypercube: 1000         (default 10)
number_of_hypercube_dimensions: 14   (default 3)
number_of_probes: 100                (default 2)
```

## Algorithms as implemented

**LSH.** Each of the L hash tables has k hash functions `h(p) = floor((p.v + t) / w)` with `v` drawn from a standard normal, `t` uniform in `[0, 4000]`, and `w = 4000`. They are combined as `g(p) = sum(h_i * r_i)` (unsigned wraparound). A point's id is `g mod 4090` and its bucket is `id mod tablesize`, with `tablesize = (number of points) / 128`. A query collects the points in its bucket from every table (skipping duplicates, optionally requiring equal ids), and the nearest ones by Euclidean distance are reported next to the exact brute-force result and both timings. The range search prints up to 20 bucket points within `R`.

**Hypercube.** `k` hash functions of the same form as above each give an integer, which is mapped to a bit by a lazily created random coin flip (one table per function). The bits form the vertex of a hypercube with `2^k` buckets. A query starts at its own vertex and then visits vertices with 1, 2, ... flipped bits, stopping after `PROBES` vertices or `M` collected points. Nearest and range results are computed from those points.

**Clustering.** Initial centroids are chosen with k-means++ seeding. Then:
- `classic`: Lloyd's algorithm; every point goes to its nearest centroid, centroids are updated incrementally, until no assignment changes (at most 1000 iterations).
- `lsh` / `hypercube`: reverse assignment. Starting with radius half the minimum distance between centroids, each centroid range-searches its bucket(s); points found within the radius are assigned to the closest such centroid and the centroids are updated. The radius doubles each round (at least 3 rounds, stopping once it exceeds the maximum centroid distance). Remaining points are assigned to their nearest centroid by brute force.

The output lists each cluster's size and centroid, the clustering time, and a silhouette value per cluster and in total.

## Known limitations

- The hash functions are unseeded (`random_device`), and the hypercube bit flips use `rand()` without a seed in `cube`, so results vary between runs.
- `floor(...)` results are cast to `unsigned`; negative projections wrap around (undefined behaviour in C++ for out-of-range conversions).
- Hash tables and the hypercube keep copies of every vector, and buckets are returned by value, so memory use and query speed are far from optimal.
- LSH ids are taken mod 4090, which limits how selective `-id` can be.
- In the reverse-assignment methods, points assigned by the final brute-force fallback do not update the centroids.
- Silhouette is computed against the nearest other centroid with exact distances, which is O(n^2) in the number of points; large inputs are slow. Use the on-stdin count to subsample.
- Interactive prompts on stdin are required for any missing flag; invalid numeric flag values throw (`std::stoi`) rather than print a usage message.
- Brute-force ground truth is computed for every query with a full priority queue, so the "real" timing is deliberately unoptimised.
