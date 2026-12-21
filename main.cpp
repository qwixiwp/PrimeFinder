/*
 
changed the code to use the sieve of Eratosthenes
every multiple of a prime gets crossed off in the bool vector ahead
the remaning true values are primes
bucket starts a prime * prime which is the first multiple not crossed off by earlier factors
 
 */

#include <iostream>
#include <vector>

int main(int argc, const char * argv[]) {

    constexpr uint64_t startNumber = 3;/// minimum 3, must be odd value
    constexpr uint64_t endNumber = 200000;

    std::vector<bool> prime(endNumber + 1, true);
    prime[0] = false;
    prime[1] = false;
    
    for (uint64_t i = 3; i * i <= endNumber; i += 2) {
        if (prime[i]) {
            for (uint64_t bucket = i * i; bucket <= endNumber; bucket += i + i) {
                prime[bucket] = false;
            }
        }
    }

    for (uint64_t i = startNumber; i <= endNumber; i += 2) {
        if (prime[i])
            std::cout << i << '\n';
    }

    
    return EXIT_SUCCESS;
}
