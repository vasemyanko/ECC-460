ELLIPTIC CURVE CRYPTOGRAPHY
ECDH Proof of Concept
============================================================
Name: Vladimir Semyanko
Course: CS460
Date:   12/4/2026

1. PROJECT OVERVIEW
------------------------------------------------------------
This project demonstrates Elliptic Curve Cryptography (ECC)
through an implementation of Elliptic Curve Diffie-Hellman
(ECDH) key exchange in C++. Two simulated participants, Alice
and Bob, independently establish a matching shared elliptic
curve point without directly exchanging their private keys.
The project compares naive scalar multiplication with the
double-and-add algorithm to demonstrate computational efficiency.

2. PROBLEM STATEMENT
------------------------------------------------------------
Two communicating parties need a method of establishing shared
cryptographic material without transmitting their private keys.
ECDH addresses this problem through elliptic curve scalar
multiplication. Each participant generates a public key from a
private key and uses the other participant's public key to
calculate a shared point independently.

3. ELLIPTIC CURVE PARAMETERS
------------------------------------------------------------
Curve: y^2 = x^3 + 2x + 2 (mod 17)
Coefficient a:       2
Coefficient b:       2
Prime modulus p:     17
Generator G:         (5, 1)
Generator order n:   19
Valid private keys:  1 through 18

The small curve makes the operations understandable,
reproducible, and suitable for exhaustive testing.

4. PROGRAMMING LANGUAGE AND SOFTWARE
------------------------------------------------------------
Language:             C++17
Development editor:   Visual Studio Code
Operating system:     macOS
Compiler command:     g++
Build automation:     Make
Dependencies:         C++ standard library

No external cryptographic libraries are required.

5. PROJECT STRUCTURE
------------------------------------------------------------
ecc.h                 Curve parameters and function declarations
ecc.cpp               Core ECC operations and ECDH implementation
main.cpp              Interactive menu and performance benchmark
tests.h               Testing function declarations
tests.cpp             Development and exhaustive ECDH tests
Makefile              Automated build and execution commands
README.txt            Project documentation
sample_output.txt     Example program output
benchmark_results.csv Recorded experimental performance results

6. IMPLEMENTED ALGORITHMS
------------------------------------------------------------
- Modular arithmetic
- Modular inverse using the Extended Euclidean Algorithm
- Elliptic curve point validation
- Point addition and doubling
- Naive scalar multiplication
- Double-and-add scalar multiplication
- Private and public key validation
- ECDH public key and shared point generation

Double-and-add uses the binary representation of a scalar to
reduce the number of elliptic curve group operations. Naive
multiplication requires O(k) group operations, while double-and-add
requires O(log k) group operations for a fixed field size.

7. INSTALLATION AND COMPILATION
------------------------------------------------------------
Open a terminal in the project directory and run:

    make

Alternatively, compile manually:

    g++ -std=c++17 -O2 -Wall -Wextra main.cpp ecc.cpp tests.cpp -o ecc

A compatible C++ compiler and optionally Make are required.
No additional software libraries are needed.

8. RUNNING THE PROGRAM
------------------------------------------------------------
Start the interactive application:

    ./ecc

Menu options:
    1. Run predefined ECDH demonstrations
    2. Run custom ECDH key exchange
    3. Display generator multiplication table
    4. Run comprehensive tests
    5. Compare algorithm performance
    0. Exit

9. RUNNING TESTS
------------------------------------------------------------
    make test

Alternatively:

    ./ecc --test

Tests cover modular arithmetic, modular inverses, point addition,
point doubling, scalar multiplication, invalid inputs, and ECDH
key agreement. The exhaustive test verifies all 324 possible
valid private key combinations on the selected curve.

10. REPRESENTATIVE TEST CASES
------------------------------------------------------------
Parameter                 Test Case 1     Test Case 2
------------------------  --------------  --------------
Alice's private key       5               3
Bob's private key         7               8
Alice's public key        (9, 16)         (10, 6)
Bob's public key          (0, 6)          (13, 7)
Alice's shared point      (10, 11)        (9, 16)
Bob's shared point        (10, 11)        (9, 16)
Result                    PASS            PASS

Exhaustive testing results:
    Total cases: 324
    Passed:      324
    Failed:      0
    Success rate: 100%

These results demonstrate correctness across all valid private
key combinations on the selected educational curve.

11. PERFORMANCE EVALUATION
------------------------------------------------------------
    make benchmark

Alternatively:

    ./ecc --benchmark

Each algorithm is executed 100 times per scalar. Average execution
times are recorded in microseconds (us). The following results
were recorded on macOS using the original single-file implementation
compiled with the -O2 optimization flag.

Scalar   Naive Ops  Fast Ops  Naive (us)  Fast (us)  Speedup
-------  ---------  --------  ----------  ---------  ---------
10       10         5         1.178       0.525      2.245x
100      100        9         11.804      0.764      15.447x
1000     1000       15        79.678      1.088      73.212x
10000    10000      18        469.385     0.780      601.529x
100000   100000     22        3819.058    0.914      4176.939x

All five benchmark comparisons produced matching results.
At a scalar of 100,000, double-and-add reduced point operation
calls by 99.978% and achieved a measured speedup of approximately
4,177 times in this experiment.

These findings support the theoretical improvement from linear
to logarithmic group-operation complexity. Execution times may
vary with hardware, compiler settings, source organization, and
system activity. Speedups are preserved from the original output;
minor differences may arise from rounding displayed times.

12. IMPLEMENTATION AND LIBRARY USAGE
------------------------------------------------------------
The ECC mathematical operations are implemented directly in the
project's C++ source code rather than delegated to an existing
cryptographic library.

The C++ standard library provides console input and output,
exception handling, input validation support, timing, strings,
and output formatting.

AI-assisted guidance was used during development to explain
algorithms, construct implementation examples, design tests, and
prepare documentation. The implementation was assembled,
compiled, executed, and tested locally during development.

13. KNOWN LIMITATIONS
------------------------------------------------------------
This project is educational and is not suitable for production
cryptography.

- Very small finite field and private key space.
- No cryptographically secure random private key generation.
- No authentication or protection against man-in-the-middle attacks.
- No standardized key derivation function.
- No actual network communication between participants.
- No constant-time implementation or side-channel protection.
- Private keys are displayed for demonstration purposes.
- Benchmarks do not represent production-grade ECC performance.
- Development tests report individual results through console
  output rather than a unified test framework. The test-mode exit
  code reflects the exhaustive ECDH tests.

14. FUTURE IMPROVEMENTS
------------------------------------------------------------
Potential improvements include larger standardized curves,
arbitrary-precision arithmetic, secure random key generation,
standardized key derivation, authenticated communication, and
stronger automated testing.

Production applications should use established, independently
reviewed cryptographic libraries instead of this implementation.

15. CONCLUSION
------------------------------------------------------------
This project demonstrates the mathematical foundations of ECC
and the ECDH key exchange process. Correctness tests verify all
valid private key combinations on the selected curve, while the
performance benchmark demonstrates the computational advantages
of double-and-add over naive repeated addition.

The implementation provides a reproducible educational
demonstration of an important modern cryptographic algorithm.