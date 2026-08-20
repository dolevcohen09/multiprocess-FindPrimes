#include <stdio.h>
#include <windows.h>

#define NUM_PROCESSES 4
#define EXE_FILENAME "C:\\os\\exercice\\timesOfNumber\\primeFindChild.exe"


struct SharedData {
    INT index;
    INT startingPoint;
    INT arrPrime[800000];
};


int main()
{

    INT sizeOfDataByte = sizeof(struct SharedData);

    HANDLE hMapMem = CreateFileMappingA(
        INVALID_HANDLE_VALUE,
        NULL,
        PAGE_READWRITE,
        0,
        sizeOfDataByte,
        "MapMem"
    );

    if(hMapMem == NULL)
    {
        printf("CreateFileMapping failed (%d)\n", GetLastError());
        return 1;
    }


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

    pBuf -> index = 0;
    pBuf->startingPoint = 1;


    HANDLE hMutex = CreateMutexA(NULL, FALSE, "primeMutex");


    STARTUPINFOA si;   
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);

    PROCESS_INFORMATION pi[NUM_PROCESSES];


    for(INT i = 0; i < NUM_PROCESSES; i++)
    {

        CHAR cmdLine[MAX_PATH];
        snprintf(cmdLine, sizeof(cmdLine), "%s %d", EXE_FILENAME, i);

        ZeroMemory(&pi[i], sizeof(pi[i]));
        
        CreateProcessA(
            NULL,
            cmdLine,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &si,
            &pi[i]);
    }


    HANDLE hProcesses[NUM_PROCESSES];

    for (INT i = 0; i < NUM_PROCESSES; i++) 
    {
    hProcesses[i] = pi[i].hProcess;
    }

    WaitForMultipleObjects(NUM_PROCESSES, hProcesses, TRUE, INFINITE);

    printf("Total Primes Found: %d\n", pBuf->index);
    printf("First prime: %d, Last prime: %d\n", pBuf->arrPrime[0], pBuf->arrPrime[pBuf->index - 1]);

    for (INT i = 0; i < NUM_PROCESSES; i++)
    {
        CloseHandle(hProcesses[i]);
        CloseHandle(pi[i].hThread);
    }

    UnmapViewOfFile(pBuf);
    CloseHandle(hMapMem);
    CloseHandle(hMutex);

    return 0;
}
