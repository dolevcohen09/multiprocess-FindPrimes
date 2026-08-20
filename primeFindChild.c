#include <stdio.h>
#include <windows.h>

#define MAX_LIMIT  1000000
#define CHUNK_SIZE 10000


struct SharedData {
    INT index;
    INT startingPoint;
    INT arrPrime[800000];
};


boolean isPrime(int num)
{
    if(num <= 1)
    {
        return FALSE;
    }

    if(num == 2)
    {
        return TRUE;
    }        

    if(num % 2 == 0)
    {
        return FALSE;
    }

    for (int i = 3; i * i <= num; i += 2)
    {
        if (num % i == 0)
        {
            return FALSE;
        }
    }

    return TRUE;

}


int main(int argc, char *argv[])
{   

    if (argc < 2) {
        return 1;
    }

    INT processNum = atoi(argv[1]);

    HANDLE hMapMem = OpenFileMappingA(
        FILE_MAP_ALL_ACCESS,
        FALSE,
        "MapMem"
    );

    if(hMapMem == NULL)
    {
        printf("OpenFileMappingA failed (%d)\n", GetLastError());
        return 1;
    }


    INT sizeOfDataByte = sizeof(struct SharedData);

    struct SharedData* pBuf = (struct SharedData*)MapViewOfFile(
        hMapMem,
        FILE_MAP_ALL_ACCESS,
        0, 0,
        sizeOfDataByte
    );

    if(pBuf == NULL)
    {
        printf("MapViewOfFile failed (%d)\n", GetLastError());
        return 1;
    }


    HANDLE hMutex = OpenMutexA(MUTEX_ALL_ACCESS, FALSE, "primeMutex");

    while(TRUE) 
    {
        INT startNum = 0;
        INT endNum = 0;

        WaitForSingleObject(hMutex, INFINITE);

        if (pBuf->startingPoint > MAX_LIMIT) {
            ReleaseMutex(hMutex);
            break;
        }

        startNum = pBuf->startingPoint;
        endNum = startNum + CHUNK_SIZE - 1;
        if (endNum > MAX_LIMIT) {
            endNum = MAX_LIMIT;
        }

        pBuf->startingPoint = endNum + 1; 
        ReleaseMutex(hMutex);

        for(INT n = startNum; n <= endNum; n++)
        {
            if(isPrime(n))
            {
                WaitForSingleObject(hMutex, INFINITE);

                pBuf -> arrPrime[pBuf -> index] = n;
                pBuf -> index++;

                ReleaseMutex(hMutex);
            }
        }
    }

    UnmapViewOfFile(pBuf);
    CloseHandle(hMutex);
    CloseHandle(hMapMem);


    return 0;
}