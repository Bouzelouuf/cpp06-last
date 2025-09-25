#include "Data.hpp"
#include "Serializer.hpp"
#include <iostream>

int main()
{
    Data data;         // objet réel
    Data* dataPtr = &data;
    dataPtr->value = 0;
    

    uintptr_t raw = Serializer::serialize(dataPtr);
    std::cout << "Serialized: " << raw << std::endl;

    Data* data2 = Serializer::deserialize(raw);
    std::cout << "Original ptr: " << dataPtr << std::endl;
    std::cout << "Deserialized ptr: " << data2 << std::endl;
    
    if (dataPtr == data2)
        std::cout << "SUCCESS: Pointers are equal!" << std::endl;
    else
        std::cout << "FAILURE: Pointers are different!" << std::endl;
}
