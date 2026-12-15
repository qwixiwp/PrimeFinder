/*
 
 Fill a target number with addition to see if multiples fit into the number, ie modulo
 
 number : the number we will try as prime
 
 currentVal: the current number that we are testing, to find a multiple inside number
 
 bucket: this one fills up with currentVal until bucket >= number
 
 mult: how many currentVal are inside bucket, used for substracting from bucket when currentVal decreases. for example:
 
bucket:6 number 7, current val 3, mult 2
current val--, = 2
 (bucket)6 - mult = 4, 2*2 = 4
 
 */

#include <iostream>

int main(int argc, const char * argv[]) {

    uint64_t startNumber = 6; // minimum value = 6
    uint64_t endNumber = 20000;
    
    for(uint64_t i = startNumber; i <= endNumber; i++){
        
        uint64_t number = i;
        uint64_t currentVal = number / 3;
        uint64_t bucket = currentVal;
        uint64_t mult = 1;
        bool prime = true;

        while(currentVal > 1){
            while(bucket > number){
                bucket -= currentVal;
                mult--;
            }
            while(bucket < number){
                bucket += currentVal;
                mult++;
            }
            
            if(bucket == number){
                //std::cout << number << " not Prime, multiple: " << currentVal << "\n";
                prime = false;
                break;
            }
            
            bucket -= mult;
            currentVal--;
        }
        
        if(prime){
            std::cout << "Prime found! number:" << number << "\n";
        }
    }
    
    return EXIT_SUCCESS;
}
