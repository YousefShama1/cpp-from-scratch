# C++ from scratch

Four small programs, all written for the same reason: I wanted to know how the thing worked, so I
built it instead of calling it. No `<cmath>` shortcut for the interesting part in any of them.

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

## Build

```sh
g++ -std=c++11 -O2 -o bernoulli basics/bernoulli_numbers.cpp
g++ -std=c++11 -O2 -o sumofpowers basics/sum_of_powers.cpp
g++ -std=c++11 -O2 -o calculator basics/calculator.cpp
g++ -std=c++11 -O2 -o calendar basics/calendar.cpp
```

## Notes

Originally Turbo C++: `void main()` became `int main()`, two C-style casts in `calculator.cpp` were
made explicit, the Windows-only `system("color")` call is behind `#ifdef _WIN32`, and
`system("pause")` was dropped. The maths is untouched.

Two of them still emit a `control reaches end of non-void function` warning from a helper that only
returns early on the paths that are actually taken. Left as written.

## What I'd do differently

- Test the maths against a library implementation instead of eyeballing printed output.
- Turn each one into a small library with a `main` that demonstrates it, so the functions are
  reusable rather than a script.
- The continued-fraction expansion in `calculator.cpp` converges slowly for exponents close to 1.
  A proper series would be the next step.
