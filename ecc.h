
#ifndef ECC_H
#define ECC_H

// Elliptic curve parameters
inline constexpr int A = 2;
inline constexpr int B = 2;
inline constexpr int P = 17;
inline constexpr int N = 19;

// Elliptic curve point representation
struct Point {
    int x;
    int y;
    bool infinity = false;
};

// Generator point
inline constexpr Point G = {5, 1, false};

// Modular arithmetic
int mod(int value);
int modInverse(int value);

// Elliptic curve point operations
bool isOnCurve(Point point);
Point pointAdd(Point q, Point r);
bool pointsEqual(Point q, Point r);

// Scalar multiplication
Point naiveMultiply(int k, Point point,
                    int* operationCount = nullptr);

Point scalarMultiply(int k, Point point,
                     int* operationCount = nullptr);

// ECDH key exchange
bool isValidPrivateKey(int privateKey);
Point generatePublicKey(int privateKey);
bool isValidPublicKey(Point publicKey);

Point generateSharedSecret(int privateKey,
                           Point otherPublicKey);

// Utility function
void printPoint(Point point);

#endif
