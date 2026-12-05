#include "ecc.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// Returns a nonnegative modular result
int mod(int value) {
    int result = value % P;

    if (result < 0) {
        result += P;
    }

    return result;
}

// Calculates the modular multiplicative inverse
// using the Extended Euclidean Algorithm
int modInverse(int value) {
    value = mod(value);

    int t = 0;
    int newT = 1;

    int r = P;
    int newR = value;

    while (newR != 0) {
        int quotient = r / newR;

        // Update coefficients
        int tempT = newT;
        newT = t - quotient * newT;
        t = tempT;

        // Update remainders
        int tempR = newR;
        newR = r - quotient * newR;
        r = tempR;
    }

    // An inverse exists only if the GCD is 1
    if (r != 1) {
        throw invalid_argument("Modular inverse does not exist.");
    }

    return mod(t);
}

// Checks whether a point belongs to the curve
bool isOnCurve(Point point) {
    if (point.infinity) {
        return true;
    }

    if (point.x < 0 || point.x >= P ||
        point.y < 0 || point.y >= P) {
        return false;
    }

    int left = mod(point.y * point.y);

    int right = mod(point.x * point.x * point.x
                    + A * point.x + B);

    return left == right;
}

// Performs elliptic curve point addition and doubling
Point pointAdd(Point q, Point r) {
    // Reject invalid curve points
    if (!isOnCurve(q) || !isOnCurve(r)) {
        throw invalid_argument("Invalid curve point.");
    }

    // Identity element cases
    if (q.infinity) {
        return r;
    }

    if (r.infinity) {
        return q;
    }

    // Inverse points or doubling with y = 0
    if (q.x == r.x && mod(q.y + r.y) == 0) {
        return {0, 0, true};
    }

    int lambda;

    if (q.x == r.x && q.y == r.y) {
        // Point doubling
        lambda = mod(
            (3 * q.x * q.x + A) *
            modInverse(2 * q.y)
        );
    } else {
        // Point addition
        lambda = mod(
            (r.y - q.y) *
            modInverse(r.x - q.x)
        );
    }

    // Calculate the resulting coordinates
    int x3 = mod(lambda * lambda - q.x - r.x);

    int y3 = mod(lambda * (q.x - x3) - q.y);

    return {x3, y3, false};
}

// Checks whether two elliptic curve points are equal
bool pointsEqual(Point q, Point r) {
    if (q.infinity && r.infinity) {
        return true;
    }

    if (q.infinity || r.infinity) {
        return false;
    }

    return q.x == r.x && q.y == r.y;
}

// Scalar multiplication using repeated point addition
Point naiveMultiply(int k, Point point,
                    int* operationCount) {
    if (k < 0) {
        throw invalid_argument("Scalar cannot be negative.");
    }

    if (!isOnCurve(point)) {
        throw invalid_argument("Invalid curve point.");
    }

    if (operationCount != nullptr) {
        *operationCount = 0;
    }

    Point result = {0, 0, true};

    for (int i = 0; i < k; i++) {
        result = pointAdd(result, point);

        if (operationCount != nullptr) {
            (*operationCount)++;
        }
    }

    return result;
}

// Scalar multiplication using double-and-add
Point scalarMultiply(int k, Point point,
                     int* operationCount) {
    if (k < 0) {
        throw invalid_argument("Scalar cannot be negative.");
    }

    if (!isOnCurve(point)) {
        throw invalid_argument("Invalid curve point.");
    }

    if (operationCount != nullptr) {
        *operationCount = 0;
    }

    Point result = {0, 0, true};
    Point addend = point;

    while (k > 0) {
        // Add when the current binary bit is 1
        if (k & 1) {
            result = pointAdd(result, addend);

            if (operationCount != nullptr) {
                (*operationCount)++;
            }
        }

        // Move to the next binary bit
        k >>= 1;

        // Double the current point
        if (k > 0) {
            addend = pointAdd(addend, addend);

            if (operationCount != nullptr) {
                (*operationCount)++;
            }
        }
    }

    return result;
}

// Checks whether a private key is within the valid range
bool isValidPrivateKey(int privateKey) {
    return privateKey >= 1 && privateKey < N;
}

// Generates a public key from a private key
Point generatePublicKey(int privateKey) {
    if (!isValidPrivateKey(privateKey)) {
        throw invalid_argument("Invalid private key.");
    }

    return scalarMultiply(privateKey, G);
}

// Validates a received public key
bool isValidPublicKey(Point publicKey) {
    // The point at infinity is not a valid public key
    if (publicKey.infinity) {
        return false;
    }

    // The public key must belong to the curve
    if (!isOnCurve(publicKey)) {
        return false;
    }

    // Verify membership in the generator's subgroup
    return scalarMultiply(N, publicKey).infinity;
}

// Computes the ECDH shared point
Point generateSharedSecret(int privateKey,
                           Point otherPublicKey) {
    if (!isValidPrivateKey(privateKey)) {
        throw invalid_argument("Invalid private key.");
    }

    if (!isValidPublicKey(otherPublicKey)) {
        throw invalid_argument("Invalid public key.");
    }

    Point sharedSecret =
        scalarMultiply(privateKey, otherPublicKey);

    if (sharedSecret.infinity) {
        throw invalid_argument("Invalid shared secret.");
    }

    return sharedSecret;
}

// Displays an elliptic curve point
void printPoint(Point point) {
    if (point.infinity) {
        cout << "Point at infinity";
    } else {
        cout << "(" << point.x << ", "
             << point.y << ")";
    }
}