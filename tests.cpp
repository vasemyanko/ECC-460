#include "ecc.h"
#include "tests.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// Declaration of demonstration function in main.cpp
bool demonstrateECDH(int alicePrivate, int bobPrivate);

void runDevelopmentTests() {
    cout << "Elliptic Curve Cryptography Demo\n";
    cout << "--------------------------------\n";

    cout << "Curve: y^2 = x^3 + 2x + 2 (mod 17)\n";

    // Test 1: Valid generator point
    cout << "\nTest 1: ";
    printPoint(G);
    cout << endl;

    cout << "Valid point: "
         << boolalpha << isOnCurve(G) << endl;

    // Test 2: Invalid point
    Point invalidPoint = {1, 1, false};

    cout << "\nTest 2: ";
    printPoint(invalidPoint);
    cout << endl;

    cout << "Valid point: "
         << isOnCurve(invalidPoint) << endl;

    // Test 3: Point at infinity
    Point infinityPoint = {0, 0, true};

    cout << "\nTest 3: ";
    printPoint(infinityPoint);
    cout << endl;

    cout << "Valid point: "
         << isOnCurve(infinityPoint) << endl;

    // Test modular arithmetic
    cout << "\nModular Arithmetic Tests\n";
    cout << "------------------------\n";

    cout << "mod(20) = " << mod(20) << endl;
    cout << "mod(-3) = " << mod(-3) << endl;
    cout << "mod(34) = " << mod(34) << endl;
    cout << "mod(-20) = " << mod(-20) << endl;
    cout << "mod(0) = " << mod(0) << endl;
    cout << "mod(16) = " << mod(16) << endl;
    cout << "mod(17) = " << mod(17) << endl;


    // Test modular multiplicative inverses
    cout << "\nModular Inverse Tests\n";
    cout << "---------------------\n";

    cout << "modInverse(5) = " << modInverse(5) << endl;
    cout << "modInverse(3) = " << modInverse(3) << endl;
    cout << "modInverse(2) = " << modInverse(2) << endl;
    cout << "modInverse(16) = " << modInverse(16) << endl;
    cout << "modInverse(-3) = " << modInverse(-3) << endl;

    // Verify every nonzero element in the finite field
    bool allInversesValid = true;

    for (int i = 1; i < P; i++) {
        int inverse = modInverse(i);

        if (mod(i * inverse) != 1) {
            allInversesValid = false;
        }
    }

    cout << "\nAll nonzero inverses valid: "
        << boolalpha << allInversesValid << endl;

    // Test an invalid inverse
    try {
        modInverse(0);
        cout << "Zero inverse test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Zero inverse test: PASS\n";
        cout << "Error: " << e.what() << endl;
    }


    cout << "\nPoint Addition and Doubling Tests\n";
    cout << "---------------------------------\n";

    // Test 1: Point doubling (G + G = 2G)
    Point doubleG = pointAdd(G, G);

    cout << "G + G = ";
    printPoint(doubleG);
    cout << endl;

    cout << "Doubling test: "
        << (pointsEqual(doubleG, {6, 3, false})
            ? "PASS" : "FAIL") << endl;

    // Test 2: Point addition (G + 2G = 3G)
    Point tripleG = pointAdd(G, doubleG);

    cout << "\nG + 2G = ";
    printPoint(tripleG);
    cout << endl;

    cout << "Addition test: "
        << (pointsEqual(tripleG, {10, 6, false})
            ? "PASS" : "FAIL") << endl;

    // Test 3: Adding the point at infinity
    Point identity = {0, 0, true};
    Point identityResult = pointAdd(G, identity);

    cout << "\nG + Infinity = ";
    printPoint(identityResult);
    cout << endl;

    cout << "Identity test: "
        << (pointsEqual(identityResult, G)
            ? "PASS" : "FAIL") << endl;

    // Test 4: Adding inverse points
    Point negativeG = {G.x, mod(-G.y), false};
    Point inverseResult = pointAdd(G, negativeG);

    cout << "\nG + (-G) = ";
    printPoint(inverseResult);
    cout << endl;

    cout << "Inverse point test: "
        << (inverseResult.infinity
            ? "PASS" : "FAIL") << endl;

    // Test 5: Verify resulting points are on the curve
    cout << "\nCurve validation test: "
        << (isOnCurve(doubleG) && isOnCurve(tripleG)
            ? "PASS" : "FAIL") << endl;

    // Test 6: Reject invalid points
    try {
        pointAdd(G, {1, 1, false});
        cout << "Invalid point test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Invalid point test: PASS\n";
    }

    cout << "\nScalar Multiplication Tests\n";
    cout << "---------------------------\n";

    // Test 1: Multiplication by zero
    cout << "0G = ";
    printPoint(scalarMultiply(0, G));
    cout << endl;

    cout << "Zero scalar test: "
        << (scalarMultiply(0, G).infinity
            ? "PASS" : "FAIL") << endl;

    // Test 2: Multiplication by one
    cout << "\n1G = ";
    printPoint(scalarMultiply(1, G));
    cout << endl;

    cout << "Identity scalar test: "
        << (pointsEqual(scalarMultiply(1, G), G)
            ? "PASS" : "FAIL") << endl;

    // Test 3: Known scalar multiplication
    Point fiveG = scalarMultiply(5, G);

    cout << "\n5G = ";
    printPoint(fiveG);
    cout << endl;

    cout << "Known result test: "
        << (pointsEqual(fiveG, {9, 16, false})
            ? "PASS" : "FAIL") << endl;

    // Test 4: Generator order
    cout << "\n19G = ";
    printPoint(scalarMultiply(N, G));
    cout << endl;

    cout << "Generator order test: "
        << (scalarMultiply(N, G).infinity
            ? "PASS" : "FAIL") << endl;

    // Test 5: Compare both multiplication algorithms
    bool allMultiplicationsMatch = true;

    for (int k = 0; k <= 2 * N; k++) {
        Point naiveResult = naiveMultiply(k, G);
        Point efficientResult = scalarMultiply(k, G);

        if (!pointsEqual(naiveResult, efficientResult)) {
            allMultiplicationsMatch = false;
        }
    }

    cout << "\nNaive vs. double-and-add comparison: "
        << (allMultiplicationsMatch
            ? "PASS" : "FAIL") << endl;

    // Test 6: Reject negative scalars
    try {
        scalarMultiply(-1, G);
        cout << "Negative scalar test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Negative scalar test: PASS\n";
    }

    cout << "\nGenerator Multiplication Table\n";
    cout << "------------------------------\n";

    for (int k = 0; k <= N; k++) {
        cout << k << "G = ";
        printPoint(scalarMultiply(k, G));
        cout << endl;
    }


    cout << "\n===============================\n";
    cout << "ECDH KEY EXCHANGE TESTS\n";
    cout << "===============================\n";

    // Test case 1
    cout << "\nTest Case 1\n";
    bool exchange1 = demonstrateECDH(5, 7);

    // Test case 2
    cout << "\nTest Case 2\n";
    bool exchange2 = demonstrateECDH(3, 8);

    // Overall result
    cout << "\nECDH Test Summary\n";
    cout << "-----------------\n";

    cout << "Test Case 1: "
        << (exchange1 ? "PASS" : "FAIL") << endl;

    cout << "Test Case 2: "
        << (exchange2 ? "PASS" : "FAIL") << endl;

    cout << "All ECDH tests: "
        << (exchange1 && exchange2
            ? "PASS" : "FAIL") << endl;

    
    cout << "\nKey Validation Tests\n";
    cout << "--------------------\n";

    // Test invalid private key: zero
    try {
        generatePublicKey(0);
        cout << "Zero private key test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Zero private key test: PASS\n";
    }

    // Test invalid private key: generator order
    try {
        generatePublicKey(N);
        cout << "Out-of-range private key test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Out-of-range private key test: PASS\n";
    }

    // Test invalid public key
    try {
        generateSharedSecret(5, {1, 1, false});
        cout << "Invalid public key test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Invalid public key test: PASS\n";
    }

    // Test point at infinity as a public key
    try {
        generateSharedSecret(5, {0, 0, true});
        cout << "Infinity public key test: FAIL\n";
    } catch (const invalid_argument& e) {
        cout << "Infinity public key test: PASS\n";
    }
}

