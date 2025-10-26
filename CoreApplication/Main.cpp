#include <cstdio>


#define PRINTF(fmt, ...) std::printf("%s \n", fmt, ##__VA_ARGS__)


int main(int argc, char* argv[])
{
    PRINTF("Hello PeaNut CoreApplication");
    
    return 0;
}
