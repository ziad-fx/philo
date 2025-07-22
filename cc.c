#include <stdio.h>
#include <sys/time.h>

static long get_current_time(void)
{
    struct timeval tv;          // Structure fiha (seconds + microseconds)
    gettimeofday(&tv, NULL);    // Khod l'heure actuelle
    
    return (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
    //       (s → ms)    +    (μs → ms)
}
int main()
{
    printf("%ld\n", get_current_time());
}