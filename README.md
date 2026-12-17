*This project has been created as part of the 42 curriculum by mumidill, azdursun.*

<div align="center">

# 🔀 push_swap

**Sorting with two stacks and a limited set of operations**

![Language](https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white)
![School](https://img.shields.io/badge/42-Istanbul-000000?style=flat-square&logo=42&logoColor=white)
![Norm](https://img.shields.io/badge/norminette-passing-success?style=flat-square)
![Strategies](https://img.shields.io/badge/strategies-4-blueviolet?style=flat-square)

[Description](#-description) •
[Instructions](#-instructions) •
[Algorithms](#-algorithms) •
[Resources](#-resources) •
[Contributions](#-contributions)

</div>

---

## 📖 Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a
limited set of operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The program
prints the sequence of operations that sorts stack `a` in ascending order
(smallest on top).

Four strategies are embedded in the binary:

| Flag          | Strategy | Technique                         | Class (in operations) |
|---------------|----------|-----------------------------------|-----------------------|
| `--simple`    | Simple   | Minimum extraction (selection)    | O(n²)                 |
| `--medium`    | Medium   | Chunk / range sort with ~1.5·√n   | O(n√n)                |
| `--complex`   | Complex  | LSD radix sort on ranks (binary)  | O(n log n)            |
| `--adaptive`  | Adaptive | Picks one of the above by disorder| depends on regime     |

`--adaptive` is the default. `--bench` prints metrics to `stderr` after sorting.

---

## 🚀 Instructions

```sh
git clone https://github.com/azize-devops/42_Push_Swap.git
cd 42_Push_Swap
```

```sh
make                # builds ./push_swap
./push_swap 2 1 3 6 5 8
./push_swap --complex "4 67 3 87 23"
shuf -i 0-9999 -n 500 > args.txt
./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_linux $(cat args.txt)
make clean / make fclean / make re
```

Arguments may be given separately or inside one quoted string. Flags must be
separate arguments. The program prints `Error\n` on `stderr` for: non-integer
tokens, values outside `int`, duplicates, empty arguments, unknown flags, more
than one strategy selector, or `--bench` given twice. With no arguments it
prints nothing.

---

## 🛠 Algorithms

### Disorder metric

Before any move, every pair `(i, j)` with `i < j` is counted; a pair is a
*mistake* when `a[i] > a[j]`. `disorder = mistakes / pairs`. The adaptive
thresholds are compared with integers (`mistakes * 5 < pairs` means
`disorder < 0.2`) to avoid floating point rounding. Computing it costs O(n²)
time but zero operations.

All values are first replaced by their rank (`index`, 0 … n-1) so that the
algorithms work on a dense range regardless of the actual values.

### Simple — minimum extraction, O(n²)

Repeat: find the smallest element of `a`, bring it to the top with `ra` or
`rra` (whichever direction is shorter), push it to `b`. When 3 elements remain,
they are sorted with at most 2 operations (`sort_three`), then everything is
pushed back with `pa`. The loop also stops as soon as the rest of `a` is
already sorted.

Bound: each extraction costs at most n/2 rotations + 1 push, n extractions,
plus n `pa` → at most n²/2 + 2n operations = **O(n²)**. Space: O(1) besides
the two stacks.
On nearly sorted input the minimum is almost always at or near the top, so
the real cost is close to 2n; this is why it is used for low disorder.

### Medium — chunk / range sort, O(n√n)

With `r ≈ 1.5·√n` and a counter `pushed`:

* if `index <= pushed`: `pb` then `rb` (goes to the bottom of `b`);
  the `rb` is merged with the next `ra` into `rr` when possible,
* else if `index <= pushed + r`: `pb`,
* else `ra`.

Then the maximum of `b` is repeatedly rotated to the top (shortest direction)
and pushed back with `pa`.

Bound: every element of the current window of size r is found within one
pass over `a`, so at most n/r passes of ≤ n rotations → O(n²/r) = O(n√n).
During the push-back, `b` is ordered in windows of size ~r, so the maximum is
within O(r) positions of one end → O(n·r) = O(n√n). Total **O(n√n)**.
Space: O(1) besides the stacks.

### Complex — LSD radix sort, O(n log n)

For each bit of the ranks (from least significant): for every element of `a`,
`pb` if the bit is 0, otherwise `ra`; then `pa` everything back. Stops early if
`a` is sorted.

Bound: ⌈log₂ n⌉ passes, each at most 2n operations → **O(n log n)**.
Space: O(1) besides the stacks.

### Adaptive

| Disorder            | Method used | Class      | Why                                              |
|---------------------|-------------|------------|--------------------------------------------------|
| `< 0.2`             | Simple      | O(n²)      | Few inversions: minimum is near the top, ~2n ops |
| `0.2 ≤ d < 0.5`     | Medium      | O(n√n)     | Partial order; chunks give the best constants    |
| `≥ 0.5`             | Complex     | O(n log n) | Random / reversed input: guaranteed bound        |

Tiny inputs (n ≤ 5): the regime and the class shown in `--bench` still follow
the disorder, but the small minimum-extraction sort is executed because its
number of operations is bounded by a constant (≤ 10), which is within every
class above.

### Measured results (random inputs, 20 runs each)

| n   | Simple (avg) | Medium (avg) | Complex | Adaptive (avg / max) |
|-----|--------------|--------------|---------|----------------------|
| 100 | ~1440        | ~560         | 1084    | ~740 / 1084          |
| 500 | ~31800       | ~4880        | 6784    | ~6140 / 6784         |

Random inputs have disorder ≈ 0.5, so Adaptive uses either Medium or Complex.

---

## 📚 Resources

* 42 push_swap subject (v1.1) and the Norm (v4.1)
* Big-O notation — https://en.wikipedia.org/wiki/Big_O_notation
* Radix sort — https://en.wikipedia.org/wiki/Radix_sort
* Inversions in a sequence — https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)

### AI usage

AI was used for the following tasks:

- reviewing the first version against the subject, the Norm and the evaluation sheet;
- writing the refactored code: the Norm-compliant file split, the new parser and error handling, the medium and complex strategies, adaptive selection, `--bench`, the Makefile and the code comments;
- preparing test scripts and running norminette and valgrind;
- writing this README.

---

## 🤝 Contributions

* **mumidill**
  * first working version: the 11 stack operations, linked list helpers
  * disorder metric (`compute_disorder`)
  * first simple strategy (minimum extraction), which is still the idea
    behind `sort_simple.c`
  * first argument parsing and a random number generator used for tests
* **azdursun**
  * **Review:** compared the first version with the subject, the Norm and
    the evaluation sheet; listed the bugs and missing features:
    * segmentation fault on flags and on `""`
    * negative numbers rejected
    * no duplicate or int overflow check
    * extra output on stdout that broke the checker
    * memory never freed
    * Norm errors
  * **Refactor (with AI, see [AI usage](#ai-usage)):**
    * Norm-compliant file structure
    * new parser and error handling
    * medium (chunk) and complex (radix) strategies, adaptive selection
    * `--bench` mode, Makefile, code comments and README
  * **Testing:** had test scripts prepared for random inputs, all
    permutations up to 6 elements and error cases; validated the project
    with norminette, valgrind, the checker and the evaluation sheet
    scenarios.
