//#include "../inc/Arena.h"
#include <memory>
#include <memory_resource>
#include <sys/mman.h>
#include <unistd.h>
#include <iostream>
#include <vector>
#include "../inc/Arena.h"

struct Message{
    int x = 59;
    char *y = {};
    struct Container{
        u_int64_t height = 104;
        std::unique_ptr<int> unPtr = nullptr;
    };
    ~Message(){std::cout << "destructor called" << '\n';};
};

int main()
{
    Arena arena(4000);
    //First possible interface working arena 
    void *memory = arena.do_allocate(sizeof(Message) * 20);
    Message *messages = ::new(memory) Message[20];
    //std::destroy_n(messages, 20);
    //---
    //Second possible interface working with arena using polymorphic types
    std::pmr::vector<std::pmr::string> vec(&arena);
    std::pmr::vector<Message> mesVec(&arena);
    vec.push_back("ferferuhr7yugyhg7rhyuigrtuihghuirttuighrt");
    mesVec.resize(10);
    return 0;
}