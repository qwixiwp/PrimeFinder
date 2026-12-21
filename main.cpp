/*
 
 Fill a target number with addition to see if multiples fit into the number, ie modulo
 
 number : the number we will try as prime
 
 currentValue: the current multiple that we are testing
 
 bucket: this one fills up with currentVal until bucket >= number
 
 mult: how many currentVal are inside bucket
 
 */

#include <iostream>
#include <vector>
#include <array>
#include <functional>
#include <thread>


void calculatePrimes(uint64_t startNumber, uint64_t endNumber,std::vector<uint64_t> &primes){
    
    for(uint64_t number = startNumber; number < endNumber; number += 2){
        uint64_t maxValue = std::sqrt(number);
        uint64_t currentValue = 3;
        uint64_t bucket = number;
        bucket -= number % 3;
        uint64_t mult = bucket / 3;
        bool prime = true;

        while(currentValue <= maxValue){
            while(bucket > number){
                bucket -= currentValue;
                mult--;
            }
            while(bucket < number){
                bucket += currentValue;
                mult++;
            }
            
            if(bucket == number){
                prime = false;
                break;
            }
            
            bucket += mult + mult;
            currentValue += 2;
        }
        
        if(prime){
            primes.emplace_back(number);
        }
    }
}

int main(int argc, const char * argv[]) {

    constexpr uint64_t startNumber = 3;/// minimum 3, must be odd value
    constexpr uint64_t endNumber = 200000;
    constexpr uint8_t workerCount = 8;
    constexpr uint64_t count = (endNumber - startNumber) / 2 + 1;
    
    std::array<std::vector<uint64_t>, workerCount> primes;
    std::array<std::thread, workerCount> threads;
    
    auto boundary = [](unsigned i) {
        return startNumber + 2 * (count * i / workerCount);
    };
    
    for(uint8_t i = 0; i < workerCount; i++){
        threads[i] = std::thread(calculatePrimes, boundary(i), boundary(i + 1), std::ref(primes[i] ));
    }
 
    for(auto &t : threads ){
        t.join();
    }
    
    for(auto &vector : primes){
        for(auto &p:vector){
            std::cout << "Prime found! number: " << p << "\n";
        }
        
    }
    
    return EXIT_SUCCESS;
}
