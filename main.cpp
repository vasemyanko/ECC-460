#include "ecc.h"
#include "tests.h"
#include <iostream>
#include <stdexcept>
#include <limits>
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;

// Demonstrates a complete ECDH key exchange
bool demonstrateECDH(int alicePrivate, int bobPrivate) {
    cout << "\nECDH Key Exchange Demonstration\n";
    cout << "-------------------------------\n";

    // Display private keys for educational purposes
    cout << "Alice's private key: "
         << alicePrivate << endl;

    cout << "Bob's private key: "
         << bobPrivate << endl;

    // Generate public keys
    Point alicePublic = generatePublicKey(alicePrivate);
    Point bobPublic = generatePublicKey(bobPrivate);

    cout << "\nAlice's public key: ";
    printPoint(alicePublic);
    cout << endl;

    cout << "Bob's public key: ";
    printPoint(bobPublic);
    cout << endl;

    cout << "\nExchanging public keys...\n";

    // Independently calculate shared points
    Point aliceSecret =
        generateSharedSecret(alicePrivate, bobPublic);

    Point bobSecret =
        generateSharedSecret(bobPrivate, alicePublic);

    cout << "\nAlice's shared secret: ";
    printPoint(aliceSecret);
    cout << endl;

    cout << "Bob's shared secret: ";
    printPoint(bobSecret);
    cout << endl;

    // Verify that both shared points match
    bool match = pointsEqual(aliceSecret, bobSecret);

    cout << "\nShared secrets match: "
         << boolalpha << match << endl;

    cout << "Key exchange: "
         << (match ? "SUCCESS" : "FAILURE") << endl;

    return match;
}

// Runs two predefined ECDH demonstrations
void runPredefinedDemos() {
    cout << "\n===============================\n";
    cout << "PREDEFINED ECDH DEMONSTRATIONS\n";
    cout << "===============================\n";

    cout << "\nTest Case 1\n";
    bool result1 = demonstrateECDH(5, 7);

    cout << "\nTest Case 2\n";
    bool result2 = demonstrateECDH(3, 8);

    cout << "\nOverall result: "
         << (result1 && result2 ? "PASS" : "FAIL")
         << endl;
}


// Reads an integer and validates the input
int readInteger() {
    int value;

    while (!(cin >> value)) {
        if (cin.eof() || cin.bad()) {
            throw runtime_error("Input stream closed.");
        }

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        cout << "Invalid input. Enter an integer: ";
    }

    return value;
}


// Allows the user to choose private keys
void runCustomDemo() {
    cout << "\nCustom ECDH Key Exchange\n";
    cout << "------------------------\n";

    cout << "Valid private keys: 1 to "
         << N - 1 << endl;

    cout << "\nEnter Alice's private key: ";
    int alicePrivate = readInteger();

    cout << "Enter Bob's private key: ";
    int bobPrivate = readInteger();

    if (!isValidPrivateKey(alicePrivate) ||
        !isValidPrivateKey(bobPrivate)) {

        cout << "\nError: Private keys must be between "
             << 1 << " and " << N - 1 << ".\n";

        return;
    }

    demonstrateECDH(alicePrivate, bobPrivate);
}

// Displays every multiple of the generator point
void displayGeneratorTable() {
    cout << "\nGenerator Multiplication Table\n";
    cout << "------------------------------\n";

    for (int k = 0; k <= N; k++) {
        cout << k << "G = ";
        printPoint(scalarMultiply(k, G));
        cout << endl;
    }
}

