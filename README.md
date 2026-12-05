# From scratch

Five small programs, all written for the same reason: I wanted to know how the thing worked, so I
built it instead of calling it. No library shortcut for the interesting part in any of them.

Four are C++, one is C. All of them are simple on purpose: plain loops, plain arithmetic, nothing
the reader has to go and look up.

They are from 2023, written in Turbo C++ on Windows and changed as little as possible so they
compile on a modern compiler today.

## `basics/bernoulli_numbers.cpp`

Generates the Bernoulli numbers from the recurrence

```
B_m = -1/(m+1) · Σ C(m+1,k) · B_k
```

with a binomial coefficient computed from a falling factorial, not from a library. Prints them on
demand until you close it.

## `basics/sum_of_powers.cpp`

Uses those Bernoulli numbers to evaluate a sum of powers over an interval in closed form instead of
looping over the terms. Give it an order and two bounds; it prints the difference between the two
partial sums.

## `basics/calculator.cpp`

A four-function calculator that also handles `x^y` where `y` is **not** an integer.

The fractional part of the exponent is expanded into a continued fraction:

```
r = 1/(a1 + 1/(a2 + 1/(a3 + ...)))
```

so that `x^r` becomes a product of roots of `x` — `x^(1/a1) · x^(1/a2) · …` — and each of those
roots is found by binary search on `d^a = x`. The integer part is done with a recursive `pow` that
handles negative exponents. No direct `pow` for the fractional case.

## `basics/calendar.cpp`

Prints any month of any year as a grid, working out the weekday of the 1st by counting leap years
back to a known anchor rather than calling into `<ctime>`. It accepts the month name in nine
different spellings — `January`, `january`, `Jan`, `jan`, `Ja`, `ja`, `J1` and so on — because
guessing which one a person will type turned out to be the fun part.

## `basics/sine.c`

`sin` and `asin` in C, with no series and no `math.h` in the calculation.

Shrink the angle by dividing it by 2^20, until `sin(y)` is indistinguishable from `y`. Then walk
it back up with the double-angle identity:

```
sin(2a) = 2 sin(a) cos(a)        cos(a) = sqrt(1 - sin^2 a)
```

Twenty doublings land back on the original angle. `asin` is the same identity run backwards — from
`v = sin(2a)`, solve for `sin(a)`:

```
sin(a) = sqrt( (1 - sqrt(1 - v^2)) / 2 )
```

and multiply the result back up by 2^20.

The square root is Newton's method, written here, so nothing in the calculation comes from the
library. `math.h` appears only in `main`, to print the library's answer next to this one.

The `asin` step is written as `v / sqrt(2 (1 + sqrt(1 - v^2)))` rather than in the form above,
because subtracting two nearly equal values there costs about eight digits of accuracy. Same
number, different arrangement.

Originally written in 2023 and lost. This is a reconstruction of the same algorithm, tidied up
with an AI assistant.

## Build

```sh
g++ -std=c++11 -O2 -o bernoulli basics/bernoulli_numbers.cpp
g++ -std=c++11 -O2 -o sumofpowers basics/sum_of_powers.cpp
g++ -std=c++11 -O2 -o calculator basics/calculator.cpp
g++ -std=c++11 -O2 -o calendar basics/calendar.cpp
gcc -std=c99 -O2 -o sine basics/sine.c -lm
```

## Notes

Originally Turbo C++: `void main()` became `int main()`, two C-style casts in `calculator.cpp` were
made explicit, the Windows-only `system("color")` call is behind `#ifdef _WIN32`, and
`system("pause")` was dropped. The maths is untouched.

The four C++ files are the 2023 originals and still read like it: the formatting, the variable
names and the structure are exactly as they were written. `sine.c` is the recent rewrite, which
is why it reads differently from the rest.

Two of them still emit a `control reaches end of non-void function` warning from a helper that only
returns early on the paths that are actually taken. Left as written.

## What I'd do differently

- Test the maths against a library implementation instead of eyeballing printed output.
- Turn each one into a small library with a `main` that demonstrates it, so the functions are
  reusable rather than a script.
- The continued-fraction expansion in `calculator.cpp` converges slowly for exponents close to 1.
  A proper series would be the next step.
