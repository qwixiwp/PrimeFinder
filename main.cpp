/*
 
 Fill a target number with addition to see if multiples fit into the number
 
 number : the number we will try as prime
 
 currentValue: the current multiple that we are testing
 
 bucket: this one fills up with currentVal until bucket >= number
 
 mult: how many currentVal are inside bucket
 
 */

#include <iostream>

int main(int argc, const char * argv[]) {

    uint64_t startNumber = 3;/// minimum 3, must be odd value
    uint64_t endNumber = 20000;
    
    for(uint64_t number = startNumber; number <= endNumber; number += 2){
        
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
                //std::cout << number << " not Prime, multiple: " << currentVal << "\n";
                prime = false;
                break;
            }
            
            bucket += mult + mult;
            currentValue += 2;
        }
        
        if(prime){
            std::cout << "Prime found! number:" << number << "\n";
        }
    }
    
    return EXIT_SUCCESS;
}
