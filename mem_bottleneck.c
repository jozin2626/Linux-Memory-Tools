#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


// 1gb chunk size
#define CHUNK_SIZE (1024L * 1024L * 1024L)


// the purpose of this function is to read current available memory from linux kernel
// so that running tool is idiot-proof and you won't induce a crash
// 
// returns num bytes
long get_available_memory()
{
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp)
    {
        perror("Failed to open /proc/meminfo");
        return -1;
    }

    char line[256];
    long mem_avail_kb = 0;

    // scan meminfo file for MemAvailable
    while (fgets(line, sizeof(line), fp)) 
    {
        if (strncmp(line, "MemAvailable:", 13) == 0)
        {
            sscanf(line, "MemAvailable: %ld", &mem_avail_kb);
            break;
        }
    }
    fclose(fp);
    
    // convert kilobytes to bytes and return result
    return mem_avail_kb * 1024L;
}


int main(int argc, char *argv[])
{
    long num_gb = 2; // default to 2gb
    if (argc > 1)
    {
        num_gb = atol(argv[1]);
    }

    long total_bytes = num_gb * CHUNK_SIZE;

    // get available memory to compare
    long available_bytes = get_available_memory();
    if (available_bytes <0)
    {
        printf("Error: Could not determine system memory state. Exiting");
        return 1;
    }

    // idiot-proof the tool
    double available_gb = (double)available_bytes / CHUNK_SIZE;
    if (total_bytes >= available_bytes)
    {
        printf("ERROR: aborting to prevent crash.\n");
        printf("You requested: %ld gb\n", num_gb);
        printf("System has left: %.2f gb\n", available_gb);
        printf("Please run the tool with argument LESS than %.0f.\n", available_gb);
        return 1;
    }

    printf("Allocating and locking %ld GB of RAM...\n", num_gb);

    char *pool = (char *)malloc(total_bytes);
    if (!pool)
    {
        perror("Allocation failed");
        return 1;
    }

    // touch all memory to force physical allocation by kernel
    memset(pool, 1, total_bytes);

    printf("Saturating memory bandwidth. Press ctrl + c to stop\n");
    while (1)
    {
        // continuously write to buffer to max out memory bus/cache
        for (long i = 0; i < total_bytes; i+= 4096)
        {
            pool[i] = (char)(i & 0xFF);
        }
    }
    free(pool);
    return 0;
}

