#include <alloca.h>
#include <cstddef>
#include <cstdint>
#include <memory_resource>
#include <new>
#include <stdexcept>
#include <sys/mman.h>
#include <iostream>
#include <memory>
#include <cstdlib>
#include <ostream>
#include <sys/types.h>
#include <sys/mman.h>
#include <map>
#include <type_traits>
#include <vector>
#include <functional>
#include <unistd.h>


size_t GetPageSize(){
    #ifdef WIN32
        static long pageSize = 1;
    #else 
        static size_t pageSize = static_cast<size_t>(sysconf(_SC_PAGE_SIZE));
    #endif

    return pageSize;
}

constexpr bool IsPowerOfTwo(size_t value)
{
    return value > 0 || (value & (value - 1)) == 0;
}

class Arena final : public std::pmr::memory_resource
{
public:
    Arena(size_t size) {
        //allocation for memory space based on operating system since they are system specific
        #ifdef WIN32

        #else
            //important arguments -> 1) starting address of the new mapping; 2)lenght of mapping
            size_t remainder = size % GetPageSize();
            m_overallSize = size + (GetPageSize() * !!remainder) - remainder;

            m_base = static_cast<char*>(mmap(nullptr, m_overallSize
            ,PROT_NONE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0)); 
                //number of pages corresponding to 4096 = 1 page, 4097 = 2 pages
                //pages are continuous and return first bit of address space on page 1
            /*
                virtMem is base of reserved virtual memory region, startOfMem is beginning of usable 
                region for allocation and endOfMem is the current pointer where the last allocated
                object ends 
            */
        #endif
        m_current = m_endOfMem = m_base;
    }

    //somehow rename to push 
    void* do_allocate(size_t bytes, size_t alignment = alignof(std::align_val_t)) override
    {
        if(!IsPowerOfTwo(alignment))
            return nullptr;

        /*
            size_t remainder = size % GetPageSize();
            m_overallSize = size + (GetPageSize() * !!remainder) - remainder;
        */

        char *allocatedBlock = m_current - 
            (reinterpret_cast<uintptr_t>(m_current) % alignment) + alignment * 
                !!(reinterpret_cast<uintptr_t>(m_current) % alignment); //aligned allocated block
        
        //check if fits on the one page
        if(allocatedBlock + bytes > m_endOfMem)
        {
            //400 + 400 = 800
            //400 + 200 - 400
            size_t memoryToAllocate = reinterpret_cast<uintptr_t>(allocatedBlock) + bytes - 
                reinterpret_cast<uintptr_t>(m_endOfMem);
            size_t remainder = memoryToAllocate % GetPageSize();
            memoryToAllocate += (GetPageSize() * !!remainder) - remainder;

            //flips the bits on page/s that are ready for actual allocation
            mprotect(m_endOfMem, memoryToAllocate 
            ,PROT_WRITE | PROT_READ);
            
            m_endOfMem += memoryToAllocate;
        }

        m_current = allocatedBlock + bytes;

        return allocatedBlock;
    }

    void do_deallocate(void *p, size_t bytes, size_t alignment) override {
        
    }

    bool do_is_equal(const std::pmr::memory_resource &otherResource) const noexcept override{
        if(auto *arena = dynamic_cast<const Arena*>(&otherResource))
            return arena->m_base == m_base;
        
        return false;
    }


    ~Arena() {
        munmap(m_base, m_overallSize);
    }
private:
    size_t m_overallSize;
    char *m_base;
    char *m_endOfMem;
    char *m_current;
};