// Tests every possible valid ECDH private key pair
bool runExhaustiveECDHTests() {
    cout << "\nExhaustive ECDH Tests\n";
    cout << "---------------------\n";

    int passed = 0;
    int failed = 0;

    for (int alice = 1; alice < N; alice++) {
        for (int bob = 1; bob < N; bob++) {

            Point alicePublic =
                generatePublicKey(alice);

            Point bobPublic =
                generatePublicKey(bob);

            Point aliceSecret =
                generateSharedSecret(alice, bobPublic);

            Point bobSecret =
                generateSharedSecret(bob, alicePublic);

            // Independent reference using naive multiplication
            Point expectedSecret =
                naiveMultiply((alice * bob) % N, G);

            bool valid =
                pointsEqual(aliceSecret, bobSecret) &&
                pointsEqual(aliceSecret, expectedSecret) &&
                isOnCurve(aliceSecret) &&
                !aliceSecret.infinity;

            if (valid) {
                passed++;
            } else {
                failed++;

                cout << "Failed key pair: "
                     << alice << ", " << bob << endl;
            }
        }
    }

    cout << "Total test cases: "
         << passed + failed << endl;

    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    cout << "Exhaustive test result: "
         << (failed == 0 ? "PASS" : "FAIL")
         << endl;

    return failed == 0;
}