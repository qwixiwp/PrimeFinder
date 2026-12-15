
#include <iostream>

int main(int argc, const char * argv[]) {

    uint64_t startNumber = 6;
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