// Compares naive multiplication and double-and-add
void runPerformanceComparison() {
    cout << "\nAlgorithm Performance Comparison\n";
    cout << "================================\n";

    const int repetitions = 100;

    int scalars[] = {
        10, 100, 1000, 10000, 100000
    };

    // Prevent the compiler from discarding results
    volatile int checksum = 0;

    cout << "Repetitions per algorithm: "
         << repetitions << endl;

    cout << "Time unit: microseconds\n\n";

    cout << left
         << setw(10) << "Scalar"
         << setw(12) << "Naive Ops"
         << setw(12) << "Fast Ops"
         << setw(15) << "Naive Time"
         << setw(15) << "Fast Time"
         << setw(12) << "Speedup"
         << "Match" << endl;

    cout << string(83, '-') << endl;

    for (int k : scalars) {
        int naiveOps = 0;
        int fastOps = 0;

        // Count operations separately from timing
        Point naiveResult =
            naiveMultiply(k, G, &naiveOps);

        Point fastResult =
            scalarMultiply(k, G, &fastOps);

        // Measure naive multiplication
        auto naiveStart =
            chrono::steady_clock::now();

        for (int i = 0; i < repetitions; i++) {
            Point result = naiveMultiply(k, G);

            checksum = checksum +
                result.x + result.y + result.infinity;
        }

        auto naiveEnd =
            chrono::steady_clock::now();

        // Measure double-and-add
        auto fastStart =
            chrono::steady_clock::now();

        for (int i = 0; i < repetitions; i++) {
            Point result = scalarMultiply(k, G);

            checksum = checksum +
                result.x + result.y + result.infinity;
        }

        auto fastEnd =
            chrono::steady_clock::now();

        // Calculate average execution times
        double naiveTime =
            chrono::duration<double, micro>(
                naiveEnd - naiveStart
            ).count() / repetitions;

        double fastTime =
            chrono::duration<double, micro>(
                fastEnd - fastStart
            ).count() / repetitions;

        double speedup =
            fastTime > 0 ? naiveTime / fastTime : 0;

        bool match =
            pointsEqual(naiveResult, fastResult);

        // Display benchmark results
        cout << left
             << setw(10) << k
             << setw(12) << naiveOps
             << setw(12) << fastOps
             << fixed << setprecision(3)
             << setw(15) << naiveTime
             << setw(15) << fastTime
             << setw(12) << speedup
             << (match ? "PASS" : "FAIL")
             << endl;
    }

    cout << defaultfloat << setprecision(6);

    cout << "\nBenchmark checksum: "
         << checksum << endl;

    cout << "\nNote: Execution times vary depending "
         << "on hardware and compiler settings.\n";
}

// Displays the available program options
void displayMenu() {
    cout << "\n========================================\n";
    cout << "  ELLIPTIC CURVE CRYPTOGRAPHY DEMO\n";
    cout << "========================================\n";

    cout << "Curve: y^2 = x^3 + 2x + 2 (mod 17)\n";

    cout << "Generator: ";
    printPoint(G);
    cout << endl;

    cout << "Generator order: " << N << endl;

    cout << "\n1. Run predefined ECDH demonstrations\n";
    cout << "2. Run custom ECDH key exchange\n";
    cout << "3. Display generator multiplication table\n";
    cout << "4. Run comprehensive tests\n";
    cout << "5. Compare algorithm performance\n";
    cout << "0. Exit\n";

    cout << "\nEnter your choice: ";
}


int main(int argc, char* argv[]) {
    // Non-interactive testing mode
    if (argc == 2 && string(argv[1]) == "--test") {
        runDevelopmentTests();

        bool passed = runExhaustiveECDHTests();

        return passed ? 0 : 1;
    }

    // Non-interactive benchmark mode
    if (argc == 2 && string(argv[1]) == "--benchmark") {
        runPerformanceComparison();

        return 0;
    }
    int choice;

    while (true) {
        displayMenu();

        try {
            choice = readInteger();

            switch (choice) {
                case 1:
                    runPredefinedDemos();
                    break;

                case 2:
                    runCustomDemo();
                    break;

                case 3:
                    displayGeneratorTable();
                    break;

                case 4:
                    runDevelopmentTests();
                    runExhaustiveECDHTests();
                    break;

                case 5:
                    runPerformanceComparison();
                    break;

                case 0:
                    cout << "\nExiting ECC demonstration.\n";
                    return 0;

                default:
                    cout << "\nInvalid menu choice.\n";
            }
        } catch (const invalid_argument& e) {
            cout << "\nError: " << e.what() << endl;
        } catch (const runtime_error& e) {
            cout << "\nError: " << e.what() << endl;
            return 1;
        }
    }
}