#include <iostream>
#include <string>
using namespace std;

long long createHash(const string &s, int base, long long mod) {
    long long h = 0;
    for (char c : s) {
        h = (h * base + c) % mod;
    }
    return h;
}

long long rollHash(long long oldHash, char oldChar, char newChar,
                   long long power, int base, long long mod) {
    oldHash = (oldHash - oldChar * power) % mod;
    if (oldHash < 0) oldHash += mod;

    oldHash = (oldHash * base + newChar) % mod;
    return oldHash;
}

void rabinKarp(const string &text, const string &pattern, int base) {
    int n = text.length();
    int m = pattern.length();
    long long mod = 1e9 + 7;

    if (m > n) return;

    long long patternHash = createHash(pattern, base, mod);
    long long textHash = createHash(text.substr(0, m), base, mod);

    long long power = 1;
    for (int i = 0; i < m - 1; i++)
        power = (power * base) % mod;

    for (int i = 0; i <= n - m; i++) {

        if (textHash == patternHash) {
            if (text.substr(i, m) == pattern)
                cout << "Pattern found at index " << i << endl;
        }

        if (i < n - m) {
            textHash = rollHash(textHash, text[i], text[i + m],
                                power, base, mod);
        }
    }
}

int main() {
    string text = "2359023154512821";
    string pattern = "45128";
    int base = 10;

    rabinKarp(text, pattern, base);
}
